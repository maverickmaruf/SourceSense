"""
SourceSense – Sensor Trust & Fusion Layer.
"""
import logging
from typing import Optional

logger = logging.getLogger(__name__)

# State dictionary to hold historical node trust context
# node_id -> {"trust_score": float, "last_pm10": float, "consecutive_errors": int}
_trust_context = {}

# Largest PM10 change (ug/m3) between two consecutive readings (~5 s apart)
# that is still treated as physically plausible. Real construction plumes can
# rise by several hundred ug/m3 within seconds, so the bar sits well above that;
# a PMS7003 tops out near 1000 ug/m3, so a larger step is almost always a
# glitch (serial framing error, fan stall, condensation on the optics).
JUMP_THRESHOLD_UG_M3 = 600.0

# Each failed gas channel lowers the trust ceiling by this much for that
# packet, never below the floor. Not cumulative over time.
GAS_FAULT_CAP_PENALTY = 15.0
GAS_FAULT_FLOOR = 55.0

def get_sensor_trust(node_id: int, current_pm10: Optional[float], quality_flags: dict) -> float:
    """
    Calculate a dynamic trust score for a sensor (0-100%).
    Penalizes missing values, impossible jumps, or quality flags.
    """
    if node_id not in _trust_context:
        _trust_context[node_id] = {"trust_score": 100.0, "last_pm10": current_pm10, "consecutive_errors": 0}
        
    ctx = _trust_context[node_id]

    # Gas-channel faults (an MQ that reads 0 or fails) cap trust at a fixed
    # level instead of draining it on every packet: the classifier already
    # leaves that channel out and says so, and AQI, forecast and dispatch rest
    # on the PM sensor. Before this, a node whose MQ-7 failed on every other
    # packet (node 30, DUET) fell to 0 trust and every advisory was held.
    flags = {k: v for k, v in (quality_flags or {}).items() if k != "gap_minutes"}
    # An MQ channel "below_detection" (sitting under the ESP32 ADC floor in
    # clean air) is a valid low reading, not a fault.
    gas_faults = [k for k, v in flags.items() if k.startswith("mq") and v == "failed_read"]
    core_flags = [k for k in flags if not k.startswith("mq")]
    ceiling = max(GAS_FAULT_FLOOR, 100.0 - GAS_FAULT_CAP_PENALTY * len(gas_faults))

    # Base penalities (PM, humidity, timestamp and other core channels)
    if core_flags:
        penalty = len(core_flags) * 5.0
        ctx["trust_score"] -= penalty
        ctx["consecutive_errors"] += 1
    else:
        # Recover slowly
        ctx["trust_score"] = min(100.0, ctx["trust_score"] + 2.0)
        ctx["consecutive_errors"] = 0

    # Value jump anomalies
    if current_pm10 is not None and ctx["last_pm10"] is not None:
        jump = abs(current_pm10 - ctx["last_pm10"])
        if jump > JUMP_THRESHOLD_UG_M3:
            ctx["trust_score"] -= 20.0
            ctx["consecutive_errors"] += 1
    
    # Hard bounds
    ctx["trust_score"] = max(0.0, min(100.0, ctx["trust_score"]))
    
    # Update state
    if current_pm10 is not None:
        ctx["last_pm10"] = current_pm10

    return round(min(ctx["trust_score"], ceiling), 1)

def apply_sensor_fusion(node_id: int, readings_pool: list, trust_scores: dict) -> float:
    """
    Future implementation: use neighbor sensors to estimate value if this sensor is untrusted.
    """
    pass
