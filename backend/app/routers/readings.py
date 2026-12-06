"""
SourceSense – Sensor readings ingestion router.

POST /api/v1/readings  — ingest a new sensor reading
GET  /api/v1/readings  — paginated list of readings (optional node_id filter)
GET  /api/v1/readings/{reading_id} — single reading detail
"""
import logging
from datetime import datetime
from typing import Optional

from fastapi import APIRouter, Depends, Header, HTTPException, Query
from sqlalchemy.ext.asyncio import AsyncSession
from sqlalchemy import select, desc

from app.database import get_db
from app.models.node import Node
from app.models.reading import Reading
from app.models.event import Event
from app.models.alert import Alert
from app.schemas.reading import SensorPayload, ReadingOut, IngestionResponse
from app.services.validator import (
    validate_reading, get_effective_humidity,
    is_pm10_usable, summarise_flags,
)
from app.services.humidity_correction import correct_reading
from app.services.aqi_calculator import calculate_aqi
from app.services.classifier import classify
from app.routers.label_sessions import get_active_session_id
from app.services.action_dispatch import dispatch_action
from app.services import alert_dispatcher

from app.services.trust import calculate_sensor_trust
from app.security import check_device_key_db
from app.services.event_manager import event_manager
from app.services.ai import generate_forecast, optimize_intervention, safety_gate

logger = logging.getLogger(__name__)
router = APIRouter(prefix="/api/v1/readings", tags=["readings"])

# In-memory per-node state for validation context
_node_context: dict[int, dict] = {}


# Forecast trend: per-minute PM10 slope, smoothed so 5 s sensor noise does not
# dominate. Gaps longer than this restart the slope (e.g. bandwidth-saver heartbeats
# are 2 min apart, which is still used).
_SLOPE_EMA_ALPHA = 0.3
_SLOPE_MAX_GAP_MIN = 15.0

_PHYSICAL_KEYWORDS = ("hardware", "esp32", "esp8266", "physical")


def _is_physical_node(node: Node) -> bool:
    """Real hardware nodes. They always go through validation and trust scoring."""
    if node.id == 30:
        return True
    text = f"{node.name or ''} {node.description or ''}".lower()
    return any(k in text for k in _PHYSICAL_KEYWORDS)


def _is_demo_sim_node(node: Node) -> bool:
    """Simulated showcase nodes (Judge View) that skip quality gates for instant demos."""
    if _is_physical_node(node):
        return False
    return "Judge" in (node.name or "") or node.zone in ["Demo", "Judge"]


def _update_pm10_slope(ctx: dict, pm10: Optional[float], ts: datetime) -> float:
    """Return a smoothed PM10 slope in ug/m3 per minute."""
    prev = ctx.get("slope_prev")
    slope = ctx.get("slope_ema", 0.0)
    if pm10 is None:
        return slope
    if prev is not None:
        prev_pm10, prev_ts = prev
        dt_min = (ts - prev_ts).total_seconds() / 60.0
        if 0 < dt_min <= _SLOPE_MAX_GAP_MIN:
            inst = (pm10 - prev_pm10) / dt_min
            slope = _SLOPE_EMA_ALPHA * inst + (1 - _SLOPE_EMA_ALPHA) * slope
        elif dt_min > _SLOPE_MAX_GAP_MIN:
            slope = 0.0
    ctx["slope_prev"] = (pm10, ts)
    ctx["slope_ema"] = slope
    return slope


def _get_node_context(node_id: int) -> dict:
    if node_id not in _node_context:
        _node_context[node_id] = {
            "prev_row": None,
            "prev_valid_humidity": None,
            "first_seen": None,
        }
    return _node_context[node_id]


