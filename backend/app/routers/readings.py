"""
SourceSense – Sensor readings ingestion router.

POST /api/v1/readings  — ingest a new sensor reading
GET  /api/v1/readings  — paginated list of readings (optional node_id filter)
GET  /api/v1/readings/{reading_id} — single reading detail
"""
import logging
from datetime import datetime, timedelta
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
from app.services.classifier import classify, get_node_bundle
from app.services import gas_baseline
from app.routers.label_sessions import get_active_session_id
from app.services.action_dispatch import dispatch_action
from app import node_catalog as cat
from app.services import webhooks
from app.services import alert_dispatcher

from app.services.trust import calculate_sensor_trust
from app.security import check_device_key_db
from app.services.event_manager import event_manager
from app.services.ai import generate_forecast, optimize_intervention, safety_gate
from app.services.ai.actions import ACTION_MIN_AQI
from app.services.ai.safety import MIN_CONFIDENCE

logger = logging.getLogger(__name__)
router = APIRouter(prefix="/api/v1/readings", tags=["readings"])

# In-memory per-node state for validation context
_node_context: dict[int, dict] = {}


# Forecast trend: least-squares PM slope (ug/m3 per minute) over a 10 min window,
# so 5 s sensor noise does not read as a trend. Bandwidth-saver heartbeats (2 min
# apart) still give enough points inside the window.
_SLOPE_WINDOW_MIN = 10.0
_SLOPE_MIN_POINTS = 3

# Continuous pollution time required before a dispatch on nodes that are not instant.
PERSISTENCE_SEC = 300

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


def _action_gate(*, relay_state, running_since, aqi, clf, plan, control_mode,
                 instant, physical, required_sec, elapsed_sec, trust=None) -> dict:
    """Every condition the cloud checks before it runs an action, with how full
    each one is. Shown on the dashboard's Action status card; the decision
    itself is made in ingest_reading, this only reports it."""
    label = clf.get("label") or "unknown"
    missing = clf.get("missing_inputs") or []
    has_action = plan.get("action") not in (None, "NONE")
    aqi_ok = aqi is not None and aqi >= ACTION_MIN_AQI
    conf = float(plan.get("confidence") or 0.0)
    # Combined confidence = classifier confidence x sensor trust (optimizer.py).
    # Show both parts so a strong source match held by low sensor trust reads
    # as exactly that, not as a mystery low number.
    clf_pct = float(clf.get("confidence") or 0.0) * 100.0
    if trust is not None and label != "unknown" and plan.get("confidence") is not None:
        trust_pct = float(trust) * 100.0 if float(trust) <= 1.0 else float(trust)
        conf_detail = f"Source {clf_pct:.0f}% × sensor trust {trust_pct:.0f}% = {conf:.0f}%"
    elif label == "unknown":
        conf_detail = f"{conf:.0f}% (source not identified yet)"
    else:
        conf_detail = f"{conf:.0f}% combined"
    mode = (control_mode or "AUTONOMOUS").upper()

    if instant:
        dur = {"met": True, "progress": 1.0, "instant": True,
               "detail": ("Always met on the physical node" if physical else "Always met on the judge demo node")}
    elif required_sec == 0:
        dur = {"met": aqi_ok, "progress": 1.0 if aqi_ok else 0.0, "instant": True,
               "detail": "Skipped: trusted sensor and confident source"}
    else:
        done = elapsed_sec if aqi_ok else 0.0
        dur = {"met": aqi_ok and done >= required_sec, "progress": min(done / required_sec, 1.0),
               "instant": False, "value": round(done), "target": required_sec,
               "detail": f"{int(done // 60)}:{int(done % 60):02d} of {required_sec // 60}:00 above AQI {ACTION_MIN_AQI}"}

    conditions = [
        {"key": "data", "label": "Sensor data complete", "met": not missing,
         "progress": 0.0 if missing else 1.0,
         "detail": f"No {' or '.join(missing)} in this sample" if missing else "All inputs present"},
        {"key": "aqi", "label": f"AQI at or above {ACTION_MIN_AQI}", "met": aqi_ok,
         "progress": min((aqi or 0) / ACTION_MIN_AQI, 1.0), "value": aqi, "target": ACTION_MIN_AQI,
         "detail": f"AQI {aqi if aqi is not None else '—'} of {ACTION_MIN_AQI}"},
        {"key": "source", "label": "Pollution source identified", "met": label != "unknown" and (has_action or not aqi_ok),
         "progress": 0.0 if label == "unknown" else 1.0,
         "detail": "Identifying source" if label == "unknown" else label.replace("_", " ").capitalize()},
        {"key": "duration", "label": "Continuous pollution time", **dur},
        {"key": "confidence", "label": f"Confidence {int(MIN_CONFIDENCE)}% or more", "met": conf >= MIN_CONFIDENCE,
         "progress": min(conf / MIN_CONFIDENCE, 1.0), "value": round(conf, 1), "target": MIN_CONFIDENCE,
         "detail": conf_detail},
        {"key": "mode", "label": "Control mode allows dispatch", "met": mode in ("AUTONOMOUS", "SIMULATION"),
         "progress": 1.0 if mode in ("AUTONOMOUS", "SIMULATION") else 0.0,
         "detail": "Waiting for operator approval" if mode == "MANUAL" else mode.capitalize()},
    ]
    status = "running" if relay_state else ("held" if aqi_ok else "standby")
    return {
        "status": status,
        "running_since": running_since.isoformat() if relay_state and running_since else None,
        "met": sum(1 for c in conditions if c["met"]),
        "total": len(conditions),
        "conditions": conditions,
    }


