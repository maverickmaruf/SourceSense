"""
SourceSense – City sensor simulator (Powai, Mumbai)
===================================================
Simulates 25 sensor nodes around Powai, Mumbai, plus a judge demo node and a
degraded unit. Each node has a distinct pollution profile (construction dust,
traffic, industry, waste burning, lake haze, clean background, a faulty sensor)
so every cloud action and safety check can be seen. Where Open-Meteo is
reachable, the PM values follow the real air quality at the node's location.

City nodes upload like the bandwidth-saver firmware: immediately while the
local AQI is above 100, otherwise one heartbeat every 2 minutes. The judge demo
node streams every cycle.

Run with:
    python city_sensors.py [--loop] [--interval 5]

Options:
    --loop          Keep sending readings continuously (default: send one full cycle)
    --interval N    Seconds between reading cycles (default: 5)
    --reset         Delete existing city nodes and recreate them
    --once          Send exactly one reading per node and exit
"""
import requests
import time
import random
import math
import argparse
import sys
from datetime import datetime, timedelta

import os
PORT = os.environ.get("PORT", "8000")
API_URL = f"http://127.0.0.1:{PORT}/api/v1"

# Keys for a server that requires them. The server passes its simulator a fresh
# per-process device key; ADMIN_API_KEY (if set) lets it create/update its nodes.
DEVICE_HEADERS = {"X-Device-Key": os.environ["SOURCESENSE_SIMULATOR_KEY"]} if os.environ.get("SOURCESENSE_SIMULATOR_KEY") else {}
ADMIN_HEADERS = {"X-Admin-Key": os.environ["ADMIN_API_KEY"]} if os.environ.get("ADMIN_API_KEY") else {}

# ─── Node definitions ─────────────────────────────────────────────────────────
# Powai, Mumbai: places around IIT Bombay (the InnovateX venue) with the kind of
# pollution each is known for. Coordinates are approximate street locations.
# Real PM2.5/PM10 for each point comes from Open-Meteo when it is reachable.
# 'aliases' are the old (Dhaka) names: an existing node is renamed in place so
# it keeps its id and history.
#
# Upload mode: every simulated city node runs like the bandwidth-saver firmware
# (send at once when local AQI > 100, else a heartbeat every 2 min). Only the
# judge demo node streams every cycle, like the physical node.

from app import node_catalog as cat
from app.services.aqi_calculator import calculate_aqi

