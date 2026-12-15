"""
SourceSense – build the training_data/ folder from the real recordings.

Run in backend/:
    python -m app.ml.build_training_data --datas ../Datas --out ../training_data

What it writes (see training_data/README.md, also written by this script):

  real/node30_room_sessions_with_background.csv
      The 1,002 real labelled readings of node 30 (2026-12-10 room tests),
      unchanged, plus mq2_bg / mq7_bg / mq135_bg: the gas background the live
      service would have had before each reading (app/services/gas_baseline.py
      run over the whole night's timeline).

  augmented/node30_<class>_augmented.csv   (ROWS_PER_CLASS rows each)
      Training-only rows derived from those real readings. Every row says
      is_augmented = 1, which method made it, and which real reading(s) it
      came from (source_session_id/source_seq, base_session_id/base_seq), so
      the trainer can drop any row built from a reading it tests on.

  augmented/device_b/<site>_augmented.csv  (ROWS_PER_CLASS rows each)
      The second device's three field files (2026-10-16, Gazipur), resampled
      with sensor noise. Reference only: different MQ scale and gas sensors
      that barely moved, so they are NOT used to train node 30's model.

Nothing here is a new measurement. The augmented rows are re-combinations of
real readings, under stated assumptions (listed in the README), to cover
conditions the one night did not: other haze levels, other rooms' gas
backgrounds, a stronger or weaker smoke source.
"""
from __future__ import annotations

import argparse
import hashlib
import json
from datetime import timedelta
from pathlib import Path

import numpy as np
import pandas as pd

from app.ml.features import RISE_STABILIZER
from app.services.gas_baseline import PERCENTILE, WINDOW_S, background_series

ROWS_PER_CLASS = 3200
SEED = 20261215
GAS = ("mq2", "mq135")
NO_SOURCE = ("clean", "regional_haze")
GOOD_PM25_MAX = 30.0   # CPCB AQI 50 (Good) for PM2.5
MQ_MAX = 1000.0


# ── Real rows + background ──────────────────────────────────────────────────

def real_with_background(datas: Path) -> pd.DataFrame:
    ready = datas / "ready dataset"
    real = pd.read_csv(ready / "node30_room_sessions_labelled.csv")
    tl = pd.read_csv(ready / "node30_full_timeline.csv")
    tl["ts"] = pd.to_datetime(tl["timestamp"], utc=True).dt.tz_convert(None)
    tl = tl.sort_values("ts").reset_index(drop=True)
    ts = list(tl["ts"].dt.to_pydatetime())
    # The recording starts with the coil already burning, so the hours before
    # it are unknown. Stand-in: the same room's no-source air (room air B,
    # recorded later that night) spread over the 2 h before the first reading.
    prior_rows = tl[tl["session_name"] == "room_air_B"]
    start = ts[0]
    n = len(prior_rows)
    for ch in ("mq2", "mq7", "mq135"):
        prior = [(start - timedelta(seconds=WINDOW_S) + timedelta(seconds=WINDOW_S * i / n), float(v))
                 for i, v in enumerate(prior_rows[ch])]
        tl[f"{ch}_bg"] = np.round(background_series(ts, list(tl[ch].astype(float)), prior=prior), 3)
    real["ts"] = pd.to_datetime(real["timestamp"], utc=True).dt.tz_convert(None)
    real = real.merge(tl[["ts", "mq2_bg", "mq7_bg", "mq135_bg"]], on="ts", how="left").drop(columns="ts")
    if real[["mq2_bg", "mq135_bg"]].isna().any().any():
        raise SystemExit("some real rows have no background (timeline mismatch)")
    return real


# ── Augmentation ────────────────────────────────────────────────────────────

def _frac_rise(v, bg):
    return np.maximum(0.0, v - bg) / (np.maximum(bg, 0.0) + RISE_STABILIZER)


def _shift_gas(rng, bg, frac, g):
    """New background (another room/temperature) with the same fractional rise times g."""
    s = np.exp(rng.uniform(np.log(0.6), np.log(6.0)))
    new_bg = max(0.0, (bg + RISE_STABILIZER) * s - RISE_STABILIZER)
    val = new_bg + frac * g * (new_bg + RISE_STABILIZER)
    return round(new_bg, 3), round(min(val, MQ_MAX), 2), s


