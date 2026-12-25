"""
SourceSense – Cloud mitigation playbook.

Edge nodes only sense. Every mitigation action is decided here, in the cloud,
from two things:

1. The pollution class (what is polluting): construction_dust, vehicle_combustion,
   waste_burning, industrial_emissions, humid_haze, regional_haze, clean,
   unknown.
2. The situation (how bad, which way it is heading, when, and in what weather):
   CPCB AQI severity band, short-term forecast trend, local hour, humidity.

The output is a concrete, human-readable action plan: who should do what, a
public advisory, a priority and a review window. Nothing here claims a measured
PM reduction: effect must come from logged before/after data, not a formula.
"""
from __future__ import annotations

from dataclasses import dataclass, asdict
from datetime import datetime, timezone
from typing import Optional
from zoneinfo import ZoneInfo, ZoneInfoNotFoundError

# CPCB NAQI bands, ordered. Index is used as a severity level (0..5).
SEVERITY_BANDS = [
    (50, "Good"),
    (100, "Satisfactory"),
    (200, "Moderate"),
    (300, "Poor"),
    (400, "Very Poor"),
    (10_000, "Severe"),
]

# Action codes. SPRAY / TRAFFIC_ADVISORY / FIRE_DISPATCH are kept for
# compatibility with existing events and the dashboard.
ACTION_NONE = "NONE"
ACTION_DUST = "SPRAY"
ACTION_TRAFFIC = "TRAFFIC_ADVISORY"
ACTION_FIRE = "FIRE_DISPATCH"
ACTION_INDUSTRY = "INDUSTRY_INSPECTION"
ACTION_HEALTH = "HEALTH_ADVISORY"

ACTION_TITLES = {
    ACTION_NONE: "No action",
    ACTION_DUST: "Dust suppression order",
    ACTION_TRAFFIC: "Traffic emission response",
    ACTION_FIRE: "Open-burning response",
    ACTION_INDUSTRY: "Industrial emission inspection",
    ACTION_HEALTH: "Public health advisory",
}

PRIORITY_REVIEW_MIN = {"CRITICAL": 10, "HIGH": 15, "MEDIUM": 30, "LOW": 60}

# Above this RH, water spraying is not recommended (droplets add to optical PM
# readings, haze is already humidity driven, and wet sites become muddy).
SPRAY_MAX_RH = 85.0

# Actions start once AQI leaves "Satisfactory".
ACTION_MIN_AQI = 101


@dataclass
class Situation:
    aqi: Optional[float]
    severity_level: int
    severity: str
    trend: str  # rising | stable | falling | unknown
    pm10_now: Optional[float]
    pm10_forecast_30m: Optional[float]
    local_hour: Optional[int]
    time_window: str  # rush_hour | night | daytime
    humidity: Optional[float]

    def to_dict(self) -> dict:
        return asdict(self)


def severity_for_aqi(aqi: Optional[float]) -> tuple[int, str]:
    if aqi is None:
        return 0, "Unavailable"
    for level, (upper, name) in enumerate(SEVERITY_BANDS):
        if aqi <= upper:
            return level, name
    return len(SEVERITY_BANDS) - 1, SEVERITY_BANDS[-1][1]


def _trend(pm10: Optional[float], forecast_30m: Optional[float]) -> str:
    if pm10 is None or forecast_30m is None:
        return "unknown"
    if pm10 <= 0:
        return "rising" if forecast_30m > 5 else "stable"
    ratio = forecast_30m / pm10
    if ratio >= 1.15:
        return "rising"
    if ratio <= 0.85:
        return "falling"
    return "stable"


def _local_hour(ts: Optional[datetime], tz_name: str) -> Optional[int]:
    if ts is None:
        return None
    if ts.tzinfo is None:
        ts = ts.replace(tzinfo=timezone.utc)  # readings are stored as naive UTC
    try:
        return ts.astimezone(ZoneInfo(tz_name)).hour
    except ZoneInfoNotFoundError:
        return ts.hour


def _time_window(hour: Optional[int]) -> str:
    if hour is None:
        return "daytime"
    if 7 <= hour < 10 or 17 <= hour < 20:
        return "rush_hour"
    if hour >= 22 or hour < 6:
        return "night"
    return "daytime"