CITY_NODES = [
    # Judge demo node: cycles through the pollution sources every 10 s
    {"name": cat.JUDGE_NODE_NAME, "aliases": list(cat.LEGACY_JUDGE_NAMES),
     "location_lat": cat.JUDGE_NODE_LAT, "location_lon": cat.JUDGE_NODE_LON, "zone": "Demo",
     "description": cat.JUDGE_NODE_DESCRIPTION, "control_mode": "AUTONOMOUS", "pm10_threshold": 100.0,
     "scenario": "judge_view_cycling", "calib_a": 0.33, "calib_b": 0.17, "skip_real_aqi": True,
     "upload_mode": "continuous"},

    # The physical ESP32 (node 30) is not simulated here.
    {"name": "Saki Vihar Road industrial estate", "aliases": ["Gazipur City"], "location_lat": 19.1123, "location_lon": 72.8899, "zone": "Industrial", "description": "Small engineering units and generator sets", "control_mode": "AUTONOMOUS", "pm10_threshold": 160.0, "scenario": "mixed_industrial", "calib_a": 0.35, "calib_b": 0.18},
    {"name": "Chandivali Farm Road workshops", "aliases": ["Tongi"], "location_lat": 19.1093, "location_lon": 72.8978, "zone": "Industrial", "description": "Fabrication workshops and diesel gensets", "control_mode": "AUTONOMOUS", "pm10_threshold": 155.0, "scenario": "mixed_industrial", "calib_a": 0.35, "calib_b": 0.18},
    {"name": "Vikhroli industrial area", "aliases": ["Narayanganj City"], "location_lat": 19.1092, "location_lon": 72.932, "zone": "Industrial", "description": "Manufacturing belt along LBS Marg", "control_mode": "AUTONOMOUS", "pm10_threshold": 165.0, "scenario": "mixed_industrial", "calib_a": 0.35, "calib_b": 0.18},
    {"name": "Kanjurmarg industrial estate", "aliases": ["Savar"], "location_lat": 19.1295, "location_lon": 72.9358, "zone": "Industrial", "description": "Warehouses and light industry", "control_mode": "AUTONOMOUS", "pm10_threshold": 160.0, "scenario": "mixed_industrial", "calib_a": 0.35, "calib_b": 0.18},
    {"name": "Bhandup West industrial belt", "aliases": ["Sreepur"], "location_lat": 19.1435, "location_lon": 72.9365, "zone": "Industrial", "description": "Industrial units near the LBS corridor", "control_mode": "AUTONOMOUS", "pm10_threshold": 160.0, "scenario": "mixed_industrial", "calib_a": 0.35, "calib_b": 0.18},
    {"name": "Marol MIDC", "aliases": ["Narsingdi"], "location_lat": 19.117, "location_lon": 72.878, "zone": "Industrial", "description": "MIDC industrial area, Andheri East", "control_mode": "AUTONOMOUS", "pm10_threshold": 165.0, "scenario": "mixed_industrial", "calib_a": 0.35, "calib_b": 0.18},
    {"name": "SEEPZ gate", "aliases": ["Manikganj"], "location_lat": 19.129, "location_lon": 72.874, "zone": "Industrial", "description": "Export zone gate, truck and bus traffic", "control_mode": "AUTONOMOUS", "pm10_threshold": 155.0, "scenario": "mixed_industrial", "calib_a": 0.35, "calib_b": 0.18},
    {"name": "Hiranandani Gardens tower site", "aliases": ["Tangail"], "location_lat": 19.1185, "location_lon": 72.9095, "zone": "Construction", "description": "High-rise construction, excavation and haul roads", "control_mode": "AUTONOMOUS", "pm10_threshold": 130.0, "scenario": "construction_dust", "calib_a": 0.33, "calib_b": 0.17},
    {"name": "JVLR metro works · Powai", "aliases": ["Mirpur (Eastern Housing & Pallabi)"], "location_lat": 19.1265, "location_lon": 72.914, "zone": "Construction", "description": "Metro Line 6 viaduct works on JVLR", "control_mode": "AUTONOMOUS", "pm10_threshold": 125.0, "scenario": "construction_dust", "calib_a": 0.33, "calib_b": 0.17},
    {"name": "Chandivali new towers", "aliases": ["Azimpur"], "location_lat": 19.112, "location_lon": 72.903, "zone": "Construction", "description": "Residential tower construction", "control_mode": "AUTONOMOUS", "pm10_threshold": 125.0, "scenario": "construction_dust", "calib_a": 0.33, "calib_b": 0.17},
    {"name": "Vikhroli West redevelopment", "aliases": ["Tejgaon Industrial Area"], "location_lat": 19.1155, "location_lon": 72.9235, "zone": "Construction", "description": "Slum redevelopment and demolition", "control_mode": "AUTONOMOUS", "pm10_threshold": 120.0, "scenario": "construction_dust", "calib_a": 0.33, "calib_b": 0.17},
    {"name": "Raheja Vihar site", "aliases": ["Kalyanpur"], "location_lat": 19.1105, "location_lon": 72.91, "zone": "Construction", "description": "Building construction and debris", "control_mode": "AUTONOMOUS", "pm10_threshold": 120.0, "scenario": "construction_dust", "calib_a": 0.33, "calib_b": 0.17},
    {"name": "Saki Naka junction", "aliases": ["Motijheel"], "location_lat": 19.1035, "location_lon": 72.8885, "zone": "Traffic", "description": "Congested junction on Andheri–Kurla Road", "control_mode": "AUTONOMOUS", "pm10_threshold": 120.0, "scenario": "vehicle_combustion", "calib_a": 0.28, "calib_b": 0.15},
    {"name": "JVLR–IIT market gate junction", "aliases": ["Hazaribagh"], "location_lat": 19.128, "location_lon": 72.9185, "zone": "Traffic", "description": "JVLR signal near IIT Bombay market gate", "control_mode": "AUTONOMOUS", "pm10_threshold": 120.0, "scenario": "vehicle_combustion", "calib_a": 0.28, "calib_b": 0.15},
    {"name": "LBS Marg · Kanjurmarg", "aliases": ["Mohakhali"], "location_lat": 19.129, "location_lon": 72.933, "zone": "Traffic", "description": "Arterial road with heavy bus and truck traffic", "control_mode": "AUTONOMOUS", "pm10_threshold": 125.0, "scenario": "vehicle_combustion", "calib_a": 0.28, "calib_b": 0.15},
    {"name": "Eastern Express Highway · Vikhroli", "aliases": ["Uttara (Sectors 10-14)"], "location_lat": 19.107, "location_lon": 72.936, "zone": "Traffic", "description": "Expressway traffic, heavy goods vehicles", "control_mode": "AUTONOMOUS", "pm10_threshold": 130.0, "scenario": "vehicle_combustion", "calib_a": 0.28, "calib_b": 0.15},
    {"name": "Marol Naka", "aliases": ["Khilgaon"], "location_lat": 19.1085, "location_lon": 72.88, "zone": "Traffic", "description": "Junction under the Metro Line 1", "control_mode": "AUTONOMOUS", "pm10_threshold": 120.0, "scenario": "vehicle_combustion", "calib_a": 0.28, "calib_b": 0.15},
    {"name": "Hiranandani Central Avenue", "aliases": ["Becharam Deuri (Old Dhaka)"], "location_lat": 19.117, "location_lon": 72.9065, "zone": "Traffic", "description": "Main commercial avenue, peak-hour queues", "control_mode": "AUTONOMOUS", "pm10_threshold": 115.0, "scenario": "vehicle_combustion", "calib_a": 0.28, "calib_b": 0.15},
    {"name": "Adi Shankaracharya Marg · Powai Lake", "aliases": ["Badda"], "location_lat": 19.1238, "location_lon": 72.903, "zone": "Traffic", "description": "Lake road between Powai and JVLR", "control_mode": "AUTONOMOUS", "pm10_threshold": 115.0, "scenario": "vehicle_combustion", "calib_a": 0.28, "calib_b": 0.15},
    {"name": "Kanjurmarg dumping ground", "aliases": ["Malibagh"], "location_lat": 19.1335, "location_lon": 72.9495, "zone": "Waste", "description": "Landfill edge, open waste burning reported", "control_mode": "AUTONOMOUS", "pm10_threshold": 165.0, "scenario": "waste_burning", "calib_a": 0.35, "calib_b": 0.18},
    {"name": "Filterpada waste lane", "aliases": ["Gabtoli"], "location_lat": 19.1355, "location_lon": 72.9215, "zone": "Waste", "description": "Uncollected waste, evening burning", "control_mode": "AUTONOMOUS", "pm10_threshold": 150.0, "scenario": "waste_burning", "calib_a": 0.35, "calib_b": 0.18},
    {"name": "Powai Lake shore", "aliases": ["Jatrabari"], "location_lat": 19.1275, "location_lon": 72.9045, "zone": "Lakefront", "description": "Humid lakefront, morning haze", "control_mode": "AUTONOMOUS", "pm10_threshold": 120.0, "scenario": "humid_haze", "calib_a": 0.33, "calib_b": 0.17},
    {"name": "Vihar Lake · forest edge", "aliases": ["Paltan"], "location_lat": 19.1495, "location_lon": 72.9035, "zone": "Green", "description": "Sanjay Gandhi National Park edge, background air", "control_mode": "AUTONOMOUS", "pm10_threshold": 100.0, "scenario": "clean", "calib_a": 0.33, "calib_b": 0.17},
    {"name": "Aarey Road open plots", "aliases": ["Bashundhara R/A"], "location_lat": 19.139, "location_lon": 72.889, "zone": "Construction", "description": "Open plots, wind-blown dust building up", "control_mode": "AUTONOMOUS", "pm10_threshold": 125.0, "scenario": "dust_storm_rising", "calib_a": 0.33, "calib_b": 0.17},
    {"name": "Kanjurmarg station (sensor fault)", "aliases": ["Banani"], "location_lat": 19.13, "location_lon": 72.939, "zone": "Traffic", "description": "Node with an intermittent PM10 fault, kept to show the trust check", "control_mode": "AUTONOMOUS", "pm10_threshold": 120.0, "scenario": "faulty_sensor", "calib_a": 0.28, "calib_b": 0.15},

    # Degraded device, for the node health view (no battery/solar on real hardware;
    # this simulated unit reports them to show what the health check flags)
    {"name": "Powai Plaza node (maintenance)", "aliases": ["ZZ - Faulty Node (Maintenance)"],
     "location_lat": 19.1205, "location_lon": 72.9060, "zone": "Maintenance",
     "description": "Degraded simulated unit: battery dying, solar panel offline, erratic PM readings",
     "control_mode": "MANUAL", "pm10_threshold": 120.0, "scenario": "faulty_device_degraded",
     "calib_a": 0.33, "calib_b": 0.17, "skip_real_aqi": True,
     "battery_level": 8.0, "is_solar_charging": False},
]



