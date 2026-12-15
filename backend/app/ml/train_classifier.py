"""
SourceSense – training data and training for the source classifier.

There are no labelled field recordings from the SourceSense node yet, so the
training rows are generated. They are not invented freely: each part of a row
comes from a stated source (see app/ml/reference_data/SOURCES.md).

Feature order (7 features): [pm10_pm25_ratio, pm2_5, pm10, MQ2, MQ7, MQ135, humidity]

How one row is built
--------------------
1. PM2.5 background: a real hourly PM2.5 value measured in Dhaka by the US
   Embassy beta-attenuation monitor (OpenAQ archive, 2019 to March 2025,
   48,759 hours). Rows are drawn from these real hours, not from a formula.
2. PM10 background: PM2.5 times the PM10/PM2.5 ratio that the Bangladesh
   Department of Environment CAMS stations in Dhaka measured for that season
   (DoE "Ambient Air Quality in Bangladesh 2018-2023", Table 4-3:
   PM2.5/PM10 = 0.50 to 0.76, so PM10/PM2.5 = 1.32 to 2.0).
3. Local source (polluting classes only): a PM increment with a size ratio
   typical of the source (fine smoke and exhaust, coarse dust) is added.
4. Low-cost sensor size bias: the PMS7003 under-counts coarse particles
   (Kuula et al., AMT 2020), so the node's PM10/PM2.5 is pulled towards 1:
   observed = 1 + k * (true - 1), k drawn from 0.3 to 1.0. Node 30 read 1.15
   in Dhaka winter haze where the DoE reference ratio is about 1.3 to 1.7.
5. Gas sensors: each row starts from a background MQ reading (no local
   source; the ranges include the baseline node 30 reported on 2026-12-09).
   A local source multiplies the background. For traffic, the MQ-7 multiplier
   comes from the UCI Air Quality data set: a road-side tin-oxide CO sensor
   response scales as CO^0.22 against a reference analyzer (r = 0.85), applied
   to CO rises of 5x (kerbside) to 300x (exhaust next to the node). The smoke, VOC and industrial
   multipliers are engineering assumptions, stated as such in the model card.

Classes
-------
  (clean is not a class: AQI 50 or below is labelled clean by rule, before the model)
  regional_haze        : real Dhaka hours with PM2.5 >= 30, gases at background,
                         RH below 85 % (city-wide winter haze, no local source)
  humid_haze           : real Dhaka hours with PM2.5 >= 10, RH 85-100 % (fog / mist)
  construction_dust    : background + coarse increment (ratio 4-10), gases ~background
  vehicle_combustion   : background + fine increment (ratio 1.1-1.6), MQ-7 rise from UCI
  waste_burning        : background + smoke increment (ratio 1.05-1.4), MQ-2/MQ-135 high
  industrial_emissions : background + increment (ratio 1.2-2.0), MQ-135 very high

Evaluation uses a time split on the real Dhaka hours: training rows draw PM
from 2019-2022, test rows from 2023-2025, with a different random seed.
"""
from __future__ import annotations

import csv
import gzip
import hashlib
import json
import logging
from datetime import datetime, timezone
from functools import lru_cache
from pathlib import Path
from typing import Optional

import numpy as np
import joblib
from sklearn.ensemble import RandomForestClassifier
from sklearn.metrics import accuracy_score, confusion_matrix, f1_score

logger = logging.getLogger(__name__)

LABELS = [
    "construction_dust",
    "vehicle_combustion",
    "waste_burning",
    "industrial_emissions",
    "humid_haze",
    "regional_haze",
]
# "clean" is not a model class: AQI 50 or below (CPCB Good) is labelled clean by
# rule (app.services.classifier.apply_good_aqi_rule); above that the model only
# chooses between sources.

REFERENCE_DIR = Path(__file__).parent / "reference_data"
DHAKA_PM25_FILE = REFERENCE_DIR / "dhaka_us_embassy_pm25_hourly.csv.gz"
DOE_RATIO_FILE = REFERENCE_DIR / "dhaka_doe_cams_seasonal_2018_2023.csv"
UCI_SUMMARY_FILE = REFERENCE_DIR / "uci_air_quality_summary.json"

TRAIN_YEARS = (2019, 2022)
TEST_YEARS = (2023, 2025)
TRAIN_SEED = 42
TEST_SEED = 7
N_PER_CLASS = 600

RF_PARAMS = dict(
    n_estimators=120,
    max_depth=10,
    min_samples_split=4,
    min_samples_leaf=5,
    random_state=42,
    n_jobs=-1,
    class_weight="balanced",
)
# Smaller forest for the ESP32 copy (edge_device/*/model.h): about a tenth of
# the nodes, so the generated C++ fits the app partition next to Wi-Fi.
EDGE_RF_PARAMS = {**RF_PARAMS, "n_estimators": 30, "max_depth": 8, "min_samples_leaf": 10}

