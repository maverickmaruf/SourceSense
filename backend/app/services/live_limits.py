"""How long a node may be silent before it counts as offline.

Shared by the live status (routers/nodes.py) and the 5-minute action timer
(routers/readings.py), so both call the same silence "not continuous".
"""
from typing import Optional

CONTINUOUS_OFFLINE_S = 10    # continuous nodes send every 2-5 s
SAVER_OFFLINE_S = 180        # bandwidth saver: 2 min heartbeat + margin


def offline_after_s(mode: Optional[str]) -> int:
    """Limit for a declared upload mode; an undeclared mode may be a saver node."""
    return CONTINUOUS_OFFLINE_S if mode == "continuous" else SAVER_OFFLINE_S
