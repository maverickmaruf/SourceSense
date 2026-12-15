# Source classifier evaluation – real-b53faf1e07

Status: **validated**. Metrics are on held-out data: for a class with two or more sessions, whole sessions not used in training; for a class with one session, the last block of that session.

Generated 2026-12-15T21:15:33+00:00; dataset sha256 16a769c04c48.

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
| Macro F1 | 0.8034 (95% CI 0.278–0.8034) | 0.0875 |
| Reading accuracy | 0.7778 | 0.151 |
| Session accuracy (majority vote) | 1.0 | 0.3333 |
| Coverage (not abstaining) | 1.0 | 1.0 |

## Confusion matrix (rows = true, columns = predicted, reading counts)

| true \ pred | construction_dust | regional_haze | waste_burning |
| --- | --- | --- | --- |
| construction_dust | 196 | 78 | 0 |
| regional_haze | 0 | 53 | 0 |
| waste_burning | 0 | 0 | 24 |

## Per class

| Class | Precision | Recall | F1 | Support |
| --- | --- | --- | --- | --- |
| construction_dust | 1.0 | 0.7153 | 0.834 | 274 |
| regional_haze | 0.4046 | 1.0 | 0.5761 | 53 |
| waste_burning | 1.0 | 1.0 | 1.0 | 24 |
