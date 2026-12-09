"""
SourceSense – turn the 2026-12-09 room recordings into a labelled training set.

Input: the CSV exports in Datas/ (node 30, 2 s cadence, plus the three field
files from a second device). Output: Datas/ready dataset/.

Why the files are re-segmented by time instead of trusted by file name
---------------------------------------------------------------------
The exports overlap. "humid haze + dust .csv" starts at 18:15:54 UTC, the same
first row as "regional haze + waste burn.csv", and "clean.csv" (18:26-18:29)
lies inside both. Merging all node-30 rows on their timestamp gives one
continuous timeline, and each experiment is a clear phase of it:

  UTC (local = UTC+6)   phase                          label used
  18:15:54-18:22:29     mosquito coil smoke, room air  waste_burning (on haze)
  18:22:30-18:29:59     box being closed, PM decaying  excluded (transition)
  18:30:00-18:44:59     near-closed box, PM steady     clean
  18:45:00-18:45:59     box opened, PM rising          excluded (transition)
  18:46:00-dust start   room air, no source            regional_haze (session A)
  dust start-18:59:59   powder puffs, event 1          construction_dust
  19:02:00-19:09:59     powder puffs, event 2          construction_dust
  19:10:00-19:18:00     powder settling in room air    excluded (ambiguous mix)
  19:18:38-19:32:51     room air, no source            regional_haze (session B)

"Pure" waste burning
--------------------
The coil burned in room air that already carried regional haze, so each
burning reading is haze + coil. The coil's own contribution is estimated per
reading as  increment = max(0, reading - haze baseline):

  * PM baseline: median of haze session A (room air 18:46-18:48, the haze
    measurement nearest in time to the burn; outdoor haze drifts over hours).
  * Gas baseline: median of haze session B (19:18-19:32, MQ heater at
    28-32 degC, closest to the burn's 24-27 degC; session A follows the hot
    closed box and its MQ readings are depressed).

Dust tail rule
--------------
Between powder puffs the PM decays towards room level and its size mix becomes
that of the haze (PM10/PM2.5 and PM1/PM2.5 inside the haze sessions' 1st-99th
percentile band). Those dust-session readings cannot be told from haze by any
sensor on the node, so they are excluded ("dust_tail_haze_like") instead of
being taught as dust.

Haze level augmentation
-----------------------
Regional haze over the city changes in concentration from hour to hour but
keeps its size mix and leaves the gas sensors alone. The two haze sessions sit
at PM2.5 ~150 and ~330 only, so each haze reading is also copied with its three
PM channels scaled by k (log-uniform 0.3-2.5), gases unchanged. Flagged
is_augmented = 1, training only.

The increments are the pure-burning signature. Augmented training rows add
an increment to a real haze or clean reading (burning in thicker or cleaner
air than on the day). They are flagged is_augmented = 1, carry the ids of the
two real rows they come from, and are never used for testing.

Run:
    python -m app.ml.prepare_room_dataset --datas "../Datas"
"""
from __future__ import annotations

import argparse
import json
from pathlib import Path

import numpy as np
import pandas as pd

NODE_FILES = ["clean.csv", "regional haze.csv", "regional haze + waste burn.csv", "humid haze + dust .csv"]
FIELD_FILES = {
    "industrial emmision - gas joydevpur.csv": ("industrial_emissions", "Joydevpur, Gazipur (gas industry)"),
    "vehicle combustion cowrasta gazipur.csv": ("vehicle_combustion", "Chowrasta, Gazipur (traffic)"),
    "waste decomposition moyla konabari.csv": ("waste_decomposition", "Konabari, Gazipur (waste dump)"),
}
SENSORS = ["pm1_0", "pm2_5", "pm10", "mq2", "mq7", "mq135", "temperature_c", "humidity"]
UTC_OFFSET_H = 6
AUG_PER_BASE = 1          # augmented rows per real baseline row
HAZE_LEVEL_K = (0.3, 2.5)  # haze PM scale range for level augmentation
HAZE_LEVEL_COPIES = 2
SEED = 42

