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
    """Environment-only view (DEVICE_KEYS set). The effective state, which also
    honours the Settings page, comes from ``device_auth_state``."""
    return bool(parse_device_keys(settings.device_keys))


def _matches(candidate: str, allowed: set[str]) -> bool:
    return any(hmac.compare_digest(candidate, k) for k in allowed)


def merged_keys(stored_keys: Optional[dict] = None) -> dict[str, set[str]]:
    """Keys from DEVICE_KEYS plus keys saved on the Settings page ({"30": "key"})."""
    keys = parse_device_keys(settings.device_keys)
    for node, key in (stored_keys or {}).items():
        if key:
            keys.setdefault(str(node), set()).add(str(key))
    return keys


def protection_active(protection: Optional[bool], keys: dict[str, set[str]]) -> bool:
    """
    protection None  -> never set on the Settings page: on when any key exists
                        (the behaviour before the switch existed).
    protection False -> off: every device may upload without a key.
    protection True  -> on: uploads need a valid key.
    """
    if protection is None:
        return bool(keys)
    return bool(protection)


def check_device_key(
    node_id: int,
    x_device_key: Optional[str],
    protection: Optional[bool] = None,
    stored_keys: Optional[dict] = None,
) -> None:
    """
    Accept an upload for `node_id` if protection is off, or if it carries a key
    configured for that node (or a "*" key, or the simulator's per-process key).
    """
    import os

    keys = merged_keys(stored_keys)
    if not protection_active(protection, keys):
        return
    if not x_device_key:
        raise HTTPException(status.HTTP_401_UNAUTHORIZED, "Missing X-Device-Key header (device key protection is on).")
    sim_key = os.environ.get(SIMULATOR_KEY_ENV)
    if sim_key and hmac.compare_digest(x_device_key, sim_key):
        return
    allowed = keys.get(str(node_id), set()) | keys.get("*", set())
    if allowed and _matches(x_device_key, allowed):
        return
    raise HTTPException(status.HTTP_403_FORBIDDEN, f"Device key not valid for node {node_id}.")


# ── Settings stored in the database (Settings page) ──────────────────────────
PROTECTION_KEY = "device_key_protection"
STORED_KEYS_KEY = "device_keys"


async def load_device_auth(db) -> tuple[Optional[bool], dict]:
    """(protection switch or None, stored keys {node_id: key}) from app_settings."""
    from sqlalchemy import select
    from app.models.app_setting import AppSetting

    rows = (await db.execute(
        select(AppSetting).where(AppSetting.key.in_([PROTECTION_KEY, STORED_KEYS_KEY]))
    )).scalars().all()
    values = {r.key: r.value for r in rows}
    prot = values.get(PROTECTION_KEY)
    protection = None if not isinstance(prot, dict) or "enabled" not in prot else bool(prot["enabled"])
    stored = values.get(STORED_KEYS_KEY) or {}
    return protection, stored if isinstance(stored, dict) else {}


async def check_device_key_db(db, node_id: int, x_device_key: Optional[str]) -> None:
    protection, stored = await load_device_auth(db)
    check_device_key(node_id, x_device_key, protection, stored)
