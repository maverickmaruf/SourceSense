"""
SourceSense – evidence endpoints behind the Validation and Impact pages.

POST /api/v1/validation/reference-comparison
    Compare a node with reference-monitor values the user uploads (e.g. the
    nearest CPCB or DoE station's hourly PM2.5/PM10). Nothing is stored.

/api/v1/impact/runs
    Record box-test runs (control vs action) and get the fitted decay rate of
    each, so the effect of a mitigation is measured instead of assumed.
"""
from datetime import datetime, timedelta, timezone
from typing import Literal, Optional
from zoneinfo import ZoneInfo, ZoneInfoNotFoundError

from fastapi import APIRouter, Depends, HTTPException, Query, status
from pydantic import BaseModel, Field
from sqlalchemy import select
from sqlalchemy.ext.asyncio import AsyncSession

from app.config import settings
from app.database import get_db
from app.models.impact_run import ImpactRun
from app.models.node import Node
from app.models.reading import Reading
from app.security import require_admin
from app.services.evaluation import compare_with_reference, decay_fit, summarise_runs

validation_router = APIRouter(prefix="/api/v1/validation", tags=["validation"])
impact_router = APIRouter(prefix="/api/v1/impact", tags=["impact"])


def _utcnow() -> datetime:
    return datetime.now(timezone.utc).replace(tzinfo=None)


# ── Reference comparison ─────────────────────────────────────────────────────

class ReferenceRow(BaseModel):
    timestamp: datetime  # start of the averaging window, in `timezone` unless it carries an offset
    pm25: Optional[float] = Field(default=None, ge=0, le=2000)
    pm10: Optional[float] = Field(default=None, ge=0, le=5000)


class ReferenceComparisonIn(BaseModel):
    node_id: int
    station_name: Optional[str] = Field(default=None, max_length=200)
    interval_minutes: int = Field(default=60, ge=5, le=1440)
    timezone: Optional[str] = Field(default=None, description="IANA zone of naive timestamps, default LOCAL_TIMEZONE")
    timestamps_mark: Literal["start", "end"] = "start"
    rows: list[ReferenceRow] = Field(..., min_length=3, max_length=20_000)


@validation_router.post("/reference-comparison")
async def reference_comparison(body: ReferenceComparisonIn, db: AsyncSession = Depends(get_db)):
    tz_name = body.timezone or settings.local_timezone
    try:
        tz = ZoneInfo(tz_name)
    except ZoneInfoNotFoundError:
        raise HTTPException(status.HTTP_422_UNPROCESSABLE_ENTITY, f"Unknown time zone {tz_name!r}")

    shift = timedelta(minutes=body.interval_minutes) if body.timestamps_mark == "end" else timedelta(0)
    reference = []
    for r in body.rows:
        ts = r.timestamp if r.timestamp.tzinfo else r.timestamp.replace(tzinfo=tz)
        start = ts.astimezone(timezone.utc).replace(tzinfo=None) - shift
        reference.append({"start": start, "pm25": r.pm25, "pm10": r.pm10})

    lo = min(r["start"] for r in reference)
    hi = max(r["start"] for r in reference) + timedelta(minutes=body.interval_minutes)
    rows = (await db.execute(
        select(Reading.timestamp, Reading.pm2_5_raw, Reading.pm2_5_corrected,
               Reading.pm10_raw, Reading.pm10_corrected)
        .where(Reading.node_id == body.node_id, Reading.timestamp >= lo, Reading.timestamp < hi,
               Reading.is_synthetic.is_(False))
    )).all()
    readings = [{"timestamp": t, "pm25_raw": a, "pm25_corr": b, "pm10_raw": c, "pm10_corr": d}
                for t, a, b, c, d in rows]

    result = compare_with_reference(reference, readings, interval_min=body.interval_minutes)
    result.update({
        "node_id": body.node_id,
        "station_name": body.station_name,
        "timezone": tz_name,
        "reference_rows": len(reference),
        "node_readings_in_range": len(readings),
        "range_utc": [lo.isoformat(), hi.isoformat()],
    })
    return result


# ── Box-test runs ────────────────────────────────────────────────────────────

class ImpactRunStart(BaseModel):
    node_id: int
    condition: Literal["control", "action"]
    source: Optional[str] = Field(default=None, max_length=128)
    action: Optional[str] = Field(default=None, max_length=128)
    notes: Optional[str] = Field(default=None, max_length=4000)


