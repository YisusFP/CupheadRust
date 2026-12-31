# Registro de versiones — CupheadRust

Cada versión etiquetada (`vX.Y.Z`) en `main` es una **base inmutable y verificada** sobre la cual se construye la siguiente versión.
Ningún parche de lanzamiento (rendimiento, idioma, opciones Dev/Casual) puede vivir fuera de `main`.

## Cómo cortar una nueva versión
1. Asegúrate de tener `main` limpio y todos los cambios integrados.
2. Compila PC (`build_pc.bat`) y PSP (`build_psp.bat both`).
3. Ejecuta el candado anti-regresiones: `python tools/release_check.py --test`.
4. Si pasa en verde (incluyendo presupuesto de RAM PSP-1000 y pruebas Rust), actualiza esta lista y ejecuta:
   `python tools/release_cut.py X.Y.Z`
5. Sube rama y etiqueta (`git push origin main --tags`) y despliega a consola con `python tools/deploy_psp.py`.

---

## [0.2.0-dev] — En desarrollo (base sobre v0.1.0 / `main`)
**Estado:** NO lista para etiquetar como `v0.2.0` hasta cumplir presupuesto de RAM PSP-1000 y pulido de Isla 1.

### Agregado
- Sistema formal de versiones (`VERSION`, `CHANGELOG.md`, `shared/version.h`, `tools/release_check.py`, `tools/release_cut.py`, `tools/deploy_psp.py`) con sello visible en XMB (`PARAM.SFO`), `00_LOGS/arranque.log`, créditos del port y ventana de PC.
- Mapas de **Inkwell Isle Two** e **Inkwell Isle Three**, Die House 2 y guardado v12 con migración automática desde v1..v11.
- **Viaje entre islas como el original:** King Dice solo se cruza la primera vez; después la casa del dado lleva directo a la isla, en los dos sentidos. La primera llegada a las islas 2 y 3 tiene su escena animada (PC y PSP, en inglés y español).
- **El palacio del Rey Dado en PC (base):** tablero, nueve minijefes y pelea final jugables de principio a fin con cajas en vez de dibujos, y su música (`--king-dice` y `--dice <nombre>`).
- **Mapa de Inkwell Hell en PC:** se entra desde la isla 3 y se vuelve por la cueva. Desde él se juegan el Rey Dado y el Diablo (Regular y Experto); vencer al primero abre la torre del segundo. Con sus luces, la cámara que se aleja en el casino, la moneda escondida, las banderas y la página FINALE. Guardado v14 solo en partidas que llegaron ahí (`--map4`).
- **Mapa de Inkwell Hell en PSP:** el mismo, a resolución nativa, con sus luces y la cámara que se aleja. El Diablo se juega desde su torre y queda guardado. El casino no se abre hasta que el Rey Dado tenga su pelea en PSP.
- **Chips Bettigan en PSP:** el segundo minijefe del Rey Dado, a resolución nativa, con su sonido, el humo del casino y la cámara que se inclina. Sale al caer en la casilla 2 del tablero y en la práctica.
- **Mr. Wheezy en PSP:** el tercer minijefe del Rey Dado, a resolución nativa, con su sonido, los fuegos del foso y el humo. Sale al caer en la casilla 3 del tablero y en la práctica.
- **Pip and Dot en PSP:** otro minijefe del Rey Dado, a resolución nativa, con su sonido, el piso que corre, los picos, la bola y el pájaro. Sale al caer en la casilla 5 del tablero y en la práctica.
- **Hopus Pocus en PSP:** otro minijefe del Rey Dado, a resolución nativa, con su sonido, las calaveras, las cartas y la plataforma. Sale al caer en la casilla 6 del tablero y en la práctica.
- **Phear Lap en PSP:** el primer minijefe de avión del Rey Dado en la consola, a resolución nativa, con su sonido, la pista entera, los regalos, los jinetes y la explosión de la súper. Sale al caer en la casilla 7 del tablero y en la práctica.
- **Pirouletta en PSP:** otro minijefe del Rey Dado, a resolución nativa, con su sonido, las canicas y las cuatro fichas que un parry vuelve plataforma. Sale al caer en la casilla 9 del tablero y en la práctica.
- **Mangosteen en PSP:** otro minijefe del Rey Dado, a resolución nativa, con su sonido, el disparo por la boca y las tres tizas que cruzan a saltos. Sale al caer en la casilla 10 del tablero y en la práctica.
- **Mr. Chimes en PSP:** el último minijefe del Rey Dado, de avión, a resolución nativa, con su sonido, la vitrina, las doce cartas que se voltean a parrys, la grúa y las notas. Sale al caer en la casilla 11 del tablero y en la práctica. **Con él ya están los nueve.**
- **Mugman con sus propios dibujos en PC:** a pie, en avión, encogido, en la súper bomba y en el mapa (antes era Cuphead pintado de azul, y en avión Cuphead tal cual).
- **Animaciones del jugador como en el original:** el mismo Animator de Unity decide cada pose. En PC se agregan apuntar sin disparar, el dash y el golpe sin la sombra pegada, el parry completo y su versión rosa, girar agachado y la entrada completa.
- **Las mismas poses en PSP, con los dos personajes:** apuntar, dash, golpe, agacharse, girar, parry completo y rosa, y el final de la entrada de Mugman, a resolución nativa y sin leer la tarjeta en la pelea. La RAM libre estimada sube unos 70 KB.
- **Super Art II (invencible) y III (fantasma) en PC y PSP:** se equipan desde la tarjeta y tienen sus animaciones, su sonido y los cambios de tono de la música.
- **Base del modo Randomizer (PC):** los 17 jefes cambian de lugar en el mapa, con armas, súper y amuleto al azar si se eligen, y un código para compartir el mismo reto (`--randomizer`).
- **Base del modo speedrun (PC):** categorías y reglas de speedrun.com, cronómetro con y sin cargas, parciales y marcas (`--speedrun list`). Hoy se pueden terminar las islas sueltas y los niveles sueltos.
- **Modo 1 HP / No-Hit en PSP (base):** se elige al crear la partida, con arriba y abajo. Por jefe (reintentos sin límite), por isla (al morir se repite la isla, con punto de control al llegar a cada una) o por partida (morir contra un jefe la empieza de cero). Guardado v13 solo en partidas con el modo.
- 12 NPCs de Islas 2 y 3 con recompensas, música de piano (4 pistas: Casa e Islas 1–3) y bloqueo global de filtros visuales (`Two-Strip` / `B&W`).
- NPCs revisados contra el original: zonas para hablar, condiciones, canción del cuarteto y pista de Quadratus. **Las mini-bombas ya no las da Canteen en la isla 1, sino en la isla 2**; las partidas que ya las tenían las conservan.
- Jefes y Run & Gun integrados en `main`: **Sally Stageplay** (PC + PSP), **Phantom Express** (PC + PSP), **Funfair Fever** (PC + PSP), **Rugged Ridge** (PC + PSP), **Funhouse Frazzle** (PC) y **Perilous Piers** (PC).
- Auditorías y arreglos de fidelidad en Isla 1 y audio de Islas 2 y 3.
- **Grano de película en PSP, como en PC y en el original:** viñeta, grano, motas, pelos y rayones a resolución nativa en todo el juego menos las pantallas de carga. No lee la tarjeta en la pelea ni gasta huecos de textura; cuesta pintar una pantalla más por cuadro. En Dev se apaga desde los ajustes PSP.
- **Los cinco jefes de la Isla 1, corregidos contra el original en PC y PSP:** pausa de 0,15 s con cada golpe de súper, destello de golpe con su mezcla real, cámara y capas del fondo, los dibujos que faltaban en sus animaciones y las muertes completas de las plantas de Cagney y los zepelines de Hilda. En PC, el polen de Cagney ya altera la imagen y la música. En PSP, varias tomas de cada sonido, menos manchas de color y casi ninguna lectura de tarjeta con Ranas e Hilda en el simulador.
- **Beppi the Clown, corregido contra Steam en PC y PSP:** el coche, los perros, las explosiones, el tren y los pingüinos hacen cada cosa en el cuadro en que la hace el original; destello de golpe con su mezcla real, varillas y animaciones en fase, y los sonidos que faltaban (el caballo al rebotar, el mordisco del perro rosa y el final de su caída) con los volúmenes de la escena.
- **Baroness Von Bon Bon, corregida contra Steam en PC y PSP:** los minijefes, el racimo, las bolas del rompemuelas y el suelo que arrastra siguen la grabación cuadro a cuadro; la menta y la transformación llevan sus tiempos reales; el waffle se sacude antes de estallar y deja estelas, cada cosa va en su capa y los golpes destellan con su mezcla real.
- **Menú de equipo y lista de jefes a resolución nativa en PSP:** tarjetas, iconos y letras a un texel por píxel, con los dos personajes. La lista recupera las casillas, palomitas, estrellas de Experto y pestañas de mundo del original, y ya no se traba al abrirse.
- **Dr. Kahl's Robot, corregido contra Steam en PC y PSP:** las bombas golpean donde se ven, las gemas abren y giran como en el original en cada dificultad, paredes, corazón, escotilla e imán van en su cuadro, el ataque de Kahl se anima a su velocidad y los súper sacuden la cámara y frenan un instante al robot.
- **Tienda de Porkrind, corregida contra el original en PC y PSP y a resolución nativa real en PSP:** Porkrind apoya el brazo sobre el mostrador, la puerta rebota al abrir, el contador es el rojo del original y crece al pagar, las monedas saltan al comprar, y cada artículo lleva su altura y su sombra. En PSP todo cae en un píxel entero, la pizarra se lee y entrar ya no se traba.
- **Dieta de RAM PSP-1000 (`1c3a49f`):** `opt-level="s"` en Rust, `-Os` en escenas/dibujadores, deduplicación `CH_RODATA` de tablas de atlas y eliminación de copias `GameState` en `.bss`, recuperando **> 2,050 KB libres** en Casual (`EBOOT < 4 MB`) y **> 1,900 KB** en Dev (restaurando `film_splash`, `film_book`, `djimmi_dunes.bin` + Súper del Genio y `cache_expand()`).
- **Isla 1 100% nativa `3/8` en PSP:**
  - Los 5 jefes (**Goopy Le Grande**, **The Root Pack**, **Cagney Carnation**, **Ribby & Croaks** y **Hilda Berg** + soporte nativo de Mugman) y **todos sus fondos** (`veggies_bg`, `slime_bg`, `frogs_bg`, `flower_bg`, `blimp_bg`) a escala `3/8` pura (`0.375x`, 1 texel = 1 pixel en `480×272`) con cortes automáticos sin costuras (`> 504` texeles alineados a 3 texeles / 8 px lógicos) y tablas `.tab` externas, eliminando los bancos dobles `isle_detail_0..5`.
  - **Mapa completo de Isla 1** (`map_w1_nat_base/top_0..5.gu` `3×2` sin costuras con dithering Floyd-Steinberg, `w1_ent/obs/wat_nat` con agua en celdas `224×224`, bajando de 28 → 24 hojas en caché).
  - **Las 5 salas de Isla 1** (`tutorial`, `shop`, `mausoleum`, `dice_gate`, `shmup_tut`) a `3/8` puro con cortes sin costuras y tablas `.tab` externas.
  - **Los 2 Run & Gun de Isla 1** (**Forest Follies** y **Treetop Trouble**, decorado + enemigos) a escala nativa con zoom `5/16` (`0.3125`, exacto para zoom `0.811`) y empaquetado skyline por 64 zonas en `sheet_store.h` (`forest.bnd` 5.18 MB, `tree.bnd` 4.97 MB, bajando hojas de decorado por cuadro a ~17.5 / ~11.7 y eliminando `isle_detail_6/7`), liberando ~42 KB en el EBOOT.
