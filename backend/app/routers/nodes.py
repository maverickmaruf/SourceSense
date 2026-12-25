"""SourceSense – Node management router."""
from typing import Optional
from fastapi import APIRouter, Depends, HTTPException, Query
from sqlalchemy.ext.asyncio import AsyncSession
from sqlalchemy import select, desc
from datetime import datetime, timedelta, timezone

from app.database import get_db
from app.models.node import Node
from app.models.reading import Reading
from app.schemas.node import NodeCreate, NodeUpdate, NodeOut
from app.security import require_admin

router = APIRouter(prefix="/api/v1/nodes", tags=["nodes"])

@router.get("/dashboard/maintenance")
async def get_maintenance_dashboard(db: AsyncSession = Depends(get_db)):
    """
    Predictive maintenance dashboard endpoint.
    Flags sensors that require physical cleaning or battery replacement.
    """
    q = select(Node).where(Node.is_active == True)
    result = await db.execute(q)
    nodes = result.scalars().all()
    
    maintenance_alerts = []
    for node in nodes:
        alerts = []
        if node.battery_level is not None and node.battery_level < 20.0:
            alerts.append(f"Low battery: {node.battery_level}%")
        if node.power_consumption_w is not None and node.power_consumption_w > 5.0:
            alerts.append(f"High power consumption: {node.power_consumption_w}W")
            
        now = datetime.now(timezone.utc)
        if node.last_cleaning_date:
            days_since_clean = (now - node.last_cleaning_date).days
            if days_since_clean > 30:
                alerts.append(f"Sensor cleaning overdue ({days_since_clean} days)")
        else:
            alerts.append("Sensor has never been cleaned")
            
        if node.last_battery_replacement:
            days_since_replace = (now - node.last_battery_replacement).days
            if days_since_replace > 365:
                alerts.append(f"Battery replacement recommended ({days_since_replace} days)")
                
        if alerts:
            maintenance_alerts.append({
                "node_id": node.id,
                "node_name": node.name,
                "location": f"{node.location_lat}, {node.location_lon}",
                "alerts": alerts
            })
            
    return {"status": "ok", "maintenance_alerts": maintenance_alerts}


# ── Live status and health ─────────────────────────────────────────────────────
# "Live" is decided from when the server last RECEIVED a packet (created_at), not
# from the device's own timestamp, so a node that stopped sending shows offline
# even if its last packet carried a future or back-dated time.
CONTINUOUS_LIVE_S = 30          # 5 s uploads: 6 missed packets = no longer live
SAVER_LIVE_S = 180              # bandwidth saver: 2 min heartbeat + margin
SAVER_MIN_GAP_S = 60            # median gap above this = bandwidth-saver mode
# Flags that make a packet incomplete. MQ-7 is left out on purpose: its flag is
# still stored with the reading, but it does not count against completeness.
DATA_FLAGS = ("pm", "pm10", "humidity", "temperature", "pm_dual", "mq2", "mq135")


def _as_utc(dt: Optional[datetime]) -> Optional[datetime]:
    if dt is None:
        return None
    return dt.replace(tzinfo=timezone.utc) if dt.tzinfo is None else dt.astimezone(timezone.utc)


