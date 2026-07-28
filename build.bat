@echo off
setlocal
cd /d "%~dp0"

where cl >nul 2>nul
if errorlevel 1 (
    echo Microsoft C++ compiler was not found.
    echo Open this folder from a Visual Studio Developer Command Prompt.
    exit /b 1
)

if not exist bin mkdir bin
cl /nologo /EHsc /std:c++17 /W4 src\main.cpp /Fe:bineal_estate_system.exe
if errorlevel 1 exit /b 1

echo.
echo Build completed: bineal_estate_system.exe