def assess_situation(
    aqi: Optional[float],
    pm10: Optional[float],
    forecast_30m: Optional[float],
    humidity: Optional[float],
    timestamp: Optional[datetime],
    tz_name: str = "Asia/Dhaka",
) -> Situation:
    level, name = severity_for_aqi(aqi)
    hour = _local_hour(timestamp, tz_name)
    return Situation(
        aqi=aqi,
        severity_level=level,
        severity=name,
        trend=_trend(pm10, forecast_30m),
        pm10_now=pm10,
        pm10_forecast_30m=forecast_30m,
        local_hour=hour,
        time_window=_time_window(hour),
        humidity=humidity,
    )


def _priority(sit: Situation) -> str:
    level = sit.severity_level
    if sit.trend == "rising":
        level += 1  # act one step earlier when the forecast says it is getting worse
    if level >= 5:
        return "CRITICAL"
    if level >= 4:
        return "HIGH"
    if level >= 3:
        return "MEDIUM"
    return "LOW"


def _priority_score(priority: str, sit: Situation) -> int:
    base = {"LOW": 25, "MEDIUM": 50, "HIGH": 75, "CRITICAL": 95}[priority]
    if sit.trend == "rising":
        base += 5
    elif sit.trend == "falling":
        base -= 5
    return max(0, min(100, base))


def _step(responder: str, task: str) -> dict:
    return {"responder": responder, "task": task}


def _dust_plan(sit: Situation) -> tuple[list[dict], str]:
    steps = []
    humid = sit.humidity is not None and sit.humidity >= SPRAY_MAX_RH
    if humid:
        steps.append(_step("Site manager", f"Cover stockpiles and stop dry cutting/grinding. Do not water-spray: RH is {sit.humidity:.0f}% (>= {SPRAY_MAX_RH:.0f}%)."))
    else:
        steps.append(_step("Site manager", "Wet active work faces, haul roads and stockpiles; cover loaded trucks."))
    if sit.severity_level >= 3 and not humid:
        steps.append(_step("Municipal sanitation", "Send a water sprinkler truck to the zone's access roads."))
    if sit.severity_level >= 4:
        steps.append(_step("Building authority", "Inspect the site for dust-control compliance; pause demolition/excavation until AQI falls."))
    if sit.time_window == "night":
        steps.append(_step("Enforcement", "Night-time dust: check for unpermitted demolition, excavation or debris dumping."))
    advisory = "Construction dust nearby. Keep windows closed downwind of the site."
    return steps, advisory


def _traffic_plan(sit: Situation) -> tuple[list[dict], str]:
    steps = [_step("Traffic police", "Enforce anti-idling at the nearest junction and clear double parking.")]
    if sit.time_window == "rush_hour":
        steps.append(_step("Traffic control centre", "Lengthen green phases on the congested approach to reduce stop-and-go queues."))
    if sit.severity_level >= 4:
        steps.append(_step("Transport authority", "Divert heavy goods vehicles away from the corridor until AQI drops below Poor."))
    advisory = "Vehicle exhaust is high on this corridor. Pedestrians and cyclists should use an alternate route or wear an N95 mask."
    return steps, advisory


def _burning_plan(sit: Situation) -> tuple[list[dict], str]:
    steps = [_step("Municipal sanitation", "Locate and extinguish open waste burning near the node; collect the uncollected waste.")]
    if sit.severity_level >= 3 or sit.time_window == "night":
        steps.append(_step("Fire service", "Respond to the burning location; night-time and high-AQI burning is treated as urgent."))
    if sit.trend == "rising":
        steps.append(_step("Ward office", "Issue a penalty notice if the burning source is identified."))
    advisory = "Smoke from open burning. Close windows; children, elderly and people with asthma should stay indoors."
    return steps, advisory


def _industry_plan(sit: Situation) -> tuple[list[dict], str]:
    steps = [_step("Environmental regulator", "Log a complaint with the attached time series (PM, MQ-135, MQ-7) for this node.")]
    if sit.severity_level >= 3 or sit.trend == "rising":
        steps.append(_step("Environmental regulator", "Request a stack-emission inspection of nearby units during this window."))
    advisory = "Industrial emissions detected. Sensitive groups should limit outdoor activity."
    return steps, advisory


def _health_plan(sit: Situation) -> tuple[list[dict], str]:
    steps = [_step("Public health office", "Publish a local air-quality advisory; no single source to act on (weather-driven haze).")]
    advisory = f"Air quality is {sit.severity} because of humid haze. Limit prolonged outdoor exertion."
    return steps, advisory


