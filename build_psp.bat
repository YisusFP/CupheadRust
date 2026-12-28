@echo off
setlocal
cd /d "%~dp0"

set "MODE=%~1"
if "%MODE%"=="" set "MODE=casual"
if /i "%MODE%"=="casual" goto check_ok
if /i "%MODE%"=="dev" goto check_ok
if /i "%MODE%"=="both" goto check_ok
echo Uso: build_psp.bat [casual ^| dev ^| both]
exit /b 2
:check_ok

echo [1/3] Compilando cuphead_core para mipsel-sony-psp...
pushd core
set "RUSTFLAGS=-C target-feature=+noabicalls,+single-float,+nooddspreg -C relocation-model=static"
cargo +nightly build --target mipsel-sony-psp -Z build-std=core,compiler_builtins --release --config "profile.release.opt-level=\"s\"" --config profile.release.codegen-units=1
set "EC=%ERRORLEVEL%"
set "RUSTFLAGS="
popd
if not "%EC%"=="0" exit /b %EC%

if /i "%MODE%"=="dev" goto build_dev

echo [2/3] Compilando edicion casual (builds\psp\EBOOT.PBP)...
pushd platforms\psp
if exist EBOOT.PBP del /Q EBOOT.PBP
if exist PARAM.SFO del /Q PARAM.SFO
<nul wsl -d Ubuntu-24.04 -u root -- bash -lc "make -j4 all"
set "EC=%ERRORLEVEL%"
popd
if not "%EC%"=="0" exit /b %EC%

echo [3/3] Preparando builds\psp\EBOOT.PBP y assets...
if not exist builds\psp mkdir builds\psp
python platforms\psp\pack.py
if errorlevel 1 exit /b 1
copy /Y platforms\psp\EBOOT.PBP builds\psp\EBOOT.PBP >nul
if errorlevel 1 exit /b 1
echo Listo (Casual): builds\psp\EBOOT.PBP

if /i not "%MODE%"=="both" goto done

:build_dev
echo [Dev] Compilando edicion tecnica / Como se hizo (builds\psp-dev\EBOOT.PBP)...
pushd platforms\psp
if exist EBOOT.PBP del /Q EBOOT.PBP
if exist PARAM.SFO del /Q PARAM.SFO
<nul wsl -d Ubuntu-24.04 -u root -- bash -lc "make -j4 DEV=1 all"
set "EC=%ERRORLEVEL%"
popd
if not "%EC%"=="0" exit /b %EC%
if not exist builds\psp-dev mkdir builds\psp-dev
copy /Y platforms\psp\EBOOT.PBP builds\psp-dev\EBOOT.PBP >nul
if errorlevel 1 exit /b 1
echo Listo (Dev): builds\psp-dev\EBOOT.PBP (comparte assets con builds\psp\assets)

:done
if exist "%LOCALAPPDATA%\Programs\PPSSPP\PPSSPPWindows64.exe" (
    echo Para probar en PPSSPP: "%LOCALAPPDATA%\Programs\PPSSPP\PPSSPPWindows64.exe" "%~dp0builds\psp\EBOOT.PBP"
)
