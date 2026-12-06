"""
SourceSense – evidence calculations shown on the Validation and Impact pages.

Pure functions (no database), so they are unit-tested directly:
- compare_with_reference: node PM vs a reference monitor, averaged to the
  reference's interval (e.g. hourly CPCB/DoE station data).
- decay_fit: first-order decay rate of PM after a release (box test), used to
  compare runs with and without a mitigation action.
"""
from __future__ import annotations

import math
from datetime import datetime, timedelta
from typing import Iterable, Optional


# ── Statistics helpers ────────────────────────────────────────────────────────

def _mean(xs: list[float]) -> float:
    return sum(xs) / len(xs)


def linear_fit(xs: list[float], ys: list[float]) -> Optional[dict]:
    """Ordinary least squares y = slope * x + intercept, with R^2 (Pearson r^2)."""
    n = len(xs)
    if n < 3:
        return None
    mx, my = _mean(xs), _mean(ys)
    sxx = sum((x - mx) ** 2 for x in xs)
    syy = sum((y - my) ** 2 for y in ys)
    sxy = sum((x - mx) * (y - my) for x, y in zip(xs, ys))
    if sxx == 0:
        return None
    slope = sxy / sxx
    intercept = my - slope * mx
    r2 = (sxy * sxy) / (sxx * syy) if syy > 0 else 0.0
    return {"slope": slope, "intercept": intercept, "r2": r2}


def error_stats(ref: list[float], node: list[float]) -> Optional[dict]:
    """n, mean of each, bias (node - ref), MAE, RMSE, R^2, OLS slope/intercept (node on ref)."""
    n = len(ref)
    if n < 3:
        return None
    diffs = [b - a for a, b in zip(ref, node)]
    fit = linear_fit(ref, node)
    if fit is None:
        return None
    return {
        "n": n,
        "mean_reference": round(_mean(ref), 2),
        "mean_node": round(_mean(node), 2),
        "bias": round(_mean(diffs), 2),
        "mae": round(_mean([abs(d) for d in diffs]), 2),
        "rmse": round(math.sqrt(_mean([d * d for d in diffs])), 2),
        "r2": round(fit["r2"], 3),
        "slope": round(fit["slope"], 3),
        "intercept": round(fit["intercept"], 2),
    }


# ── Reference comparison ─────────────────────────────────────────────────────

