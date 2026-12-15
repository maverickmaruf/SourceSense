# Source classifier evaluation – real-c4c52f2d68

Status: **validated**. Metrics are on held-out data: for a class with two or more sessions, whole sessions not used in training; for a class with one session, the last block of that session.

Generated 2026-12-15T20:59:54+00:00; dataset sha256 10509132a0cd.

## Sessions per class

| Class | Sessions | Evaluated |
| --- | --- | --- |
| construction_dust | 2 | yes |
| regional_haze | 2 | yes |
| waste_burning | 1 | yes (time block: only 1 session(s): tested on the last 35% of each session, 5 readings dropped before it) |

## Held-out results

Test set: 3 sessions, 351 readings. Abstain threshold 0.3.

| Metric | Random forest | Majority baseline |
| --- | --- | --- |
| Macro F1 | 0.8052 (95% CI 0.2908–0.8052) | 0.0875 |
| Reading accuracy | 0.8234 | 0.151 |
| Session accuracy (majority vote) | 1.0 | 0.3333 |
| Coverage (not abstaining) | 1.0 | 1.0 |

## Confusion matrix (rows = true, columns = predicted, reading counts)

| true \ pred | construction_dust | regional_haze | waste_burning |
| --- | --- | --- | --- |
| construction_dust | 212 | 56 | 6 |
| regional_haze | 0 | 53 | 0 |
| waste_burning | 0 | 0 | 24 |

## Per class

| Class | Precision | Recall | F1 | Support |
| --- | --- | --- | --- | --- |
| construction_dust | 1.0 | 0.7737 | 0.8724 | 274 |
| regional_haze | 0.4862 | 1.0 | 0.6543 | 53 |
| waste_burning | 0.8 | 1.0 | 0.8889 | 24 |
