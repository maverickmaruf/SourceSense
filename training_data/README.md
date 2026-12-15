# training_data/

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
| `node30_room_sessions_with_background.csv` | 1002 | Node 30, room tests of 2026-12-10 (6 sessions: clean 165, construction_dust 350, regional_haze 409, waste_burning 78). Same rows as `Datas/ready dataset/node30_room_sessions_labelled.csv`, plus `mq2_bg`, `mq7_bg`, `mq135_bg`. |

`*_bg` is the gas background the live service would have had before the
reading: the 10th percentile of that channel over the previous 2 h
(`backend/app/services/gas_baseline.py`, the same code the server runs). The
recording starts with the coil already lit, so the 2 h before it were filled
with the same room's no-source air (room air B) as a stand-in.

## augmented/ (node 30, used to train node 30's model)

3,200 rows per class.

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

3,200 rows per site, resampled from the second device's field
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
python -m app.ml.train_real --csv ../training_data/real/node30_room_sessions_with_background.csv \
  --augmented-extra ../training_data/augmented/node30_*_augmented.csv \
  --features pm10_pm25_ratio,pm1_pm25_ratio,pm2_5,pm10,mq2_rise,mq135_rise \
  --trim 5 --test-per-class 1 --min-train-per-class 1 --time-block 0.35 \
  --refit-all --out ../training_data/model_eval --promote --node-model 30
```

Test sets are real readings only (whole held-out sessions, or the last block
of a one-session class). Augmented rows built from a test reading are dropped
from training for that run.

## Results (node 30 model `real-166503117e`, 2026-12-16)

"Clean" is not a model class. AQI 50 or below (CPCB Good) is labelled clean
by rule before the model runs; above that the model only chooses between
sources. Clean sessions are still recorded: they set the gas floor.

Held-out real readings only. Two folds, because there are only six sessions.
A class with two sessions (haze, dust) is tested on a whole session it never
saw; burning (one session) on the last 35 % of it.

| Fold | Test | Readings | Accuracy | Macro F1 | Session vote |
| --- | --- | --- | --- | --- | --- |
| 1 | room air B, powder 2 | 416 | 91.6 % | 0.90 | 3/3 |
| 2 | room air A, powder 1 | 351 | 82.3 % | 0.81 | 3/3 |

For comparison, the previous model (`real-1f5dcf3709`, with a clean class)
scored 91.3 % and 84.4 %. Its clean test readings were all right, so on source
readings alone it scored 90.2 % and 82.0 %: the same within noise. Waste
burning: 100 % recall in both folds. The errors are still dust and haze tails
mixing (34 haze readings called dust in fold 1, 56 dust readings called haze in
fold 2). Reports: `model_eval/`.

Threshold: grouped cross-validation can't choose the abstain threshold while a
class has only one training session (the fold would hold out that class
entirely), so the default 0.30 is used and the card says why.

Behaviour checks (`backend/tests/unit/test_node_model.py`,
`tests/integration/test_node30_gas_background.py`):

* 2026-12-15 room air (PM2.5 67, MQ-2 54, MQ-135 25): regional haze, not burning.
* MQ-135 drifting from 25 to 40 over 2 h: still haze.
* MQ-135 jumping +40 within minutes in that room: waste burning. +20: haze.
* AQI 50 or below: clean, always, by rule (the model's vote and any gas rise are kept as a note). Clean is not a class the model can vote for.
