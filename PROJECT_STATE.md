# CupheadRust · estado del proyecto

Actualizado el 19 de diciembre de 2026. Documento corto para retomar una sesión con cualquier asistente.

## Base actual PSP (24 dic 2026 — fuente única)

Para evitar mezclar builds viejos (`CupheadRustGU`, `CupheadRust` del 10 dic o las carpetas históricas `builds/psp-*`), la **única base de trabajo PSP** es:

- **Código (`main`):** `163e766` es el código exacto del `EBOOT.PBP` instalado en `E:\PSP\GAME\CupheadRustDev` (24 dic 17:14, `3,392,476` B, SHA-256 `254f7a4e7bae2880`; Beppi a `65.58` FPS y `0` errores según `perf-resumen.csv`). `5722072` añade encima la exclusión de hojas `.bnd` en `gu.idx`.
- **Assets unificados (`builds/psp/assets/`):** contiene ya los **77** archivos activos rescatados de la tarjeta PSP (`cards_v1.lz4`, `mm_foot_v1.{lz4,bnd}`, `mm_plane_v1.{lz4,bnd}`, `hud50.rgba`, `hud50_mm.rgba`, `isle_chunks_{0,3}.bin`, `mug/` ×22 y `ui_detail/` ×46), conservando los 7 bancos Isla 1 `.lz4`/`.bnd` más recientes de PC (ya traen `winscreen_*` dentro) y los `.gu` fuente de `clown`, `dragon_v1` y `trans_v1`. Se omitió `hq_head_v1_*.gu` (reemplazado por `head_v2`).
  - `hud50.rgba` y `hud50_mm.rgba` **solo existían en la tarjeta PSP**; ahora también están respaldados en `builds/psp/assets/`.
  - `builds/psp/assets/gu.idx` quedó en **`685 / 1024`** entradas (`379` omitidas por vivir en `devil_hd.bnd` o `clown.bnd`).
- **Regla operativa:** trabajar siempre contra `main` + `builds/psp/assets/` + `builds/psp/EBOOT.PBP` / `builds/psp-dev/EBOOT.PBP`. **No** copiar archivos sueltos desde `builds/psp-*` ni tocar `isla1.dat`/`buttons.dat` al desplegar en `E:\PSP\GAME\CupheadRustDev`.
- **Pendiente de tarjeta:** `E:\PSP\GAME\CupheadRustDev` no se ha actualizado todavía con `builds/psp-dev/EBOOT.PBP` (`5722072`), el `gu.idx` de `685` entradas ni los 7 bancos `.lz4`/`.bnd` con `winscreen_*`.

## Punto de partida

La raíz de trabajo se obtiene con `git rev-parse --show-toplevel`. Revisar `git status` antes de editar y conservar el trabajo existente. Antes de tocar código, leer la sección "En curso" y las últimas entradas de [BITACORA_IA.md](BITACORA_IA.md).

El objetivo inmediato es pulir la Isla 1 en **PSP-1000** antes de publicar una beta. PC y Android quedan pausados temporalmente mientras se consolida PSP. El Diablo sirve además para probar transiciones y calidad visual. Las demás islas y la Xbox clásica quedan para después. El proyecto es de un fan y el desarrollo ha contado con asistencia de IA.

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
- **`platforms/psp/`:** `live_expand_level()` (páginas extra alineadas en heap), `frogPool` (2 × 64 KiB en VRAM para máquina y destello de Ranas), `warm_live_foot_poses()` (Mugman en Goopy/Verduras), gracia finita de poses/efectos recurrentes, `forestLead[]` y `lead[]` del Árbol, `warm_tree_weapons()`, `can_reuse_pending` en Árbol, tiras de 32 px y caché `sin`/`cos` de Spread en `gu_backend.cpp`, mejoras de `fight_stream.h` (pose saliente de Ranas y Luna de Hilda al 34%), y `treeperf::accrue`/`yield_render`.

| Edición | Salida | Estado |
|---|---|---|
| **Jugador (Casual)** | `builds/psp/EBOOT.PBP` (`CupheadRust`) | `CUPHEAD_PSP_OPT` · 60 FPS, 333 MHz, sin menú dev, sin `SELECT` ni `255` monedas ni CSVs. **Compilado (sin probar aún en PSP real).** |
| **Técnica / Dev ("Cómo se hizo")** | `builds/psp-dev/EBOOT.PBP` (`CupheadRust Dev`) | `CUPHEAD_PSP_OPT` + `CUPHEAD_PSP_DEV` · selector `SELECT`, menú `L + R + START`, `255` monedas de prueba, panel/relojes y CSV locales, 100% desde `ms0:/`. **Compilado (sin probar aún en PSP real).** |
| **CupheadLive (USB)** | `platforms/psp/CupheadLive.prx` | `CUPHEAD_PSP_OPT` + `CUPHEAD_PSP_DEV` + `CUPHEAD_LIVE` (y `LIVE_ME=1` opcional) · PSPLink, `host0:/` (`DLZ2`, `tree_bg_v1.gu`, `map_live.lz4`), replays y perfiles `100..20 MHz`. |