async def _run_points(db: AsyncSession, run: ImpactRun) -> list[tuple[datetime, float]]:
    end = run.ended_at or _utcnow()
    rows = (await db.execute(
        select(Reading.timestamp, Reading.pm2_5_raw)
        .where(Reading.node_id == run.node_id, Reading.timestamp >= run.started_at,
               Reading.timestamp <= end)
        .order_by(Reading.timestamp)
    )).all()
    return [(t, v) for t, v in rows if v is not None]


def _run_out(run: ImpactRun, points: list[tuple[datetime, float]], with_series: bool) -> dict:
    fit = decay_fit(points, from_time=run.action_at if run.condition == "action" else None)
    out = {
        "id": run.id, "node_id": run.node_id, "condition": run.condition,
        "source": run.source, "action": run.action, "notes": run.notes,
        "started_at": run.started_at.isoformat(),
        "action_at": run.action_at.isoformat() if run.action_at else None,
        "ended_at": run.ended_at.isoformat() if run.ended_at else None,
        "is_active": run.ended_at is None,
        "n_readings": len(points),
        "fit": fit,
    }
    if with_series:
        t0 = run.started_at
        out["series"] = [{"min": round((t - t0).total_seconds() / 60.0, 2), "pm25": v} for t, v in points]
    return out


async def _get_run(db: AsyncSession, run_id: int) -> ImpactRun:
    run = (await db.execute(select(ImpactRun).where(ImpactRun.id == run_id))).scalar_one_or_none()
    if not run:
        raise HTTPException(status.HTTP_404_NOT_FOUND, "Run not found")
    return run


@impact_router.get("/runs")
async def list_runs(node_id: Optional[int] = Query(None), series: bool = Query(True),
                    db: AsyncSession = Depends(get_db)):
    q = select(ImpactRun).order_by(ImpactRun.started_at)
    if node_id:
        q = q.where(ImpactRun.node_id == node_id)
    runs = (await db.execute(q)).scalars().all()
    outs = [_run_out(r, await _run_points(db, r), series) for r in runs]
    return {"runs": outs, "summary": summarise_runs([o for o in outs if not o["is_active"]])}


@impact_router.post("/runs", status_code=201, dependencies=[Depends(require_admin)])
async def start_run(body: ImpactRunStart, db: AsyncSession = Depends(get_db)):
    if not (await db.execute(select(Node.id).where(Node.id == body.node_id))).scalar_one_or_none():
        raise HTTPException(status.HTTP_404_NOT_FOUND, "Node not found")
    open_run = (await db.execute(
        select(ImpactRun).where(ImpactRun.node_id == body.node_id, ImpactRun.ended_at.is_(None))
    )).scalar_one_or_none()
    if open_run:
        raise HTTPException(status.HTTP_409_CONFLICT, f"Run {open_run.id} is still open on this node; stop it first.")
    run = ImpactRun(node_id=body.node_id, condition=body.condition, source=body.source,
                    action=body.action, notes=body.notes, started_at=_utcnow())
    db.add(run)
    await db.commit()
    await db.refresh(run)
    return _run_out(run, [], False)


@impact_router.post("/runs/{run_id}/action", dependencies=[Depends(require_admin)])
async def mark_action(run_id: int, db: AsyncSession = Depends(get_db)):
    run = await _get_run(db, run_id)
    if run.condition != "action":
        raise HTTPException(status.HTTP_409_CONFLICT, "Only action runs have an action time.")
    if run.ended_at is not None:
        raise HTTPException(status.HTTP_409_CONFLICT, "Run already stopped.")
    run.action_at = _utcnow()
    await db.commit()
    return _run_out(run, await _run_points(db, run), False)


@impact_router.post("/runs/{run_id}/stop", dependencies=[Depends(require_admin)])
async def stop_run(run_id: int, db: AsyncSession = Depends(get_db)):
    run = await _get_run(db, run_id)
    if run.ended_at is None:
        run.ended_at = _utcnow()
        await db.commit()
    return _run_out(run, await _run_points(db, run), True)


@impact_router.delete("/runs/{run_id}", status_code=204, dependencies=[Depends(require_admin)])
async def delete_run(run_id: int, db: AsyncSession = Depends(get_db)):
    run = await _get_run(db, run_id)
    await db.delete(run)
    await db.commit()
