"""
SourceSense – Humidity correction for optical PM readings.

Low-cost optical sensors (PMS7003) count particles that have taken up water,
so at high relative humidity they read too HIGH. The correction must therefore
divide by a growth factor of 1 or more, never inflate the reading.

We use the kappa-Köhler mass growth factor of Crilley et al. (2018),
"Evaluation of a low-cost optical particle counter for ambient particulate
matter monitoring", Atmos. Meas. Tech. 11, 709–720:

    GF(RH)        = 1 + (kappa / 1.65) / (100 / RH - 1)
    PM_corrected  = PM_raw / GF(RH)

  kappa  hygroscopicity of the local aerosol (published values for urban
         aerosol are roughly 0.2 to 0.6). Stored per node as `calib_a`;
         default 0.33.
  1.65   assumed dry particle density relative to water.

kappa is a literature default until the node is co-located with a reference
monitor and kappa is fitted for it; the dashboard should say so.

RH is capped at 90 % because GF grows without bound as RH approaches 100 %,
where the correction is not reliable anyway. GF >= 1 for every RH, so the
corrected value is never larger than the raw value.

History: earlier versions used PM_raw / (1 - a * (RH/100)^b), which inflated
every reading by about 40-48 % regardless of humidity. `calib_b` belonged to
that formula and is no longer used.
"""
from typing import Optional

DEFAULT_KAPPA = 0.33
RH_CAP = 90.0
DRY_DENSITY = 1.65


def growth_factor(rh_percent: float, kappa: float = DEFAULT_KAPPA) -> float:
    """Mass growth factor (>= 1) of the aerosol at this relative humidity."""
    rh = min(max(float(rh_percent), 0.0), RH_CAP)
    if rh <= 0.0 or kappa is None or kappa <= 0.0:
        return 1.0
    return 1.0 + (kappa / DRY_DENSITY) / (100.0 / rh - 1.0)


def correct_pm(
    pm_raw: float,
    rh_percent: float,
    a: float = DEFAULT_KAPPA,
    b: Optional[float] = None,
) -> Optional[float]:
    """
    Remove humidity growth from one PM value.

    Parameters
    ----------
    pm_raw      : raw PM reading in µg/m³
    rh_percent  : relative humidity (%), not a flagged/glitch value
    a           : kappa (node `calib_a`)
    b           : unused, kept so existing callers do not break

    Returns the corrected value in µg/m³ (never above pm_raw), or None for a
    missing or negative reading.
    """
    if pm_raw is None or rh_percent is None:
        return None
    if pm_raw < 0:
        return None
    return round(pm_raw / growth_factor(rh_percent, a), 2)


def correct_reading(
    pm2_5_raw: Optional[float],
    pm10_raw: Optional[float],
    effective_rh: Optional[float],
    a: float = DEFAULT_KAPPA,
    b: Optional[float] = None,
    pm10_flagged: bool = False,
    humidity_flagged: bool = False,
) -> dict:
    """
    Apply humidity correction to both PM2.5 and PM10 for a single reading.

    Rules:
      - Skip PM10 correction if pm10 is flagged as failed_read.
      - With no usable humidity (effective_rh is None) the raw values pass
        through unchanged.
      - A substituted humidity (last valid value) is used normally.

    Returns
    -------
    dict with keys: pm2_5_corrected, pm10_corrected, correction_applied (bool)
    """
    if effective_rh is None:
        return {
            "pm2_5_corrected": pm2_5_raw,
            "pm10_corrected": pm10_raw if not pm10_flagged else None,
            "correction_applied": False,
        }

    if pm2_5_raw is not None and pm2_5_raw > 0:
        pm2_5_corr = correct_pm(pm2_5_raw, effective_rh, a)
    else:
        pm2_5_corr = pm2_5_raw  # preserve 0 / None as-is for below-detection

    pm10_corr = None
    if not pm10_flagged and pm10_raw is not None:
        pm10_corr = correct_pm(pm10_raw, effective_rh, a)

    return {
        "pm2_5_corrected": pm2_5_corr,
        "pm10_corrected": pm10_corr,
        "correction_applied": True,
    }
