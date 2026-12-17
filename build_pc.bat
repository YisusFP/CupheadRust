@echo off
setlocal
cd /d "%~dp0"

where cl >nul 2>nul || call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul

pushd core
cargo build --release
if errorlevel 1 (
    popd
    exit /b 1
)
popd

if not exist builds\pc\obj mkdir builds\pc\obj

if not exist builds\pc\assets mklink /J builds\pc\assets "%CD%\assets" || exit /b 1
cl /nologo /O2 /EHsc /I third_party\SDL2\include /I third_party\stb /I shared /I platforms\pc shared\*.cpp platforms\pc\*.cpp /Fe:builds\pc\cuphead_demake.exe /Fo:builds\pc\obj\ /link core\target\release\cuphead_core.lib third_party\SDL2\lib\x64\SDL2.lib ws2_32.lib userenv.lib bcrypt.lib ntdll.lib advapi32.lib synchronization.lib /SUBSYSTEM:CONSOLE
if errorlevel 1 exit /b 1

copy /Y third_party\SDL2\lib\x64\SDL2.dll builds\pc\ >nul
exit /b %errorlevel%