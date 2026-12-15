"""
SourceSense – train and evaluate the source classifier on real labelled sessions.

The unit of evaluation is the recording session, not the reading: readings 5 s
apart in one session are near-copies, so a random per-reading split leaks.
This script therefore

1. drops the first and last `trim` readings of each session (sensor transition)
   and readings with failed sensor reads,
2. holds out the last `test_per_class` sessions of each class (by start time)
   as a locked test set, when the class has enough sessions,
3. picks the abstain threshold with grouped cross-validation on the training
   sessions only,
4. fits a majority-class baseline and the random forest on the training
   sessions, and reports both on the held-out sessions: confusion matrix,
   per-class precision/recall/F1, macro F1 with a bootstrap CI over sessions,
   session-level majority-vote accuracy and coverage after abstention,
5. writes model_card.json, an evaluation report and (optionally) promotes the
   model to app/ml/model.pkl.

Usage:
    python -m app.ml.train_real --csv labelled_dataset.csv --out reports/
    python -m app.ml.train_real --csv labelled_dataset.csv --out reports/ --promote

The CSV is what GET /api/v1/classifier/dataset.csv returns.

Options for small, single-node data sets (see app/ml/prepare_room_dataset.py):
  --features          train on a subset of the 7 features (e.g. leave out a dead
                      MQ-7 channel or humidity that only marks the time of day)
  --augmented CSV     extra training-only rows (is_augmented = 1). A row derived
                      from a reading that is in the test set is dropped.
  --time-block F      a class with too few sessions for a session hold-out is
                      tested on the last fraction F of each of its sessions
                      (after a gap), and the card says so per class
  --refit-all         after the evaluation, fit the served model on every row
  --node-model ID     promote into app/ml/node_models/node_<ID>/ instead of
                      replacing the reference model
"""
from __future__ import annotations

import argparse
import hashlib
import json
import logging
import shutil
from dataclasses import dataclass, field
from datetime import datetime, timezone
from pathlib import Path
from typing import Optional

import joblib
import numpy as np
import pandas as pd
from sklearn.ensemble import RandomForestClassifier
from sklearn.metrics import confusion_matrix, f1_score, precision_recall_fscore_support
from sklearn.model_selection import GroupKFold

from app.ml.features import (ALL_FEATURE_NAMES, FEATURE_NAMES, RISE_FEATURE_NAMES, RISE_STABILIZER,
                             build_feature_vector, gas_floor_from)

logger = logging.getLogger(__name__)

ML_DIR = Path(__file__).parent
UNKNOWN = "unknown"
FAILED = "failed_read"
MQ_COLUMNS = ("mq2", "mq7", "mq135")
NO_SOURCE_LABELS = ("clean", "regional_haze", "humid_haze")   # sets the gas floor
# Labels decided by a rule, not by the model. "clean" is AQI 50 or below (CPCB
# Good), applied in app.services.classifier.apply_good_aqi_rule, so the model
# only chooses between sources. Clean sessions still set the gas floor.
RULE_LABELS = {"clean": "AQI 50 or below (CPCB Good), applied before the model"}

RF_PARAMS = dict(
    n_estimators=120,
    max_depth=10,
    min_samples_split=4,
    random_state=42,
    n_jobs=-1,
    class_weight="balanced",
)


@dataclass
class TrainConfig:
    features: tuple = FEATURE_NAMES  # model input columns (subset of FEATURE_NAMES)
    time_block: float = 0.0        # >0: single-session classes tested on the last share of each session
    time_block_gap: int = 5        # readings dropped between the train and test blocks
    refit_all: bool = False        # served model fitted on all rows after evaluation
    holdout_sessions: tuple = ()   # explicit test sessions (overrides "latest per class")
    trim: int = 12                 # readings dropped at each session edge (60 s at 5 s)
    min_readings: int = 20         # sessions shorter than this after trimming are dropped
    test_per_class: int = 2        # held-out sessions per class
    min_train_per_class: int = 2   # a class needs this many training sessions to be tested
    target_precision: float = 0.80
    threshold_grid: tuple = tuple(np.round(np.arange(0.30, 0.95, 0.05), 2))
    bootstrap: int = 1000
    seed: int = 42


@dataclass
class Result:
    card: dict
    model: Optional[RandomForestClassifier] = None
    report_md: str = ""
    notes: list = field(default_factory=list)


