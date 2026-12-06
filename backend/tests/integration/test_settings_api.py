"""Settings page: device key protection switch, stored keys, default action plans."""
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


_n = 0


def packet():
    global _n
    _n += 1
    return {"node_id": 30, "Timestamp": datetime.now(timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ"),
            "Temperature_C": 29.0, "Humidity_Percent": 55.0, "PM1.0": 5.0, "PM2.5": 8.0 + _n, "PM10": 12.0,
            "MQ2": 90.0, "MQ7": 70.0, "MQ135": 80.0}


async def test_protection_off_accepts_old_firmware_without_key(client, monkeypatch):
    # Keys exist in the environment, but the switch is off: a keyless device still uploads.
    monkeypatch.setattr(settings, "device_keys", "30:env-secret")
    assert (await client.post("/api/v1/readings", json=packet())).status_code == 401  # default: on when keys exist
    r = await client.put("/api/v1/settings/device-auth", json={"enabled": False})
    assert r.status_code == 200 and r.json()["enabled"] is False and r.json()["source"] == "settings"
    assert (await client.post("/api/v1/readings", json=packet())).status_code == 201
    assert (await client.get("/health")).json()["device_auth"] == "off"


async def test_stored_key_and_switch_on(client):
    # Cannot switch on with no key at all.
    assert (await client.put("/api/v1/settings/device-auth", json={"enabled": True})).status_code == 400
    r = await client.post("/api/v1/settings/device-auth/keys", json={"node_id": "30"})
    key = r.json()["key"]
    assert len(key) == 32
    view = (await client.get("/api/v1/settings/device-auth")).json()
    assert view["stored_keys"] == [{"node_id": "30", "hint": "…" + key[-4:]}]
    assert key not in str(view)  # never returned again
    assert (await client.put("/api/v1/settings/device-auth", json={"enabled": True})).json()["enabled"] is True
    assert (await client.post("/api/v1/readings", json=packet())).status_code == 401
    ok = await client.post("/api/v1/readings", json=packet(), headers={"X-Device-Key": key})
    assert ok.status_code == 201
    # Deleting the last key switches protection off instead of locking every device out.
    r = await client.delete("/api/v1/settings/device-auth/keys/30")
    assert r.json()["enabled"] is False
    assert (await client.post("/api/v1/readings", json=packet())).status_code == 201


async def test_settings_changes_need_admin_from_remote(client):
    remote = AsyncClient(transport=ASGITransport(app=app, client=("203.0.113.7", 1)), base_url="http://test")
    async with remote as c:
        assert (await c.put("/api/v1/settings/device-auth", json={"enabled": False})).status_code == 403
        assert (await c.get("/api/v1/settings/device-auth")).status_code == 200


async def test_playbook_preview_runs_real_rules(client):
    pb = (await client.get("/api/v1/settings/playbook")).json()
    assert pb["action_min_aqi"] == 101 and pb["timezone"]
    r = (await client.get("/api/v1/settings/playbook/preview",
                          params={"severity_level": 4, "trend": "rising", "time_window": "rush_hour", "humidity": 90})).json()
    plans = {p["label"]: p for p in r["plans"]}
    assert plans["vehicle_combustion"]["title"] == "Traffic emission response"
    assert plans["vehicle_combustion"]["priority"] == "CRITICAL"
    # Humid air: the dust plan must not order water spraying.
    assert "Do not water-spray" in plans["construction_dust"]["steps"][0]["task"]
    assert plans["clean"]["action"] == "NONE"
    low = (await client.get("/api/v1/settings/playbook/preview", params={"severity_level": 1})).json()
    assert all(p["action"] == "NONE" for p in low["plans"])
