@echo off
rem Verificador A/V de Hilda Berg (tools/avcheck) con MSVC. Uso:
rem   tools\avcheck\build_avcheck.bat                  compila
rem   tools\avcheck\build_avcheck.bat run [jefe]       corre sobre todas las trace_<jefe>_*.csv con _av.jsonl
rem                                                     (jefe por defecto: blimp) y falla si alguna categoria
rem                                                     empeora contra <traza>_avcheck_baseline.txt
rem   tools\avcheck\build_avcheck.bat baseline [jefe]  igual, pero reescribe las lineas base
rem Igual que build_avcheck.sh; los conteos los compara av_baseline.py (necesita python en el PATH).
setlocal
set HERE=%~dp0
set GAME=%HERE%..\..
set OUT=%GAME%\build\avcheck
where cl >nul 2>nul || call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul
if not exist "%OUT%" mkdir "%OUT%"

pushd "%GAME%\core"
cargo build --release --features avcheck --target-dir target\avcheck
if errorlevel 1 (
    popd
    exit /b 1
)
popd

set INC=/I "%GAME%\shared" /I "%GAME%\third_party\SDL2\include" /I "%HERE%."
cl /nologo /O2 /EHsc /std:c++17 /w %INC% /Ddraw_blimp_background=avreal_draw_blimp_background /Ddraw_blimp_foreground=avreal_draw_blimp_foreground /c "%GAME%\shared\render_blimp_bg.cpp" /Fo"%OUT%\render_blimp_bg.obj"
if errorlevel 1 exit /b 1
cl /nologo /O2 /EHsc /std:c++17 /w %INC% "%GAME%\shared\render_blimp.cpp" "%GAME%\shared\render_blimp_objects.cpp" "%HERE%sdl_shim.cpp" "%HERE%av_port.cpp" "%HERE%av_steam.cpp" "%HERE%av_audio.cpp" "%HERE%av_compare.cpp" "%HERE%av_capture.cpp" "%HERE%av_compare_pairs.cpp" "%HERE%av_report.cpp" "%HERE%av_main.cpp" "%OUT%\render_blimp_bg.obj" /Fo"%OUT%\\" /Fe"%OUT%\avcheck.exe" /link "%GAME%\core\target\avcheck\release\cuphead_core.lib" ws2_32.lib userenv.lib bcrypt.lib ntdll.lib advapi32.lib /SUBSYSTEM:CONSOLE
if errorlevel 1 exit /b 1
echo OK: %OUT%\avcheck.exe

set MODE=%1
if /I not "%MODE%"=="run" if /I not "%MODE%"=="baseline" goto :fin
set BOSS=%2
if "%BOSS%"=="" set BOSS=blimp
set T=%GAME%\core\src\tests\traces
set FAIL=0
set FOUND=0
for %%A in ("%T%\trace_%BOSS%_*_av.jsonl") do call :una "%%~fA"
if "%FOUND%"=="0" (
    echo sin trazas _av.jsonl para %BOSS%
    exit /b 2
)
endlocal & exit /b %FAIL%

:una
set FOUND=1
set "AV=%~1"
set "CSV=%AV:_av.jsonl=.csv%"
for %%C in ("%CSV%") do set "NAME=%%~nC"
"%OUT%\avcheck.exe" "%CSV%" --out "%OUT%" > "%OUT%\%NAME%.log"
python "%HERE%av_baseline.py" %MODE% "%OUT%\%NAME%.log" "%OUT%\%NAME%.counts" "%T%\%NAME%_avcheck_baseline.txt" %NAME%
if errorlevel 1 set FAIL=1
exit /b 0

:fin
endlocal