# ── Data preparation ──────────────────────────────────────────────────────────

def _flags(value) -> dict:
    if isinstance(value, dict):
        return value
    if not value or (isinstance(value, float) and np.isnan(value)):
        return {}
    try:
        return json.loads(value)
    except (TypeError, ValueError):
        return {}


def prepare(df: pd.DataFrame, cfg: TrainConfig) -> pd.DataFrame:
    """Trim session edges, drop failed reads and short sessions; add features."""
    df = df.copy()
    if "is_augmented" not in df:
        df["is_augmented"] = 0
    df["is_augmented"] = df["is_augmented"].fillna(0).astype(int)
    aug = df[df["is_augmented"] == 1].copy()
    df = df[df["is_augmented"] == 0]
    df["flags"] = df["quality_flags"].map(_flags) if "quality_flags" in df else [{}] * len(df)
    # Only channels the model reads can make a reading unusable.
    used = ("pm10",) + tuple(c for c in MQ_COLUMNS if c in cfg.features or f"{c}_floored" in cfg.features
                             or f"{c}_rise" in cfg.features)
    bad = df["flags"].map(lambda f: any(f.get(k) == FAILED for k in used))
    df = df[~bad]

    df = df.sort_values(["session_id", "seq_in_session"])
    pos = df.groupby("session_id").cumcount()
    size = df.groupby("session_id")["seq_in_session"].transform("size")
    df = df[(pos >= cfg.trim) & (pos < size - cfg.trim)]

    counts = df.groupby("session_id")["seq_in_session"].transform("size")
    df = df[counts >= cfg.min_readings].copy()
    if len(aug):
        aug["flags"] = [{}] * len(aug)
        aug["session_started_at"] = aug["session_id"].map(df.groupby("session_id")["session_started_at"].first())
        df = pd.concat([df, aug[aug["session_id"].isin(df["session_id"])]])

    feats = [
        build_feature_vector(
            pm2_5=r.pm2_5, pm10=r.pm10, mq2=r.mq2, mq7=r.mq7, mq135=r.mq135,
            humidity=r.humidity if pd.notna(r.humidity) else 60.0,
        )
        for r in df.itertuples()
    ]
    feat_df = pd.DataFrame(np.vstack(feats) if feats else np.empty((0, len(FEATURE_NAMES))),
                           columns=FEATURE_NAMES, index=df.index)
    pm1 = df["pm1_0"] if "pm1_0" in df else pd.Series(np.nan, index=df.index)
    feat_df["pm1_pm25_ratio"] = (pm1 / df["pm2_5"].where(df["pm2_5"] > 0)).astype(float)
    # Gas rise above the node's background: needs <channel>_bg columns (built by
    # app.ml.build_training_data with the same tracker the service uses).
    for ch in MQ_COLUMNS:
        if f"{ch}_bg" in df:
            bg = df[f"{ch}_bg"].astype(float)
            feat_df[f"{ch}_rise"] = ((df[ch].astype(float) - bg).clip(lower=0) / (bg.clip(lower=0) + RISE_STABILIZER))
        elif f"{ch}_rise" in cfg.features:
            raise ValueError(f"feature {ch}_rise needs a {ch}_bg column in the data")
    # The feature columns replace raw columns of the same name (pm2_5, mq2, ...),
    # so a feature never appears twice in X.
    out = pd.concat([df.drop(columns=[c for c in FEATURE_NAMES if c in df]), feat_df], axis=1)
    for name in ("pm1_pm25_ratio",) + RISE_FEATURE_NAMES:
        if name in cfg.features:
            out = out[out[name].notna()]
    return out


def add_floored(df: pd.DataFrame, floor: dict) -> pd.DataFrame:
    df = df.copy()
    for k in ("mq2", "mq135"):
        df[f"{k}_floored"] = df[k].clip(lower=floor.get(k, 0.0))
    return df


def _gas_floor(rows: pd.DataFrame) -> dict:
    quiet = rows[(rows["is_augmented"] == 0) & rows["label"].isin(NO_SOURCE_LABELS)]
    return gas_floor_from(quiet) if len(quiet) else {"mq2": 0.0, "mq135": 0.0}


