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


# Gas backgrounds node 30 has actually shown with no source nearby: MQ-2 33-54
# and MQ-135 0.4-25 (2026-12-10 room, 2026-12-15 warmer room). Augmented runs
# move the background inside these limits plus a margin, never beyond.
BG_RANGE = {"mq2": (28.0, 75.0), "mq135": (0.5, 35.0)}
RUN_LEN = (15, 45)         # readings per augmented run (real sessions: 63-346)
PM_NOISE = 0.01            # per-reading PM jitter on top of the real reading's own noise


def _room_backgrounds(rng) -> dict:
    """One room per run: a shared warm/humid factor moves both gas backgrounds."""
    u = rng.uniform(0, 1)
    out = {}
    for ch, (lo, hi) in BG_RANGE.items():
        v = float(np.clip(u + rng.normal(0, 0.15), 0, 1))
        out[ch] = lo + (hi - lo) * v
    return out


def _shift_gas(bg, frac, g, target_bg, base_bg):
    """
    Move this reading's background by the run's factor (target over the base
    run's first background) and keep its fractional rise times g.
    """
    s = (target_bg + RISE_STABILIZER) / (max(base_bg, 0.0) + RISE_STABILIZER)
    new_bg = max(0.0, (bg + RISE_STABILIZER) * s - RISE_STABILIZER)
    val = new_bg + frac * g * (new_bg + RISE_STABILIZER)
    return round(new_bg, 3), round(min(val, MQ_MAX), 2), s


def _scale_pm(rng, row, k, pm_cap):
    """PMS7003 reports whole ug/m3, with PM1 <= PM2.5 <= PM10."""
    j = lambda: 1.0 + rng.normal(0, PM_NOISE)
    pm25 = min(pm_cap["pm2_5"], max(1.0, row["pm2_5"] * k * j()))
    pm1 = min(pm25, max(1.0, row["pm1_0"] * k * j()))
    pm10 = min(pm_cap["pm10"], max(pm25, row["pm10"] * k * j()))
    return float(round(pm1)), float(round(pm25)), float(round(pm10))


