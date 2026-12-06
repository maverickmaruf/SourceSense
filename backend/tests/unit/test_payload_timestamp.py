"""Incoming timestamps are normalised to naive UTC (matches DateTime(timezone=False))."""
from datetime import datetime

from app.schemas.reading import SensorPayload

BASE = {
    "node_id": 1, "Temperature_C": 30.0, "Humidity_Percent": 60.0,
    "PM1.0": 10.0, "PM2.5": 20.0, "PM10": 40.0, "MQ2": 100.0, "MQ7": 100.0, "MQ135": 100.0,
}


def test_aware_timestamp_becomes_naive_utc():
    p = SensorPayload(**BASE, Timestamp="2026-12-05T23:00:00+06:00")
    assert p.Timestamp == datetime(2026, 12, 5, 17, 0, 0)
    assert p.Timestamp.tzinfo is None


def test_z_suffix_becomes_naive_utc():
    p = SensorPayload(**BASE, Timestamp="2026-12-05T17:00:00Z")
    assert p.Timestamp == datetime(2026, 12, 5, 17, 0, 0)


def test_naive_timestamp_is_unchanged():
    p = SensorPayload(**BASE, Timestamp="2026-12-05T17:00:00")
    assert p.Timestamp == datetime(2026, 12, 5, 17, 0, 0)