def split_sessions(df: pd.DataFrame, cfg: TrainConfig) -> tuple[set, set, dict]:
    """Hold out the latest sessions of each class. Returns train ids, test ids, per-class status."""
    sessions = (
        df[df.get("is_augmented", 0) == 0].groupby("session_id")
        .agg(label=("label", "first"), started_at=("session_started_at", "first"))
        .reset_index()
        .sort_values("started_at")
    )
    train, test, status = set(), set(), {}
    for label, group in sessions.groupby("label"):
        ids = list(group["session_id"])
        if cfg.holdout_sessions:
            held = [i for i in ids if i in cfg.holdout_sessions]
            rest = [i for i in ids if i not in cfg.holdout_sessions]
            if held and rest:
                test.update(held)
                train.update(rest)
                status[label] = {"sessions": len(ids), "evaluated": True}
            else:
                train.update(ids)
                status[label] = {"sessions": len(ids), "evaluated": False,
                                 "reason": "no held-out session named for this class"}
            continue
        if len(ids) >= cfg.test_per_class + cfg.min_train_per_class:
            test.update(ids[-cfg.test_per_class:])
            train.update(ids[:-cfg.test_per_class])
            status[label] = {"sessions": len(ids), "evaluated": True}
        else:
            train.update(ids)
            status[label] = {
                "sessions": len(ids),
                "evaluated": False,
                "reason": f"needs at least {cfg.test_per_class + cfg.min_train_per_class} sessions",
            }
    return train, test, status


def split_rows(df: pd.DataFrame, cfg: TrainConfig) -> tuple[pd.Series, dict]:
    """
    Boolean test mask over the rows of `df`, and per-class evaluation status.

    Session hold-out where a class has enough sessions. Otherwise, with
    cfg.time_block > 0, the last share of each of that class's sessions is the
    test block and `time_block_gap` readings before it are dropped, so the
    train and test blocks are not neighbouring near-copies. Augmented rows are
    never tested; one built from a test reading (its source or its base), or
    from any reading of a held-out session, is dropped from training too.
    """
    train_ids, test_ids, status = split_sessions(df, cfg)
    real = df["is_augmented"] == 0
    test = real & df["session_id"].isin(test_ids)
    drop = pd.Series(False, index=df.index)
    for label, st in status.items():
        st["method"] = "session_holdout" if st["evaluated"] else None
        if st["evaluated"] or cfg.time_block <= 0:
            continue
        for sid in df.loc[real & (df["label"] == label), "session_id"].unique():
            m = real & (df["session_id"] == sid)
            n = int(m.sum())
            n_test = int(round(n * cfg.time_block))
            if n_test < 5 or n - n_test - cfg.time_block_gap < 5:
                continue
            rank = df.loc[m, "seq_in_session"].rank(method="first")
            test.loc[rank.index[rank > n - n_test]] = True
            drop.loc[rank.index[(rank > n - n_test - cfg.time_block_gap) & (rank <= n - n_test)]] = True
            st.update(evaluated=True, method="time_block",
                      reason=f"only {st['sessions']} session(s): tested on the last {cfg.time_block:.0%} "
                             f"of each session, {cfg.time_block_gap} readings dropped before it")
    if (~real).any():
        test_keys = set(zip(df.loc[test, "session_id"], df.loc[test, "seq_in_session"]))
        aug = df[~real]
        # A held-out session is held out whole: its first/last readings are
        # trimmed from the test set but are still that session, so augmented
        # rows built from them would leak it into training.
        held = set(test_ids)
        bad = [(a, b) in test_keys or (c, d) in test_keys or a in held or c in held for a, b, c, d in zip(
            aug["source_session_id"], aug["source_seq"], aug["base_session_id"], aug["base_seq"])]
        drop.loc[aug.index[bad]] = True
    test &= ~drop
    return test, {"status": status, "dropped": drop}


# ── Modelling ─────────────────────────────────────────────────────────────────

def _apply_threshold(classes, proba: np.ndarray, threshold: float) -> np.ndarray:
    idx = proba.argmax(axis=1)
    pred = np.asarray(classes, dtype=object)[idx]
    pred[proba.max(axis=1) < threshold] = UNKNOWN
    return pred