# ─── Sensor data generators per scenario ─────────────────────────────────────

def _jitter(val, pct=0.08):
    """Add ±pct% noise to a value."""
    return val * (1 + random.uniform(-pct, pct))


def _time_of_day_factor():
    """Returns a factor 0.6–1.4 based on current hour (peak: 8-10 AM, 5-7 PM)."""
    h = datetime.now().hour + datetime.now().minute / 60
    # Morning peak
    if 7 <= h <= 10:
        return 1.0 + 0.4 * math.exp(-((h - 8.5) ** 2) / 2)
    # Evening peak
    if 17 <= h <= 20:
        return 1.0 + 0.35 * math.exp(-((h - 18.5) ** 2) / 2)
    # Night / off-peak
    if 0 <= h <= 5:
        return 0.6
    return 0.9


def gen_construction_dust(t):
    """Node 1 – Active construction: high PM10, moderate CO, triggers SPRAY."""
    tod = _time_of_day_factor()
    pm10 = _jitter(185 * tod)          # µg/m³ — very elevated, Poor+
    pm25 = pm10 * _jitter(0.38)
    pm1_0 = pm25 * _jitter(0.55)
    return {
        "Temperature_C": _jitter(29.5),
        "Humidity_Percent": _jitter(62.0),
        "PM1.0": pm1_0, "PM2.5": pm25, "PM10": pm10,
        "MQ2": _jitter(210),            # LPG/smoke moderate (equipment)
        "MQ7": _jitter(180),            # CO from diesel equipment
        "MQ135": _jitter(160),
    }


