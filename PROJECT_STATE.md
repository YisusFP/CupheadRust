# CupheadRust · estado del proyecto

Actualizado el 24 de diciembre de 2026. Documento corto para retomar una sesión con cualquier asistente.

## Base actual PSP (24 dic 2026 — fuente única)

Para evitar mezclar builds viejos (`CupheadRustGU`, `CupheadRust` del 10 dic o las carpetas históricas `builds/psp-*`), la **única base de trabajo PSP** es:

- **Código (`main`):** `163e766` es el código exacto del `EBOOT.PBP` instalado en `E:\PSP\GAME\CupheadRustDev` (24 dic 17:14, `3,392,476` B, SHA-256 `254f7a4e7bae2880`; Beppi a `65.58` FPS y `0` errores según `perf-resumen.csv`). `5722072` añade encima la exclusión de hojas `.bnd` en `gu.idx`.
- **Assets unificados (`builds/psp/assets/`):** contiene ya los **77** archivos activos rescatados de la tarjeta PSP (`cards_v1.lz4`, `mm_foot_v1.{lz4,bnd}`, `mm_plane_v1.{lz4,bnd}`, `hud50.rgba`, `hud50_mm.rgba`, `isle_chunks_{0,3}.bin`, `mug/` ×22 y `ui_detail/` ×46), conservando los 7 bancos Isla 1 `.lz4`/`.bnd` más recientes de PC (ya traen `winscreen_*` dentro) y los `.gu` fuente de `clown`, `dragon_v1` y `trans_v1`. Se omitió `hq_head_v1_*.gu` (reemplazado por `head_v2`).
  - `hud50.rgba` y `hud50_mm.rgba` **solo existían en la tarjeta PSP**; ahora también están respaldados en `builds/psp/assets/`.
  - `builds/psp/assets/gu.idx` quedó en **`685 / 1024`** entradas (`379` omitidas por vivir en `devil_hd.bnd` o `clown.bnd`).
- **Regla operativa:** trabajar siempre contra `main` + `builds/psp/assets/` + `builds/psp/EBOOT.PBP` / `builds/psp-dev/EBOOT.PBP`. **No** copiar archivos sueltos desde `builds/psp-*` ni tocar `isla1.dat`/`buttons.dat` al desplegar en `E:\PSP\GAME\CupheadRustDev`.
- **Título XMB PSP:** ambas ediciones (`Casual` y `Dev`) se empaquetan como `Cuphead Port` e incrustan `ICON0.PNG` (`144×80`) y `PIC1.PNG` (`480×272`) si existen localmente en `platforms/psp/` (ignorados por git).
- **Tarjeta PSP (`E:\PSP\GAME\CupheadRustDev`):** ya sincronizada y verificada por SHA-256 el 24 dic (`EBOOT.PBP` con arte XMB, `gu.idx` de `685` entradas y los 7 bancos `.lz4`/`.bnd` de Isla 1 con `winscreen_*`, conservando `isla1.dat` y `buttons.dat`).

## Punto de partida

La raíz de trabajo se obtiene con `git rev-parse --show-toplevel`. Revisar `git status` antes de editar y conservar el trabajo existente. Antes de tocar código, leer la sección "En curso" y las últimas entradas de [BITACORA_IA.md](BITACORA_IA.md).

