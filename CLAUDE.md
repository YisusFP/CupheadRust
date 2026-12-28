# Reglas de Arquitectura y Desarrollo — CupheadRust

## 0. Mapa Real del Proyecto (Fuente Única de Verdad)
- **Core lógico en Rust (`CupheadRustByYisusFP/core/`):** Único crate Rust (`cuphead_core`) para toda la simulación lógica a 60 Hz (`1280×720`, coordenadas lógicas, 100% ciego a SDL/PSP/archivos/audio). **Nunca crear otro `core/` en la raíz ni duplicar módulos de jefes ya existentes** (ej. usar `levels/blimp/`, nunca `levels/flying_blimp/`).
- **Plataforma PC (`CupheadRustByYisusFP/platforms/pc/`):** Capa SDL2 en C++ y compilación PC (`CupheadRustByYisusFP/build.bat`).
- **Plataforma PSP (`CupheadRustByYisusFP/platforms/psp/`):** Capa PSP en C++/Make (`CupheadRustByYisusFP/build_psp.bat`), enlazada contra `CupheadRustByYisusFP/core`, `CupheadRustByYisusFP/shared/ffi_core.h` y `CupheadRustByYisusFP/assets/`.
- **Código común (`CupheadRustByYisusFP/shared/`):** FFI, render y escenas compartidas. Las rutas cortas se entienden relativas a CupheadRustByYisusFP/.
- **Herramientas (`CupheadRustByYisusFP/tools/`):** Scripts Python de extracción y mod Golden Master (`CupheadRustByYisusFP/tools/GoldenMasterMod/`).
- **Carpetas ignoradas (no leer, no editar, no reutilizar):** `.orchestrator_rust/`, `_para_borrar/`, `_sobrantes_del_repo/`.

## 0.5 Lectura Obligatoria: Rendimiento y Estabilidad en PSP
- **Antes de tocar cualquier cosa que afecte al rendimiento o la estabilidad en PSP, lee [docs/GUIA_OPTIMIZACION_PSP.md](docs/GUIA_OPTIMIZACION_PSP.md).** Aplica a todas las IAs y a todo lo que se ve en la consola: jefes, run and guns, mapa, salas, tarjetas, menús y título.
- Cuenta como tal: empaquetadores (`pack*.py`), hojas y escalas, `*_stage.h`, caché y bancos, `platforms/psp/`, `shared/render_*` y escenas, audio, tablas o código que hagan crecer el EBOOT, lecturas de la tarjeta, y lógica de Rust que corre en cada cuadro.
- **Como mínimo:** la sección 1 (objetivos y reglas), la sección de tu tema, la ficha del nivel (14, 16, 20 o 21), la 17 (deudas) y la 19 (lo que ya se probó y no funcionó).
- **Metas del port:** resolución nativa en todo, animaciones incluidas; 60 FPS estables a 333 MHz; y jugable de forma estable a 100 MHz, que no es obligatorio pero se busca siempre.
- **Al terminar:** mide antes y después (sección 15) y, si cambió un modelo de memoria, un tope, una medición o una deuda, actualiza la guía en el mismo cambio. Si la guía y el código no coinciden, manda el código y se corrige la guía.

## 1. Orden Obligatorio "De Abajo Hacia Arriba" (Bottom-Up Gate)
**PROHIBIDO** avanzar a un nivel superior mientras el nivel inferior no esté terminado, compilando y con **todos** sus tests (incluidos los Golden Master correspondientes) en verde:

1. **Nivel 0 — Base y Determinismo:** Matemáticas (`math.rs`), `f32`, RNG (`rng.rs`, `levels/rand.rs`), `animctl.rs`, `coltab.rs`, temporizadores y constantes extraídas de prefabs/escenas.
2. **Nivel 1 — Movimiento y Física del Jugador:** Motor en tierra (`player.rs`) y en avión (`plane/`), entrada, bounds, dash/encogerse, salto y aterrizaje. **Gate:** traza Golden Master de Steam pasando sin divergencias.
3. **Nivel 2 — Armas, Proyectiles, Parry y Colisiones:** Disparos (`weapons/`, `plane/peashot.rs`), EX/Super, hurtboxes, hitboxes y parry. **Gate:** tests unitarios + Golden Master pasando.
4. **Nivel 3 — Un Solo Jefe / Una Sola Fase a la Vez:** Primero tabla de propiedades/escena (`props.rs`, `consts.rs`), luego **una fase/ataque a la vez** con verificación contra el C# original y traza Golden Master (`check_boss=1`) antes de pasar a la siguiente fase o a la capa C++ (`render_*.cpp`).

