@echo off
setlocal
cd /d "%~dp0"
if /i "%~1"=="pc" goto pc
if /i "%~1"=="psp" goto psp
if /i "%~1"=="psp-dev" goto psp_dev
if /i "%~1"=="psp-both" goto psp_both
if /i "%~1"=="all" goto pc
if /i "%~1"=="test" goto test
if /i "%~1"=="installer" goto installer
echo Uso: build.bat pc ^| psp ^| psp-dev ^| psp-both ^| all ^| test ^| installer
exit /b 2
:pc
call build_pc.bat
if errorlevel 1 exit /b 1
if /i "%~1"=="pc" exit /b 0
:psp
call build_psp.bat casual
exit /b %errorlevel%
:psp_dev
call build_psp.bat dev
exit /b %errorlevel%
:psp_both
call build_psp.bat both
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