def gen_vehicle_combustion(t):
    """Node 2 – Peak traffic: high CO (MQ7), fine PM dominates, advisory issued."""
    tod = _time_of_day_factor()
    pm25 = _jitter(95 * tod)           # Fine PM dominant → PM2.5 driving AQI
    pm10 = pm25 * _jitter(1.6)
    pm1_0 = pm25 * _jitter(0.7)
    return {
        "Temperature_C": _jitter(31.0),
        "Humidity_Percent": _jitter(55.0),
        "PM1.0": pm1_0, "PM2.5": pm25, "PM10": pm10,
        "MQ2": _jitter(350),            # Smoke very high
        "MQ7": _jitter(480),            # CO extremely elevated (diesel exhaust)
        "MQ135": _jitter(390),          # VOCs high
    }


def gen_waste_burning(t):
    """Node 3 – Garbage fire: MQ2 + MQ135 spike, mixed PM, fire control triggered."""
    # Simulate intermittent burn events (active ~40% of the time)
    is_burning = random.random() < 0.55
    base = 2.5 if is_burning else 0.4
    pm10 = _jitter(210 * base if is_burning else 65)
    pm25 = pm10 * _jitter(0.55)
    pm1_0 = pm25 * _jitter(0.65)
    return {
        "Temperature_C": _jitter(34.0 if is_burning else 30.0),
        "Humidity_Percent": _jitter(48.0),
        "PM1.0": pm1_0, "PM2.5": pm25, "PM10": pm10,
        "MQ2": _jitter(580 if is_burning else 160),   # Smoke extreme during fire
        "MQ7": _jitter(310 if is_burning else 100),
        "MQ135": _jitter(620 if is_burning else 150), # VOC/gas extreme
    }


def gen_humid_haze(t):
    """Node 4 – Coastal sea-haze: high humidity, moderate PM2.5, gas sensors low → No action."""
    pm25 = _jitter(68)
    pm10 = pm25 * _jitter(1.4)         # PM2.5 slightly drives AQI (Moderate)
    pm1_0 = pm25 * _jitter(0.75)
    return {
        "Temperature_C": _jitter(27.0),
        "Humidity_Percent": _jitter(88.0),  # Very high — sea humidity
        "PM1.0": pm1_0, "PM2.5": pm25, "PM10": pm10,
        "MQ2": _jitter(100),            # Gas sensors low (not combustion)
        "MQ7": _jitter(80),
        "MQ135": _jitter(90),
    }


def gen_clean(t):
    """Node 5 – BKC clean zone: all values low, AQI Good/Satisfactory → standby."""
    pm25 = _jitter(18)
    pm10 = pm25 * _jitter(1.8)
    pm1_0 = pm25 * _jitter(0.5)
    return {
        "Temperature_C": _jitter(28.5),
        "Humidity_Percent": _jitter(58.0),
        "PM1.0": pm1_0, "PM2.5": pm25, "PM10": pm10,
        "MQ2": _jitter(95),
        "MQ7": _jitter(70),
        "MQ135": _jitter(75),
    }


def gen_mixed_industrial(t):
    """Node 6 – Govandi industrial mix: combined construction + vehicle → elevated SPRAY."""
    tod = _time_of_day_factor()
    # Phase between construction (daytime) and vehicle (peak hours)
    is_construction_heavy = 8 <= datetime.now().hour <= 16
    pm10 = _jitter(155 * tod if is_construction_heavy else 110 * tod)
    pm25 = pm10 * _jitter(0.45 if is_construction_heavy else 0.60)
    pm1_0 = pm25 * _jitter(0.58)
    return {
        "Temperature_C": _jitter(30.5),
        "Humidity_Percent": _jitter(65.0),
        "PM1.0": pm1_0, "PM2.5": pm25, "PM10": pm10,
        "MQ2": _jitter(280),
        "MQ7": _jitter(260),            # Moderate CO from both sources
        "MQ135": _jitter(230),
    }


# Global faulty sensor state for Node 7
_node7_fault_cycle = 0

def gen_faulty_sensor(t):
    """Node 7 – Kurla station faulty: intermittent PM10 spikes (failed reads),
    sensor trust will drop → safety gate blocks intervention."""
    global _node7_fault_cycle
    _node7_fault_cycle += 1
    pm25 = _jitter(55)
    pm10_real = _jitter(85)
    pm1_0 = pm25 * _jitter(0.6)

    # Every 4th reading, inject an impossible PM10 spike (sensor fault)
    is_fault = (_node7_fault_cycle % 4 == 0)
    pm10 = pm10_real * random.uniform(12, 18) if is_fault else pm10_real

    return {
        "Temperature_C": _jitter(30.0),
        "Humidity_Percent": _jitter(61.0),
        "PM1.0": pm1_0, "PM2.5": pm25, "PM10": pm10,
        "MQ2": _jitter(175),
        "MQ7": _jitter(200),
        "MQ135": _jitter(165),
        "_is_fault": is_fault,          # internal marker (not sent to API)
    }


# Global rising dust level for Node 8
_dust_storm_pm10 = 40.0