El proyecto abarca hoy **PC (Windows/SDL2)** y **PSP-1000 (PSP GU)** sobre el mismo núcleo determinista en Rust (`core/`):
- **En `core/` (Rust, 60 Hz):** están implementados y calibrados contra Unity/Steam toda la **Isla 1** (5 jefes, 2 Run & Gun, Casa, Tutorial de tierra y avión, Tienda, Mausoleo I, Die House y Mapa), **El Diablo**, los **5 jefes de Isla 2** (`clown`, `baroness`, `djimmi`, `wally`, `grim`), los **7 jefes de Isla 3** (`bee`, `pirate`, `mouse`, `robot`, `sally`, `mermaid`, `train`), los **4 Run & Gun de Islas 2 y 3** (`circus`, `funhouse`, `mountain`, `harbour`) y el sistema de niveles de datos **`LevelKit` / `.chlvl`** (`LEVEL_CUSTOM`). En PSP, `ISLAS_2_3 = false` excluye los niveles de Islas 2 y 3 salvo Beppi (`LEVEL_CLOWN`), la Baronesa (`LEVEL_BARONESS`), Djimmi (`LEVEL_DJIMMI`), Wally (`LEVEL_WALLY`), Grim (`LEVEL_GRIM`), Rumor Honeybottoms (`LEVEL_BEE`), Captain Brineybeard (`LEVEL_PIRATE`), Werner Werman (`LEVEL_MOUSE`), Dr. Kahl's Robot (`LEVEL_ROBOT`), Sally Stageplay (`LEVEL_SALLY`), Cala Maria (`LEVEL_MERMAID`), Phantom Express (`LEVEL_TRAIN`), Funfair Fever (`LEVEL_CIRCUS`) y Rugged Ridge (`LEVEL_MOUNTAIN`) para ahorrar ~0.8 MB de RAM.
- **En PSP-1000:** Isla 1 jugable de punta a punta con Cuphead y Mugman, más El Diablo y **Beppi the Clown (`LEVEL_CLOWN`)** en pruebas reales en consola. **Baroness von Bon Bon (`LEVEL_BARONESS`)**, **Djimmi the Great (`LEVEL_DJIMMI`)**, **Wally Warbles (`LEVEL_WALLY`)** y **Grim Matchstick (`LEVEL_GRIM`)** están en «Práctica» de la edición Dev, probados en PPSSPP y aún no en consola. **Rumor Honeybottoms (`LEVEL_BEE`)** también está en «Práctica», probado en el simulador de GPU (`tools/psp_ge_sim`) y, en PPSSPP, solo el arranque, la derrota y el reintento; aún no en consola. **Captain Brineybeard (`LEVEL_PIRATE`)**, **Werner Werman (`LEVEL_MOUSE`)**, **Dr. Kahl's Robot (`LEVEL_ROBOT`)**, **Sally Stageplay (`LEVEL_SALLY`)**, **Cala Maria (`LEVEL_MERMAID`)** y el **Phantom Express (`LEVEL_TRAIN`)** están en «Práctica», con peleas completas probadas en PPSSPP/simulador; aún no en consola. **Funfair Fever (`LEVEL_CIRCUS`, run and gun de la Isla 2)** y **Rugged Ridge (`LEVEL_MOUNTAIN`, de la Isla 3)** también están en «Práctica», jugados enteros solo en el simulador de GPU (`tools/psp_ge_sim`).
- **En PC:** todos los niveles son jugables por línea de comandos (`--clown`..`--harbour`, `--custom`), con sprites/fondos completos en Isla 1, Diablo, Beppi, Baroness, Djimmi, Wally, Grim, Rumor Honeybottoms (`bee`), Captain Brineybeard (`pirate`), Werner Werman (`mouse`), Dr. Kahl's Robot (`robot`), Sally Stageplay (`sally`), Cala Maria (`mermaid`), Phantom Express (`train`), Funfair Fever (`circus`), Funhouse Frazzle (`funhouse`) y Rugged Ridge (`mountain`), audio inicial conectado para Islas 2/3, render de cajas de colores en Perilous Piers (`harbour`), y editor visual `python -m tools.level_editor`.
- **Android ARM64:** conserva una copia independiente de los `.cpp` de PC del 15 de diciembre (en pausa).

## Dónde está cada cosa

| Ruta | Responsabilidad |
|---|---|
| `core/src/` | Simulación Rust a 60 Hz en coordenadas 1280 × 720. Armas, estados, niveles y progreso. |
| `shared/` | Renderizado común, escenas y contrato de FFI en `ffi_core.h`. |
| `platforms/psp/` | Backend GU, caché T8, controles, sonidos, carga, métricas y 3 destinos (`Casual`, `Dev`, `Live`). |
| `platforms/pc/` y `platforms/android/` | Adaptadores de PC y Android ARM64 (en pausa; Android conserva copia independiente de los `.cpp` de PC al crearse). |
| `assets/`, `tools/`, `builds/` | Recursos fuente, utilidades/herramientas de desarrollo y resultados de compilación. |
| `installer/` | Instalador Windows para PSP con recursos previamente convertidos. Falta extracción desde una copia limpia de Steam. |