La última etiqueta instalada y verificada por SHA-256 en la Memory Stick es `psp-r20261218-01` (anterior a esta separación).

## Estado comprobado y límites

- Equipo principal de prueba: PSP-1000 con ARK (480 × 272). Mediciones detalladas de diciembre 18–19 en [PSP_RENDIMIENTO.md](PSP_RENDIMIENTO.md) y [PSP_MEDICIONES.csv](PSP_MEDICIONES.csv).
- En **CupheadLive** con límite de 60 FPS (Mugman, sin ME, panel apagado, 12 firmas `MATCH`):
  - **333 MHz:** Verduras 59.940 FPS (0 cuadros ≥25 ms), Goopy 59.940 (0), Ranas 59.928 (1).
  - **222 MHz:** Verduras 59.897 (1), Goopy 59.925 (1 tras precarga, antes 2), Ranas 59.715 (18 → 18 aunque fallos bajaron 159 → 142).
- Estrés a **30/25/20 MHz** (FREE): 9/9 firmas `MATCH`; el peor tirón de Ranas (280.57 ms a 30 MHz) atribuyó 266.67 ms a copia/preparación de texturas.
- **Media Engine** (`LIVE_ME=1`): aceleró pruebas aisladas (~39–47 %) pero no mejoró FPS reales en el Árbol (66 MHz: 91.15 → 90.43 FPS). Permanece opcional solo en Live.
- **Rust release:** `383/383` en el último log de pruebas (`LabME/forestCacheTests.log`, 19 dic 11:30; `core/` no cambió desde `0657eae`).
- **Siguen solo en `host0:/` (Live):** `forest_chunks.lz4` / `tree_chunks.lz4` (`DLZ2`), `tree_bg_v1.gu` y `map_live.lz4`.
- No presentar esta rama como lista para distribución: faltan validar Casual/Dev en hardware desde `ms0:/`, pruebas prolongadas con suspensión/reposo, auditoría de guardado/FFI, regenerar manifiesto SHA-256 (`tools/verify_psp.py`) y validar en más consolas.

## Próxima sesión

1. Probar `builds/psp/EBOOT.PBP` (Casual) y `builds/psp-dev/EBOOT.PBP` (Dev) en la PSP-1000 real cargando desde `ms0:/` (mapa, niveles, resultados, reintento y suspensión/reposo).
2. Revisar en Ranas las copias simultáneas a 222 MHz (`#isle0_52`, `#isle2_34`) y la pausa inicial de Verduras (~21.8 ms de copia).
3. Decidir si se integran los bancos `DLZ2` / `tree_bg_v1.gu` / `map_live.lz4` a `pack.py` (desde `assets/`) o se quedan en Live.
4. Leer [ROADMAP.md](ROADMAP.md), [PSP_RENDIMIENTO.md](PSP_RENDIMIENTO.md) y [HERRAMIENTAS.md](HERRAMIENTAS.md).

## Compilación y diagnóstico

- Desde `core`, ejecutar `cargo test --offline --release --lib` según el alcance.
- Para PSP: `build_psp.bat casual` (defecto, `builds/psp/EBOOT.PBP`), `build_psp.bat dev` (`builds/psp-dev/EBOOT.PBP`), o `build_psp.bat both`. Para Live: `make -j4 LIVE=1 CupheadLive.prx` en `platforms/psp`.
- La carpeta de la consola es `PSP/GAME/CupheadRustGU`. Respaldar antes de instalar, verificar SHA-256 y conservar partidas, controles y plugins.
- Solo etiquetar `psp-rAAAAMMDD-NN` cuando la `EBOOT.PBP` instalada coincida por SHA-256 con la de la Memory Stick.

## Auditoría de jefes y proyectiles del 17 de diciembre

[Resultados locales](../sesiones/2026-12-17/auditoria-isla/) y [procedimiento](MAPA.md#auditoría-de-la-isla-1). Ver resumen detallado en la sección histórica de [BITACORA_IA.md](BITACORA_IA.md) (Goopy 458 → 852/2592, Verduras 29788 → 30898/34848, Flor 46 % → 84 %, Diablo 40 062 disparos únicos).