def gen_dust_storm_rising(t):
    """Node 8 – Powai: slowly rising PM10 trend triggers forecast-based SPRAY
    before threshold is actually breached."""
    global _dust_storm_pm10
    # Slowly climb: +3 µg/m³ per reading, then reset after 80 readings (~7 min)
    _dust_storm_pm10 += _jitter(3.0, pct=0.3)
    if _dust_storm_pm10 > 220:
        _dust_storm_pm10 = 40.0   # Reset to simulate storm passing

    pm10 = _dust_storm_pm10
    pm25 = pm10 * _jitter(0.35)   # Coarse mineral dust — high ratio
    pm1_0 = pm25 * _jitter(0.45)
    return {
        "Temperature_C": _jitter(28.0),
        "Humidity_Percent": _jitter(52.0),
        "PM1.0": pm1_0, "PM2.5": pm25, "PM10": pm10,
        "MQ2": _jitter(140),
        "MQ7": _jitter(120),
        "MQ135": _jitter(130),
    }


_demo_state_index = 0
_demo_last_switch = datetime.now()

def gen_demo_alternating(t):
    global _demo_state_index, _demo_last_switch
    if (datetime.now() - _demo_last_switch).total_seconds() >= 8:
        _demo_state_index = (_demo_state_index + 1) % 8
        _demo_last_switch = datetime.now()

    if _demo_state_index == 0:
        # Clean - Good AQI
        return {
            "Temperature_C": _jitter(28.5), "Humidity_Percent": _jitter(58.0),
            "PM1.0": _jitter(8.0), "PM2.5": _jitter(18.0), "PM10": _jitter(32.0),
            "MQ2": _jitter(95), "MQ7": _jitter(70), "MQ135": _jitter(75)
        }
    elif _demo_state_index == 1:
        # Construction Dust - MODERATE AQI
        return {
            "Temperature_C": _jitter(29.5), "Humidity_Percent": _jitter(62.0),
            "PM1.0": _jitter(14.0), "PM2.5": _jitter(24.0), "PM10": _jitter(140.0),
            "MQ2": _jitter(220), "MQ7": _jitter(110), "MQ135": _jitter(160)
        }
    elif _demo_state_index == 2:
        # Construction Dust - HIGH AQI
        return {
            "Temperature_C": _jitter(29.5), "Humidity_Percent": _jitter(62.0),
            "PM1.0": _jitter(18.0), "PM2.5": _jitter(28.0), "PM10": _jitter(245.0),
            "MQ2": _jitter(290), "MQ7": _jitter(140), "MQ135": _jitter(210)
        }
    elif _demo_state_index == 3:
        # Vehicle Combustion - MODERATE AQI
        return {
            "Temperature_C": _jitter(31.0), "Humidity_Percent": _jitter(55.0),
            "PM1.0": _jitter(35.0), "PM2.5": _jitter(50.0), "PM10": _jitter(160.0),
            "MQ2": _jitter(420), "MQ7": _jitter(500), "MQ135": _jitter(250)
        }
    elif _demo_state_index == 4:
        # Vehicle Combustion - SEVERE AQI
        return {
            "Temperature_C": _jitter(31.0), "Humidity_Percent": _jitter(55.0),
            "PM1.0": _jitter(50.0), "PM2.5": _jitter(75.0), "PM10": _jitter(290.0),
            "MQ2": _jitter(580), "MQ7": _jitter(780), "MQ135": _jitter(380)
        }
    elif _demo_state_index == 5:
        # Waste Burning - MODERATE AQI
        return {
            "Temperature_C": _jitter(34.0), "Humidity_Percent": _jitter(48.0),
            "PM1.0": _jitter(45.0), "PM2.5": _jitter(65.0), "PM10": _jitter(170.0),
            "MQ2": _jitter(500), "MQ7": _jitter(300), "MQ135": _jitter(400)
        }
    elif _demo_state_index == 6:
        # Waste Burning - SEVERE AQI
        return {
            "Temperature_C": _jitter(34.0), "Humidity_Percent": _jitter(48.0),
            "PM1.0": _jitter(75.0), "PM2.5": _jitter(110.0), "PM10": _jitter(320.0),
            "MQ2": _jitter(680), "MQ7": _jitter(480), "MQ135": _jitter(580)
        }
    else:
        # Humid Haze - High AQI (No Action Weather Event)
        return {
            "Temperature_C": _jitter(27.0), "Humidity_Percent": _jitter(92.0),
            "PM1.0": _jitter(70.0), "PM2.5": _jitter(95.0), "PM10": _jitter(135.0),
            "MQ2": _jitter(100), "MQ7": _jitter(80), "MQ135": _jitter(90)
        }


_faulty_device_call = 0

def gen_faulty_device_degraded(t):
    """Degraded hardware node — simulates critical battery, offline solar,
    erratic PM spikes and occasional NULL-like zeros to trigger health alerts."""
    global _faulty_device_call
    _faulty_device_call += 1
    # Every 5th reading send a crazy PM spike (simulating sensor brownout)
    if _faulty_device_call % 5 == 0:
        pm10 = random.uniform(400, 600)
        pm25 = random.uniform(300, 500)
    else:
        # Otherwise mostly fine-ish air but with heavy jitter noise
        pm10 = _jitter(45.0, pct=0.6)
        pm25 = _jitter(30.0, pct=0.6)
    pm10 = max(0, pm10)
    pm25 = max(0, pm25)
    return {
        "Temperature_C": _jitter(31.0, pct=0.3),
        "Humidity_Percent": _jitter(62.0, pct=0.3),
        "PM1.0": pm25 * _jitter(0.6, pct=0.4),
        "PM2.5": pm25,
        "PM10": pm10,
        "MQ2":  _jitter(180, pct=0.8),
        "MQ7":  _jitter(130, pct=0.8),
        "MQ135": _jitter(140, pct=0.8),
        "_is_fault": True,
    }


