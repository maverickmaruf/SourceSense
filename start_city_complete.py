"""Deprecated: kept so old instructions still work. Use `python run_local.py`.

The backend already starts the 25-node city simulator itself (SIMULATOR_ENABLED),
so launching city_sensors.py again here used to send every reading twice.
"""
import runpy
import sys
from pathlib import Path

if __name__ == "__main__":
    print("start_city_complete.py now forwards to run_local.py")
    sys.argv[0] = str(Path(__file__).with_name("run_local.py"))
    runpy.run_path(sys.argv[0], run_name="__main__")
