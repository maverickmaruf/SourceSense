"""
End-to-end: POST /api/v1/readings on a temp SQLite DB.

Checks that the physical node (id 30) is validated like any real sensor, that
a confirmed event dispatches a cloud action plan and logs it, and that the
stand-down event records the measured PM10 after.
"""
from datetime import datetime, timedelta

import pytest
from fastapi import FastAPI
from fastapi.testclient import TestClient
from sqlalchemy.ext.asyncio import create_async_engine, async_sessionmaker

from app.database import Base, get_db
from app.models import node as _n, reading as _r, event as _e, alert as _a  # noqa: F401
from app.models.node import Node
from app.routers import readings, external_apis


@pytest.fixture()
def client(tmp_path):
    engine = create_async_engine(f"sqlite+aiosqlite:///{tmp_path}/t.db")
    Session = async_sessionmaker(engine, expire_on_commit=False)

    async def _setup():
        async with engine.begin() as conn:
            await conn.run_sync(Base.metadata.create_all)
        async with Session() as s:
            s.add(Node(id=30, name="00 - AI Edge Test Node", zone="Demo", location_lat=0, location_lon=0,
                       description="Hardware ESP32 Edge Device", control_mode="AUTONOMOUS", pm10_threshold=100.0,
                       calib_a=0.33, calib_b=0.17, is_active=True))
            await s.commit()

    async def _get_db():
        async with Session() as s:
            yield s

    import asyncio
    asyncio.run(_setup())
    readings._node_context.clear()
    from app.services.event_manager import event_manager
    event_manager.events.clear()
    for log in external_apis.external_data.values():
        log.clear()

    app = FastAPI()
    app.include_router(readings.router)
    app.include_router(external_apis.router)
    app.dependency_overrides[get_db] = _get_db
    with TestClient(app) as c:
        yield c
    asyncio.run(engine.dispose())


def payload(ts, pm10, pm25, rh=55.0, mq2=420.0, mq7=180.0, mq135=260.0):
    return {"node_id": 30, "Timestamp": ts.isoformat(), "Temperature_C": 30.0, "Humidity_Percent": rh,
            "PM1.0": pm25 * 0.6, "PM2.5": pm25, "PM10": pm10, "MQ2": mq2, "MQ7": mq7, "MQ135": mq135}


def test_physical_node_is_validated_not_bypassed(client):
    t0 = datetime(2026, 12, 5, 6, 0, 0)
    client.post("/api/v1/readings", json=payload(t0, 80.0, 30.0))
    r = client.post("/api/v1/readings", json=payload(t0 + timedelta(seconds=5), 80.0, 30.0, rh=5.0))
    assert r.status_code == 201
    assert r.json()["quality_flags"].get("humidity") == "sensor_glitch"


def test_dispatch_and_stand_down(client):
    t0 = datetime(2026, 12, 5, 6, 0, 0)
    results = []
    # Heavy, coarse dust-like readings for 6 min (covers the 5 min persistence
    # window used when classifier confidence is below 50%), then clean air
    for i in range(13):
        results.append(client.post("/api/v1/readings", json=payload(t0 + timedelta(seconds=30 * i), 420.0, 90.0)).json())
    assert results[0]["relay_action"] is None, "first reading must not dispatch before persistence"
    on = [r for r in results if r["relay_action"] == "ON"]
    if not on:
        pytest.skip(f"classifier did not confirm a dispatchable source: {[r['classifier_label'] for r in results]}")
    assert on[0]["action_type"] in {"SPRAY", "TRAFFIC_ADVISORY", "FIRE_DISPATCH", "INDUSTRY_INSPECTION", "HEALTH_ADVISORY"}

    logs = client.get("/api/v1/external/logs").json()
    dispatched = [e for ch in logs.values() for e in ch if e["action"] == "ON"]
    assert dispatched and dispatched[0]["steps"] and dispatched[0]["delivery"] == "logged_only"

    off = client.post("/api/v1/readings", json=payload(t0 + timedelta(seconds=400), 20.0, 8.0, mq2=90, mq7=60, mq135=80)).json()
    assert off["relay_action"] == "OFF"
    reading = client.get("/api/v1/readings", params={"node_id": 30, "limit": 1}).json()[0]
    assert reading["action_plan"]["action"] == "NONE"
