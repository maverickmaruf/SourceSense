"""
SourceSense – Intervention Optimizer.

Turns a classified, forecast reading into a cloud-dispatched action plan.
Edge nodes do not actuate anything; see ``actions.py`` for the playbook.
"""
from datetime import datetime
from typing import Optional

from app.config import settings
from app.services.aqi_calculator import calculate_aqi
from .actions import ACTION_NONE, assess_situation, build_action_plan


def _normalise_trust(sensor_trust: float) -> float:
    """Accept trust as 0-1 (ingestion) or 0-100 (legacy callers)."""
    if sensor_trust is None:
        return 0.0
    return sensor_trust / 100.0 if sensor_trust > 1.0 else sensor_trust


def optimize_intervention(
    zone: str,
    pm10: Optional[float],
    forecast_30m: Optional[float],
    sensor_trust: float,
    classifier_label: str,
    classifier_confidence: float,
    aqi: Optional[float] = None,
    humidity: Optional[float] = None,
    timestamp: Optional[datetime] = None,
    pm2_5: Optional[float] = None,
) -> dict:
    """
    Returns an action plan: action code, title, priority, concrete steps per
    responder, public advisory, review window (``duration_min``) and decision
    confidence (0-100).
    """
    if pm10 is None or forecast_30m is None:
        return {"action": ACTION_NONE, "reason": "Missing data", "confidence": 0, "steps": []}

    if not aqi:
        aqi = calculate_aqi(pm2_5=pm2_5, pm10=pm10)["aqi"]

    confidence = _normalise_trust(sensor_trust) * (classifier_confidence or 0.0) * 100.0

    situation = assess_situation(
        aqi=aqi,
        pm10=pm10,
        forecast_30m=forecast_30m,
        humidity=humidity,
        timestamp=timestamp,
        tz_name=settings.local_timezone,
    )
    plan = build_action_plan(classifier_label, situation, confidence)
    plan["zone"] = zone
    plan["source_confidence"] = round((classifier_confidence or 0.0) * 100.0, 1)
    plan["sensor_trust"] = round(_normalise_trust(sensor_trust) * 100.0, 1)
    return plan
