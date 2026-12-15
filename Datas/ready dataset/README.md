# Ready dataset: room tests of 2026-12-10 and the node 30 source model

> **2026-12-15:** node 30's served model is now trained from `training_data/`
> (same real readings plus a gas-background column and 3,200 augmented rows per
> class). Its gas inputs are the rise above the node's own background instead
> of the fixed "floored" MQ values described below, which called ordinary air
> in a warmer room (MQ-135 25) waste burning. See `training_data/README.md`.
> MQ-7's 0 readings were the ESP32 ADC floor, not a dead channel (see
> `edge_device/README.md`).

Recorded by node 30 at a 2 s interval, 00:15 to 01:32 Dhaka time on 2026-12-10
(18:15 to 19:32 UTC on 12-09). All times below are Dhaka time.

Everything here is rebuilt by two commands (run in `backend/`):

```
python -m app.ml.prepare_room_dataset --datas "../Datas"
python -m app.ml.train_real --csv "../Datas/ready dataset/node30_room_sessions_labelled.csv" `
  --augmented "../Datas/ready dataset/node30_waste_burning_augmented_train_only.csv" `
  --augmented-extra "../Datas/ready dataset/node30_haze_levels_augmented_train_only.csv" `
  --out "../Datas/ready dataset/model_eval" `
  --features pm10_pm25_ratio,pm1_pm25_ratio,pm2_5,pm10,mq2_floored,mq135_floored `
  --trim 5 --test-per-class 1 --min-train-per-class 1 --time-block 0.35 --refit-all `
  --promote --node-model 30
```

## Files

| File | What it is |
| --- | --- |
| `node30_room_sessions_labelled.csv` | Cleaned, labelled real readings (1,002 rows, 6 sessions). Same columns as `/api/v1/classifier/dataset.csv`, plus provenance. **This is the training set.** |
| `node30_pure_waste_burning_increment.csv` | Coil smoke minus the haze baseline, per burning reading. The "pure waste burning" signal. |
| `node30_waste_burning_augmented_train_only.csv` | Pure coil increment added to real haze and clean readings (574 rows). Training only. |
| `node30_haze_levels_augmented_train_only.csv` | Haze readings with PM scaled 0.3x to 2.5x, gases unchanged (818 rows). Training only. |
| `node30_full_timeline.csv` | Every node 30 row of the night, merged across files, with its phase. |
| `node30_excluded_rows.csv` | The 175 rows left out, each with its reason. |
| `deviceB_field_sessions_cleaned.csv` | The three field files from the second device (Gazipur, 2026-10-16), cleaned. Not used for training (see below). |
| `analysis.json` | Every number in this file, per session: min, max, time of each, medians, rise events. |
| `model_eval/` | Model, model card and evaluation report for each run. |

## What the files actually contained

The four node 30 exports overlap. `humid haze + dust .csv` starts at the same
reading as `regional haze + waste burn.csv` (00:15:54), and `clean.csv`
(00:26 to 00:29) sits inside both. `clean.csv` also has no header row. So I
merged all rows on their timestamp (1,177 unique readings) and cut the night
into phases by what the sensors show, not by file name:

| Local time | Phase | Label | Readings |
| --- | --- | --- | --- |
| 00:15:54-00:22:29 | Mosquito coil smoke in room air | waste_burning (on haze) | 78 |
| 00:22:30-00:29:59 | Box being closed, PM decaying 147 to 25 | excluded (transition) | 107 |
| 00:30:00-00:44:59 | Near-closed box, steady | clean | 165 |
| 00:45:00-00:45:59 | Box opened, PM rising | excluded (transition) | 10 |
| 00:46:00-00:48:19 | Room air, no source (A) | regional_haze | 63 |
| 00:48:29-00:59:06 | Powder flicked, event 1 | construction_dust | 289 |
| 01:03:54-01:09:56 | Powder flicked, event 2 | construction_dust | 67 |
| 01:10:00-01:17:51 | Powder settling in room air | excluded (ambiguous) | 52 |
| 01:18:38-01:32:51 | Room air, no source (B) | regional_haze | 346 |

Note: `clean.csv` itself holds only the box-closing decay (PM2.5 72 down to
26), not clean air. The real clean period is the 15 minutes after it, which
was inside the other two exports. There are upload gaps (about 2 minutes at
00:22, 00:33, 00:40, 00:59-01:03, 01:06-01:08), so the burning phase has 78
readings, not the 190 a 6-minute recording at 2 s would give.

## Analysis per condition