@router.post("", response_model=IngestionResponse, status_code=201)
@router.post("/", response_model=IngestionResponse, status_code=201, include_in_schema=False)
async def ingest_reading(
    payload: SensorPayload,
    db: AsyncSession = Depends(get_db),
    x_device_key: Optional[str] = Header(default=None),
):
    """Ingest a new sensor reading, run validation, compute AQI + classification.

    Needs an X-Device-Key header for this node when DEVICE_KEYS is configured.
    """
    await check_device_key_db(db, payload.node_id, x_device_key)
    # ── Fetch node ────────────────────────────────────────────────────────────
    result = await db.execute(select(Node).where(Node.id == payload.node_id))
    node: Optional[Node] = result.scalar_one_or_none()
    if not node:
        # Auto-create node for physical hardware devices (e.g. Node 30) to prevent 404
        node = Node(
            id=payload.node_id,
            name=f"00 - AI Edge Test Node" if payload.node_id == 30 else f"Physical Edge Node {payload.node_id}",
            location_lat=23.8103,
            location_lon=90.4125,
            zone="Field",
            description=f"Hardware ESP32 Edge Device (ID: {payload.node_id})",
            pm10_threshold=100.0,
            control_mode="AUTONOMOUS",
            calib_a=0.33,
            calib_b=0.17,
            is_active=True,
            battery_level=payload.battery_level or 100.0,
            is_charging=payload.is_solar_charging or False,
            health_score=100.0,
        )
        db.add(node)
        await db.commit()
        await db.refresh(node)
        logger.info(f"Auto-created Node {payload.node_id} for physical device")

    # ── Retransmission guard ─────────────────────────────────────────────────
    # A device resends a packet when it never got an answer (Wi-Fi drop, cold
    # start timeout) even though the first copy may already be stored. The same
    # node, timestamp and sensor values means the same packet: keep one row.
    dup = (await db.execute(
        select(Reading).where(
            Reading.node_id == payload.node_id,
            Reading.timestamp == payload.Timestamp,
            Reading.pm2_5_raw == payload.PM2_5,
            Reading.pm10_raw == payload.PM10,
            Reading.mq2 == payload.MQ2,
            Reading.mq7 == payload.MQ7,
            Reading.mq135 == payload.MQ135,
        ).limit(1)
    )).scalar_one_or_none()
    if dup is not None:
        return IngestionResponse(
            status="duplicate",
            reading_id=dup.id,
            quality_flags=dup.quality_flags or {},
            validation_summary=summarise_flags(dup.quality_flags or {}),
            aqi=dup.aqi,
            aqi_category=dup.aqi_category,
            classifier_label=dup.classifier_label,
            classifier_confidence=dup.classifier_confidence,
            relay_state=bool(dup.relay_state),
            relay_action=None,
            action_type=dup.action_type,
            action_reason=dup.action_reason,
            sensor_trust_score=dup.sensor_trust_score or 100.0,
            forecast_10m=dup.forecast_10m,
            forecast_20m=dup.forecast_20m,
            forecast_30m=dup.forecast_30m,
        )

    ctx = _get_node_context(payload.node_id)
    if ctx["first_seen"] is None:
        ctx["first_seen"] = payload.Timestamp

    # ── Row dict for validation ───────────────────────────────────────────────
    row = {
        "Timestamp": payload.Timestamp,
        "PM1.0": payload.PM1_0,
        "PM2.5": payload.PM2_5,
        "PM10": payload.PM10,
        "Humidity_Percent": payload.Humidity_Percent,
        "MQ2": payload.MQ2, "MQ4": payload.MQ4, "MQ6": payload.MQ6,
        "MQ7": payload.MQ7, "MQ8": payload.MQ8, "MQ131": payload.MQ131,
        "MQ135": payload.MQ135,
    }

    # ── Validate ──────────────────────────────────────────────────────────────
    # Simulated Judge View / Demo nodes bypass quality gates for an instant showcase.
    # Physical hardware never does: real sensor faults must not trigger actions.
    demo_sim = _is_demo_sim_node(node)
    if demo_sim:
        quality_flags = {}
    else:
        quality_flags = validate_reading(
            row=row,
            prev_row=ctx["prev_row"],
            node_first_seen=ctx["first_seen"],
        )

    # ── Sensors that sent no value (null from firmware) ──────────────────────
    # Flagged so the gap is visible; never replaced by an invented number.
    if payload.PM2_5 is None and payload.PM10 is None:
        quality_flags["pm"] = "no_data"
    if payload.Humidity_Percent is None:
        quality_flags["humidity"] = "no_data"
    if payload.Temperature_C is None:
        quality_flags["temperature"] = "no_data"

    # ── Effective humidity (substitute if glitched or missing) ────────────────
    if payload.Humidity_Percent is None:
        effective_rh = ctx["prev_valid_humidity"]
    else:
        effective_rh = get_effective_humidity(
            current_humidity=payload.Humidity_Percent,
            quality_flags=quality_flags,
            prev_valid_humidity=ctx["prev_valid_humidity"],
        )
        if quality_flags.get("humidity") != "sensor_glitch":
            ctx["prev_valid_humidity"] = payload.Humidity_Percent

    # ── PM correction ─────────────────────────────────────────────────────────
    correction = correct_reading(
        pm2_5_raw=payload.PM2_5,
        pm10_raw=payload.PM10,
        effective_rh=effective_rh,
        a=node.calib_a,
        b=node.calib_b,
        pm10_flagged=quality_flags.get("pm10") == "failed_read",
        humidity_flagged=quality_flags.get("humidity") == "sensor_glitch",
    )

    # ── AQI ───────────────────────────────────────────────────────────────────
    aqi_result = calculate_aqi(
        pm2_5=correction["pm2_5_corrected"],
        pm10=correction["pm10_corrected"],
    )

    # ── Classification ────────────────────────────────────────────────────────
    clf_result = classify(
        pm2_5=payload.PM2_5,
        pm10=payload.PM10 if is_pm10_usable(quality_flags) else None,
        mq2=payload.MQ2, mq4=payload.MQ4, mq6=payload.MQ6,
        mq7=payload.MQ7, mq8=payload.MQ8, mq131=payload.MQ131,
        mq135=payload.MQ135,
        humidity=effective_rh or payload.Humidity_Percent,
        quality_flags=quality_flags,
    )

    # ── Real Intelligence Layer ─────────────────────────────────────────────────
    trust_score = calculate_sensor_trust(node.id, payload.PM10, quality_flags, payload.Timestamp)
    
    # Trigger instant action (persistence_delay = 0) when sensor trust >= 50% and AI confidence >= 50%
    if demo_sim:
        trust_score = 1.0
        persistence_delay = 0
    elif trust_score >= 0.50 and clf_result["confidence"] >= 0.50:
        persistence_delay = 0
    else:
        persistence_delay = 300
    
    # Check persistence and set event state
    event_state = event_manager.process_reading(
        node_id=node.id, 
        pm10=correction["pm10_corrected"], 
        threshold=node.pm10_threshold, 
        classifier_label=clf_result["label"], 
        trust_score=trust_score, 
        timestamp=payload.Timestamp,
        persistence_sec=persistence_delay
    )
    
    # Short-term forecast from a smoothed per-minute slope of corrected PM10
    pm10_slope = _update_pm10_slope(ctx, correction["pm10_corrected"], payload.Timestamp)
    time_factor = 1.0
    forecast_data = generate_forecast(correction["pm10_corrected"], pm10_slope, time_factor)

    # Cloud action plan for this pollution class and situation
    opt_plan = optimize_intervention(
         zone=node.zone,
         pm10=correction["pm10_corrected"],
         forecast_30m=forecast_data["forecast_30m"],
         sensor_trust=trust_score,
         classifier_label=clf_result["label"],
         classifier_confidence=clf_result["confidence"],
         aqi=aqi_result["aqi"],
         humidity=effective_rh if effective_rh is not None else payload.Humidity_Percent,
         timestamp=payload.Timestamp,
         pm2_5=correction["pm2_5_corrected"],
    )

    # Safety / approval gate (evidence based)
    if clf_result.get("missing_inputs"):
        safe_decision = {"relay_action": "OFF", "reason": f"No {' or '.join(clf_result['missing_inputs'])} data in this sample. Check the sensor; no action until readings return."}
    elif clf_result["label"] == "unknown":
        safe_decision = {"relay_action": "OFF", "reason": "Source unclear (classifier abstained). Operator review needed before any action."}
    elif opt_plan.get("action") == "NONE":
        safe_decision = {"relay_action": "OFF", "reason": opt_plan.get("reason")}
    elif event_state not in ["CONFIRMED", "AUTHORIZED", "ACTIVE_MITIGATION"]:
        safe_decision = {"relay_action": "OFF", "reason": f"Event {event_state.lower()}: waiting for persistence before dispatching {opt_plan.get('title', 'action')}."}
    else:
        safe_decision = safety_gate(node.id, node.control_mode, opt_plan)

    # relay_state / relay_action now mean "cloud action dispatched" (no hardware relay).
    relay_state = safe_decision["relay_action"] == "ON"
    prev_state = ctx.get("prev_relay_state", False)
    prev_plan = ctx.get("active_plan")
    action_changed = relay_state and prev_state and prev_plan and prev_plan.get("action") != opt_plan.get("action")
    if relay_state != prev_state or action_changed:
        relay_action = "ON" if relay_state else "OFF"
    else:
        relay_action = None
    ctx["prev_relay_state"] = relay_state
    event_plan = opt_plan if relay_state else (prev_plan or opt_plan)
    ctx["active_plan"] = opt_plan if relay_state else None

    # ── Ground-truth label session (open recording on this node, if any) ───────
    label_session_id = await get_active_session_id(db, node.id)

    # ── Persist reading ───────────────────────────────────────────────────────
    reading = Reading(
        label_session_id=label_session_id,
        node_id=node.id,
        timestamp=payload.Timestamp,
        temperature_c=payload.Temperature_C,
        humidity_percent=payload.Humidity_Percent,
        pm1_0_raw=payload.PM1_0,
        pm2_5_raw=payload.PM2_5,
        pm10_raw=payload.PM10 if quality_flags.get("pm10") != "failed_read" else None,
        pm2_5_corrected=correction["pm2_5_corrected"],
        pm10_corrected=correction["pm10_corrected"],
        humidity_used=effective_rh,
        mq2=payload.MQ2, mq4=payload.MQ4, mq6=payload.MQ6,
        mq7=payload.MQ7, mq8=payload.MQ8, mq131=payload.MQ131,
        mq135=payload.MQ135,
        quality_flags=quality_flags,
        aqi=aqi_result["aqi"],
        aqi_category=aqi_result["aqi_category"],
        aqi_pm25_subindex=aqi_result["pm25_subindex"],
        aqi_pm10_subindex=aqi_result["pm10_subindex"],
        classifier_label=clf_result["label"],
        classifier_confidence=clf_result["confidence"],
        relay_state=relay_state,
        action_reason=(safe_decision.get("reason") or "")[:256],
        action_type=opt_plan.get("action"),
        action_plan=opt_plan,
        intensity=opt_plan.get("intensity") if relay_state else None,
        duration_min=opt_plan.get("duration_min") if relay_state else None,
        sensor_trust_score=trust_score * 100.0,
        forecast_10m=forecast_data["forecast_10m"],
        forecast_20m=forecast_data["forecast_20m"],
        forecast_30m=forecast_data["forecast_30m"],
        battery_level=payload.battery_level,
        is_solar_charging=payload.is_solar_charging,
    )
    db.add(reading)
    await db.flush()

    # ── Log suppression event if relay changed ────────────────────────────────
    if relay_action in ("ON", "OFF"):
        event = Event(
            node_id=node.id,
            reading_id=reading.id,
            timestamp=payload.Timestamp,
            pm10_raw=payload.PM10,
            pm10_corrected=correction["pm10_corrected"],
            pm2_5_raw=payload.PM2_5,
            pm2_5_corrected=correction["pm2_5_corrected"],
            classifier_label=clf_result["label"],
            classifier_confidence=clf_result["confidence"],
            quality_flags=quality_flags,
            relay_action=relay_action,
            trigger_reason=(safe_decision.get("reason") or "")[:256],
            action_type=event_plan.get("action"),
            action_plan=event_plan,
            intensity=opt_plan.get("intensity") if relay_action == "ON" else None,
            duration_min=opt_plan.get("duration_min") if relay_action == "ON" else None,
            pm_before=correction["pm10_corrected"] if relay_action == "ON" else None,
            # pm_after_actual is filled on stand-down so before/after is measured, not estimated
            pm_after_actual=correction["pm10_corrected"] if relay_action == "OFF" else None,
        )
        db.add(event)
        await db.flush()

        # Record the dispatch (or stand-down) for the responsible city channel
        dispatch_action(
            node_id=node.id,
            zone=node.zone,
            dispatch=relay_action,
            plan=event_plan,
            source=clf_result["label"],
            aqi=aqi_result["aqi"],
            reason=safe_decision.get("reason", ""),
        )

        # Dispatch alerts
        dispatch_results = alert_dispatcher.dispatch(
            event_data={
                "relay_action": relay_action,
                "pm10_corrected": correction["pm10_corrected"],
                "classifier_label": clf_result["label"],
                "classifier_confidence": clf_result["confidence"],
                "timestamp": str(payload.Timestamp),
                "node_name": node.name,
                "trigger_reason": safe_decision.get("reason"),
                "action_title": event_plan.get("title"),
                "action_steps": event_plan.get("steps") or [],
                "public_advisory": event_plan.get("public_advisory"),
            },
            site_manager_phone=node.site_manager_phone,
            site_manager_email=node.site_manager_email,
        )
        for res in dispatch_results:
            alert = Alert(
                event_id=event.id,
                channel=res["channel"],
                recipient=res["recipient"],
                status=res["status"],
                message=res.get("message"),
                error_detail=res.get("detail"),
            )
            db.add(alert)

    await db.commit()
    await db.refresh(reading)

    # Update context
    ctx["prev_row"] = row

    return IngestionResponse(
        status="ok",
        reading_id=reading.id,
        quality_flags=quality_flags,
        validation_summary=summarise_flags(quality_flags),
        aqi=aqi_result["aqi"],
        aqi_category=aqi_result["aqi_category"],
        classifier_label=clf_result["label"],
        classifier_confidence=clf_result["confidence"],
        relay_state=relay_state,
        relay_action=relay_action,
        action_type=opt_plan.get("action") if relay_state else None,
        action_reason=(safe_decision.get("reason") or "")[:256],
        sensor_trust_score=round(trust_score * 100.0, 1),
        forecast_10m=forecast_data["forecast_10m"],
        forecast_20m=forecast_data["forecast_20m"],
        forecast_30m=forecast_data["forecast_30m"],
    )


@router.get("", response_model=list[ReadingOut])
async def list_readings(
    node_id: Optional[int] = Query(None),
    limit: int = Query(100, le=500),
    offset: int = Query(0),
    db: AsyncSession = Depends(get_db),
):
    q = select(Reading).order_by(desc(Reading.timestamp)).limit(limit).offset(offset)
    if node_id:
        q = q.where(Reading.node_id == node_id)
    result = await db.execute(q)
    return result.scalars().all()


@router.get("/{reading_id}", response_model=ReadingOut)
async def get_reading(reading_id: int, db: AsyncSession = Depends(get_db)):
    result = await db.execute(select(Reading).where(Reading.id == reading_id))
    reading = result.scalar_one_or_none()
    if not reading:
        raise HTTPException(status_code=404, detail="Reading not found")
    return reading
