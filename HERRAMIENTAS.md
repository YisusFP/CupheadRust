# Herramientas y programas de desarrollo — CupheadRust (PSP)

Este inventario separa el **juego** (lo que juega el usuario en la PSP) de las **herramientas y programas** usados para desarrollarlo, medirlo y depurarlo desde PC.

> No se mueven scripts para no romper las rutas de `tools/panel/panel.py` ni los accesos directos de `D:\CupheadProyecto\Herramientas\`.

## 1. Ediciones del juego en PSP

| Edición | Compilación | Salida | Qué incluye |
|---|---|---|---|
| **Jugador (Casual)** | `build_psp.bat casual` o `build.bat psp` (o `make all` en `platforms/psp`) | `builds/psp/EBOOT.PBP` + `builds/psp/assets/` | Todas las optimizaciones seguras (`CUPHEAD_PSP_OPT`), 60 FPS por defecto, 333 MHz fijos, panel y CSVs desactivados, sin atajo `SELECT` ni `255` monedas. Carga 100% desde `ms0:/`. |
| **Técnica / Dev ("Cómo se hizo")** | `build_psp.bat dev` o `build.bat psp-dev` (o `make DEV=1 all` en `platforms/psp`) | `builds/psp-dev/EBOOT.PBP` (comparte `builds/psp/assets/`) | Mismas optimizaciones (`CUPHEAD_PSP_OPT`) + `CUPHEAD_PSP_DEV`: selector de práctica (`SELECT`), salto rápido en casa/tutorial, `255` monedas de prueba, menú técnico `L + R + START` (panel de rendimiento, filtros, HUD, fuentes, límite 60/Libre, detalle HQ Isla 1, CPU/batería, pruebas VFPU) y registros CSV locales. Carga 100% desde `ms0:/`, sin PC. |
| **CupheadLive (Laboratorio USB)** | `make LIVE=1 CupheadLive.prx` (o `+ LIVE_ME=1`) desde `platforms/psp` | `platforms/psp/CupheadLive.prx` | Todo lo de Dev + `CUPHEAD_LIVE`: ejecución por PSPLink, `host0:/` (`DLZ2` por bloques, `tree_bg_v1.gu`, `map_live.lz4`), grabación/replay (`live_tape.h`), control remoto (`live_pad.h`), capturas `host0:/shot_*.raw`, perfiles extremos `100..20 MHz`, telemetría `CH2`/`sendSlow` y Media Engine opcional (`LIVE_ME=1`). |

Para compilar Casual y Dev de una sola vez: `build_psp.bat both` (o `build.bat psp-both`).

## 2. Panel y flujo PSP Live (PC)

- **`tools/panel/panel.py` + `GUIA.txt`:** panel gráfico con accesos a compilación, PSP Live y pruebas (acceso rápido en `D:\CupheadProyecto\Herramientas\00 ABRIR PANEL.lnk`).
- **`tools/panel/live.cmd` y `tools/panel/prueba_pc.cmd`:** lanzadores de `CupheadLive.prx` y pruebas de PC.
- **`tools/psp_live.py`, `tools/psp_live.md`:** monitor USB/PSPLink, lectura de telemetría `CH2` y guía técnica de Live.
- **`tools/psp_practice.py`:** configuración y repetición de tomas de práctica en los 8 niveles sin pasar por el mapa.
- **`tools/psp_gamepad.py`, `tools/psp_pad.py`:** control/inyección de entradas para pruebas Live.
- **`D:\CupheadProyecto\ConsolaPSP\`:** entorno PSPLink (`psplink`, `pspsh`), `zadig.exe` (driver USB), `Consola PSP.cmd` y carpeta `host/`.
- **`D:\CupheadProyecto\CapturaUSB\`:** perfiles de OBS/captura USB (`psp-auto.lua`, `VisorGU`).

## 3. Medición, rendimiento y laboratorio Media Engine

- **`tools/psp_export_replays.py`:** exporta sesiones Live a CSV reproducible (`PSP_MEDICIONES.csv`).
- **`tools/psp_compare.py`, `tools/psp_draw_report.py`, `tools/psp_latency.py`, `tools/psp_pixels.py`, `tools/psp_audit.py`:** comparación de trazas, informes de dibujo, latencia y auditoría de píxeles.
- **`tools/psp_tree_chunks.py`, `tools/psp_lz4_tune.py`, `tools/test_psp_lz4_tune.py`:** generación y ajuste de bancos experimentales `DLZ2` (`forest_chunks.lz4`, `tree_chunks.lz4`).
- **`tools/psp_me/` (`Makefile`, `main.cpp`, `av.h`, `run.py`, `README.md`):** laboratorio `PageBench` del Media Engine (usa `D:\CupheadProyecto\LabME\` con `psp-media-engine-custom-core` y `psp-media-engine-mist`, licencia MIT).
- **`platforms/psp/check_clock.cpp`, `check_prediction.cpp`, `check_tree_perf.cpp`:** comprobaciones estáticas (`static_assert`) de políticas de reloj, predicción y compactación de muestras.
- **`D:\CupheadProyecto\Informes\PSP-1000-20261219\`:** informes HTML con CSV incrustado (`PSP_RENDIMIENTO.html`, `PSP_ESTABILIDAD.html`).

## 4. Fidelidad, Golden Master y verificación

- **`tools/GoldenMasterMod/` + `tools/GoldenMasterRecorder.cs`:** mod de captura de referencia desde el juego original en Unity/Steam.
- **`tools/steam_to_live.py`, `tools/test_steam_live.cpp`, `tools/test_steam_to_live.py`:** conversión de trazas Steam al formato de replay de Live.
- **`tools/avcheck/`:** verificador A/V (se compila solo con feature `avcheck` en Cargo, nunca en el juego).
- **`tools/audit_isle.py`, `tools/audit_isle.csv`, `tools/audit_slime_area.py`:** auditoría de fidelidad de Isla 1.
- **`tools/verify_psp.py`:** verifica un paquete PSP frente al manifiesto SHA-256 (`installer/manifests/isla1-r14-sha256.txt` por defecto).

## 5. Conversión de recursos y empaquetado

- **`platforms/psp/pack.py`, `pack_sfx.py`, `pack_native_fonts.py`, `stage_isle.py`:** empaquetado de atlas `.gu`, audio y adaptación de escenas de `shared/` hacia `.isle/`.
- **`platforms/psp/pack_devil_detail.py`, `check_devil_detail.py`, `pack_live_map.py`, `pack_tree_live.py`:** paquetes opcionales de detalle HQ y bancos experimentales de Live.
- **`tools/pack_*.py`, `tools/repack_*.py`, `tools/gen_*.py`, `tools/dump_*.py`, `tools/png2qoi.cpp/.exe`:** extracción y generación histórica desde assets locales de Unity (`cuphead.unityRoot`).
- **`installer/` (`build.ps1`, `Setup.cs`, `manifests/`):** empaquetador/instalador Windows para PSP a partir de recursos ya convertidos.

## 6. Dependencias externas de compilación

- **Rust estable** (tests y PC) y **Rust nightly con `rust-src`** (`mipsel-sony-psp`).
- **WSL `Ubuntu-24.04` + PSPSDK** (`/opt/pspdev`) con `liblz4`.
- **Python 3** con `Pillow`, `NumPy` (y `lz4` para herramientas `DLZ2`/`psp_me`), y **FFmpeg**.
- **Visual Studio 2022 Build Tools** (solo para `build.bat pc` / pruebas C++ en Windows).
