"""SourceSense – CSV export router.

Downloads every stored reading for a node (or all nodes), oldest first, with
all hardware and derived columns. Rows are read from the database in batches
and streamed, so a long recording from the physical node never has to fit in
memory at once and there is no row cap.
"""
import csv
import io
from datetime import date, datetime, time, timedelta, timezone
from typing import AsyncIterator, Optional

from fastapi import APIRouter, Depends, Query
from fastapi.responses import StreamingResponse
from sqlalchemy import asc, func, select
from sqlalchemy.ext.asyncio import AsyncSession, async_sessionmaker

from app.database import get_db
from app.models.reading import Reading
from app.services.reading_serialize import CSV_HEADERS, iso_utc, reading_to_csv_row

router = APIRouter(prefix="/api/v1/export", tags=["export"])

BATCH = 2000


def _naive_utc(dt: datetime) -> datetime:
    """Readings are stored as naive UTC; accept any offset from the caller."""
    return dt.astimezone(timezone.utc).replace(tzinfo=None) if dt.tzinfo else dt


def _filters(node_id: Optional[int], date_from: Optional[date], date_to: Optional[date],
             from_ts: Optional[datetime] = None, to_ts: Optional[datetime] = None):
    conds = []
    # Exact date-and-time range (e.g. 2026-12-06T09:30:00+05:30), both ends inclusive.
    if from_ts:
        conds.append(Reading.timestamp >= _naive_utc(from_ts))
    if to_ts:
        conds.append(Reading.timestamp <= _naive_utc(to_ts))
    if node_id is not None:
        conds.append(Reading.node_id == node_id)
    if date_from:
        conds.append(Reading.timestamp >= datetime.combine(date_from, time.min))
    if date_to:
        # Inclusive: the whole of date_to is part of the export.
        conds.append(Reading.timestamp < datetime.combine(date_to + timedelta(days=1), time.min))
    return conds


async def _csv_rows(conds, Session) -> AsyncIterator[str]:
    buf = io.StringIO()
    writer = csv.writer(buf)
    writer.writerow(CSV_HEADERS)
    yield buf.getvalue()

    last_id = 0
    while True:
        async with Session() as db:
            q = (select(Reading).where(*conds, Reading.id > last_id)
                 .order_by(asc(Reading.id)).limit(BATCH))
            rows = (await db.execute(q)).scalars().all()
        if not rows:
            break
        # Oldest first by timestamp inside each batch; ids already rise with arrival.
        rows.sort(key=lambda r: (r.timestamp, r.id))
        buf = io.StringIO()
        writer = csv.writer(buf)
        for r in rows:
            writer.writerow(reading_to_csv_row(r))
        last_id = max(r.id for r in rows)
        yield buf.getvalue()


@router.get("/csv")
async def export_csv(
    node_id: Optional[int] = Query(None),
    date_from: Optional[date] = Query(None),
    date_to: Optional[date] = Query(None),
    from_ts: Optional[datetime] = Query(None, description="Start date and time, ISO 8601 with offset; inclusive"),
    to_ts: Optional[datetime] = Query(None, description="End date and time, ISO 8601 with offset; inclusive"),
    db: AsyncSession = Depends(get_db),
):
    """Every stored reading as CSV (all columns, no row cap, dates inclusive).

    Narrow it with whole days (date_from/date_to) or an exact date-and-time
    range (from_ts/to_ts)."""
    conds = _filters(node_id, date_from, date_to, from_ts, to_ts)
    # The body is streamed after this function returns, so each batch opens its
    # own short session on the same engine instead of holding this one open.
    Session = async_sessionmaker(db.bind, expire_on_commit=False)
    stamp = datetime.now(timezone.utc).strftime("%Y%m%d-%H%M")
    filename = f"sourcesense_node{node_id if node_id is not None else 'all'}_{stamp}.csv"
    return StreamingResponse(
        _csv_rows(conds, Session),
        media_type="text/csv",
        headers={"Content-Disposition": f'attachment; filename="{filename}"'},
    )


@router.get("/summary")
async def export_summary(
    node_id: Optional[int] = Query(None),
    date_from: Optional[date] = Query(None),
    date_to: Optional[date] = Query(None),
    from_ts: Optional[datetime] = Query(None),
    to_ts: Optional[datetime] = Query(None),
    db: AsyncSession = Depends(get_db),
):
    """How many readings are stored and the time span they cover."""
    conds = _filters(node_id, date_from, date_to, from_ts, to_ts)
    q = select(func.count(Reading.id), func.min(Reading.timestamp), func.max(Reading.timestamp)).where(*conds)
    count, first, last = (await db.execute(q)).one()
    return {"node_id": node_id, "count": count, "first": iso_utc(first), "last": iso_utc(last)}
