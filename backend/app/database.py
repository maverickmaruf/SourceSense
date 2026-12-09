"""SourceSense – Async SQLAlchemy database setup."""
from sqlalchemy.ext.asyncio import AsyncSession, create_async_engine, async_sessionmaker
from sqlalchemy.orm import DeclarativeBase
from app.config import settings

engine = create_async_engine(
    settings.get_async_db_url(),
    echo=False,
    pool_pre_ping=True,
)

AsyncSessionLocal = async_sessionmaker(
    bind=engine,
    class_=AsyncSession,
    expire_on_commit=False,
)


class Base(DeclarativeBase):
    pass


async def get_db():
    """FastAPI dependency – yields an async DB session."""
    async with AsyncSessionLocal() as session:
        try:
            yield session
        finally:
            await session.close()


async def create_all_tables():
    """Create all tables on startup (idempotent)."""
    async with engine.begin() as conn:
        from app.models import node, reading, event, alert, label_session, impact_run, app_setting  # noqa: F401 – register models
        await conn.run_sync(Base.metadata.create_all)

    # Auto-migration: add columns that create_all cannot add to existing tables.
    # Inspect first so this works on both SQLite (no ADD COLUMN IF NOT EXISTS)
    # and PostgreSQL, and one failure does not poison the connection.
    from sqlalchemy import inspect, text
    migrations = {
        ("readings", "battery_level"): "ALTER TABLE readings ADD COLUMN battery_level FLOAT",
        ("readings", "is_solar_charging"): "ALTER TABLE readings ADD COLUMN is_solar_charging BOOLEAN",
        ("readings", "label_session_id"): "ALTER TABLE readings ADD COLUMN label_session_id INTEGER REFERENCES label_sessions(id)",
        ("readings", "action_type"): "ALTER TABLE readings ADD COLUMN action_type VARCHAR(32)",
        ("readings", "action_plan"): "ALTER TABLE readings ADD COLUMN action_plan JSON",
        ("nodes", "upload_mode"): "ALTER TABLE nodes ADD COLUMN upload_mode VARCHAR(20)",
        ("readings", "forecast_aqi_10m"): "ALTER TABLE readings ADD COLUMN forecast_aqi_10m INTEGER",
        ("readings", "forecast_aqi_20m"): "ALTER TABLE readings ADD COLUMN forecast_aqi_20m INTEGER",
        ("readings", "forecast_aqi_30m"): "ALTER TABLE readings ADD COLUMN forecast_aqi_30m INTEGER",
        ("events", "action_type"): "ALTER TABLE events ADD COLUMN action_type VARCHAR(32)",
        ("events", "action_plan"): "ALTER TABLE events ADD COLUMN action_plan JSON",
    }
    tables = {t for t, _ in migrations}
    async with engine.begin() as conn:
        existing = await conn.run_sync(
            lambda sync_conn: {
                (t, c["name"]) for t in tables for c in inspect(sync_conn).get_columns(t)
            }
        )
    for column, stmt in migrations.items():
        if column in existing:
            continue
        try:
            async with engine.begin() as conn:
                await conn.execute(text(stmt))
        except Exception as exc:  # pragma: no cover – logged, startup continues
            import logging
            logging.getLogger(__name__).warning("Migration for %s failed: %s", column, exc)


