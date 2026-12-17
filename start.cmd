@echo off
cd /d "%~dp0"
start "CF Data" powershell.exe -NoProfile -STA -WindowStyle Hidden -ExecutionPolicy Bypass -File source.ps1