def gen_judge_view_cycling(t):
    """Judge View Node scenario — 100% barrier-free action generator.
    Transitions active AI action states every 10 seconds based on clock time:
      Slot 0 (00-10s): Construction Dust -> Sprinkling Water Mist Cannon [ON]
      Slot 1 (10-20s): Vehicle Combustion -> Traffic Re-routing Advisory [ON]
      Slot 2 (20-30s): Waste Burning -> Multi-Unit Fire Dispatch [ON]
    """
    import time
    slot = int(time.time() / 10) % 3

    if slot == 0:
        # Construction Dust - High PM10 -> SPRAY Mist Cannon
        return {
            "Temperature_C": _jitter(29.5), "Humidity_Percent": _jitter(58.0),
            "PM1.0": _jitter(25.0), "PM2.5": _jitter(42.0), "PM10": _jitter(270.0),
            "MQ2": _jitter(280), "MQ7": _jitter(130), "MQ135": _jitter(190)
        }
    elif slot == 1:
        # Vehicle Combustion - High MQ7 (CO), Moderate PM10 -> Traffic Advisory
        return {
            "Temperature_C": _jitter(31.5), "Humidity_Percent": _jitter(52.0),
            "PM1.0": _jitter(55.0), "PM2.5": _jitter(88.0), "PM10": _jitter(315.0),
            "MQ2": _jitter(410), "MQ7": _jitter(850), "MQ135": _jitter(310)
        }
    else:
        # Waste Burning - High MQ2, MQ135, PM2.5, PM10 -> Fire Control Dispatch
        return {
            "Temperature_C": _jitter(34.5), "Humidity_Percent": _jitter(45.0),
            "PM1.0": _jitter(82.0), "PM2.5": _jitter(125.0), "PM10": _jitter(345.0),
            "MQ2": _jitter(730), "MQ7": _jitter(380), "MQ135": _jitter(525)
        }


SCENARIO_GENERATORS = {
    "construction_dust": gen_construction_dust,
    "vehicle_combustion": gen_vehicle_combustion,
    "waste_burning":      gen_waste_burning,
    "humid_haze":         gen_humid_haze,
    "clean":              gen_clean,
    "mixed_industrial":   gen_mixed_industrial,
    "faulty_sensor":      gen_faulty_sensor,
    "dust_storm_rising":  gen_dust_storm_rising,
    "demo_alternating":   gen_demo_alternating,
    "faulty_device_degraded": gen_faulty_device_degraded,
    "judge_view_cycling": gen_judge_view_cycling,
}

SCENARIO_LABELS = {
    "construction_dust": "[CONSTR]  Construction Dust   -> SPRAY expected",
    "vehicle_combustion": "[TRAFFIC] Vehicle Combustion  -> Traffic advisory",
    "waste_burning":      "[FIRE]    Waste Burning       -> Fire control",
    "humid_haze":         "[HAZE]    Humid Sea-Haze      -> No action (weather)",
    "clean":              "[CLEAN]   Clean Air           -> Standby",
    "mixed_industrial":   "[INDUST]  Mixed Industrial    -> SPRAY (combined)",
    "faulty_sensor":      "[FAULT]   Faulty Sensor       -> Safety block",
    "dust_storm_rising":  "[STORM]   Dust Storm Rising   -> Forecast SPRAY",
    "demo_alternating":   "[DEMO]    Alternating States  -> Cycling all UI states",
    "judge_view_cycling": "[JUDGE]   Judge View Node     -> Barrier-free 10s Actions",
    "faulty_device_degraded": "[FAULT]   Degraded Hardware   -> Low Health Score",
}


# ─── Node management ──────────────────────────────────────────────────────────

