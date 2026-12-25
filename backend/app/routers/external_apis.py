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


@router.get("/logs")
async def get_external_logs():
    return external_data


@router.post("/{system_name}")
async def receive_external_data(system_name: str, payload: dict):
    if system_name in external_data:
        record_dispatch(system_name, payload)
        return {"status": "received"}
    return {"status": "ignored", "detail": f"Unknown channel '{system_name}'"}