T = lambda s: pd.Timestamp(f"2026-12-09T{s}Z")  # noqa: E731
# (session_id, name, label, start, end, note)
SEGMENTS = [
    (1, "coil_on_haze", "waste_burning", T("18:15:54"), T("18:22:29"),
     "Mosquito coil smoke in room air (regional haze background)."),
    (None, "box_closing", "excluded", T("18:22:30"), T("18:29:59"),
     "Transition: box being closed, PM decaying from haze to clean level."),
    (2, "closed_box", "clean", T("18:30:00"), T("18:44:59"),
     "Near-closed box, PM steady at its low level."),
    (None, "box_opening", "excluded", T("18:45:00"), T("18:45:59"),
     "Transition: box opened, PM rising back to room level."),
    (3, "room_air_A", "regional_haze", T("18:46:00"), None,  # end = dust start
     "Room air, no local source, just after the box test."),
    (4, "powder_puff_1", "construction_dust", None, T("18:59:59"),
     "Powder flicked in front of the node, first event."),
    (5, "powder_puff_2", "construction_dust", T("19:02:00"), T("19:09:59"),
     "Powder flicked in front of the node, second event."),
    (None, "powder_settling", "excluded", T("19:10:00"), T("19:18:00"),
     "Ambiguous: fine powder settling in hazy room air."),
    (6, "room_air_B", "regional_haze", T("19:18:01"), T("19:33:00"),
     "Room air, no local source."),
]
DUST_START_PM25 = 250.0   # first reading after 18:48 above this marks the first puff


def load_node30(datas: Path) -> tuple[pd.DataFrame, dict]:
    """All node-30 rows from every export, merged on timestamp."""
    header = pd.read_csv(datas / "regional haze.csv", nrows=0).columns
    frames, per_file = [], {}
    for name in NODE_FILES:
        no_header = not open(datas / name, encoding="utf-8").readline().startswith("Timestamp")
        df = pd.read_csv(datas / name, header=None if no_header else 0,
                         names=header if no_header else None, low_memory=False)
        raw = len(df)
        df = df.dropna(subset=["Timestamp", "PM2.5"])
        df["t"] = pd.to_datetime(df["Timestamp"], utc=True)
        df["file"] = name
        per_file[name] = {"rows_in_file": raw, "rows_with_data": len(df),
                          "header_missing": no_header,
                          "first_utc": str(df["t"].min()), "last_utc": str(df["t"].max()),
                          "duplicate_timestamps": int(df["t"].duplicated().sum())}
        frames.append(df)
    allrows = pd.concat(frames)
    files_of = allrows.groupby("t")["file"].agg(lambda s: "; ".join(sorted(set(s))))
    df = allrows.drop_duplicates("t").set_index("t").sort_index()
    df["source_files"] = files_of
    out = pd.DataFrame({
        "timestamp": df.index,
        "pm1_0": df["PM1.0"].astype(float), "pm2_5": df["PM2.5"].astype(float),
        "pm10": df["PM10"].astype(float), "mq2": df["MQ2"].astype(float),
        "mq7": df["MQ7"].astype(float), "mq135": df["MQ135"].astype(float),
        "temperature_c": df["Temperature_C"].astype(float), "humidity": df["Humidity_Percent"].astype(float),
        "reading_id": df["id"], "received_at": df["created_at"],
        "old_model_label": df["classifier_label"], "source_files": df["source_files"],
    }).reset_index(drop=True)
    return out, per_file


