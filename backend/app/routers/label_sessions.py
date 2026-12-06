"""
SourceSense – labelled recording sessions.

An operator starts a session on a node with the source it is exposed to, and
stops it when done. Every reading ingested for that node in between is linked
to the session at ingest time (not by device timestamp, which can be wrong when
the ESP32 has no NTP sync). These sessions are the ground truth for training
and for the held-out evaluation of the source classifier.
"""
from datetime import datetime, timezone
from typing import Optional

from fastapi import APIRouter, Depends, HTTPException, Query, status
from pydantic import BaseModel, Field, field_validator
from sqlalchemy import func, select, update
from sqlalchemy.ext.asyncio import AsyncSession

from app.database import get_db
from app.ml.labels import RECORDABLE_LABELS
from app.models.label_session import LabelSession
from app.models.node import Node
from app.models.reading import Reading
from app.security import require_admin

router = APIRouter(prefix="/api/v1/label-sessions", tags=["label-sessions"])


def _utcnow() -> datetime:
    return datetime.now(timezone.utc).replace(tzinfo=None)


class LabelSessionStart(BaseModel):
    node_id: int
    label: str
    location: Optional[str] = Field(default=None, max_length=256)
    distance_m: Optional[float] = Field(default=None, ge=0, le=10_000)
    operator: Optional[str] = Field(default=None, max_length=128)
    notes: Optional[str] = Field(default=None, max_length=4000)

    @field_validator("label")
    @classmethod
    def _known_label(cls, v: str) -> str:
        if v not in RECORDABLE_LABELS:
            raise ValueError(f"label must be one of {', '.join(RECORDABLE_LABELS)}")
        return v


class LabelSessionOut(BaseModel):
    id: int
    node_id: int
    label: str
    location: Optional[str]
    distance_m: Optional[float]
    operator: Optional[str]
    notes: Optional[str]
    started_at: datetime
    ended_at: Optional[datetime]
    is_active: bool
    reading_count: int
    duration_s: float


async def _count_readings(db: AsyncSession, session_ids: list[int]) -> dict[int, int]:
    if not session_ids:
        return {}
    rows = await db.execute(
        select(Reading.label_session_id, func.count(Reading.id))
        .where(Reading.label_session_id.in_(session_ids))
        .group_by(Reading.label_session_id)
    )
    return {sid: n for sid, n in rows.all()}


def _to_out(s: LabelSession, count: int) -> LabelSessionOut:
    end = s.ended_at or _utcnow()
    return LabelSessionOut(
        id=s.id, node_id=s.node_id, label=s.label, location=s.location,
        distance_m=s.distance_m, operator=s.operator, notes=s.notes,
        started_at=s.started_at, ended_at=s.ended_at, is_active=s.ended_at is None,
        reading_count=count, duration_s=round((end - s.started_at).total_seconds(), 1),
    )


async def get_active_session_id(db: AsyncSession, node_id: int) -> Optional[int]:
    """Id of the open label session for this node, if any. Used at ingest."""
    res = await db.execute(
        select(LabelSession.id)
        .where(LabelSession.node_id == node_id, LabelSession.ended_at.is_(None))
        .order_by(LabelSession.started_at.desc())
        .limit(1)
    )
    return res.scalar_one_or_none()


@router.get("/labels")
async def list_labels():
    """Labels an operator can record."""
    return {"labels": list(RECORDABLE_LABELS)}


@router.get("", response_model=list[LabelSessionOut])
async def list_sessions(
    node_id: Optional[int] = Query(None),
    db: AsyncSession = Depends(get_db),
):
    q = select(LabelSession).order_by(LabelSession.started_at.desc())
    if node_id is not None:
        q = q.where(LabelSession.node_id == node_id)
    sessions = (await db.execute(q)).scalars().all()
    counts = await _count_readings(db, [s.id for s in sessions])
    return [_to_out(s, counts.get(s.id, 0)) for s in sessions]


@router.post("", response_model=LabelSessionOut, status_code=201, dependencies=[Depends(require_admin)])
async def start_session(payload: LabelSessionStart, db: AsyncSession = Depends(get_db)):
    node = (await db.execute(select(Node).where(Node.id == payload.node_id))).scalar_one_or_none()
    if node is None:
        raise HTTPException(status.HTTP_404_NOT_FOUND, f"Node {payload.node_id} not found")
    if await get_active_session_id(db, payload.node_id) is not None:
        raise HTTPException(
            status.HTTP_409_CONFLICT,
            f"Node {payload.node_id} already has an open session. Stop it first.",
        )
    s = LabelSession(**payload.model_dump(), started_at=_utcnow())
    db.add(s)
    await db.commit()
    await db.refresh(s)
    return _to_out(s, 0)


@router.post("/{session_id}/stop", response_model=LabelSessionOut, dependencies=[Depends(require_admin)])
async def stop_session(session_id: int, db: AsyncSession = Depends(get_db)):
    s = await db.get(LabelSession, session_id)
    if s is None:
        raise HTTPException(status.HTTP_404_NOT_FOUND, "Session not found")
    if s.ended_at is None:
        s.ended_at = _utcnow()
        await db.commit()
        await db.refresh(s)
    counts = await _count_readings(db, [s.id])
    return _to_out(s, counts.get(s.id, 0))


@router.delete("/{session_id}", status_code=204, dependencies=[Depends(require_admin)])
async def delete_session(session_id: int, db: AsyncSession = Depends(get_db)):
    """Discard a bad session. Its readings are kept but no longer labelled."""
    s = await db.get(LabelSession, session_id)
    if s is None:
        raise HTTPException(status.HTTP_404_NOT_FOUND, "Session not found")
    await db.execute(
        update(Reading).where(Reading.label_session_id == session_id).values(label_session_id=None)
    )
    await db.delete(s)
    await db.commit()