def get_or_create_node(node_info: dict, reset: bool = False) -> int:
    """Find existing node by name or create it."""
    # Retry loop to wait for backend to boot
    max_retries = 10
    nodes = None
    for attempt in range(max_retries):
        try:
            nodes = requests.get(f"{API_URL}/nodes?active_only=false", timeout=30).json()
            break
        except Exception as e:
            if attempt < max_retries - 1:
                print(f"  Waiting for backend at {API_URL} (attempt {attempt+1}/{max_retries})...")
                time.sleep(2)
            else:
                print(f"  ERROR Cannot reach backend at {API_URL}: {e}")
                sys.exit(1)

    existing = next((n for n in nodes if n.get("name") == node_info["name"]), None)
    if existing is None:
        # An older name for the same node: rename it in place (keeps id and history)
        aliases = set(node_info.get("aliases") or [])
        existing = next((n for n in nodes if n.get("name") in aliases), None)

    create_payload = {
        "name":               node_info["name"],
        "location_lat":       node_info["location_lat"],
        "location_lon":       node_info["location_lon"],
        "zone":               node_info["zone"],
        "description":        node_info.get("description", ""),
        "pm10_threshold":     node_info.get("pm10_threshold", 60.0),
        "control_mode":       node_info.get("control_mode", "AUTONOMOUS"),
        "calib_a":            node_info.get("calib_a", 0.33),
        "calib_b":            node_info.get("calib_b", 0.17),
        "is_active":          True,
        "battery_level":      round(random.uniform(25.0, 100.0), 1),
        "is_charging":        random.choice([True, False]),
        "health_score":       round(random.uniform(70.0, 100.0), 1),
        "power_consumption_w":0.15,
    }

    if existing:
        res = requests.patch(f"{API_URL}/nodes/{existing['id']}", json=create_payload, headers=ADMIN_HEADERS, timeout=30)
        if res.status_code not in (200, 201):
            print(f"  ERROR Failed to update node {existing['id']}: {res.text}")
        return existing["id"]

    res = requests.post(f"{API_URL}/nodes", json=create_payload, headers=ADMIN_HEADERS, timeout=30)
    if res.status_code not in (200, 201):
        print(f"  ERROR Failed to create node: {res.text}")
        sys.exit(1)
    return res.json()["id"]


REAL_AQI_CACHE = {}

def get_real_aqi(lat, lon):
    key = f"{lat},{lon}"
    cache = REAL_AQI_CACHE.get(key)
    now = time.time()
    # Update cache every 15 minutes
    if cache is None or now - cache["ts"] > 900:
        try:
            res = requests.get(f"https://air-quality-api.open-meteo.com/v1/air-quality?latitude={lat}&longitude={lon}&current=pm10,pm2_5", timeout=2)
            if res.status_code == 200:
                data = res.json().get("current", {})
                if data.get("pm10") is not None and data.get("pm2_5") is not None:
                    REAL_AQI_CACHE[key] = {
                        "pm10": float(data["pm10"]),
                        "pm25": float(data["pm2_5"]),
                        "ts": now
                    }
                else:
                    REAL_AQI_CACHE[key] = {"pm10": None, "pm25": None, "ts": now}
            else:
                REAL_AQI_CACHE[key] = {"pm10": None, "pm25": None, "ts": now}
        except Exception:
            # Cache the failure so we don't hang every cycle
            REAL_AQI_CACHE[key] = {"pm10": None, "pm25": None, "ts": now}
            
    c = REAL_AQI_CACHE.get(key)
    if c and c["pm10"] is not None:
        return c["pm10"], c["pm25"]
    return None, None

# ─── Bandwidth-saver upload policy (same rules as EdgeNode_BandwidthSaver) ───
AQI_ALERT_THRESHOLD = 100      # above this, every sample is uploaded
CLEAR_SAMPLES_REQUIRED = 3     # consecutive OK samples before leaving alert mode
HEARTBEAT_S = 120              # otherwise one upload every 2 minutes

_saver_state: dict[int, dict] = {}


def should_upload(node_id: int, node_info: dict, payload: dict, now_s: float) -> tuple[bool, str]:
    """Decide like the bandwidth-saver firmware whether this sample is sent."""
    if node_info.get("upload_mode") == "continuous":
        return True, "continuous"
    st = _saver_state.setdefault(node_id, {"alert": False, "clear": 0, "last_up": None})
    aqi = calculate_aqi(pm2_5=payload.get("PM2.5"), pm10=payload.get("PM10")).get("aqi")
    leaving = False
    if aqi is not None and aqi > AQI_ALERT_THRESHOLD:
        st["alert"], st["clear"] = True, 0
    elif st["alert"]:
        st["clear"] += 1
        if st["clear"] >= CLEAR_SAMPLES_REQUIRED:
            st["alert"], leaving = False, True
    if st["alert"]:
        reason = "aqi_alert"
    elif leaving:
        reason = "aqi_recovered"
    elif st["last_up"] is None or now_s - st["last_up"] >= HEARTBEAT_S:
        reason = "heartbeat"
    else:
        return False, "held"
    st["last_up"] = now_s
    return True, reason


def build_reading(node_id: int, node_info: dict, t: datetime) -> tuple[dict, bool]:
    """Generate one sample for the node: (payload, is_fault)."""
    gen = SCENARIO_GENERATORS[node_info["scenario"]]
    data = gen(t)

    # --- INJECT REAL-TIME AQI ---
    if not node_info.get("skip_real_aqi", False):
        real_pm10, real_pm25 = get_real_aqi(node_info["location_lat"], node_info["location_lon"])
        if real_pm10 is not None and real_pm25 is not None:
            data["PM10"] = real_pm10 * _jitter(1.0, pct=0.08)
            data["PM2.5"] = real_pm25 * _jitter(1.0, pct=0.08)
            data["PM1.0"] = data["PM2.5"] * _jitter(0.6, pct=0.08)

    # Strip internal markers before sending
    is_fault = data.pop("_is_fault", False)

    payload = {
        "node_id": node_id,
        "Timestamp": t.isoformat(),
        "upload_mode": node_info.get("upload_mode", "bandwidth_saver"),
        # Per-node battery/solar; fallback to healthy defaults for normal nodes
        "battery_level": min(100.0, _jitter(node_info.get("battery_level", 85.0), pct=0.03)),
        "is_solar_charging": node_info.get("is_solar_charging", True),
        **data,
    }
    return payload, is_fault


