#!/usr/bin/env python3
"""SourceSense - one-command local runner.

    python run_local.py            # install what is missing, then run backend + frontend
    python run_local.py --help     # all options

What it does, in order:
  1. Checks Python (3.10+) and Node.js (20.19+ or 22.12+, needed by Vite).
  2. Creates backend/.venv and installs backend/requirements.txt into it
     (only when requirements.txt changed since the last install).
  3. Runs `npm ci` in frontend/ (only when package-lock.json changed).
  4. Starts the FastAPI backend on http://localhost:8000 and waits for /health.
  5. Starts the Vite dev server on http://localhost:5173.
  6. Streams both logs in this terminal. Ctrl+C stops everything.

It uses only the Python standard library, so it works before anything is
installed, on Windows, macOS and Linux. The database defaults to a local
SQLite file (backend/sourcesense.db); no PostgreSQL is needed.
"""
from __future__ import annotations

import argparse
import hashlib
import os
import shutil
import signal
import subprocess
import sys
import threading
import time
import urllib.error
import urllib.request
import webbrowser
from pathlib import Path

ROOT = Path(__file__).resolve().parent
BACKEND = ROOT / "backend"
FRONTEND = ROOT / "frontend"
VENV = BACKEND / ".venv"
IS_WIN = os.name == "nt"

MIN_PY = (3, 10)
# Vite 8 requires Node 20.19+ or 22.12+.
MIN_NODE = {20: (20, 19), 22: (22, 12)}

USE_COLOR = sys.stdout.isatty() and (not IS_WIN or "WT_SESSION" in os.environ or "TERM" in os.environ)
if IS_WIN:
    os.system("")  # enables ANSI escape handling in classic Windows consoles

# Child logs contain non-ASCII (Vite's arrows, uvicorn's box drawing). On a
# cp1252 console or a redirected stdout, printing them would raise
# UnicodeEncodeError, kill the log thread and leave the child's pipe undrained,
# which eventually blocks the server. Never let an unprintable character do that.
for _stream in (sys.stdout, sys.stderr):
    try:
        _stream.reconfigure(errors="replace")  # type: ignore[attr-defined]
    except (AttributeError, ValueError):
        pass


def c(code: str, text: str) -> str:
    return f"\033[{code}m{text}\033[0m" if USE_COLOR else text


def info(msg: str) -> None:
    print(c("92", "==> ") + msg, flush=True)


def warn(msg: str) -> None:
    print(c("93", "!!  ") + msg, flush=True)


def fail(msg: str) -> "None":
    print(c("91", "xx  ") + msg, flush=True)
    sys.exit(1)


# ── Checks ───────────────────────────────────────────────────────────────────

def check_python() -> None:
    if sys.version_info < MIN_PY:
        fail(f"Python {MIN_PY[0]}.{MIN_PY[1]}+ is required, found {sys.version.split()[0]}.")


def node_version() -> tuple[int, int, int] | None:
    node = shutil.which("node")
    if not node:
        return None
    out = subprocess.run([node, "--version"], capture_output=True, text=True).stdout.strip().lstrip("v")
    try:
        major, minor, patch = (int(x) for x in out.split(".")[:3])
    except ValueError:
        return None
    return major, minor, patch


def check_node() -> None:
    v = node_version()
    if v is None:
        fail("Node.js was not found. Install Node.js 22 LTS from https://nodejs.org and re-run.")
    major, minor, _ = v
    need = MIN_NODE.get(major)
    too_old = major < 20 or major == 21 or (need is not None and (major, minor) < need)
    if too_old:
        fail(f"Node.js {'.'.join(map(str, v))} is too old for Vite. Install Node.js 22 LTS (or 20.19+).")
    if not shutil.which("npm"):
        fail("npm was not found next to Node.js. Reinstall Node.js from https://nodejs.org.")


# ── Install steps (skipped when nothing changed) ─────────────────────────────