async def seed_essential_nodes():
    """Ensure essential demo nodes exist directly in DB on startup."""
    from sqlalchemy import select
    from app.models.node import Node
    from app import node_catalog as cat
    async with AsyncSessionLocal() as session:
        try:
            judge_names = [cat.JUDGE_NODE_NAME, *cat.LEGACY_JUDGE_NAMES]
            result = await session.execute(select(Node).where(Node.name.in_(judge_names)).order_by(Node.id))
            judge_node = result.scalars().first()
            if judge_node and judge_node.name != cat.JUDGE_NODE_NAME:
                # Rename in place (keeps its id and history), now placed in Dhaka
                judge_node.name = cat.JUDGE_NODE_NAME
                judge_node.location_lat = cat.JUDGE_NODE_LAT
                judge_node.location_lon = cat.JUDGE_NODE_LON
                judge_node.description = cat.JUDGE_NODE_DESCRIPTION
                await session.commit()
            if not judge_node:
                judge_node = Node(
                    name=cat.JUDGE_NODE_NAME,
                    location_lat=cat.JUDGE_NODE_LAT,
                    location_lon=cat.JUDGE_NODE_LON,
                    zone="Demo",
                    description=cat.JUDGE_NODE_DESCRIPTION,
                    control_mode="AUTONOMOUS",
                    pm10_threshold=100.0,
                    calib_a=0.33,
                    calib_b=0.17,
                    is_active=True,
                    battery_level=99.0,
                    is_charging=True,
                    health_score=100.0,
                )
                session.add(judge_node)
                await session.commit()
                await session.refresh(judge_node)

            from app.models.reading import Reading
            from datetime import datetime, timezone, timedelta
            existing_readings = (await session.execute(select(Reading).where(Reading.node_id == judge_node.id))).scalars().all()
            if not existing_readings:
                now = datetime.now(timezone.utc)
                initial_scenarios = [
                    ("construction_dust", 260.0, 38.0, 280, 210, 110, 160),
                    ("vehicle_combustion", 310.0, 85.0, 310, 380, 620, 260),
                    ("waste_burning", 340.0, 120.0, 340, 650, 320, 480),
                    ("humid_haze", 180.0, 95.0, 180, 105, 85, 110),
                    ("regional_haze", 190.0, 160.0, 320, 95, 110, 70),
                    ("clean", 28.0, 15.0, 30, 80, 65, 85),
                ]
                for idx, (label, pm10, pm25, aqi, mq2, mq7, mq135) in enumerate(initial_scenarios):
                    r = Reading(
                        node_id=judge_node.id,
                        timestamp=now - timedelta(seconds=(len(initial_scenarios) - idx) * 10),
                        temperature_c=29.5,
                        humidity_percent=88.0 if label == "humid_haze" else 60.0,
                        pm1_0_raw=pm25 * 0.6,
                        pm2_5_raw=pm25,
                        pm10_raw=pm10,
                        pm2_5_corrected=pm25,
                        pm10_corrected=pm10,
                        humidity_used=88.0 if label == "humid_haze" else 60.0,
                        mq2=mq2, mq7=mq7, mq135=mq135,
                        quality_flags={},
                        aqi=aqi,
                        aqi_category="Severe" if aqi > 200 else "Moderate" if aqi > 100 else "Good",
                        classifier_label=label,
                        classifier_confidence=0.92,
                        relay_state=(aqi > 100 and label not in ("humid_haze", "regional_haze")),
                        action_reason=f"Demonstration reading for {label}",
                        is_synthetic=True,
                        sensor_trust_score=100.0,
                        battery_level=99.0,
                        is_solar_charging=True
                    )
                    session.add(r)
                await session.commit()

            # Physical ESP32 node (id 30): create it, or rename the old name in place
            res30 = await session.execute(select(Node).where(Node.id == cat.PHYSICAL_NODE_ID))
            node30 = res30.scalar_one_or_none()
            if node30 and node30.name in cat.LEGACY_PHYSICAL_NAMES:
                node30.name = cat.PHYSICAL_NODE_NAME
                node30.location_lat = cat.PHYSICAL_NODE_LAT
                node30.location_lon = cat.PHYSICAL_NODE_LON
                node30.description = cat.PHYSICAL_NODE_DESCRIPTION
                node30.zone = "Field"
                await session.commit()
            if not node30:
                node30 = Node(
                    id=cat.PHYSICAL_NODE_ID,
                    name=cat.PHYSICAL_NODE_NAME,
                    location_lat=cat.PHYSICAL_NODE_LAT,
                    location_lon=cat.PHYSICAL_NODE_LON,
                    zone="Field",
                    description=cat.PHYSICAL_NODE_DESCRIPTION,
                    control_mode="AUTONOMOUS",
                    pm10_threshold=100.0,
                    calib_a=0.33,
                    calib_b=0.17,
                    is_active=True,
                    # Mains/USB powered: no battery monitor on this board
                    battery_level=100.0,
                    is_charging=False,
                    health_score=100.0
                )
                session.add(node30)
                await session.commit()
        except Exception:
            pass