def choose_threshold(X, y, groups, cfg: TrainConfig) -> tuple[float, dict]:
    """Out-of-fold probabilities by session; lowest threshold meeting target precision."""
    n_groups = len(set(groups))
    if n_groups < 3 or len(set(y)) < 2:
        return cfg.threshold_grid[0], {"method": "default", "reason": "too few training sessions"}
    per_class = pd.DataFrame({"y": y, "g": groups}).groupby("y")["g"].nunique()
    if per_class.min() < 2:
        # Grouped CV would hold out a class's only session, so that class can
        # never be predicted in its fold and the precision curve is meaningless.
        return cfg.threshold_grid[0], {
            "method": "default",
            "reason": "a class has only one training session: "
                      + ", ".join(sorted(str(c) for c in per_class[per_class < 2].index)),
        }
    folds = GroupKFold(n_splits=min(5, n_groups))
    classes = np.array(sorted(set(y)))
    oof = np.zeros((len(y), len(classes)))
    for tr, va in folds.split(X, y, groups):
        clf = RandomForestClassifier(**RF_PARAMS).fit(X[tr], y[tr])
        p = clf.predict_proba(X[va])
        cols = [list(classes).index(c) for c in clf.classes_]
        oof[np.ix_(va, cols)] = p
    curve = []
    chosen = None
    for t in cfg.threshold_grid:
        pred = _apply_threshold(classes, oof, t)
        covered = pred != UNKNOWN
        coverage = float(covered.mean())
        precision = float((pred[covered] == y[covered]).mean()) if covered.any() else 0.0
        curve.append({"threshold": float(t), "coverage": round(coverage, 4), "precision": round(precision, 4)})
        if chosen is None and covered.any() and precision >= cfg.target_precision:
            chosen = float(t)
    info = {"method": "grouped_cv", "target_precision": cfg.target_precision, "curve": curve}
    if chosen is None:
        chosen = float(cfg.threshold_grid[0])
        info["reason"] = "target precision not reached at any threshold; using the lowest"
    return chosen, info


def _metrics(y_true, y_pred, sessions, labels) -> dict:
    eval_labels = [l for l in labels if l != UNKNOWN]
    p, r, f, s = precision_recall_fscore_support(
        y_true, y_pred, labels=eval_labels, zero_division=0
    )
    covered = y_pred != UNKNOWN
    sess = pd.DataFrame({"s": sessions, "t": y_true, "p": y_pred})
    votes = sess.groupby("s").agg(t=("t", "first"), p=("p", lambda v: v.value_counts().idxmax()))
    return {
        "n_readings": int(len(y_true)),
        "n_sessions": int(sess["s"].nunique()),
        "accuracy": round(float((y_true == y_pred).mean()), 4),
        "macro_f1": round(float(f1_score(y_true, y_pred, labels=eval_labels, average="macro", zero_division=0)), 4),
        "coverage": round(float(covered.mean()), 4),
        "accuracy_when_not_abstaining": round(float((y_true[covered] == y_pred[covered]).mean()), 4) if covered.any() else None,
        "session_accuracy": round(float((votes["t"] == votes["p"]).mean()), 4),
        "per_class": {
            l: {"precision": round(float(p[i]), 4), "recall": round(float(r[i]), 4),
                "f1": round(float(f[i]), 4), "support": int(s[i])}
            for i, l in enumerate(eval_labels)
        },
    }


def _bootstrap_macro_f1(y_true, y_pred, sessions, labels, n: int, seed: int) -> Optional[list]:
    uniq = np.unique(sessions)
    if len(uniq) < 2 or n <= 0:
        return None
    rng = np.random.default_rng(seed)
    eval_labels = [l for l in labels if l != UNKNOWN]
    idx_by_s = {s: np.where(sessions == s)[0] for s in uniq}
    scores = []
    for _ in range(n):
        pick = rng.choice(uniq, size=len(uniq), replace=True)
        idx = np.concatenate([idx_by_s[s] for s in pick])
        scores.append(f1_score(y_true[idx], y_pred[idx], labels=eval_labels, average="macro", zero_division=0))
    return [round(float(np.percentile(scores, 2.5)), 4), round(float(np.percentile(scores, 97.5)), 4)]


