"""One place that turns a Reading row into plain data, so the live stream and
the CSV download always carry the same, complete set of fields."""
import json
from datetime import datetime
from typing import Any

from app.models.reading import Reading

# Hardware columns first, named exactly like the ESP32 payload / original CSV
# schema, so a download can be fed straight back into the training scripts.
HARDWARE_COLUMNS = [
    ("Timestamp", "timestamp"),
    ("Temperature_C", "temperature_c"),
    ("Humidity_Percent", "humidity_percent"),
    ("PM1.0", "pm1_0_raw"),
    ("PM2.5", "pm2_5_raw"),
    ("PM10", "pm10_raw"),
    ("MQ2", "mq2"),
    ("MQ4", "mq4"),
    ("MQ6", "mq6"),
    ("MQ7", "mq7"),
    ("MQ8", "mq8"),
    ("MQ131", "mq131"),
    ("MQ135", "mq135"),
]

# Everything the server stored or derived, in the order it is computed.
DERIVED_COLUMNS = [
    "id", "node_id", "created_at", "is_synthetic", "label_session_id",
    "humidity_used", "pm2_5_corrected", "pm10_corrected",
    "aqi", "aqi_category", "aqi_pm25_subindex", "aqi_pm10_subindex",
    "classifier_label", "classifier_confidence",
    "sensor_trust_score", "forecast_10m", "forecast_20m", "forecast_30m",
    "forecast_aqi_10m", "forecast_aqi_20m", "forecast_aqi_30m",
    "relay_state", "action_type", "action_reason", "intensity", "duration_min",
    "battery_level", "is_solar_charging", "power_consumption_w",
    "quality_flags", "action_plan",
]

# Date and time in the deployment's local time zone (LOCAL_TIMEZONE, default
# Asia/Kolkata) right after the UTC timestamp, so a spreadsheet reads naturally.
LOCAL_COLUMNS = ["Local_date", "Local_time"]

CSV_HEADERS = ["Timestamp"] + LOCAL_COLUMNS + [h for h, _ in HARDWARE_COLUMNS[1:]] + DERIVED_COLUMNS


def _local_parts(ts: datetime | None) -> tuple[str, str]:
    if ts is None:
        return "", ""
    from datetime import timezone
    from zoneinfo import ZoneInfo, ZoneInfoNotFoundError
    from app.config import settings
    aware = ts if ts.tzinfo is not None else ts.replace(tzinfo=timezone.utc)
    try:
        local = aware.astimezone(ZoneInfo(settings.local_timezone or "Asia/Kolkata"))
    except ZoneInfoNotFoundError:
        local = aware
    return local.strftime("%Y-%m-%d"), local.strftime("%H:%M:%S")


def iso_utc(ts: datetime | None) -> str | None:
    """Timestamps are stored as naive UTC; say so explicitly with a Z."""
    if ts is None:
        return None
    if ts.tzinfo is not None:
        return ts.isoformat().replace("+00:00", "Z")
    return ts.isoformat() + "Z"


def reading_to_dict(r: Reading) -> dict[str, Any]:
    """Every stored field of a reading, JSON-safe, keyed by column name."""
    out: dict[str, Any] = {}
    for _, attr in HARDWARE_COLUMNS:
        out[attr] = getattr(r, attr, None)
    for attr in DERIVED_COLUMNS:
        out[attr] = getattr(r, attr, None)
    out["timestamp"] = iso_utc(r.timestamp)
    out["created_at"] = iso_utc(r.created_at)
    out["quality_flags"] = r.quality_flags or {}
    return out


def reading_to_csv_row(r: Reading) -> list[Any]:
    d = reading_to_dict(r)
    row: list[Any] = [d["timestamp"], *_local_parts(r.timestamp)]
    row += [d[attr] for _, attr in HARDWARE_COLUMNS[1:]]
    for attr in DERIVED_COLUMNS:
        v = d[attr]
        if attr in ("quality_flags", "action_plan"):
            v = json.dumps(v, separators=(",", ":")) if v else ""
        row.append("" if v is None else v)
    return row
