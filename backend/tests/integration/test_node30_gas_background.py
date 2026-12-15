"""Node 30 end to end: steady room air with a high gas background is not waste burning;
MQ-7 sitting at 0 is below detection, not a failed read; a redeploy reloads the background."""
from datetime import datetime, timedelta, timezone

import pytest_asyncio
from httpx import ASGITransport, AsyncClient
from sqlalchemy.ext.asyncio import async_sessionmaker, create_async_engine
from sqlalchemy.pool import StaticPool

from app.database import Base, get_db
from app.main import app
from app.services import gas_baseline


@pytest_asyncio.fixture
async def client():
    gas_baseline.reset()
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
    gas_baseline.reset()


def _pkt(i, mq135=25.0, mq2=54.0, pm25=67.0):
    t = datetime(2026, 12, 15, 20, 0, 0, tzinfo=timezone.utc) + timedelta(seconds=5 * i)
    return {"node_id": 30, "Timestamp": t.strftime("%Y-%m-%dT%H:%M:%SZ"), "Temperature_C": 35.5,
            "Humidity_Percent": 62.0, "PM1.0": pm25 * 0.67, "PM2.5": pm25, "PM10": pm25 * 1.15,
            "MQ2": mq2 + (i % 4) * 0.5, "MQ7": 0.0, "MQ135": mq135 + (i % 3) * 0.3, "upload_mode": "continuous"}


async def test_room_air_then_smoke(client):
    labels, flags = [], []
    for i in range(40):
        r = (await client.post("/api/v1/readings", json=_pkt(i))).json()
        labels.append(r["classifier_label"])
        flags.append(r["quality_flags"].get("mq7"))
    assert "waste_burning" not in labels
    assert labels[-1] == "regional_haze"
    # the first 0 after a (re)start has no history: failed_read unless a previous packet is known
    assert flags[0] in ("failed_read", "below_detection") and set(flags[1:]) == {"below_detection"}
    assert r["sensor_trust_score"] == 100.0

    # a redeploy forgets the in-memory window; it is reloaded from stored readings
    gas_baseline.reset()
    r = (await client.post("/api/v1/readings", json=_pkt(40, mq135=110, mq2=85))).json()
    assert r["classifier_label"] == "waste_burning"

    # Good AQI is clean even with the same smoke
    r = (await client.post("/api/v1/readings", json=_pkt(41, mq135=110, mq2=85, pm25=20))).json()
    assert r["classifier_label"] == "clean"
