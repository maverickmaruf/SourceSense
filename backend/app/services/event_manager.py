"""
SourceSense – Continuous-source timer.

An action needs the SAME pollution source detected without a break for the
whole persistence window. The timer restarts when:
  - the AQI drops below the action level,
  - no pollution source is identified ("unknown" or "clean"),
  - a different source is detected,
  - the node goes silent for longer than MAX_GAP_SEC (the same limit after
    which the dashboard calls a node offline), or its clock jumps back.
"""
from typing import Any, Dict, Optional

# Bandwidth-saver nodes send a heartbeat every 2 min, so the limit sits above that.
MAX_GAP_SEC = 180
NOT_A_SOURCE = (None, "", "unknown", "clean")


class EventManager:
    def __init__(self):
        self.events: Dict[int, Dict[str, Any]] = {}

    def process_reading(
        self,
        node_id: int,
        aqi: Optional[float],
        threshold: float,
        classifier_label: Optional[str],
        timestamp,
        persistence_sec: int = 300,
    ) -> str:
        """Update the node's timer. Returns NORMAL, UNCONFIRMED or CONFIRMED."""
        ctx = self.events.setdefault(
            node_id, {"state": "NORMAL", "source": None, "since": None, "last": None})

        if aqi is None or aqi < threshold or classifier_label in NOT_A_SOURCE:
            ctx.update(state="NORMAL", source=None, since=None, last=None)
            return ctx["state"]

        step = (timestamp - ctx["last"]).total_seconds() if ctx["last"] is not None else None
        broken = (
            step is None
            or classifier_label != ctx["source"]
            or abs(step) > MAX_GAP_SEC
            or timestamp < ctx["since"]
        )
        if broken:
            ctx.update(source=classifier_label, since=timestamp, last=timestamp)
        else:
            ctx["last"] = max(ctx["last"], timestamp)  # a slightly late packet keeps the timer

        confirmed = (timestamp - ctx["since"]).total_seconds() >= persistence_sec
        ctx["state"] = "CONFIRMED" if confirmed else "UNCONFIRMED"
        return ctx["state"]

    def elapsed_sec(self, node_id: int, timestamp) -> float:
        """Seconds the current source has been detected without a break (0 if none)."""
        since = self.events.get(node_id, {}).get("since")
        return max(0.0, (timestamp - since).total_seconds()) if since is not None else 0.0


event_manager = EventManager()
