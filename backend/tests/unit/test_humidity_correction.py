"""Unit tests for the humidity correction service."""
import pytest
from app.services.humidity_correction import correct_pm, correct_reading, growth_factor


class TestCorrectPM:
    def test_correction_never_inflates(self):
        """Wet particles make optical sensors read high, so correction lowers PM."""
        for rh in (0, 20, 40, 60, 74, 90, 99):
            assert correct_pm(40.0, rh_percent=rh) <= 40.0

    def test_dry_air_is_nearly_unchanged(self):
        """At low RH the growth factor is close to 1 (old formula added ~40 %)."""
        assert correct_pm(100.0, rh_percent=20.0) > 93.0

    def test_zero_pm_stays_zero(self):
        """PM_raw=0 → corrected=0 (not negative, not None)."""
        result = correct_pm(0.0, rh_percent=74.0)
        assert result == 0.0

    def test_none_pm_returns_none(self):
        """None PM_raw → None."""
        assert correct_pm(None, rh_percent=74.0) is None

    def test_negative_pm_returns_none(self):
        """Negative PM is invalid → None."""
        assert correct_pm(-5.0, rh_percent=74.0) is None

    def test_formula_at_known_rh(self):
        """kappa-Koehler (Crilley et al. 2018) at RH=74, kappa=0.33."""
        rh, kappa, raw = 74.0, 0.33, 43.0
        gf = 1 + (kappa / 1.65) / (100 / rh - 1)
        assert correct_pm(raw, rh_percent=rh, a=kappa) == pytest.approx(round(raw / gf, 2), abs=0.01)

    def test_higher_rh_lowers_more(self):
        """Higher RH -> larger growth factor -> lower corrected value."""
        assert correct_pm(30.0, rh_percent=95.0) < correct_pm(30.0, rh_percent=40.0)

    def test_rh_is_capped(self):
        """The factor stops growing at the RH cap instead of exploding near 100 %."""
        assert correct_pm(30.0, rh_percent=99.0) == correct_pm(30.0, rh_percent=90.0)
        assert growth_factor(100.0) < 3.5


class TestCorrectReading:
    def test_skips_pm10_when_flagged(self):
        """pm10_flagged=True → pm10_corrected is None."""
        result = correct_reading(
            pm2_5_raw=17.0, pm10_raw=43.0, effective_rh=74.5,
            pm10_flagged=True
        )
        assert result["pm10_corrected"] is None
        assert result["pm2_5_corrected"] is not None  # PM2.5 still corrected

    def test_skips_all_when_no_rh(self):
        """effective_rh=None with humidity_flagged=True → raw values pass through."""
        result = correct_reading(
            pm2_5_raw=17.0, pm10_raw=43.0, effective_rh=None,
            humidity_flagged=True
        )
        assert result["correction_applied"] is False

    def test_uses_substituted_rh(self):
        """Substituted previous-valid humidity is used for correction."""
        result = correct_reading(
            pm2_5_raw=17.0, pm10_raw=43.0,
            effective_rh=74.5,   # substituted from previous valid reading
            humidity_flagged=True  # current reading is glitched but rh is substituted
        )
        # Since effective_rh is provided, correction should still apply
        assert result["pm10_corrected"] is not None

    def test_correction_applied_flag(self):
        """correction_applied is True when correction runs."""
        result = correct_reading(pm2_5_raw=17.0, pm10_raw=43.0, effective_rh=74.5)
        assert result["correction_applied"] is True