def run(df_raw: pd.DataFrame, cfg: Optional[TrainConfig] = None, dataset_sha: str = "") -> Result:
    cfg = cfg or TrainConfig()
    df = prepare(df_raw, cfg)
    now = datetime.now(timezone.utc).isoformat(timespec="seconds")
    base_card = {
        "generated_at": now,
        "training_data": "real_labelled_sessions",
        "dataset_sha256_12": dataset_sha or None,
        "features": list(cfg.features),
        "config": {k: (list(v) if isinstance(v, tuple) else v) for k, v in cfg.__dict__.items()},
    }
    if df.empty or df["label"].nunique() < 2:
        card = {**base_card, "status": "insufficient_data",
                "message": "Need usable sessions from at least 2 classes.",
                "sessions_per_class": df.groupby("label")["session_id"].nunique().to_dict() if not df.empty else {}}
        return Result(card=card)

    feats = list(cfg.features)
    test_mask, split = split_rows(df, cfg)
    class_status = split["status"]
    floor = _gas_floor(df[~test_mask & ~split["dropped"]])
    df = add_floored(df, floor)
    te = df[test_mask]
    tr = df[~test_mask & ~split["dropped"]]
    te = te[~te["label"].isin(RULE_LABELS)]
    tr = tr[~tr["label"].isin(RULE_LABELS)]
    class_status = {k: v for k, v in class_status.items() if k not in RULE_LABELS}
    train_ids = set(tr.loc[tr["is_augmented"] == 0, "session_id"])
    test_ids = set(te["session_id"])
    X_tr, y_tr, g_tr = tr[feats].to_numpy(), tr["label"].to_numpy(), tr["session_id"].to_numpy()

    threshold, threshold_info = choose_threshold(X_tr, y_tr, g_tr, cfg)
    model = RandomForestClassifier(**RF_PARAMS).fit(X_tr, y_tr)
    version_src = (f"{dataset_sha}|{json.dumps(RF_PARAMS, sort_keys=True)}|{threshold}|{sorted(train_ids)}"
                   f"|{feats}|{cfg.time_block}|{cfg.refit_all}")
    model_version = "real-" + hashlib.sha256(version_src.encode()).hexdigest()[:10]

    card = {
        **base_card,
        "model_version": model_version,
        "algorithm": "RandomForestClassifier",
        "hyperparameters": {k: v for k, v in RF_PARAMS.items() if k != "n_jobs"},
        "classes": [str(c) for c in model.classes_],
        "rule_labels": {k: v for k, v in RULE_LABELS.items() if k in set(df["label"])},
        "abstain_threshold": threshold,
        "gas_floor": floor,
        "threshold_selection": threshold_info,
        "sessions_per_class": {k: v["sessions"] for k, v in class_status.items()},
        "class_status": class_status,
        "train": {"sessions": len(train_ids), "readings": int((tr["is_augmented"] == 0).sum()),
                  "augmented_rows": int((tr["is_augmented"] == 1).sum())},
        "test": {"sessions": len(test_ids), "readings": int(len(te)),
                 "session_ids": sorted(int(s) for s in test_ids)},
        "node_ids": sorted(int(n) for n in df["node_id"].dropna().unique()) if "node_id" in df else [],
        "date_range": [str(df["session_started_at"].min()), str(df["session_started_at"].max())],
    }

    if te.empty or te["label"].nunique() < 2:
        card.update(status="insufficient_data",
                    message="Not enough sessions to hold out a test set for at least 2 classes.",
                    evaluation=None)
        return Result(card=card, model=model, report_md=render_report(card))

    X_te, y_te, g_te = te[feats].to_numpy(), te["label"].to_numpy().astype(object), te["session_id"].to_numpy()
    pred = _apply_threshold(model.classes_, model.predict_proba(X_te), threshold)
    majority = pd.Series(y_tr).value_counts().idxmax()
    base_pred = np.full(len(y_te), majority, dtype=object)

    labels = sorted(set(y_te) | set(pred) - {UNKNOWN}) + ([UNKNOWN] if (pred == UNKNOWN).any() else [])
    cm = confusion_matrix(y_te, pred, labels=labels)
    rf_metrics = _metrics(y_te, pred, g_te, labels)
    rf_metrics["macro_f1_ci95"] = _bootstrap_macro_f1(y_te, pred, g_te, labels, cfg.bootstrap, cfg.seed)

    card.update(
        status="validated",
        message=("Metrics are on held-out data: for a class with two or more sessions, whole sessions "
                 "not used in training; for a class with one session, the last block of that session."
                 if any(v.get("method") == "time_block" for v in class_status.values()) else
                 "Metrics are on held-out sessions recorded after the training sessions of each class."),
        evaluation={
            "model": rf_metrics,
            "baseline_majority_class": {"predicts": str(majority), **_metrics(y_te, base_pred, g_te, labels)},
            "confusion_matrix": {"labels": labels, "rows_true_cols_pred": cm.tolist()},
        },
    )
    served = df[~split["dropped"] | (df["is_augmented"] == 1)] if cfg.refit_all else tr
    if cfg.refit_all:
        card["gas_floor"] = _gas_floor(served)
        served = add_floored(served, card["gas_floor"])
        served = served[~served["label"].isin(RULE_LABELS)]
        model = RandomForestClassifier(**RF_PARAMS).fit(served[feats].to_numpy(), served["label"].to_numpy())
        card["served_model"] = ("Refitted on every row (train and test) after the evaluation above; "
                                "the metrics describe the same recipe trained on the training rows only.")
    if not cfg.refit_all:
        served = served[~served["label"].isin(RULE_LABELS)]
    card.update(_envelope(served, feats))
    return Result(card=card, model=model, report_md=render_report(card))


