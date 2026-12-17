@echo off
setlocal
cd /d "%~dp0"
if /i "%~1"=="pc" goto pc
if /i "%~1"=="psp" goto psp
if /i "%~1"=="all" goto pc
if /i "%~1"=="test" goto test
if /i "%~1"=="installer" goto installer
echo Uso: build.bat pc ^| psp ^| all ^| test ^| installer
exit /b 2
:pc
call build_pc.bat
if errorlevel 1 exit /b 1
if /i "%~1"=="pc" exit /b 0
:psp
call build_psp.bat
exit /b %errorlevel%
:test
cd core
cargo test --release
if errorlevel 1 exit /b 1
cargo test --release -- golden_master --nocapture
exit /b %errorlevel%
:installer
powershell.exe -NoProfile -File installer\build.ps1
exit /b %errorlevel%
