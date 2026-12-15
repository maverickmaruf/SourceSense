"""
SourceSense – Source Classifier Service.

Uses a RandomForestClassifier (scikit-learn) trained on rows built from public
open data: real hourly Dhaka PM2.5 (US Embassy monitor), Dhaka PM10/PM2.5
ratios (DoE CAMS) and a gas-sensor response law from the UCI Air Quality set.
See app/ml/train_classifier.py and app/ml/reference_data/SOURCES.md.

Labels:
  construction_dust    – coarse mineral particles, high PM10/PM2.5 ratio
  vehicle_combustion   – elevated MQ7 (CO), MQ2 (smoke), fine PM
  waste_burning        – MQ2 (smoke) + MQ135 (VOCs) elevated, mixed PM
  industrial_emissions – extreme MQ135 (NH3/VOCs), high fine PM
  humid_haze           – high humidity, moderate fine PM, low gas activity
  regional_haze        – high fine PM with quiet gas sensors (city-wide haze)
  clean                – low PM, low gas activity

Feature vector (7 features):
  [pm10_pm25_ratio, pm2_5, pm10, MQ2, MQ7, MQ135, humidity]
"""
import os
import logging
from pathlib import Path
from typing import Optional

import numpy as np
import joblib

logger = logging.getLogger(__name__)

MODEL_PATH = Path(__file__).parent.parent / "ml" / "model.pkl"

LABELS = [
    "construction_dust",
    "vehicle_combustion",
    "waste_burning",
    "industrial_emissions",
    "humid_haze",
    "regional_haze",
    "clean",
]

from app.ml.features import FEATURE_NAMES, RATIO_UNDEFINED_SENTINEL, build_feature_vector as _build_feature_vector

# MQ channels are sent on a 10-bit scale (ESP32 12-bit ADC / 4).
MQ_SATURATED = 1015.0   # ADC at full scale: output above the ADC input range
# ~0 V: module unplugged, heater off, or broken wire. One 10-bit count is about
# 3 mV, so only a reading of about 0 is treated as no signal. Low but non-zero
# readings are real: node 30's MQ-135 sits at 6-40 in clean-gas conditions.
MQ_DEAD = 1.0
ENVELOPE_MARGIN = 0.10  # tolerance outside the training range, as a share of its span
CLASS_PM_FACTOR = 2.0   # PM more than this times the clean class's training max
_PRETTY = {"pm2_5": "PM2.5", "pm10": "PM10", "mq2": "MQ2", "mq7": "MQ7", "mq135": "MQ135", "humidity": "humidity"}

MODEL_CARD_PATH = MODEL_PATH.parent / "model_card.json"
# Models trained on one node's own labelled recordings (app.ml.train_real
# --promote --node-model ID): node_models/node_<ID>/model.pkl + model_card.json.
# Readings from that node use it; every other node uses the reference model.
NODE_MODELS_DIR = MODEL_PATH.parent / "node_models"
_node_bundles: dict = {}


def load_or_train_model():
    """Load persisted model or train a new one from the reference data."""
    if MODEL_PATH.exists():
        try:
            model = joblib.load(MODEL_PATH)
            logger.info("Classifier loaded from %s", MODEL_PATH)
            return model
        except Exception as e:
            logger.warning("Could not load model (%s), retraining…", e)

    logger.info("Training classifier from the reference data…")
    from app.ml.train_classifier import train_and_save
    model = train_and_save(MODEL_PATH)
    return model


_model = None
_model_card = None


def get_model():
    global _model
    if _model is None:
        _model = load_or_train_model()
    return _model


def _file_hash(path: Path) -> Optional[str]:
    import hashlib
    if not path.exists():
        return None
    return hashlib.sha256(path.read_bytes()).hexdigest()[:12]


