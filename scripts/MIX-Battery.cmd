@echo off
powershell.exe -NoProfile -ExecutionPolicy RemoteSigned -File "%~dp0Read-MixBattery.ps1"
pause
