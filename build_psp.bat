@echo off
setlocal
cd /d "%~dp0"

echo [1/3] Compilando cuphead_core para mipsel-sony-psp...
pushd core
set "RUSTFLAGS=-C target-feature=+noabicalls,+single-float,+nooddspreg -C relocation-model=static"
cargo +nightly build --target mipsel-sony-psp -Z build-std=core,compiler_builtins --release
set "EC=%ERRORLEVEL%"
set "RUSTFLAGS="
popd
if not "%EC%"=="0" exit /b %EC%

echo [2/3] Compilando platforms\psp via WSL Ubuntu-24.04...
pushd platforms\psp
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

echo Listo: builds\psp\EBOOT.PBP
if exist "%LOCALAPPDATA%\Programs\PPSSPP\PPSSPPWindows64.exe" (
    echo Para probar en PPSSPP: "%LOCALAPPDATA%\Programs\PPSSPP\PPSSPPWindows64.exe" "%~dp0builds\psp\EBOOT.PBP"
)