# Background MQ readings, 10-bit ADC, no local source nearby (heater warm).
MQ_BACKGROUND = {"mq2": (40, 200), "mq7": (40, 220), "mq135": (25, 200)}
MQ_MAX = 1000.0       # stay below the saturation guard (1015)
PM_MAX = 500.0        # PMS7003 effective range used for training rows
# PMS7003 coarse-particle under-count: observed ratio = 1 + k (true - 1).
PMS_COARSE_K = (0.3, 1.0)
# CO rise over background: kerbside plumes (5x) up to exhaust next to the node (300x;
# tailpipe CO is hundreds to thousands of ppm against ~1 ppm urban background).
TRAFFIC_CO_RISE = (5.0, 300.0)

_SEASON = {11: "winter", 12: "winter", 1: "winter", 2: "summer", 3: "summer", 4: "summer"}


# ── Reference data ────────────────────────────────────────────────────────────

@lru_cache(maxsize=1)
def dhaka_pm25_hours() -> np.ndarray:
    """Real hourly PM2.5 (µg/m³) from the US Embassy Dhaka monitor: rows of (year, month, pm25).

    Quality control: drops values <= 0 and >= 985 (the AirNow feed uses 985 and
    negative numbers for instrument faults / missing data).
    """
    rows = []
    with gzip.open(DHAKA_PM25_FILE, "rt", encoding="utf-8") as f:
        for r in csv.DictReader(f):
            v = float(r["pm25_ugm3"])
            if 0 < v < 985:
                ts = r["datetime_local"]
                rows.append((int(ts[:4]), int(ts[5:7]), v))
    return np.array(rows, dtype=np.float64)


@lru_cache(maxsize=1)
def doe_pm10_over_pm25() -> dict[str, tuple[float, float]]:
    """Per season (winter, summer, wet): min and max PM10/PM2.5 over the Dhaka DoE CAMS stations."""
    by_season: dict[str, list[float]] = {}
    with open(DOE_RATIO_FILE, encoding="utf-8") as f:
        for r in csv.DictReader(f):
            by_season.setdefault(r["season"], []).append(1.0 / float(r["pm25_pm10_ratio"]))
    return {s: (min(v), max(v)) for s, v in by_season.items()}


@lru_cache(maxsize=1)
def uci_co_exponent() -> float:
    """Exponent of the CO sensor response power law fitted on the UCI Air Quality data."""
    return float(json.loads(UCI_SUMMARY_FILE.read_text())["co_sensor_power_law"]["exponent"])


def reference_sources_fingerprint() -> str:
    h = hashlib.sha256()
    for p in (DHAKA_PM25_FILE, DOE_RATIO_FILE, UCI_SUMMARY_FILE):
        h.update(p.read_bytes())
    return h.hexdigest()[:12]


# ── Row generation ────────────────────────────────────────────────────────────

class _Gen:
    def __init__(self, rng: np.random.Generator, years: tuple[int, int]):
        self.rng = rng
        hours = dhaka_pm25_hours()
        self.hours = hours[(hours[:, 0] >= years[0]) & (hours[:, 0] <= years[1])]
        self.ratios = doe_pm10_over_pm25()
        self.co_exp = uci_co_exponent()

    def u(self, lo, hi, n):
        return self.rng.uniform(lo, hi, n)

    def draw_hours(self, n, lo=0.0, hi=PM_MAX, months=None):
        """Real Dhaka hours with lo <= PM2.5 <= hi (optionally only some months)."""
        h = self.hours
        mask = (h[:, 2] >= lo) & (h[:, 2] <= hi)
        if months:
            mask &= np.isin(h[:, 1], months)
        pool = h[mask]
        if len(pool) == 0:
            raise RuntimeError(f"No Dhaka hours with {lo} <= PM2.5 <= {hi}")
        return pool[self.rng.integers(0, len(pool), n)]

    def bg_ratio(self, months):
        """Reference PM10/PM2.5 for each hour's season, from the DoE CAMS table."""
        out = np.empty(len(months))
        for i, m in enumerate(months):
            lo, hi = self.ratios[_SEASON.get(int(m), "wet")]
            out[i] = self.rng.uniform(lo, hi)
        return out

    def background_gas(self, n):
        return {k: self.u(lo, hi, n) for k, (lo, hi) in MQ_BACKGROUND.items()}

    def rows(self, pm25_true, pm10_true, gas, rh):
        """Apply the PMS7003 size bias and pack feature rows."""
        n = len(pm25_true)
        k = self.u(*PMS_COARSE_K, n)
        ratio_true = pm10_true / pm25_true
        ratio = 1.0 + k * (ratio_true - 1.0)
        pm25 = np.minimum(pm25_true, PM_MAX)
        pm10 = np.minimum(pm25 * ratio, 1000.0)
        ratio = pm10 / pm25
        mq = {key: np.clip(v, 0, MQ_MAX) for key, v in gas.items()}
        return np.column_stack([ratio, pm25, pm10, mq["mq2"], mq["mq7"], mq["mq135"], rh])

    def ambient(self, n, lo, hi, months=None):
        h = self.draw_hours(n, lo, hi, months)
        pm25 = h[:, 2]
        return pm25, pm25 * self.bg_ratio(h[:, 1])

    def with_source(self, n, inc_lo, inc_hi, inc_ratio):
        """Real Dhaka background (any hour) plus a local PM increment."""
        bg25, bg10 = self.ambient(n, 1.0, 350.0)
        inc = self.u(inc_lo, inc_hi, n)
        return bg25 + inc, bg10 + inc * self.u(*inc_ratio, n)


