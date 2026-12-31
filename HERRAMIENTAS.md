# Herramientas y programas de desarrollo — CupheadRust (PSP)

Este inventario separa el **juego** (lo que juega el usuario en la PSP) de las **herramientas y programas** usados para desarrollarlo, medirlo y depurarlo desde PC.

> No se mueven scripts para no romper las rutas de `tools/panel/panel.py` ni los accesos directos de `D:\CupheadProyecto\Herramientas\`.

## 1. Ediciones del juego en PSP

| Edición | Compilación | Salida | Qué incluye |
|---|---|---|---|
| **Jugador (Casual)** | `build_psp.bat casual` o `build.bat psp` (o `make all` en `platforms/psp`) | `builds/psp/EBOOT.PBP` + `builds/psp/assets/` | Título XMB `Cuphead Port` (`ICON0.PNG`/`PIC1.PNG` opcionales), todas las optimizaciones seguras (`CUPHEAD_PSP_OPT`), 60 FPS por defecto, 333 MHz fijos, panel y CSVs desactivados, sin atajo `SELECT` ni `255` monedas. Carga 100% desde `ms0:/`. |
| **Técnica / Dev ("Cómo se hizo")** | `build_psp.bat dev` o `build.bat psp-dev` (o `make DEV=1 all` en `platforms/psp`) | `builds/psp-dev/EBOOT.PBP` (comparte `builds/psp/assets/`) | Título XMB `Cuphead Port`, mismas optimizaciones (`CUPHEAD_PSP_OPT`) + `CUPHEAD_PSP_DEV`: selector de práctica (`SELECT`), salto rápido en casa/tutorial, `255` monedas de prueba, menú técnico `L + R + START` (panel de rendimiento, filtros, HUD, fuentes, límite 60/Libre, detalle HQ Isla 1, CPU/batería, pruebas VFPU) y registros CSV locales. Carga 100% desde `ms0:/`, sin PC. |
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

- **`platforms/psp/pack_bands.py`:** crea los `.bnd` (franjas de textura) junto a los bancos de una carpeta `assets`, también la de la tarjeta. `--revisar` compara cada página con el original. `pack.py` lo ejecuta solo.
- **`platforms/psp/pack_devil_dragon.py`:** hojas nítidas del ataque del dragón (`dragon_v1_*.gu`) y de los cambios de fase (`trans_v1_*.gu`). Después, `pack_hd_bank.py` y `pack_cover.py`.
- **`platforms/psp/pack_hd_bank.py`:** une las hojas HD sueltas activas del Diablo (`315` hojas actuales, tope `352`) en `devil_hd.bnd`, sin pérdida. Repetirlo si cambia alguna; `--revisar` las compara. `pack.py` lo ejecuta solo.
- **`platforms/psp/pack_far.py`:** crea las hojas ligeras de los fondos lejanos (`isle_detail_6/7.bin`, `devil_far_v1_*.gu`). Después hay que repetir `pack_cover.py`. `pack.py` lo ejecuta solo.
- **`platforms/psp/pack_clown.py`:** hojas de Beppi para PSP desde `assets/clown_*.png`, y `clown_sheets.h`. Si cambia el atlas de PC hay que repetirlo y recompilar el EBOOT. `pack.py` lo ejecuta solo. Sirve de modelo para portar otro jefe de la Isla 2.
- **`platforms/psp/pack_cover.py`:** crea `cover.bin` (niveles 0 a 7), `cover_isle2.bin` (8 a 15), `cover_isle3.bin` (16 a 23), `cover_isle4.bin` (24 a 31) y `cover_isle5.bin` (32 a 39) para `occlusion.h`. Repetirlo si cambia una hoja; si no coincide, esa hoja se dibuja entera. `pack.py` lo ejecuta solo.
- **`platforms/psp/pack_film.py`:** rollos a pantalla completa. `pack_film.py builds/psp/assets [Assets de Unity]`; necesita `pip install imagequant`. `pack.py` hace solo el logo si falta.
- **`tools/pack_mugman.py`:** dibujos de Mugman para Super Art I, Whetstone y las cartas. Después, `pack.py`, `platforms/psp/pack_fast_pages.py` y `pack_bands.py`. El resto de poses las hace `platforms/psp/pack_mug.py`.
- **`tools/pack_house_scene.py`, `tools/pack_house_voices.py`:** dibujos y voces de la casa y del cáliz desde el proyecto de Unity (`Assets` y `Assets/AudioClip`). Después, `pack.py`.
- **`tools/psp_ge_sim/run.sh`:** juega un nivel en PC (WSL) con el dibujo real de PSP y un GE por software. Cuenta pixeles, saca fotos y con `COMPARA=1` compara la imagen con y sin recorte. No mide tiempos del GE. Con `TRAZA=traza.csv` juega una grabación de Steam (Funfair Fever, nivel 24; Rugged Ridge, nivel 26). Con `FRENTE=1` corre la campaña (título, libro, casa, mausoleo).
- **`tools/psp_cache_test/run.sh`:** ejecuta `gu_assets.cpp` en PC (WSL) contra una consola simulada y compara cada fila dibujada.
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
- **`tools/pack_world2_map.py`:** regenera el mapa de la isla 2 (`python tools/pack_world2_map.py [--assets <Unity>/Assets] [--guids indice.json] [--no-audio]`). Lee la escena de `cuphead.unityRoot`; necesita numpy, Pillow y ffmpeg. En `tools/psp_ge_sim/run.sh`, `FRENTE=1 INICIO=mapa2` abre esta isla, con `SITIO="x y"` y `PASO=<máscara de niveles vencidos>`.
- **`tools/pack_world3_map.py`:** lo mismo para la isla 3, con las mismas opciones. Los dos usan `tools/world_map_pack.py`. En PC, `--map3` abre esta isla; en el simulador de PSP, `INICIO=mapa3` con `SITIO` y `PASO`.
- **`tools/pack_dice_gate2.py`:** genera la ventana y el diálogo de King Dice de la isla 2 (`assets/dice_gate_w2.png` y `shared/isle2_dialogue.h`).
- **`tools/verify_psp.py`:** verifica un paquete PSP frente al manifiesto SHA-256 (`installer/manifests/isla1-r14-sha256.txt` por defecto).

## 5. Conversión de recursos y empaquetado

- **`platforms/psp/pack.py`, `pack_sfx.py`, `pack_native_fonts.py`, `stage_isle.py`:** empaquetado de atlas `.gu`, audio, adaptación de escenas de `shared/` hacia `.isle/` y generación de `assets/gu.idx` (omitiendo automáticamente las hojas que ya viven en `devil_hd.bnd` o en bancos exclusivos de jefe `BOSS_PACKED` como `clown.bnd` para no agotar el catálogo de `1024` entradas).
- **`platforms/psp/pack_devil_detail.py`, `check_devil_detail.py`, `pack_live_map.py`, `pack_tree_live.py`:** paquetes opcionales de detalle HQ y bancos experimentales de Live.
- **`tools/pack_*.py`, `tools/repack_*.py`, `tools/gen_*.py`, `tools/dump_*.py`, `tools/png2qoi.cpp/.exe`:** extracción y generación histórica desde assets locales de Unity (`cuphead.unityRoot`).
- **`installer/` (`build.ps1`, `Setup.cs`, `manifests/`):** empaquetador/instalador Windows para PSP a partir de recursos ya convertidos.

## 6. Dependencias externas de compilación

- **Rust estable** (tests y PC) y **Rust nightly con `rust-src`** (`mipsel-sony-psp`).
- **WSL `Ubuntu-24.04` + PSPSDK** (`/opt/pspdev`) con `liblz4`.
- **Python 3** con `Pillow`, `NumPy` (y `lz4` para herramientas `DLZ2`/`psp_me`), y **FFmpeg**.
- **Visual Studio 2022 Build Tools** (solo para `build.bat pc` / pruebas C++ en Windows).

## 7. Niveles custom: editor, conversor y simulador (PC)

**¿Primera vez? Empieza por [Haz tu propio nivel](docs/NIVELES_CUSTOM.md)**: de cero a un jefe de avión con tus dibujos. Aquí está la referencia de cada herramienta.

Un nivel custom es un jefe, de tierra o de avión, descrito con datos. Se trabaja en un `.json` (editable a mano o con el editor) y se convierte a `.chlvl`, el binario que lee el motor. Todo usa solo la biblioteca estándar de Python 3.10 o superior, y Pillow (opcional) para ver los dibujos en el editor; el simulador necesita además Rust estable. Los comandos se corren desde la raíz del repo, salvo los de `cargo`, que van dentro de `core`.

Flujo normal: abrir el editor → armar el nivel → **Simular** para ver el balance → **Jugar** para probarlo tú → **Exportar .chlvl**.

### Editor visual (`tools/level_editor/`)

```
python -m tools.level_editor                    # empieza con la plantilla
python -m tools.level_editor mi_nivel.json      # tambien abre un .chlvl
```

| Quiero... | Cómo |
|---|---|
| Mover algo | Arrastrarlo en la arena, o con las flechas (Shift + flecha avanza un cuadro de la cuadrícula). `Esc` cancela el arrastre |
| Cambiar un tamaño | Arrastrar el cuadrito blanco de lo seleccionado |
| Elegir lo que está tapado | `Alt` + clic, o la lista de la derecha |
| Acercar, desplazar, encuadrar | Rueda, botón derecho, botón Encuadrar o tecla `F` |
| Añadir, duplicar, borrar | Botones de la derecha; `Ctrl+D` y `Supr` |
| Cambiar cuándo pasa algo | Arrastrar su bloque en la línea de tiempo. Doble clic lleva el cursor a ese instante |
| Ver el nivel en movimiento | Espacio, o arrastrar el cursor de la regla. Los botones Fase 0 a 3 cambian de fase |
| Empezar un nivel de avión | Nuevo → Nivel de avión con sprites: copia `tools/plantillas/avion` a la carpeta que elijas |
| Dibujar una ruta de vuelo | Añadir → Ruta. Doble clic pone o quita un punto; los puntos y la línea se arrastran |
| Armar y animar los dibujos | Títeres…: piezas, pivotes y claves con el mouse. La casilla Sprites los muestra en la arena |
| Animar una caja de golpe | Elegirla, poner el cursor en un instante y usar Añadir → Clave |
| Deshacer y rehacer | `Ctrl+Z` y `Ctrl+Y` |
| Jugar el nivel como está ahora | Botón ▶ Jugar o `F5`, con la dificultad de al lado |
| Guardar, exportar, revisar | `Ctrl+S` (`.json`), `Ctrl+E` (`.chlvl` y, si hay `arte.json`, su `.charte` al lado) y Validar |

**Colores:** cajas que reciben balas en verde, que dañan en rojo, las dos cosas en naranja, y con borde amarillo punteado las que abre un interruptor. Plataformas en azul, haces en morado, movimientos del jefe en amarillo e interruptores de parry en rosa.

**Alcance de salto:** la casilla dibuja, desde el jugador de referencia (el recuadro punteado, que se puede arrastrar y no se guarda), hasta dónde llega con salto (verde), salto + dash (azul) y salto + parry (rosa). Junto a cada plataforma dice si se llega desde donde él está parado. Usa las mismas cuentas que `core/src/player`; las plataformas cuentan donde están en ese instante, y no revisa si otra estorba en el camino.

**Simular (motor Rust):** juega el nivel con el motor real, muestra el reporte (proyectiles a la vez contra el tope de 128, parrys posibles, fases, K.O. y golpes) y reproduce esa partida en la arena. Una línea con → lleva a ese momento. Si el simulador falta o quedó viejo, ofrece compilarlo. Editar el nivel quita la simulación.

**Jugar:** abre `builds/pc/cuphead_demake.exe` con el nivel tal como está, guardado o no (lo pasa en un `.chlvl` temporal que se borra al terminar). El editor sigue disponible mientras juegas; al volver a pulsarlo pregunta si cierras la partida anterior. El juego se compila aparte, con `build_pc.bat`: si falta, lo dice, y si el código cambió desde entonces, lo recuerda abajo. Si el juego no entiende el nivel abre el de muestra, y el editor te avisa.

### Conversor (`tools/chlvl.py`)

```
python tools/chlvl.py init-template mi_nivel.json   # crea una plantilla para empezar
python tools/chlvl.py validate mi_nivel.json        # errores y avisos; tambien acepta un .chlvl
python tools/chlvl.py pack mi_nivel.json            # escribe mi_nivel.chlvl
python tools/chlvl.py unpack mi_nivel.chlvl         # escribe mi_nivel.json
```

- `-o destino` cambia el archivo de salida de `pack` y `unpack`. Un `.json` que ya existe no se reemplaza sin `--force`.
- En el `.json` se omite lo que vale lo de siempre, las claves que empiezan con `_` son comentarios (`unpack` no los recupera) y las fases van como lista (`[0, 2]`) o `"all"`.
- Un nivel que no usa nada de avión se escribe como versión 2, igual que antes; con rutas, oleadas, recorridos, armas o el modo avión, como versión 3. El motor lee las dos.
- Conserva siempre el `.json`: si cambia la versión del formato, los `.chlvl` viejos ya no se leen y hay que volver a empacarlos.

### Arte (`tools/charte.py`)

```
python tools/charte.py check mi_nivel               # errores, avisos y cuánto ocupa (carpeta o arte.json)
python tools/charte.py pack mi_nivel                # escribe mi_nivel/arte.charte
python tools/charte.py header carpeta               # nombres de títeres y clips para un jefe en C++ (shared/rig_art.h)
```

El juego busca `nivel.charte` y, si no está, `arte.charte` junto al `.chlvl`.

### Importador de Unity (`tools/unity_rig.py`)

```
python tools/unity_rig.py GameObject/MiJefe.prefab mi_nivel --name jefe [--root Hijo/Nieto] [--clips a b]
```

Pasa la jerarquía, los pivotes y las curvas de un prefab o escena a un títere de `arte.json`. La primera vez lee todos los `.meta` del export y puede tardar varios minutos; después usa un índice en la carpeta temporal. Las imágenes que saque son de ese juego: no se suben al repo.

### Simulador por consola (`core/examples/sim_chlvl.rs`)

```
cd core
cargo build --example sim_chlvl --offline --release
target\release\examples\sim_chlvl.exe ..\mi_nivel.chlvl --difficulty expert --bot basico --frames 3600 --out trace.json
```

| Opción | Valores | Si se omite |
|---|---|---|
| `--difficulty` | `simple`, `regular`, `expert` | `regular` |
| `--bot` | `basico` (esquiva, dispara y hace parry; en avión también vuela), `dispara` (sin moverse), `quieto` | `basico` |
| `--frames` | 1 a 36000 (60 por segundo) | 3600 |
| `--seed` | número | 1 |
| `--out` | archivo de la traza cuadro a cuadro | no la escribe |

El jugador recupera la vida tras cada golpe, para recorrer el nivel completo; el reporte dice cuándo habría caído con 3. Sirve para comparar niveles y encontrar saturación, no para medir la dificultad para una persona.

### Pruebas

```
python -m unittest tools/test_chlvl.py tools/test_charte.py tools/test_unity_rig.py tools/test_level_editor.py
cd core
cargo test --offline --release --example sim_chlvl -- chlvl_tests
```

Las de Python no abren ninguna ventana; tres usan el simulador real y se saltan si no está compilado o quedó viejo.