def _row(base, source, label, method, pm, gas_out, scale, run_id, run_seq):
    pm1, pm25, pm10 = pm
    out = {
        "label": label, "node_id": 30, "is_augmented": 1, "augmentation": method,
        "aug_run": run_id, "aug_seq": run_seq,
        "timestamp_of_base_reading": base["timestamp"],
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
    """
    Augmented rows come in runs, like recordings: a run is a stretch of
    consecutive real readings from one session, replayed with one PM level,
    one room (gas background) and one source strength for the whole run, so
    the reading-to-reading behaviour is the real sensor's.
    """
    rng = np.random.default_rng(seed)
    real = real.sort_values(["session_id", "seq_in_session"]).reset_index(drop=True)
    sessions = {sid: g.reset_index(drop=True) for sid, g in real.groupby("session_id")}
    by_label = {l: sorted(g["session_id"].unique()) for l, g in real.groupby("label")}
    no_source_sids = sorted(real.loc[real["label"].isin(NO_SOURCE), "session_id"].unique())
    pm_cap = {"pm2_5": float(real["pm2_5"].max()), "pm10": float(real["pm10"].max())}
    counter = {"n": 0}

    def run_of(sid, length=None):
        g = sessions[sid]
        L = min(len(g), length or int(rng.integers(*RUN_LEN)))
        start = int(rng.integers(0, len(g) - L + 1))
        return g.iloc[start:start + L].reset_index(drop=True)

    def new_run_id(label):
        counter["n"] += 1
        return f"aug-{label}-{counter['n']:04d}"

    def gas_for(base, src, g, room, base0):
        out = {}
        for ch in GAS:
            frac = _frac_rise(src[ch], src[f"{ch}_bg"])
            if src is not base:  # source rise on top of the base air's own wiggle
                frac = max(frac, _frac_rise(base[ch], base[f"{ch}_bg"]))
            out[ch] = _shift_gas(base[f"{ch}_bg"], frac, g, room[ch], base0[f"{ch}_bg"])
        return out

    def build(label, method, k_fn, g_fn, src_sids, base_sids=None):
        rows = []
        while len(rows) < n:
            src_run = run_of(int(rng.choice(src_sids)))
            base_run = run_of(int(rng.choice(base_sids)), len(src_run)) if base_sids else src_run
            L = min(len(src_run), len(base_run))
            k = k_fn(base_run)
            if k is None:
                continue
            g, room, run_id = g_fn(), _room_backgrounds(rng), new_run_id(label)
            for i in range(L):
                if len(rows) >= n:
                    break
                b, s_ = base_run.iloc[i], src_run.iloc[i]
                rows.append(_row(b, s_, label, method, _scale_pm(rng, b, k, pm_cap),
                                 gas_for(b, s_, g, room, base_run.iloc[0]), k, run_id, i))
        return pd.DataFrame(rows)

    def level_k(lo, hi):
        """Scale so the run's median PM2.5 lands at a log-uniform target in [lo, hi]."""
        def f(run):
            target = np.exp(rng.uniform(np.log(lo), np.log(hi)))
            return target / float(run["pm2_5"].median())
        return f

    def clean_k(run):
        k = rng.uniform(0.3, 1.9)
        return k if float(run["pm2_5"].max()) * k <= GOOD_PM25_MAX else None

    one = lambda: 1.0
    out = {
        # clean: closed-box runs, PM kept at AQI <= 50 (sets the gas floor only)
        "clean": build("clean", "clean_run_pm_scale+room_background", clean_k, one, by_label["clean"]),
        # regional_haze: room-air runs at another haze level, median PM2.5 31-500
        "regional_haze": build("regional_haze", "haze_run_pm_level+room_background",
                               level_k(31, 500), one, by_label["regional_haze"]),
        # waste_burning: the coil's real gas-rise curve replayed on a real
        # no-source run (PM rescaled); the coil added no PM at the node.
        "waste_burning": build("waste_burning", "coil_rise_curve_on_real_air_run+strength+room_background",
                               level_k(8, 500), lambda: rng.uniform(0.7, 1.6),
                               by_label["waste_burning"], no_source_sids),
        # construction_dust: powder runs, PM and gas rise scaled
        "construction_dust": build("construction_dust", "dust_run_pm_scale+room_background",
                                   lambda run: float(np.exp(rng.uniform(np.log(0.5), np.log(1.6)))),
                                   lambda: rng.uniform(0.7, 1.4), by_label["construction_dust"]),
    }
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

{rows_per_class:,} rows per class, in **runs** that look like recordings: a run
is a stretch of 15-45 consecutive real readings from one session, replayed
with one PM level, one room and one source strength for the whole run. So the
reading-to-reading behaviour (noise, drift, the coil's rise and fall) is the
real sensor's, not independent random rows. Each row keeps `aug_run`,
`aug_seq` and `timestamp_of_base_reading` (when the real reading underneath
was measured; augmented rows have no time of their own).

| File | Built from | Method |
| --- | --- | --- |
| `node30_clean_augmented.csv` | closed-box runs (165 readings) | PM scaled 0.3x-1.9x, kept at PM2.5 <= 30 (AQI <= 50). Room background (below). Used only for the gas floor: clean is an AQI rule, not a model class. |
| `node30_regional_haze_augmented.csv` | room-air runs (409 readings) | Run rescaled so its median PM2.5 is 31-500 (size mix kept). Room background. |
| `node30_waste_burning_augmented.csv` | coil run (78 readings) on no-source runs (574 readings) | The coil's real gas-rise curve, reading by reading, x 0.7-1.6 strength, replayed on a real clean or haze run rescaled to median PM2.5 8-500. PM is the base run's: the coil added none at the node. |
| `node30_construction_dust_augmented.csv` | powder runs (350 readings) | PM scaled 0.5x-1.6x, gas rise x 0.7-1.4. Room background. |

**Like the real sensor:** PM is whole ug/m3 (the PMS7003 reports integers),
PM1 <= PM2.5 <= PM10, and PM never goes above the highest value node 30 has
reported (PM2.5 2,044, PM10 4,482). Temperature, humidity and MQ-7 are the
real reading's.

**Room background:** each run gets one room. A shared warm/humid factor moves
the MQ-2 background within 28-75 and the MQ-135 background within 0.5-35;
node 30 has shown 33-54 and 0.4-25 with no source (2026-12-10 room, then
the warmer 2026-12-15 room). Each reading keeps its real fractional gas rise
above background. This teaches the model that the background level itself
says nothing about the source.

**Assumptions** (stated, not measured):
* Gas rises scale with the background as a fraction (a MOX sensor's response
  is roughly proportional to its clean-air level over a small range).
* PM channels scale together (1 % extra jitter), keeping the size mix.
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
  --refit-all --out ../training_data/model_eval --promote --node-model 30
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
    files = {}
    p = a.out / "real" / "node30_room_sessions_with_background.csv"
    from_datas = a.datas.exists()
    if from_datas:
        real = real_with_background(a.datas)
        real.to_csv(p, index=False)
    else:  # Datas/ not here: augment from the committed real file, keep device_b as is
        real = pd.read_csv(p)
    files[str(p.relative_to(a.out))] = len(real)
    for label, df in augment_node30(real, a.rows_per_class, a.seed).items():
        p = a.out / "augmented" / f"node30_{label}_augmented.csv"
        df.to_csv(p, index=False)
        files[str(p.relative_to(a.out))] = len(df)
    for label in DEVICE_B_FILES:
        p = a.out / "augmented" / "device_b" / f"{label}_augmented.csv"
        if from_datas:
            augment_device_b(a.datas, a.rows_per_class, a.seed)[label].to_csv(p, index=False)
        if p.exists():
            files[str(p.relative_to(a.out))] = int(sum(1 for _ in open(p, encoding="utf-8")) - 1)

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
