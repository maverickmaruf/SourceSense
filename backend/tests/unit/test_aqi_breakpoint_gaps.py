"""Values between CPCB bands (e.g. 30.05) must not fall through to AQI 500."""
import pytest
from app.services.aqi_calculator import calculate_aqi


@pytest.mark.parametrize("pm25,expected", [(30.05, 51), (60.05, 101), (90.05, 201), (120.05, 301), (250.05, 401)])
def test_pm25_gap_values_take_next_band_floor(pm25, expected):
    assert calculate_aqi(pm2_5=pm25, pm10=None)["aqi"] == expected


@pytest.mark.parametrize("pm10,expected", [(50.05, 51), (100.05, 101), (250.05, 201), (350.05, 301), (430.05, 401)])
def test_pm10_gap_values_take_next_band_floor(pm10, expected):
    assert calculate_aqi(pm2_5=None, pm10=pm10)["aqi"] == expected


def test_aqi_is_monotonic_across_the_scale():
    prev = -1
    for i in range(0, 5000):
        aqi = calculate_aqi(pm2_5=i / 10.0, pm10=None)["aqi"]
        assert aqi >= prev
        prev = aqi
