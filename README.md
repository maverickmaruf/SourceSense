<div align="center">

# 🌿 SourceSense 

### Enterprise-Grade IoT Air Quality Monitoring & Autonomous Pollution Remediation Platform

[![CI](https://github.com/maverickmaruf/SourceSense/actions/workflows/ci.yml/badge.svg)](https://github.com/maverickmaruf/SourceSense/actions/workflows/ci.yml)
[![FastAPI](https://img.shields.io/badge/Backend-FastAPI-009688?style=for-the-badge&logo=fastapi)](https://fastapi.tiangolo.com/)
[![React](https://img.shields.io/badge/Frontend-React_+_Vite-61DAFB?style=for-the-badge&logo=react)](https://reactjs.org/)
[![Three.js](https://img.shields.io/badge/3D_Twin-Three.js-black?style=for-the-badge&logo=three.js)](https://threejs.org/)
[![Python](https://img.shields.io/badge/Python-3.11-3776AB?style=for-the-badge&logo=python)](https://python.org/)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow?style=for-the-badge)](./LICENSE)

> **Sense → Understand → Act** — A full-stack, AI-powered platform that ingests real IoT environmental data, detects pollution sources, and autonomously triggers suppression hardware before dust levels reach dangerous thresholds.

</div>

---

## 📌 Table of Contents

- [What is SourceSense?](#-what-is-sourcesense)
- [Key Features at a Glance](#-key-features-at-a-glance)
- [System Architecture](#-system-architecture)
- [Edge Hardware & TinyML Firmware](#-edge-hardware--tinyml-firmware)
- [Technology Stack](#-technology-stack)
- [Quick Start](#-quick-start)
- [Local Development Setup](#-local-development-setup)
- [API Reference](#-api-reference)
- [Machine Learning Pipeline](#-machine-learning-pipeline)
- [Data Quality & Sensor Validation](#-data-quality--sensor-validation)
- [Edge Firmware (ESP32)](#-edge-firmware-esp32)
- [Project Structure](#-project-structure)
- [Running Tests](#-running-tests)
- [Configuration & Environment Variables](#-configuration--environment-variables)

---

## 🌍 What is SourceSense?

SourceSense is a fully integrated, enterprise-grade air quality monitoring system designed for urban construction sites and industrial environments. It goes far beyond a simple dashboard — it is an **autonomous remediation engine**.

**The Problem:** Urban construction sites generate dangerous levels of PM2.5 and PM10 particulate matter. Manual monitoring is too slow, too expensive, and too unreliable to prevent health hazards effectively.

**The Solution:** SourceSense deploys a network of IoT sensor nodes across the site. Each node continuously monitors air quality, identifies the pollution source using AI, and automatically triggers suppression hardware (water sprinklers, foggers, ventilation fans) in real time — all without requiring a human to act.

---

## ✨ Key Features at a Glance

| Feature | Description |
|---|---|
| 📡 **Real-Time Telemetry** | Continuous 5s live streaming from the physical ESP32 node + WebSocket updates across all nodes |
| 🔬 **Physical Node Live Views** | Dedicated `Array View`, `Live Packet Stream`, and `ESP32 Pin & ADC` diagnostics exclusively for the hardware node |
| 🗺️ **Interactive Site Map** | Geospatial canvas with color-coded status halos (Green/Amber/Red) per sensor node |
| 🤖 **Autonomous Action Engine** | 4-state node machine (`NORMAL`, `PENDING_ACTION`, `ACTIVE`, `FAULT`) with smart threshold logic |
| 🛡️ **Safety Interlock System** | Automatically disables all actuators if hardware faults are detected — zero rogue operations |
| 🧊 **3D Digital Twin (WebGL)** | Live Three.js 3D simulation of hardware with synchronized particle emitters during active remediation |
| 🧠 **Edge TinyML + Cloud ML** | 7-feature Random Forest classifies 7 sources (`construction_dust`, `vehicle_combustion`, `waste_burning`, `industrial_emissions`, `humid_haze`, `regional_haze`, `clean`) on both ESP32 (`model.h`) and FastAPI (`model.pkl`) |
| 💧 **Humidity-Corrected AQI** | Applies Laulainen/Chakrabarti hygroscopic growth correction before computing CPCB-standard AQI |
| 🎛️ **Simulation Suite & Fault Injection** | Manual override panel with a live data injection slider to demonstrate any system state on demand |
| 📏 **Validation page** | Upload a reference-station CSV (CPCB/MPCB, DoE, OpenAQ) and see the node's bias, MAE, RMSE, R² and slope against it, checked against US EPA PM2.5 sensor targets |
| 🧪 **Impact page (box test)** | Record control and action runs; each run's PM2.5 decay is fitted (k, half-life) and the clearing speed-up is reported with the number of runs |
| 📊 **CSV Data Export** | One-click historical telemetry and event log export for compliance reporting |
| 🔔 **Automated Alerts** | SMS, WhatsApp, and Email alert dispatch via Twilio & SMTP when thresholds are crossed |

---

## 🏗️ System Architecture

```
┌─────────────────────────────────────────────────────────────────────┐
│  Physical Edge Node (Single ESP32 + PMS7003 + DHT22 + MQ2/7/135)    │
│  · On-device 7-feature TinyML inference (model.h), sensing only     │
│  · HTTP POST /api/v1/readings every 5 s                             │
└──────────────────────────────┬──────────────────────────────────────┘
                               │ HTTP POST
┌──────────────────────────────▼──────────────────────────────────────┐
│  FastAPI Backend (Python 3.11+)                                     │
│  ┌─────────────┐  ┌─────────────────┐  ┌────────────────────────┐  │
│  │ Ingest POST │→ │   Validation    │→ │   Processing Pipeline  │  │
│  │ /readings   │  │  · PM10 zero    │  │  · Humidity Correction │  │
│  └─────────────┘  │  · RH glitch    │  │  · CPCB AQI Calc       │  │
│                   │  · TS gap check │  │  · 7-Feature RF Model  │  │
│                   │  · MQ channels  │  │  · Relay Trigger Logic │  │
│                   └─────────────────┘  └────────────────────────┘  │
│  ┌──────────────────────────────────────────────────────────────┐   │
│  │  WebSocket /ws/live/{node_id}  — streams live telemetry      │   │
│  └──────────────────────────────────────────────────────────────┘   │
└──────────────────────────────┬──────────────────────────────────────┘
                               │
┌──────────────────────────────▼──────────────────────────────────────┐
│  SQLite / PostgreSQL Database                                       │
│  Tables: nodes | readings (quality_flags JSONB) | events | alerts   │
└──────────────────────────────┬──────────────────────────────────────┘
                               │
┌──────────────────────────────▼──────────────────────────────────────┐
│  React + Vite Frontend                                              │
│  Dashboard (Physical Live Views) | Nodes | Event Log | Simulation   │
└─────────────────────────────────────────────────────────────────────┘
```

---

## 🔌 Edge Hardware & TinyML Firmware

The physical hardware node (`node_id = 30`) runs on a single **ESP32** (`edge_device/EdgeNode/EdgeNode.ino`, plus a low-bandwidth variant in `edge_device/EdgeNode_BandwidthSaver/`; see [edge_device/README.md](edge_device/README.md)) with an orthogonal 3-MQ gas array, optical dust sensor, and temperature/humidity sensor:

| Component | ESP32 Pin / Bus | Details |
|---|---|---|
| **MQ-2** (Smoke / LPG / Combustibles) | `GPIO 34` (ADC1) | 12-bit `ADC_11db`, normalized to 10-bit (`raw / 4.0`) + EMA filter |
| **MQ-7** (Carbon Monoxide) | `GPIO 35` (ADC1) | 12-bit `ADC_11db`, normalized to 10-bit (`raw / 4.0`) + EMA filter |
| **MQ-135** (VOCs / NH₃ / Air Quality) | `GPIO 32` (ADC1) | 12-bit `ADC_11db`, normalized to 10-bit (`raw / 4.0`) + EMA filter |
| **DHT22** (Temp & Humidity) | `GPIO 4` | Ambient temperature (°C) and relative humidity (%) |
| **PMS7003** (PM1.0 / PM2.5 / PM10) | `UART2` (`RX=16`, `TX=17`) | 9600 baud continuous non-blocking frame parser with checksum verification |

To retrain the 7-feature Random Forest model and regenerate the ESP32 C++ header (written to `edge_device/EdgeNode/model.h` and `edge_device/EdgeNode_BandwidthSaver/model.h`):

```bash
cd backend
python export_tinyml.py
```

---

## 🛠️ Technology Stack

| Layer | Technology |
|---|---|
| **Edge Firmware** | ESP32 Arduino C++, TinyML (`Eloquent::ML::Port::RandomForest` in `model.h`) |
| **Frontend** | React 19, Vite, Recharts, Lucide Icons, React Router |
| **3D Simulation** | Three.js, React Three Fiber, @react-three/drei |
| **Mapping** | Leaflet, React-Leaflet, MapLibre GL |
| **Backend** | FastAPI, Python 3.11+, SQLAlchemy (Async), Pydantic v2 |
| **Database** | SQLite (dev) / PostgreSQL 16 (production) |
| **AI/ML** | scikit-learn (`RandomForestClassifier`, 120 trees, 7 features), autoregressive forecasting |
| **Real-Time** | WebSockets (FastAPI native) + 3s physical-node live polling fallback |
| **Alerts** | Twilio SMS/WhatsApp, SMTP Email |
| **DevOps** | Docker, Docker Compose, GitHub Actions CI |

---

## 🚀 Quick Start

One command starts the API and the dashboard. Full guide, options and troubleshooting: **[docs/LOCAL_SETUP.md](docs/LOCAL_SETUP.md)**.

**Without Docker** (needs Python 3.10+ and Node.js 22 LTS; uses a local SQLite file):

```bash
# 1. Clone the repository
git clone https://github.com/maverickmaruf/SourceSense.git
cd SourceSense
python run_local.py        # or double-click start.bat (Windows) / ./start.sh (macOS, Linux)
```

**With Docker** (PostgreSQL, same database as production):

```bash
docker compose up --build
```

| Service | URL |
|---|---|
| 🖥️ **Frontend Dashboard** | http://localhost:5173 |
| ⚙️ **Backend API** | http://localhost:8000 |
| 📖 **Interactive API Docs** | http://localhost:8000/docs |

The backend starts a built-in **synthetic** city simulator so the dashboard has live data. Turn it off with `python run_local.py --no-sim` or `SIMULATOR_ENABLED=false`. To send real data, point the ESP32 at `http://<your-LAN-IP>:8000/api/v1/readings`.

---

## 💻 Local Development Setup

`run_local.py` installs dependencies into `backend/.venv` and `frontend/node_modules` (only when they change), runs the API with auto-reload and Vite with hot reload, and stops both on Ctrl+C. To run the pieces by hand instead:

```bash
# Backend
cd backend
python -m venv .venv && .venv/bin/pip install -r requirements.txt   # Windows: .venv\Scripts\pip
.venv/bin/python -m uvicorn app.main:app --reload                   # http://localhost:8000
.venv/bin/python seed.py                                            # optional: load recorded field data

# Frontend (second terminal)
cd frontend
npm ci
npm run dev                                                         # http://localhost:5173
```

Configuration is optional: copy `backend/.env.example` to `backend/.env` to change the database, simulator or alert settings.

---

## 📡 API Reference

| Endpoint | Method | Description |
|---|---|---|
| `/api/v1/readings` | `POST` | Ingest a sensor reading from a hardware node |
| `/api/v1/readings` | `GET` | List readings (filter by `node_id`, `limit`) |
| `/api/v1/nodes` | `GET` | List all registered sensor nodes |
| `/api/v1/nodes` | `POST` | Register a new node |
| `/api/v1/nodes/{id}` | `PATCH` | Update node config (name, thresholds, calibration) |
| `/api/v1/nodes/{id}` | `DELETE` | Deactivate a node |
| `/api/v1/events` | `GET` | List suppression event log |
| `/api/v1/export/csv?node_id=&date_from=&date_to=` | `GET` | Every stored reading, all 41 columns (hardware values first, then everything the server derived), oldest first, streamed with no row cap; dates are inclusive |
| `/api/v1/export/summary?node_id=` | `GET` | How many readings are stored for a node and the time span they cover |
| `/api/v1/forecast/{node_id}` | `GET` | Damped-trend PM10 outlook (10/20/30 min) for a node, bounded so a small rise cannot explode |
| `/api/v1/validation/reference-comparison` | `POST` | Compare a node with reference-station rows (bias, MAE, RMSE, R², slope) |
| `/api/v1/impact/runs` | `GET` / `POST` | List or start box-test runs (control vs action) with decay fits |
| `/api/v1/impact/runs/{id}/action` · `/stop` | `POST` | Mark when the mitigation started / end a run (admin) |
| `/api/v1/classifier/retrain` | `POST` | Retrain the RF model with new labelled data |
| `/ws/live/{node_id}` | `WS` | Live packet stream: the newest reading on connect, then one message per new packet in arrival order with every stored field (nothing skipped during bursts or backlog flushes) |

Full interactive documentation available at: **`http://localhost:8000/docs`**

---

## 🧠 Machine Learning Pipeline

### Pollution Source Classification

**Model:** `RandomForestClassifier` (scikit-learn, 120 trees) in `backend/app/ml/model.pkl`, with a compact 30-tree copy from the same rows exported to `edge_device/EdgeNode/model.h`.

**Feature Vector (7 features):**
| Feature | Description |
|---|---|
| `PM10 / PM2.5 ratio` | Dust coarseness indicator (`-1` sentinel if PM2.5 = 0) |
| `PM2.5`, `PM10` | Optical particulate matter readings (µg/m³) |
| `MQ2` | Smoke, LPG & combustible hydrocarbons (raw 10-bit ADC `0–1023`, not calibrated to ppm) |
| `MQ7` | Carbon monoxide / vehicle exhaust (raw 10-bit ADC `0–1023`, not calibrated to ppm) |
| `MQ135` | VOCs, ammonia & air quality index gases (raw 10-bit ADC `0–1023`, not calibrated to ppm) |
| `Humidity_Percent` | Effective relative humidity after validation |

*(Legacy 7-MQ channels `MQ4`, `MQ6`, `MQ8`, `MQ131` remain `Optional` in `SensorPayload` for historical CSV compatibility.)*

**Predicted Labels (7 classes):**
| Label | Pollution Signature |
|---|---|
| `construction_dust` | High PM10/PM2.5 ratio, elevated coarse PM10, low CO (`MQ7`) and low `MQ2`/`MQ135` |
| `vehicle_combustion` | Very high CO (`MQ7`), elevated `MQ2`, fine `PM2.5` dominant |
| `waste_burning` | Very high `MQ2` (dense smoke) + high `MQ135` (VOCs), mixed PM |
| `industrial_emissions` | Extreme `MQ135` (NH₃/VOCs), high `PM2.5`, moderate `MQ2`/`MQ7` |
| `humid_haze` | High RH (`85–100%`), fine PM dominant, low gas readings across all 3 MQs |
| `regional_haze` | High fine PM (PM2.5 ≥ 30) with all 3 MQs at background and RH < 85 %: city-wide haze, no local source |
| `clean` | Low PM and low gas across `MQ2`, `MQ7`, and `MQ135` |

If the top class probability is below 0.30 the classifier returns `unknown` and no actuator is driven.

> **Training data:** public open data plus real Dhaka air-quality data (`backend/app/ml/reference_data/`, sources and licenses in `SOURCES.md`): 48,759 real hourly PM2.5 values from the US Embassy Dhaka monitor (OpenAQ archive, 2019–2025), seasonal Dhaka PM2.5/PM10 ratios from the Bangladesh DoE CAMS report 2018–2023, and a CO-sensor response law fitted on the UCI Air Quality data set. Each row's PM is a real Dhaka hour; gas-sensor values are generated around those numbers because no public MQ data set labelled by source exists. Held-out result: 85 % accuracy, macro F1 0.85, on rows whose PM comes from 2023–2025 hours (training used 2019–2022); see `backend/app/ml/model_card.json`. It has not yet been validated against labelled recordings from the node, so the model card says `unvalidated`. Retrain with `python -m app.ml.train_classifier` (or `python export_tinyml.py` to also rebuild `model.h`).

**Retrain with your own data:**
```bash
curl -X POST http://localhost:8000/api/v1/classifier/retrain \
  -H "Content-Type: application/json" \
  -d '{"labelled_data": [{"pm2_5": 17, "pm10": 139, "humidity_percent": 58, "mq2": 210, "mq7": 110, "mq135": 160, "label": "construction_dust"}]}'
```

### Decision Pipeline (per reading)
```
1. Validate      : quality flags (failed reads, RH glitches, gaps)
2. Sensor trust  : 0–100 score; -5 per quality flag, -20 for a PM10 step
                   > 600 µg/m³ between consecutive readings, +2 recovery per clean reading
3. Classify      : 7-feature RandomForest → source label + confidence
4. Persist event : the same pollution source at AQI ≥ 101 for 5 min without a
                   break (the simulated judge demo node
                   skips this wait); a different or unknown source, AQI
                   ≤ 100 or going offline (10 s of silence; 3 min for a
                   bandwidth-saver node) restarts the timer. An action
                   runs only when all conditions are met.
                   Dashboard wording: AQI ≤ 100 always shows the class
                   "Moderate Clean" and "Monitoring" (the stored label stays
                   the model's); above 100, "Analysing" under 80% confidence,
                   else "Monitoring" with the conditions it waits for;
                   "Taking action" while an action is dispatched
5. Plan action   : cloud playbook (services/ai/actions.py) picks an action per
                   source class and situation (AQI severity, PM10 trend,
                   time of day, humidity); no action while AQI ≤ 100
                     construction_dust    → SPRAY (dust suppression order)
                     vehicle_combustion   → TRAFFIC_ADVISORY
                     waste_burning        → FIRE_DISPATCH
                     industrial_emissions → INDUSTRY_INSPECTION
                     humid_haze           → HEALTH_ADVISORY
                     regional_haze        → HEALTH_ADVISORY
                     anything else        → NONE
6. Safety gate   : source confidence < 70% or sensor trust < 80% → held; MANUAL mode → awaits
                   operator approval; AUTONOMOUS → dispatched to the action log;
                   SIMULATION → dispatched and flagged as simulated.
                   The edge node has no actuator: nothing is switched on-site.
```

---

## 🔬 Data Quality & Sensor Validation

The validation engine catches known hardware failure modes before data enters the pipeline.

| Rule | Trigger | Flag Applied | Effect |
|---|---|---|---|
| PM10 isolated zero | PM10=0 while previous was non-zero | `pm10: failed_read` | Stored as NULL, excluded from AQI |
| PM dual-zero (warmup) | PM1=PM2.5=0 within first 5 min | `pm_dual: possible_warmup` | UI shows "warming up" badge |
| PM dual-zero (below detection) | PM1=PM2.5=0 after 5 min | `pm_dual: below_detection` | Classifier uses PM10 + gas only |
| Humidity glitch | RH < 10% or > 100% | `humidity: sensor_glitch` | Previous valid RH substituted |
| MQ channel zero | Any MQx = 0 | `mq{x}: failed_read` | Classifier does not judge the source; reason shown |
| Timestamp gap | Gap > 10 minutes | `timestamp: logging_gap` | Gap duration logged in event |
| No PM data | Device sends PM2.5 and PM10 as `null` (no fresh PMS7003 frame) | `pm: no_data` | No AQI; classifier abstains; no action |
| No humidity / temperature | Device sends `null` (DHT22 read failed) | `humidity: no_data`, `temperature: no_data` | Last valid RH used for correction; with none, a no-humidity twin of the synthetic model classifies |

**Humidity correction (kappa-Köhler, Crilley et al. 2018, AMT 11, 709–720):**
```
GF(RH)       = 1 + (κ / 1.65) / (100/RH − 1)      RH capped at 90 %
PM_corrected = PM_raw / GF(RH)                     never above PM_raw
```
Wet particles make optical sensors read high, so the correction can only lower PM.
`κ` is the node's `calib_a` (default 0.33, a literature value until the node is
co-located with a reference monitor). `calib_b` is no longer used. Earlier versions
used `PM_raw / (1 − a·(RH/100)^b)`, which inflated every reading by 40–48 %.

**AQI bands:** CPCB lists bands like 0–30 and 30.1–60. Corrected values have two
decimals, so a value such as 30.05 is scored at the floor of the next band (51)
instead of falling through to 500.

**When the classifier does not name a source** it now says why, in the action
reason: a saturated MQ channel (ADC at 1023, output above the ESP32 input range),
no usable MQ channel at all, PM or gas values outside the training range, a vote
below the abstain threshold, or a "clean" vote while PM is high. An MQ channel
that reads 0 (or failed) is left out: a twin forest trained without that column
votes and the action reason names the missing sensor. Readings outside
the training ranges are not classified until labelled sessions from the node are
recorded and the model is retrained (`python -m app.ml.train_real`).

---

## 📁 Project Structure

```
SourceSense/
├── backend/
│   ├── app/
│   │   ├── main.py                  # FastAPI app + lifespan events
│   │   ├── config.py                # Environment variable settings
│   │   ├── database.py              # Async SQLAlchemy engine & session
│   │   ├── ml/
│   │   │   ├── model.pkl            # Trained 7-feature RandomForest model
│   │   │   └── train_classifier.py  # 7-feature training rows from reference data + training
│   │   ├── models/                  # ORM models (node, reading, event, alert)
│   │   ├── schemas/                 # Pydantic v2 schemas (3-MQ + optional legacy MQs)
│   │   ├── routers/                 # API route handlers
│   │   └── services/
│   │       ├── ai/                  # Sensor trust, forecasting, optimizer, safety gate
│   │       ├── validator.py         # Sensor data quality checks
│   │       ├── humidity_correction.py
│   │       ├── aqi_calculator.py    # CPCB AQI standard implementation
│   │       ├── classifier.py        # 7-feature Random Forest source classifier
│   │       ├── relay_logic.py       # Actuator trigger decisions
│   │       ├── event_manager.py     # Event persistence state machine
│   │       ├── alert_dispatcher.py  # SMS / WhatsApp / Email alerts
│   │       └── ai/                  # Sensor trust, forecast, optimizer, safety gate
│   ├── app/ml/train_classifier.py   # Training rows from public + real Dhaka data, 7-feature model
│   ├── export_tinyml.py             # Ports the model to C++ for the ESP32
│   ├── seed_data/
│   │   └── real_data_2026_08_06.csv # 31 rows of real-world sensor data
│   ├── export_tinyml.py             # Retrains 7-feature RF & exports model.h to both sketches
│   ├── city_sensors.py              # Multi-node city telemetry simulator
│   ├── seed.py                      # Database seeder + quality report generator
│   ├── mock_sensor.py               # Simulated scenario runner
│   ├── requirements.txt
│   ├── Dockerfile
│   └── tests/
│       ├── unit/                    # Validator, AQI, relay, humidity, AI/classifier tests
│       └── integration/             # 31-row CSV end-to-end pipeline test
├── frontend/
│   └── src/
│       ├── components/              # AQIBadge, LiveReadingsCard (with physical live views), NodeMap, etc.
│       ├── pages/
│       │   ├── Dashboard.jsx        # Main command center view
│       │   ├── NodeManagement.jsx   # Node config & calibration
│       │   ├── EventLog.jsx         # Suppression event timeline
│       │   ├── JudgeView.jsx        # Simulation & Diagnostics Suite
│       │   └── ExternalSystems.jsx  # External Systems & Integration Hub
│       ├── hooks/
│       │   └── useWebSocket.js      # Live data WebSocket hook
│       └── utils/
│           ├── api.js               # REST API client
│           ├── aqiColors.js         # AQI color scale mapping
│           └── csvExport.js         # Legacy in-browser CSV helper (the dashboard now downloads the full record from the server)
├── edge_device/
│   ├── EdgeNode/                    # Main ESP32 firmware sketch (sensing only)
│   │   ├── EdgeNode.ino             # Sensors, on-device inference, Wi-Fi upload
│   │   └── model.h                  # RandomForest exported by backend/export_tinyml.py
│   └── EdgeNode_BandwidthSaver/     # Low-bandwidth variant of the same sketch
├── .github/workflows/ci.yml         # Backend tests + frontend lint/build on every push/PR
├── docker-compose.yml
├── features.md
└── README.md
```

---

## 🔌 Edge Firmware (ESP32)

The main firmware sketch is `edge_device/EdgeNode/EdgeNode.ino` (the Arduino IDE requires the sketch to sit in a folder of the same name). `edge_device/EdgeNode_BandwidthSaver/` is the same code with `BANDWIDTH_SAVER 1`; see [edge_device/README.md](edge_device/README.md).

- **Board:** ESP32 (Arduino core `esp32:esp32`)
- **Sensors:** MQ-2 (GPIO34), MQ-7 (GPIO35), MQ-135 (GPIO32), PMS7003 (UART2 RX16/TX17), DHT22 (GPIO4)
- **Actuators:** none. The node only senses; every mitigation action is decided and dispatched by the cloud playbook (`backend/app/services/ai/actions.py`)
- **Libraries:** `DHT sensor library` and `Adafruit Unified Sensor`
- **Cadence:** posts a reading to `/api/v1/readings` every 5 s and runs the exported RandomForest on-device

To regenerate `model.h` after retraining:
```bash
cd backend
python export_tinyml.py   # writes model.h into both sketch folders
```

---

## 🧪 Running Tests

```bash
cd backend
pip install -r requirements.txt
pytest tests/ -v
```

**Test Suites (126 tests total):**
```
tests/unit/test_ai_services.py            45  # Classifier, 3-MQ schema, trust, forecast, optimizer, safety gate
tests/unit/test_validator.py              16  # Data quality flags & MQ/PM checks
tests/unit/test_actions.py                14  # Cloud action playbook per source class and situation
tests/unit/test_humidity_correction.py    10  # Laulainen/Chakrabarti RH correction
tests/unit/test_aqi.py                     9  # CPCB AQI sub-index & category calculations
tests/unit/test_relay.py                   6  # Trigger delay & safety interlocks
tests/unit/test_train_real.py              6  # Held-out evaluation on labelled sessions
tests/unit/test_payload_timestamp.py       3  # Device timestamp handling
tests/integration/test_ingestion.py        9  # 31-row real CSV end-to-end pipeline
tests/integration/test_label_sessions_api.py 6  # Label session API
tests/integration/test_ingest_actions.py   2  # Ingest -> action plan end to end
```

### Continuous Integration

`.github/workflows/ci.yml` runs on every push to `main` and every pull request:

| Job | What it checks |
|---|---|
| Backend | `pip install -r backend/requirements.txt` then `pytest` on Python 3.11 (same as the Docker image) |
| Frontend | `npm ci`, `npm run lint` (oxlint) and `npm run build` (Vite) on Node 22 |

---

## ⚙️ Configuration & Environment Variables

Copy `.env.example` to `.env` inside the `backend/` folder and configure:

```bash
# Database
DATABASE_URL=sqlite+aiosqlite:///./sourcesense.db

# Alert Channels (optional — gracefully skipped if not set)
TWILIO_ACCOUNT_SID=ACxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
TWILIO_AUTH_TOKEN=your_auth_token
TWILIO_FROM_NUMBER=+1xxxxxxxxxx
TWILIO_WHATSAPP_FROM=whatsapp:+1xxxxxxxxxx

SMTP_HOST=smtp.gmail.com
SMTP_PORT=587
SMTP_USER=your@gmail.com
SMTP_PASSWORD=your_app_password
ALERT_EMAIL_TO=recipient@example.com
```

### Security keys (set both on any public deployment)

| Variable | Protects | When unset |
|---|---|---|
| `DEVICE_KEYS` | `POST /api/v1/readings`. Comma-separated `node_id:key` pairs, e.g. `30:3f9c...`; `*:key` works for any node. The ESP32 sends its key as `X-Device-Key` (see `edge_device/README.md`). | Uploads are accepted without a key (local development only). |
| `ADMIN_API_KEY` | Creating, editing and removing nodes; labelled sessions; retraining. Sent as `X-Admin-Key`; enter it once in the dashboard's labelled-session panel. | Those actions are only accepted from localhost. |

Make a key with `python -c "import secrets; print(secrets.token_hex(24))"`.
`GET /health` reports whether device and admin checks are on. The built-in
simulator gets its own random key at every start, so it needs no setup.

---

<div align="center">

**SourceSense — Sense → Understand → Act**

*Source-aware air quality monitoring and response*

</div>