Para el mapa de programas y herramientas de desarrollo (panel, PSPLink, `DLZ2`, `PageBench`/ME, Golden Master), ver [HERRAMIENTAS.md](HERRAMIENTAS.md).

## Ediciones PSP y optimizaciones compartidas (`CUPHEAD_PSP_OPT`)

Las optimizaciones validadas que antes estaban atrapadas bajo `#ifdef CUPHEAD_LIVE` ahora viven en **`CUPHEAD_PSP_OPT`** (activo en las 3 variantes PSP, sin alterar PC/Android ni requerir `host0:/`):

- **`shared/`:** descarte por rango horizontal y sombra ligera en Bosque, sombra ligera en Árbol, bounds por clip y vista compartida en enemigos del Árbol, reutilización de `treeShots` entre chispas y balas, y `forecast_pose` en Goopy y Cagney.
- **`platforms/psp/`:** triple búfer (`frame_pacer.h`), bancos por franjas de filas `.bnd` (`pack_bands.py`), recorte de oclusión (`occlusion.h` + `cover.bin`/`cover_isle2.bin`), banco unificado `devil_hd.bnd` (`315` hojas HD incluyendo `dragon_v1` y `trans_v1`), fondos lejanos (`pack_far.py`), rollos `film.h`, precarga asíncrona de audio (`audio_preload.h`), Mugman en toda la campaña, fidelidad de Casa/Mausoleo I (`sfx_ek_voices.wav`), selector de idioma (`shared/lang.{h,cpp}`), Beppi en PSP (`clown.bnd`), exclusión de hojas `.bnd` en `gu.idx` (`685/1024`), `live_expand_level()`, `frogPool` (2 × 64 KiB en VRAM), `warm_live_foot_poses()`, `forestLead[]`/`lead[]` del Árbol, tiras de 32 px y caché `sin`/`cos` de Spread en `gu_backend.cpp`, y `fight_stream.h`.

| Edición | Salida | Estado |
|---|---|---|
| **Jugador (Casual)** | `builds/psp/EBOOT.PBP` (`Cuphead Port`) | `CUPHEAD_PSP_OPT` · 60 FPS, 333 MHz, sin menú dev, sin `SELECT` ni `255` monedas ni CSVs. **Compilado (falta pasada completa en PSP real).** |
| **Técnica / Dev ("Cómo se hizo")** | `builds/psp-dev/EBOOT.PBP` (`Cuphead Port`) | `CUPHEAD_PSP_OPT` + `CUPHEAD_PSP_DEV` · selector `SELECT`, menú `L + R + START`, `255` monedas de prueba, panel/relojes y CSV locales, 100% desde `ms0:/`. **Instalado y probado en PSP-1000 (`PSP/GAME/CupheadRustDev`).** |
| **CupheadLive (USB)** | `platforms/psp/CupheadLive.prx` | `CUPHEAD_PSP_OPT` + `CUPHEAD_PSP_DEV` + `CUPHEAD_LIVE` (y `LIVE_ME=1` opcional) · PSPLink, `host0:/` (`DLZ2`, `tree_bg_v1.gu`, `map_live.lz4`), replays y perfiles `100..20 MHz`. |

La última etiqueta formal con manifiesto SHA-256 en `installer/` fue `psp-r20261218-01` (`R14`, previa a `.bnd`, `devil_hd.bnd`, Beppi y el nuevo `gu.idx`).

## Estado comprobado y límites

- **Pruebas automatizadas verificadas (24 dic 2026):**
  - `cargo test --offline --release --lib` (en `core/`): **`960 / 960` en verde** (`0` fallos).
  - `cargo test --offline --release --example sim_chlvl` (en `core/`): **`970 / 970` en verde** (`0` fallos).
  - `python -m unittest tools/test_chlvl.py tools/test_level_editor.py`: **`61` pruebas (`59` OK, `2` omitidas, `0` fallos)**.