def file_hash(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


def stamp_ok(stamp: Path, source: Path) -> bool:
    return stamp.exists() and stamp.read_text().strip() == file_hash(source)


def write_stamp(stamp: Path, source: Path) -> None:
    stamp.write_text(file_hash(source))


def venv_python() -> Path:
    return VENV / ("Scripts/python.exe" if IS_WIN else "bin/python")


def ensure_backend(force: bool) -> None:
    req = BACKEND / "requirements.txt"
    stamp = VENV / ".sourcesense-requirements.sha256"
    if not venv_python().exists():
        info("Creating Python virtual environment in backend/.venv")
        subprocess.run([sys.executable, "-m", "venv", str(VENV)], check=True)
    if force or not stamp_ok(stamp, req):
        info("Installing backend dependencies (first run takes a few minutes)")
        py = str(venv_python())
        subprocess.run([py, "-m", "pip", "install", "--upgrade", "pip", "-q"], check=True)
        subprocess.run([py, "-m", "pip", "install", "-r", str(req)], check=True)
        write_stamp(stamp, req)
    else:
        info("Backend dependencies are up to date")


def npm_cmd() -> list[str]:
    # On Windows npm is a .cmd shim; resolve it so we can run it without shell=True.
    return [shutil.which("npm") or "npm"]


def ensure_frontend(force: bool) -> None:
    lock = FRONTEND / "package-lock.json"
    stamp = FRONTEND / "node_modules" / ".sourcesense-lock.sha256"
    if force or not stamp_ok(stamp, lock):
        info("Installing frontend dependencies with npm ci")
        subprocess.run(npm_cmd() + ["ci", "--no-audit", "--no-fund"], cwd=FRONTEND, check=True)
        write_stamp(stamp, lock)
    else:
        info("Frontend dependencies are up to date")


# ── Process management ───────────────────────────────────────────────────────

procs: list[tuple[str, subprocess.Popen]] = []


def pump(name: str, color: str, proc: subprocess.Popen) -> None:
    prefix = c(color, f"[{name}]")
    assert proc.stdout is not None
    for raw in iter(proc.stdout.readline, b""):
        try:
            print(f"{prefix} {raw.decode('utf-8', errors='replace').rstrip()}", flush=True)
        except (UnicodeEncodeError, OSError):
            pass  # keep draining the pipe even if this line cannot be shown


def start(name: str, color: str, cmd: list[str], cwd: Path, env: dict[str, str]) -> subprocess.Popen:
    kwargs: dict = {}
    if IS_WIN:
        kwargs["creationflags"] = subprocess.CREATE_NEW_PROCESS_GROUP
    else:
        kwargs["start_new_session"] = True  # own process group, so we can stop children too
    proc = subprocess.Popen(cmd, cwd=cwd, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, **kwargs)
    procs.append((name, proc))
    threading.Thread(target=pump, args=(name, color, proc), daemon=True).start()
    return proc


def stop_all() -> None:
    for _name, proc in reversed(procs):
        if proc.poll() is not None:
            continue
        try:
            if IS_WIN:
                subprocess.run(["taskkill", "/T", "/F", "/PID", str(proc.pid)], capture_output=True)
            else:
                os.killpg(proc.pid, signal.SIGTERM)
        except (ProcessLookupError, PermissionError):
            pass
    deadline = time.time() + 8
    for _name, proc in procs:
        try:
            proc.wait(timeout=max(0.1, deadline - time.time()))
        except subprocess.TimeoutExpired:
            if not IS_WIN:
                try:
                    os.killpg(proc.pid, signal.SIGKILL)
                except ProcessLookupError:
                    pass


def port_in_use(port: int) -> bool:
    import socket

    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
        s.settimeout(0.5)
        return s.connect_ex(("127.0.0.1", port)) == 0


def wait_for_health(url: str, proc: subprocess.Popen, timeout: float) -> bool:
    deadline = time.time() + timeout
    while time.time() < deadline:
        if proc.poll() is not None:
            return False
        try:
            with urllib.request.urlopen(url, timeout=2) as r:  # noqa: S310 - local URL
                if r.status == 200:
                    return True
        except (urllib.error.URLError, ConnectionError, TimeoutError, OSError):
            pass
        time.sleep(1)
    return False


# ── Main ─────────────────────────────────────────────────────────────────────

def main() -> int:
    p = argparse.ArgumentParser(description="Run SourceSense locally (backend + frontend) with one command.")
    p.add_argument("--api-port", type=int, default=8000, help="backend port (default 8000)")
    p.add_argument("--ui-port", type=int, default=5173, help="frontend port (default 5173)")
    p.add_argument("--no-sim", action="store_true",
                   help="do not start the built-in city simulator; only real devices and your own test scripts send data")
    p.add_argument("--backend-only", action="store_true", help="run the API only")
    p.add_argument("--no-browser", action="store_true", help="do not open the dashboard in a browser")
    p.add_argument("--reinstall", action="store_true", help="force reinstall of backend and frontend dependencies")
    p.add_argument("--setup-only", action="store_true", help="install dependencies and exit")
    p.add_argument("--skip-install", action="store_true", help="skip dependency checks and start straight away")
    args = p.parse_args()

    check_python()
    if not args.backend_only:
        check_node()

    if not args.skip_install:
        ensure_backend(args.reinstall)
        if not args.backend_only:
            ensure_frontend(args.reinstall)
    elif not venv_python().exists():
        fail("backend/.venv does not exist yet. Run without --skip-install once.")

    if args.setup_only:
        info("Setup finished. Start everything with: python run_local.py")
        return 0

    for port in [args.api_port] + ([] if args.backend_only else [args.ui_port]):
        if port_in_use(port):
            fail(f"Port {port} is already in use. Stop the other process or pick another port "
                 f"(--api-port / --ui-port).")

    api_url = f"http://localhost:{args.api_port}"
    ui_url = f"http://localhost:{args.ui_port}"

    backend_env = os.environ.copy()
    backend_env["PORT"] = str(args.api_port)  # the built-in simulator posts to this port
    backend_env["PYTHONUNBUFFERED"] = "1"
    backend_env["SIMULATOR_ENABLED"] = "false" if args.no_sim else backend_env.get("SIMULATOR_ENABLED", "true")
    if not args.backend_only and "CORS_ORIGINS" not in backend_env:
        backend_env["CORS_ORIGINS"] = (
            f'["http://localhost:{args.ui_port}","http://127.0.0.1:{args.ui_port}","http://localhost:3000"]'
        )

    if not (BACKEND / ".env").exists():
        info("No backend/.env found: using defaults (SQLite database at backend/sourcesense.db)")
    else:
        info("Using settings from backend/.env")

    try:
        info(f"Starting backend on {api_url}")
        backend = start("api", "96", [str(venv_python()), "-m", "uvicorn", "app.main:app",
                                      "--host", "0.0.0.0", "--port", str(args.api_port),
                                      "--reload", "--reload-dir", "app"],
                        BACKEND, backend_env)
        if not wait_for_health(f"{api_url}/health", backend, timeout=180):
            stop_all()
            fail("The backend did not become healthy. Read the [api] log lines above for the error.")
        info("Backend is healthy")

        if not args.backend_only:
            ui_env = os.environ.copy()
            ui_env["VITE_API_URL"] = api_url
            ui_env["VITE_WS_URL"] = f"ws://localhost:{args.api_port}"
            info(f"Starting frontend on {ui_url}")
            start("ui", "95", npm_cmd() + ["run", "dev", "--", "--port", str(args.ui_port), "--strictPort"],
                  FRONTEND, ui_env)

        print()
        print(c("1", "  SourceSense is running"))
        if not args.backend_only:
            print(f"    Dashboard   {ui_url}")
        print(f"    API         {api_url}")
        print(f"    API docs    {api_url}/docs")
        print(f"    Simulator   {'off (--no-sim)' if args.no_sim else 'on (built-in city simulator, labelled (Sim))'}")
        print("    Press Ctrl+C to stop.\n", flush=True)

        if not args.backend_only and not args.no_browser:
            threading.Timer(3, lambda: webbrowser.open(ui_url)).start()

        while True:
            for name, proc in procs:
                if proc.poll() is not None:
                    warn(f"{name} exited with code {proc.returncode}; stopping the rest.")
                    stop_all()
                    return proc.returncode or 1
            time.sleep(1)
    except KeyboardInterrupt:
        print()
        info("Stopping SourceSense...")
        stop_all()
        return 0


if __name__ == "__main__":
    sys.exit(main())