def segment(df: pd.DataFrame) -> pd.DataFrame:
    t = df["timestamp"]
    after = df[(t >= T("18:48:00")) & (df["pm2_5"] > DUST_START_PM25)]
    dust_start = after["timestamp"].min()
    df["session_id"], df["session_name"], df["label"], df["segment_note"] = np.nan, "", "", ""
    for sid, name, label, start, end, note in SEGMENTS:
        start = dust_start if start is None else start
        end = dust_start - pd.Timedelta(seconds=1) if end is None else end
        m = (t >= start) & (t <= end)
        df.loc[m, ["session_name", "label", "segment_note"]] = [name, label, note]
        df.loc[m, "session_id"] = sid
    df.loc[df["label"] == "", ["session_name", "label", "segment_note"]] = ["outside_experiments", "excluded", "Not in any phase."]
    return df


def clean_rows(df: pd.DataFrame) -> tuple[pd.DataFrame, pd.DataFrame]:
    """Quality rules. Returns (kept, dropped with a reason)."""
    reasons = pd.Series("", index=df.index)
    reasons[df["label"] == "excluded"] = "transition_or_ambiguous_phase"
    bad_pm = (df["pm2_5"] <= 0) | (df["pm10"] < df["pm2_5"]) | (df["pm1_0"] > df["pm2_5"])
    reasons[(reasons == "") & bad_pm] = "pm_inconsistent"
    reasons[(reasons == "") & df[["pm2_5", "pm10", "mq2", "mq135"]].isna().any(axis=1)] = "missing_value"
    reasons[(reasons == "") & ((df["mq2"] >= 1015) | (df["mq135"] >= 1015))] = "mq_saturated"
    dropped = df[reasons != ""].assign(drop_reason=reasons[reasons != ""])
    return df[reasons == ""].copy(), dropped


def drop_dust_tail(df: pd.DataFrame) -> tuple[pd.DataFrame, pd.DataFrame, dict]:
    """Dust readings whose size mix lies inside the haze band (see module doc)."""
    haze = df[df["label"] == "regional_haze"]
    r, f = haze["pm10"] / haze["pm2_5"], haze["pm1_0"] / haze["pm2_5"]
    band = {"pm10_pm25_max": round(float(r.quantile(0.99)), 3), "pm1_pm25_min": round(float(f.quantile(0.01)), 3)}
    m = ((df["label"] == "construction_dust") & (df["pm10"] / df["pm2_5"] <= band["pm10_pm25_max"])
         & (df["pm1_0"] / df["pm2_5"] >= band["pm1_pm25_min"]))
    return df[~m].copy(), df[m].assign(drop_reason="dust_tail_haze_like"), band


def haze_levels(labelled: pd.DataFrame, rng: np.random.Generator) -> pd.DataFrame:
    rows = []
    for _, b in labelled[labelled["label"] == "regional_haze"].iterrows():
        for k in np.exp(rng.uniform(np.log(HAZE_LEVEL_K[0]), np.log(HAZE_LEVEL_K[1]), HAZE_LEVEL_COPIES)):
            r = {c: b[c] for c in ("node_id", "location", "temperature_c", "humidity", "mq2", "mq7", "mq135", "quality_flags")}
            for c in ("pm1_0", "pm2_5", "pm10"):
                r[c] = round(float(b[c]) * k, 1)
            r.update(label="regional_haze", is_augmented=1, session_id=int(b["session_id"]), seq_in_session=np.nan,
                     source_session_id=int(b["session_id"]), source_seq=int(b["seq_in_session"]),
                     base_session_id=int(b["session_id"]), base_seq=int(b["seq_in_session"]),
                     session_name=f"aug_level_{b['session_name']}", haze_scale_k=round(float(k), 3),
                     segment_note="Augmented: real haze reading with its PM channels scaled by k.")
            rows.append(r)
    return pd.DataFrame(rows)