Si una tarea pide algo de un nivel superior (ej. un jefe) y falta o falla algo del nivel inferior, **detente, reporta qué falta abajo y resuelve primero el nivel inferior**.

## 1.5 Regla Estricta: Solo Rust Primero (Prohibido C++ / Sprites Antes de Tiempo)
- **Separación estricta de fases:** Durante el port de mecánicas, física, armas o jefes, trabaja **exclusivamente en Rust (`CupheadRustByYisusFP/core/`)**.
- **PROHIBIDO tocar C++ o assets visuales antes de tiempo:** No edites `shared/`, `platforms/pc/`, `platforms/psp/`, `ffi_core.h` ni empaquetes PNGs/sprites/atlas (`pack_*_atlas.py`) mientras la lógica completa del jefe o sistema en Rust no compile y pase al 100% sus tests unitarios y trazas Golden Master.
- Solo se pasa a C++ (`render_*.cpp`, `assets.cpp`, audio) cuando toda la simulación Rust del jefe/nivel está terminada y en verde.
- **Excepción (autorizada por Yisus, 2026-12-03):** se permite tocar `platforms/pc/main.cpp` y `shared/menu_profile.*` para conectar un nivel con el mapa y guardar su progreso (por ejemplo `record_flower_win`), siempre que la simulación Rust del nivel ya pase todas sus trazas Golden Master.

## 2. Fidelidad 1:1 (Decomp-Driven Porting)
- **Referencia obligatoria al original:** Antes de programar o corregir cualquier ataque, patrón, hitbox, hurtbox, vida, daño, física, easing o transición de fase, revisa los scripts C#, prefabs y escenas en la raíz indicada por `CUPHEAD_UNITY_ROOT` o, si no está definida, por `git config --get cuphead.unityRoot` desde el repositorio. Verifica que contenga `Assets/` y úsala en modo de solo lectura. Si falta, configura `git config --local cuphead.unityRoot "<ruta-local>"` antes de continuar.
- **Solo `f32` (prohibido `f64`):** Toda física, velocidad, posición, temporizador, ángulo y trayectoria debe usar `f32`, igual que `float` en Unity/C#.
- **Orden exacto de ejecución por frame (`60 Hz`):** Respeta el orden de Unity (`FixedUpdate` vs `Update` vs `LateUpdate`, avance de `Animator` y disparo de *Animation Events*).
- **Código Rust plano, explícito y orientado a datos:** Convierte coroutines (`IEnumerator` / `yield return`) en máquinas de estados explícitas (`enum`) con temporizadores. No inventes traits complejos ni abstracciones genéricas innecesarias.
- **Justifica la referencia:** Indica brevemente qué archivo/método C# o asset de `cuphead-unity-pruebas` consultaste para la lógica y constantes.

## 3. Verificación y Pruebas (Golden Master + `cargo test`)
- **Arnés Golden Master existente:**
  - Trazas grabadas del Cuphead real de Steam viven en `CupheadRustByYisusFP/core/src/tests/traces/*.csv` (grabadas con `CupheadRustByYisusFP/tools/GoldenMasterMod/`).
  - El reproductor está en `CupheadRustByYisusFP/core/src/tests/golden_master.rs`.
  - Ejecuta `cargo test --release -- golden_master --nocapture` en `CupheadRustByYisusFP/core/` para validar frame por frame contra el juego original.
- **Tests reales, no inventados:** Prioriza pruebas espejo (*Golden Master*) comparando frame por frame (`x`, `y`, `grounded`, `facing`, `hp`, `boss_hp`) contra trazas reales de Steam/Unity. No agregues tests que solo validen suposiciones propias sin contrastar contra el C#.
- **Compilación y tests obligatorios:** Después de cada cambio en Rust, ejecuta `cargo test --release` dentro de `CupheadRustByYisusFP/core/`. Reporta exactamente cuántos pasaron y si alguno falló; nunca des una tarea por terminada si falla la compilación o hay regresiones sin explicarlas.