def get_model_card() -> dict:
    """
    Describe the model in production and how (or whether) it was validated.

    The card written next to model.pkl (by `python -m app.ml.train_classifier`
    or `python -m app.ml.train_real --promote`) is served as is when its hash
    matches the model file. Without one, the model is of unknown provenance and is reported as
    unvalidated: no accuracy number is claimed for it.
    """
    global _model_card
    if _model_card is not None:
        return _model_card
    import json
    card = None
    if MODEL_CARD_PATH.exists():
        try:
            card = json.loads(MODEL_CARD_PATH.read_text(encoding="utf-8"))
        except Exception as e:  # pragma: no cover
            logger.warning("Could not read model card (%s)", e)
    if card is None or card.get("model_sha256_12") != _file_hash(MODEL_PATH):
        model = get_model()
        card = {
            "status": "unvalidated",
            "training_data": "unknown",
            "model_version": _file_hash(MODEL_PATH) or "untrained",
            "model_sha256_12": _file_hash(MODEL_PATH),
            "classes": [str(c) for c in model.classes_],
            "message": (
                "No model card matches this model file, so its training data cannot be "
                "stated. Retrain with `python -m app.ml.train_classifier`."
            ),
            "evaluation": None,
        }
    _model_card = card
    return card


_envelope = None
_twins: dict = {}


def get_training_envelope() -> dict:
    """
    Per-feature and per-class value ranges of the data the model learned from.

    A random forest cannot extrapolate: outside these ranges its vote is not
    evidence about the source. A promoted real-data model card may carry its
    own `feature_ranges`; otherwise the training rows are regenerated
    (deterministic, a few thousand rows) and measured.
    """
    global _envelope
    if _envelope is not None:
        return _envelope
    card = get_model_card()
    if card.get("feature_ranges"):
        _envelope = {"features": card["feature_ranges"], "classes": card.get("class_pm_max", {})}
        return _envelope
    from app.ml.train_classifier import generate_training_data
    X, y = generate_training_data()
    feats = {}
    for i, name in enumerate(FEATURE_NAMES):
        if name == "pm10_pm25_ratio":
            continue
        lo, hi = float(X[:, i].min()), float(X[:, i].max())
        pad = ENVELOPE_MARGIN * (hi - lo)
        feats[name] = [round(lo - pad, 2), round(hi + pad, 2)]
    classes = {}
    for label in sorted(set(y)):
        rows = X[y == label]
        classes[str(label)] = {"pm2_5": float(rows[:, 1].max()), "pm10": float(rows[:, 2].max())}
    _envelope = {"features": feats, "classes": classes}
    return _envelope


def get_node_bundle(node_id: Optional[int]) -> Optional[tuple]:
    """(model, card) trained for this node, or None. A card whose hash does not match its model is ignored."""
    if node_id is None:
        return None
    if node_id not in _node_bundles:
        import json
        d = NODE_MODELS_DIR / f"node_{int(node_id)}"
        bundle = None
        if (d / "model.pkl").exists() and (d / "model_card.json").exists():
            try:
                card = json.loads((d / "model_card.json").read_text(encoding="utf-8"))
                if card.get("model_sha256_12") == _file_hash(d / "model.pkl"):
                    bundle = (joblib.load(d / "model.pkl"), card)
                else:
                    logger.warning("Node %s model card does not match its model file; not used", node_id)
            except Exception as e:  # pragma: no cover
                logger.warning("Could not load node %s model (%s)", node_id, e)
        _node_bundles[node_id] = bundle
    return _node_bundles[node_id]


def get_node_model_card(node_id: int) -> Optional[dict]:
    bundle = get_node_bundle(node_id)
    return bundle[1] if bundle else None


