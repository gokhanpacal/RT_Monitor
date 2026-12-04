@echo off
rem Starts RT Monitor with Python 3.11. Add --sim to try it without hardware.
py -3.11 "%~dp0main.py" %*
if errorlevel 1 pause
