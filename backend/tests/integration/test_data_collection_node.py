"""Temporary data-collection node (id 90, 2 s uploads): auto-create, record, remove."""
import csv
import io
from datetime import datetime, timedelta, timezone

import pytest_asyncio
from httpx import ASGITransport, AsyncClient
from sqlalchemy.ext.asyncio import async_sessionmaker, create_async_engine
from sqlalchemy.pool import StaticPool

from app import node_catalog as cat
from app.database import Base, get_db
from app.main import app


@pytest_asyncio.fixture
async def client():
    engine = create_async_engine("sqlite+aiosqlite://", connect_args={"check_same_thread": False}, poolclass=StaticPool)
    async with engine.begin() as conn:
        await conn.run_sync(Base.metadata.create_all)
    Session = async_sessionmaker(engine, expire_on_commit=False)

    async def _get_db():
        async with Session() as s:
            yield s

    app.dependency_overrides[get_db] = _get_db
    async with AsyncClient(transport=ASGITransport(app=app, client=("127.0.0.1", 1234)), base_url="http://test") as c:
        yield c
    app.dependency_overrides.clear()
    await engine.dispose()


def _pkt(i):
    t = datetime(2026, 12, 9, 12, 0, 0, tzinfo=timezone.utc) + timedelta(seconds=2 * i)
    return {"node_id": cat.DATA_COLLECTION_NODE_ID, "Timestamp": t.strftime("%Y-%m-%dT%H:%M:%SZ"),
            "Temperature_C": 29.0, "Humidity_Percent": 55.0, "PM1.0": 5.0 + i, "PM2.5": 8.0 + i, "PM10": 12.0 + i,
            "MQ2": 90.0 + i, "MQ7": 70.0, "MQ135": 80.0, "upload_mode": "continuous"}


async def test_collection_node_record_and_remove(client):
    # first 2 s packet creates the node under its own name, separate from node 30
    for i in range(5):
        assert (await client.post("/api/v1/readings", json=_pkt(i))).status_code == 201
    node = (await client.get(f"/api/v1/nodes/{cat.DATA_COLLECTION_NODE_ID}")).json()
    assert node["name"] == "Data collection node (temporary)"
    assert node["id"] != cat.PHYSICAL_NODE_ID
    assert "hardware" in node["description"].lower()  # dashboard treats it as physical hardware

    # labelled session works and tags 2 s packets
    r = await client.post("/api/v1/label-sessions", json={"node_id": 90, "label": "clean"})
    assert r.status_code == 201
    sid = r.json()["id"]
    for i in range(5, 9):
        assert (await client.post("/api/v1/readings", json=_pkt(i))).status_code == 201
    stopped = (await client.post(f"/api/v1/label-sessions/{sid}/stop")).json()
    assert stopped["reading_count"] == 4

    # removing the node (Nodes page) deactivates it and keeps the recorded data
    assert (await client.delete("/api/v1/nodes/90")).status_code == 204
    assert all(n["id"] != 90 for n in (await client.get("/api/v1/nodes")).json())
    rows = list(csv.DictReader(io.StringIO((await client.get("/api/v1/classifier/dataset.csv")).text)))
    assert len(rows) == 4