def finish_schema(df: pd.DataFrame) -> pd.DataFrame:
    """The column layout of GET /api/v1/classifier/dataset.csv, plus provenance columns."""
    df = df.sort_values("timestamp").copy()
    df["session_id"] = df["session_id"].astype(int)
    df["seq_in_session"] = df.groupby("session_id").cumcount()
    g = df.groupby("session_id")["timestamp"]
    df["session_started_at"] = g.transform("min").dt.strftime("%Y-%m-%dT%H:%M:%S+00:00")
    df["session_ended_at"] = g.transform("max").dt.strftime("%Y-%m-%dT%H:%M:%S+00:00")
    df["node_id"] = 30
    df["location"] = "Indoor room test, Gazipur"
    df["distance_m"] = np.nan
    # MQ-7 read 0 for the whole day (heater/wiring); flag it like the backend does.
    df["quality_flags"] = np.where(df["mq7"] <= 1.0, json.dumps({"mq7": "failed_read"}), "{}")
    df["is_augmented"] = 0
    df["local_time"] = (df["timestamp"] + pd.Timedelta(hours=UTC_OFFSET_H)).dt.strftime("%Y-%m-%d %H:%M:%S")
    df["timestamp"] = df["timestamp"].dt.strftime("%Y-%m-%dT%H:%M:%S+00:00")
    cols = ["session_id", "label", "node_id", "session_started_at", "session_ended_at", "location",
            "distance_m", "seq_in_session", "reading_id", "timestamp", "received_at", *SENSORS,
            "quality_flags", "is_augmented", "session_name", "segment_note", "local_time",
            "source_files", "old_model_label"]
    return df[cols]


def pure_burning(labelled: pd.DataFrame) -> tuple[pd.DataFrame, dict]:
    burn = labelled[labelled["label"] == "waste_burning"]
    pm_ref = labelled[labelled["session_name"] == "room_air_A"]
    gas_ref = labelled[labelled["session_name"] == "room_air_B"]
    base = {k: float(pm_ref[k].median()) for k in ("pm1_0", "pm2_5", "pm10")}
    base.update({k: float(gas_ref[k].median()) for k in ("mq2", "mq135")})
    inc = burn[["session_id", "seq_in_session", "timestamp", "local_time"]].copy()
    for k, b in base.items():
        inc[f"{k}_reading"] = burn[k]
        inc[f"{k}_haze_baseline"] = round(b, 2)
        inc[f"{k}_burning_increment"] = (burn[k] - b).clip(lower=0).round(2)
    return inc, base


def augment(labelled: pd.DataFrame, inc: pd.DataFrame, rng: np.random.Generator) -> pd.DataFrame:
    """Burning increments on top of real haze and clean readings (training only)."""
    bases = labelled[labelled["label"].isin(["regional_haze", "clean"])]
    rows = []
    for _, b in bases.iterrows():
        for j in rng.choice(len(inc), size=AUG_PER_BASE, replace=False):
            d = inc.iloc[j]
            if d["mq2_burning_increment"] + d["mq135_burning_increment"] < 5:   # coil signal too weak to teach
                continue
            r = {k: b[k] for k in ("node_id", "location", "temperature_c", "humidity", "mq7", "quality_flags")}
            for k in ("pm1_0", "pm2_5", "pm10", "mq2", "mq135"):
                r[k] = round(b[k] + d[f"{k}_burning_increment"], 2)
            r.update(label="waste_burning", is_augmented=1,
                     session_id=int(d["session_id"]), seq_in_session=np.nan,
                     source_session_id=int(d["session_id"]), source_seq=int(d["seq_in_session"]),
                     base_session_id=int(b["session_id"]), base_seq=int(b["seq_in_session"]),
                     session_name=f"aug_coil_on_{b['session_name']}",
                     segment_note="Augmented: pure coil increment added to a real reading of the base session.")
            rows.append(r)
    return pd.DataFrame(rows)


# ── Analysis ──────────────────────────────────────────────────────────────────

