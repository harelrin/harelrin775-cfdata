@echo off
cd /d "%~dp0"
if exist .git\stop ren .git\stop stopped-%RANDOM%
start "CF Data" powershell.exe -NoProfile -STA -ExecutionPolicy Bypass -File source.ps1
