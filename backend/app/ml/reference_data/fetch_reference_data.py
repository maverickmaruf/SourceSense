"""
Rebuild the public reference data files in this folder from their original sources.

    python -m app.ml.reference_data.fetch_reference_data --dhaka   # OpenAQ archive -> dhaka_us_embassy_pm25_hourly.csv.gz
    python -m app.ml.reference_data.fetch_reference_data --uci     # UCI zip -> uci_air_quality_summary.json

dhaka_doe_cams_seasonal_2018_2023.csv is typed in from Table 4-3 of the DoE
report named in SOURCES.md (a PDF), so it has no fetcher.

Only the standard library is used, so this runs anywhere the hosts are reachable.
"""
from __future__ import annotations

import argparse
import csv
import gzip
import hashlib
import io
import json
import math
import re
import urllib.request
import zipfile
from pathlib import Path

HERE = Path(__file__).parent

OPENAQ_ARCHIVE = "https://openaq-data-archive.s3.amazonaws.com"
DHAKA_LOCATION_ID = 8415          # "US Diplomatic Post: Dhaka" (AirNow / US Dept of State)
DHAKA_YEARS = range(2019, 2026)   # the feed stopped in March 2025

UCI_ZIP_URL = "https://archive.ics.uci.edu/static/public/360/air+quality.zip"
UCI_ZIP_SHA256 = "d4a64013fb385288a8a48d9d193ca7079b2e1bbddf6f8d458feb8c08ab2b8a2a"


def _get(url: str) -> bytes:
    with urllib.request.urlopen(url, timeout=60) as r:
        return r.read()


def fetch_dhaka() -> Path:
    values: dict[str, str] = {}
    for year in DHAKA_YEARS:
        for month in range(1, 13):
            prefix = f"records/csv.gz/locationid={DHAKA_LOCATION_ID}/year={year}/month={month:02d}/"
            listing = _get(f"{OPENAQ_ARCHIVE}/?list-type=2&prefix={prefix}").decode()
            for key in re.findall(r"<Key>([^<]+)</Key>", listing):
                text = gzip.decompress(_get(f"{OPENAQ_ARCHIVE}/{key}")).decode("utf-8")
                for row in csv.DictReader(io.StringIO(text)):
                    if row["parameter"] == "pm25":
                        values[row["datetime"]] = row["value"]
    out = HERE / "dhaka_us_embassy_pm25_hourly.csv.gz"
    with gzip.open(out, "wt", newline="", encoding="utf-8", compresslevel=9) as g:
        g.write("datetime_local,pm25_ugm3\n")
        for ts in sorted(values):
            g.write(f"{ts},{values[ts]}\n")
    print(f"{len(values)} hourly PM2.5 values -> {out}")
    return out


def _quantile(xs: list[float], p: float) -> float:
    xs = sorted(xs)
    return xs[int(math.floor(p * (len(xs) - 1)))]


def summarize_uci() -> Path:
    raw = _get(UCI_ZIP_URL)
    digest = hashlib.sha256(raw).hexdigest()
    if digest != UCI_ZIP_SHA256:
        raise SystemExit(f"UCI zip changed: sha256 {digest}, expected {UCI_ZIP_SHA256}")
    text = zipfile.ZipFile(io.BytesIO(raw)).read("AirQualityUCI.csv").decode("latin-1")
    lines = [l for l in text.splitlines() if l.replace(";", "").strip()]
    header = lines[0].split(";")
    col = {name: header.index(name) for name in ("Time", "CO(GT)", "PT08.S1(CO)", "RH")}
    rows = []
    for line in lines[1:]:
        f = line.split(";")
        num = lambda name: float(f[col[name]].replace(",", "."))
        co, s1, rh = num("CO(GT)"), num("PT08.S1(CO)"), num("RH")
        if co > 0 and s1 > 0 and rh > 0:
            rows.append((int(f[col["Time"]].split(".")[0]), co, s1, rh))

    lx = [math.log(r[1]) for r in rows]
    ly = [math.log(r[2]) for r in rows]
    mx, my = sum(lx) / len(lx), sum(ly) / len(ly)
    sxy = sum((a - mx) * (b - my) for a, b in zip(lx, ly))
    sxx = sum((a - mx) ** 2 for a in lx)
    syy = sum((b - my) ** 2 for b in ly)
    co = [r[1] for r in rows]
    c10, c90 = _quantile(co, 0.1), _quantile(co, 0.9)
    lo = [r[2] for r in rows if r[1] <= c10]
    hi = [r[2] for r in rows if r[1] >= c90]

    out = HERE / "uci_air_quality_summary.json"
    summary = json.loads(out.read_text()) if out.exists() else {}
    summary.update({
        "source_zip_sha256": digest,
        "rows_total": len(lines) - 1,
        "rows_used": len(rows),
        "co_sensor_power_law": {
            "description": "Least-squares fit of ln(PT08.S1 tin-oxide CO sensor response) on ln(reference CO, mg/m3)",
            "exponent": round(sxy / sxx, 4),
            "pearson_r_log_log": round(sxy / math.sqrt(sxx * syy), 3),
        },
        "reference_co_mg_m3_quantiles": {"p10": c10, "p50": _quantile(co, 0.5), "p90": c90},
        "co_sensor_response_by_co_decile": {
            "lowest_co_decile": {"median": _quantile(lo, 0.5), "p10": _quantile(lo, 0.1)},
            "highest_co_decile": {"median": _quantile(hi, 0.5), "p90": _quantile(hi, 0.9)},
            "median_ratio_high_over_low": round(_quantile(hi, 0.5) / _quantile(lo, 0.5), 2),
        },
        "relative_humidity_percent_p05_p95": [_quantile([r[3] for r in rows], 0.05),
                                              _quantile([r[3] for r in rows], 0.95)],
    })
    out.write_text(json.dumps(summary, indent=2) + "\n")
    print(f"UCI summary ({len(rows)} rows) -> {out}")
    return out


if __name__ == "__main__":
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--dhaka", action="store_true")
    ap.add_argument("--uci", action="store_true")
    a = ap.parse_args()
    if not (a.dhaka or a.uci):
        ap.error("choose --dhaka and/or --uci")
    if a.dhaka:
        fetch_dhaka()
    if a.uci:
        summarize_uci()
