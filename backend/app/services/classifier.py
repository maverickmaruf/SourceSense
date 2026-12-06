"""
SourceSense – Source Classifier Service.

Uses a RandomForestClassifier (scikit-learn) trained on synthetic data
seeded with known pollution source signatures for the 3-MQ ESP32 array.

Labels:
  construction_dust    – coarse mineral particles, high PM10/PM2.5 ratio
  vehicle_combustion   – elevated MQ7 (CO), MQ2 (smoke), fine PM
  waste_burning        – MQ2 (smoke) + MQ135 (VOCs) elevated, mixed PM
  industrial_emissions – extreme MQ135 (NH3/VOCs), high fine PM
  humid_haze           – high humidity, moderate fine PM, low gas activity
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
    "clean",
]

from app.ml.features import RATIO_UNDEFINED_SENTINEL, build_feature_vector as _build_feature_vector

MODEL_CARD_PATH = MODEL_PATH.parent / "model_card.json"


def load_or_train_model():
    """Load persisted model or train a new one from synthetic data."""
    if MODEL_PATH.exists():
        try:
            model = joblib.load(MODEL_PATH)
            logger.info("Classifier loaded from %s", MODEL_PATH)
            return model
        except Exception as e:
            logger.warning("Could not load model (%s), retraining…", e)

    logger.info("Training classifier from synthetic data…")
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

    A card written by `python -m app.ml.train_real --promote` is served as is.
    Without one, the model is the synthetic-signature model and is reported as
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
            "training_data": "synthetic",
            "model_version": _file_hash(MODEL_PATH) or "untrained",
            "model_sha256_12": _file_hash(MODEL_PATH),
            "classes": [str(c) for c in model.classes_],
            "message": (
                "Trained only on synthetic source signatures. No evaluation on real, "
                "labelled sensor data exists yet, so no accuracy is claimed."
            ),
            "evaluation": None,
        }
    _model_card = card
    return card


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
) -> dict:
    """
    Classify a sensor reading using the 7-feature ESP32 schema (MQ2, MQ7, MQ135).
    Substitutes 0 for failed MQ channels. Legacy mq4/mq6/mq8/mq131 args are
    accepted for backward compatibility and ignored by the 7-feature model.

    Returns
    -------
    dict: label, confidence, pm_ratio_used (bool), all_probabilities (dict)
    """
    # No particulate or humidity data (sensor fault, stale frame): the model
    # would be guessing from a made-up input, so abstain instead.
    missing = [name for name, val in (("PM2.5", pm2_5), ("humidity", humidity)) if val is None]
    if missing:
        card = get_model_card()
        return {
            "label": "unknown",
            "confidence": 0.0,
            "model_version": card.get("model_version"),
            "validated": card.get("status") == "validated",
            "pm_ratio_used": False,
            "missing_inputs": missing,
            "all_probabilities": {},
        }

    # Substitute failed MQ reads with 0 so model still runs
    mq_vals = {
        "mq2": mq2 if quality_flags.get("mq2") != "failed_read" else 0.0,
        "mq7": mq7 if quality_flags.get("mq7") != "failed_read" else 0.0,
        "mq135": mq135 if quality_flags.get("mq135") != "failed_read" else 0.0,
    }

    # If PM10 is a failed read, use None so ratio uses sentinel
    pm10_use = None if quality_flags.get("pm10") == "failed_read" else pm10

    features = _build_feature_vector(
        pm2_5=pm2_5, pm10=pm10_use, humidity=humidity, **mq_vals
    )

    model = get_model()
    proba = model.predict_proba([features])[0]
    label_idx = int(np.argmax(proba))
    confidence = round(float(proba[label_idx]), 4)
    
    # ML Abstention / Unknown Logic
    threshold = float((get_model_card().get("abstain_threshold")) or 0.30)
    if confidence < threshold:
        label = "unknown"
    else:
        label = model.classes_[label_idx]

    card = get_model_card()
    return {
        "label": label,
        "confidence": confidence,
        "model_version": card.get("model_version"),
        "validated": card.get("status") == "validated",
        "pm_ratio_used": features[0] != RATIO_UNDEFINED_SENTINEL,
        "all_probabilities": {
            cls: round(float(p), 4)
            for cls, p in zip(model.classes_, proba)
        },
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
    return result


def reload_model() -> None:
    """Drop cached model and card so the next call reads them from disk."""
    global _model, _model_card
    _model = None
    _model_card = None
