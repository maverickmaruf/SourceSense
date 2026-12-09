# Source classifier evaluation – real-615b9af373

Status: **validated**. Metrics are on held-out data: for a class with two or more sessions, whole sessions not used in training; for a class with one session, the last block of that session.

Generated 2026-12-09T20:09:00+00:00; dataset sha256 149f8284422e.

## Sessions per class

| Class | Sessions | Evaluated |
| --- | --- | --- |
| clean | 1 | yes (time block: only 1 session(s): tested on the last 35% of each session, 5 readings dropped before it) |
| construction_dust | 2 | yes |
| regional_haze | 2 | yes |
| waste_burning | 1 | yes (time block: only 1 session(s): tested on the last 35% of each session, 5 readings dropped before it) |

## Held-out results

Test set: 4 sessions, 405 readings. Abstain threshold 0.3.

| Metric | Random forest | Majority baseline |
| --- | --- | --- |
| Macro F1 | 0.9118 (95% CI 0.3476–0.9118) | 0.0579 |
| Reading accuracy | 0.9012 | 0.1309 |
| Session accuracy (majority vote) | 1.0 | 0.25 |
| Coverage (not abstaining) | 1.0 | 1.0 |

## Confusion matrix (rows = true, columns = predicted, reading counts)

| true \ pred | clean | construction_dust | regional_haze | waste_burning |
| --- | --- | --- | --- | --- |
| clean | 54 | 0 | 0 | 0 |
| construction_dust | 0 | 234 | 40 | 0 |
| regional_haze | 0 | 0 | 53 | 0 |
| waste_burning | 0 | 0 | 0 | 24 |

## Per class

| Class | Precision | Recall | F1 | Support |
| --- | --- | --- | --- | --- |
| clean | 1.0 | 1.0 | 1.0 | 54 |
| construction_dust | 1.0 | 0.854 | 0.9213 | 274 |
| regional_haze | 0.5699 | 1.0 | 0.726 | 53 |
| waste_burning | 1.0 | 1.0 | 1.0 | 24 |