def send_reading(node_id: int, node_info: dict, t: datetime, prepared: tuple | None = None) -> dict | None:
    """POST one reading for the given node (generated here unless prepared)."""
    payload, is_fault = prepared or build_reading(node_id, node_info, t)

    try:
        res = requests.post(f"{API_URL}/readings", json=payload, headers=DEVICE_HEADERS, timeout=30)
        if res.status_code == 201:
            resp = res.json()
            return {
                "aqi": resp.get("aqi"),
                "aqi_category": resp.get("aqi_category"),
                "classifier_label": resp.get("classifier_label"),
                "relay_state": resp.get("relay_state"),
                "action_type": resp.get("action_type"),
                "trust": resp.get("sensor_trust_score"),
                "is_fault": is_fault,
            }
        else:
            print(f"    ERROR {res.status_code}: {res.text[:80]}")
    except Exception as e:
        print(f"    ERROR Network error: {e}")
    return None


# ─── Main loop ────────────────────────────────────────────────────────────────

def print_banner():
    print()
    print("=" * 74)
    print(f"  SourceSense -- City-Wide {len(CITY_NODES)}-Node Sensor Simulator")
    print(f"  {len(CITY_NODES)} nodes | Real AI decisions in real-time")
    print("=" * 74)
    print(f"  {'Node':<4}  {'Location':<32}  {'Expected AI Action'}")
    print("-" * 74)
    for i, node in enumerate(CITY_NODES, 1):
        label = SCENARIO_LABELS[node["scenario"]]
        name = node["name"][:31].ljust(31)
        print(f"  [{i:2d}]  {name}  {label}")
    print("=" * 74)
    print()


def print_reading_result(i: int, node: dict, result: dict | None, t: datetime):
    if result is None:
        print(f"  [{i:2d}] {node['name'][:35]:<35} ERROR: No response")
        return

    aqi     = result.get("aqi") or "---"
    cat     = (result.get("aqi_category") or "N/A")[:13]
    label   = (result.get("classifier_label") or "unknown").replace("_", " ")[:18]
    relay   = f"[{(result.get('action_type') or 'ON')[:10]:<10}]" if result.get("relay_state") else "[none      ]"
    trust   = result.get("trust") or 100.0
    fault   = " !! FAULT" if result.get("is_fault") else ""
    trust_mark = "LOW" if trust < 50 else "MID" if trust < 80 else "OK "

    print(
        f"  [{i:2d}] {node['name'][:30]:<30}  "
        f"AQI {str(aqi):>3} {cat:<14}"
        f"| {label:<20}| Action {relay} "
        f"| Trust {trust_mark} {trust:5.1f}%{fault}"
    )


def main():
    parser = argparse.ArgumentParser(description="SourceSense 25-Node City Sensor Simulator")
    parser.add_argument("--loop",     action="store_true", help="Keep sending indefinitely")
    parser.add_argument("--once",     action="store_true", help="Send one cycle and exit")
    parser.add_argument("--reset",    action="store_true", help="Delete and recreate nodes")
    parser.add_argument("--interval", type=float, default=5.0, help="Seconds between cycles (default: 5)")
    args = parser.parse_args()

    print_banner()

    # ── Initialize all 25 nodes ───────────────────────────────────────────────
    print("Initializing city nodes...")
    node_ids = []
    for node_info in CITY_NODES:
        nid = get_or_create_node(node_info, reset=args.reset)
        node_ids.append(nid)
        print(f"  OK [{nid:3d}] {node_info['name']}")

    print(f"\n{'-'*74}")
    print(f"  Sending readings every {args.interval}s {'(one cycle)' if args.once else '(loop, Ctrl+C to stop)'}")
    print(f"{'-'*74}\n")

    cycle = 0
    last_judge_sent = 0.0
    try:
        from datetime import timezone
        while True:
            cycle += 1
            t = datetime.now(timezone.utc)
            print(f"  --- Cycle {cycle:04d} | {t.strftime('%H:%M:%S')} " + "-" * 45)

            now_s = time.time()
            sent = 0
            for i, (node_info, node_id) in enumerate(zip(CITY_NODES, node_ids), 1):
                prepared = build_reading(node_id, node_info, t)
                upload, why = should_upload(node_id, node_info, prepared[0], now_s)
                if not upload:
                    continue
                sent += 1
                result = send_reading(node_id, node_info, t, prepared)
                print_reading_result(i, node_info, result, t)
            print(f"  {sent}/{len(CITY_NODES)} nodes uploaded this cycle (others held by bandwidth saver)")

            print()

            if args.once:
                break
            if not (args.loop or not args.once):
                # Default: run one cycle and exit unless --loop
                break

            time.sleep(args.interval)

    except KeyboardInterrupt:
        print("\n\n  Simulation stopped by user.")

    print("\n  Done. Open the dashboard to see all 25 nodes live.\n")


if __name__ == "__main__":
    main()
