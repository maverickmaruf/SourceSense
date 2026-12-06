"""
SourceSense – Short-term PM10 outlook (damped trend).

The input slope is a least-squares per-minute PM slope over the last 10 min. A raw
straight-line extrapolation of a 5 s burst over 30 minutes produced numbers
like 40 -> 467 ug/m3, so the trend is damped (Holt's damped-trend form) and the
total change is bounded. This is a trend outlook, not a validated forecast:
its error has not been measured on real data yet.
"""

# Per-minute damping of the trend. With phi = 0.9 a slope contributes at most
# phi / (1 - phi) = 9 minutes' worth of change, i.e. a burst is assumed to
# fade within about 10 minutes unless the next readings keep it going.
DAMPING_PER_MIN = 0.9
# Largest slope taken at face value (ug/m3 per minute).
MAX_SLOPE_PER_MIN = 20.0
# The outlook never moves more than this fraction of the current value
# (with a floor so near-zero readings can still rise).
MAX_RELATIVE_CHANGE = 0.5
MIN_ABS_CHANGE = 20.0


def _damped_sum(minutes: int, phi: float = DAMPING_PER_MIN) -> float:
    """Sum of phi^i for i = 1..minutes."""
    return phi * (1 - phi ** minutes) / (1 - phi)


def generate_forecast(current_pm10: float, pm10_trend: float, time_aware_factor: float) -> dict:
    """
    10, 20 and 30 minute PM10 outlook from the current value and smoothed slope.

    `time_aware_factor` (>= 1 at rush hour or poor dispersion) scales the trend.
    """
    if current_pm10 is None:
        return {"forecast_10m": None, "forecast_20m": None, "forecast_30m": None}

    trend = max(-MAX_SLOPE_PER_MIN, min(MAX_SLOPE_PER_MIN, pm10_trend or 0.0))
    trend *= time_aware_factor if time_aware_factor else 1.0
    bound = max(MIN_ABS_CHANGE, abs(current_pm10) * MAX_RELATIVE_CHANGE)

    out = {}
    for minutes in (10, 20, 30):
        change = trend * _damped_sum(minutes)
        change = max(-bound, min(bound, change))
        out[f"forecast_{minutes}m"] = max(0.0, round(current_pm10 + change, 1))
    return out
