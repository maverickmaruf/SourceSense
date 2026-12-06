"""SourceSense – admin guard for write actions that change training data or models."""
import hmac
from typing import Optional

from fastapi import Header, HTTPException, Request, status

from app.config import settings

_LOCAL_HOSTS = {"127.0.0.1", "::1", "localhost", "testclient"}


def require_admin(request: Request, x_admin_key: Optional[str] = Header(default=None)) -> None:
    """
    Allow the request if it carries the configured X-Admin-Key.

    With no ADMIN_API_KEY configured, only requests from localhost are allowed,
    so local development works out of the box while a public deployment that
    forgot the key refuses remote callers instead of accepting everyone.
    """
    configured = settings.admin_api_key
    if configured:
        if x_admin_key and hmac.compare_digest(x_admin_key, configured):
            return
        raise HTTPException(status.HTTP_401_UNAUTHORIZED, "Missing or wrong X-Admin-Key header.")

    client_host = request.client.host if request.client else None
    if client_host in _LOCAL_HOSTS:
        return
    raise HTTPException(
        status.HTTP_403_FORBIDDEN,
        "Admin actions are disabled: set ADMIN_API_KEY on the server and send it as X-Admin-Key.",
    )


# ── Device keys for sensor uploads ────────────────────────────────────────────
# The built-in simulator runs as a child process of this server. It gets a
# random per-process key through this environment variable, so simulated
# uploads never need a configured secret and cannot be replayed after restart.
SIMULATOR_KEY_ENV = "SOURCESENSE_SIMULATOR_KEY"


def parse_device_keys(raw: Optional[str]) -> dict[str, set[str]]:
    """Parse "30:key1,31:key2,*:key3" into {"30": {"key1"}, "31": {...}, "*": {...}}."""
    keys: dict[str, set[str]] = {}
    for part in (raw or "").split(","):
        part = part.strip()
        if not part or ":" not in part:
            continue
        node, key = part.split(":", 1)
        node, key = node.strip(), key.strip()
        if node and key:
            keys.setdefault(node, set()).add(key)
    return keys


def device_auth_enabled() -> bool:
    return bool(parse_device_keys(settings.device_keys))


def _matches(candidate: str, allowed: set[str]) -> bool:
    return any(hmac.compare_digest(candidate, k) for k in allowed)


def check_device_key(node_id: int, x_device_key: Optional[str]) -> None:
    """
    Accept an upload for `node_id` if it carries a key configured for that node
    (or a "*" key, or the simulator's per-process key).

    With DEVICE_KEYS unset every upload is accepted, so a local run needs no
    setup; /health reports device_auth "off" so this is visible.
    """
    import os

    configured = parse_device_keys(settings.device_keys)
    if not configured:
        return
    if not x_device_key:
        raise HTTPException(status.HTTP_401_UNAUTHORIZED, "Missing X-Device-Key header.")
    sim_key = os.environ.get(SIMULATOR_KEY_ENV)
    if sim_key and hmac.compare_digest(x_device_key, sim_key):
        return
    allowed = configured.get(str(node_id), set()) | configured.get("*", set())
    if allowed and _matches(x_device_key, allowed):
        return
    raise HTTPException(status.HTTP_403_FORBIDDEN, f"Device key not valid for node {node_id}.")
