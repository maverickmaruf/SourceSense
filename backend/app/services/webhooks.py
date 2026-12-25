"""
SourceSense – Per-class action webhooks.

On the Settings page an operator can give each pollution class an HTTPS
endpoint (a city agency's API, a Slack/Teams incoming webhook, an n8n flow).
When the cloud dispatches or stands down an action for that class, the
warning and the data behind it are POSTed there as JSON.

Delivery runs in the background so a slow endpoint never delays ingestion.
The result of the last delivery per class is kept in memory and shown on the
Settings page and in the dispatch log.
"""
from __future__ import annotations

import asyncio
import logging
from datetime import datetime, timezone
from typing import Optional
from urllib.parse import urlparse

import httpx

from app.config import settings
from app.services.reading_serialize import _local_parts, iso_utc

logger = logging.getLogger(__name__)

WEBHOOKS_KEY = "action_webhooks"   # app_settings key: {class: {"enabled": bool, "url": str}}
TIMEOUT_S = 6.0
ACTION_RADIUS_M = 50   # area an action covers around its node: fixed, not measured

# Classes that have a cloud action, with the action they trigger.
WEBHOOK_CLASSES = {
    "construction_dust": "SPRAY",
    "vehicle_combustion": "TRAFFIC_ADVISORY",
    "waste_burning": "FIRE_DISPATCH",
    "industrial_emissions": "INDUSTRY_INSPECTION",
    "humid_haze": "HEALTH_ADVISORY",
    "regional_haze": "HEALTH_ADVISORY",
}

# Last delivery per class, for the Settings page: {class: {...}}
last_delivery: dict[str, dict] = {}
_tasks: set[asyncio.Task] = set()


def _round1(v) -> Optional[float]:
    return round(float(v), 1) if v is not None else None


def valid_url(url: str) -> bool:
    try:
        u = urlparse(url)
    except ValueError:
        return False
    return u.scheme in ("http", "https") and bool(u.netloc)


def mask_url(url: Optional[str]) -> Optional[str]:
    """Show where it goes without exposing a token in the path or query."""
    if not url:
        return None
    u = urlparse(url)
    path = u.path or "/"
    if len(path) > 14:
        path = path[:10] + "…"
    return f"{u.scheme}://{u.netloc}{path}{'?…' if u.query else ''}"


async def load_webhooks(db) -> dict:
    from sqlalchemy import select
    from app.models.app_setting import AppSetting

    row = (await db.execute(select(AppSetting).where(AppSetting.key == WEBHOOKS_KEY))).scalar_one_or_none()
    value = row.value if row is not None else None
    return value if isinstance(value, dict) else {}


def _suggested_intensity(plan: dict, source: str, confidence, aqi, level, trend) -> Optional[dict]:
    """How strongly to act: the plan's priority (AQI band, one step up when the
    30 min trend is rising, lower for haze) with the values it rests on."""
    if not plan.get("priority"):
        return None
    why = [f"AQI {aqi} ({level})"]
    if trend and trend != "unknown":
        why.append({"stable": "steady"}.get(trend, trend))
    why.append(source.replace("_", " ") + (f" at {confidence:.0%} confidence" if confidence is not None else ""))
    if source in ("humid_haze", "regional_haze"):
        why.append("no local source to act on")
    return {"level": plan["priority"].capitalize(), "reason": ", ".join(why)}


def _send_to(plan: dict) -> list[dict]:
    """Everyone this action is meant for: the billboard, then each team with its tasks."""
    targets = []
    if plan.get("billboard"):
        targets.append({"target": "Digital billboard", "message": plan["billboard"]["message"]})
    tasks: dict[str, list] = {}
    for step in plan.get("steps") or []:
        tasks.setdefault(step["responder"], []).append(step["task"])
    return targets + [{"target": team, "message": " ".join(t)} for team, t in tasks.items()]