- **Oleada 0 de optimización PSP-1000 (Deudas #11 y #12):**
  - `assets/map_ui/*.png` compactado en **4 hojas nativas `3/8`** (`map_ui_common_nat.gu` con 41 sprites + `map_titles_w{1,2,3}_nat.gu`, eliminando 59 archivos sueltos y `card_fader.gu`), `warm_world` corregido para cargar `full_vogue_extrabold` / `full_memphis_medium` en lugar de `bitmap_*`, `RoomTabState` pre-abierto detrás del reloj de arena, guardado en `launch()` movido tras `iris_close()`, y corrección de stubs en `tools/psp_ge_sim`.
- **Oleada 1 de optimización PSP-1000 (Deudas #9, #4 y #5):**
  - **Deuda #9 (`-179 KB` en EBOOT):** eliminado el enlace con `libstdc++` (demangler, unwinder, tablas de excepciones y guardias con `-fno-threadsafe-statics` + operadores `new`/`delete` mínimos en `platforms/psp/main.cpp`).
  - **Deuda #4 (`-225 KB` en EBOOT):** tablas estáticas de **Grim** (`grim.tab`, 77 KB), **Baronesa** (`baroness.tab`, 68 KB), **Abeja** (`bee.tab`, 66 KB) y **Beppi** (`clown.tab`, 22 KB) migradas fuera del EBOOT con `StageTable`, subiendo la RAM libre estimada en Casual a **~2,489 KB** (superando el umbral de `2,420 KB` de Djimmi sin tocar `PSP_HEAP_SIZE_KB`) y en Dev a **~2,340 KB**.
  - **Deuda #5 (`-5.7 MB` en Memory Stick / ~1.9–2.0 MB menos de pico de montón por jefe):** audio de **Beppi** (`fight12.bin`, `2,446 → 533 KB`), **Baronesa** (`fight13.bin`, `2,623 → 575 KB`) y **Grim** (`fight16.bin`, `2,453 → 573 KB`) convertido de PCM a IMA ADPCM, liberando 7–8 huecos extra de caché de texturas en el montón.
- **Oleada 2 de optimización PSP-1000 (Deudas #2 y #8):**
  - **Deuda #2 (Beppi al modelo C / `SheetStore`):** añadido `clown` a `streamed_bank` (`gu_assets.cpp`) y `STREAMED` (`pack_bands.py`), reemplazando `load_tail` por `store()`/`plan()` por fase + `live_touch` en `clown_stage.h`.
  - **Deuda #8 (aislamiento de hojas por fase + `store`/`plan` completos):**
    - `pack_isle1_native.py` ahora empaqueta `blimp`, `blimp_extra`, `frogs`, `frogs_morph` y `flower` en grupos de fase aislados (`BLIMP_ANIM_GROUP`, `FLOWER_ANIM_GROUP` y fases de `frogs`), reduciendo el footprint de Hilda de `58/39/55` hojas por grupo a `10` (común/avión), `23` (Lady), `8/8/5` (Tauro/Géminis/Sagitario) y `49` (Luna), de modo que todo el Día (`~3.5 MB`) y toda la Luna (`~3.6 MB`) caben 100% en `SheetStore`.
    - `blimp_stage.h`, `frogs_stage.h` y `flower_stage.h` actualizados con `store()` por acto/fase, `plan()` + `live_touch` completo y `12` huecos extra en `LEVEL_FLOWER`.
    - `bee_stage.h` corregido: columnas fijas y panales restantes en `store()`, `honey_pool` priorizado antes de ataques futuros, y en `plan()` los ataques del jefe van antes de miel/goteras con refresco cada 1 s en lugar de 0.33 s.
- **Fix de Treetop Trouble + Mugman (caché sin thrashing):**
  - Audio de **Forest Follies** (`fight6.bin`, `1,092 → 243 KB`) y **Treetop Trouble** (`fight7.bin`, `3,476 → 854 KB`) convertido de PCM a IMA ADPCM, liberando **~2.62 MB** de montón para subir `LEVEL_TREE` a `allocate_live_pages(16)` (`+9–10` huecos de caché extra) + `warm_live_foot_poses()`.
  - Corregido `isle1_rg_stage.h` para no precalentar ni refrescar con `live_touch` las 5 hojas de `art.cuphead` cuando `nativeMug` está activo (`+5` huecos recuperados para Mugman → **~44 huecos útiles**, por encima del pico del tronco).
  - Eliminado el bloque obsoleto `forestLead`/`lead[]` de `gu_world.cpp` (`-104` líneas) que refrescaba índices antiguos del atlas no nativo y desalojaba hojas activas durante la subida del árbol.
- **Oleada 3 de optimización PSP-1000 (Deudas #6, #7 y #14 — candados anti-regresión):**
  - **Deuda #6 (`tools/release_check.py`):** umbrales de RAM endurecidos a `≥ 2,420 KB` en Casual (Djimmi `all=1` + Grim 0 lecturas) y `≥ 2,250 KB` en Dev; añadidos `cover_isle4.bin` y los 9 `.tab` restantes (`77` assets obligatorios), verificación automática de `pack_cover.py --revisar` y bandera `--bands` (`pack_bands.py --revisar`).
  - **Deuda #14 (`tools/deploy_psp.py`):** detección y limpieza segura de hojas sobrantes únicamente dentro de `assets/` (con confirmación interactiva o `--prune-assets`), protegiendo partidas, logs, respaldos `EBOOT-pre-*.bak` y traducciones `text_es_*` / `*_es*`.
  - **Deuda #7 (`tools/psp_ge_sim/host.cpp`):** `libre` por defecto ajustado al mayor hueco real de PSP-1000 Casual (`1,999,872 B` en lugar de `2,707,968 B`) y `usado_heap()` actualizado con los nuevos tamaños IMA ADPCM de `fight6/7/12/13/16.bin`.
- **Cierre de audio IMA ADPCM + Cuphead y Mugman a escala nativa `3/8` (Deuda #13 + Puntos 2 y 3):**
  - **100% del audio de jefes en IMA ADPCM:** convertidos los últimos 5 bancos PCM (`fight1.bin` Diablo `5.14 → 0.99 MB`, `fight2.bin` Goopy `1.74 → 0.35 MB`, `fight3.bin` Ranas `2.88 → 0.65 MB`, `fight4.bin` Flor `0.95 → 0.22 MB`, `fight5.bin` Hilda `5.16 → 1.19 MB`: **-12.47 MB**), habilitando hasta **16 huecos extra** de caché en `LEVEL_BLIMP`, `LEVEL_DEVIL`, `LEVEL_FROGS`, `LEVEL_FLOWER` y jefes de Islas 2–3.
  - **Ajuste de montón (`PSP_HEAP_SIZE_KB` `8704 → 8448 KB`):** sube la RAM libre de partición a **2,731 KB en Casual** y **2,582 KB en Dev** (incluso Dev supera holgadamente el umbral de `2,420 KB` de Djimmi).
  - **Mugman a escala nativa PSP `3/8` (`0.46 → 0.375` a pie, `0.41 → 0.375` en avión):** reduce de **11 → 8 hojas** a pie y **6 → 5 hojas** en avión (`mm_foot_v1.bnd` baja de `~985 KB` a **`522 KB`** ≤ 2 ranuras), recortando `playerSlots` a la mitad (`4 → 2`, **+512 KB / +2 ranuras permanentes** en todos los niveles a pie) y generando `mugHotFoot[]` dinámico en `mug_tiles.inc`.
  - **Cuphead a escala nativa PSP `3/8` (`0.41 → 0.375`):** reduce `actor_v1` de `commonCount=3, heroCount=8` a **`commonCount=2, heroCount=6`** (todas las 108 poses básicas caben en solo **2 hojas**, error medio `12.31 → 2.41`), empaqueta las 6 hojas de Cuphead dentro de `cards_v1.lz4` (0 ranuras robadas y sin `sceIoOpen` sueltos de 110 ms), y evita `stat()` innecesarios de `actor_v1` al jugar con Mugman fuera del Diablo.

### Pendientes para cerrar `v0.2.0`
- Integrar generación de textos en español (`text_es_*.bin` y carteles traducidos) dentro del flujo oficial de `main` / `pack.py` (hoy solo existen en `InstaladorPSP`).
- Decidir qué ajustes de `ajustes-dev.patch` (`psp_sync = true`, `100 MHz`, `bands-gu.csv`) entran permanentemente a `main`.
- Integrar `feat/mermaid` (`8d962c6`: cámara vertical de Cala Maria, coral dañino y tiempos contra Steam).
- Pulido final de Isla 1 según pruebas reales en PSP-1000.

---

## [0.1.0] — 2026-12-24 (Lanzamiento público inicial — Isla 1 en PSP)
**Base histórica:** `Lanzamiento PSP` (Fluidez 8 + créditos nuevos + textos en español vía `InstaladorPSP`).
- Isla 1 completa en PSP-1000 (5 jefes, 2 Run & Gun, Casa, Tutoriales, Tienda, Mausoleo I, Die House, Mapa, Mugman y El Diablo).
- EBOOT ~3.27 MB con ~2.6 MB libres en partición de usuario PSP-1000.