def _classify_node(model, card: dict, pm1_0, pm2_5, pm10, mq_vals: dict, humidity, quality_flags: dict,
                   gas_background: Optional[dict] = None) -> dict:
    """
    Classify with a node's own model. It reads only the columns its card lists,
    so a channel it was trained without (node 30's dead MQ-7, or humidity) is
    not a reason to refuse. Same guards as the reference path: saturated or
    unusable channels the model needs, values outside the training range, and
    a 'clean' vote with PM far above the clean recordings.
    """
    from app.ml.features import named_features
    feats = list(card["features"])
    needed_mq = {k for k in mq_vals if k in feats or f"{k}_floored" in feats or f"{k}_rise" in feats}
    usable, unusable, saturated = split_mq_channels({k: mq_vals[k] for k in needed_mq}, quality_flags)
    # A floored channel reading ~0 is inside its no-source band (node 30's MQ-135
    # sat at 0-0.3 in room air after the box test), so it is used as "no gas
    # source", with a note: a dead sensor would read the same.
    notes = []
    for k in list(unusable):
        if ((f"{k}_floored" in feats or f"{k}_rise" in feats)
                and quality_flags.get(k) != "failed_read" and mq_vals.get(k) is not None):
            notes.append(f"{_PRETTY[k]} reads about 0 (below the ADC range), taken as no gas source")
            del unusable[k]
    problems = list(saturated) + list(unusable.values())
    if "pm1_pm25_ratio" in feats and pm1_0 is None:
        problems.append("no PM1.0 in this sample (the model uses the PM1/PM2.5 share)")
    if ("pm10" in feats or "pm10_pm25_ratio" in feats) and pm10 is None:
        problems.append("no usable PM10 in this sample")
    if "humidity" in feats and humidity is None:
        problems.append("no humidity in this sample (DHT22)")
    env = card.get("feature_ranges") or {}
    for name, val in {"pm2_5": pm2_5, "pm10": pm10, "humidity": humidity, **usable}.items():
        if val is None or name not in env:
            continue
        lo, hi = env[name]
        if val > hi:
            problems.append(f"{_PRETTY[name]} {val:.0f} is above the training range (max {hi:.0f})")
        elif val < lo:
            problems.append(f"{_PRETTY[name]} {val:.0f} is below the training range (min {lo:.0f})")
    if problems:
        return _abstain("Source not judged: " + "; ".join(problems) + ".", card, input_problems=problems)

    values = named_features(pm1_0, pm2_5, pm10, mq_vals.get("mq2", 0.0), mq_vals.get("mq7", 0.0),
                            mq_vals.get("mq135", 0.0), humidity, card.get("gas_floor"), gas_background)
    learning = [f for f in feats if f.endswith("_rise") and values.get(f) is None]
    if learning:
        # No background yet (fresh start, under ~1 min of history): a rise
        # cannot be measured, so it is taken as 0 and said so.
        for f in learning:
            values[f] = 0.0
        n = (gas_background or {}).get("n", 0)
        notes.append(f"gas background still being learned ({n} readings so far); gas rise taken as 0")
    x = np.array([[values[f] for f in feats]], dtype=np.float64)
    proba = model.predict_proba(x)[0]
    i = int(np.argmax(proba))
    confidence = round(float(proba[i]), 4)
    probs = {str(c): round(float(p), 4) for c, p in zip(model.classes_, proba)}
    threshold = float(card.get("abstain_threshold") or 0.30)
    if confidence < threshold:
        top = sorted(probs.items(), key=lambda kv: -kv[1])[:2] + [("none", 0.0)]
        return _abstain(
            f"Still identifying the source: best match {top[0][0].replace('_', ' ')} at {top[0][1]:.0%}, "
            f"next {top[1][0].replace('_', ' ')} at {top[1][1]:.0%} (needs {threshold:.0%}).",
            card, confidence=confidence, all_probabilities=probs)
    label = str(model.classes_[i])
    cap = (card.get("class_pm_max") or {}).get("clean", {}) if label == "clean" else {}
    for key, val in (("pm2_5", pm2_5), ("pm10", pm10)):
        if cap.get(key) and val is not None and val > CLASS_PM_FACTOR * cap[key]:
            return _abstain(
                f"Still identifying the source: the model leans to clean, but {_PRETTY[key]} {val:.0f} is far above "
                f"the clean recordings (max {cap[key]:.0f}).",
                card, confidence=confidence, all_probabilities=probs)
    return {
        "label": label,
        "confidence": confidence,
        "model_version": card.get("model_version"),
        "validated": card.get("status") == "validated",
        "pm_ratio_used": values["pm10_pm25_ratio"] != RATIO_UNDEFINED_SENTINEL,
        "all_probabilities": probs,
        "node_model": True,
        "features_used": feats,
        **({"gas_rise": {f[:-5]: round(values[f], 3) for f in feats if f.endswith("_rise")}}
           if any(f.endswith("_rise") for f in feats) else {}),
        **({"input_notes": notes} if notes else {}),
    }