def _update_pm10_slope(ctx: dict, pm10: Optional[float], ts: datetime, key: str = "slope") -> float:
    """Trend of a PM series in ug/m3 per minute (PM10 by default; ``key`` keeps a
    separate series per pollutant, e.g. "slope25" for PM2.5).

    Least-squares slope over the last ``_SLOPE_WINDOW_MIN`` minutes, so 5 s sensor
    noise averages out instead of being read as a trend. Needs at least
    ``_SLOPE_MIN_POINTS`` points spanning a minute; otherwise the trend is 0.
    Works for both 5 s uploads and 2 min bandwidth-saver heartbeats.
    """
    hist = ctx.setdefault(f"{key}_hist", [])
    if pm10 is not None:
        if hist and ts <= hist[-1][0]:
            hist[:] = [h for h in hist if h[0] < ts]   # out-of-order backlog packet
        hist.append((ts, float(pm10)))
    cutoff = ts - timedelta(minutes=_SLOPE_WINDOW_MIN)
    hist[:] = [h for h in hist if h[0] >= cutoff]
    if len(hist) < _SLOPE_MIN_POINTS:
        return 0.0
    t0 = hist[0][0]
    xs = [(h[0] - t0).total_seconds() / 60.0 for h in hist]
    if xs[-1] - xs[0] < 1.0:
        return 0.0
    ys = [h[1] for h in hist]
    mx, my = sum(xs) / len(xs), sum(ys) / len(ys)
    sxx = sum((x - mx) ** 2 for x in xs)
    if sxx <= 0:
        return 0.0
    return sum((x - mx) * (y - my) for x, y in zip(xs, ys)) / sxx


def _forecast_aqi(pm25_now: Optional[float], pm25_slope: float, pm10_forecast: dict) -> dict:
    """AQI outlook at +10/+20/+30 min from the PM2.5 and PM10 trends.

    AQI is the worst pollutant sub-index, so a source that mostly raises fine
    particles (combustion) shows up here even when PM10 barely moves.
    """
    pm25_forecast = generate_forecast(pm25_now, pm25_slope, 1.0) if pm25_now is not None else {}
    out = {}
    for m in (10, 20, 30):
        res = calculate_aqi(pm2_5=pm25_forecast.get(f"forecast_{m}m"), pm10=pm10_forecast.get(f"forecast_{m}m"))
        out[f"forecast_aqi_{m}m"] = res["aqi"]
    return out


