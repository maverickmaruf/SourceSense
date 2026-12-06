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
