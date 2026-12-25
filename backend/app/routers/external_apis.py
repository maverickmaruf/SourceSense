"""
SourceSense – External dispatch log.

Cloud-dispatched action plans are recorded here per channel. Entries are
marked ``delivery: logged_only`` because no real city API is connected yet.
External systems may also POST to /api/v1/external/{channel}.
"""
from datetime import datetime, timezone

from fastapi import APIRouter

router = APIRouter(prefix="/api/v1/external", tags=["external_apis"])

MAX_ENTRIES = 50

external_data: dict[str, list] = {
    "water_cannon": [],
    "traffic_control": [],
    "fire_control": [],
    "industry_control": [],
    "public_health": [],
}


def record_dispatch(channel: str, payload: dict) -> dict:
    """Store a dispatch entry; returns the stored dict (callers may update it,
    e.g. with the webhook delivery result)."""
    payload = {**payload, "received_at": datetime.now(timezone.utc).isoformat()}
    log = external_data.setdefault(channel, [])
    log.insert(0, payload)
    del log[MAX_ENTRIES:]
    return payload


# The last action data sent per node, for the dashboard: {node_id: {...}}.
# In memory, like the log above: empty after a restart.
latest_action: dict[int, dict] = {}


def remember_action(node_id: int, payload: dict, entry: dict) -> None:
    """Keep the data of an action, or mark the kept one as ended."""
    if payload["event"] == "action_dispatched":
        latest_action[node_id] = {"payload": payload, "entry": entry, "ended_at": None}
    elif node_id in latest_action:
        latest_action[node_id]["ended_at"] = payload["when"]["utc"]


@router.get("/latest/{node_id}")
async def get_latest_action(node_id: int):
    """What was sent the last time an action ran for this node, and where it went."""
    kept = latest_action.get(node_id)
    if kept is None:
        return {"payload": None, "delivery": None, "ended_at": None}
    return {"payload": kept["payload"], "delivery": kept["entry"].get("delivery"), "ended_at": kept["ended_at"]}


@router.get("/logs")
async def get_external_logs():
    return external_data


@router.post("/{system_name}")
async def receive_external_data(system_name: str, payload: dict):
    if system_name in external_data:
        record_dispatch(system_name, payload)
        return {"status": "received"}
    return {"status": "ignored", "detail": f"Unknown channel '{system_name}'"}