| Session | PM2.5 median (min-max) | PM10/PM2.5 | PM1/PM2.5 | MQ-2 median (max, at) | MQ-135 median (max, at) | Temp °C |
| --- | --- | --- | --- | --- | --- | --- |
| Coil on haze | 145 (121-151) | 1.15 | 0.69 | 82 (174 at 00:16:27) | 38 (101 at 00:16:11) | 24-28 |
| Clean box | 16 (14-26) | 1.10 | 0.71 | 60 (64) | 2.9 (4.5) | 37-46 |
| Room air A | 154 (140-157) | 1.12 | 0.69 | 30 (36) | 0.0 (0.3) | 36-43 |
| Powder 1 | 488 (272-1612 at 00:49:26) | 1.23 (max 1.86) | 0.54 | 79 (193 at 00:50:09) | 9 (31 at 00:50:17) | 31-36 |
| Powder 2 | 711 (286-2044 at 01:03:59) | 1.21 (max 2.71) | 0.53 | 42 (293 at 01:05:06) | 4.8 (65 at 01:05:06) | 29-30 |
| Room air B | 330 (307-359) | 1.14 | 0.66 | 63 (81) | 6.8 (11.7) | 28-32 |

When readings rise (from `analysis.json`, rise = channel above its no-source level):

* **Coil smoke**: MQ-135 was already high at the first reading (00:15:54) and
  peaked 17 s later at 101; MQ-2 rose at 00:16:01 and peaked 26 s later at
  174. Both decayed over about 4 minutes (MQ-2 back to 80 by 00:19:49,
  MQ-135 still 30 to 45 until 00:22). PM did not move.
* **Powder**: PM2.5 jumps within 18 to 30 s of a flick (to 1612, 659, 800,
  1636, 752 in five bursts) and falls back in 1 to 5 minutes. MQ-2 and
  MQ-135 rose with the larger bursts too (MQ-2 193 and 293, MQ-135 31 and
  65), most likely from the powder's fragrance.
* **Clean box**: PM2.5 fell from 147 to 25 in about 5.5 minutes after
  closing, then sat at 14 to 26. Inside the box the node heated itself from
  33 to 46 °C.

Which sensor tells which condition apart:

* **Coil smoke** is a gas signal. MQ-135 at a median of 38 is 5x room air
  (6.8) and never below 18.7 while the smoke lasted. MQ-2 adds a short spike.
  The coil added **no measurable PM** at the node's distance: PM2.5 145
  against 154 in room air just after.
* **Powder dust** is a size signal. PM1/PM2.5 drops to 0.53 (haze 0.64 to
  0.70) and PM10/PM2.5 rises to 1.2 to 2.7 (haze 1.11 to 1.16). The PMS7003
  undercounts coarse particles, so PM10/PM2.5 understates it.
* **Haze vs clean** is the PM level.
* **MQ baselines drift with temperature.** With no source, MQ-2 read 30 (box
  just opened, 39 °C) up to 81, and MQ-135 read 0 to 12. Raw MQ values in
  that band say nothing about the source.
* **MQ-7 read 0 on every row**: the channel is dead (heater, wiring or
  divider). Check it before the demo; the model does not use it.
* Humidity followed the time of day and the box (38 to 63 %), not the
  source, so it is not used either.

## Pure waste burning (how the haze was taken out)

Each burning reading = haze + coil. The coil's own part is estimated as

    increment = max(0, reading - haze baseline)

* PM baseline: median of room air A (PM1 106, PM2.5 154, PM10 173): the haze
  measured closest in time to the burn.
* Gas baseline: median of room air B (MQ-2 62.8, MQ-135 6.8): MQ heater at
  28-32 °C, closest to the burn's 24-28 °C. Room air A comes straight out of
  the hot box and its MQ readings are depressed.

Result: MQ-135 increment median 31 (90th percentile 66, max 94), MQ-2 median
20 (p90 96, max 111), PM increments 0. So the "pure" coil signature from
this test is gas only. Assumption: the sensors add linearly over this small
range (a MOX sensor is not linear over large ranges).

Those increments, added to real haze and clean readings, give the model
burning at other haze levels than the 150 of the day. That matters: room
air B was at 330, and without these rows the model only ever saw burning at
PM 145.

## Cleaning rules

1. Merge exports on timestamp; drop the repeated rows.
2. Cut into phases (table above); drop transitions (box closing, box
   opening) and the powder-settling phase.
3. Drop dust readings whose size mix is inside the haze band (PM10/PM2.5 at
   or below 1.156 and PM1/PM2.5 at or above 0.645, the 99th and 1st
   percentile of the haze sessions): 6 readings between puffs that no sensor
   can tell from haze.
4. PM sanity checks (PM1 ≤ PM2.5 ≤ PM10, no zero PM, no MQ at full scale):
   no row failed.
5. Flag MQ-7 as failed_read on every row.
6. In training, 5 readings are trimmed at each session edge.

## The model

Node 30 now has its own model (`backend/app/ml/node_models/node_30/`).
Readings from node 30 use it; every other node keeps the reference model.
Classes: clean, construction_dust, regional_haze, waste_burning.

Inputs (6): PM10/PM2.5, PM1/PM2.5, PM2.5, PM10, MQ-2 and MQ-135 floored at
the top of their no-source band (1.25 x the highest no-source reading: MQ-2
99.9, MQ-135 14.0). Flooring is what makes it hold up across the haze
sessions: without it, the model learned "MQ-2 at 30 means haze" from one
session and "MQ-2 at 63 means dust" from another.

