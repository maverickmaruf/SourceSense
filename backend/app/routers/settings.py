"""SourceSense – Settings page API.

* Device key protection: a switch (on/off) and per-node keys kept in the
  database, so it can be changed from the dashboard without redeploying.
  Keys from the DEVICE_KEYS environment variable still count.
* Default action plans: the thresholds the cloud playbook uses and a preview of
  the plan it would send for each pollution source in a chosen situation. The
  preview runs the real playbook code, so what you see is what gets dispatched.
"""
import secrets
from typing import Optional

from fastapi import APIRouter, Depends, HTTPException, Query
from pydantic import BaseModel, Field
from sqlalchemy import select
from sqlalchemy.ext.asyncio import AsyncSession

from app.config import settings
from app.database import get_db
from app.models.app_setting import AppSetting
from app.security import (
    PROTECTION_KEY, STORED_KEYS_KEY, load_device_auth, merged_keys, parse_device_keys,
    protection_active, require_admin,
)
from app.services.ai import actions as A
from app.services import webhooks as W

router = APIRouter(prefix="/api/v1/settings", tags=["settings"])


async def _put(db: AsyncSession, key: str, value) -> None:
    row = (await db.execute(select(AppSetting).where(AppSetting.key == key))).scalar_one_or_none()
    if row is None:
        db.add(AppSetting(key=key, value=value))
    else:
        row.value = value
    await db.commit()


def _hint(key: str) -> str:
    return f"…{key[-4:]}" if len(key) >= 4 else "…"


async def _device_auth_view(db: AsyncSession) -> dict:
    protection, stored = await load_device_auth(db)
    keys = merged_keys(stored)
    env_keys = parse_device_keys(settings.device_keys)
    return {
        "enabled": protection_active(protection, keys),
        "source": "settings" if protection is not None else "default",
        "stored_keys": [{"node_id": n, "hint": _hint(k)} for n, k in sorted(stored.items(), key=lambda kv: kv[0])],
        "env_key_nodes": sorted(env_keys.keys()),
        "has_any_key": bool(keys),
        "admin_auth": "key" if settings.admin_api_key else "localhost-only",
    }


@router.get("/device-auth")
async def get_device_auth(db: AsyncSession = Depends(get_db)):
    """Current upload protection. Keys are never returned, only their last 4 characters."""
    return await _device_auth_view(db)


class ProtectionIn(BaseModel):
    enabled: bool


@router.put("/device-auth", dependencies=[Depends(require_admin)])
async def set_device_auth(body: ProtectionIn, db: AsyncSession = Depends(get_db)):
    """Turn device key protection on or off. Off: any device can upload without a key."""
    if body.enabled:
        _, stored = await load_device_auth(db)
        if not merged_keys(stored):
            raise HTTPException(400, "Add a device key first, otherwise every device would be locked out.")
    await _put(db, PROTECTION_KEY, {"enabled": body.enabled})
    return await _device_auth_view(db)


class KeyIn(BaseModel):
    node_id: str = Field(min_length=1, max_length=16, description='Node id, or "*" for every node')
    key: Optional[str] = Field(default=None, min_length=8, max_length=128)


@router.post("/device-auth/keys", dependencies=[Depends(require_admin)])
async def add_device_key(body: KeyIn, db: AsyncSession = Depends(get_db)):
    """Save a key for a node (a random one if none is given). The full key is returned once."""
    node = body.node_id.strip()
    if node != "*" and not node.isdigit():
        raise HTTPException(422, 'node_id must be a number or "*".')
    key = body.key or secrets.token_hex(16)
    _, stored = await load_device_auth(db)
    stored = {**stored, node: key}
    await _put(db, STORED_KEYS_KEY, stored)
    return {"node_id": node, "key": key, "device_auth": await _device_auth_view(db)}


