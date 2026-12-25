"""
SourceSense – City sensor simulator (Dhaka)
===========================================
Simulates 25 sensor nodes in and around Dhaka, Bangladesh, plus a judge demo node and a
degraded unit. Each node has a distinct pollution profile (construction dust,
traffic, industry, waste burning, river haze, clean background, a faulty sensor)
so every cloud action and safety check can be seen. Where Open-Meteo is
reachable, the PM values follow the real air quality at the node's location.

City nodes upload like the bandwidth-saver firmware: immediately while the
local AQI is above 100, otherwise one heartbeat every 2 minutes. The judge demo
node streams on its own timer, so a slow city cycle never makes it look offline.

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
import threading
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
# Dhaka city and the surrounding industrial towns, each with the kind of
# pollution it is known for. Coordinates are approximate area centres.
# Real PM2.5/PM10 for each point comes from Open-Meteo when it is reachable.
# 'aliases' are earlier names (the Powai, Mumbai layout): an existing node is
# renamed and moved in place so it keeps its id and history.
#
# Upload mode: every simulated city node runs like the bandwidth-saver firmware
# (send at once when local AQI > 100, else a heartbeat every 2 min). Only the
# judge demo node streams continuously, like the physical node.

from app import node_catalog as cat
from app.services.aqi_calculator import calculate_aqi

CITY_NODES = [
    # Judge demo node: holds each pollution source for 8 min
    {"name": cat.JUDGE_NODE_NAME, "aliases": list(cat.LEGACY_JUDGE_NAMES),
     "location_lat": cat.JUDGE_NODE_LAT, "location_lon": cat.JUDGE_NODE_LON, "zone": "Demo",
     "description": cat.JUDGE_NODE_DESCRIPTION, "control_mode": "AUTONOMOUS", "pm10_threshold": 100.0,
     "scenario": "judge_view_cycling", "calib_a": 0.33, "calib_b": 0.17, "skip_real_aqi": True,
     "upload_mode": "continuous"},

    # The physical ESP32 (node 30) is not simulated here.
    {"name": "Gazipur City", "aliases": ["Saki Vihar Road industrial estate"], "location_lat": 23.9999, "location_lon": 90.4203, "zone": "Industrial", "description": "Garment and industrial belt, generator sets", "control_mode": "AUTONOMOUS", "pm10_threshold": 170.0, "scenario": "mixed_industrial", "calib_a": 0.35, "calib_b": 0.18},
    {"name": "Tongi", "aliases": ["Chandivali Farm Road workshops"], "location_lat": 23.89, "location_lon": 90.4, "zone": "Industrial", "description": "Heavy industrial activity along the Turag", "control_mode": "AUTONOMOUS", "pm10_threshold": 160.0, "scenario": "mixed_industrial", "calib_a": 0.35, "calib_b": 0.18},
    {"name": "Narayanganj City", "aliases": ["Vikhroli industrial area"], "location_lat": 23.623, "location_lon": 90.5, "zone": "Industrial", "description": "Textile and dyeing hub", "control_mode": "AUTONOMOUS", "pm10_threshold": 175.0, "scenario": "mixed_industrial", "calib_a": 0.35, "calib_b": 0.18},
    {"name": "Savar", "aliases": ["Kanjurmarg industrial estate"], "location_lat": 23.848, "location_lon": 90.256, "zone": "Industrial", "description": "Export processing zone and factories", "control_mode": "AUTONOMOUS", "pm10_threshold": 160.0, "scenario": "mixed_industrial", "calib_a": 0.35, "calib_b": 0.18},
    {"name": "Sreepur", "aliases": ["Bhandup West industrial belt"], "location_lat": 24.2, "location_lon": 90.47, "zone": "Green", "description": "Near Bhawal National Park, background air", "control_mode": "AUTONOMOUS", "pm10_threshold": 100.0, "scenario": "clean", "calib_a": 0.33, "calib_b": 0.17},
    {"name": "Narsingdi", "aliases": ["Marol MIDC"], "location_lat": 23.92, "location_lon": 90.72, "zone": "Riverside", "description": "Meghna riverside town, humid morning haze", "control_mode": "AUTONOMOUS", "pm10_threshold": 120.0, "scenario": "humid_haze", "calib_a": 0.33, "calib_b": 0.17},
    {"name": "Manikganj", "aliases": ["SEEPZ gate"], "location_lat": 23.86, "location_lon": 90.0, "zone": "Residential", "description": "Downwind of the brick-kiln belt: regional winter haze, no local source", "control_mode": "AUTONOMOUS", "pm10_threshold": 150.0, "scenario": "regional_haze", "calib_a": 0.35, "calib_b": 0.18},
    {"name": "Tangail", "aliases": ["Hiranandani Gardens tower site"], "location_lat": 24.25, "location_lon": 89.92, "zone": "Industrial", "description": "Textile weaving and brick kilns", "control_mode": "AUTONOMOUS", "pm10_threshold": 145.0, "scenario": "mixed_industrial", "calib_a": 0.35, "calib_b": 0.18},
    {"name": "Mirpur (Eastern Housing & Pallabi)", "aliases": ["JVLR metro works · Powai"], "location_lat": 23.822, "location_lon": 90.365, "zone": "Construction", "description": "Metro Rail and housing construction, dust", "control_mode": "AUTONOMOUS", "pm10_threshold": 130.0, "scenario": "construction_dust", "calib_a": 0.33, "calib_b": 0.17},
    {"name": "Azimpur", "aliases": ["Chandivali new towers"], "location_lat": 23.727, "location_lon": 90.383, "zone": "Traffic", "description": "Dense traffic area", "control_mode": "AUTONOMOUS", "pm10_threshold": 120.0, "scenario": "vehicle_combustion", "calib_a": 0.28, "calib_b": 0.15},
    {"name": "Tejgaon Industrial Area", "aliases": ["Vikhroli West redevelopment"], "location_lat": 23.76, "location_lon": 90.395, "zone": "Industrial", "description": "Central industrial and factory zone", "control_mode": "AUTONOMOUS", "pm10_threshold": 150.0, "scenario": "mixed_industrial", "calib_a": 0.35, "calib_b": 0.18},
    {"name": "Kalyanpur", "aliases": ["Raheja Vihar site"], "location_lat": 23.778, "location_lon": 90.365, "zone": "Traffic", "description": "Congested traffic corridor", "control_mode": "AUTONOMOUS", "pm10_threshold": 120.0, "scenario": "vehicle_combustion", "calib_a": 0.28, "calib_b": 0.15},
    {"name": "Motijheel", "aliases": ["Saki Naka junction"], "location_lat": 23.733, "location_lon": 90.417, "zone": "Traffic", "description": "High-density commercial hub", "control_mode": "AUTONOMOUS", "pm10_threshold": 125.0, "scenario": "vehicle_combustion", "calib_a": 0.28, "calib_b": 0.15},
    {"name": "Hazaribagh", "aliases": ["JVLR–IIT market gate junction"], "location_lat": 23.734, "location_lon": 90.37, "zone": "Waste", "description": "Tannery waste and open burning", "control_mode": "AUTONOMOUS", "pm10_threshold": 165.0, "scenario": "waste_burning", "calib_a": 0.35, "calib_b": 0.18},
    {"name": "Mohakhali", "aliases": ["LBS Marg · Kanjurmarg"], "location_lat": 23.778, "location_lon": 90.4, "zone": "Traffic", "description": "Busy traffic intersection and bus terminal", "control_mode": "AUTONOMOUS", "pm10_threshold": 120.0, "scenario": "vehicle_combustion", "calib_a": 0.28, "calib_b": 0.15},
    {"name": "Uttara (Sectors 10-14)", "aliases": ["Eastern Express Highway · Vikhroli"], "location_lat": 23.87, "location_lon": 90.4, "zone": "Construction", "description": "Major construction activities", "control_mode": "AUTONOMOUS", "pm10_threshold": 125.0, "scenario": "construction_dust", "calib_a": 0.33, "calib_b": 0.17},
    {"name": "Khilgaon", "aliases": ["Marol Naka"], "location_lat": 23.743, "location_lon": 90.435, "zone": "Traffic", "description": "Densely populated with heavy traffic", "control_mode": "AUTONOMOUS", "pm10_threshold": 115.0, "scenario": "vehicle_combustion", "calib_a": 0.28, "calib_b": 0.15},
    {"name": "Becharam Deuri (Old Dhaka)", "aliases": ["Hiranandani Central Avenue"], "location_lat": 23.716, "location_lon": 90.388, "zone": "Construction", "description": "Congested narrow roads and dust", "control_mode": "AUTONOMOUS", "pm10_threshold": 115.0, "scenario": "construction_dust", "calib_a": 0.33, "calib_b": 0.17},
    {"name": "Badda", "aliases": ["Adi Shankaracharya Marg · Powai Lake"], "location_lat": 23.78, "location_lon": 90.426, "zone": "Construction", "description": "Construction and road work", "control_mode": "AUTONOMOUS", "pm10_threshold": 120.0, "scenario": "construction_dust", "calib_a": 0.33, "calib_b": 0.17},
    {"name": "Malibagh", "aliases": ["Kanjurmarg dumping ground"], "location_lat": 23.748, "location_lon": 90.413, "zone": "Traffic", "description": "Severe traffic congestion", "control_mode": "AUTONOMOUS", "pm10_threshold": 115.0, "scenario": "vehicle_combustion", "calib_a": 0.28, "calib_b": 0.15},
    {"name": "Gabtoli", "aliases": ["Filterpada waste lane"], "location_lat": 23.782, "location_lon": 90.344, "zone": "Traffic", "description": "Major inter-city bus terminal", "control_mode": "AUTONOMOUS", "pm10_threshold": 130.0, "scenario": "vehicle_combustion", "calib_a": 0.28, "calib_b": 0.15},
    {"name": "Jatrabari", "aliases": ["Powai Lake shore"], "location_lat": 23.71, "location_lon": 90.432, "zone": "Traffic", "description": "Heavy truck and bus movement", "control_mode": "AUTONOMOUS", "pm10_threshold": 125.0, "scenario": "vehicle_combustion", "calib_a": 0.28, "calib_b": 0.15},
    {"name": "Paltan", "aliases": ["Vihar Lake · forest edge"], "location_lat": 23.733, "location_lon": 90.413, "zone": "Traffic", "description": "Commercial hub traffic", "control_mode": "AUTONOMOUS", "pm10_threshold": 120.0, "scenario": "vehicle_combustion", "calib_a": 0.28, "calib_b": 0.15},
    {"name": "Bashundhara R/A", "aliases": ["Aarey Road open plots"], "location_lat": 23.815, "location_lon": 90.427, "zone": "Construction", "description": "Open plots and real-estate works, wind-blown dust building up", "control_mode": "AUTONOMOUS", "pm10_threshold": 120.0, "scenario": "dust_storm_rising", "calib_a": 0.33, "calib_b": 0.17},
    {"name": "Banani (sensor fault)", "aliases": ["Banani", "Kanjurmarg station (sensor fault)"], "location_lat": 23.7920, "location_lon": 90.4130, "zone": "Traffic", "description": "Node with an intermittent PM10 fault, kept to show the trust check", "control_mode": "AUTONOMOUS", "pm10_threshold": 115.0, "scenario": "faulty_sensor", "calib_a": 0.28, "calib_b": 0.15},

    # Degraded device, for the node health view (no battery/solar on real hardware;
    # this simulated unit reports them to show what the health check flags)
    {"name": "Mirpur Beribadh node (maintenance)", "aliases": ["Powai Plaza node (maintenance)", "ZZ - Faulty Node (Maintenance)"],
     "location_lat": 23.8250, "location_lon": 90.3500, "zone": "Maintenance",
     "description": "Degraded simulated unit: battery dying, solar panel offline, erratic PM readings",
     "control_mode": "MANUAL", "pm10_threshold": 120.0, "scenario": "faulty_device_degraded",
     "calib_a": 0.33, "calib_b": 0.17, "skip_real_aqi": True,
     "battery_level": 8.0, "is_solar_charging": False},
]



# ─── Sensor data generators per scenario ─────────────────────────────────────

def _jitter(val, pct=0.08):
    """Add ±pct% noise to a value."""
    return val * (1 + random.uniform(-pct, pct))


def _plume(pm25_increment, ratio_range):
    """Local source on top of the real city background: (PM2.5, PM10) to add.

    Nodes that take real PM from Open-Meteo would otherwise lose their local
    source entirely (real PM replaced the scenario's PM), and a construction
    site would look like plain city haze.
    """
    inc25 = _jitter(pm25_increment, pct=0.25)
    return inc25, inc25 * random.uniform(*ratio_range)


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
        "_plume": _plume(25 * tod, (4.0, 8.0)),   # coarse dust added to the real background
    }


def gen_vehicle_combustion(t):
    """Node 2 – Peak traffic: high CO (MQ7), fine PM dominates, advisory issued."""
    tod = _time_of_day_factor()
    pm25 = _jitter(95 * tod)           # Fine PM dominant → PM2.5 driving AQI
    pm10 = pm25 * _jitter(1.3)         # exhaust particles are fine: PM10/PM2.5 near 1.3
    pm1_0 = pm25 * _jitter(0.7)
    return {
        "Temperature_C": _jitter(31.0),
        "Humidity_Percent": _jitter(55.0),
        "PM1.0": pm1_0, "PM2.5": pm25, "PM10": pm10,
        "MQ2": _jitter(300),            # Smoke elevated
        "MQ7": _jitter(420),            # CO strongly elevated (exhaust)
        "MQ135": _jitter(220),          # VOCs moderately raised
        "_plume": _plume(45 * tod, (1.1, 1.5)),   # fine exhaust added to the real background
    }


def gen_waste_burning(t):
    """Node 3 – Garbage fire: MQ2 + MQ135 spike, mixed PM, fire control triggered."""
    # Simulate intermittent burn events (active ~40% of the time)
    is_burning = random.random() < 0.55
    base = 2.5 if is_burning else 0.4
    pm10 = _jitter(210 * base if is_burning else 65)
    pm25 = pm10 * _jitter(0.80 if is_burning else 0.70)   # smoke is fine particles
    pm1_0 = pm25 * _jitter(0.65)
    return {
        "Temperature_C": _jitter(34.0 if is_burning else 30.0),
        "Humidity_Percent": _jitter(48.0),
        "PM1.0": pm1_0, "PM2.5": pm25, "PM10": pm10,
        "MQ2": _jitter(580 if is_burning else 110),   # Smoke extreme during fire
        "MQ7": _jitter(300 if is_burning else 100),
        "MQ135": _jitter(480 if is_burning else 90),  # VOC/gas high; between fires: background
        "_plume": _plume(110, (1.05, 1.4)) if is_burning else None,
    }


def gen_humid_haze(t):
    """Node 4 – Coastal sea-haze: high humidity, moderate PM2.5, gas sensors low → No action."""
    pm25 = _jitter(68)
    pm10 = pm25 * _jitter(1.4)         # PM2.5 slightly drives AQI (Moderate)
    pm1_0 = pm25 * _jitter(0.75)
    return {
        "Temperature_C": _jitter(27.0),
        "Humidity_Percent": min(100.0, _jitter(93.0, 0.05)),  # Near-saturated river mist
        "PM1.0": pm1_0, "PM2.5": pm25, "PM10": pm10,
        "MQ2": _jitter(100),            # Gas sensors low (not combustion)
        "MQ7": _jitter(80),
        "MQ135": _jitter(90),
    }


def gen_regional_haze(t):
    """City-wide winter haze: high fine PM everywhere, no local source, gas sensors at background → health advisory."""
    tod = _time_of_day_factor()
    pm25 = _jitter(150 * tod)          # Dhaka winter median is 145-190 µg/m³ (US Embassy monitor)
    pm10 = pm25 * _jitter(1.2)         # PMS7003 reads near 1.15-1.4 in haze
    pm1_0 = pm25 * _jitter(0.8)
    return {
        "Temperature_C": _jitter(22.0),
        "Humidity_Percent": _jitter(62.0),
        "PM1.0": pm1_0, "PM2.5": pm25, "PM10": pm10,
        "MQ2": _jitter(95),             # Gas sensors at background
        "MQ7": _jitter(110),
        "MQ135": _jitter(70),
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
        "_plume": _plume(30 * tod, (4.0, 7.0) if is_construction_heavy else (1.2, 1.6)),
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
    """Node 8 – slowly rising PM10 trend triggers forecast-based SPRAY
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
        "_plume": (pm25, pm10),       # the rising dust adds to the real background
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


JUDGE_SOURCE_S = 480
_started_at = time.time()


def gen_judge_view_cycling(t):
    """Judge demo node: holds each source for JUDGE_SOURCE_S, then moves on.
    An action needs 5 min of the same source, so every source waits 5 min and
    then runs its action for about 3 min:
      1. Construction dust  -> dust suppression order
      2. Vehicle combustion -> traffic advisory
      3. Waste burning      -> fire dispatch
    """
    slot = int((time.time() - _started_at) / JUDGE_SOURCE_S) % 3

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
            "PM1.0": _jitter(55.0), "PM2.5": _jitter(88.0), "PM10": _jitter(115.0),
            "MQ2": _jitter(330), "MQ7": _jitter(520), "MQ135": _jitter(230)
        }
    else:
        # Waste Burning - High MQ2, MQ135, PM2.5, PM10 -> Fire Control Dispatch
        return {
            "Temperature_C": _jitter(34.5), "Humidity_Percent": _jitter(45.0),
            "PM1.0": _jitter(82.0), "PM2.5": _jitter(125.0), "PM10": _jitter(160.0),
            "MQ2": _jitter(640), "MQ7": _jitter(320), "MQ135": _jitter(470)
        }