def _envelope(df: pd.DataFrame, feats: list, margin: float = 0.10) -> dict:
    """Feature ranges of the real rows the served model saw (the service refuses beyond them)."""
    real = df[df["is_augmented"] == 0]
    out = {}
    raw = {"mq2_floored": "mq2", "mq135_floored": "mq135"}
    for name in dict.fromkeys(raw.get(f, f) for f in feats):
        if name.endswith("_ratio"):
            continue
        lo, hi = float(df[name].min()), float(df[name].max())
        pad = margin * (hi - lo)
        out[name] = [round(lo - pad, 2), round(hi + pad, 2)]
    pm_max = {str(l): {"pm2_5": round(float(g["pm2_5"].max()), 2), "pm10": round(float(g["pm10"].max()), 2)}
              for l, g in real.groupby("label")}
    return {"feature_ranges": out, "class_pm_max": pm_max}


# ── Reporting ─────────────────────────────────────────────────────────────────

def render_report(card: dict) -> str:
    lines = [f"# Source classifier evaluation – {card.get('model_version', 'n/a')}", "",
             f"Status: **{card['status']}**. {card.get('message', '')}", "",
             f"Generated {card['generated_at']}; dataset sha256 {card.get('dataset_sha256_12')}.", "",
             "## Sessions per class", "", "| Class | Sessions | Evaluated |", "| --- | --- | --- |"]
    for label, st in sorted(card.get("class_status", {}).items()):
        how = ("yes" + (" (time block: " + st["reason"] + ")" if st.get("method") == "time_block" else "")
               if st["evaluated"] else "no – " + st.get("reason", ""))
        lines.append(f"| {label} | {st['sessions']} | {how} |")
    ev = card.get("evaluation")
    if ev:
        m, b = ev["model"], ev["baseline_majority_class"]
        ci = m.get("macro_f1_ci95")
        lines += ["", "## Held-out results", "",
                  f"Test set: {m['n_sessions']} sessions, {m['n_readings']} readings. "
                  f"Abstain threshold {card['abstain_threshold']}.", "",
                  "| Metric | Random forest | Majority baseline |", "| --- | --- | --- |",
                  f"| Macro F1 | {m['macro_f1']}" + (f" (95% CI {ci[0]}–{ci[1]})" if ci else "") + f" | {b['macro_f1']} |",
                  f"| Reading accuracy | {m['accuracy']} | {b['accuracy']} |",
                  f"| Session accuracy (majority vote) | {m['session_accuracy']} | {b['session_accuracy']} |",
                  f"| Coverage (not abstaining) | {m['coverage']} | {b['coverage']} |",
                  "", "## Confusion matrix (rows = true, columns = predicted, reading counts)", ""]
        labels = ev["confusion_matrix"]["labels"]
        lines.append("| true \\ pred | " + " | ".join(labels) + " |")
        lines.append("| --- " * (len(labels) + 1) + "|")
        for l, row in zip(labels, ev["confusion_matrix"]["rows_true_cols_pred"]):
            lines.append(f"| {l} | " + " | ".join(str(v) for v in row) + " |")
        lines += ["", "## Per class", "", "| Class | Precision | Recall | F1 | Support |", "| --- | --- | --- | --- | --- |"]
        for l, v in m["per_class"].items():
            lines.append(f"| {l} | {v['precision']} | {v['recall']} | {v['f1']} | {v['support']} |")
    return "\n".join(lines) + "\n"


