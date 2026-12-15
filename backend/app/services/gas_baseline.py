"""
SourceSense – per-node gas background (MQ baseline) tracker.

Why: an MQ sensor's output with no pollution source present (its "clean air"
level) moves a lot with temperature, humidity, heater warm-up and the room.
Node 30 read MQ-135 about 7 in room air on 2026-12-10 and about 25 in another
room on 2026-12-15, both with no source. A model that learns fixed gas numbers
from one night calls the second room "waste burning" (it did, at 85-90 %).

What is learned instead is the *rise* of each MQ channel above that node's own
recent background, the way MOX sensors are normally used (relative to their
clean-air level, Rs/R0). The background is the 10th percentile of the
channel over the last WINDOW_S seconds. A source has to be present for most of
the window before it becomes "background", so a smoke event of minutes or an
hour still shows as a rise, while a slow drift (a warmer, more humid room)
moves the background with it.

The same function, `background_series`, builds the background columns of the
training data from a recorded timeline, so training and serving compute the
feature in the same way.
"""
from __future__ import annotations

from collections import deque
from datetime import datetime, timedelta
from typing import Iterable, Optional

import numpy as np

CHANNELS = ("mq2", "mq7", "mq135")
WINDOW_S = 2 * 3600        # 2 h of history
PERCENTILE = 10.0          # low percentile: background, robust to short events
MIN_SAMPLES = 12           # about 1 min at 5 s; fewer -> background still learning
MAX_SAMPLES = 5000         # 2 h at 2 s is 3600

_trackers: dict[int, "GasBackground"] = {}


def _naive_utc(ts: datetime) -> datetime:
    if ts.tzinfo is not None:
        from datetime import timezone
        return ts.astimezone(timezone.utc).replace(tzinfo=None)
    return ts


class GasBackground:
    def __init__(self):
        self.samples: deque = deque(maxlen=MAX_SAMPLES)   # (ts, {ch: value})

    def _trim(self, now: datetime) -> None:
        now = _naive_utc(now)
        cutoff = now - timedelta(seconds=WINDOW_S)
        while self.samples and self.samples[0][0] < cutoff:
            self.samples.popleft()

    def add(self, ts: datetime, values: dict) -> None:
        vals = {k: float(v) for k, v in values.items() if k in CHANNELS and v is not None}
        if not vals:
            return
        ts = _naive_utc(ts)
        if self.samples and ts < self.samples[-1][0]:
            return  # out-of-order packet: keep the window monotonic
        self.samples.append((ts, vals))
        self._trim(ts)

    def background(self, now: datetime) -> dict:
        """{channel: background or None while learning}, plus "n" (samples in the window)."""
        self._trim(now)
        out: dict = {"n": len(self.samples)}
        for ch in CHANNELS:
            vals = [v[ch] for _, v in self.samples if ch in v]
            out[ch] = float(np.percentile(vals, PERCENTILE)) if len(vals) >= MIN_SAMPLES else None
        return out


def get_tracker(node_id: int) -> GasBackground:
    if node_id not in _trackers:
        _trackers[node_id] = GasBackground()
    return _trackers[node_id]


def is_seeded(node_id: int) -> bool:
    return node_id in _trackers


def seed(node_id: int, rows: Iterable[tuple]) -> GasBackground:
    """Fill a tracker from stored readings: iterable of (ts, mq2, mq7, mq135), any order."""
    t = get_tracker(node_id)
    for ts, mq2, mq7, mq135 in sorted(rows, key=lambda r: r[0]):
        t.add(ts, {"mq2": mq2, "mq7": mq7, "mq135": mq135})
    return t


def reset() -> None:
    _trackers.clear()


def background_series(timestamps, values, window_s: int = WINDOW_S, pct: float = PERCENTILE,
                      prior: Optional[list] = None, min_samples: int = MIN_SAMPLES) -> np.ndarray:
    """
    Background the live tracker would have had before each reading of a timeline
    (the reading itself excluded), for building training data.

    prior: optional list of (timestamp, value) that happened before the timeline,
    e.g. a stand-in for the hours a node sat in the room before a recording.
    Readings with fewer than `min_samples` history get NaN.
    """
    hist = list(prior or [])
    out = np.full(len(values), np.nan)
    for i, (ts, v) in enumerate(zip(timestamps, values)):
        cutoff = ts - timedelta(seconds=window_s)
        window = [x for t, x in hist if t >= cutoff and x is not None and not np.isnan(x)]
        if len(window) >= min_samples:
            out[i] = np.percentile(window, pct)
        hist.append((ts, v))
        # keep the list short
        if len(hist) > 4 * MAX_SAMPLES:
            hist = [(t, x) for t, x in hist if t >= cutoff]
    return out