### Held-out results

Two folds, because there are only six sessions. In both, a class with two
sessions (haze, dust) is tested on a whole session the model never saw. A
class with one session (clean, burning) is tested on the last 35 % of that
session, with 5 readings dropped before it. That second kind of test is
weaker: same session, same air.

**Fold 1** (test = room air B, powder 2, last block of clean and burning): 470 readings

| Class | Recall | Precision | Test |
| --- | --- | --- | --- |
| clean | 1.00 | 1.00 | last block |
| construction_dust | 1.00 | 0.81 | unseen session |
| regional_haze | 0.96 | 1.00 | unseen session (PM 330; trained at 150 + scaled copies) |
| waste_burning | 1.00 | 1.00 | last block |

Reading accuracy 97.2 %, macro F1 0.97, every session's majority vote right.
13 haze readings were called dust.

**Fold 2** (test = room air A, powder 1): 405 readings

| Class | Recall | Precision |
| --- | --- | --- |
| clean | 1.00 | 1.00 |
| construction_dust | 0.85 | 1.00 |
| regional_haze | 1.00 | 0.57 |
| waste_burning | 1.00 | 1.00 |

Reading accuracy 90.1 %. 40 dust readings from the tails of puffs were
called haze.

The bootstrap 95 % interval of macro F1 is wide (0.43 to 0.97 in fold 1)
because four test sessions is a very small sample. The served model is then
refitted on all rows.

The same feature set before the fixes (raw MQ values, no PM1 share, no haze
scaling) scored 0 % on unseen haze sessions in both folds: it called haze
at 330 "dust" and haze at 150 "clean". That is why the three fixes are there.

### Limits, honestly

* **One burning session, one clean session.** Their 100 % is on the end of
  the same session. They have not been tested on a new day, a new coil, a
  different distance, or real waste.
* **Mosquito coil is not waste burning.** It is a smouldering source with
  little PM. Burning plastic, paper or leaves will produce much more PM. The
  model will likely still say burning if MQ-135 rises, but that is untested.
* **The box decay is not learned.** Replaying the excluded phases: while the
  box is closing (PM 25 to 147), 55 of 107 readings come out as dust. In
  the demo, wait until PM2.5 is under about 30 before showing "clean".
* **Room air after the powder** (PM 180 to 370, settling): 18 of 52 readings
  come out as dust. Ventilate between dust and other demos.
* **Gas thresholds come from one night.** If the node runs much hotter or
  colder, the MQ baseline may leave the band and the floor may need
  re-estimating.
* Classes not in this model (vehicle_combustion, industrial_emissions,
  humid_haze) cannot be predicted for node 30.
* The ESP32 on-device model (`edge_device/*/model.h`) is unchanged; it only
  logs a label, the cloud decides.

### Demo checklist

1. Let the node warm up 10+ minutes in the room before starting.
2. Fix or unplug-check MQ-7 (reads 0).
3. Coil: hold it at about the distance used today, near the inlet. With room air like room air B, the model switches
   to "waste burning" once MQ-135 passes about 15 (tested: 14 gives haze,
   16 gives burning). Today MQ-135 rose within the first 20 s of smoke.
4. Dust: one flick of powder, PM2.5 jumps within 20 to 30 s.
5. Clean: closed box, wait about 5 minutes for PM2.5 under 30.
6. Air the room between tests; lingering powder reads as haze or dust.

## Second device (field files, 2026-10-16)

| File | Rows | PM2.5 median (max at) | PM10/PM2.5 | MQ channels |
| --- | --- | --- | --- | --- |
| Industrial, Joydevpur, 09:06-09:28 | 641 | 66 (141 at 09:17:20) | 1.20 | all 9 flat: variation 2-5 % |
| Vehicle, Chowrasta, 10:10-10:29 | 553 | 153 (1736 at 10:14:23) | 1.14 | flat: 3-5 % |
| Waste decomposition, Konabari, 11:14-11:21 | 224 | 65 (1579 at 11:21:23) | 1.16 | flat: 2-5 % |

No rows needed removing (no gaps, no blanks). They are not in the training
set, for three reasons:

* The MQ scale is different. Device B reads MQ-135 about 300 and MQ-2 about
  140 in ordinary air; node 30 reads 7 and 63. A model trained on both would
  learn which device it is, not which source.
* Its gas sensors barely moved at any site (coefficient of variation 2 to
  5 %), so the files do not show a gas signature of traffic or industry. The
  differences between sites (MQ-4 344 vs 271) could be site or warm-up and
  cannot be separated with one session each.
* One session per class, so nothing could be held out.

What they do show: traffic at Chowrasta has PM spikes to 1736 with a fine
size mix (PM10/PM2.5 1.14), and the Konabari file has one sharp PM burst at
11:21. To use these classes on node 30, record them with node 30.
