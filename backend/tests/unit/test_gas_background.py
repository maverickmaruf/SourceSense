"""Per-node gas background tracker and the MQ zero rule."""
from datetime import datetime, timedelta

from app.services import gas_baseline
from app.services.validator import FLAG_BELOW_DETECTION, FLAG_FAILED_READ, validate_reading
from app.services.ai.sensor_trust import get_sensor_trust

T0 = datetime(2026, 12, 15, 20, 0)


def test_background_is_low_percentile_of_recent_history():
    t = gas_baseline.GasBackground()
    assert t.background(T0)["mq135"] is None            # still learning
    for i in range(100):
        t.add(T0 + timedelta(seconds=5 * i), {"mq2": 50, "mq7": 0, "mq135": 25 + (i % 10)})
    bg = t.background(T0 + timedelta(seconds=500))
    assert 25 <= bg["mq135"] <= 26 and bg["mq2"] == 50 and bg["n"] == 100


def test_short_smoke_event_does_not_become_background():
    t = gas_baseline.GasBackground()
    for i in range(720):                                  # 1 h room air
        t.add(T0 + timedelta(seconds=5 * i), {"mq135": 25})
    for i in range(720, 1080):                            # 30 min smoke
        t.add(T0 + timedelta(seconds=5 * i), {"mq135": 100})
    assert t.background(T0 + timedelta(seconds=5 * 1080))["mq135"] == 25


def test_old_samples_leave_the_window():
    t = gas_baseline.GasBackground()
    for i in range(50):
        t.add(T0 + timedelta(seconds=5 * i), {"mq135": 5})
    later = T0 + timedelta(seconds=gas_baseline.WINDOW_S + 1000)
    assert t.background(later)["n"] == 0


def test_series_matches_the_live_tracker():
    ts = [T0 + timedelta(seconds=5 * i) for i in range(60)]
    vals = [10 + (i % 7) for i in range(60)]
    series = gas_baseline.background_series(ts, vals)
    t = gas_baseline.GasBackground()
    for i, (x, v) in enumerate(zip(ts, vals)):
        live = t.background(x)["mq2"]
        assert (live is None and series[i] != series[i]) or abs(live - series[i]) < 1e-9
        t.add(x, {"mq2": v})


def _row(mq7):
    return {"Timestamp": T0, "PM1.0": 40, "PM2.5": 60, "PM10": 70, "Humidity_Percent": 60,
            "MQ2": 54, "MQ7": mq7, "MQ135": 25}


def test_mq7_sitting_at_the_adc_floor_is_below_detection_not_failed():
    assert validate_reading(_row(0.0), prev_row=_row(0.0))["mq7"] == FLAG_BELOW_DETECTION
    assert validate_reading(_row(0.0), prev_row=_row(12.0))["mq7"] == FLAG_BELOW_DETECTION


def test_mq7_dropping_to_zero_from_a_real_level_is_failed():
    assert validate_reading(_row(0.0), prev_row=_row(300.0))["mq7"] == FLAG_FAILED_READ
    assert validate_reading(_row(0.0))["mq7"] == FLAG_FAILED_READ      # no history: can't tell


def test_below_detection_does_not_cap_trust():
    for _ in range(5):
        score = get_sensor_trust(991, 70.0, {"mq7": FLAG_BELOW_DETECTION})
    assert score == 100.0
    assert get_sensor_trust(992, 70.0, {"mq7": FLAG_FAILED_READ}) < 100.0
