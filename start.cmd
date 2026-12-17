@echo off
cd /d "%~dp0"
if exist .git\stop ren .git\stop stopped-%RANDOM%
start "CF metadata" /min powershell.exe -NoProfile -ExecutionPolicy Bypass -File collect.ps1
start "CF source" /min powershell.exe -STA -NoProfile -ExecutionPolicy Bypass -File source.ps1
