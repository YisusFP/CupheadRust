# Guía de Contexto y Estado del Proyecto — CupheadRust (para Gemini)

> [!WARNING]
> **Documento histórico / desactualizado:** Esta guía se redactó durante el port inicial de Hilda Berg (noviembre–principios de diciembre de 2026), cuando las carpetas aún se llamaban `plataform_pc/` y `plataform_psp/` y la suite tenía ~222 pruebas. **No refleja la estructura ni el estado actual del proyecto**:
> - Las rutas vigentes son `core/`, `shared/`, `platforms/pc/`, `platforms/psp/`, `platforms/android/` y `tools/` (en `d:\CupheadProyecto\Unificado\CupheadRustByYisusFP`).
> - La suite en Rust pasa hoy **`960 / 960` pruebas** (`--lib`) y **`970 / 970`** en `sim_chlvl`, cubriendo Isla 1 completa, El Diablo, Tutorial de avión, los 12 jefes de Islas 2 y 3, los 6 Run & Gun y el editor/formato `.chlvl` (`LEVEL_CUSTOM`).
> - **Antes de tocar rendimiento o estabilidad en PSP, lee [GUIA_OPTIMIZACION_PSP.md](GUIA_OPTIMIZACION_PSP.md).**
> - Para las reglas vigentes y el estado actual, consulta [../AGENTS.md](../AGENTS.md), [../PROJECT_STATE.md](../PROJECT_STATE.md), [../MAPA.md](../MAPA.md) y [../BITACORA_IA.md](../BITACORA_IA.md).

> **Propósito original de este archivo:** Darle a Gemini (en el navegador o en cualquier sesión nueva) el contexto completo, técnico y actualizado del proyecto **CupheadRust** para que pueda continuar ayudando al desarrollador sin perder el hilo: diagnosticando bugs, revisando reportes de Claude, diseñando pruebas y redactando prompts precisos.

---

## 1. Visión General y Roles de Trabajo

**CupheadRust** es un demake/port **1:1** de *Cuphead* con núcleo lógico determinista en **Rust** (`60 Hz`, `f32`, ciego a plataforma) y capas de presentación en **C++** para **PC (SDL2)** y **PSP**.

### Cómo trabaja el equipo
- **El usuario (Windows):** Tiene el entorno real con `cargo` (MSVC), Visual Studio Build Tools (`cl`), `ffmpeg`, `dotnet`, y **Cuphead original en Steam** con BepInEx para grabar trazas reales y probar `cuphead_demake.exe`.
- **Claude (en contenedor Linux):** Hace el trabajo pesado de implementación, refactorización, extracción de datos/atlas y pruebas rápidas (`rustc`, `g++`, verificador headless `avcheck`). No tiene MSVC ni Windows, así que copia los archivos editados al repo del usuario y deja la compilación final de `build.bat` para Windows.
- **Gemini (tú):** Actúas como **arquitecto, auditor y coordinador técnico**:
  1. Lees los reportes de Claude y el código del repo para detectar fallos reales (sin adivinar).
  2. Redactas prompts claros, priorizados y acotados para Claude (en chats nuevos cuando cambia de etapa).
  3. Mantienes la disciplina de las reglas de `CLAUDE.md` (especialmente el *Bottom-Up Gate* y no editar código sin que el usuario lo pida cuando la tarea va para Claude).

---

## 2. Mapa Real del Proyecto y Entorno Local

