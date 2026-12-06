"""
SourceSense – Safety & approval gate for cloud-dispatched actions.

``relay_action`` is kept as the field name for API/DB compatibility. It no
longer drives hardware: "ON" means the cloud dispatches the action plan,
"OFF" means nothing is dispatched.
"""
import logging

logger = logging.getLogger(__name__)

MIN_CONFIDENCE = 25.0
AUTONOMOUS_FULL_CONFIDENCE = 70.0


def safety_gate(node_id: int, control_mode: str, optimizer_decision: dict) -> dict:
    """
    Validates an optimizer plan before dispatch.
    Modes: MANUAL (operator approves), SIMULATION (logged, marked simulated), AUTONOMOUS.
    """
    action = optimizer_decision.get("action", "NONE")

    if action == "NONE":
        return {"relay_action": "OFF", "reason": optimizer_decision.get("reason") or "No action needed", "is_safe": True}

    confidence = optimizer_decision.get("confidence", 0) or 0
    reason = optimizer_decision.get("reason", "")

    if confidence < MIN_CONFIDENCE:
        msg = f"Held: combined confidence too low ({confidence:.1f}%). {reason}"
        logger.warning(msg)
        return {"relay_action": "OFF", "reason": msg[:256], "is_safe": False}

    if control_mode == "MANUAL":
        msg = f"Awaiting operator approval: {reason}"
        return {"relay_action": "OFF", "reason": msg[:256], "is_safe": True}

    if control_mode == "SIMULATION":
        msg = f"SIMULATION: {reason}"
        return {"relay_action": "ON", "reason": msg[:256], "is_safe": True, "simulated": True}

    if control_mode == "AUTONOMOUS":
        prefix = "Dispatched" if confidence >= AUTONOMOUS_FULL_CONFIDENCE else "Dispatched (lower confidence, verify on site)"
        msg = f"{prefix}. {reason}"
        return {"relay_action": "ON", "reason": msg[:256], "is_safe": True, "simulated": False}

    return {"relay_action": "OFF", "reason": "Unknown control mode", "is_safe": False}
