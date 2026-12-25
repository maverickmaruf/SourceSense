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
    external_apis.latest_action.clear()

    app = FastAPI()
    app.include_router(readings.router)
    app.include_router(external_apis.router)
    app.dependency_overrides[get_db] = _get_db
    with TestClient(app) as c:
        yield c
    asyncio.run(engine.dispose())


def payload(ts, pm10, pm25, rh=55.0, mq2=420.0, mq7=180.0, mq135=260.0, node_id=30):
    return {"node_id": node_id, "Timestamp": ts.isoformat(), "Temperature_C": 30.0, "Humidity_Percent": rh,
            "PM1.0": pm25 * 0.6, "PM2.5": pm25, "PM10": pm10, "MQ2": mq2, "MQ7": mq7, "MQ135": mq135}


def test_physical_node_is_validated_not_bypassed(client):
    t0 = datetime(2026, 12, 5, 6, 0, 0)
    client.post("/api/v1/readings", json=payload(t0, 80.0, 30.0))
    r = client.post("/api/v1/readings", json=payload(t0 + timedelta(seconds=5), 80.0, 30.0, rh=5.0))
    assert r.status_code == 201
    assert r.json()["quality_flags"].get("humidity") == "sensor_glitch"


def test_dispatch_and_stand_down(client, monkeypatch):
    t0 = datetime(2026, 12, 5, 6, 0, 0)
    results = []
    # Dust identified with 90% confidence for 6 min, then clean air (real classifier).
    monkeypatch.setattr(readings, "classify", lambda **k: dict(DUST))
    for i in range(13):
        results.append(client.post("/api/v1/readings", json=payload(t0 + timedelta(seconds=30 * i), 420.0, 90.0)).json())
    on = [r for r in results if r["relay_action"] == "ON"]
    monkeypatch.undo()
    assert on, [(r["classifier_label"], r["classifier_confidence"]) for r in results]
    assert on[0]["action_type"] in {"SPRAY", "TRAFFIC_ADVISORY", "FIRE_DISPATCH", "INDUSTRY_INSPECTION", "HEALTH_ADVISORY"}

    logs = client.get("/api/v1/external/logs").json()
    dispatched = [e for ch in logs.values() for e in ch if e["action"] == "ON"]
    assert dispatched and dispatched[0]["steps"] and dispatched[0]["delivery"] == "logged_only"

    off = client.post("/api/v1/readings", json=payload(t0 + timedelta(seconds=400), 20.0, 8.0, mq2=90, mq7=60, mq135=80)).json()
    assert off["relay_action"] == "OFF"
    reading = client.get("/api/v1/readings", params={"node_id": 30, "limit": 1}).json()[0]
    assert reading["action_plan"]["action"] == "NONE"


def _latest_gate(client, node_id):
    return client.get("/api/v1/readings", params={"node_id": node_id, "limit": 1}).json()[0]["action_plan"]["gate"]


def _cond(gate, key):
    return next(c for c in gate["conditions"] if c["key"] == key)


DUST = {"label": "construction_dust", "confidence": 0.9}
BURN = {"label": "waste_burning", "confidence": 0.9}
UNKNOWN = {"label": "unknown", "confidence": 0.2}


def _add_node(client, **kw):
    import asyncio

    async def _add():
        gen = client.app.dependency_overrides[get_db]()
        s = await gen.__anext__()
        s.add(Node(**{**dict(location_lat=0, location_lon=0, control_mode="AUTONOMOUS", pm10_threshold=100.0,
                             calib_a=0.33, calib_b=0.17, is_active=True), **kw}))
        await s.commit()
        await gen.aclose()
    asyncio.run(_add())


def _run(client, monkeypatch, steps, node_id=30, **extra):
    """Post (seconds, classifier result) steps of heavy pollution; return each response."""
    t0 = datetime(2026, 12, 5, 6, 0, 0)
    out = []
    for sec, clf in steps:
        monkeypatch.setattr(readings, "classify", lambda _c=clf, **k: dict(_c))
        out.append(client.post("/api/v1/readings",
                               json={**payload(t0 + timedelta(seconds=sec), 420.0, 90.0, node_id=node_id), **extra}).json())
    return out


@pytest.mark.parametrize("node", [
    dict(id=30),
    dict(id=41, name="Demo street (simulated)", zone="Demo", description="Simulated"),
    dict(id=7, name="Street node (simulated)", zone="Residential", description="Simulated"),
])
def test_nodes_wait_5_min_of_the_same_source(client, monkeypatch, node):
    if node["id"] != 30:
        _add_node(client, **node)
    out = _run(client, monkeypatch, [(s, DUST) for s in range(0, 300, 60)] + [(299, DUST)], node["id"])
    assert not any(r["relay_state"] for r in out)
    gate = _latest_gate(client, node["id"])
    assert gate["status"] == "held" and gate["met"] == gate["total"] - 1 and not _cond(gate, "duration")["met"]

    out = _run(client, monkeypatch, [(300, DUST)], node["id"])
    assert out[0]["relay_action"] == "ON"
    gate = _latest_gate(client, node["id"])
    assert gate["status"] == "running" and gate["met"] == gate["total"] == 7


