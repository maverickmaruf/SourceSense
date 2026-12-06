"""API tests: reference comparison and box-test runs."""
from datetime import datetime, timedelta, timezone

import pytest_asyncio
from httpx import ASGITransport, AsyncClient
from sqlalchemy.ext.asyncio import async_sessionmaker, create_async_engine
from sqlalchemy.pool import StaticPool

from app.database import Base, get_db
from app.main import app
from app.models.impact_run import ImpactRun
from app.models.node import Node
from app.models.reading import Reading

T0 = datetime(2026, 12, 6, 4, 0, 0)  # UTC


@pytest_asyncio.fixture
async def ctx():
    engine = create_async_engine("sqlite+aiosqlite://", connect_args={"check_same_thread": False}, poolclass=StaticPool)
    async with engine.begin() as conn:
        await conn.run_sync(Base.metadata.create_all)
    Session = async_sessionmaker(engine, expire_on_commit=False)
    async with Session() as s:
        s.add(Node(id=30, name="00 - AI Edge Test Node", location_lat=0, location_lon=0,
                   zone="Field", pm10_threshold=100.0, calib_a=0.33, calib_b=0.17, is_active=True))
        # two hours of 5 s readings: 40 then 60 ug/m3 (corrected), raw 30 % higher
        for h, v in ((0, 40.0), (1, 60.0)):
            for i in range(0, 3600, 5):
                s.add(Reading(node_id=30, timestamp=T0 + timedelta(hours=h, seconds=i),
                              pm2_5_raw=v * 1.3, pm2_5_corrected=v, pm10_raw=v * 2, pm10_corrected=v * 1.8,
                              relay_state=False, quality_flags={}))
        await s.commit()

    async def _get_db():
        async with Session() as s:
            yield s

    app.dependency_overrides[get_db] = _get_db
    async with AsyncClient(transport=ASGITransport(app=app, client=("127.0.0.1", 1)), base_url="http://test") as c:
        yield c, Session
    app.dependency_overrides.clear()
    await engine.dispose()


async def test_reference_comparison_converts_local_time(ctx):
    client, _ = ctx
    # Same two hours given in Dhaka time (UTC+6), plus one hour with no node data
    rows = [{"timestamp": "2026-12-06T10:00:00", "pm25": 42.0},
            {"timestamp": "2026-12-06T11:00:00", "pm25": 58.0},
            {"timestamp": "2026-12-06T12:00:00", "pm25": 70.0}]
    r = await client.post("/api/v1/validation/reference-comparison",
                          json={"node_id": 30, "timezone": "Asia/Dhaka", "rows": rows})
    assert r.status_code == 200, r.text
    body = r.json()
    assert len(body["pairs"]) == 2
    assert body["pairs"][0]["pm25_node_corr"] == 40.0
    assert body["stats"]["pm25_corrected"] is None  # fewer than 3 pairs: no statistics


async def test_impact_run_lifecycle(ctx):
    client, Session = ctx
    r = await client.post("/api/v1/impact/runs", json={"node_id": 30, "condition": "control", "source": "incense"})
    assert r.status_code == 201, r.text
    rid = r.json()["id"]
    r2 = await client.post("/api/v1/impact/runs", json={"node_id": 30, "condition": "action"})
    assert r2.status_code == 409
    r = await client.post(f"/api/v1/impact/runs/{rid}/action")
    assert r.status_code == 409  # control runs have no action time
    r = await client.post(f"/api/v1/impact/runs/{rid}/stop")
    assert r.status_code == 200 and r.json()["is_active"] is False
    r = await client.get("/api/v1/impact/runs")
    assert r.status_code == 200 and len(r.json()["runs"]) == 1
    r = await client.delete(f"/api/v1/impact/runs/{rid}")
    assert r.status_code == 204


async def test_impact_fit_on_recorded_run(ctx):
    client, Session = ctx
    import math
    start = T0 + timedelta(hours=3)
    async with Session() as s:
        for m in range(0, 120):  # 20 minutes, every 10 s, decaying from 300
            s.add(Reading(node_id=30, timestamp=start + timedelta(seconds=10 * m),
                          pm2_5_raw=300.0 * math.exp(-0.1 * m / 6), relay_state=False, quality_flags={}))
        s.add(ImpactRun(node_id=30, condition="control", started_at=start, ended_at=start + timedelta(minutes=20)))
        await s.commit()
    r = await client.get("/api/v1/impact/runs")
    run = r.json()["runs"][0]
    assert abs(run["fit"]["k_per_min"] - 0.1) < 1e-3
    assert r.json()["summary"]["control"]["runs"] == 1