def generate_training_data(
    n_per_class: int = N_PER_CLASS,
    seed: int = TRAIN_SEED,
    years: tuple[int, int] = TRAIN_YEARS,
) -> tuple[np.ndarray, np.ndarray]:
    """Rows for every class, PM drawn from real Dhaka hours of `years`. Deterministic per seed."""
    g = _Gen(np.random.default_rng(seed), years)
    n = n_per_class
    X, y = [], []

    def add(rows, label):
        X.append(rows)
        y.extend([label] * len(rows))

    # regional_haze: real polluted hours, quiet gases, not foggy
    pm25, pm10 = g.ambient(n, 30.0, PM_MAX)
    add(g.rows(pm25, pm10, g.background_gas(n), g.u(30, 85, n)), "regional_haze")

    # humid_haze: real hours, near-saturated air; MOX readings rise a little in humid air
    pm25, pm10 = g.ambient(n, 10.0, PM_MAX)
    gas = {k: v * g.u(1.0, 1.15, n) for k, v in g.background_gas(n).items()}
    add(g.rows(pm25, pm10, gas, g.u(85, 100, n)), "humid_haze")

    # construction_dust: coarse mineral dust on top of the background
    pm25, pm10 = g.with_source(n, 5, 40, (4.0, 10.0))
    gas = {k: v * g.u(1.0, 1.3, n) for k, v in g.background_gas(n).items()}
    add(g.rows(pm25, pm10, gas, g.u(30, 80, n)), "construction_dust")

    # vehicle_combustion: fine exhaust; MQ-7 rise from the UCI CO power law
    pm25, pm10 = g.with_source(n, 10, 80, (1.1, 1.6))
    gas = g.background_gas(n)
    co_rise = np.exp(g.u(np.log(TRAFFIC_CO_RISE[0]), np.log(TRAFFIC_CO_RISE[1]), n))
    gas["mq7"] = gas["mq7"] * co_rise ** g.co_exp
    gas["mq2"] = gas["mq2"] * g.u(1.3, 2.2, n)
    gas["mq135"] = gas["mq135"] * g.u(1.2, 2.0, n)
    add(g.rows(pm25, pm10, gas, g.u(30, 80, n)), "vehicle_combustion")

    # waste_burning: dense smoke (MQ-2) and VOCs (MQ-135), fine particles
    pm25, pm10 = g.with_source(n, 30, 250, (1.05, 1.4))
    gas = g.background_gas(n)
    gas["mq2"] = gas["mq2"] * g.u(2.5, 5.0, n)
    gas["mq135"] = gas["mq135"] * g.u(2.0, 4.0, n)
    gas["mq7"] = gas["mq7"] * g.u(1.3, 2.5, n)
    add(g.rows(pm25, pm10, gas, g.u(30, 75, n)), "waste_burning")

    # industrial_emissions: NH3 / VOC plume (MQ-135), mixed particles
    pm25, pm10 = g.with_source(n, 40, 200, (1.2, 2.0))
    gas = g.background_gas(n)
    gas["mq135"] = gas["mq135"] * g.u(3.0, 6.0, n)
    gas["mq2"] = gas["mq2"] * g.u(1.2, 2.0, n)
    gas["mq7"] = gas["mq7"] * g.u(1.2, 2.0, n)
    add(g.rows(pm25, pm10, gas, g.u(30, 75, n)), "industrial_emissions")

    return np.vstack(X).astype(np.float32), np.array(y)


