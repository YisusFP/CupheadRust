@echo off
setlocal
cd /d "%~dp0..\..\core"
set "RUSTFLAGS=-C target-feature=+noabicalls,+single-float,+nooddspreg -C relocation-model=static"
cargo +nightly build --target mipsel-sony-psp -Z build-std=core,compiler_builtins --release || exit /b 1
cd /d "%~dp0..\..\platforms\psp"
wsl -d Ubuntu-24.04 -- env PSPDEV=/opt/pspdev PATH=/opt/pspdev/bin:/usr/bin:/bin make -j6 LIVE=1 CupheadLive.prx || exit /b 1
echo Listo. Reinicia el monitor para cargar la nueva version.
