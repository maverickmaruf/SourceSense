"""The classifier abstains, with a stated reason, when its vote would be extrapolation."""
from app.services.classifier import classify


def _c(pm25, pm10, mq2, mq7, mq135, rh=60.0, flags=None):
    return classify(pm25, pm10, mq2, mq7, mq135, rh, flags or {})


def test_in_range_reading_is_classified():
    r = _c(70, 230, 520, 320, 420, rh=50)  # smoke + VOC signature
    assert r["label"] == "waste_burning"
    assert "abstain_reason" not in r


def test_saturated_mq_channel_is_reported():
    r = _c(150, 190, 1023, 300, 300)
    assert r["label"] == "unknown"
    assert "MQ2" in r["abstain_reason"] and "full scale" in r["abstain_reason"]


def test_dead_mq_channel_is_reported():
    r = _c(120, 160, 300, 3, 300)
    assert r["label"] == "unknown"
    assert "MQ7" in r["abstain_reason"] and "about 0" in r["abstain_reason"]


def test_pm_beyond_training_range_is_reported():
    r = _c(700, 800, 250, 200, 250)  # training PM comes from real Dhaka hours up to 500
    assert r["label"] == "unknown"
    assert "PM2.5" in r["abstain_reason"] and "above the training range" in r["abstain_reason"]


def test_high_pm_is_never_called_clean():
    """Before the guard, PM2.5 120 with quiet gas sensors came out as 'clean'."""
    r = _c(120, 160, 60, 50, 60, rh=55)
    assert r["label"] != "clean"


def test_missing_humidity_uses_reduced_model():
    r = classify(70, 230, 520, 320, 420, None, {})
    assert r["label"] != "unknown"
    assert r["reduced_features"] == ["humidity"]


def test_city_haze_with_quiet_gas_is_regional_haze_not_dust():
    """PM2.5 120 / PM10 170 with background gas used to come out as construction dust."""
    r = _c(120, 170, 140, 110, 160, rh=72)
    assert r["label"] == "regional_haze"


def test_missing_pm_abstains():
    r = classify(None, None, 300, 300, 300, 60, {})
    assert r["label"] == "unknown" and r["missing_inputs"] == ["PM2.5"]


def test_training_rows_use_real_dhaka_pm():
    """Every haze/clean row's PM2.5 is a real hourly value from the Dhaka file."""
    import numpy as np
    from app.ml.train_classifier import dhaka_pm25_hours, generate_training_data
    X, y = generate_training_data(50)
    real = set(np.round(dhaka_pm25_hours()[:, 2], 3))
    for label in ("clean", "regional_haze", "humid_haze"):
        assert all(round(float(v), 3) in real for v in X[y == label][:, 1])


def test_held_out_rows_come_from_later_years():
    from app.ml.train_classifier import TEST_YEARS, TRAIN_YEARS
    assert TRAIN_YEARS[1] < TEST_YEARS[0]
