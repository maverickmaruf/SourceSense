"""Node live status, ranged record download, AQI outlook fields and per-class webhooks."""
import asyncio
from datetime import datetime, timedelta, timezone

import pytest_asyncio
from httpx import ASGITransport, AsyncClient
from sqlalchemy.ext.asyncio import async_sessionmaker, create_async_engine
from sqlalchemy.pool import StaticPool

from app.config import settings
from app.database import Base, get_db
from app.main import app
from app.models.node import Node
from app.routers import readings as R
from app.routers.nodes import node_status
from app.services import webhooks as W

NOW = datetime(2026, 12, 6, 12, 0, 0, tzinfo=timezone.utc)


@pytest_asyncio.fixture
async def client(monkeypatch):
    monkeypatch.setattr(settings, "device_keys", None)
    monkeypatch.setattr(settings, "admin_api_key", None)
    R._node_context.pop(30, None)
    engine = create_async_engine("sqlite+aiosqlite://", connect_args={"check_same_thread": False}, poolclass=StaticPool)
    async with engine.begin() as conn:
        await conn.run_sync(Base.metadata.create_all)
    Session = async_sessionmaker(engine, expire_on_commit=False)
    async with Session() as s:
        s.add(Node(id=30, name="Live ESP32 node (physical) · Dhaka", location_lat=23.81, location_lon=90.41,
                   zone="Field", pm10_threshold=100.0, calib_a=0.33, calib_b=0.17, is_active=True))
        s.add(Node(id=31, name="Quiet node", location_lat=23.80, location_lon=90.40,
                   zone="Residential", pm10_threshold=100.0, calib_a=0.33, calib_b=0.17, is_active=True))
        await s.commit()

    async def _get_db():
        async with Session() as s:
            yield s

    app.dependency_overrides[get_db] = _get_db
    async with AsyncClient(transport=ASGITransport(app=app, client=("127.0.0.1", 1)), base_url="http://test") as c:
        yield c
    app.dependency_overrides.clear()
    R._node_context.pop(30, None)
    await engine.dispose()


def packet(ts: datetime, pm25=8.0, **extra):
    return {"node_id": 30, "Timestamp": ts.strftime("%Y-%m-%dT%H:%M:%SZ"), "Temperature_C": 29.0,
            "Humidity_Percent": 55.0, "PM1.0": 5.0, "PM2.5": pm25, "PM10": pm25 * 1.5,
            "MQ2": 90.0, "MQ7": 70.0, "MQ135": 80.0, **extra}


# ── node_status rules ────────────────────────────────────────────────────────
def _times(*ages):
    return [NOW - timedelta(seconds=a) for a in ages]


def test_status_never_without_packets():
    assert node_status([], NOW)["status"] == "never"


def test_continuous_node_is_offline_after_10_seconds():
    assert node_status(_times(10, 15, 20), NOW)["status"] == "live"
    st = node_status(_times(11, 16, 21), NOW)
    assert st["status"] == "offline" and st["mode"] == "continuous"
    assert node_status(_times(11), NOW, "continuous")["status"] == "offline"


def test_saver_node_inferred_from_gaps_stays_live_between_heartbeats():
    st = node_status(_times(100, 220, 340), NOW)
    assert st["mode"] == "bandwidth_saver" and st["status"] == "live"


def test_declared_saver_mode_wins_over_short_alert_gaps():
    # Just left alert mode: 5 s gaps, but the next packet is a 2 min heartbeat.
    st = node_status(_times(90, 95, 100), NOW, "bandwidth_saver")
    assert st["mode"] == "bandwidth_saver" and st["status"] == "live"
    assert node_status(_times(90, 95, 100), NOW)["status"] == "offline"
    assert node_status(_times(181, 301), NOW, "bandwidth_saver")["status"] == "offline"


def test_single_packet_gets_heartbeat_allowance():
    assert node_status(_times(120), NOW)["status"] == "live"


# ── least-squares trend ──────────────────────────────────────────────────────
def test_slope_needs_a_minute_of_data_and_ignores_noise():
    ctx = {}
    t0 = NOW
    assert R._update_pm10_slope(ctx, 50.0, t0) == 0.0
    assert R._update_pm10_slope(ctx, 51.0, t0 + timedelta(seconds=5)) == 0.0
    # Rising 2 ug/m3 per minute with +-3 jitter: slope stays near 2.
    slope = 0.0
    for i in range(2, 60):
        jitter = 3.0 if i % 2 else -3.0
        slope = R._update_pm10_slope(ctx, 50.0 + 2.0 * (i * 5 / 60) + jitter, t0 + timedelta(seconds=5 * i))
    assert 1.5 < slope < 2.5


# ── API ──────────────────────────────────────────────────────────────────────
async def test_status_endpoint_and_declared_upload_mode(client):
    now = datetime.now(timezone.utc)
    r = await client.post("/api/v1/readings", json=packet(now, upload_mode="continuous"))
    assert r.status_code == 201, r.text
    r = await client.get("/api/v1/nodes/status")
    assert r.status_code == 200
    rows = {n["node_id"]: n for n in r.json()["nodes"]}
    assert rows[30]["status"] == "live" and rows[30]["mode"] == "continuous"
    assert rows[30]["packets_1h"] == 1 and rows[30]["complete_pct"] == 100.0
    assert rows[31]["status"] == "never"
    light = {n["node_id"]: n for n in (await client.get("/api/v1/nodes/status?health=false")).json()["nodes"]}
    assert light[30]["status"] == "live" and "complete_pct" not in light[30]
    node = (await client.get("/api/v1/nodes/30")).json()
    assert node["upload_mode"] == "continuous"


