"""
SourceSense – Safety & approval gate for cloud-dispatched actions.

``relay_action`` is kept as the field name for API/DB compatibility. It no
longer drives hardware: "ON" means the cloud dispatches the action plan,
"OFF" means nothing is dispatched.
"""
import logging

logger = logging.getLogger(__name__)

MIN_CONFIDENCE = 70.0      # source match from the classifier, %
MIN_SENSOR_TRUST = 80.0    # sensor trust score, %


def safety_gate(node_id: int, control_mode: str, optimizer_decision: dict) -> dict:
    """
    Validates an optimizer plan before dispatch.
    Modes: MANUAL (operator approves), SIMULATION (logged, marked simulated), AUTONOMOUS.
    """
    action = optimizer_decision.get("action", "NONE")

    if action == "NONE":
        return {"relay_action": "OFF", "reason": optimizer_decision.get("reason") or "No action needed", "is_safe": True}

    reason = optimizer_decision.get("reason", "")
    # The two are checked on their own; "confidence" in the plan is their product.
    confidence = optimizer_decision.get("source_confidence", optimizer_decision.get("confidence")) or 0
    trust = optimizer_decision.get("sensor_trust")

    held = None
    if confidence < MIN_CONFIDENCE:
        held = f"source confidence {confidence:.0f}% is below {MIN_CONFIDENCE:.0f}%"
    elif trust is not None and trust < MIN_SENSOR_TRUST:
        held = f"sensor trust {trust:.0f}% is below {MIN_SENSOR_TRUST:.0f}%"
    if held:
        msg = f"Held: {held}. {reason}"
        logger.warning(msg)
        return {"relay_action": "OFF", "reason": msg[:256], "is_safe": False}

    if control_mode == "MANUAL":
        msg = f"Awaiting operator approval: {reason}"
        return {"relay_action": "OFF", "reason": msg[:256], "is_safe": True}

    if control_mode == "SIMULATION":
        msg = f"SIMULATION: {reason}"
        return {"relay_action": "ON", "reason": msg[:256], "is_safe": True, "simulated": True}

    if control_mode == "AUTONOMOUS":
        msg = f"Dispatched. {reason}"
        return {"relay_action": "ON", "reason": msg[:256], "is_safe": True, "simulated": False}

    return {"relay_action": "OFF", "reason": "Unknown control mode", "is_safe": False}