def _scale_pm(rng, row, k):
    j = lambda: 1.0 + rng.normal(0, 0.02)
    pm25 = max(1.0, row["pm2_5"] * k * j())
    pm1 = min(pm25, max(0.5, row["pm1_0"] * k * j()))
    pm10 = max(pm25, row["pm10"] * k * j())
    return round(pm1, 1), round(pm25, 1), round(pm10, 1)


def _row(base, source, label, method, rng, pm, gas_out, scale):
    pm1, pm25, pm10 = pm
    out = {
        "label": label, "node_id": 30, "is_augmented": 1, "augmentation": method,
        "session_id": int(source["session_id"]), "seq_in_session": None,
        "source_session_id": int(source["session_id"]), "source_seq": int(source["seq_in_session"]),
        "base_session_id": int(base["session_id"]), "base_seq": int(base["seq_in_session"]),
        "location": base["location"], "temperature_c": base["temperature_c"], "humidity": base["humidity"],
        "pm1_0": pm1, "pm2_5": pm25, "pm10": pm10,
        "mq7": base["mq7"], "mq7_bg": base["mq7_bg"],
        "quality_flags": base["quality_flags"], "pm_scale_k": round(scale, 4),
    }
    for ch, (bg, val, s) in gas_out.items():
        out[ch], out[f"{ch}_bg"], out[f"{ch}_bg_shift"] = val, bg, round(s, 3)
    return out


def augment_node30(real: pd.DataFrame, n: int, seed: int) -> dict[str, pd.DataFrame]:
    rng = np.random.default_rng(seed)
    by = {l: g.reset_index(drop=True) for l, g in real.groupby("label")}
    no_source = real[real["label"].isin(NO_SOURCE)].reset_index(drop=True)
    out = {}

    def pick(df):
        return df.iloc[int(rng.integers(len(df)))]

    def no_source_gas(r):
        # same fractional rise (noise around background), +-15 %
        return {ch: _shift_gas(rng, r[f"{ch}_bg"], _frac_rise(r[ch], r[f"{ch}_bg"]), 1 + rng.normal(0, 0.15))
                for ch in GAS}

    # clean: real clean-box readings, PM scaled but kept at AQI <= 50
    rows = []
    while len(rows) < n:
        r = pick(by["clean"])
        k = rng.uniform(0.3, 1.9)
        pm = _scale_pm(rng, r, k)
        if pm[1] > GOOD_PM25_MAX:
            continue
        rows.append(_row(r, r, "clean", "clean_pm_scale+gas_background_shift", rng, pm, no_source_gas(r), k))
    out["clean"] = pd.DataFrame(rows)

    # regional_haze: real room-air readings, PM2.5 rescaled to 31-500
    rows = []
    while len(rows) < n:
        r = pick(by["regional_haze"])
        target = np.exp(rng.uniform(np.log(31), np.log(500)))
        k = target / r["pm2_5"]
        rows.append(_row(r, r, "regional_haze", "haze_pm_level+gas_background_shift", rng,
                         _scale_pm(rng, r, k), no_source_gas(r), k))
    out["regional_haze"] = pd.DataFrame(rows)

    # waste_burning: the coil's real gas rise on top of a real no-source reading
    # (clean or haze, PM rescaled). The coil added no PM at the node, so PM
    # is the base reading's.
    burn = by["waste_burning"]
    rows = []
    while len(rows) < n:
        src, base = pick(burn), pick(no_source)
        target = np.exp(rng.uniform(np.log(8), np.log(500)))
        k = target / base["pm2_5"]
        g = rng.uniform(0.7, 1.6)
        gas = {ch: _shift_gas(rng, base[f"{ch}_bg"],
                              max(_frac_rise(src[ch], src[f"{ch}_bg"]), _frac_rise(base[ch], base[f"{ch}_bg"])), g)
               for ch in GAS}
        rows.append(_row(base, src, "waste_burning", "coil_gas_rise_on_real_air+strength+background_shift",
                         rng, _scale_pm(rng, base, k), gas, k))
    out["waste_burning"] = pd.DataFrame(rows)

    # construction_dust: real powder readings, PM and gas rise scaled
    rows = []
    while len(rows) < n:
        r = pick(by["construction_dust"])
        k = np.exp(rng.uniform(np.log(0.5), np.log(1.6)))
        g = rng.uniform(0.7, 1.4)
        gas = {ch: _shift_gas(rng, r[f"{ch}_bg"], _frac_rise(r[ch], r[f"{ch}_bg"]), g) for ch in GAS}
        rows.append(_row(r, r, "construction_dust", "dust_pm_scale+gas_background_shift", rng,
                         _scale_pm(rng, r, k), gas, k))
    out["construction_dust"] = pd.DataFrame(rows)
    return out


