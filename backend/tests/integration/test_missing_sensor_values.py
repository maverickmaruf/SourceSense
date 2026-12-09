"""Firmware sends null for a sensor with no valid value; the cloud stores no_data, never a made-up number."""
from datetime import datetime, timezone

import pytest_asyncio
from httpx import ASGITransport, AsyncClient
from sqlalchemy.ext.asyncio import async_sessionmaker, create_async_engine
from sqlalchemy.pool import StaticPool

from app.config import settings
from app.database import Base, get_db
from app.main import app
from app.models.node import Node


@pytest_asyncio.fixture
async def client(monkeypatch):
    monkeypatch.setattr(settings, "device_keys", None)
    monkeypatch.setattr(settings, "admin_api_key", None)  # localhost client = admin
    engine = create_async_engine("sqlite+aiosqlite://", connect_args={"check_same_thread": False}, poolclass=StaticPool)
    async with engine.begin() as conn:
        await conn.run_sync(Base.metadata.create_all)
    Session = async_sessionmaker(engine, expire_on_commit=False)
    async with Session() as s:
        s.add(Node(id=30, name="00 - AI Edge Test Node", location_lat=0, location_lon=0, zone="Field",
                   pm10_threshold=100.0, calib_a=0.33, calib_b=0.17, is_active=True))
        await s.commit()

    async def _get_db():
        async with Session() as s:
            yield s

    app.dependency_overrides[get_db] = _get_db
    async with AsyncClient(transport=ASGITransport(app=app, client=("127.0.0.1", 1)), base_url="http://test") as c:
        yield c
    app.dependency_overrides.clear()
    await engine.dispose()



def pkt(second, **over):
    p = {"node_id": 30, "Timestamp": f"2026-12-06T14:20:{second:02d}Z",
         "Temperature_C": 28.4, "Humidity_Percent": 61.2, "PM1.0": 18.0, "PM2.5": 34.0, "PM10": 52.0,
         # Node 30's own gas readings (2026-12-09 room tests): MQ-7 dead, MQ-2/MQ-135 low.
         "MQ2": 62.5, "MQ7": 0.0, "MQ135": 7.0}
    p.update(over)
    return p


async def test_old_firmware_payload_still_accepted(client):
    p = pkt(0, battery_level=95.0, is_solar_charging=True)
    r = await client.post("/api/v1/readings", json=p)
    assert r.status_code == 201 and r.json()["aqi"] is not None


async def test_null_pm_means_no_aqi_and_no_classification(client):
    r = await client.post("/api/v1/readings", json=pkt(5, **{"PM1.0": None, "PM2.5": None, "PM10": None}))
    assert r.status_code == 201
    j = r.json()
    assert j["aqi"] is None
    assert j["classifier_label"] == "unknown" and j["classifier_confidence"] == 0.0
    assert j["quality_flags"]["pm"] == "no_data"
    assert j["relay_state"] is False
    row = (await client.get("/api/v1/readings", params={"node_id": 30, "limit": 1})).json()
    row = row[0] if isinstance(row, list) else row["items"][0]
    assert row["pm2_5_raw"] is None and row["pm10_raw"] is None


async def test_null_humidity_uses_last_valid_and_is_flagged(client):
    await client.post("/api/v1/readings", json=pkt(10))
    r = await client.post("/api/v1/readings", json=pkt(15, Temperature_C=None, Humidity_Percent=None))
    j = r.json()
    assert r.status_code == 201
    assert j["quality_flags"]["humidity"] == "no_data" and j["quality_flags"]["temperature"] == "no_data"
    assert j["aqi"] is not None and j["classifier_confidence"] > 0  # model ran with the last valid RH


async def test_null_humidity_without_history_uses_model_without_humidity(client):
    """A dead DHT22 must not block classification: node 30's own model does
    not use humidity (other nodes get the reference model's no-humidity twin);
    no humidity value is invented."""
    from app.routers import readings as readings_router
    readings_router._node_context.pop(30, None)  # fresh node: no earlier humidity
    r = await client.post("/api/v1/readings", json=pkt(20, Humidity_Percent=None))
    j = r.json()
    assert r.status_code == 201
    assert j["classifier_confidence"] > 0
    assert j["aqi"] is not None


async def test_null_packet_retransmit_is_deduplicated(client):
    p = pkt(25, **{"PM1.0": None, "PM2.5": None, "PM10": None, "Temperature_C": None, "Humidity_Percent": None})
    assert (await client.post("/api/v1/readings", json=p)).json()["status"] == "ok"
    assert (await client.post("/api/v1/readings", json=p)).json()["status"] == "duplicate"
