@echo off
setlocal
cd /d "%~dp0"

if not exist bineal_estate_system.exe call build.bat
if errorlevel 1 exit /b 1

bineal_estate_system.exe
