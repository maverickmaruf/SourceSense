@echo off
REM SourceSense - one-command local start (Windows). Same as: python run_local.py
cd /d "%~dp0"
where python >nul 2>nul || (echo Python 3.10+ is required: https://www.python.org/downloads/ & pause & exit /b 1)
python run_local.py %*
if errorlevel 1 pause