def test_only_the_judge_demo_node_skips_the_wait(client, monkeypatch):
    _add_node(client, id=40, name="Judge demo node (simulated)", zone="Demo", description="Simulated")
    out = _run(client, monkeypatch, [(0, DUST), (10, BURN)], 40)
    assert [r["action_type"] for r in out if r["relay_state"]] == ["SPRAY", "FIRE_DISPATCH"]
    gate = _latest_gate(client, 40)
    assert gate["running_since"].startswith("2026-12-05T06:00:10")
    assert gate["met"] == gate["total"] == 7
    # The other conditions still hold it.
    assert not _run(client, monkeypatch, [(20, {**DUST, "confidence": 0.69}), (30, UNKNOWN)], 40)[0]["relay_state"]
    assert not _run(client, monkeypatch, [(40, UNKNOWN)], 40)[0]["relay_state"]


@pytest.mark.parametrize("breaker", [BURN, UNKNOWN])
def test_another_or_unknown_source_restarts_the_wait(client, monkeypatch, breaker):
    out = _run(client, monkeypatch, [(0, DUST), (120, DUST), (240, breaker), (245, DUST), (400, DUST), (540, DUST)])
    assert not any(r["relay_state"] for r in out)
    assert _run(client, monkeypatch, [(545, DUST)])[0]["relay_state"]


@pytest.mark.parametrize("conf, trust, runs", [(0.70, 0.80, True), (0.69, 1.0, False), (0.95, 0.79, False)])
def test_needs_70_confidence_and_80_trust(client, monkeypatch, conf, trust, runs):
    monkeypatch.setattr(readings, "calculate_sensor_trust", lambda *a, **k: trust)
    dust = {**DUST, "confidence": conf}
    out = _run(client, monkeypatch, [(0, dust), (150, dust), (300, dust)])
    assert out[-1]["relay_state"] is runs
    gate = _latest_gate(client, 30)
    assert _cond(gate, "confidence")["met"] is (conf >= 0.70)
    assert _cond(gate, "trust")["met"] is (trust >= 0.80)
    assert (gate["met"] == gate["total"]) is runs


def test_silence_restarts_the_wait(client, monkeypatch):
    # 200 s without a packet is an offline node, not continuous detection.
    out = _run(client, monkeypatch, [(0, DUST), (150, DUST), (350, DUST)])
    assert not out[-1]["relay_state"]
    assert _cond(_latest_gate(client, 30), "duration")["value"] == 0


def test_continuous_node_restarts_after_10_s_of_silence(client, monkeypatch):
    value = lambda: _cond(_latest_gate(client, 30), "duration")["value"]  # noqa: E731
    _run(client, monkeypatch, [(0, DUST), (5, DUST), (15, DUST)], upload_mode="continuous")
    assert value() == 15    # one lost packet (10 s) is still continuous
    _run(client, monkeypatch, [(26, DUST)], upload_mode="continuous")
    assert value() == 0


def test_source_change_stands_a_running_action_down(client, monkeypatch):
    out = _run(client, monkeypatch, [(0, DUST), (150, DUST), (300, DUST), (305, BURN)])
    assert out[2]["relay_action"] == "ON" and out[3]["relay_action"] == "OFF"


def test_clean_air_is_standby_and_does_not_count(client):
    client.post("/api/v1/readings", json=payload(datetime(2026, 12, 5, 6, 0, 0), 20.0, 8.0, mq2=90, mq7=60, mq135=80))
    gate = _latest_gate(client, 30)
    assert gate["status"] == "standby" and gate["total"] == 7
    assert not _cond(gate, "aqi")["met"] and not _cond(gate, "duration")["met"]


def test_action_data_says_where_when_source_and_intensity(client, monkeypatch):
    from app.services import webhooks
    sent = []

    async def fake_schedule(db, source, payload, entry=None):
        sent.append((source, payload))
        return False

    monkeypatch.setattr(webhooks, "schedule", fake_schedule)
    _run(client, monkeypatch, [(0, DUST), (150, DUST)])
    assert not sent    # nothing goes out before an action runs

    _run(client, monkeypatch, [(300, DUST)])
    p = sent[-1][1]
    assert p["event"] == "action_dispatched"
    assert p["where"]["radius_m"] == 50 and (p["where"]["lat"], p["where"]["lon"]) == (0, 0)
    assert p["when"] == {"utc": "2026-12-05T06:05:00Z", "local": "2026-12-05 12:05:00", "timezone": "Asia/Dhaka"}
    assert p["pollution_class"] == "construction_dust" and p["classifier_confidence"] == 0.9
    assert p["intensity"]["aqi"] == p["aqi"] >= 101 and p["intensity"]["pm10_ug_m3"] > 0
    assert p["action"]["teams"] and p["node"]["simulated"] is False

    kept = client.get("/api/v1/external/latest/30").json()
    assert kept == {"payload": p, "delivery": "logged_only", "ended_at": None}
    assert p["suggested_intensity"]["level"].upper() == p["action"]["priority"]
    assert f"AQI {p['aqi']}" in p["suggested_intensity"]["reason"] and "90% confidence" in p["suggested_intensity"]["reason"]
    targets = [t["target"] for t in p["send_to"]]
    assert targets == ["Digital billboard", *p["action"]["teams"]] and all(t["message"] for t in p["send_to"])
    assert "Construction dust" in p["billboard"]["message"]

    # The stand-down goes to the endpoint of the source the action was for.
    _run(client, monkeypatch, [(305, BURN)])
    source, off = sent[-1]
    assert source == off["pollution_class"] == "construction_dust" and off["event"] == "action_stood_down"
    assert off["classifier_confidence"] is None
    assert off["when"]["utc"] == "2026-12-05T06:05:05Z"
    kept = client.get("/api/v1/external/latest/30").json()
    assert kept["payload"] == p and kept["ended_at"] == "2026-12-05T06:05:05Z"
