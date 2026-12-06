"""The physical node's full record: every packet stored once, all of it downloadable."""
import csv
import io
import json
from datetime import datetime, timedelta, timezone

import pytest_asyncio
from httpx import ASGITransport, AsyncClient
from sqlalchemy.ext.asyncio import async_sessionmaker, create_async_engine
from sqlalchemy.pool import StaticPool

from app.config import settings
from app.database import Base, get_db
from app.main import app
from app.models.node import Node
from app.services.reading_serialize import CSV_HEADERS

BASE = datetime(2026, 12, 6, 10, 0, 0, tzinfo=timezone.utc)


@pytest_asyncio.fixture
async def client(monkeypatch):
    monkeypatch.setattr(settings, "device_keys", None)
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


def packet(seconds, pm25=8.0):
    ts = (BASE + timedelta(seconds=seconds)).strftime("%Y-%m-%dT%H:%M:%SZ")
    return {"node_id": 30, "Timestamp": ts, "Temperature_C": 29.0, "Humidity_Percent": 55.0,
            "PM1.0": 5.0, "PM2.5": pm25, "PM10": pm25 * 1.5, "MQ2": 90.0, "MQ7": 70.0, "MQ135": 80.0}


async def test_every_packet_stored_once_and_downloadable(client):
    # Three live packets, then a backlog packet from before them (older timestamp).
    for sec, pm in [(0, 8.0), (5, 9.0), (10, 10.0), (-5, 7.0)]:
        r = await client.post("/api/v1/readings", json=packet(sec, pm))
        assert r.status_code == 201, r.text
        assert r.json()["status"] == "ok"

    # The device resends a packet it got no answer for: kept once.
    r = await client.post("/api/v1/readings", json=packet(5, 9.0))
    assert r.status_code == 201
    assert r.json()["status"] == "duplicate"

    s = (await client.get("/api/v1/export/summary", params={"node_id": 30})).json()
    assert s["count"] == 4
    assert s["first"] == "2026-12-06T09:59:55Z"
    assert s["last"] == "2026-12-06T10:00:10Z"

    r = await client.get("/api/v1/export/csv", params={"node_id": 30})
    assert r.status_code == 200
    assert "attachment" in r.headers["content-disposition"]
    rows = list(csv.reader(io.StringIO(r.text)))
    assert rows[0] == CSV_HEADERS
    body = rows[1:]
    assert len(body) == 4
    ts_col = CSV_HEADERS.index("Timestamp")
    assert [row[ts_col] for row in body] == sorted(row[ts_col] for row in body)  # oldest first
    assert body[0][CSV_HEADERS.index("PM2.5")] == "7.0"
    # Every hardware value and the server's flags come through.
    first = dict(zip(CSV_HEADERS, body[0]))
    assert first["MQ2"] == "90.0" and first["MQ135"] == "80.0" and first["Humidity_Percent"] == "55.0"
    assert isinstance(json.loads(first["quality_flags"] or "{}"), dict)
    assert first["node_id"] == "30" and first["id"]


async def test_date_range_is_inclusive(client):
    for sec in (0, 5):
        assert (await client.post("/api/v1/readings", json=packet(sec))).status_code == 201
    day = BASE.date().isoformat()
    r = await client.get("/api/v1/export/csv", params={"node_id": 30, "date_from": day, "date_to": day})
    assert len(list(csv.reader(io.StringIO(r.text)))) == 3  # header + both readings
    r = await client.get("/api/v1/export/csv", params={"node_id": 30, "date_to": "2026-12-05"})
    assert len(list(csv.reader(io.StringIO(r.text)))) == 1  # header only


async def test_export_has_no_row_cap(client, monkeypatch):
    from app.routers import export
    monkeypatch.setattr(export, "BATCH", 3)  # force several batches
    for sec in range(0, 40, 5):
        assert (await client.post("/api/v1/readings", json=packet(sec, 8.0 + sec / 10))).status_code == 201
    r = await client.get("/api/v1/export/csv", params={"node_id": 30})
    assert len(list(csv.reader(io.StringIO(r.text)))) == 1 + 8