def write_outputs(result: Result, out_dir: Path, promote: bool = False, node_model: Optional[int] = None) -> dict:
    out_dir.mkdir(parents=True, exist_ok=True)
    version = result.card.get("model_version", "none")
    paths = {}
    if result.model is not None:
        model_path = out_dir / f"model_{version}.pkl"
        joblib.dump(result.model, model_path)
        result.card["model_sha256_12"] = hashlib.sha256(model_path.read_bytes()).hexdigest()[:12]
        paths["model"] = str(model_path)
    card_path = out_dir / f"model_card_{version}.json"
    card_path.write_text(json.dumps(result.card, indent=2, default=str), encoding="utf-8")
    paths["card"] = str(card_path)
    if result.report_md:
        report_path = out_dir / f"eval_{version}.md"
        report_path.write_text(result.report_md, encoding="utf-8")
        paths["report"] = str(report_path)

    if promote:
        if result.card.get("status") != "validated" or result.model is None:
            raise SystemExit("Refusing to promote: the model has no held-out evaluation.")
        dest = ML_DIR if node_model is None else ML_DIR / "node_models" / f"node_{node_model}"
        dest.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(paths["model"], dest / "model.pkl")
        shutil.copyfile(card_path, dest / "model_card.json")
        paths["promoted"] = str(dest)
    return paths


def main(argv=None) -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--csv", required=True, type=Path, help="labelled dataset CSV from /api/v1/classifier/dataset.csv")
    ap.add_argument("--out", type=Path, default=Path("reports"))
    ap.add_argument("--promote", action="store_true", help="copy model + card into app/ml/ for serving")
    ap.add_argument("--trim", type=int, default=TrainConfig.trim)
    ap.add_argument("--test-per-class", type=int, default=TrainConfig.test_per_class)
    ap.add_argument("--min-train-per-class", type=int, default=TrainConfig.min_train_per_class)
    ap.add_argument("--min-readings", type=int, default=TrainConfig.min_readings)
    ap.add_argument("--features", default=",".join(FEATURE_NAMES), help="comma-separated, from " + ",".join(ALL_FEATURE_NAMES))
    ap.add_argument("--holdout-sessions", default="", help="comma-separated session ids to test on")
    ap.add_argument("--augmented-extra", type=Path, nargs="*", default=[], help="more training-only row files")
    ap.add_argument("--augmented", type=Path, help="training-only rows (is_augmented = 1)")
    ap.add_argument("--time-block", type=float, default=0.0)
    ap.add_argument("--refit-all", action="store_true")
    ap.add_argument("--node-model", type=int, help="promote as the model for this node id")
    ap.add_argument("--summary", default="", help="one-paragraph description of the training data, stored in the card")
    args = ap.parse_args(argv)

    logging.basicConfig(level=logging.INFO, format="%(levelname)s %(message)s")
    feats = tuple(f.strip() for f in args.features.split(",") if f.strip())
    unknown = set(feats) - set(ALL_FEATURE_NAMES)
    if unknown:
        raise SystemExit(f"Unknown features: {sorted(unknown)}")
    raw = args.csv.read_bytes()
    df = pd.read_csv(args.csv)
    for extra in ([args.augmented] if args.augmented else []) + list(args.augmented_extra):
        raw += extra.read_bytes()
        df = pd.concat([df, pd.read_csv(extra)], ignore_index=True)
    cfg = TrainConfig(trim=args.trim, test_per_class=args.test_per_class,
                      min_train_per_class=args.min_train_per_class, min_readings=args.min_readings,
                      features=feats, time_block=args.time_block, refit_all=args.refit_all,
                      holdout_sessions=tuple(int(x) for x in args.holdout_sessions.split(",") if x.strip()))
    result = run(df, cfg, dataset_sha=hashlib.sha256(raw).hexdigest()[:12])
    if args.summary:
        result.card["training_data_summary"] = args.summary
    paths = write_outputs(result, args.out, promote=args.promote, node_model=args.node_model)
    print(result.report_md or json.dumps(result.card, indent=2))
    print(json.dumps(paths, indent=2))


if __name__ == "__main__":
    main()