def _generate_synthetic_data(n_per_class: int = N_PER_CLASS) -> tuple[np.ndarray, np.ndarray]:
    """Backward-compatible name: the training rows (train years, train seed)."""
    return generate_training_data(n_per_class)


# ── Training, evaluation, model card ─────────────────────────────────────────

def _envelope(X: np.ndarray, y: np.ndarray, margin: float = 0.10) -> tuple[dict, dict]:
    from app.ml.features import FEATURE_NAMES
    feats = {}
    for i, name in enumerate(FEATURE_NAMES):
        if name == "pm10_pm25_ratio":
            continue
        lo, hi = float(X[:, i].min()), float(X[:, i].max())
        pad = margin * (hi - lo)
        feats[name] = [round(lo - pad, 2), round(hi + pad, 2)]
    classes = {str(l): {"pm2_5": round(float(X[y == l][:, 1].max()), 2),
                        "pm10": round(float(X[y == l][:, 2].max()), 2)} for l in sorted(set(y))}
    return feats, classes


def evaluate(clf, threshold: float = 0.30) -> dict:
    """Held-out evaluation: new seed, PM from Dhaka hours of later years than training."""
    X_te, y_te = generate_training_data(N_PER_CLASS // 2, seed=TEST_SEED, years=TEST_YEARS)
    proba = clf.predict_proba(X_te)
    pred = clf.classes_[proba.argmax(1)].astype(object)
    conf = proba.max(1)
    labels = [str(c) for c in clf.classes_]
    covered = conf >= threshold
    per_class = {}
    for l in labels:
        m = y_te == l
        per_class[l] = {"recall": round(float((pred[m] == l).mean()), 4), "support": int(m.sum())}
    cm = confusion_matrix(y_te, pred, labels=labels)
    return {
        "test_set": (f"{len(y_te)} generated rows ({N_PER_CLASS // 2} per class), seed {TEST_SEED}, "
                     f"PM from real Dhaka hours {TEST_YEARS[0]}-{TEST_YEARS[1]} (training used "
                     f"{TRAIN_YEARS[0]}-{TRAIN_YEARS[1]})"),
        "accuracy": round(float(accuracy_score(y_te, pred)), 4),
        "macro_f1": round(float(f1_score(y_te, pred, average="macro")), 4),
        "coverage_at_threshold": round(float(covered.mean()), 4),
        "accuracy_when_not_abstaining": round(float((pred[covered] == y_te[covered]).mean()), 4),
        "per_class": per_class,
        "confusion_matrix": {"labels": labels, "rows_true_cols_pred": cm.tolist()},
    }


def build_model_card(clf, X: np.ndarray, y: np.ndarray, model_path: Path) -> dict:
    from app.ml.features import FEATURE_NAMES
    feats, classes = _envelope(X, y)
    hours = dhaka_pm25_hours()
    return {
        "status": "unvalidated",
        "training_data": "public_open_data_and_real_dhaka_pm",
        "training_data_summary": (
            "Trained on rows generated from public open data: real hourly Dhaka PM2.5 "
            "(US Embassy monitor via OpenAQ, 2019-2025), Dhaka PM10/PM2.5 ratios from the "
            "Bangladesh DoE CAMS report 2018-2023, and the UCI Air Quality gas-sensor data set "
            "(CO sensor response vs reference analyzer)."
        ),
        "message": (
            "PM values in every training row are real Dhaka measurements (plus a modelled local "
            "source increment for polluting classes). Gas-sensor values are generated: there is "
            "no public MQ-sensor data set labelled by pollution source. Not yet validated on "
            "labelled recordings from the SourceSense node, so field accuracy is unknown."
        ),
        "generated_at": datetime.now(timezone.utc).isoformat(timespec="seconds"),
        "model_version": "dhaka-" + hashlib.sha256(model_path.read_bytes()).hexdigest()[:10],
        "model_sha256_12": hashlib.sha256(model_path.read_bytes()).hexdigest()[:12],
        "reference_data_sha256_12": reference_sources_fingerprint(),
        "algorithm": "RandomForestClassifier",
        "hyperparameters": {k: v for k, v in RF_PARAMS.items() if k != "n_jobs"},
        "features": list(FEATURE_NAMES),
        "classes": [str(c) for c in clf.classes_],
        "abstain_threshold": 0.30,
        "rows_per_class": N_PER_CLASS,
        "real_data": {
            "dhaka_pm25_hours_available": int(len(hours)),
            "dhaka_pm25_period": f"{int(hours[:, 0].min())}-{int(hours[:, 0].max())}",
            "train_years": list(TRAIN_YEARS),
            "test_years": list(TEST_YEARS),
            "doe_pm10_over_pm25_by_season": {k: [round(a, 3), round(b, 3)] for k, (a, b) in doe_pm10_over_pm25().items()},
            "uci_co_response_exponent": uci_co_exponent(),
        },
        "assumptions": [
            "MQ background ranges (10-bit ADC) cover typical warm-sensor baselines including node 30 on 2026-12-09.",
            "Smoke, VOC and industrial gas multipliers are engineering assumptions, not measured.",
            "PMS7003 coarse under-count modelled as observed ratio = 1 + k (true - 1), k 0.3-1.0.",
            "Local source PM increments are modelled ranges added to real Dhaka background hours.",
        ],
        "feature_ranges": feats,
        "class_pm_max": classes,
        "sources": "app/ml/reference_data/SOURCES.md",
    }


def train_and_save(model_path: Path, card_path: Optional[Path] = None) -> RandomForestClassifier:
    """Train on the generated rows, evaluate on the held-out years and write model + card."""
    X, y = generate_training_data()
    clf = RandomForestClassifier(**RF_PARAMS).fit(X, y)
    model_path.parent.mkdir(parents=True, exist_ok=True)
    joblib.dump(clf, model_path)

    card = build_model_card(clf, X, y, model_path)
    card["evaluation"] = evaluate(clf, card["abstain_threshold"])
    logger.info("Classifier trained. Held-out accuracy %.3f, macro F1 %.3f",
                card["evaluation"]["accuracy"], card["evaluation"]["macro_f1"])
    card_path = card_path or model_path.parent / "model_card.json"
    card_path.write_text(json.dumps(card, indent=2) + "\n", encoding="utf-8")
    logger.info("Model saved to %s, card to %s", model_path, card_path)
    return clf


def train_edge_model(card_path: Optional[Path] = None) -> RandomForestClassifier:
    """Train the compact ESP32 forest on the same rows; record its held-out score in the card."""
    X, y = generate_training_data()
    clf = RandomForestClassifier(**EDGE_RF_PARAMS).fit(X, y)
    if card_path and card_path.exists():
        card = json.loads(card_path.read_text(encoding="utf-8"))
        ev = evaluate(clf, card.get("abstain_threshold", 0.30))
        card["edge_model"] = {
            "file": "edge_device/EdgeNode/model.h (and EdgeNode_BandwidthSaver)",
            "hyperparameters": {k: v for k, v in EDGE_RF_PARAMS.items() if k != "n_jobs"},
            "accuracy": ev["accuracy"],
            "macro_f1": ev["macro_f1"],
            "note": "Same rows and held-out test as the cloud model. The node only logs this label; the cloud decides actions.",
        }
        card_path.write_text(json.dumps(card, indent=2) + "\n", encoding="utf-8")
    return clf


def train_with_real_data(labelled_data: list[dict], model_path: Path) -> dict:
    """
    Retrain using the generated rows plus real labelled readings.

    Each dict in labelled_data must have the sensor fields + "label" key.
    Accuracy is reported on the generated held-out years only, because a
    row-level split of real readings would leak between train and test.
    """
    X_gen, y_gen = generate_training_data(n_per_class=300)

    X_real, y_real = [], []
    for row in labelled_data:
        if row.get("label") == "clean":
            continue  # clean is decided by the AQI rule, not the model
        pm2_5 = row.get("pm2_5", 0) or 0
        pm10 = row.get("pm10", 0) or 0
        ratio = (pm10 / pm2_5) if pm2_5 > 0 else -1.0
        X_real.append([
            ratio, pm2_5, pm10,
            row.get("mq2", 0),
            row.get("mq7", 0),
            row.get("mq135", 0),
            row.get("humidity_percent", 60),
        ])
        y_real.append(row["label"])

    X = np.vstack([X_gen, np.array(X_real, dtype=np.float32)]) if X_real else X_gen
    y = np.concatenate([y_gen, np.array(y_real)]) if y_real else y_gen
    clf = RandomForestClassifier(**{**RF_PARAMS, "max_depth": 12}).fit(X, y)
    acc = evaluate(clf)["accuracy"]
    joblib.dump(clf, model_path)

    return {"accuracy": round(acc, 4), "n_real_samples": len(X_real), "model_path": str(model_path)}


if __name__ == "__main__":
    logging.basicConfig(level=logging.INFO, format="%(levelname)s %(message)s")
    path = Path(__file__).parent / "model.pkl"
    train_and_save(path)
    print(json.dumps(json.loads((path.parent / "model_card.json").read_text())["evaluation"], indent=2))
