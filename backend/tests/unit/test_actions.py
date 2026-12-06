"""Cloud mitigation playbook: per pollution class and situation."""
from datetime import datetime

import pytest

from app.services.ai.actions import assess_situation, build_action_plan, severity_for_aqi

# 2026-12-05 03:00 UTC = 09:00 Asia/Dhaka (rush hour); 17:00 UTC = 23:00 (night); 06:00 UTC = 12:00 (daytime)
RUSH = datetime(2026, 12, 5, 3, 0)
NIGHT = datetime(2026, 12, 5, 17, 0)
DAY = datetime(2026, 12, 5, 6, 0)


def plan_for(label, aqi=250, pm10=250.0, forecast=250.0, rh=60.0, ts=DAY, conf=80.0):
    sit = assess_situation(aqi=aqi, pm10=pm10, forecast_30m=forecast, humidity=rh, timestamp=ts)
    return build_action_plan(label, sit, conf)


def responders(plan):
    return {s["responder"] for s in plan["steps"]}


@pytest.mark.parametrize("label,action", [
    ("construction_dust", "SPRAY"),
    ("vehicle_combustion", "TRAFFIC_ADVISORY"),
    ("waste_burning", "FIRE_DISPATCH"),
    ("industrial_emissions", "INDUSTRY_INSPECTION"),
    ("humid_haze", "HEALTH_ADVISORY"),
])
def test_each_class_maps_to_its_own_action(label, action):
    plan = plan_for(label)
    assert plan["action"] == action
    assert plan["steps"], "every dispatched plan must name concrete steps"
    assert plan["public_advisory"]


def test_clean_air_needs_no_action():
    assert plan_for("construction_dust", aqi=80, pm10=80.0, forecast=80.0)["action"] == "NONE"


def test_unknown_class_is_not_dispatched():
    assert plan_for("unknown")["action"] == "NONE"


def test_no_fabricated_effect_numbers():
    plan = plan_for("construction_dust")
    assert plan["expected_pm_reduction_pct"] is None
    assert plan["estimated_water_l"] is None


def test_dust_not_water_sprayed_when_humid():
    dry = plan_for("construction_dust", aqi=250, rh=60.0)
    wet = plan_for("construction_dust", aqi=250, rh=92.0)
    assert "Municipal sanitation" in responders(dry)
    assert "Municipal sanitation" not in responders(wet)
    assert "Do not water-spray" in wet["steps"][0]["task"]


def test_traffic_signal_step_only_in_rush_hour():
    assert "Traffic control centre" in responders(plan_for("vehicle_combustion", ts=RUSH))
    assert "Traffic control centre" not in responders(plan_for("vehicle_combustion", ts=DAY))


def test_heavy_vehicle_diversion_only_when_very_poor():
    assert "Transport authority" not in responders(plan_for("vehicle_combustion", aqi=250))
    assert "Transport authority" in responders(plan_for("vehicle_combustion", aqi=350, pm10=350.0, forecast=350.0))


def test_night_burning_escalates_to_fire_service():
    low = dict(aqi=150, pm10=150.0, forecast=150.0)
    assert "Fire service" not in responders(plan_for("waste_burning", ts=DAY, **low))
    assert "Fire service" in responders(plan_for("waste_burning", ts=NIGHT, **low))


def test_rising_forecast_raises_priority():
    steady = plan_for("construction_dust", aqi=250, pm10=200.0, forecast=200.0)
    rising = plan_for("construction_dust", aqi=250, pm10=200.0, forecast=300.0)
    assert steady["priority"] == "MEDIUM"
    assert rising["priority"] == "HIGH"
    assert rising["duration_min"] < steady["duration_min"]


def test_severity_bands_follow_cpcb():
    assert severity_for_aqi(50)[1] == "Good"
    assert severity_for_aqi(101)[1] == "Moderate"
    assert severity_for_aqi(301)[1] == "Very Poor"
    assert severity_for_aqi(450)[1] == "Severe"
