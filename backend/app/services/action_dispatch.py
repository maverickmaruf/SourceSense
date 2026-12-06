"""
SourceSense – Action dispatch log.

Records every cloud-dispatched action plan in the in-process dispatch log
served at GET /api/v1/external/logs. This is the integration point where a
real city system (traffic control, sanitation, fire service, regulator) would
be called. A class with a webhook configured on the Settings page is also
POSTed to that endpoint (see app/services/webhooks.py); otherwise the entry
says "logged_only".
"""
import logging
from datetime import datetime, timezone

from app.routers.external_apis import record_dispatch

logger = logging.getLogger(__name__)

# Action code -> dispatch channel (keys of the external dispatch log)
ACTION_CHANNEL = {
    "SPRAY": "water_cannon",
    "TRAFFIC_ADVISORY": "traffic_control",
    "FIRE_DISPATCH": "fire_control",
    "INDUSTRY_INSPECTION": "industry_control",
    "HEALTH_ADVISORY": "public_health",
}


def dispatch_action(node_id: int, zone: str, dispatch: str, plan: dict, source: str, aqi, reason: str) -> dict:
    """Log a dispatch ("ON") or a stand-down ("OFF") for the plan's channel."""
    channel = ACTION_CHANNEL.get(plan.get("action"), "public_health")
    entry = {
        "node_id": node_id,
        "zone": zone,
        "action": dispatch,
        "action_type": plan.get("action"),
        "title": plan.get("title"),
        "priority": plan.get("priority"),
        "pollution_source": source,
        "aqi": aqi,
        "reason": reason,
        "steps": plan.get("steps") or [],
        "public_advisory": plan.get("public_advisory"),
        "mitigation_systems": sorted({s["responder"] for s in plan.get("steps") or []}),
        "delivery": "logged_only",
        "dispatched_at": datetime.now(timezone.utc).isoformat(),
    }
    stored = record_dispatch(channel, entry)
    logger.info("Action %s %s for node %s (%s)", dispatch, plan.get("action"), node_id, channel)
    return stored