def describe_session(s: pd.DataFrame) -> dict:
    ts = pd.to_datetime(s["timestamp"])
    out = {"readings": len(s), "start_local": s["local_time"].iloc[0], "end_local": s["local_time"].iloc[-1],
           "duration_s": int((ts.max() - ts.min()).total_seconds())}
    for k in ("pm1_0", "pm2_5", "pm10", "mq2", "mq135", "temperature_c", "humidity"):
        i_max, i_min = s[k].idxmax(), s[k].idxmin()
        out[k] = {"median": round(float(s[k].median()), 1), "min": round(float(s[k].min()), 1),
                  "min_at": s.loc[i_min, "local_time"][11:], "max": round(float(s[k].max()), 1),
                  "max_at": s.loc[i_max, "local_time"][11:]}
    ratio = s["pm10"] / s["pm2_5"]
    fine = s["pm1_0"] / s["pm2_5"]
    out["pm10_over_pm25"] = {"median": round(float(ratio.median()), 2), "max": round(float(ratio.max()), 2)}
    out["pm1_over_pm25"] = {"median": round(float(fine.median()), 2)}
    return out


def rise_events(tl: pd.DataFrame, col: str, baseline: float, factor: float, min_abs: float) -> list:
    """Times where a channel first rises above baseline*factor (and +min_abs), with its peak."""
    above = (tl[col] > baseline * factor) & (tl[col] > baseline + min_abs)
    gap = tl["timestamp"].diff().dt.total_seconds().fillna(0) > 10   # a data gap ends an event
    events, start = [], None
    for i, a, g in zip(tl.index, above, gap):
        if g and start is not None:
            events.append((start, i - 1))
            start = None
        if a and start is None:
            start = i
        if not a and start is not None:
            events.append((start, i))
            start = None
    if start is not None:
        events.append((start, tl.index[-1]))
    out = []
    for a, b in events:
        seg = tl.loc[a:b]
        if len(seg) < 3:
            continue
        pk = seg[col].idxmax()
        out.append({"rise_local": tl.loc[a, "local_time"][11:], "peak_local": tl.loc[pk, "local_time"][11:],
                    "back_below_local": tl.loc[b, "local_time"][11:], "peak": round(float(seg[col].max()), 1),
                    "rise_to_peak_s": int((tl.loc[pk, "timestamp"] - tl.loc[a, "timestamp"]).total_seconds())})
    return out


def field_device(datas: Path) -> tuple[pd.DataFrame, dict]:
    frames, info = [], {}
    for name, (label, place) in FIELD_FILES.items():
        df = pd.read_csv(datas / name)
        n = len(df)
        df = df.dropna(subset=["PM2.5"]).drop_duplicates("Timestamp")
        df["timestamp"] = pd.to_datetime(df["Timestamp"])
        df["label"], df["location"], df["device"] = label, place, "device_B_field"
        gaps = int((df["timestamp"].diff().dt.total_seconds() > 10).sum())
        stats = {}
        for k in ("PM1.0", "PM2.5", "PM10", "MQ2", "MQ4", "MQ6", "MQ7", "MQ8", "MQ131", "MQ135", "Temperature_C", "Humidity_Percent"):
            stats[k] = {"median": round(float(df[k].median()), 1), "min": float(df[k].min()), "max": float(df[k].max()),
                        "max_at": str(df.loc[df[k].idxmax(), "timestamp"].time()),
                        "cv_pct": round(float(df[k].std() / df[k].mean() * 100), 1)}
        info[name] = {"label": label, "place": place, "rows": n, "kept": len(df), "gaps_over_10s": gaps,
                      "start": str(df["timestamp"].min()), "end": str(df["timestamp"].max()),
                      "pm10_over_pm25_median": round(float((df["PM10"] / df["PM2.5"]).median()), 2), "stats": stats}
        frames.append(df.drop(columns=["Timestamp"]))
    return pd.concat(frames), info


