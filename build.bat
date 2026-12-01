@echo off

where cl >nul 2>nul || call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul

pushd core
cargo build --release
if errorlevel 1 (
    popd
    exit /b 1
)
popd

if not exist build mkdir build

cl /nologo /O2 /EHsc /I third_party\SDL2\include /I third_party\stb plataform_pc\*.cpp /Fe:cuphead_demake.exe /Fo:build\ /link core\target\release\cuphead_core.lib third_party\SDL2\lib\x64\SDL2.lib ws2_32.lib userenv.lib bcrypt.lib ntdll.lib advapi32.lib synchronization.lib /SUBSYSTEM:CONSOLE
if errorlevel 1 exit /b 1

copy /Y third_party\SDL2\lib\x64\SDL2.dll . >nul
echo Compilado OK!
cuphead_demake.exe