### Repositorio principal
- **GitHub:** `https://github.com/YisusFP/CupheadRust` (rama `main`)
- **Ruta local en Windows:** `C:\Users\alons\OneDrive\Documentos\CupheadRust\CupheadRustByYisusFP\`
  - `core/`: **Único crate Rust (`cuphead_core`)**. Simulación lógica a 60 Hz (`1280×720`, coordenadas lógicas de Unity). Cero dependencias de SDL, archivos o audio. Exporta una interfaz C FFI definida en `plataform_pc/ffi_core.h`.
  - `plataform_pc/`: Capa PC en C++/SDL2 (`main.cpp`, `audio.cpp`, `sound_bank.cpp`, `input.cpp`, `assets.cpp`, `debug_draw.cpp`, `render_*.cpp`, `*_atlas.h`, `*_sfx_table.h`, `ffi_core.h`). Compila con `build.bat` -> `cuphead_demake.exe`.
  - `plataform_psp/`: Capa PSP (C++/Make). **NO tocar salvo que el usuario lo pida explícitamente**, pero sí cuidar el tamaño de `GameState` y mantener `ffi_core.h` sincronizado.
  - `assets/`: Atlas PNG/QOI y audio WAV (`assets/audio/`, PCM 16-bit, estéreo, 22050 Hz).
  - `tools/avcheck/`: Verificador headless automático de audio, sprites y hitboxes (`build_avcheck.sh`, `build_avcheck.bat`).
  - **Documentos vivos clave:**
    - `CLAUDE.md`: Reglas obligatorias de arquitectura.
    - `PLAN_AVION.md`: Checklist detallado y bitácora técnica del avión y Hilda Berg.
    - `MAPA.md`: Índice de una línea por archivo del repo (debe actualizarse al crear/mover archivos).

### Herramientas externas (en la carpeta padre `C:\Users\alons\OneDrive\Documentos\CupheadRust\tools\`)
- `GoldenMasterMod/`: Plugin de BepInEx en C# instalado en `C:\MisProgramas\Steam\steamapps\common\Cuphead\BepInEx\plugins\GoldenMasterMod.dll`. Graba partidas reales de Steam directamente en `core/src/tests/traces/`.
- `cache/`: Cachés GUID en SSD (`sprite_guid.json`, `texture_guid.json`, `audio_guid.json`) para evitar escanear el disco lento `G:`.
- Scripts Python de extracción y empaquetado (`pack_blimp_audio.py`, `pack_blimp_atlas.py`, `pack_blimp_extra_atlas.py`, `gen_animator.py`, `gen_collider_curves.py`, `gen_av_tables.py`, etc.).

### Referencia 1:1 (Cuphead decompilado)
- **Ruta de solo lectura** — subcarpeta `Assets/` de `CUPHEAD_UNITY_ROOT` o de la ruta indicada por `git config --get cuphead.unityRoot`
- **Regla importante:** Nunca escanear todo `Assets/` en `G:`. Leer archivos puntuales (`Scripts/Assembly-CSharp/*.cs`, prefabs, escenas) y usar los cachés de `tools/cache/` en SSD.

### Carpetas ignoradas (no leer, no editar, no reutilizar)
- `.orchestrator_rust/`, `_para_borrar/`, `_sobrantes_del_repo/`.

---

## 3. Reglas Innegociables de Arquitectura (`CLAUDE.md`)

1. **Bottom-Up Gate (De abajo hacia arriba):** Prohibido pasar a un nivel superior mientras el inferior no compile y pase el 100% de tests + Golden Master:
   - **Nivel 0:** Base y determinismo (`math.rs`, `f32`, RNG, `animctl.rs`, `coltab.rs`, constantes de prefabs/escenas).
   - **Nivel 1:** Movimiento y física del jugador (`player.rs` en tierra, `plane/` en avión).
   - **Nivel 2:** Armas, proyectiles, EX, Super, parry y colisiones.
   - **Nivel 3:** Un solo jefe / una sola fase a la vez.
2. **Solo Rust Primero:** Al portar un nivel o mecánica nueva, trabajar **exclusivamente en `core/`** hasta que compile y pase al 100% los tests y trazas Golden Master. Prohibido tocar `plataform_pc/`, `ffi_core.h` o empaquetar sprites/atlas antes de cerrar Rust.
3. **Fidelidad 1:1 (Decomp-Driven Porting):**
   - Todo debe salir de los scripts C#, prefabs, animators y escenas de Unity.
   - **Solo `f32` (prohibido `f64`)** para igualar el `float` de Unity/C#.
   - Respetar el orden exacto de ejecución de Unity (`FixedUpdate` vs `Update`, avance de `Animator` y *Animation Events*).
   - Coroutines (`IEnumerator` / `yield return`) se convierten en máquinas de estado explícitas (`enum` + temporizadores).
4. **Modularidad:** Archivos enfocados de **200–350 líneas máx.**; un cambio a la vez; refactors separados de features nuevas.
5. **Memoria (pensando en PSP):** Evitar desperdicio de RAM/VRAM; a futuro reducir atlas grandes y cargar/descargar assets por fase.

---

## 4. Niveles del Proyecto y Foco Actual

- **Ya implementados (tierra / menús):** Pantalla de título/perfiles, Casa/Tutorial de tierra, Mapa Mundial (Isla 1), Root Pack (*Veggies*), Goopy Le Grande (*Slime*), Ribby & Croaks (*Frogs*), Cagney Carnation (*Flower*) y The Devil (*Devil*).
- **Foco actual:** **Niveles de Avión** (ver `PLAN_AVION.md`):
  - **Etapa 1 — Avión del jugador (`core/src/plane/`):** Movimiento, encogerse, parry, armas (Peashot + EX, Bomba + EX en Rust), Super (`PlaneSuperBomb`), audio (`plane/sfx.rs`), animador (`animator_player_plane`).
  - **Etapa 3 — Hilda Berg (`core/src/levels/blimp/` + `plataform_pc/render_blimp*.cpp`):** Se priorizó antes del tutorial de avión para validar toda la arquitectura de vuelo en un jefe completo.
  - **Etapa 2 (siguiente después de cerrar Hilda) — Tutorial de avión (`ShmupTutorialLevel`):** Aún pendiente (escena `scene_level_shmup_tutorial` + conexión `w1_plane_tutorial` en el mapa).

### Flags útiles del ejecutable PC (`cuphead_demake.exe`)
- `.\cuphead_demake.exe --blimp`: Pelea completa de Hilda Berg.
- `.\cuphead_demake.exe --blimp-taurus`: Arranca en Tauro.
- `.\cuphead_demake.exe --blimp-moon`: Arranca en la fase de la Luna.
- Tecla **`H`** (o `F1` según pantalla): Overlay en vivo de hitboxes de Rust (`blimp_debug_shapes`).

---

## 5. Sistema de Verificación Automática (Golden Master + `avcheck`)

Este sistema existe para **eliminar las pruebas manuales a ojo**: Claude no puede dar un cambio por terminado solo porque compila; debe medirlo contra grabaciones reales de Steam.

### A. `GoldenMasterMod` (en Steam)
Graba automáticamente en `core/src/tests/traces/` dos archivos por partida:
1. `trace_<jefe>_<fecha>.csv` (23 columnas por frame): inputs, posición del avión, estado, `parry_hit`, `paused`, `shrunk`, `p_box` (caja del jugador), `b_box` (collider principal del jefe) y `super_meter`.
2. `trace_<jefe>_<fecha>_av.jsonl`: captura cuadro a cuadro de:
   - `sfx`: eventos de `AudioManager.Play` / `PlayLoop` / `Stop`.
   - `sp`: todos los `SpriteRenderer` activos (objeto, nombre exacto del sprite, capa, flip, bounds `[cx, cy, w, h]`).
   - `bx`: todos los `Collider2D` activos (objeto, tipo Box/Circle, tag, bounds `[cx, cy, hw, hh]`).

### Trazas actuales en `core/src/tests/traces/`
- `trace_blimp_20261129_130144` (`.csv` + `_av.jsonl`): Pelea completa con **Tauro + Sagitario + Luna + OVNIs + Super + K.O.**
- `trace_blimp_20261129_142434` (`.csv` + `_av.jsonl`): Pelea completa con **Tauro + Géminis + Luna + OVNIs + Super + K.O.**
- Además 4 `.csv` previos de regresión (`093928`, `094109`, `095737`, `110454`).

### B. Tests de Rust (`cargo test --release` en `core/`)
- Suite actual: **221–222 tests en verde** (en `< 0.1 s`), incluyendo:
  - `tests::golden_master::replay_golden_master_traces`: reproduce todos los `.csv` fila por fila contra Steam.
  - `tests::golden_master::super_gm::*`: valida explosión y temblor del Super Bomb contra `110454` y `130144`.
  - `tests::golden_master::blimp_gm::moon_collider_matches_steam_b_box`: valida geometría de la Luna contra Steam.
  - `tests::golden_av::*`: valida curvas de `TaurusCollider`, rayos OVNI y prefabs contra snapshots de Steam.
  - `levels::blimp::bug_tests::*`: 8 tests de regresión de jugabilidad.

### C. Verificador Headless AV (`avcheck`)
- Vive en `core/src/avcheck/` (compilado solo con `--features avcheck`, no entra en el juego) + `tools/avcheck/` (shim SDL falso + `render_blimp*.cpp` + atlas + tablas SFX reales).
- Corre sin abrir ventana en **~0.36 s** para ambas trazas juntas (`130144` y `142434`).
- Compara automáticamente **Hitboxes (`bx`)**, **Sprites/Animaciones (`sp`)** y **Audio (`sfx`)** contra los `_av.jsonl` de Steam, alineando el azar de Steam (patrón, constelación, cañoneros, estrellas, OVNIs) y comparando contra líneas base en `core/src/tests/traces/<traza>_avcheck_baseline.txt`.
- Comandos:
  - Linux (Claude): `sh tools/avcheck/build_avcheck.sh run [jefe]` y `sh tools/avcheck/build_avcheck.sh baseline [jefe]`.
  - Windows: `tools\avcheck\build_avcheck.bat run` (con `--dump <cuadro>` para inspeccionar un cuadro específico).

---

## 6. Estado Técnico Detallado de Hilda Berg (Actualizado)

### Lo que ya está cerrado y verificado
- **Física y combate del avión (`core/src/plane/`):** movimiento, encogerse, parry, Peashot + EX, Bomba + EX (en Rust), Super Bomb (`PlaneSuperBomb`) con orden exacto `FixedUpdate` motor vs `WeaponManager` tras `PauseManager.Unpause`, temblor `bomb_cr` en `Update`, y `Animator::one_transition` con parámetro `Y = motor.MoveDirection.y`.
- **Fases de Hilda (`core/src/levels/blimp/`):**
  - Intro (`LADY_LEAD`), bucle de vuelo, HA, tornado, Tauro (con `TaurusCollider` animado en posición + tamaño), Sagitario (flecha principal + estrellas teledirigidas), Géminis (2 nubes con `GeminiTop`, orbe sin daño de contacto, balas con curvas de hitbox y vida `0.375 s`), y Luna (morph, `SetBounds` tras `Morph_End`, 4 hitboxes rotados incluido `TopSmall`, estrellas no destructibles por peashot, OVNIs A/B con mezcla de collider del rayo y `beam_end`).
  - **Spawner de cañoneros:** se apaga correctamente en `moon::start` (ya no salen cañoneros en la fase de la Luna); cañonero B con ráfaga en abanico de 4 balas y sprite verde; oleadas dobles (`50-250`).
  - **Balas rosas y estrellas rosas:** quitan 1 HP si no se parrean; bala rosa corregida a radio 13 con su offset.
  - **K.O.:** respeta `KO_PROJECTILE_CLEAR` y golpe sin daño durante `Ending`; pantalla de derrota de Hilda (`render_end_blimp.cpp`).
- **Visuales PC (`plataform_pc/render_blimp*.cpp` + `blimp_extra_atlas`):**
  - `HitFlash` en Hilda y Luna (`flash.rs`).
  - Sprites reales para Super Bomb (intro, bomba, explosión `Boom` con escala), EX (`ch_shmup_ex_bullet` + `shmup_ex_fire`), Peashot variantes A/B/C + muerte + peashot encogido, cañonero B verde + explosión, HA intro, estrella teledirigida espejada/rotada, final del rayo OVNI.
- **Audio:**
  - Música `assets/audio/bgm_flying_blimp.wav` exportada desde `MUS_Blimp.ogg`.
  - Corregido bug donde `SFX_PLANE_SHOOT` (`1 << 31`) colisionaba con `SFX_PLAYER_DEATH` en `GameState.sfx_flags`.
  - Sonidos del jugador conectados en `BlimpView.psfx` / `ploops` (`plane/sfx.rs` + 35 WAVs nuevos de `Plane_Audio.prefab`): `player_shoot_hit_cuphead`, `player_weapon_peashot_miss`, EX (`special_fire`, `up_ex`, `up_ex_end`, `ex_chomp`), `player_plane_hit` + `player_damage_crack_level1-4`, `player_plane_parry`, `player_parry_power_*`, `level_explosion_boss_death`, bucle de disparo (`fire_loop` / `fire_loop_end`) y motor (`player_plane_engine`).
- **Memoria FFI:** `LEVEL_WORDS` subió de 440 a 464 (`GameState` pasó de 8800 a 8992 bytes; `ffi_core.h` y `layout_checks.rs` ya están actualizados).

### Qué sigue pendiente en Hilda Berg (reportado por `avcheck` y `PLAN_AVION.md`)
- **Divergencias actuales en `avcheck`:** bajaron de `6238 -> 5609` (`130144`) y `7284 -> 6809` (`142434`). Lo que queda pendiente:
  1. **VFX / sprites secundarios sin portar:** puffs del avión (requiere sincronizar `Random` de `Effect.cs`), `StarFX`, humo de bala de cañonero, chispa del EX, piezas del cañonero al morir (`FlyingBlimp_Piece*`), `Boss_Death_Explosion` en el render de Hilda, y muerte animada de balas/flechas.
  2. **Peashots en `bx`:** van ~25 px (~1 cuadro) por delante de Steam.
  3. **Desfases pequeños de fase/timing (jefa, Tauro, morph, OVNIs):** vienen en buena parte de que en Steam algunas coroutines/animators corren con `Time.deltaTime` real (no grabado en el CSV) mientras Rust usa paso fijo `1/60 s` (ej. `TaurusCollider` tiene la curva correcta, pero el ataque arranca en otro cuadro por cuantización del bucle `Taurus_Idle`).
- **Pendientes funcionales de Hilda / Avión antes de darlo por 100% cerrado:**
  1. Botón de cambio de arma en `InputState` / FFI para poder usar las bombas del avión en PC (en Rust ya están probadas).
  2. Conexión de Hilda Berg al Mapa Mundial.
  3. (Optimización posterior) Reducir el atlas de Hilda (33 páginas de 2048) y separar atlas propio del avión + carga/descarga por fase para PSP.
- **Siguiente gran etapa tras cerrar Hilda:** **Etapa 2 — Tutorial de avión (`ShmupTutorialLevel`)**, siguiendo estrictamente Solo Rust Primero -> PC.

---

## 7. Flujo Estándar para Cada Jefe Nuevo (5 Pasos)

1. **Grabar 1–2 partidas en Steam (2 min):** Con `GoldenMasterMod` activo, cubriendo todas las ramas aleatorias del jefe. Quedan en `core/src/tests/traces/`.
2. **Chat nuevo de Claude — Fase 1 (Solo Rust):** Implementar lógica, animadores y hitboxes en `core/src/levels/<jefe>/` (sin tocar C++). Validar con `cargo test --release` + Golden Master (`p_box`, `b_box`, `bx`) hasta 0 diferencias.
3. **Chat nuevo de Claude — Fase 2 (PC: sprites, animaciones y audio):** Exportar atlas/WAVs desde Unity, conectar `plataform_pc/` y correr `avcheck` (`bx` + `sp` + `sfx`) hasta minimizar/eliminar diferencias y fijar línea base.
4. **Compilar y probar 1 sola vez en Windows:** Correr `build.bat` y hacer una pasada rápida para dar el visto bueno final.
5. **Limpieza:** Borrar los `_av.jsonl` pesados que ya no se necesiten de `core/src/tests/traces/` y pasar al siguiente jefe.

---

## 8. Consejos Rápidos para Gemini al Ayudar al Usuario

- **Sé concreto y directo:** El usuario prefiere respuestas cortas, accionables y sin relleno.
- **No inventes soluciones ni edites a ciegas:** Cuando el usuario pegue un reporte de Claude o un bug que sintió jugando, contrasta siempre contra los archivos reales del repo (`core/src/levels/blimp/`, `plataform_pc/render_blimp*.cpp`, `PLAN_AVION.md`) y contra lo que reporta `avcheck`.
- **Divide el trabajo para Claude en prompts enfocados:** Un bloque por vez (ej. solo VFX faltantes, o solo conexión al mapa + botón de cambio de arma, o iniciar `ShmupTutorialLevel` solo en Rust) exigiendo siempre `cargo test --release` + reporte comparativo de `avcheck` antes/después.
