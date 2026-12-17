@echo off
setlocal
pushd "%~dp0builds\pc" 2>nul || goto missing_build
for %%F in (cuphead_demake.exe SDL2.dll) do if not exist "%%F" (
    echo Falta %%F en builds\pc.
    popd
    goto missing_build
)
for %%D in (audio fonts title_menu map_ui intro_cutscene world1_sprites) do (
    if not exist "assets\%%D\" (
        echo Falta builds\pc\assets\%%D. Revisa el enlace a la carpeta assets del proyecto.
        popd
        goto failed
    )
)
".\cuphead_demake.exe" %*
set "result=%errorlevel%"
popd
if not "%result%"=="0" echo El juego se cerro con codigo %result%.
exit /b %result%

:missing_build
echo Ejecuta build.bat pc desde la carpeta del proyecto.
:failed
if not defined CI pause
exit /b 1
