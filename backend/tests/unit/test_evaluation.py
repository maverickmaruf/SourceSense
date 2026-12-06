"""Unit tests for the Validation / Impact calculations."""
import math
from datetime import datetime, timedelta

from app.services.evaluation import compare_with_reference, decay_fit, error_stats, summarise_runs

T0 = datetime(2026, 12, 6, 0, 0, 0)


def test_error_stats_perfect_and_biased():
    s = error_stats([10, 20, 30, 40], [12, 22, 32, 42])
    assert s["bias"] == 2.0 and s["mae"] == 2.0 and s["r2"] == 1.0 and s["slope"] == 1.0


def _readings(hours, value_fn, every_s=5):
    out = []
    for h in range(hours):
        for i in range(0, 3600, every_s):
            ts = T0 + timedelta(hours=h, seconds=i)
            v = value_fn(h)
            out.append({"timestamp": ts, "pm25_raw": v * 1.3, "pm25_corr": v, "pm10_raw": None, "pm10_corr": None})
    return out


def test_reference_comparison_hourly():
    ref = [{"start": T0 + timedelta(hours=h), "pm25": 20.0 + 10 * h, "pm10": None} for h in range(5)]
    res = compare_with_reference(ref, _readings(5, lambda h: 20.0 + 10 * h))
    corr, raw = res["stats"]["pm25_corrected"], res["stats"]["pm25_raw"]
    assert corr["n"] == 5 and corr["mae"] == 0.0 and corr["r2"] == 1.0
    assert raw["bias"] > 0  # raw over-reads in this synthetic case
    assert res["stats"]["pm10_raw"] is None


def test_reference_comparison_skips_sparse_windows():
    ref = [{"start": T0 + timedelta(hours=h), "pm25": 30.0, "pm10": None} for h in range(4)]
    sparse = [r for r in _readings(4, lambda h: 30.0) if r["timestamp"].minute < 20 or r["timestamp"].hour != 2]
    res = compare_with_reference(ref, sparse)
    assert res["skipped_low_coverage"] == 1
    assert len(res["pairs"]) == 3


def _decay(k, minutes=20, c0=400.0, rise=2):
    pts = [(T0 + timedelta(minutes=m), 50.0 + 100 * m) for m in range(rise)]
    pts += [(T0 + timedelta(minutes=rise + m / 6), c0 * math.exp(-k * m / 6)) for m in range(minutes * 6)]
    return pts


def test_decay_fit_recovers_rate():
    fit = decay_fit(_decay(0.15))
    assert abs(fit["k_per_min"] - 0.15) < 1e-3
    assert abs(fit["half_life_min"] - math.log(2) / 0.15) < 0.1
    assert fit["r2"] > 0.99


def test_decay_fit_needs_points():
    assert decay_fit([(T0, 100.0), (T0 + timedelta(minutes=1), 80.0)]) is None


def test_summary_speedup():
    runs = [{"condition": "control", "fit": decay_fit(_decay(0.05))},
            {"condition": "control", "fit": decay_fit(_decay(0.06))},
            {"condition": "action", "fit": decay_fit(_decay(0.20))}]
    s = summarise_runs(runs)
    assert s["control"]["runs"] == 2 and s["action"]["runs"] == 1
    assert 3.5 < s["speedup"] < 3.7
