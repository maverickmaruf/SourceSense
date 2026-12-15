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

3,200 rows per class, in **runs** that look like recordings: a run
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

## Results (node 30 model `real-70bea3d83f`, 2026-12-16)

"Clean" is not a model class. AQI 50 or below (CPCB Good) is labelled clean
by rule before the model runs; above that the model only chooses between
dust, haze and burning.

Held-out real readings only, never augmented ones. There are only six
sessions, so two folds. A class with two sessions (haze, dust) is tested on a
whole session it never saw. Burning has one session, so it is tested on the
last 35 % of it. Augmented rows built from any reading of a held-out session
are removed from training.

| Fold | Held out | Readings | Accuracy | Macro F1 | Session vote |
| --- | --- | --- | --- | --- | --- |
| 1 | room air B, powder 2 | 416 | 19.0 % | 0.41 | 2/3 |
| 2 | room air A, powder 1 | 351 | 77.8 % | 0.80 | 3/3 |

**Fold 1 is a real failure, not a bug.** Room air B (haze, 336 readings) was
called dust every time. The only other haze session (room air A) had flat gas
sensors at PM2.5 about 150. Room air B had PM2.5 about 330 *and* its gas 40-60 %
above background, which only the powder sessions showed. With one example of
haze, the model can't know that haze can also come with a gas rise. More haze
recordings in different conditions are the fix, not more augmentation.

**Correction (2026-12-16):** the 91.3 % / 84.4 % published for the previous
model, and the 91.6 % first reported for this change, were inflated. Augmented
rows built from the first and last 5 readings of the held-out session
(trimmed from the test set, but still that session) stayed in training and
leaked it. With the leak closed, the previous model and its augmentation score
19.0 % and 75.8 % on the same folds.

Waste burning (the coil) is recognised in every fold: 100 % recall. The
served model is refitted on all six sessions, so it has seen both haze rooms.
Reports: `model_eval/`.