DEVICE_B_FILES = {
    "industrial_emissions": "industrial emmision - gas joydevpur.csv",
    "vehicle_combustion": "vehicle combustion cowrasta gazipur.csv",
    "waste_decomposition": "waste decomposition moyla konabari.csv",
}


def augment_device_b(datas: Path, n: int, seed: int) -> dict[str, pd.DataFrame]:
    rng = np.random.default_rng(seed + 1)
    out = {}
    for label, fname in DEVICE_B_FILES.items():
        src = pd.read_csv(datas / fname)
        src["source_row"] = np.arange(len(src))
        idx = rng.integers(len(src), size=n)
        df = src.iloc[idx].reset_index(drop=True).copy()
        k = np.exp(rng.uniform(np.log(0.7), np.log(1.4), size=n))
        for c in ("PM1.0", "PM2.5", "PM10"):
            df[c] = np.round(df[c] * k * (1 + rng.normal(0, 0.02, size=n)), 1)
        df["PM2.5"] = np.maximum(df["PM2.5"], df["PM1.0"])
        df["PM10"] = np.maximum(df["PM10"], df["PM2.5"])
        for c in [c for c in src.columns if c.startswith("MQ")]:
            df[c] = np.round(df[c] * (1 + rng.normal(0, 0.02, size=n)), 1)
        df["Temperature_C"] = np.round(df["Temperature_C"] + rng.normal(0, 0.3, size=n), 1)
        df["Humidity_Percent"] = np.round(df["Humidity_Percent"] + rng.normal(0, 1.0, size=n), 1)
        df.insert(0, "label", label)
        df["is_augmented"] = 1
        df["augmentation"] = "resample+pm_scale_0.7-1.4+sensor_noise_2pct"
        df["pm_scale_k"] = np.round(k, 4)
        df["source_file"] = fname
        df["used_for_node30_model"] = 0
        out[label] = df
    return out


# ── README ──────────────────────────────────────────────────────────────────

