@echo off
setlocal
cd /d "%~dp0..\.."
cargo build --release --manifest-path core/Cargo.toml || exit /b 1
call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
cl /nologo /std:c++17 /EHsc tools\test_steam_live.cpp core\target\release\cuphead_core.lib ws2_32.lib userenv.lib ntdll.lib bcrypt.lib synchronization.lib advapi32.lib /Fo"%~1\prueba.obj" /Fe"%~1\prueba.exe" || exit /b 1
"%~1\prueba.exe" "%~1\steam_take.bin" "%~1\steam_actual.bin" || exit /b 1
echo Listo.