def _get_twin(dropped: tuple[str, ...]):
    """
    Same training rows and forest settings, without the `dropped` feature
    columns (a failed DHT22, or an MQ channel that reads 0). Used only while
    the deployed model is the reference-data one: a smaller honest model
    instead of refusing every sample or inventing the missing value.
    Returns (model, column indices it uses).
    """
    key = tuple(sorted(dropped))
    if key not in _twins:
        from sklearn.ensemble import RandomForestClassifier
        from app.ml.train_classifier import RF_PARAMS, generate_training_data
        cols = [i for i, n in enumerate(FEATURE_NAMES) if n not in key]
        X, y = generate_training_data()
        model = RandomForestClassifier(**{**RF_PARAMS, "n_jobs": 1}).fit(X[:, cols], y)
        _twins[key] = (model, cols)
    return _twins[key]


def _get_no_humidity_model():
    """Twin without humidity (kept for callers and tests)."""
    return _get_twin(("humidity",))[0]


def split_mq_channels(mq_vals: dict, quality_flags: dict) -> tuple[dict, list[str], list[str]]:
    """
    Sort MQ channels into usable, unusable (failed read or about 0 V: dropped
    from the features) and saturated (full scale: a strong source or a
    divider problem, so the sample is not judged).
    Returns (usable values, unusable reasons by name, saturated reasons).
    """
    usable, unusable, saturated = {}, {}, []
    for name, val in mq_vals.items():
        if quality_flags.get(name) == "failed_read" or val is None:
            unusable[name] = f"{_PRETTY[name]} failed to read"
        elif val >= MQ_SATURATED:
            saturated.append(f"{_PRETTY[name]} is at full scale ({val:.0f}/1023): the module output is above the ESP32 ADC range (check the voltage divider)")
        elif val <= MQ_DEAD and quality_flags.get(name) == "below_detection":
            unusable[name] = f"{_PRETTY[name]} is below the ADC range (clean air for this sensor)"
        elif val <= MQ_DEAD:
            unusable[name] = f"{_PRETTY[name]} reads 0 ({val:.1f}/1023): no signal"
        else:
            usable[name] = val
    return usable, unusable, saturated


def check_inputs(pm2_5, pm10, mq_vals: dict, humidity, quality_flags: dict) -> list[str]:
    """
    Reasons the inputs cannot be classified honestly: saturated MQ channels,
    no usable MQ channel at all, and values above the training envelope.
    Empty list = usable. An MQ channel that reads 0 is dropped (see
    split_mq_channels), not a reason to refuse on its own.
    """
    usable, unusable, saturated = split_mq_channels(mq_vals, quality_flags)
    if saturated:
        return saturated
    if not usable:
        return list(unusable.values()) + ["no gas sensor is usable, so haze cannot be told apart from smoke or exhaust"]
    mq_vals = usable
    problems = []
    env = get_training_envelope()["features"]
    values = {"pm2_5": pm2_5, "pm10": pm10, "humidity": humidity, **mq_vals}
    for name, val in values.items():
        if val is None or name not in env:
            continue
        lo, hi = env[name]
        if val > hi:
            problems.append(f"{_PRETTY[name]} {val:.0f} is above the training range (max {hi:.0f})")
        elif val < lo:
            problems.append(f"{_PRETTY[name]} {val:.0f} is below the training range (min {lo:.0f})")
    return problems


def _abstain(reason: str, card: dict, **extra) -> dict:
    return {
        "label": "unknown",
        "confidence": extra.pop("confidence", 0.0),
        "model_version": card.get("model_version"),
        "validated": card.get("status") == "validated",
        "pm_ratio_used": False,
        "abstain_reason": reason,
        "all_probabilities": extra.pop("all_probabilities", {}),
        **extra,
    }