def _regional_haze_plan(sit: Situation) -> tuple[list[dict], str]:
    steps = [
        _step("Public health office", "Publish a city-wide air-quality advisory: fine particles are high but this node sees no local source (gas sensors at background)."),
        _step("City environment desk", "Compare with neighbouring nodes and the DoE CAMS stations; a regional episode is handled by city-level measures, not a local crew."),
    ]
    advisory = (f"Air quality is {sit.severity} from regional haze. Sensitive groups should stay indoors; "
                "wear a well-fitted N95 mask outside and keep windows closed.")
    return steps, advisory


PLAYBOOK = {
    "construction_dust": (ACTION_DUST, _dust_plan),
    "vehicle_combustion": (ACTION_TRAFFIC, _traffic_plan),
    "waste_burning": (ACTION_FIRE, _burning_plan),
    "industrial_emissions": (ACTION_INDUSTRY, _industry_plan),
    "mixed_industrial": (ACTION_INDUSTRY, _industry_plan),
}

# Classes answered with a public health advisory (no local source to act on).
HEALTH_CLASSES = ("humid_haze", "regional_haze")


# One short line for a digital billboard: the source and what people should do.
BILLBOARD_TEXT = {
    "construction_dust": "Construction dust nearby. Wear a mask and keep windows closed.",
    "vehicle_combustion": "Heavy traffic fumes. Use another route or wear a mask.",
    "waste_burning": "Smoke from burning waste. Stay indoors and close windows.",
    "industrial_emissions": "Factory emissions nearby. Limit time outdoors.",
    "mixed_industrial": "Factory emissions nearby. Limit time outdoors.",
    "humid_haze": "Haze in the air. Avoid long outdoor exercise.",
    "regional_haze": "City-wide haze. Wear an N95 mask outdoors.",
}


def build_action_plan(
    classifier_label: str,
    situation: Situation,
    confidence_pct: float,
) -> dict:
    """Return a plan dict. ``action`` is ACTION_NONE when nothing should be dispatched."""
    sit = situation
    base = {
        "situation": sit.to_dict(),
        "confidence": round(confidence_pct, 1),
        "steps": [],
        "public_advisory": None,
        "billboard": None,
        "priority": None,
        "intensity": None,
        "duration_min": None,
        # Kept for API compatibility. Left empty on purpose: water/energy and PM
        # reduction must come from measurement, not from a formula.
        "estimated_water_l": None,
        "estimated_energy_kwh": None,
        "expected_pm_reduction_pct": None,
    }

    if sit.aqi is None:
        return {**base, "action": ACTION_NONE, "title": ACTION_TITLES[ACTION_NONE], "reason": "Missing AQI data."}

    if sit.aqi < ACTION_MIN_AQI:
        note = f"AQI {int(sit.aqi)} ({sit.severity}), below action threshold {ACTION_MIN_AQI}."
        if sit.trend == "rising":
            note += f" Forecast rising to PM10 {sit.pm10_forecast_30m} in 30 min; watching."
        return {**base, "action": ACTION_NONE, "title": ACTION_TITLES[ACTION_NONE], "reason": note}

    if classifier_label == "humid_haze":
        action, plan_fn = ACTION_HEALTH, _health_plan
    elif classifier_label == "regional_haze":
        action, plan_fn = ACTION_HEALTH, _regional_haze_plan
    elif classifier_label in PLAYBOOK:
        action, plan_fn = PLAYBOOK[classifier_label]
    else:
        return {**base, "action": ACTION_NONE, "title": ACTION_TITLES[ACTION_NONE],
                "reason": f"No source-specific action for '{classifier_label}'."}

    steps, advisory = plan_fn(sit)
    priority = _priority(sit)
    if action == ACTION_HEALTH:
        priority = "LOW" if priority in ("LOW", "MEDIUM") else "MEDIUM"
    review = PRIORITY_REVIEW_MIN[priority]
    trend_txt = {"rising": "rising", "falling": "falling", "stable": "steady"}.get(sit.trend, "unknown trend")
    reason = (
        f"{ACTION_TITLES[action]}: {classifier_label.replace('_', ' ')} at AQI {int(sit.aqi)} "
        f"({sit.severity}), {trend_txt}, {sit.time_window.replace('_', ' ')}. "
        f"{len(steps)} step(s), review in {review} min."
    )
    return {
        **base,
        "action": action,
        "title": ACTION_TITLES[action],
        "priority": priority,
        "intensity": _priority_score(priority, sit),
        "duration_min": review,
        "steps": steps,
        "public_advisory": advisory,
        "billboard": {"headline": f"Air quality: {sit.severity} (AQI {int(sit.aqi)})",
                      "message": BILLBOARD_TEXT[classifier_label]},
        "reason": reason[:256],
    }