## 4. Arquitectura Modular y Tamaño de Archivos
- **Límite de tamaño:** Mantén los archivos enfocados y manejables (**200–350 líneas máx.** como objetivo). Divide por responsabilidad: jugador (`player.rs`), avión (`plane/`), armas (`weapons/`), colisiones compartidas, y una carpeta por jefe/nivel (`levels/<boss>/mod.rs`, fases, ataques, constantes).
- **Capa de Plataforma (`platforms/pc/` y `platforms/psp/`):** Separa render, carga de assets, audio y controles; unifica estructuras de sprites/animación y mantén el debug visual (hitboxes, barras) detrás de una tecla rápida (`F1`).

## 5. Gestión de Memoria y Descarga de Assets (VRAM/RAM)
- **Objetivo:** Minimizar RAM/VRAM para hardware limitado (PSP) **sin sacrificar 60 FPS estables**.
- **Descarga segura por fase:** Libera texturas/audio exclusivos de una fase únicamente cuando completó su animación de salida/derrota y no volverá a aparecer en el combate.
- **Protección contra tirones:** Mueve cargas pesadas a ventanas seguras de transición; mantén residentes los assets globales del nivel (Cuphead, proyectiles comunes, HUD, fondo) para que *Retry* sea instantáneo; al salir del nivel, libera el 100% sin fugas.

## 6. Flujo de Trabajo y Control de Cambios
- **Un cambio a la vez:** Al corregir bugs visuales o de lógica, toca solo los archivos relacionados; no refactorices mecánicas que ya funcionan.
- **Refactors aislados:** Divide archivos grandes en tareas dedicadas exclusivamente a refactorizar, sin mezclar mecánicas nuevas.
- **Bitácora de IA:** Al empezar una tarea lee "En curso" y las últimas 5 entradas de `BITACORA_IA.md`, anota tu área mientras trabajas y añade una entrada con tu autor al terminar. Para rendimiento y estabilidad en PSP lee antes `docs/GUIA_OPTIMIZACION_PSP.md` (sección 0.5); `PSP_RENDIMIENTO.md` es el histórico de mediciones; para el mapa de herramientas y ediciones PSP (`CUPHEAD_PSP_OPT`, `CUPHEAD_PSP_DEV`, `CUPHEAD_LIVE`) revisa `HERRAMIENTAS.md`.
- **Mapa vivo:** Si creas o mueves archivos en `CupheadRustByYisusFP/`, actualiza `CupheadRustByYisusFP/MAPA.md` con una línea por archivo.

## 7. Sistema de Versiones y Reglas Anti-Regresión (Base Única)
- **Fuente única de verdad (`main` + tags `vX.Y.Z`):** Todo arreglo de rendimiento, estabilidad, idioma o ajuste de edición Dev/Casual **debe vivir en `main`**. Queda **prohibido** dejar parches de lanzamiento fuera del repositorio (como `ajustes-dev.patch` o binarios modificados a mano).
- **Cada versión parte de la anterior:** Toda rama nueva (`feat/*`, `fix/*`, `perf/*`) nace desde el último `main` verificado/etiquetado y se cierra al integrarse. No se arrastran worktrees viejos durante días sin sincronizar con `main`.
- **Sello visible de versión:** `VERSION` alimenta automáticamente `shared/version.h`, el título `PARAM.SFO` del EBOOT (`Cuphead Port vX.Y.Z` / `Cuphead Port Dev vX.Y.Z`), `00_LOGS/arranque.log`, los créditos del port y la ventana de PC.
- **Candado obligatorio antes de desplegar o cortar versión:** Ejecutar `python tools/release_check.py --test`. Debe pasar en verde (cero marcadores de conflicto, LF en `Makefile`/`pack.py`/`run.sh`, `cargo test` sin fallos, assets PSP completos y **≥ 1,800 KB libres en partición de usuario PSP-1000**).
- **Corte y despliegue oficial:** Usar `python tools/release_cut.py X.Y.Z` (tras actualizar `CHANGELOG.md`) para etiquetar la base inmutable `vX.Y.Z`, y `python tools/deploy_psp.py` para copiar a la PSP con respaldo automático y sin tocar partidas ni logs.