def classify(
    pm2_5: Optional[float],
    pm10: Optional[float],
    mq2: float,
    mq7: float,
    mq135: float,
    humidity: float,
    quality_flags: dict,
    mq4: Optional[float] = None,
    mq6: Optional[float] = None,
    mq8: Optional[float] = None,
    mq131: Optional[float] = None,
    pm1_0: Optional[float] = None,
    node_id: Optional[int] = None,
    gas_background: Optional[dict] = None,
    aqi: Optional[float] = None,
) -> dict:
    """
    Classify a sensor reading using the 7-feature ESP32 schema (MQ2, MQ7, MQ135).
    Substitutes 0 for failed MQ channels. Legacy mq4/mq6/mq8/mq131 args are
    accepted for backward compatibility and ignored by the 7-feature model.

    A node with its own trained model (see get_node_bundle) is classified
    with that model instead.

    gas_background: that node's recent MQ background (app.services.gas_baseline),
    used by node models that read gas *rise* features.
    aqi: the reading's AQI. At AQI 50 or below (Good) the label is "clean"
    whatever the model votes: see apply_good_aqi_rule.

    Returns
    -------
    dict: label, confidence, pm_ratio_used (bool), all_probabilities (dict)
    """
    result = _classify(pm2_5, pm10, mq2, mq7, mq135, humidity, quality_flags, pm1_0, node_id, gas_background)
    return apply_good_aqi_rule(result, aqi)


GOOD_AQI_MAX = 50          # CPCB "Good" band (PM2.5 up to 30, PM10 up to 50)
STRONG_GAS_RISE = 1.0      # fractional rise above background (about double) worth a note at Good AQI


def apply_good_aqi_rule(result: dict, aqi: Optional[float]) -> dict:
    """
    AQI 50 or below is clean air by definition (CPCB "Good"), so the source
    label is "clean". The model's own vote is kept in `model_vote` and, when the
    gas sensors are clearly above their background, a note says so (a small
    smouldering source can raise gas without moving PM), but the label and any
    action stay at clean: no action is taken below AQI 101 anyway.
    """
    if aqi is None or aqi > GOOD_AQI_MAX:
        return result
    out = dict(result)
    notes = list(out.get("input_notes") or [])
    vote = out.get("label")
    if vote != "clean":
        out["model_vote"] = {"label": vote, "confidence": out.get("confidence")}
        notes.append(f"AQI {aqi:.0f} is Good (50 or below), so the air is labelled clean; "
                     f"the model's vote was {str(vote).replace('_', ' ')}")
    rises = out.get("gas_rise") or {}
    strong = {k: v for k, v in rises.items() if v is not None and v >= STRONG_GAS_RISE}
    if strong:
        notes.append("gas above its background: " + ", ".join(f"{_PRETTY[k]} +{v:.0%}" for k, v in strong.items())
                     + " (check for a smouldering source nearby)")
    out.pop("abstain_reason", None)
    out.update(label="clean", confidence=1.0, decided_by="aqi_good_rule")
    if notes:
        out["input_notes"] = notes
    return out