def node_status(received: list[datetime], now: datetime, declared_mode: Optional[str] = None) -> dict:
    """Status from the receive times of a node's latest packets (newest first).

    ``declared_mode`` is what the device says about itself ("continuous" or
    "bandwidth_saver"); without it the mode is inferred from the packet gaps.
    A bandwidth-saver node that just left alert mode has 5 s gaps but will next
    send a 2 min heartbeat, so its declared mode wins."""
    if not received:
        return {"status": "never", "mode": "unknown", "last_seen": None, "age_s": None, "expected_interval_s": None}
    times = [_as_utc(t) for t in received]
    age = max(0.0, (now - times[0]).total_seconds())
    gaps = sorted((times[i] - times[i + 1]).total_seconds() for i in range(len(times) - 1))
    median_gap = gaps[len(gaps) // 2] if gaps else None
    saver = median_gap is not None and median_gap > SAVER_MIN_GAP_S
    if declared_mode in ("continuous", "bandwidth_saver"):
        saver = declared_mode == "bandwidth_saver"
    # One packet so far: the mode is unknown, so allow a heartbeat's time.
    known = median_gap is not None or declared_mode is not None
    limit = CONTINUOUS_LIVE_S if (known and not saver) else SAVER_LIVE_S
    if age <= limit:
        status = "live"
    elif age <= SAVER_LIVE_S:
        status = "delayed"   # a 5 s node has gone quiet; offline if it stays quiet
    else:
        status = "offline"
    return {
        "status": status,
        "mode": "bandwidth_saver" if saver else ("continuous" if known else "unknown"),
        "last_seen": times[0].isoformat(),
        "age_s": round(age, 1),
        "expected_interval_s": round(median_gap, 1) if median_gap is not None else None,
    }


@router.get("/status")
async def nodes_status(db: AsyncSession = Depends(get_db)):
    """Per node: live/offline, upload mode, last seen, and last-hour data health."""
    now = datetime.now(timezone.utc)
    hour_ago = now - timedelta(hours=1)
    nodes = (await db.execute(select(Node).where(Node.is_active == True))).scalars().all()  # noqa: E712
    out = []
    for node in nodes:
        recent = (await db.execute(
            select(Reading.created_at).where(Reading.node_id == node.id)
            .order_by(desc(Reading.id)).limit(7)
        )).scalars().all()
        st = node_status(list(recent), now, node.upload_mode)
        rows = (await db.execute(
            select(Reading.quality_flags, Reading.sensor_trust_score, Reading.battery_level,
                   Reading.is_solar_charging, Reading.aqi)
            .where(Reading.node_id == node.id, Reading.created_at >= hour_ago)
            .order_by(desc(Reading.id)).limit(2000)
        )).all()
        packets = len(rows)
        complete = sum(1 for r in rows if not any(k in (r.quality_flags or {}) for k in DATA_FLAGS))
        trusts = [r.sensor_trust_score for r in rows if r.sensor_trust_score is not None]
        latest = rows[0] if rows else None
        out.append({
            "node_id": node.id,
            "name": node.name,
            **st,
            "packets_1h": packets,
            "complete_pct": round(100.0 * complete / packets, 1) if packets else None,
            "avg_trust": round(sum(trusts) / len(trusts), 1) if trusts else None,
            "missing_now": sorted(k for k in (latest.quality_flags or {}) if k in DATA_FLAGS) if latest else [],
            "battery_level": latest.battery_level if latest else None,
            "is_solar_charging": latest.is_solar_charging if latest else None,
        })
    return {"generated_at": now.isoformat(), "nodes": out}


@router.post("", response_model=NodeOut, status_code=201, dependencies=[Depends(require_admin)])
async def create_node(payload: NodeCreate, db: AsyncSession = Depends(get_db)):
    node = Node(**payload.model_dump())
    db.add(node)
    await db.commit()
    await db.refresh(node)
    return node


@router.get("", response_model=list[NodeOut])
async def list_nodes(
    active_only: bool = Query(True),
    db: AsyncSession = Depends(get_db)
):
    q = select(Node).order_by(Node.name)
    if active_only:
        q = q.where(Node.is_active == True)  # noqa: E712
    result = await db.execute(q)
    return result.scalars().all()


@router.get("/{node_id}", response_model=NodeOut)
async def get_node(node_id: int, db: AsyncSession = Depends(get_db)):
    result = await db.execute(select(Node).where(Node.id == node_id))
    node = result.scalar_one_or_none()
    if not node:
        raise HTTPException(status_code=404, detail="Node not found")
    return node


@router.patch("/{node_id}", response_model=NodeOut, dependencies=[Depends(require_admin)])
async def update_node(node_id: int, payload: NodeUpdate, db: AsyncSession = Depends(get_db)):
    result = await db.execute(select(Node).where(Node.id == node_id))
    node = result.scalar_one_or_none()
    if not node:
        raise HTTPException(status_code=404, detail="Node not found")
    for field, value in payload.model_dump(exclude_none=True).items():
        setattr(node, field, value)
    await db.commit()
    await db.refresh(node)
    return node


@router.delete("/{node_id}", status_code=204, dependencies=[Depends(require_admin)])
async def deactivate_node(node_id: int, db: AsyncSession = Depends(get_db)):
    result = await db.execute(select(Node).where(Node.id == node_id))
    node = result.scalar_one_or_none()
    if not node:
        raise HTTPException(status_code=404, detail="Node not found")
    node.is_active = False
    await db.commit()