def _bucket(ts: datetime, interval_min: int) -> datetime:
    """Start of the averaging window that `ts` falls in (windows aligned to the hour)."""
    minutes = ts.hour * 60 + ts.minute
    start = minutes - minutes % interval_min
    return ts.replace(hour=start // 60, minute=start % 60, second=0, microsecond=0)


def compare_with_reference(
    reference: Iterable[dict],
    readings: Iterable[dict],
    interval_min: int = 60,
    min_coverage: float = 0.75,
    expected_interval_s: float = 5.0,
) -> dict:
    """
    reference: [{"start": datetime (UTC, window start), "pm25": float|None, "pm10": float|None}]
    readings:  [{"timestamp": datetime (UTC), "pm25_raw", "pm25_corr", "pm10_raw", "pm10_corr"}]

    Each reference value is matched with the mean of the node readings in the
    same window. Windows where the node has less than `min_coverage` of the
    readings it should have had are skipped, so a half-empty hour does not
    count as a full one.
    """
    windows: dict[datetime, dict[str, list[float]]] = {}
    for r in readings:
        b = _bucket(r["timestamp"], interval_min)
        w = windows.setdefault(b, {"pm25_raw": [], "pm25_corr": [], "pm10_raw": [], "pm10_corr": [], "count": []})
        w["count"].append(1)
        for k in ("pm25_raw", "pm25_corr", "pm10_raw", "pm10_corr"):
            if r.get(k) is not None:
                w[k].append(float(r[k]))

    expected = interval_min * 60 / expected_interval_s
    pairs = []
    skipped_low_coverage = 0
    for ref in sorted(reference, key=lambda x: x["start"]):
        w = windows.get(_bucket(ref["start"], interval_min))
        if not w:
            continue
        coverage = len(w["count"]) / expected
        if coverage < min_coverage:
            skipped_low_coverage += 1
            continue
        pair = {"start": ref["start"].isoformat(), "coverage": round(min(coverage, 1.0), 2)}
        for pol in ("pm25", "pm10"):
            pair[f"{pol}_reference"] = ref.get(pol)
            for kind in ("raw", "corr"):
                vals = w[f"{pol}_{kind}"]
                pair[f"{pol}_node_{kind}"] = round(_mean(vals), 2) if vals else None
        pairs.append(pair)

    def _stats(pol: str, kind: str) -> Optional[dict]:
        ok = [p for p in pairs if p[f"{pol}_reference"] is not None and p[f"{pol}_node_{kind}"] is not None]
        return error_stats([p[f"{pol}_reference"] for p in ok], [p[f"{pol}_node_{kind}"] for p in ok])

    return {
        "interval_minutes": interval_min,
        "pairs": pairs,
        "skipped_low_coverage": skipped_low_coverage,
        "stats": {
            "pm25_raw": _stats("pm25", "raw"),
            "pm25_corrected": _stats("pm25", "corr"),
            "pm10_raw": _stats("pm10", "raw"),
            "pm10_corrected": _stats("pm10", "corr"),
        },
    }


# ── Box-test decay ───────────────────────────────────────────────────────────

def decay_fit(points: list[tuple[datetime, float]], from_time: Optional[datetime] = None,
              min_points: int = 6) -> Optional[dict]:
    """
    Fit C(t) = C0 * exp(-k t) by least squares on ln C, from the peak (or from
    `from_time` if given, e.g. when the action started) to the end of the run.

    Returns k (per minute), half-life (min), R^2 of the log fit, peak and end
    values. A larger k means the air cleared faster.
    """
    pts = sorted((t, c) for t, c in points if c is not None and c > 0)
    if len(pts) < min_points:
        return None
    if from_time is not None:
        pts_from = [p for p in pts if p[0] >= from_time]
    else:
        peak_i = max(range(len(pts)), key=lambda i: pts[i][1])
        pts_from = pts[peak_i:]
    if len(pts_from) < min_points:
        return None
    t0 = pts_from[0][0]
    xs = [(t - t0).total_seconds() / 60.0 for t, _ in pts_from]
    ys = [math.log(c) for _, c in pts_from]
    fit = linear_fit(xs, ys)
    if fit is None:
        return None
    k = -fit["slope"]
    return {
        "k_per_min": round(k, 4),
        "half_life_min": round(math.log(2) / k, 1) if k > 0 else None,
        "r2": round(fit["r2"], 3),
        "peak": round(pts_from[0][1], 1),
        "end": round(pts_from[-1][1], 1),
        "fit_start": t0.isoformat(),
        "minutes_fitted": round(xs[-1], 1),
        "n": len(pts_from),
    }


def summarise_runs(runs: list[dict]) -> dict:
    """Mean and spread of k for control vs action runs, and the speed-up ratio."""
    out = {}
    for cond in ("control", "action"):
        ks = [r["fit"]["k_per_min"] for r in runs if r["condition"] == cond and r.get("fit")]
        if ks:
            m = _mean(ks)
            sd = math.sqrt(sum((k - m) ** 2 for k in ks) / (len(ks) - 1)) if len(ks) > 1 else None
            out[cond] = {"runs": len(ks), "mean_k_per_min": round(m, 4),
                         "sd_k_per_min": round(sd, 4) if sd is not None else None,
                         "mean_half_life_min": round(math.log(2) / m, 1) if m > 0 else None}
        else:
            out[cond] = {"runs": 0}
    c, a = out["control"], out["action"]
    if c.get("runs") and a.get("runs") and c["mean_k_per_min"] > 0:
        out["speedup"] = round(a["mean_k_per_min"] / c["mean_k_per_min"], 2)
    return out