def _classify(pm2_5, pm10, mq2, mq7, mq135, humidity, quality_flags, pm1_0, node_id, gas_background) -> dict:
    bundle = get_node_bundle(node_id)
    if bundle is not None:
        model, card = bundle
        if pm2_5 is None:
            return _abstain("No PM2.5 in this sample, so the source cannot be judged.", card,
                            missing_inputs=["PM2.5"])
        pm10_use = None if quality_flags.get("pm10") == "failed_read" else pm10
        return _classify_node(model, card, pm1_0, pm2_5, pm10_use,
                              {"mq2": mq2, "mq7": mq7, "mq135": mq135}, humidity, quality_flags,
                              gas_background)

    card = get_model_card()

    # No particulate data (sensor fault, stale frame): nothing to classify.
    if pm2_5 is None:
        return _abstain("No PM2.5 in this sample, so the source cannot be judged.", card,
                        missing_inputs=["PM2.5"])

    mq_vals = {"mq2": mq2, "mq7": mq7, "mq135": mq135}

    # No humidity at all. With the reference-data model, fall back to the same
    # model trained without humidity; a real-data model has no such twin.
    no_rh = humidity is None
    if no_rh and card.get("status") == "validated":
        return _abstain("No humidity in this sample (DHT22), so the source cannot be judged.", card,
                        missing_inputs=["humidity"])

    # If PM10 is a failed read, use None so ratio uses sentinel
    pm10_use = None if quality_flags.get("pm10") == "failed_read" else pm10

    problems = check_inputs(pm2_5, pm10_use, mq_vals, humidity, quality_flags)
    if problems:
        return _abstain("Source not judged: " + "; ".join(problems) + ".", card, input_problems=problems)

    # MQ channels that read 0 or failed are left out, using the model trained
    # without them; a real-data model has no such twins.
    _, unusable, _ = split_mq_channels(mq_vals, quality_flags)
    if unusable and card.get("status") == "validated":
        return _abstain("Source not judged: " + "; ".join(unusable.values()) + ".", card,
                        input_problems=list(unusable.values()))
    dropped = tuple(unusable) + (("humidity",) if no_rh else ())

    features = _build_feature_vector(
        pm2_5=pm2_5, pm10=pm10_use, humidity=humidity if not no_rh else 0.0,
        **{k: (0.0 if k in unusable else v) for k, v in mq_vals.items()},
    )

    if dropped:
        model, cols = _get_twin(dropped)
        proba = model.predict_proba([features[cols]])[0]
    else:
        model = get_model()
        proba = model.predict_proba([features])[0]
    label_idx = int(np.argmax(proba))
    confidence = round(float(proba[label_idx]), 4)
    probs = {str(cls): round(float(p), 4) for cls, p in zip(model.classes_, proba)}
    extra = {}
    if dropped:
        extra["reduced_features"] = list(dropped)
        if unusable:
            extra["input_notes"] = [f"{r}; judged without {_PRETTY[n]}" for n, r in unusable.items()]

    # ML abstention: no class is clearly ahead.
    threshold = float(card.get("abstain_threshold") or 0.30)
    if confidence < threshold:
        top = sorted(probs.items(), key=lambda kv: -kv[1])[:2]
        return _abstain(
            f"Still identifying the source: best match {top[0][0].replace('_', ' ')} at {top[0][1]:.0%}, "
            f"next {top[1][0].replace('_', ' ')} at {top[1][1]:.0%} (needs {threshold:.0%}).",
            card, confidence=confidence, all_probabilities=probs, **extra,
        )
    label = str(model.classes_[label_idx])

    # Plausibility: "clean" is defined by low particulate. A clean vote with PM
    # far above the clean training data (e.g. PM2.5 120 with quiet gas
    # sensors) is the forest extrapolating, not evidence of clean air.
    cls_max = get_training_envelope()["classes"].get(label) or {} if label == "clean" else {}
    for key, val in (("pm2_5", pm2_5), ("pm10", pm10_use)):
        cap = cls_max.get(key)
        if cap and val is not None and val > CLASS_PM_FACTOR * cap:
            return _abstain(
                f"Still identifying the source: the model leans to {label.replace('_', ' ')}, but {_PRETTY[key]} "
                f"{val:.0f} is far above that class's training data (max {cap:.0f}). This mix of "
                f"readings is not one the model has learned.",
                card, confidence=confidence, all_probabilities=probs, **extra,
            )

    return {
        "label": label,
        "confidence": confidence,
        "model_version": card.get("model_version"),
        "validated": card.get("status") == "validated",
        "pm_ratio_used": features[0] != RATIO_UNDEFINED_SENTINEL,
        "all_probabilities": probs,
        **extra,
    }


def retrain(labelled_data: list[dict]) -> dict:
    """
    Retrain the model with real labelled data.

    Parameters
    ----------
    labelled_data : list of dicts, each with sensor fields + "label" key

    Returns
    -------
    dict with training accuracy and model path
    """
    from app.ml.train_classifier import train_with_real_data
    global _model
    global _model_card
    result = train_with_real_data(labelled_data, MODEL_PATH)
    _model = None  # force reload
    _model_card = None
    _reset_envelope()
    return result


def reload_model() -> None:
    """Drop cached model and card so the next call reads them from disk."""
    global _model, _model_card
    _model = None
    _model_card = None
    _node_bundles.clear()
    _reset_envelope()


def _reset_envelope() -> None:
    global _envelope
    _envelope = None