@router.delete("/device-auth/keys/{node_id}", dependencies=[Depends(require_admin)])
async def delete_device_key(node_id: str, db: AsyncSession = Depends(get_db)):
    protection, stored = await load_device_auth(db)
    if node_id not in stored:
        raise HTTPException(404, "No stored key for that node.")
    stored = {k: v for k, v in stored.items() if k != node_id}
    await _put(db, STORED_KEYS_KEY, stored)
    # Never leave protection on with no key at all: that would lock every device out.
    if protection and not merged_keys(stored):
        await _put(db, PROTECTION_KEY, {"enabled": False})
    return await _device_auth_view(db)


# ── Default action plans ──────────────────────────────────────────────────────
SOURCES = [
    ("construction_dust", "Construction dust"),
    ("vehicle_combustion", "Vehicle combustion"),
    ("waste_burning", "Waste burning"),
    ("industrial_emissions", "Industrial emissions"),
    ("humid_haze", "Humid haze"),
    ("regional_haze", "Regional haze"),
    ("clean", "Clean air"),
    ("unknown", "Identifying source (no clear match yet)"),
]

# A representative AQI inside each CPCB band, for the preview.
BAND_AQI = [40, 80, 150, 250, 350, 450]
WINDOW_HOUR = {"daytime": 13, "rush_hour": 18, "night": 23}


@router.get("/playbook")
async def get_playbook():
    """The thresholds and rules the cloud uses to pick an action."""
    lower = 0
    bands = []
    for upper, name in A.SEVERITY_BANDS:
        bands.append({"name": name, "from": lower, "to": upper if upper < 10_000 else None})
        lower = upper + 1
    return {
        "timezone": settings_tz(),
        "action_min_aqi": A.ACTION_MIN_AQI,
        "spray_max_rh": A.SPRAY_MAX_RH,
        "review_minutes": A.PRIORITY_REVIEW_MIN,
        "severity_bands": bands,
        "time_windows": [
            {"id": "rush_hour", "label": "Rush hour", "hours": "07:00–10:00 and 17:00–20:00"},
            {"id": "night", "label": "Night", "hours": "22:00–06:00"},
            {"id": "daytime", "label": "Daytime", "hours": "all other hours"},
        ],
        "priority_rule": "Priority follows the AQI band (Moderate = medium, Poor = high, Very Poor and above = critical) and moves up one step when the 30-minute trend is rising.",
        "sources": [
            {"label": lab, "name": name,
             "action": ("HEALTH_ADVISORY" if lab in A.HEALTH_CLASSES else A.PLAYBOOK[lab][0]) if (lab in A.PLAYBOOK or lab in A.HEALTH_CLASSES) else "NONE"}
            for lab, name in SOURCES
        ],
    }


def settings_tz() -> str:
    return getattr(settings, "local_timezone", None) or "Asia/Dhaka"


@router.get("/playbook/preview")
async def preview_playbook(
    severity_level: int = Query(3, ge=0, le=5),
    trend: str = Query("stable", pattern="^(rising|stable|falling)$"),
    time_window: str = Query("daytime", pattern="^(daytime|rush_hour|night)$"),
    humidity: float = Query(60.0, ge=0, le=100),
):
    """The plan the cloud would send for each source in this situation."""
    aqi = BAND_AQI[severity_level]
    level, name = A.severity_for_aqi(aqi)
    sit = A.Situation(
        aqi=aqi, severity_level=level, severity=name, trend=trend,
        pm10_now=None, pm10_forecast_30m=None,
        local_hour=WINDOW_HOUR[time_window], time_window=time_window, humidity=humidity,
    )
    plans = []
    for lab, src_name in SOURCES:
        p = A.build_action_plan(lab, sit, 80.0)
        if p["action"] == A.ACTION_NONE and sit.aqi >= A.ACTION_MIN_AQI:
            p["reason"] = {
                "clean": "Classifier says clean air, so nothing is sent.",
                "unknown": "Still identifying the source (no clear match yet). An operator reviews before any action.",
            }.get(lab, p.get("reason"))
        plans.append({
            "label": lab, "name": src_name, "action": p["action"], "title": p["title"],
            "priority": p.get("priority"), "review_min": p.get("duration_min"),
            "steps": p.get("steps") or [], "public_advisory": p.get("public_advisory"),
            "reason": p.get("reason"),
        })
    return {"situation": {"aqi": aqi, "severity": name, "trend": trend, "time_window": time_window, "humidity": humidity},
            "plans": plans}


