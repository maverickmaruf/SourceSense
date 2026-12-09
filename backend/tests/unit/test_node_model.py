"""Node 30's own model (trained on the 2026-12-09 room recordings) and the split rules behind it."""
import json

import numpy as np
import pandas as pd

from app.ml import train_real
from app.ml.train_real import TrainConfig
from app.services.classifier import classify, get_node_bundle

MQ7_DEAD = {"mq7": "failed_read"}


def _n30(pm1, pm25, pm10, mq2, mq135, rh=50.0, node_id=30):
    return classify(pm25, pm10, mq2, 0.0, mq135, rh, dict(MQ7_DEAD), pm1_0=pm1, node_id=node_id)


def test_node_30_has_its_own_validated_model():
    model, card = get_node_bundle(30)
    assert card["status"] == "validated"
    assert "mq7" not in card["features"] and "humidity" not in card["features"]


def test_dead_mq7_is_not_a_refusal_for_node_30():
    r = _n30(218, 330, 376, 63, 7)          # room haze, 2026-12-10 01:25 local
    assert r["label"] == "regional_haze" and r["node_model"]


def test_coil_smoke_on_haze_is_waste_burning():
    assert _n30(100, 145, 166, 150, 80)["label"] == "waste_burning"


def test_powder_is_dust_and_closed_box_is_clean():
    assert _n30(500, 1000, 1500, 120, 15)["label"] == "construction_dust"
    assert _n30(11, 16, 18, 60, 3)["label"] == "clean"


def test_missing_pm1_is_stated_not_guessed():
    r = _n30(None, 145, 166, 150, 80)
    assert r["label"] == "unknown" and "PM1.0" in r["abstain_reason"]


def test_other_nodes_keep_the_reference_model():
    r = classify(156, 175, 37, 71, 6, 49, {}, node_id=7)
    assert "node_model" not in r


def _sessions():
    rows = []
    sigs = {1: ("a", 10), 2: ("b", 50), 3: ("b", 52)}
    for sid, (label, level) in sigs.items():
        for i in range(60):
            rows.append(dict(session_id=sid, label=label, node_id=30, seq_in_session=i,
                             session_started_at=f"2026-12-09T0{sid}:00:00", pm1_0=level * .7, pm2_5=level,
                             pm10=level * 1.1, mq2=50, mq7=0, mq135=5, humidity=50,
                             quality_flags=json.dumps(MQ7_DEAD), is_augmented=0))
    return pd.DataFrame(rows)


def test_single_session_class_is_tested_on_its_last_block():
    cfg = TrainConfig(features=("pm2_5", "mq2"), trim=0, test_per_class=1, min_train_per_class=1,
                      time_block=0.3, time_block_gap=5)
    df = train_real.prepare(_sessions(), cfg)
    test, split = train_real.split_rows(df, cfg)
    a = df[df["session_id"] == 1]
    assert split["status"]["a"]["method"] == "time_block"
    assert test[a.index].sum() == 18 and split["dropped"][a.index].sum() == 5
    assert a.loc[test[a.index], "seq_in_session"].min() > a.loc[~test[a.index] & ~split["dropped"][a.index], "seq_in_session"].max()
    assert set(df.loc[test & (df["label"] == "b"), "session_id"]) == {3}


def test_augmented_rows_from_test_readings_are_dropped():
    base = _sessions()
    aug = pd.DataFrame([
        dict(session_id=1, label="a", node_id=30, pm1_0=7, pm2_5=10, pm10=11, mq2=90, mq7=0, mq135=40,
             humidity=50, quality_flags="{}", is_augmented=1, source_session_id=1, source_seq=s,
             base_session_id=2, base_seq=3)
        for s in (2, 59)])
    cfg = TrainConfig(features=("pm2_5", "mq2"), trim=0, test_per_class=1, min_train_per_class=1, time_block=0.3)
    df = train_real.prepare(pd.concat([base, aug], ignore_index=True), cfg)
    test, split = train_real.split_rows(df, cfg)
    augd = df[df["is_augmented"] == 1]
    assert not test[augd.index].any()
    kept = augd[~split["dropped"][augd.index]]
    assert list(kept["source_seq"]) == [2]       # the one built from reading 59 (test block) is gone
