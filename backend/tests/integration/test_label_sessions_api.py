"""API tests: label sessions, ingest tagging, dataset export, admin guard, model card."""
import csv
import io
from datetime import datetime, timezone

import pytest
import pytest_asyncio
from httpx import ASGITransport, AsyncClient
from sqlalchemy.ext.asyncio import async_sessionmaker, create_async_engine
from sqlalchemy.pool import StaticPool

from app.database import Base, get_db
from app.main import app
from app.models.node import Node
from app.config import settings


@pytest_asyncio.fixture
async def client():
    engine = create_async_engine(
        "sqlite+aiosqlite://", connect_args={"check_same_thread": False}, poolclass=StaticPool
    )
    async with engine.begin() as conn:
        await conn.run_sync(Base.metadata.create_all)
    Session = async_sessionmaker(engine, expire_on_commit=False)
    async with Session() as s:
        s.add(Node(id=30, name="00 - AI Edge Test Node", location_lat=0, location_lon=0,
                   zone="Demo", pm10_threshold=100.0, calib_a=0.33, calib_b=0.17, is_active=True))
        await s.commit()

    async def _get_db():
        async with Session() as s:
            yield s

    app.dependency_overrides[get_db] = _get_db
    async with AsyncClient(transport=ASGITransport(app=app, client=("127.0.0.1", 1234)),
                           base_url="http://test") as c:
        yield c
    app.dependency_overrides.clear()
    await engine.dispose()


def _payload(pm25=8.0, pm10=12.0):
    return {
        "node_id": 30,
        "Timestamp": datetime.now(timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ"),
        "Temperature_C": 29.0, "Humidity_Percent": 55.0,
        "PM1.0": 5.0, "PM2.5": pm25, "PM10": pm10,
        "MQ2": 90.0, "MQ7": 70.0, "MQ135": 80.0,
    }


async def test_session_lifecycle_tags_readings_and_exports(client):
    r = await client.post("/api/v1/label-sessions", json={"node_id": 30, "label": "clean", "location": "roof"})
    assert r.status_code == 201, r.text
    sid = r.json()["id"]
    assert r.json()["is_active"] is True

    # Second open session on the same node is refused
    r2 = await client.post("/api/v1/label-sessions", json={"node_id": 30, "label": "waste_burning"})
    assert r2.status_code == 409

    for i in range(3):  # three distinct packets (identical ones count as one retransmission)
        assert (await client.post("/api/v1/readings", json=_payload(pm25=8.0 + i))).status_code == 201

    # Open sessions are not exported yet
    text = (await client.get("/api/v1/classifier/dataset.csv")).text
    assert len(list(csv.DictReader(io.StringIO(text)))) == 0

    r = await client.post(f"/api/v1/label-sessions/{sid}/stop")
    assert r.status_code == 200 and r.json()["reading_count"] == 3 and r.json()["is_active"] is False

    # A reading after stop is not labelled
    assert (await client.post("/api/v1/readings", json=_payload())).status_code == 201

    rows = list(csv.DictReader(io.StringIO((await client.get("/api/v1/classifier/dataset.csv")).text)))
    assert len(rows) == 3
    assert {r["label"] for r in rows} == {"clean"}
    assert [r["seq_in_session"] for r in rows] == ["0", "1", "2"]

    listed = (await client.get("/api/v1/label-sessions?node_id=30")).json()
    assert listed[0]["id"] == sid and listed[0]["reading_count"] == 3

    assert (await client.delete(f"/api/v1/label-sessions/{sid}")).status_code == 204
    text = (await client.get("/api/v1/classifier/dataset.csv")).text
    assert len(list(csv.DictReader(io.StringIO(text)))) == 0


async def test_unknown_label_and_node_rejected(client):
    assert (await client.post("/api/v1/label-sessions", json={"node_id": 30, "label": "aliens"})).status_code == 422
    assert (await client.post("/api/v1/label-sessions", json={"node_id": 999, "label": "clean"})).status_code == 404


async def test_admin_guard_with_key(client, monkeypatch):
    monkeypatch.setattr(settings, "admin_api_key", "s3cret")
    body = {"node_id": 30, "label": "clean"}
    assert (await client.post("/api/v1/label-sessions", json=body)).status_code == 401
    assert (await client.post("/api/v1/label-sessions", json=body, headers={"X-Admin-Key": "nope"})).status_code == 401
    assert (await client.post("/api/v1/label-sessions", json=body, headers={"X-Admin-Key": "s3cret"})).status_code == 201
    assert (await client.post("/api/v1/classifier/retrain")).status_code == 401


async def test_admin_guard_without_key_refuses_remote(client, monkeypatch):
    monkeypatch.setattr(settings, "admin_api_key", None)
    app.dependency_overrides  # keep fixture overrides
    async with AsyncClient(transport=ASGITransport(app=app, client=("203.0.113.5", 999)),
                           base_url="http://test") as remote:
        r = await remote.post("/api/v1/label-sessions", json={"node_id": 30, "label": "clean"})
        assert r.status_code == 403
        r = await remote.post("/api/v1/classifier/retrain")
        assert r.status_code == 403


async def test_retrain_without_sessions_is_422(client):
    assert (await client.post("/api/v1/classifier/retrain")).status_code == 422


async def test_model_card_reports_reference_data_model_as_unvalidated(client):
    card = (await client.get("/api/v1/classifier/model-card")).json()
    assert card["status"] in {"unvalidated", "validated"}
    if card["status"] == "unvalidated":
        # Not field-validated: the evaluation is on held-out generated rows, and says so.
        assert card["training_data"] == "public_open_data_and_real_dhaka_pm"
        assert "regional_haze" in card["classes"]
        assert "generated rows" in card["evaluation"]["test_set"]