async def _gas_background(db: AsyncSession, node_id: int, payload: SensorPayload, quality_flags: dict) -> dict:
    """
    This node's MQ background before the current reading, then add the reading
    to the window. The first call after a restart fills the window from the
    readings stored in the last 2 h, so a redeploy does not reset it.
    """
    if not gas_baseline.is_seeded(node_id):
        since = payload.Timestamp.replace(tzinfo=None) - timedelta(seconds=gas_baseline.WINDOW_S)
        rows = (await db.execute(
            select(Reading.timestamp, Reading.mq2, Reading.mq7, Reading.mq135, Reading.quality_flags)
            .where(Reading.node_id == node_id, Reading.timestamp >= since,
                   Reading.timestamp < payload.Timestamp.replace(tzinfo=None))
        )).all()
        gas_baseline.seed(node_id, [
            (r.timestamp, *(None if (r.quality_flags or {}).get(ch) == "failed_read" else getattr(r, ch)
                            for ch in gas_baseline.CHANNELS))
            for r in rows
        ])
    tracker = gas_baseline.get_tracker(node_id)
    bg = tracker.background(payload.Timestamp)
    tracker.add(payload.Timestamp, {
        ch: (None if quality_flags.get(ch) == "failed_read" else getattr(payload, ch.upper()))
        for ch in gas_baseline.CHANNELS
    })
    return bg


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
        is_main = payload.node_id == cat.PHYSICAL_NODE_ID
        is_collect = payload.node_id == cat.DATA_COLLECTION_NODE_ID
        node = Node(
            id=payload.node_id,
            name=(cat.PHYSICAL_NODE_NAME if is_main else cat.DATA_COLLECTION_NODE_NAME if is_collect
                  else f"Physical ESP32 node {payload.node_id} · Dhaka"),
            location_lat=cat.PHYSICAL_NODE_LAT if is_main else cat.NETWORK_CENTER_LAT,
            location_lon=cat.PHYSICAL_NODE_LON if is_main else cat.NETWORK_CENTER_LON,
            zone="Field",
            description=(cat.PHYSICAL_NODE_DESCRIPTION if is_main else cat.DATA_COLLECTION_NODE_DESCRIPTION if is_collect
                          else f"Physical ESP32 hardware (ID: {payload.node_id})"),
            pm10_threshold=100.0,
            control_mode="AUTONOMOUS",
            calib_a=0.33,
            calib_b=0.17,
            is_active=True,
            battery_level=payload.battery_level if payload.battery_level is not None else 100.0,
            is_charging=bool(payload.is_solar_charging),
            health_score=100.0,
        )
        db.add(node)
        await db.commit()
        await db.refresh(node)
        logger.info(f"Auto-created Node {payload.node_id} for physical device")

    # Remember the device's declared upload policy (used for its live/offline status)
    if payload.upload_mode and node.upload_mode != payload.upload_mode:
        node.upload_mode = payload.upload_mode
        await db.commit()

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

    # ── Gas background (nodes whose model reads gas rise above background) ────
    gas_bg = None
    bundle = None if demo_sim else get_node_bundle(node.id)
    if bundle is not None and any(f.endswith("_rise") for f in bundle[1].get("features", [])):
        gas_bg = await _gas_background(db, node.id, payload, quality_flags)

    # ── Classification ────────────────────────────────────────────────────────
    clf_result = classify(
        pm2_5=payload.PM2_5,
        pm10=payload.PM10 if is_pm10_usable(quality_flags) else None,
        mq2=payload.MQ2, mq4=payload.MQ4, mq6=payload.MQ6,
        mq7=payload.MQ7, mq8=payload.MQ8, mq131=payload.MQ131,
        mq135=payload.MQ135,
        humidity=effective_rh or payload.Humidity_Percent,
        quality_flags=quality_flags,
        pm1_0=payload.PM1_0,
        node_id=node.id,
        gas_background=gas_bg,
        aqi=aqi_result["aqi"],
    )

    # ── Real Intelligence Layer ─────────────────────────────────────────────────
    trust_score = calculate_sensor_trust(node.id, payload.PM10, quality_flags, payload.Timestamp)
    
    # Continuous pollution time before a dispatch. The physical node and the
    # Judge demo node act at once (the condition is always met for them); other
    # simulated nodes act at once only on trusted, confident readings, else
    # after PERSISTENCE_SEC of pollution above the action level.
    physical = _is_physical_node(node)
    if demo_sim:
        trust_score = 1.0
    instant_node = demo_sim or physical
    if instant_node or (trust_score >= 0.50 and clf_result["confidence"] >= 0.50):
        persistence_delay = 0
    else:
        persistence_delay = PERSISTENCE_SEC

    # "Pollution" here is the same level the playbook acts on: AQI >= 101.
    event_state = event_manager.process_reading(
        node_id=node.id,
        pm10=aqi_result["aqi"],
        threshold=ACTION_MIN_AQI,
        classifier_label=clf_result["label"],
        trust_score=trust_score,
        timestamp=payload.Timestamp,
        persistence_sec=persistence_delay
    )
    
    # Short-term forecast from a smoothed per-minute slope of corrected PM10
    pm10_slope = _update_pm10_slope(ctx, correction["pm10_corrected"], payload.Timestamp)
    time_factor = 1.0
    forecast_data = generate_forecast(correction["pm10_corrected"], pm10_slope, time_factor)
    pm25_slope = _update_pm10_slope(ctx, correction["pm2_5_corrected"], payload.Timestamp, key="slope25")
    forecast_aqi = _forecast_aqi(correction["pm2_5_corrected"], pm25_slope, forecast_data)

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
        why = clf_result.get("abstain_reason") or "Still identifying the source: the pattern does not match a known class yet."
        safe_decision = {"relay_action": "OFF", "reason": f"{why} Operator review needed before any action."}
    elif opt_plan.get("action") == "NONE":
        safe_decision = {"relay_action": "OFF", "reason": opt_plan.get("reason")}
    elif event_state not in ["CONFIRMED", "AUTHORIZED", "ACTIVE_MITIGATION"]:
        safe_decision = {"relay_action": "OFF", "reason": f"Held: AQI must stay at {ACTION_MIN_AQI}+ for {persistence_delay // 60} min in a row before {opt_plan.get('title', 'the action')} runs."}
    else:
        safe_decision = safety_gate(node.id, node.control_mode, opt_plan)
    if clf_result.get("input_notes") and clf_result["label"] != "unknown":
        # Say which sensor was left out, so the label is read with that in mind.
        safe_decision = {**safe_decision,
                         "reason": f"{safe_decision.get('reason') or ''} Note: {'; '.join(clf_result['input_notes'])}.".strip()}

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
    if relay_state:
        ctx.setdefault("running_since", payload.Timestamp)
    else:
        ctx.pop("running_since", None)
    gate = _action_gate(
        relay_state=relay_state, running_since=ctx.get("running_since"),
        aqi=aqi_result["aqi"], clf=clf_result, plan=opt_plan,
        control_mode=node.control_mode, instant=instant_node, physical=physical,
        required_sec=persistence_delay,
        elapsed_sec=event_manager.elapsed_sec(node.id, payload.Timestamp),
        trust=trust_score,
    )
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
        action_plan={**opt_plan, "gate": gate},
        intensity=opt_plan.get("intensity") if relay_state else None,
        duration_min=opt_plan.get("duration_min") if relay_state else None,
        sensor_trust_score=trust_score * 100.0,
        forecast_10m=forecast_data["forecast_10m"],
        forecast_20m=forecast_data["forecast_20m"],
        forecast_30m=forecast_data["forecast_30m"],
        forecast_aqi_10m=forecast_aqi["forecast_aqi_10m"],
        forecast_aqi_20m=forecast_aqi["forecast_aqi_20m"],
        forecast_aqi_30m=forecast_aqi["forecast_aqi_30m"],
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
        dispatch_entry = dispatch_action(
            node_id=node.id,
            zone=node.zone,
            dispatch=relay_action,
            plan=event_plan,
            source=clf_result["label"],
            aqi=aqi_result["aqi"],
            reason=safe_decision.get("reason", ""),
        )

        # Per-class webhook from the Settings page (sent in the background)
        await webhooks.schedule(
            db, clf_result["label"],
            webhooks.build_payload(
                event="action_dispatched" if relay_action == "ON" else "action_stood_down",
                node=node,
                reading={
                    "timestamp": payload.Timestamp.isoformat() + "Z",
                    "pm2_5": correction["pm2_5_corrected"], "pm10": correction["pm10_corrected"],
                    "pm2_5_raw": payload.PM2_5, "pm10_raw": payload.PM10,
                    "temperature_c": payload.Temperature_C, "humidity_percent": payload.Humidity_Percent,
                    "mq2": payload.MQ2, "mq7": payload.MQ7, "mq135": payload.MQ135,
                    "forecast_aqi_30m": forecast_aqi["forecast_aqi_30m"],
                    "sensor_trust_pct": round(trust_score * 100.0, 1),
                },
                plan=event_plan, source=clf_result["label"],
                confidence=clf_result["confidence"], aqi=aqi_result["aqi"],
                aqi_category=aqi_result["aqi_category"],
            ),
            dispatch_entry,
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
