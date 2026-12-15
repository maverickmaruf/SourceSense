"""
SourceSense – feature construction shared by training, cloud inference and
(by construction order) the ESP32 TinyML export.

Feature vector (7 features, order matters for edge_device/model.h):
  [pm10_pm25_ratio, pm2_5, pm10, MQ2, MQ7, MQ135, humidity]
"""
from typing import Optional

import numpy as np

FEATURE_NAMES = ("pm10_pm25_ratio", "pm2_5", "pm10", "mq2", "mq7", "mq135", "humidity")

# Sentinel used when PM2.5 = 0 (ratio undefined)
RATIO_UNDEFINED_SENTINEL = -1.0


def build_feature_vector(
    pm2_5: Optional[float],
    pm10: Optional[float],
    mq2: float,
    mq7: float,
    mq135: float,
    humidity: float,
) -> np.ndarray:
    """Build the 7-element vector. Failed MQ reads should be passed as 0."""
    pm2_5 = pm2_5 or 0.0
    pm10 = pm10 or 0.0
    ratio = pm10 / pm2_5 if pm2_5 > 0 else RATIO_UNDEFINED_SENTINEL
    return np.array([ratio, pm2_5, pm10, mq2, mq7, mq135, humidity], dtype=np.float32)


# ── Derived features for node-specific models ────────────────────────────────
# A model trained on one node's labelled recordings may use these in addition
# to (or instead of) the 7 above; its model card lists the columns it reads.
#
#   pm1_pm25_ratio : share of PM2.5 that is below 1 um. Combustion smoke and
#                    regional haze are mostly sub-micron (node 30: 0.64-0.70);
#                    mechanically raised dust or powder is coarser (median 0.53).
#   mq2_floored,   : the MQ reading, but values inside the node's no-source
#   mq135_floored    band are set to the top of that band. A MOX sensor's
#                    baseline drifts with temperature and humidity across that
#                    band (node 30, 2026-12-09: MQ-2 30-81, MQ-135 0-12 with no
#                    source), so movement inside it is not evidence of a source.
#
#   mq2_rise,      : how far the MQ reading is above that node's own recent
#   mq7_rise,        gas background (10th percentile of the last 2 h, see
#   mq135_rise       app/services/gas_baseline.py), as a fraction:
#                    (value - background) / (background + RISE_STABILIZER),
#                    0 at or below background. Fractional because a slow 5-count
#                    drift on a background of 25 is not the same event as a
#                    30-count jump on a background of 5. Replaces the floored values
#                    for node 30 since 2026-12-15: a fixed floor learned in one
#                    room called normal air in a warmer, more humid room
#                    (MQ-135 25 instead of 7) "waste burning".
RISE_STABILIZER = 10.0   # 10-bit counts (~32 mV): keeps the fraction finite near the ADC floor
RISE_FEATURE_NAMES = ("mq2_rise", "mq7_rise", "mq135_rise")
EXTRA_FEATURE_NAMES = ("pm1_pm25_ratio", "mq2_floored", "mq135_floored") + RISE_FEATURE_NAMES
ALL_FEATURE_NAMES = FEATURE_NAMES + EXTRA_FEATURE_NAMES


def named_features(
    pm1_0: Optional[float],
    pm2_5: Optional[float],
    pm10: Optional[float],
    mq2: float,
    mq7: float,
    mq135: float,
    humidity: Optional[float],
    gas_floor: Optional[dict] = None,
    gas_background: Optional[dict] = None,
) -> dict:
    """
    Every feature by name. pm1_pm25_ratio is None without PM1.0 or PM2.5.
    A *_rise feature is None when no background is known for that channel.
    """
    base = build_feature_vector(pm2_5, pm10, mq2, mq7, mq135, humidity if humidity is not None else 0.0)
    out = dict(zip(FEATURE_NAMES, (float(v) for v in base)))
    out["pm1_pm25_ratio"] = (pm1_0 / pm2_5) if (pm1_0 is not None and pm2_5) else None
    floor = gas_floor or {}
    out["mq2_floored"] = max(mq2, floor.get("mq2", 0.0))
    out["mq135_floored"] = max(mq135, floor.get("mq135", 0.0))
    bg = gas_background or {}
    for ch, val in (("mq2", mq2), ("mq7", mq7), ("mq135", mq135)):
        b = bg.get(ch)
        out[f"{ch}_rise"] = None if (b is None or val is None) else gas_rise(val, b)
    return out


def gas_floor_from(no_source_rows, margin: float = 1.25) -> dict:
    """Top of the no-source band: margin x the highest MQ reading seen with no source."""
    return {k: round(float(no_source_rows[k].max()) * margin, 2) for k in ("mq2", "mq135")}


def gas_rise(value: float, background: float) -> float:
    """Fractional rise of an MQ reading above its background (see RISE_FEATURE_NAMES)."""
    return max(0.0, float(value) - float(background)) / (max(float(background), 0.0) + RISE_STABILIZER)