- **PSP-1000 real (480 × 272, ARK):**
  - En `CupheadRustDev` desde `ms0:/` (24 dic): Beppi (`LEVEL_CLOWN`) midió **`65.58` FPS libres** en combate (`22,625` cuadros, `0` cuadros >50 ms, `0` bytes de texturas leídos de tarjeta durante el combate, `0` errores en `perf-resumen.csv`).
  - Las tablas comparativas de [PSP_RENDIMIENTO.md](PSP_RENDIMIENTO.md), [PSP_MEDICIONES.csv](PSP_MEDICIONES.csv) y [PSP_60HZ.csv](PSP_60HZ.csv) corresponden al **18–20 de diciembre** (antes del triple búfer, `.bnd`, `occlusion.h` y `devil_hd.bnd`). Se conservan como referencia histórica hasta repetir la batería completa con el ejecutable actual:
    - En **CupheadLive** del 19–20 dic a 60 FPS (333 MHz): Verduras `59.94` FPS (`0` cuadros ≥25 ms), Goopy `59.94` (`0`), Bosque `59.94` (`0`), Ranas `59.94` (`0`), Cagney `59.92` (`1`), Hilda `59.92` (`1`), Árbol `59.90` (`3`), Diablo `59.75` (`26`).
    - **Media Engine** (`LIVE_ME=1`): aceleró pruebas aisladas (~39–47 %) pero no mejoró FPS reales en el Árbol (66 MHz: `91.15 → 90.43` FPS). Permanece opcional solo en Live.
- **Siguen solo en `host0:/` (Live):** `forest_chunks.lz4` / `tree_chunks.lz4` (`DLZ2`), `tree_bg_v1.gu` y `map_live.lz4`.
- **Límites actuales antes de publicar una beta cerrada:** faltan sprites C++ de 6 jefes de Isla 3 y 4 Run & Gun en PC, ampliar cobertura de efectos de sonido (~20–30 % en niveles nuevos), validar la edición Casual completa y suspensión/reposo con el build del 24 dic en PSP-1000, y actualizar `installer/` (sigue en `R14` y aún no extrae directo desde una copia limpia de Steam).

## Próxima sesión

1. Probar en la PSP-1000 el paquete actualizado del 24 dic en `PSP/GAME/CupheadRustDev` (Diablo con `devil_hd.bnd`, Beppi, pantallas de victoria `winscreen_*` en Isla 1 y suspensión/reposo) y validar también `builds/psp/EBOOT.PBP` (Casual).
2. Completar sprites/render en PC para los niveles que aún usan cajas de colores (`harbour`) y pulir efectos de sonido faltantes.
3. Si se van a portar más jefes de Isla 2/3 a PSP siguiendo el modelo de `pack_clown.py`, añadir sus prefijos a `BOSS_PACKED` en `platforms/psp/pack.py` para mantener `gu.idx` lejos del límite de `1024`.
4. Actualizar `installer/` y regenerar manifiesto SHA-256 cuando se congele la siguiente revisión pública.

## Compilación y diagnóstico

- Desde `core`, ejecutar `cargo test --offline --release --lib` (y `--example sim_chlvl`).
- Para PC: `build_pc.bat` (limpiando antes `RUSTFLAGS` si se compiló PSP en la misma consola).
- Para PSP: `build_psp.bat casual` (`builds/psp/EBOOT.PBP`), `build_psp.bat dev` (`builds/psp-dev/EBOOT.PBP`), o `build_psp.bat both`. Para Live: `make -j4 LIVE=1 CupheadLive.prx` en `platforms/psp`.
- En la PSP de desarrollo se usa `PSP/GAME/CupheadRustDev` (el instalador histórico `R14` usaba `PSP/GAME/CupheadRustGU`). Respaldar antes de instalar, verificar SHA-256 y conservar siempre `isla1.dat` y `buttons.dat`.

## Auditoría de jefes y proyectiles del 17 de diciembre

[Resultados locales](../sesiones/2026-12-17/auditoria-isla/) y [procedimiento](MAPA.md#auditoría-de-la-isla-1). Ver resumen detallado en la sección histórica de [BITACORA_IA.md](BITACORA_IA.md) (Goopy 458 → 852/2592, Verduras 29788 → 30898/34848, Flor 46 % → 84 %, Diablo 40 062 disparos únicos).
