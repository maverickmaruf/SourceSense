# Source classifier evaluation – real-4e4abe1ea1

Status: **validated**. Metrics are on held-out data: for a class with two or more sessions, whole sessions not used in training; for a class with one session, the last block of that session.

Generated 2026-12-15T21:15:30+00:00; dataset sha256 16a769c04c48.

## Sessions per class

| Class | Sessions | Evaluated |
| --- | --- | --- |
| construction_dust | 2 | yes |
| regional_haze | 2 | yes |
| waste_burning | 1 | yes (time block: only 1 session(s): tested on the last 35% of each session, 5 readings dropped before it) |

## Held-out results

Test set: 3 sessions, 416 readings. Abstain threshold 0.3.

| Metric | Random forest | Majority baseline |
| --- | --- | --- |
| Macro F1 | 0.4086 (95% CI 0.0–0.6602) | 0.0791 |
| Reading accuracy | 0.1899 | 0.1346 |
| Session accuracy (majority vote) | 0.6667 | 0.3333 |
| Coverage (not abstaining) | 1.0 | 1.0 |

## Confusion matrix (rows = true, columns = predicted, reading counts)

| true \ pred | construction_dust | regional_haze | waste_burning |
| --- | --- | --- | --- |
| construction_dust | 55 | 0 | 1 |
| regional_haze | 336 | 0 | 0 |
| waste_burning | 0 | 0 | 24 |

## Per class

| Class | Precision | Recall | F1 | Support |
| --- | --- | --- | --- | --- |
| construction_dust | 0.1407 | 0.9821 | 0.2461 | 56 |
| regional_haze | 0.0 | 0.0 | 0.0 | 336 |
| waste_burning | 0.96 | 1.0 | 0.9796 | 24 |
