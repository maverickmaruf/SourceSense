# Source classifier evaluation – real-1f5dcf3709

Status: **validated**. Metrics are on held-out data: for a class with two or more sessions, whole sessions not used in training; for a class with one session, the last block of that session.

Generated 2026-12-15T20:16:44+00:00; dataset sha256 10509132a0cd.

## Sessions per class

| Class | Sessions | Evaluated |
| --- | --- | --- |
| clean | 1 | yes (time block: only 1 session(s): tested on the last 35% of each session, 5 readings dropped before it) |
| construction_dust | 2 | yes |
| regional_haze | 2 | yes |
| waste_burning | 1 | yes (time block: only 1 session(s): tested on the last 35% of each session, 5 readings dropped before it) |

## Held-out results

Test set: 4 sessions, 470 readings. Abstain threshold 0.3.

| Metric | Random forest | Majority baseline |
| --- | --- | --- |
| Macro F1 | 0.9112 (95% CI 0.3532–0.9112) | 0.0532 |
| Reading accuracy | 0.9128 | 0.1191 |
| Session accuracy (majority vote) | 1.0 | 0.25 |
| Coverage (not abstaining) | 1.0 | 1.0 |

## Confusion matrix (rows = true, columns = predicted, reading counts)

| true \ pred | clean | construction_dust | regional_haze | waste_burning |
| --- | --- | --- | --- | --- |
| clean | 54 | 0 | 0 | 0 |
| construction_dust | 0 | 55 | 0 | 1 |
| regional_haze | 0 | 40 | 296 | 0 |
| waste_burning | 0 | 0 | 0 | 24 |

## Per class

| Class | Precision | Recall | F1 | Support |
| --- | --- | --- | --- | --- |
| clean | 1.0 | 1.0 | 1.0 | 54 |
| construction_dust | 0.5789 | 0.9821 | 0.7285 | 56 |
| regional_haze | 1.0 | 0.881 | 0.9367 | 336 |
| waste_burning | 0.96 | 1.0 | 0.9796 | 24 |
