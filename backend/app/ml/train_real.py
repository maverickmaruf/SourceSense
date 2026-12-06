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

from app.ml.features import FEATURE_NAMES, build_feature_vector

logger = logging.getLogger(__name__)

ML_DIR = Path(__file__).parent
UNKNOWN = "unknown"
FAILED = "failed_read"
MQ_COLUMNS = ("mq2", "mq7", "mq135")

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
    df["flags"] = df["quality_flags"].map(_flags) if "quality_flags" in df else [{}] * len(df)
    bad = df["flags"].map(lambda f: any(f.get(k) == FAILED for k in ("pm10",) + MQ_COLUMNS))
    df = df[~bad]

    df = df.sort_values(["session_id", "seq_in_session"])
    pos = df.groupby("session_id").cumcount()
    size = df.groupby("session_id")["seq_in_session"].transform("size")
    df = df[(pos >= cfg.trim) & (pos < size - cfg.trim)]

    counts = df.groupby("session_id")["seq_in_session"].transform("size")
    df = df[counts >= cfg.min_readings].copy()

    feats = [
        build_feature_vector(
            pm2_5=r.pm2_5, pm10=r.pm10, mq2=r.mq2, mq7=r.mq7, mq135=r.mq135,
            humidity=r.humidity if pd.notna(r.humidity) else 60.0,
        )
        for r in df.itertuples()
    ]
    feat_df = pd.DataFrame(np.vstack(feats) if feats else np.empty((0, len(FEATURE_NAMES))),
                           columns=FEATURE_NAMES, index=df.index)
    return pd.concat([df, feat_df], axis=1)


def split_sessions(df: pd.DataFrame, cfg: TrainConfig) -> tuple[set, set, dict]:
    """Hold out the latest sessions of each class. Returns train ids, test ids, per-class status."""
    sessions = (
        df.groupby("session_id")
        .agg(label=("label", "first"), started_at=("session_started_at", "first"))
        .reset_index()
        .sort_values("started_at")
    )
    train, test, status = set(), set(), {}
    for label, group in sessions.groupby("label"):
        ids = list(group["session_id"])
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
        "features": list(FEATURE_NAMES),
        "config": {k: (list(v) if isinstance(v, tuple) else v) for k, v in cfg.__dict__.items()},
    }
    if df.empty or df["label"].nunique() < 2:
        card = {**base_card, "status": "insufficient_data",
                "message": "Need usable sessions from at least 2 classes.",
                "sessions_per_class": df.groupby("label")["session_id"].nunique().to_dict() if not df.empty else {}}
        return Result(card=card)

    train_ids, test_ids, class_status = split_sessions(df, cfg)
    tr = df[df["session_id"].isin(train_ids)]
    te = df[df["session_id"].isin(test_ids)]
    X_tr, y_tr, g_tr = tr[list(FEATURE_NAMES)].to_numpy(), tr["label"].to_numpy(), tr["session_id"].to_numpy()

    threshold, threshold_info = choose_threshold(X_tr, y_tr, g_tr, cfg)
    model = RandomForestClassifier(**RF_PARAMS).fit(X_tr, y_tr)
    version_src = f"{dataset_sha}|{json.dumps(RF_PARAMS, sort_keys=True)}|{threshold}|{sorted(train_ids)}"
    model_version = "real-" + hashlib.sha256(version_src.encode()).hexdigest()[:10]

    card = {
        **base_card,
        "model_version": model_version,
        "algorithm": "RandomForestClassifier",
        "hyperparameters": {k: v for k, v in RF_PARAMS.items() if k != "n_jobs"},
        "classes": [str(c) for c in model.classes_],
        "abstain_threshold": threshold,
        "threshold_selection": threshold_info,
        "sessions_per_class": {k: v["sessions"] for k, v in class_status.items()},
        "class_status": class_status,
        "train": {"sessions": len(train_ids), "readings": int(len(tr))},
        "test": {"sessions": len(test_ids), "readings": int(len(te)),
                 "session_ids": sorted(int(s) for s in test_ids)},
        "date_range": [str(df["session_started_at"].min()), str(df["session_started_at"].max())],
    }

    if te.empty or te["label"].nunique() < 2:
        card.update(status="insufficient_data",
                    message="Not enough sessions to hold out a test set for at least 2 classes.",
                    evaluation=None)
        return Result(card=card, model=model, report_md=render_report(card))

    X_te, y_te, g_te = te[list(FEATURE_NAMES)].to_numpy(), te["label"].to_numpy().astype(object), te["session_id"].to_numpy()
    pred = _apply_threshold(model.classes_, model.predict_proba(X_te), threshold)
    majority = pd.Series(y_tr).value_counts().idxmax()
    base_pred = np.full(len(y_te), majority, dtype=object)

    labels = sorted(set(y_te) | set(pred) - {UNKNOWN}) + ([UNKNOWN] if (pred == UNKNOWN).any() else [])
    cm = confusion_matrix(y_te, pred, labels=labels)
    rf_metrics = _metrics(y_te, pred, g_te, labels)
    rf_metrics["macro_f1_ci95"] = _bootstrap_macro_f1(y_te, pred, g_te, labels, cfg.bootstrap, cfg.seed)

    card.update(
        status="validated",
        message="Metrics are on held-out sessions recorded after the training sessions of each class.",
        evaluation={
            "model": rf_metrics,
            "baseline_majority_class": {"predicts": str(majority), **_metrics(y_te, base_pred, g_te, labels)},
            "confusion_matrix": {"labels": labels, "rows_true_cols_pred": cm.tolist()},
        },
    )
    return Result(card=card, model=model, report_md=render_report(card))


# ── Reporting ─────────────────────────────────────────────────────────────────

def render_report(card: dict) -> str:
    lines = [f"# Source classifier evaluation – {card.get('model_version', 'n/a')}", "",
             f"Status: **{card['status']}**. {card.get('message', '')}", "",
             f"Generated {card['generated_at']}; dataset sha256 {card.get('dataset_sha256_12')}.", "",
             "## Sessions per class", "", "| Class | Sessions | Evaluated |", "| --- | --- | --- |"]
    for label, st in sorted(card.get("class_status", {}).items()):
        lines.append(f"| {label} | {st['sessions']} | {'yes' if st['evaluated'] else 'no – ' + st.get('reason', '')} |")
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


def write_outputs(result: Result, out_dir: Path, promote: bool = False) -> dict:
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
        shutil.copyfile(paths["model"], ML_DIR / "model.pkl")
        shutil.copyfile(card_path, ML_DIR / "model_card.json")
        paths["promoted"] = True
    return paths


def main(argv=None) -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--csv", required=True, type=Path, help="labelled dataset CSV from /api/v1/classifier/dataset.csv")
    ap.add_argument("--out", type=Path, default=Path("reports"))
    ap.add_argument("--promote", action="store_true", help="copy model + card into app/ml/ for serving")
    ap.add_argument("--trim", type=int, default=TrainConfig.trim)
    ap.add_argument("--test-per-class", type=int, default=TrainConfig.test_per_class)
    args = ap.parse_args(argv)

    logging.basicConfig(level=logging.INFO, format="%(levelname)s %(message)s")
    raw = args.csv.read_bytes()
    df = pd.read_csv(args.csv)
    cfg = TrainConfig(trim=args.trim, test_per_class=args.test_per_class)
    result = run(df, cfg, dataset_sha=hashlib.sha256(raw).hexdigest()[:12])
    paths = write_outputs(result, args.out, promote=args.promote)
    print(result.report_md or json.dumps(result.card, indent=2))
    print(json.dumps(paths, indent=2))


if __name__ == "__main__":
    main()
