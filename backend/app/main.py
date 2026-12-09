"""SourceSense – FastAPI application entrypoint."""
import logging
from contextlib import asynccontextmanager

from fastapi import Depends, FastAPI
from sqlalchemy.ext.asyncio import AsyncSession
from fastapi.middleware.cors import CORSMiddleware

from app.config import settings
from app.database import create_all_tables, get_db, seed_essential_nodes
from app.routers import readings, nodes, events, export, forecast, classifier, ws, label_sessions, external_apis
from app.routers.evidence import validation_router, impact_router
from app.routers import settings as settings_router

logging.basicConfig(level=logging.INFO, format="%(asctime)s %(levelname)s %(name)s – %(message)s")
logger = logging.getLogger(__name__)


@asynccontextmanager
async def lifespan(app: FastAPI):
    """Startup: create tables + pre-load classifier model + seed nodes."""
    logger.info("SourceSense starting up…")
    await create_all_tables()
    await seed_essential_nodes()
    # Pre-warm the classifier (trains if no model.pkl exists)
    from app.services.classifier import get_model
    get_model()
    
    # Start the synthetic city simulator in the background so the dashboard
    # is alive on a fresh deploy. Disable with SIMULATOR_ENABLED=false.
    sim_process = None
    if settings.simulator_enabled:
        import subprocess
        import sys
        import os
        import secrets
        from app.security import SIMULATOR_KEY_ENV
        logger.info("Starting background city simulator (SIMULATOR_ENABLED=true)...")
        # Fresh random key per server start: the simulator child process uses it
        # to pass the device-key check without any configured secret.
        os.environ[SIMULATOR_KEY_ENV] = secrets.token_hex(24)
        sim_process = subprocess.Popen(
            [sys.executable, "city_sensors.py", "--loop", "--interval", str(settings.simulator_interval_s)],
            cwd=os.path.join(os.path.dirname(__file__), ".."),
            env=os.environ.copy(),
        )
    else:
        logger.info("City simulator disabled (SIMULATOR_ENABLED=false).")

    from app.security import device_auth_enabled
    if not device_auth_enabled():
        logger.warning(
            "DEVICE_KEYS is not set. Uploads need a key only if device key protection "
            "is switched on in Settings (keys can be added there too)."
        )
    if not settings.admin_api_key:
        logger.warning("ADMIN_API_KEY is not set: node and training-data changes are only accepted from localhost.")
    logger.info("Startup complete.")
    yield
    logger.info("SourceSense shutting down.")
    if sim_process is not None:
        sim_process.terminate()


app = FastAPI(
    title="SourceSense API",
    description=(
        "IoT Air Quality Monitoring & Pollution Source Detection System.\n\n"
        "Pilot: Mumbai, India. Pipeline: Sense → Understand → Act.\n\n"
        "Sensors: PM1.0/2.5/10, Temperature, Humidity, MQ2/7/135 (sensing-only edge nodes).\n"
        "Actions: CPCB AQI calculation, RandomForest source classification, "
        "cloud-dispatched mitigation plans per pollution source and situation."
    ),
    version="1.0.0",
    lifespan=lifespan,
)

app.add_middleware(
    CORSMiddleware,
    allow_origins=settings.cors_origins,
    allow_credentials=True,
    allow_methods=["*"],
    allow_headers=["*"],
)

# ── Mount routers ─────────────────────────────────────────────────────────────
app.include_router(readings.router)
app.include_router(nodes.router)
app.include_router(events.router)
app.include_router(export.router)
app.include_router(forecast.router)
app.include_router(classifier.router)
app.include_router(ws.router)
app.include_router(label_sessions.router)
app.include_router(external_apis.router)
app.include_router(validation_router)
app.include_router(impact_router)
app.include_router(settings_router.router)





import os
from fastapi.staticfiles import StaticFiles
from fastapi.responses import FileResponse

@app.get("/health", tags=["health"])
async def health(db: AsyncSession = Depends(get_db)):
    from app.security import load_device_auth, merged_keys, protection_active
    try:
        protection, stored = await load_device_auth(db)
        device_auth = "on" if protection_active(protection, merged_keys(stored)) else "off"
    except Exception:  # health must answer even if the DB is still waking up
        device_auth = "unknown"
    return {
        "status": "ok",
        "device_auth": device_auth,
        "admin_auth": "key" if settings.admin_api_key else "localhost-only",
        "simulator": "on" if settings.simulator_enabled else "off",
    }

# Mount the React frontend (only if the static directory exists, which it will in Docker)
static_dir = os.path.join(os.path.dirname(__file__), "..", "static")
if os.path.isdir(static_dir):
    # Mount everything else as static files, except it won't handle SPA routing cleanly if we just mount "/"
    # So we mount assets and handle the root explicitly
    app.mount("/assets", StaticFiles(directory=os.path.join(static_dir, "assets")), name="assets")
    app.mount("/vite.svg", StaticFiles(directory=static_dir), name="vite.svg")
    
    @app.get("/{catchall:path}")
    async def serve_spa(catchall: str):
        # Real files at the root of the build (projects.html, favicon.svg) are
        # served as they are; anything else gets index.html for React Router.
        root = os.path.realpath(static_dir)
        candidate = os.path.realpath(os.path.join(root, catchall))
        if catchall and candidate.startswith(root + os.sep) and os.path.isfile(candidate):
            return FileResponse(candidate)
        index_path = os.path.join(static_dir, "index.html")
        if os.path.isfile(index_path):
            return FileResponse(index_path)
        return {"error": "Frontend not built properly"}