SCENARIO_GENERATORS = {
    "construction_dust": gen_construction_dust,
    "vehicle_combustion": gen_vehicle_combustion,
    "waste_burning":      gen_waste_burning,
    "humid_haze":         gen_humid_haze,
    "regional_haze":      gen_regional_haze,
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
    "humid_haze":         "[HAZE]    Humid River Mist    -> Health advisory",
    "regional_haze":      "[HAZE]    Regional Haze       -> Health advisory (city-wide)",
    "clean":              "[CLEAN]   Clean Air           -> Standby",
    "mixed_industrial":   "[INDUST]  Mixed Industrial    -> SPRAY (combined)",
    "faulty_sensor":      "[FAULT]   Faulty Sensor       -> Safety block",
    "dust_storm_rising":  "[STORM]   Dust Storm Rising   -> Forecast SPRAY",
    "demo_alternating":   "[DEMO]    Alternating States  -> Cycling all UI states",
    "judge_view_cycling": "[JUDGE]   Judge View Node     -> Each action after 5 min of its source",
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
    # Real PM is the city background; a scenario with a local source adds its
    # plume (see _plume) on top, others use the background as is.
    real_applied = False
    if not node_info.get("skip_real_aqi", False):
        real_pm10, real_pm25 = get_real_aqi(node_info["location_lat"], node_info["location_lon"])
        if real_pm10 is not None and real_pm25 is not None:
            data["PM10"] = real_pm10 * _jitter(1.0, pct=0.08)
            data["PM2.5"] = real_pm25 * _jitter(1.0, pct=0.08)
            data["PM1.0"] = data["PM2.5"] * _jitter(0.6, pct=0.08)
            real_applied = True

    # Strip internal markers before sending
    is_fault = data.pop("_is_fault", False)
    plume = data.pop("_plume", None)
    if real_applied and plume:
        data["PM2.5"] += plume[0]
        data["PM10"] += plume[1]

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
    from datetime import timezone

    # One city cycle can take longer than the 10 s offline limit, so continuous
    # nodes are sent from their own thread.
    own_timer = [] if args.once else [
        (n, nid) for n, nid in zip(CITY_NODES, node_ids) if n.get("upload_mode") == "continuous"]

    def stream_continuous():
        while True:
            for node_info, node_id in own_timer:
                send_reading(node_id, node_info, datetime.now(timezone.utc))
            time.sleep(min(args.interval, 5.0))

    if own_timer:
        threading.Thread(target=stream_continuous, daemon=True).start()
    try:
        while True:
            cycle += 1
            t = datetime.now(timezone.utc)
            print(f"  --- Cycle {cycle:04d} | {t.strftime('%H:%M:%S')} " + "-" * 45)

            now_s = time.time()
            sent = 0
            for i, (node_info, node_id) in enumerate(zip(CITY_NODES, node_ids), 1):
                if (node_info, node_id) in own_timer:
                    continue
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
