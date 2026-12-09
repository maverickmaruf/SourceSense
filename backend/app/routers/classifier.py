"""
SourceSense – source classifier: model card, labelled dataset export, retrain.

The model card says what the deployed model was trained on and how it was
validated. Until labelled recordings from the node give a real held-out
evaluation it reports the model as unvalidated; the accuracy it carries is on
held-out generated rows (later Dhaka years) and is labelled as such.
"""
import asyncio
import csv
import hashlib
import io
import json
from typing import Optional

from fastapi import APIRouter, Depends, HTTPException, Query, status
from fastapi.responses import StreamingResponse
from sqlalchemy import select
from sqlalchemy.ext.asyncio import AsyncSession

from app.database import get_db
from app.models.label_session import LabelSession
from app.models.reading import Reading
from app.security import require_admin
from app.services.classifier import get_model_card, get_node_model_card, reload_model

router = APIRouter(prefix="/api/v1/classifier", tags=["classifier"])

DATASET_COLUMNS = [
    "session_id", "label", "node_id", "session_started_at", "session_ended_at",
    "location", "distance_m", "seq_in_session", "reading_id", "timestamp", "received_at",
    "pm1_0", "pm2_5", "pm10", "mq2", "mq7", "mq135",
    "temperature_c", "humidity", "quality_flags",
]


async def _dataset_rows(db: AsyncSession, node_id: Optional[int] = None) -> list[dict]:
    """Every reading linked to a finished label session, in ingest order."""
    q = (
        select(Reading, LabelSession)
        .join(LabelSession, Reading.label_session_id == LabelSession.id)
        .where(LabelSession.ended_at.is_not(None))
        .order_by(LabelSession.id, Reading.id)
    )
    if node_id is not None:
        q = q.where(LabelSession.node_id == node_id)
    rows, seq = [], {}
    for r, s in (await db.execute(q)).all():
        seq[s.id] = seq.get(s.id, -1) + 1
        rows.append({
            "session_id": s.id, "label": s.label, "node_id": s.node_id,
            "session_started_at": s.started_at.isoformat(), "session_ended_at": s.ended_at.isoformat(),
            "location": s.location, "distance_m": s.distance_m,
            "seq_in_session": seq[s.id], "reading_id": r.id,
            "timestamp": r.timestamp.isoformat() if r.timestamp else None,
            "received_at": r.created_at.isoformat() if r.created_at else None,
            "pm1_0": r.pm1_0_raw, "pm2_5": r.pm2_5_raw, "pm10": r.pm10_raw,
            "mq2": r.mq2, "mq7": r.mq7, "mq135": r.mq135,
            "temperature_c": r.temperature_c,
            "humidity": r.humidity_used if r.humidity_used is not None else r.humidity_percent,
            "quality_flags": json.dumps(r.quality_flags or {}),
        })
    return rows


def _to_csv(rows: list[dict]) -> str:
    buf = io.StringIO()
    w = csv.DictWriter(buf, fieldnames=DATASET_COLUMNS)
    w.writeheader()
    w.writerows(rows)
    return buf.getvalue()


@router.get("/model-card")
async def model_card(node_id: Optional[int] = Query(None)):
    """What the deployed classifier was trained on and how it was evaluated.

    With node_id: the card of that node's own model when it has one (readings
    from that node are classified with it), else the reference model's card.
    """
    if node_id is not None:
        card = get_node_model_card(node_id)
        if card is not None:
            return card
    return get_model_card()


@router.get("/dataset.csv")
async def dataset_csv(node_id: Optional[int] = Query(None), db: AsyncSession = Depends(get_db)):
    """Labelled readings from finished sessions; input to `python -m app.ml.train_real`."""
    text = _to_csv(await _dataset_rows(db, node_id))
    return StreamingResponse(
        iter([text]), media_type="text/csv",
        headers={"Content-Disposition": "attachment; filename=sourcesense_labelled_dataset.csv"},
    )


@router.post("/retrain", dependencies=[Depends(require_admin)])
async def retrain_classifier(
    promote: bool = Query(False, description="Serve the new model if it has a held-out evaluation"),
    db: AsyncSession = Depends(get_db),
):
    """
    Train on the recorded label sessions with a session-level held-out test set.

    Returns the model card. With promote=true and a validated result, the new
    model and card replace app/ml/model.pkl and model_card.json. On hosts with
    an ephemeral disk (Render free tier) a promoted model is lost on redeploy:
    train locally and commit the artefacts for a durable model.
    """
    import pandas as pd
    from app.ml import train_real

    rows = await _dataset_rows(db)
    if not rows:
        raise HTTPException(422, "No finished label sessions recorded yet.")
    text = _to_csv(rows)
    sha = hashlib.sha256(text.encode()).hexdigest()[:12]
    df = pd.read_csv(io.StringIO(text))

    def _train():
        result = train_real.run(df, dataset_sha=sha)
        if promote and result.card.get("status") != "validated":
            return result, None
        paths = train_real.write_outputs(result, train_real.ML_DIR / "runs", promote=promote)
        return result, paths

    result, paths = await asyncio.to_thread(_train)
    if promote and paths is None:
        raise HTTPException(
            status.HTTP_409_CONFLICT,
            {"message": "Not promoted: no held-out evaluation was possible.", "model_card": result.card},
        )
    if promote:
        reload_model()
    return {"status": result.card.get("status"), "promoted": bool(paths and paths.get("promoted")),
            "model_card": result.card}