def build_payload(*, event: str, node, reading: dict, plan: dict, source: str,
                  confidence: Optional[float], aqi, aqi_category: Optional[str],
                  measured_at: Optional[datetime] = None, trend: Optional[str] = None,
                  simulated: Optional[bool] = None) -> dict:
    """The JSON sent to a class's endpoint: where, when, which source, how
    intense, and what is asked of whom. Everything comes from the reading that
    triggered it; radius_m is a fixed area around the node, not a measured plume."""
    lat, lon = getattr(node, "location_lat", None), getattr(node, "location_lon", None)
    local_date, local_time = _local_parts(measured_at)
    return {
        "source": "SourceSense",
        "event": event,                      # "action_dispatched" | "action_stood_down" | "test"
        "sent_at": datetime.now(timezone.utc).isoformat(),
        "pollution_class": source,
        "classifier_confidence": confidence,
        "aqi": aqi,
        "aqi_category": aqi_category,
        "node": {
            "id": getattr(node, "id", None),
            "name": getattr(node, "name", None),
            "zone": getattr(node, "zone", None),
            "lat": lat,
            "lon": lon,
            "simulated": simulated,
        },
        "where": {
            "lat": lat, "lon": lon, "radius_m": ACTION_RADIUS_M,
            "radius_basis": "fixed area around the node, not a measured spread",
        },
        "when": {
            "utc": iso_utc(measured_at),
            "local": f"{local_date} {local_time}" if local_date else None,
            "timezone": settings.local_timezone or "Asia/Dhaka",
        },
        "intensity": {
            "aqi": aqi, "level": aqi_category,
            "pm2_5_ug_m3": _round1(reading.get("pm2_5")), "pm10_ug_m3": _round1(reading.get("pm10")),
            "trend": trend, "forecast_aqi_30m": reading.get("forecast_aqi_30m"),
        },
        "suggested_intensity": _suggested_intensity(plan, source, confidence, aqi, aqi_category, trend),
        "send_to": _send_to(plan),
        "billboard": plan.get("billboard"),
        "reading": reading,
        "action": {
            "code": plan.get("action"),
            "title": plan.get("title"),
            "priority": plan.get("priority"),
            "review_in_min": plan.get("duration_min"),
            "teams": list(dict.fromkeys(s["responder"] for s in plan.get("steps") or [])),
            "steps": plan.get("steps") or [],
            "public_advisory": plan.get("public_advisory"),
            "reason": plan.get("reason"),
        },
    }


async def deliver(url: str, payload: dict, source: str) -> dict:
    """POST the payload once. Returns and records the outcome."""
    result = {"at": datetime.now(timezone.utc).isoformat(), "event": payload.get("event"), "url": mask_url(url)}
    try:
        async with httpx.AsyncClient(timeout=TIMEOUT_S, follow_redirects=False) as client:
            r = await client.post(url, json=payload, headers={"User-Agent": "SourceSense-webhook/1.0"})
        result.update({"ok": 200 <= r.status_code < 300, "status_code": r.status_code})
    except httpx.HTTPError as exc:
        result.update({"ok": False, "status_code": None, "error": type(exc).__name__})
    last_delivery[source] = result
    logger.info("Webhook %s for %s -> %s", payload.get("event"), source, result.get("status_code") or result.get("error"))
    return result


async def schedule(db, source: str, payload: dict, dispatch_entry: Optional[dict] = None) -> bool:
    """Send in the background if this class has an enabled webhook. True if queued."""
    if source == "mixed_industrial":
        source = "industrial_emissions"
    hooks = await load_webhooks(db)
    cfg = hooks.get(source) or {}
    url = cfg.get("url")
    if not cfg.get("enabled") or not url or not valid_url(url):
        return False

    async def _run():
        res = await deliver(url, payload, source)
        if dispatch_entry is not None:
            dispatch_entry["delivery"] = f"webhook {res.get('status_code') or res.get('error')}"

    task = asyncio.create_task(_run())
    _tasks.add(task)
    task.add_done_callback(_tasks.discard)
    if dispatch_entry is not None:
        dispatch_entry["delivery"] = "webhook_queued"
    return True
