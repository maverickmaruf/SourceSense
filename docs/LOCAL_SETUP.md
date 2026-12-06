# Running SourceSense locally

There are three ways to run SourceSense on your own computer. Pick one.

| Way | Command | Needs | Database | Best for |
|---|---|---|---|---|
| **A. One command, no Docker** | `python run_local.py` | Python 3.10+, Node.js 22 LTS (or 20.19+) | SQLite file | Day-to-day development, demos on a laptop |
| **B. Docker Compose** | `docker compose up --build` | Docker Desktop | PostgreSQL | Running the same database as production |
| **C. Single production image** | `docker build -t sourcesense .` | Docker | SQLite (or `DATABASE_URL`) | Checking exactly what Render will run |

In every case:

| What | URL |
|---|---|
| Dashboard | http://localhost:5173 (way C: http://localhost:8000) |
| API | http://localhost:8000 |
| Interactive API docs | http://localhost:8000/docs |
| Health check | http://localhost:8000/health |

---

## A. One command, no Docker (recommended)

```bash
git clone https://github.com/maverickmaruf/SourceSense.git
cd SourceSense
python run_local.py          # Windows: double-click start.bat · macOS/Linux: ./start.sh
```

The first run takes a few minutes; later runs start in seconds. The script:

1. Checks your Python and Node.js versions and tells you exactly what to install if one is missing or too old.
2. Creates `backend/.venv` and installs `backend/requirements.txt` into it. It reinstalls only when `requirements.txt` changes.
3. Runs `npm ci` in `frontend/`, again only when `package-lock.json` changes.
4. Starts the API on port 8000 (auto-reloads when you edit `backend/app/`) and waits for `/health`.
5. Starts the Vite dev server on port 5173 (hot reload) and opens the dashboard.
6. Shows both logs in one terminal, tagged `[api]` and `[ui]`. **Ctrl+C stops everything.**

No database server is needed: data goes to `backend/sourcesense.db` (SQLite).

### Options

```bash
python run_local.py --no-sim          # no synthetic city nodes, only real devices / your test scripts
python run_local.py --backend-only    # API only (no Node.js needed)
python run_local.py --api-port 8080 --ui-port 3000
python run_local.py --no-browser      # don't open a browser tab
python run_local.py --setup-only      # install everything, don't start
python run_local.py --reinstall       # force a clean dependency reinstall
python run_local.py --help
```

## B. Docker Compose (PostgreSQL)

```bash
docker compose up --build        # first run builds images and installs npm packages
docker compose down              # stop; data stays in the "pgdata" volume
docker compose down -v           # stop and wipe the database
```

Starts PostgreSQL 16, the API with auto-reload, and the Vite dev server. Your local `backend/` and `frontend/` folders are mounted, so edits show up without rebuilding. The frontend's `node_modules` live in a Docker volume, so a Windows `node_modules` folder on your disk never clashes with the Linux one in the container.

Turn the simulator off: `SIMULATOR_ENABLED=false docker compose up` (PowerShell: `$env:SIMULATOR_ENABLED="false"; docker compose up`).

Only need the database? `docker compose up db`, then point `backend/.env` at it (see `backend/.env.example`) and use way A.

## C. Single production image

This is the root `Dockerfile` that Render deploys: it builds the React app and serves it from FastAPI on one port.

```bash
docker build -t sourcesense .
docker run --rm -p 8000:8000 sourcesense      # dashboard + API on http://localhost:8000
```

---

## Where data comes from

* **Built-in city simulator (on by default).** The backend starts `backend/city_sensors.py`, which posts **synthetic** readings for about 25 nodes every 3 seconds so the dashboard is never empty. Simulated nodes are the named Powai (Mumbai) nodes the script creates; all except the judge demo node use the bandwidth-saver upload rule. Turn it off with `--no-sim` or `SIMULATOR_ENABLED=false`.
* **Your ESP32.** Point the firmware's server URL at `http://<your-computer's-LAN-IP>:8000/api/v1/readings`. The API listens on all interfaces, so a device on the same Wi-Fi can reach it. Allow port 8000 through your firewall if needed.
* **Manual test readings.** With the stack running: `cd backend && .venv/bin/python test_sensor.py --type construction_dust --pm10 250` (Windows: `.venv\Scripts\python test_sensor.py ...`).
* **Recorded field data.** `cd backend && .venv/bin/python seed.py` loads `seed_data/real_data_2026_08_06.csv`.

## Configuration

Everything works with no configuration. To change settings, copy `backend/.env.example` to `backend/.env` and edit it. Main settings:

| Variable | Default | Meaning |
|---|---|---|
| `DATABASE_URL` | `sqlite+aiosqlite:///./sourcesense.db` | Async database URL (`postgresql+asyncpg://...` for Postgres) |
| `SYNC_DATABASE_URL` | `sqlite:///./sourcesense.db` | Sync URL used by `seed.py` |
| `SIMULATOR_ENABLED` | `true` | Start the synthetic city simulator with the API |
| `SIMULATOR_INTERVAL_S` | `3` | Seconds between simulator cycles |
| `CORS_ORIGINS` | `["http://localhost:5173","http://localhost:3000"]` | Allowed dashboard origins (`run_local.py` sets this for you) |
| `TWILIO_*`, `SMTP_*` | empty | Alert channels, skipped when empty |

The frontend reads `VITE_API_URL` and `VITE_WS_URL`. In dev mode they default to `http://localhost:8000` and `ws://localhost:8000`; in the production image the dashboard calls the API on the same origin.

## Running the tests

```bash
cd backend
.venv/bin/python -m pytest -q          # Windows: .venv\Scripts\python -m pytest -q
cd ../frontend
npm run lint && npm run build
```

## Troubleshooting

| Symptom | Fix |
|---|---|
| `Port 8000 is already in use` | Another backend is still running (an old terminal or `docker compose`). Stop it, or use `--api-port`. |
| `Node.js ... is too old for Vite` | Install Node.js 22 LTS from https://nodejs.org. |
| `python` not found on Windows | Install Python from https://www.python.org/downloads/ and tick "Add python.exe to PATH". |
| Dashboard loads but shows no data | Check the `[api]` log for errors and that the simulator is on, or send a test reading. |
| `InconsistentVersionWarning` from scikit-learn at startup | `backend/app/ml/model.pkl` was saved with scikit-learn 1.4.2. It still loads; retrain or pin scikit-learn to silence it. |
| Strange `npm` errors after switching between Docker and native runs | `python run_local.py --reinstall` |
| Start from an empty database | Stop the app and delete `backend/sourcesense.db` (way A) or run `docker compose down -v` (way B). |
