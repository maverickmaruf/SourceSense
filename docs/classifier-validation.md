# Validating the source classifier

The deployed classifier is trained on rows built from public open data and real
Dhaka air-quality data (see `backend/app/ml/reference_data/SOURCES.md`). Its
model card reports accuracy on held-out generated rows from later Dhaka years.
Until it has been evaluated on real labelled sessions from the node,
`GET /api/v1/classifier/model-card` reports it as `unvalidated` and the Judge
view says so. No field accuracy is claimed for it.

## 1. Record labelled sessions

1. Run the backend and frontend, select the physical node (id 30) on the Dashboard.
2. Let the node settle for 3 minutes at the spot, then use **Record labelled session**:
   pick the source, location and distance, press **Start recording**, wait
   10–15 minutes, press **Stop**.
3. Every reading ingested while the session is open is linked to it at ingest
   time. Readings are never edited; deleting a session only removes the label.
4. Aim for at least 8 sessions per class over at least 3 days and 2 places.

Write actions need admin rights: on localhost nothing is needed when
`ADMIN_API_KEY` is unset. On a public deployment set `ADMIN_API_KEY` and enter
it under **Admin key** in the panel (it is sent as `X-Admin-Key`).

## 2. Train and evaluate

```bash
curl -o labelled.csv http://localhost:8000/api/v1/classifier/dataset.csv
cd backend
python -m app.ml.train_real --csv ../labelled.csv --out reports/
```

The script trims the first and last minute of each session, drops failed sensor
reads, holds out the **last 2 sessions of each class** as a locked test set,
chooses the abstain threshold with session-grouped cross-validation on the
training sessions, and compares the random forest with a majority-class
baseline. It writes `eval_<version>.md` (confusion matrix, per-class precision,
recall and F1, macro F1 with a bootstrap 95% CI over sessions, session-level
accuracy, coverage) and `model_card_<version>.json`.

A class with fewer than 4 sessions is trained on but marked "not evaluated".

## 3. Promote

```bash
python -m app.ml.train_real --csv ../labelled.csv --out reports/ --promote
cd .. && git add backend/app/ml/model.pkl backend/app/ml/model_card.json backend/reports/
```

`--promote` refuses a model without a held-out evaluation. Commit the model and
card so every deployed model traces to a dataset hash and a commit. Then run
`python export_tinyml.py` to refresh the ESP32 header (its retraining step must
be switched to the promoted model in a follow-up change).

`POST /api/v1/classifier/retrain?promote=true` does the same from the server's
own database, but on Render's ephemeral disk the result is lost on redeploy.