async def test_mq7_does_not_count_against_completeness(client):
    now = datetime.now(timezone.utc)
    await client.post("/api/v1/readings", json=packet(now, MQ7=0.0))
    row = next(n for n in (await client.get("/api/v1/nodes/status")).json()["nodes"] if n["node_id"] == 30)
    assert row["complete_pct"] == 100.0 and row["missing_now"] == []
    # Another dead gas channel still does, and the MQ-7 flag itself is kept.
    await client.post("/api/v1/readings", json=packet(now + timedelta(seconds=5), MQ7=0.0, MQ2=0.0))
    row = next(n for n in (await client.get("/api/v1/nodes/status")).json()["nodes"] if n["node_id"] == 30)
    assert row["complete_pct"] == 50.0 and row["missing_now"] == ["mq2"]
    flags = (await client.get("/api/v1/readings?node_id=30&limit=1")).json()[0]["quality_flags"]
    assert "mq7" in flags


async def test_bad_upload_mode_rejected(client):
    r = await client.post("/api/v1/readings", json=packet(datetime.now(timezone.utc), upload_mode="turbo"))
    assert r.status_code == 422


async def test_reading_has_aqi_outlook(client):
    base = datetime.now(timezone.utc) - timedelta(minutes=3)
    for i in range(30):
        r = await client.post("/api/v1/readings", json=packet(base + timedelta(seconds=5 * i), pm25=20.0 + i))
        assert r.status_code == 201, r.text
    latest = (await client.get("/api/v1/readings", params={"node_id": 30, "limit": 1})).json()[0]
    assert latest["forecast_aqi_30m"] is not None
    assert latest["forecast_aqi_30m"] >= latest["forecast_aqi_10m"]   # rising PM2.5


async def test_export_time_range_is_inclusive(client):
    base = datetime(2026, 12, 6, 6, 0, 0, tzinfo=timezone.utc)
    for m in range(5):
        r = await client.post("/api/v1/readings", json=packet(base + timedelta(minutes=m)))
        assert r.status_code == 201, r.text
    params = {"node_id": 30, "from_ts": "2026-12-06T11:31:00+05:30", "to_ts": "2026-12-06T11:33:00+05:30"}
    s = (await client.get("/api/v1/export/summary", params=params)).json()
    assert s["count"] == 3
    csv_text = (await client.get("/api/v1/export/csv", params=params)).text
    assert len(csv_text.strip().splitlines()) == 4   # header + 3 rows


async def test_webhook_settings_mask_url_and_validate(client):
    r = await client.put("/api/v1/settings/webhooks/waste_burning", json={"enabled": True})
    assert r.status_code == 400
    r = await client.put("/api/v1/settings/webhooks/waste_burning", json={"enabled": True, "url": "ftp://x"})
    assert r.status_code == 422
    r = await client.put("/api/v1/settings/webhooks/unknown", json={"enabled": False})
    assert r.status_code == 404
    secret = "https://hooks.example.org/services/T000/SECRETTOKEN123"
    r = await client.put("/api/v1/settings/webhooks/waste_burning", json={"enabled": True, "url": secret})
    assert r.status_code == 200
    body = (await client.get("/api/v1/settings/webhooks")).text
    assert "SECRETTOKEN123" not in body
    rows = (await client.get("/api/v1/settings/webhooks")).json()["classes"]
    row = next(x for x in rows if x["label"] == "waste_burning")
    assert row["enabled"] and row["has_url"]


async def test_webhook_test_endpoint_and_schedule(client, monkeypatch):
    sent = []

    async def fake_deliver(url, payload, source):
        sent.append((url, payload, source))
        res = {"ok": True, "status_code": 200, "url": W.mask_url(url), "event": payload.get("event")}
        W.last_delivery[source] = res
        return res

    monkeypatch.setattr(W, "deliver", fake_deliver)
    url = "https://example.org/hook"
    await client.put("/api/v1/settings/webhooks/industrial_emissions", json={"enabled": True, "url": url})
    r = await client.post("/api/v1/settings/webhooks/industrial_emissions/test")
    assert r.status_code == 200, r.text
    assert sent[-1][1]["event"] == "test"

    # Dispatch for mixed_industrial uses the industrial webhook, in the background.
    async for db in app.dependency_overrides[get_db]():
        entry = {}
        assert await W.schedule(db, "mixed_industrial", {"event": "action_dispatched"}, entry) is True
        assert entry["delivery"] == "webhook_queued"
        await asyncio.sleep(0.05)
        assert entry["delivery"] == "webhook 200"
        # A class without a webhook is not sent.
        assert await W.schedule(db, "vehicle_combustion", {"event": "action_dispatched"}, {}) is False
        break