# ── Per-class action webhooks ─────────────────────────────────────────────────
# Where the cloud sends the warning and its data when it dispatches (or stands
# down) an action for a pollution class. URLs can hold tokens, so the API only
# ever returns a masked form.
def _webhooks_view(hooks: dict) -> dict:
    names = dict(SOURCES)
    rows = []
    for lab, action in W.WEBHOOK_CLASSES.items():
        cfg = hooks.get(lab) or {}
        rows.append({
            "label": lab,
            "name": names.get(lab, lab),
            "action": action,
            "title": A.ACTION_TITLES.get(action),
            "enabled": bool(cfg.get("enabled")) and bool(cfg.get("url")),
            "has_url": bool(cfg.get("url")),
            "url_masked": W.mask_url(cfg.get("url")),
            "last_delivery": W.last_delivery.get(lab),
        })
    return {"classes": rows, "timeout_s": W.TIMEOUT_S}


@router.get("/webhooks")
async def get_webhooks(db: AsyncSession = Depends(get_db)):
    """Webhook per pollution class (URLs masked)."""
    return _webhooks_view(await W.load_webhooks(db))


class WebhookIn(BaseModel):
    enabled: bool
    url: Optional[str] = Field(default=None, max_length=500, description="Leave out to keep the saved URL; empty string removes it")


@router.put("/webhooks/{label}", dependencies=[Depends(require_admin)])
async def set_webhook(label: str, body: WebhookIn, db: AsyncSession = Depends(get_db)):
    if label not in W.WEBHOOK_CLASSES:
        raise HTTPException(404, "No cloud action for that class.")
    hooks = await W.load_webhooks(db)
    cfg = dict(hooks.get(label) or {})
    if body.url is not None:
        url = body.url.strip()
        if url and not W.valid_url(url):
            raise HTTPException(422, "Use a full http:// or https:// URL.")
        cfg["url"] = url or None
    if body.enabled and not cfg.get("url"):
        raise HTTPException(400, "Add a URL before turning this webhook on.")
    cfg["enabled"] = body.enabled
    await _put(db, W.WEBHOOKS_KEY, {**hooks, label: cfg})
    return _webhooks_view({**hooks, label: cfg})


@router.post("/webhooks/{label}/test", dependencies=[Depends(require_admin)])
async def test_webhook(label: str, db: AsyncSession = Depends(get_db)):
    """Send one sample warning (marked "test") to the saved URL and report the answer."""
    if label not in W.WEBHOOK_CLASSES:
        raise HTTPException(404, "No cloud action for that class.")
    cfg = (await W.load_webhooks(db)).get(label) or {}
    if not cfg.get("url"):
        raise HTTPException(400, "No URL saved for this class.")
    level, name = A.severity_for_aqi(250)
    sit = A.Situation(aqi=250, severity_level=level, severity=name, trend="rising", pm10_now=None,
                      pm10_forecast_30m=None, local_hour=18, time_window="rush_hour", humidity=60.0)
    plan = A.build_action_plan(label, sit, 80.0)

    class _Sample:  # stand-in node for the sample message
        id, name, zone, location_lat, location_lon = None, "Test message from the Settings page", None, None, None

    payload = W.build_payload(event="test", node=_Sample(), reading={"note": "sample values, not a measurement"},
                              plan=plan, source=label, confidence=None, aqi=250, aqi_category=name)
    return await W.deliver(cfg["url"], payload, label)