def main(argv=None) -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--datas", type=Path, required=True)
    args = ap.parse_args(argv)
    datas = args.datas
    out = datas / "ready dataset"
    out.mkdir(exist_ok=True)

    raw, per_file = load_node30(datas)
    seg = segment(raw)
    kept, dropped = clean_rows(seg)
    kept, tail, haze_band = drop_dust_tail(kept)
    dropped = pd.concat([dropped, tail])
    labelled = finish_schema(kept)
    inc, base = pure_burning(labelled)
    aug = augment(labelled, inc, np.random.default_rng(SEED))
    levels = haze_levels(labelled, np.random.default_rng(SEED + 1))

    # Timeline for analysis (all rows, all phases)
    tl = seg.sort_values("timestamp").reset_index(drop=True)
    tl["local_time"] = (tl["timestamp"] + pd.Timedelta(hours=UTC_OFFSET_H)).dt.strftime("%Y-%m-%d %H:%M:%S")
    gas_base = labelled[labelled["session_name"] == "room_air_B"]
    analysis = {
        "generated_from": per_file,
        "timezone_note": "Local times are UTC+6 (Dhaka). Recording ran 00:15-01:32 local on 2026-12-10.",
        "mq7": "MQ-7 read 0 on every node-30 row: the channel is dead (heater, wiring or divider). It is not used.",
        "segments": {},
        "haze_baseline_for_pure_burning": base,
        "haze_size_band_for_dust_tail_rule": haze_band,
        "rise_events": {
            "mq2": rise_events(tl, "mq2", float(gas_base["mq2"].median()), 1.4, 20),
            "mq135": rise_events(tl, "mq135", float(gas_base["mq135"].median()), 2.0, 8),
            "pm2_5": rise_events(tl, "pm2_5", float(labelled[labelled.session_name == "room_air_B"]["pm2_5"].median()), 1.3, 60),
        },
        "pure_burning_increment": {k: {"median": round(float(inc[f"{k}_burning_increment"].median()), 1),
                                       "p90": round(float(inc[f"{k}_burning_increment"].quantile(0.9)), 1),
                                       "max": round(float(inc[f"{k}_burning_increment"].max()), 1)}
                                   for k in base},
        "row_counts": {"node30_rows_merged": len(seg), "kept_labelled": len(labelled),
                       "dropped": dropped["drop_reason"].value_counts().to_dict(),
                       "per_label": labelled["label"].value_counts().to_dict(),
                       "augmented_burning_rows": len(aug), "augmented_haze_level_rows": len(levels)},
    }
    for (sid, name), s in labelled.groupby(["session_id", "session_name"]):
        analysis["segments"][f"{sid}_{name}"] = {"label": s["label"].iloc[0], **describe_session(s)}
    for name in ("box_closing", "box_opening", "powder_settling"):
        s = tl[tl["session_name"] == name]
        if len(s):
            s = s.assign(timestamp=s["timestamp"].dt.strftime("%Y-%m-%dT%H:%M:%S+00:00"))
            analysis["segments"][f"excluded_{name}"] = {"label": "excluded", **describe_session(s.reset_index(drop=True))}
    field, field_info = field_device(datas)
    analysis["device_B_field_files"] = field_info

    labelled.to_csv(out / "node30_room_sessions_labelled.csv", index=False)
    aug.to_csv(out / "node30_waste_burning_augmented_train_only.csv", index=False)
    inc.to_csv(out / "node30_pure_waste_burning_increment.csv", index=False)
    levels.to_csv(out / "node30_haze_levels_augmented_train_only.csv", index=False)
    dropped.assign(timestamp=dropped["timestamp"].dt.strftime("%Y-%m-%dT%H:%M:%S+00:00")).to_csv(
        out / "node30_excluded_rows.csv", index=False)
    field.to_csv(out / "deviceB_field_sessions_cleaned.csv", index=False)
    tl_out = tl.assign(timestamp=tl["timestamp"].dt.strftime("%Y-%m-%dT%H:%M:%S+00:00"))
    tl_out[["timestamp", "local_time", "session_name", "label", *SENSORS, "source_files"]].to_csv(
        out / "node30_full_timeline.csv", index=False)
    (out / "analysis.json").write_text(json.dumps(analysis, indent=2, default=str), encoding="utf-8")
    print(json.dumps(analysis["row_counts"], indent=2))


if __name__ == "__main__":
    main()
