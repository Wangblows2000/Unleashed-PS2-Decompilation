@echo off
rem Double-click me. Needs: Python 3 (python.org) and Docker Desktop (with WSL2).
cd /d "%~dp0"
set PY=
where py >nul 2>nul && set PY=py -3
if "%PY%"=="" where python >nul 2>nul && set PY=python
if "%PY%"=="" (
  echo Python 3 is missing. Install it from https://www.python.org/downloads/ ^(tick "Add python.exe to PATH"^), then double-click this file again.
  pause
  exit /b 1
)
where docker >nul 2>nul
if errorlevel 1 goto nodocker
docker info >nul 2>nul
if errorlevel 1 goto nodocker
%PY% easybuild.py %*
if errorlevel 1 pause
exit /b 0
:nodocker
echo Docker Desktop is not installed or not running.
echo Please install "Docker Desktop" from https://www.docker.com/products/docker-desktop/ ^(it needs WSL2: open PowerShell as admin, type: wsl --install, then restart^), start it, and double-click this file again.
pause
exit /b 1
