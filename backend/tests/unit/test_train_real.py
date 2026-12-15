"""Training/evaluation pipeline: session-level hold-out, abstention, reporting."""
import json

import numpy as np
import pandas as pd
import pytest

from app.ml import train_real
from app.ml.train_real import TrainConfig

# Test fixture only: distinct per-class signatures to exercise the pipeline.
SIGNATURES = {
    "clean": dict(pm2_5=5, pm10=8, mq2=90, mq7=70, mq135=80, humidity=55),
    "vehicle_combustion": dict(pm2_5=45, pm10=110, mq2=350, mq7=600, mq135=250, humidity=50),
    "construction_dust": dict(pm2_5=15, pm10=150, mq2=200, mq7=100, mq135=150, humidity=50),
    "waste_burning": dict(pm2_5=80, pm10=120, mq2=600, mq7=300, mq135=500, humidity=45),
}


def make_dataset(sessions_per_class=5, readings=60, seed=0, failed_every=0):
    rng = np.random.default_rng(seed)
    rows, sid = [], 0
    for day in range(sessions_per_class):
        for label, sig in SIGNATURES.items():
            sid += 1
            for i in range(readings):
                flags = {"mq7": "failed_read"} if failed_every and i % failed_every == 0 else {}
                rows.append({
                    "session_id": sid, "label": label, "node_id": 30,
                    "session_started_at": f"2026-12-{day + 1:02d}T10:{sid:02d}:00",
                    "seq_in_session": i,
                    **{k: v * rng.normal(1, 0.08) for k, v in sig.items()},
                    "quality_flags": json.dumps(flags),
                })
    return pd.DataFrame(rows)


def test_test_sessions_are_latest_and_disjoint():
    df = train_real.prepare(make_dataset(), TrainConfig())
    train, test, status = train_real.split_sessions(df, TrainConfig())
    assert train.isdisjoint(test)
    assert len(test) == 2 * len(SIGNATURES)
    starts = df.groupby("session_id")["session_started_at"].first()
    labels = df.groupby("session_id")["label"].first()
    for label in SIGNATURES:
        tr = starts[[s for s in train if labels[s] == label]]
        te = starts[[s for s in test if labels[s] == label]]
        assert tr.max() < te.min()
    assert all(v["evaluated"] for v in status.values())


def test_trim_and_failed_reads_dropped():
    cfg = TrainConfig(trim=5)
    df = train_real.prepare(make_dataset(readings=40, failed_every=10), cfg)
    per_session = df.groupby("session_id").size()
    # 40 readings - 10 trimmed (5 each edge) - failed reads inside the window
    assert per_session.max() <= 30
    assert not df["flags"].map(lambda f: f.get("mq7") == "failed_read").any()


def test_run_produces_validated_card_with_confusion_matrix():
    result = train_real.run(make_dataset(), TrainConfig(bootstrap=50), dataset_sha="abc")
    card = result.card
    assert card["status"] == "validated"
    ev = card["evaluation"]
    labels = ev["confusion_matrix"]["labels"]
    cm = np.array(ev["confusion_matrix"]["rows_true_cols_pred"])
    assert cm.shape == (len(labels), len(labels))
    assert cm.sum() == ev["model"]["n_readings"] == card["test"]["readings"]
    assert ev["model"]["macro_f1"] > ev["baseline_majority_class"]["macro_f1"]
    assert card["model_version"].startswith("real-")
    assert "Confusion matrix" in result.report_md


def test_class_with_too_few_sessions_is_not_evaluated():
    df = make_dataset()
    keep_one = df[(df["label"] != "construction_dust") | (df["session_id"] == df[df["label"] == "construction_dust"]["session_id"].min())]
    card = train_real.run(keep_one, TrainConfig(bootstrap=0)).card
    assert card["class_status"]["construction_dust"]["evaluated"] is False
    assert "construction_dust" not in card["evaluation"]["model"]["per_class"] or \
        card["evaluation"]["model"]["per_class"]["construction_dust"]["support"] == 0


def test_clean_is_a_rule_not_a_model_class():
    """AQI <= 50 is labelled clean by rule, so the model only learns sources."""
    card = train_real.run(make_dataset(), TrainConfig(bootstrap=0)).card
    assert "clean" not in card["classes"]
    assert "clean" in card["rule_labels"]
    assert "clean" not in card["class_status"]


def test_insufficient_data():
    df = make_dataset(sessions_per_class=1)
    card = train_real.run(df[df["label"] == "clean"], TrainConfig()).card
    assert card["status"] == "insufficient_data"


def test_promote_refuses_unvalidated(tmp_path):
    df = make_dataset(sessions_per_class=2)
    result = train_real.run(df, TrainConfig(test_per_class=2, min_train_per_class=2))
    assert result.card["status"] == "insufficient_data"
    with pytest.raises(SystemExit):
        train_real.write_outputs(result, tmp_path, promote=True)
