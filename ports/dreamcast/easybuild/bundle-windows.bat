@echo off
rem Sonic Unleashed for Dreamcast - easy builder (self-contained). Double-click me.
rem Needs Windows 10 2004+ or Windows 11 with WSL2 (the window offers to install it). No Python, no Docker.
cd /d "%~dp0"
if not exist "%~dp0rootfs.tar.gz" (
  echo Please unzip the whole zip file first ^(right click - Extract All^), then double-click BUILD-WINDOWS.bat in the unzipped folder.
  pause
  exit /b 1
)
powershell.exe -NoProfile -ExecutionPolicy Bypass -STA -File "%~dp0SonicDCBuilder.ps1"
if errorlevel 1 pause