README = """# training_data/

Training data for SourceSense's source classifier, built from the real
recordings in `Datas/` by

```
cd backend
python -m app.ml.build_training_data --datas ../Datas --out ../training_data
```

Same seed, same files: the script is deterministic.

**Real and augmented data are kept apart.** `real/` holds measured readings
only. `augmented/` holds rows derived from them; every augmented row has
`is_augmented = 1`, the method that made it, and the real reading(s) it came
from. Augmented rows are used for training only, never for testing.

## real/

| File | Rows | What |
| --- | --- | --- |
| `node30_room_sessions_with_background.csv` | {n_real} | Node 30, room tests of 2026-12-10 (6 sessions: {real_counts}). Same rows as `Datas/ready dataset/node30_room_sessions_labelled.csv`, plus `mq2_bg`, `mq7_bg`, `mq135_bg`. |

`*_bg` is the gas background the live service would have had before the
reading: the {pct:.0f}th percentile of that channel over the previous {win_h:.0f} h
(`backend/app/services/gas_baseline.py`, the same code the server runs). The
recording starts with the coil already lit, so the 2 h before it were filled
with the same room's no-source air (room air B) as a stand-in.

## augmented/ (node 30, used to train node 30's model)

{rows_per_class:,} rows per class.

| File | Built from | Method |
| --- | --- | --- |
| `node30_clean_augmented.csv` | 165 closed-box readings | PM scaled 0.3x-1.9x, kept at PM2.5 <= 30 (AQI <= 50). Gas background shifted (below). |
| `node30_regional_haze_augmented.csv` | 409 room-air readings | PM2.5 rescaled to 31-500 (size mix kept). Gas background shifted. |
| `node30_waste_burning_augmented.csv` | 78 coil readings + 574 no-source readings | The coil's real gas rise (fraction above background, MQ-2 and MQ-135) x 0.7-1.6, placed on a real clean or haze reading rescaled to PM2.5 8-500. PM is the base reading's: the coil added none at the node. |
| `node30_construction_dust_augmented.csv` | 350 powder readings | PM scaled 0.5x-1.6x, gas rise x 0.7-1.4. Gas background shifted. |

**Gas background shift:** the reading's fractional gas rise above background
is kept, and the background itself is moved to (bg + 10) x s - 10 with s
between 0.6 and 6. On 2026-12-10 node 30 read MQ-135 about 5 with no source;
on 2026-12-15, in a warmer and more humid room, about 25. The shift teaches
the model that the background level itself says nothing about the source.

**Assumptions** (stated, not measured):
* Gas rises scale with the background as a fraction (a MOX sensor's response
  is roughly proportional to its clean-air level over a small range).
* PM channels scale together with ~2 % independent noise, keeping the size mix.
* A stronger or weaker smoke source changes the gas rise by 0.7x-1.6x.
* The coil (mosquito coil) stands in for waste burning. Real waste burning
  will also add PM; that has not been recorded yet.

## augmented/device_b/ (reference only, NOT used for node 30)

{rows_per_class:,} rows per site, resampled from the second device's field
files of 2026-10-16 (Gazipur) with PM scaled 0.7x-1.4x and 2 % sensor noise.

| File | Built from |
| --- | --- |
| `industrial_emissions_augmented.csv` | `Datas/industrial emmision - gas joydevpur.csv` (641 rows) |
| `vehicle_combustion_augmented.csv` | `Datas/vehicle combustion cowrasta gazipur.csv` (553 rows) |
| `waste_decomposition_augmented.csv` | `Datas/waste decomposition moyla konabari.csv` (224 rows) |

Not used to train node 30's model: device B's MQ scale is different (MQ-135
about 300 in ordinary air vs 5-25 on node 30), its gas sensors barely moved
at any site (2-5 % variation), and each site is one session. To add these
classes to node 30, record them with node 30.

## How the model uses this

```
python -m app.ml.train_real --csv ../training_data/real/node30_room_sessions_with_background.csv \\
  --augmented-extra ../training_data/augmented/node30_*_augmented.csv \\
  --features pm10_pm25_ratio,pm1_pm25_ratio,pm2_5,pm10,mq2_rise,mq135_rise \\
  --trim 5 --test-per-class 1 --min-train-per-class 1 --time-block 0.35 \\
  --out ../training_data/model_eval --promote --node-model 30
```

Test sets are real readings only (whole held-out sessions, or the last block
of a one-session class). Augmented rows built from a test reading are dropped
from training for that run.
"""


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--datas", type=Path, default=Path("../Datas"))
    ap.add_argument("--out", type=Path, default=Path("../training_data"))
    ap.add_argument("--rows-per-class", type=int, default=ROWS_PER_CLASS)
    ap.add_argument("--seed", type=int, default=SEED)
    a = ap.parse_args(argv)

    (a.out / "real").mkdir(parents=True, exist_ok=True)
    (a.out / "augmented" / "device_b").mkdir(parents=True, exist_ok=True)
    real = real_with_background(a.datas)
    files = {}
    p = a.out / "real" / "node30_room_sessions_with_background.csv"
    real.to_csv(p, index=False)
    files[str(p.relative_to(a.out))] = len(real)
    for label, df in augment_node30(real, a.rows_per_class, a.seed).items():
        p = a.out / "augmented" / f"node30_{label}_augmented.csv"
        df.to_csv(p, index=False)
        files[str(p.relative_to(a.out))] = len(df)
    for label, df in augment_device_b(a.datas, a.rows_per_class, a.seed).items():
        p = a.out / "augmented" / "device_b" / f"{label}_augmented.csv"
        df.to_csv(p, index=False)
        files[str(p.relative_to(a.out))] = len(df)

    sha = {f: hashlib.sha256((a.out / f).read_bytes()).hexdigest()[:12] for f in files}
    manifest = {"seed": a.seed, "rows_per_class": a.rows_per_class, "files": files, "sha256_12": sha,
                "gas_background": {"percentile": PERCENTILE, "window_s": WINDOW_S},
                "real_rows_per_class": real["label"].value_counts().to_dict()}
    (a.out / "manifest.json").write_text(json.dumps(manifest, indent=2), encoding="utf-8")
    counts = ", ".join(f"{k} {v}" for k, v in sorted(real["label"].value_counts().items()))
    (a.out / "README.md").write_text(README.format(
        n_real=len(real), real_counts=counts, pct=PERCENTILE, win_h=WINDOW_S / 3600,
        rows_per_class=a.rows_per_class), encoding="utf-8")
    print(json.dumps(manifest, indent=2))


if __name__ == "__main__":
    main()
