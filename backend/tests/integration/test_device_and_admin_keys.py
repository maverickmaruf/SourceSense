"""API tests: device keys on sensor uploads, admin key on node changes."""
from datetime import datetime, timezone

import pytest_asyncio
from httpx import ASGITransport, AsyncClient
from sqlalchemy.ext.asyncio import async_sessionmaker, create_async_engine
from sqlalchemy.pool import StaticPool

from app.config import settings
from app.database import Base, get_db
from app.main import app
from app.models.node import Node
from app.security import SIMULATOR_KEY_ENV, parse_device_keys


async def _make_client(client_host: str):
    engine = create_async_engine(
        "sqlite+aiosqlite://", connect_args={"check_same_thread": False}, poolclass=StaticPool
    )
    async with engine.begin() as conn:
        await conn.run_sync(Base.metadata.create_all)
    Session = async_sessionmaker(engine, expire_on_commit=False)
    async with Session() as s:
        s.add(Node(id=30, name="00 - AI Edge Test Node", location_lat=0, location_lon=0,
                   zone="Field", pm10_threshold=100.0, calib_a=0.33, calib_b=0.17, is_active=True))
        await s.commit()

    async def _get_db():
        async with Session() as s:
            yield s

    app.dependency_overrides[get_db] = _get_db
    client = AsyncClient(transport=ASGITransport(app=app, client=(client_host, 1234)), base_url="http://test")
    return client, engine


@pytest_asyncio.fixture
async def local_client():
    client, engine = await _make_client("127.0.0.1")
    async with client as c:
        yield c
    app.dependency_overrides.clear()
    await engine.dispose()


@pytest_asyncio.fixture
async def remote_client():
    client, engine = await _make_client("203.0.113.7")
    async with client as c:
        yield c
    app.dependency_overrides.clear()
    await engine.dispose()


def _payload(node_id=30):
    return {
        "node_id": node_id,
        "Timestamp": datetime.now(timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ"),
        "Temperature_C": 29.0, "Humidity_Percent": 55.0,
        "PM1.0": 5.0, "PM2.5": 8.0, "PM10": 12.0,
        "MQ2": 90.0, "MQ7": 70.0, "MQ135": 80.0,
    }


def test_parse_device_keys():
    keys = parse_device_keys(" 30:abc , 31:def,*:all, bad, :x, 32: ")
    assert keys == {"30": {"abc"}, "31": {"def"}, "*": {"all"}}


async def test_upload_without_configured_keys_is_accepted(local_client, monkeypatch):
    monkeypatch.setattr(settings, "device_keys", None)
    r = await local_client.post("/api/v1/readings", json=_payload())
    assert r.status_code == 201, r.text
    assert 0 <= r.json()["sensor_trust_score"] <= 100


async def test_upload_needs_matching_key_when_configured(local_client, monkeypatch):
    monkeypatch.setattr(settings, "device_keys", "30:node30-secret")
    r = await local_client.post("/api/v1/readings", json=_payload())
    assert r.status_code == 401
    r = await local_client.post("/api/v1/readings", json=_payload(), headers={"X-Device-Key": "wrong"})
    assert r.status_code == 403
    r = await local_client.post("/api/v1/readings", json=_payload(), headers={"X-Device-Key": "node30-secret"})
    assert r.status_code == 201, r.text


async def test_key_is_bound_to_its_node(local_client, monkeypatch):
    monkeypatch.setattr(settings, "device_keys", "30:node30-secret")
    r = await local_client.post("/api/v1/readings", json=_payload(node_id=99),
                                headers={"X-Device-Key": "node30-secret"})
    assert r.status_code == 403


async def test_wildcard_and_simulator_keys(local_client, monkeypatch):
    monkeypatch.setattr(settings, "device_keys", "30:node30-secret,*:fleet-secret")
    monkeypatch.setenv(SIMULATOR_KEY_ENV, "sim-secret")
    r = await local_client.post("/api/v1/readings", json=_payload(), headers={"X-Device-Key": "fleet-secret"})
    assert r.status_code == 201, r.text
    r = await local_client.post("/api/v1/readings", json=_payload(), headers={"X-Device-Key": "sim-secret"})
    assert r.status_code == 201, r.text


async def test_health_reports_auth_state(local_client, monkeypatch):
    monkeypatch.setattr(settings, "device_keys", "30:k")
    r = await local_client.get("/health")
    assert r.json()["device_auth"] == "on"


async def test_node_changes_need_admin_from_remote(remote_client, monkeypatch):
    monkeypatch.setattr(settings, "admin_api_key", None)
    r = await remote_client.delete("/api/v1/nodes/30")
    assert r.status_code == 403
    r = await remote_client.patch("/api/v1/nodes/30", json={"name": "hijacked"})
    assert r.status_code == 403

    monkeypatch.setattr(settings, "admin_api_key", "admin-secret")
    r = await remote_client.patch("/api/v1/nodes/30", json={"name": "Renamed"},
                                  headers={"X-Admin-Key": "admin-secret"})
    assert r.status_code == 200, r.text
    # Reading the node list stays public
    r = await remote_client.get("/api/v1/nodes")
    assert r.status_code == 200


async def test_node_changes_allowed_from_localhost_without_key(local_client, monkeypatch):
    monkeypatch.setattr(settings, "admin_api_key", None)
    r = await local_client.patch("/api/v1/nodes/30", json={"name": "Local rename"})
    assert r.status_code == 200, r.text
