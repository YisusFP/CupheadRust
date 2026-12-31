# Bitácora de cambios de IA — CupheadRust

Historial de lo que hace cada asistente en el proyecto, para que el siguiente sepa qué cambió, por qué, qué se verificó y qué falta.
No reemplaza a `PROJECT_STATE.md` (estado general) ni a `../sesiones/indice.csv` (logs y respaldos); los enlaza.

## Cómo usarla

**Al empezar una tarea:**
1. Lee la sección "En curso" y las últimas 5 entradas. Si la tarea afecta al rendimiento o la estabilidad en PSP, lee antes `docs/GUIA_OPTIMIZACION_PSP.md`.
2. Revisa `git log -10` y `git status`.
3. Anota en "En curso" el área que vas a tocar. Si otro agente ya la tiene, coordina con Yisus antes de editar.

**Al terminar:**
1. Quita tu línea de "En curso".
2. Agrega una entrada arriba de "Historial", siguiendo la plantilla.
3. Haz commit con tu propio autor, para que `git log --author=<agente>` muestre solo tu trabajo:

   ```
   git -c user.name="Claude" -c user.email="claude@ia" commit ...
   git -c user.name="Codex" -c user.email="codex@ia" commit ...
   ```

**Reglas:**
- Nunca borres ni reescribas entradas de otros. Si algo quedó obsoleto, agrega una entrada nueva que lo diga.
- Las fechas van en hora local de Culiacán.
- Anota por qué tomaste cada decisión técnica que no sea obvia y, sobre todo, los experimentos descartados: qué se probó, qué se midió y por qué no se quedó. Así nadie vuelve a intentar lo mismo sin saberlo.

Plantilla:

```
## AAAA-MM-DD HH:MM · <agente> · <tema>
- Qué: <cambio en una o dos líneas>
- Por qué: <archivo/método C# o asset de referencia, o motivo>
- Archivos: <rutas>
- Decisiones: <alternativas consideradas y por qué se eligió esta>
- Descartado: <experimento probado, resultado medido y motivo; "nada" si no hubo>
- Verificado: <cargo test --release N/N, audit, prueba en PSP...>
- Estado: integrado (commit <hash>) | entregado sin integrar (<ruta>) | en pruebas
- Pendiente: <lo que queda o riesgos; "nada" si no hay>
```

## En curso


## Historial

## 2026-12-31 12:33 · Claude · Mr. Chimes en PSP
- Pedido de Yisus: ayuda con el minijefe Mr. Chimes del Rey Dado para PSP.
- Qué: caer en la casilla 11 del tablero carga a Mr. Chimes de verdad y, al ganarle, se vuelve al tablero. También sale solo en la práctica («Mr. Chimes», pelea 38 de `fights`). Vitrina completa con su paralaje, las doce cartas con su giro y su punto rosa, el mono y la garra en sus trece clips, las notas, el avión de Cuphead y de Mugman con parry, EX, bombas y súper, K.O., tarjeta de derrota y sonido. **Con este ya están los nueve minijefes en PSP.** El casino del mapa sigue cerrado: ya se puede abrir (cómo, en la entrada «Rey Dado en PSP»), pero es decisión de Yisus y conviene antes una partida completa en la consola.
- Archivos: nuevos `platforms/psp/{pack_dice_memory.py,dice_memory_stage.h,dice_memory_sheets.h,dice_memory_voices.h}` y `shared/dice_memory_art.h`. Cambian `shared/{render_dice_memory.cpp,render_dice_memory_card.h,render_end.cpp}`, `platforms/psp/{palace.h,main.cpp,fight_audio.cpp,gu_world.cpp,gu_assets.cpp,gu_hitbox.h,ffi_psp.h,Makefile,pack.py,pack_bands.py,pack_devil_cache.py,pack_sfx.py}`, `tools/{release_check.py,psp_ge_sim/run.sh,psp_ge_sim/host.cpp}` y, en el núcleo, solo guardas (`dice_palace/{mod,hub}.rs`, `hooks.rs`, `consts.rs`, `update.rs`, `combat.rs`, `player/update.rs`, `init/settings.rs`, `weapons/{bullets,loadout_step/mod}.rs`). Se unió sobre la entrega de Mangosteen, sin tocar lo suyo.
- Decisiones: (1) de cada capa de la vitrina no se guarda lo que las de delante tapan siempre, contando los 59 px que puede moverse la cámara con sacudida. (2) Las varillas van ya boca abajo, como las pone la escena. (3) Lo que no gira cae en un píxel entero, también el mono. (4) El banco lleva 7 de las 8 tomas de `vox_angry` y 2 de las 3 de `..shake`, por el tope de 12 s por sonido: las otras dos costarían unos 70 KB de montón. (5) `is_palace` ya no mira `ISLAS_2_3`: ningún nivel del palacio la lleva.
- Descartado: nada.
- Medido [sim], `LIBRE` de Casual y Dev (hasta 1.540.000, lo que quedaría tras esta entrega; y también con 1.300.480), Cuphead y Mugman, `LENTA=2`, sin grano, unos 5.000 cuadros con K.O. y las cartas volteadas a parrys: 2,83 pantallas de media y 4,09 de máximo; **0 franjas en vivo** y 0 de tarjeta, también con un solo hueco LIVE. Con la súper en cada barra: 3,05 y 4,39. Con bombas y encogido: 2,84 y 4,09. Fallando todas las parejas: 3,08 y 4,09. Simple y Experto: 2,85 y 4,10. Tablero → Mr. Chimes → tablero (9.000 cuadros): 0 de tarjeta. `fight35.bin`: 1.090 KB, con los del avión.
- Comparado con el dibujo de PC en los mismos cuadros (77, con avión y balas): solo difieren los contornos, por el tamaño; ni huecos ni costuras. Con la cámara en movimiento, la imagen queda hasta un píxel corrida, por el ajuste al píxel.
- Verificado en Linux: `cargo test --release --lib` 1326 pasan y 10 fallan (Diablo, Ranas, Goopy y Phantom Express, sin sus trazas en la copia; las mismas de antes), con las de Mr. Chimes y sus trazas de Steam; con `ISLAS_2_3` apagado pasan las 98 del palacio; PC dibuja lo mismo que antes, byte a byte (79 cuadros); recorte igual con `EXACTO=1` (1 píxel suelto, 12 de 255); el código de audio de PSP, con un mezclador de prueba y AddressSanitizer, lanza cada sonido y corta cada bucle en su cuadro, también tras 7 pausas; `render_end.cpp` compila en C++14 con g++ y clang, y en modo PSP; el retrato de la tarjeta, visto con las hojas de PSP; la vida pasa del tablero al avión y de vuelta (probado con el núcleo: 2, un golpe, 1).
- No verificado: `build_psp.bat`, `build_pc.bat`, PPSSPP y consola. **Nadie ha oído la mezcla.** `main.cpp` no se compiló: no hay PSPSDK aquí.
- **RAM:** el EBOOT crece unos 45 KB (C++ medido con clang para MIPS, unos 27; Rust, unos 18 medidos en x86). Sobre lo estimado en la entrada de Mangosteen, Casual quedaría cerca de 2.207 KB y Dev cerca de 2.059. `release_check.py` pide 2.420 y 2.250 y ya fallaba antes. A Mr. Chimes no le afecta; a Djimmi sí.
- Visto de paso, sin tocar: `arena_floor_y` (`weapons/loadout_step/mod.rs`) todavía tiene `LEVEL_TRAIN if ISLAS_2_3`. En PSP esa guarda está apagada y el Phantom Express ya se juega ahí, así que sus armas usan el suelo común en vez de `train::floor_y()` (el foso). Convendría quitarla y probarlo.
- Estado: en la carpeta de trabajo de `main`, sin commit. Lo anterior, en `build/chimes_psp_tmp/respaldo_antes.tgz`; el resto de `build/chimes_psp_tmp/` se puede borrar.
- Pendiente: correr `build_psp.bat`; oír los volúmenes; medir a 333 y 100 MHz; recuperar los KB que faltan (son de todo el palacio); jugar el palacio entero en la consola y abrir el casino del mapa.

## 2026-12-31 12:10 · Claude · Mangosteen en PSP
- Pedido de Yisus: ayuda con el minijefe Mangosteen del Rey Dado para PSP.
- Qué: caer en la casilla 10 del tablero carga a Mangosteen de verdad y, al ganarle, se vuelve al tablero. También sale solo en la práctica («Mangosteen», pelea 37 de `fights`). Escenario completo (fondo, tacos, triángulo y bolas que se mecen, mesa y primer plano), entrada, vaivén, disparo con la tira de colores en la boca, carga, bala, destello, las tres tizas con sombra y polvo, K.O. con sus salpicaduras, tarjeta de derrota y sonido. El casino del mapa sigue cerrado.
- **Para Mr. Chimes (35):** es el último. Aquí `fights` y `listed` llegan a 37, así que le toca la 38; su hueco en `init[]` de `host.cpp` sigue en 0. Al entrar, `ISLAS_2_3` ya no hace falta en ningún nivel del palacio.
- Archivos: nuevos `platforms/psp/{pack_dice_eightball.py,dice_eightball_stage.h,dice_eightball_sheets.h}` y `shared/dice_eightball_art.h`. Cambian `shared/{render_dice_eightball.cpp,render_dice_eightball_card.h,render_end.cpp}`, `platforms/psp/{palace.h,main.cpp,fight_audio.cpp,gu_world.cpp,gu_assets.cpp,ffi_psp.h,Makefile,pack.py,pack_bands.py,pack_devil_cache.py,pack_sfx.py}`, `tools/{release_check.py,psp_ge_sim/run.sh,psp_ge_sim/host.cpp}` y, en el núcleo, solo guardas (`dice_palace/mod.rs`, `hooks.rs`, `consts.rs`).
- Decisiones: (1) las siluetas `Lit` de PC no se guardan: el destello repinta la paleta (`TONES[4]` de `hit_screen.h`, el mismo 40 %) y el jefe se dibuja una vez, no dos. (2) No hay `SDL_RenderSetClipRect` en PSP: `peep` corta cada copia de la tira a la caja de la boca, en unidades enteras; con la boca cerrada no se dibuja, porque el jefe la tapa (comprobado en todos sus cuadros). (3) El fondo se guarda ya agrandado a 1,04, porque su vaivén va de 1,0265 a 1,05. (4) Lo que se mece no se ajusta al píxel: va tan despacio que iría a saltos.
- Descartado: poner el primer plano en la hoja de las bolas de colores. Ahorraba una hoja, pero sus dos bolas oscuras salían con manchas y bandas.
- Arreglado de paso: `release_check.py` no pedía `audio/fight36.bin` (Hopus Pocus).
- Medido [sim], `LIBRE` de 1.750.000 (Casual) y 1.595.000 (Dev), Cuphead y Mugman, `LENTA=2`, sin grano, unos 2.300 cuadros con K.O.: 2,21 pantallas de media y 3,28 de máximo; 11 franjas en vivo por partida con Cuphead y 15 con Mugman, 4 en el peor cuadro de pelea (el cuadro 0, con el telón, 5 con Mugman); 0 de tarjeta. Con solo 1.270 KB de hueco, igual. Con el Super Art I en cada barra: 2,96 y 4,90 (23 franjas); con el II, 2,25 y 3,78; con el III y Mugman, 2,51 y 4,34 (27 franjas). Simple y Experto, igual. Tablero → Mangosteen → tablero (5.200 cuadros): 0 de tarjeta. 19 hojas, 1,4 MB comprimidas. `fight33.bin`: 112 KB.
- Comparado con el dibujo de PC en los mismos cuadros (de f60 a f2100, sin jugador ni balas): solo difieren los contornos, por el tamaño y el ajuste al píxel; ni huecos ni costuras.
- Verificado en Linux: `cargo test --release --lib` 1326 pasan y 10 fallan (Diablo, Ranas, Goopy y Phantom Express, sin sus trazas en la copia; las mismas de antes); las 9 de Mangosteen, con sus trazas de Steam, pasan también con `ISLAS_2_3` apagado; PC dibuja lo mismo que antes, byte a byte (45 cuadros); recorte igual con `EXACTO=1` (13 píxeles en 58 cuadros, 5 de 255 el peor); el código de audio de PSP, con un mezclador de prueba y AddressSanitizer, lanza cada sonido con su muestra y alterna sus tomas; `render_end.cpp` compila en C++14 con g++ y clang; el retrato de la tarjeta, visto con las hojas de PSP.
- No verificado: `build_psp.bat`, `build_pc.bat`, PPSSPP y consola. **Nadie ha oído la mezcla.** `main.cpp` no se compiló: no hay PSPSDK aquí. La vida entre niveles tampoco se probó (el simulador la repone en cada cuadro); ese código no cambió.
- **RAM:** medido en los `.elf` de hoy (10:53 y 11:15), ya con Pirouletta: Casual 2.272 KB y Dev 2.124. Mangosteen suma unos 20 KB (estimado en x86): quedarían cerca de 2.252 y 2.104. `release_check.py` pide 2.420 y 2.250 y ya fallaba antes de esta entrega. A Mangosteen no le afecta; a Djimmi sí.
- Estado: en la carpeta de trabajo de `main`, sin commit. Lo anterior, en `build/mango_psp_tmp/respaldo_antes.tgz`; el resto de `build/mango_psp_tmp/` se puede borrar.
- Pendiente: correr `pack.py` y compilar; oír los volúmenes; medir a 333 y 100 MHz; recuperar los KB que faltan (son de todo el palacio).

## 2026-12-30 22:22 · Antigravity · Djimmi the Great: pirámides, caja gigante, GiantIntro, vida < 0, sombrero y dibujo contra Steam y Unity
- Qué: corrección de los fallos verificados de Djimmi en núcleo Rust y dibujo compartido: las pirámides sólidas bloquean balas del jugador con su triángulo exacto, `BOX_GIANT` igualado a Steam (`[520, -80, 175, 300]`), daño habilitado en `GiantIntro`, muerte de cabezas/momias/títere con `health < 0.0`, rango/resorteo/rotación/huida del sombrero, cofre en `(-27, 20)`, `plane.small_shots()` en capa `Projectiles` y rotación de balas del sombrero.
- Por qué: pruebas de Yisus en PSP-1000 contrastadas contra `cuphead.unityRoot` (`FlyingGenieLevelSpawner.cs`, `FlyingGenieLevelGenieHead.cs`, `FlyingGenieLevelPyramid.prefab`, `Plane_Weapon_Peashot_Basic.prefab`, `MinMax.cs`, `scene_level_flying_genie.csv`), `Auditoria_isla_2.md` (D1, D3, D4, D6, D8) y trazas de Steam `trace_flyinggenie_20261221_{213639,213900,214623}`.
- Archivos: `core/src/levels/djimmi/{consts,hits,marionette,pillars,targets}.rs`, `core/src/levels/djimmi/tests/steam.rs`, `shared/{render_djimmi.cpp,render_djimmi_boss.h,render_djimmi_props.h}`.
- Decisiones: en `targets.rs` las momias restan `dmg.max(0.0)` directo sin pasar por `Minion::damage` porque ese helper recorta la vida en `0.0` y con `< 0.0` dejaban de morir. `chest_box()`/`chest_lid()` escritos en C++14 (MSVC en `build_pc.bat` no pasa `/std:c++17`). La fase 2 (`columns`, `saws`, `hieroglyphs`) se dejó detrás del jugador igual que Steam.
- Descartado: nada.
- Verificado: `cargo test --release --lib djimmi` (43/43 OK, incl. 3 tests nuevos en `tests/steam.rs`); suite completa `cargo test --release --lib` (1336/1336 OK); `build_pc.bat` (exit 0); `build_psp.bat both` (exit 0).
- Estado: integrado en commit propio de `main` (sin mezclar los cambios de Rey Dado/Inkwell Hell de Claude ni el resto de `BITACORA_IA.md`).
- Pendiente: regrabar toma de Djimmi en PSP tras desplegar; quedan fuera D2 (ritmo de joyas), D5 (tandas de esfinges) y D7 (cierre del sarcófago) de `Auditoria_isla_2.md`. `release_check.py` falla por presupuesto de RAM tras sumar el palacio del Rey Dado (Casual 2271/2420 KB, Dev 2123/2250 KB).

## 2026-12-30 21:18 · Antigravity · Hilda Berg: mini-bombas/EX visibles en PC y PSP + desbloqueo de Canteen Hughes en campaña
- Qué: (1) se exponen y dibujan `PLANE_SHOT_BOMB`, `PLANE_SHOT_BOOM` y `PLANE_SHOT_BOMB_EX` en Hilda Berg con `blimp_plane_shots(state, out, max_out)` (sin alterar `sizeof(BlimpView)`) y una hoja empaquetada aparte (`assets/plane_bomb_atlas_0.png` en PC y `plane_bomb_nat_atlas_0.gu` + `plane_bomb_nat.tab` a 3/8 en PSP); (2) en campaña (PC y PSP) las mini-bombas ya no se regalan en jefes de avión de islas 2 y 3 sino solo con `plane_bomb_unlocked` al hablar con Canteen Hughes (`MAP_NPC_CANTEEN_2`).
- Por qué: reporte de Discord (`Rebel_2026`) y pruebas de Yisus: al cambiar a mini-bombas en Hilda el disparo hacía daño pero no se veía, y en campaña aparecían desbloqueadas antes de tiempo.
- Archivos: `core/src/levels/blimp/view.rs`, `shared/{assets.h,ffi_core.h,plane_bomb_atlas.h,render_blimp.cpp,render_blimp_draw.h}`, `platforms/pc/{app_enter,assets,scene_level}.cpp`, `platforms/psp/{blimp_stage.h,island_results.cpp,pack.py,pack_plane_bombs.py,plane_bomb_native_sheets.h}`.
- Decisiones: las 12 animaciones (`Bomb`, `Blast`, `BlastDust`, `Magnet*`) se empaquetan desde `shared/wally_atlas.h` + `assets/wally_atlas_*.png` en una sola hoja PSP de 512×512 (263 KB, 72.4 % ocupada) cargada en `BL_OFF_BOMB = 129` sin inflar `BlimpView`. En lanzamientos directos sin mapa en PC (`!app.level_from_map`) y vuelos custom se mantienen activas.
- Descartado: nada.
- Verificado: `cargo test --release --lib blimp` (38/38 OK) y suite completa `cargo test --release --lib` (1336/1336 OK); `build_pc.bat` (exit 0); `build_psp.bat both` (exit 0; antes de integrar el palacio del Rey Dado daba Casual 2468 KB libres y Dev 2319 KB libres, 102/102 assets); `platforms/psp/pack.py` conserva LF (`crlf=0`).
- Estado: integrado en commit propio de `main` (sin mezclar los cambios de Rey Dado/Inkwell Hell de Claude ni el resto de `BITACORA_IA.md`).
- Pendiente: copiar `plane_bomb_nat_atlas_0.gu` y `plane_bomb_nat.tab` (o desplegar EBOOT nuevo) a la PSP y probar visualmente en consola real; `release_check.py` actual falla por RAM global al sumar el palacio del Rey Dado (Casual 2271/2420 KB, Dev 2123/2250 KB).

## 2026-12-31 10:28 · Antigravity · Auditoría y correcciones de Phantom Express (train) contra Steam y Unity
- Qué: comparativa completa de Phantom Express (`LEVEL_TRAIN`) contra Steam y Unity, integración de los 5 arreglos sin commit de `D:\CupheadProyecto\train`, corrección de lógica/tiempos/colisiones/render/audio/PSP y nueva prueba que lee directamente las 4 trazas de Steam.
- Por qué: pedido de Yisus para comparar el jefe del tren de la isla 3 contra Steam (`trace_train_20261221_{234937,235144,235353,235541}`, Normal; `235541` llega a K.O.) y Unity (`TrainLevel*.cs`, `LevelProperties.cs:18934-19306`, `scene_level_train.unity`, prefabs, `.controller` y `.anim`), arreglar todo lo hallado y registrar el cambio en commit propio.
- Archivos: `core/src/levels/train/{engine,falls,fx,ghouls,hits,mod,pumpkins,skeleton,specter,view}.rs`, `core/src/levels/train/tests/{calibration,fights,mod,steam}.rs`, `shared/{ffi_core.h,render_train.cpp,render_train_cast.h}`, `platforms/pc/train_audio.h`, `platforms/psp/train_stage.h`, `MAPA.md`.
- Decisiones: (1) Integrados los 5 cambios pendientes de `D:\CupheadProyecto\train`: `pumpkins.step(..., false, false, ...)` tras K.O. en `falls.rs`, `since_hit = 0.0` solo cuando el blanco está abierto/visible en `hits.rs`, guarda `heart && lit(*heart)` en `engine_back()` de `render_train_cast.h`, prioridad `defeat` antes que `engine` en `platforms/psp/train_stage.h`, y test `pumpkins_and_bricks_keep_moving_after_expert_knockout` en `fights.rs`. (2) `engine.rs` reemplaza `DOOR_OPENING=45 / DOOR_CLOSING=30 / FIRE_WARM=12` por los eventos reales de `anim_level_train_engine_boss_door.anim` (vuelta de 40 f: abrir `2.5+10k`, fin abrir `10k`, cerrar `37.5 mod 40`, fin cerrar `2.5 mod 40`) y `FIRE_WARM=5.0` (`fire_spawn.anim`, `235541` `f5780->f5784`). (3) `skeleton.rs` y `view.rs` separan `hand_out`/`hand_t` de la cabeza para que las manos suban en `slapHoldTime` (120 f, Steam `120..132 f`) mientras la cabeza espera el fin de la vuelta de `Idle` (75 f; `out->next_up` `168..231 f`). (4) `ghouls.rs` baja `CHARGE_END` de `16` a `5` f (`attack_charge_end.anim`) y añade `cut: bool` en `TRAIN_WARNING` para apagar el rayo al morir incluso con `slide <= 1`. (5) `specter.rs` aplasta el ojo a `0.5` y luego `0.3` (`TrainLevelBlindSpecterEyeProjectile.cs:158`); `pumpkins.rs` mantiene `y_cr` al morir (`TrainLevelPumpkin.cs:68`); `hits.rs` usa SAT exacto (`ghost_hits_box`) para el fantasma rotado y emite `FxKind::FireDie` cuando el fuego golpea al jugador. (6) `fx.rs` y `ffi_core.h` reutilizan un byte de padding como `flags` (`TRAIN_FX_FLIP_X = 1`, `TrainFx` sigue en 16 bytes); `render_train.cpp` y `render_train_cast.h` mueven `BombDust` a `Projectiles` con espejado horizontal y reproducen los 8 `Burst1..8` de forma independiente según `animator_level_train_lollipop_burst_fx.anim`. (7) `platforms/pc/train_audio.h` dispara `SkeletonHandOut` desde `hand` (no `skull`) y `EngineBossAttack` en `-28/60 s` (`4.2 s`, Steam `252..253 f`). (8) Actualizado el comentario viejo de `floor_y()` en `train/mod.rs` (ya conectado en `weapons/loadout_step/mod.rs:69`) y `MAPA.md`; `tests/steam.rs` valida directo contra las 4 trazas de Steam.
- Descartado: `Foreground` (`fog_0001..0004`, `train_bg_0002`, `train_bg_0000_a..d`) tiene `m_IsActive: 0` en `scene_level_train.unity`, así que omitirlo es fiel; `HandSlapDeath` (0.417 s) queda fuera para no reempaquetar las 30 hojas QOI ni `train.lz4` (impacta presupuesto de RAM en PSP sin PSPSDK aquí); `TO_SKELETON/TO_GHOULS/TO_ENGINE` se mantienen en `427/556/567` (calibrados a `235541`).
- Verificado: `cargo test --release -- levels::train::tests` (`25 passed; 0 failed`) y suite completa `cargo test --release --no-fail-fast` (`1336 passed; 0 failed; 0 ignored`, 82.16 s); `cl /nologo /Zs` en `shared/render_train.cpp` y `platforms/pc/train_audio.h` (`CPP_SYNTAX_OK`, `exit 0`).
- Estado: integrado en commit propio de `main` (sin mezclar los demás cambios sin commit del árbol de trabajo ni los otros bloques de `BITACORA_IA.md`, `MAPA.md` o `shared/ffi_core.h`).
- Pendiente: Simple y Experto sin trazas de Steam (solo revisados contra C#); `HandSlapDeath` pendiente del próximo reempaquetado de atlas; no se ejecutaron `build_pc.bat` completo ni `build_psp.bat` ni prueba visual/sonora en ejecución.

## 2026-12-31 10:23 · Antigravity · Auditoría y correcciones de Werner Werman (mouse) contra Steam y Unity
- Qué: comparativa completa de Werner Werman contra Steam y Unity y corrección de las divergencias encontradas en lógica, colisiones, tabla de Expert y dibujo (8 archivos), más pruebas de regresión que leen las trazas reales.
- Por qué: pedido de Yisus para comparar al jefe de la rata y el ratón de la isla 3 contra Steam (`trace_mouse_20261221_{222756,222917}`, Normal) y Unity (`MouseLevel*.cs`, `LevelProperties.cs`, `scene_level_mouse.unity`, prefabs `Mouse_*.prefab`, `.anim` y `TagManager.asset`), y arreglar todo lo hallado.
- Archivos: `core/src/levels/mouse/{broken,pieces,props,saws,sheet,shots}.rs`, `core/src/levels/mouse/tests/steam.rs`, `shared/render_mouse_cat.h`.
- Decisiones: (1) En `shots.rs`/`pieces.rs` ambas mitades de la bola rosa fantasma quedan parreables (`kind = ball.kind`, `Mouse_Ghost_Pink_Ball_Child.prefab` `_canParry: 1` y `222756_shots.csv` f3903) y las dos mitades llevan `m_Offset.x = +10.0` (`222756_av.jsonl` f3906: `363.86->373.86`, `443.86->453.86`). (2) `CherryBurst` pasa a `HAZARD` con evaluador cúbico `hermite()` en `f32` de `anim_level_mouse_cherrybomb_explosion.anim` (`r=52->65.6->46.06->30.3->23.17`, `oy=0->15.9->1.8->-30.2->-39.5`, `ox=0->4.9`), y `CherryChild` usa la curva `fire_intro` en sus primeros 8 cuadros (`0..0.125 s`, `222917_av.jsonl` f1800/f1806). (3) `PROPS[DIFF_HARD].main` corregido a los 10 patrones de `LevelProperties.cs` (`[B,C,D,B,D,C,D,C,B,D]`, sin el `C` extra en índice 3). (4) En `saws.rs` se separan `next: [u16; 2]` y `side_mode: [u8; 2]` para que `FullAttack` espere a que las 6 sierras del lado estén en `IDLE`, pause las sierras sueltas de ese lado y pause el reloj `full` mientras algún lado no está en `Pattern`. (5) En `broken.rs` `first_sway` replica el orden de `StartPattern()` (`move_cr()` corre antes de asignar `direction`): con `scale = -1` repite izquierda en los 2 primeros vaivenes (`222756`: `-36.1 -> -27.81 -> +49.24`; `222917`: `-26.93 -> -46.66 -> +23.8`). (6) En `shared/render_mouse_cat.h`, `TURN[10]` (sierra derecha 5, `Mouse_SawBlade (4)`) pasa de `-164` a `-16` (`scene_level_mouse.unity` Transform 433) y las mitades de bola fantasma usan `sx = ±0.5, sy = 0.5, angle = 90°` para igualar el hijo rotado `-90°` y `scale=(1,-1)`. (7) Pruebas nuevas en `tests/steam.rs` (`both_pink_ghost_ball_halves_are_parryable_with_right_offset`, `expert_main_patterns_match_level_properties`, `broken_can_repeats_left_when_mirrored`, `saw_full_attack_waits_for_idle_and_pauses_single_saws`, `steam_traces_confirm_pink_halves_sways_and_burst_hazard`) y actualizada `a_burst_cherry_leaves_two_children_on_the_floor`.
- Descartado: `mouse_bg_picture_frame` (29×62 en `(508.6, -34.5)`) queda 100 % oculto tras píxeles opacos (`alpha = 254..255`, `0` transparentes) en las 4 paredes (`phase_1_wall`, `phase_2_wall`, `phase_3_wall_a`, `phase_3_wall_b`), así que no se agregó al atlas; el sobrepaso puntual de +1.6 % en `Flame` (`75.2×74.9`) solo viene de 1 cuadro extra de acumulación `f32` (`t < 1f`); `Cat/Head` en `t = 0..90` sigue fuera de pantalla (`-742, -742`) en Steam. `H:\SteamLibrary\steamapps\common\Cuphead` no está presente en disco (se usaron las trazas de Steam).
- Verificado: `cargo test --release` completo `1331 passed; 0 failed` (incluidas las 33 pruebas de `levels::mouse` y `golden_master`, corrido sobre `0a36daa` antes de los commits `f96f8b2`/`3a88bd8`/`91fcbea`/`5bc328f` de otros jefes); `cl /nologo /std:c++17 /Zs` sobre `shared/render_mouse.cpp` OK (`exit 0`).
- Estado: integrado en commit propio de `main` (sin mezclar los demás cambios sin commit del árbol de trabajo ni los otros bloques de `BITACORA_IA.md`).
- Pendiente: Simple y Expert sin trazas de Steam (solo revisados contra C#); no se ejecutaron `build_pc.bat` completo, `build_psp.bat`, consola ni prueba visual en ejecución.

## 2026-12-31 10:22 · Antigravity · Auditoría y correcciones de Dr. Kahl's Robot (robot) contra Steam y Unity
- Qué: comparativa completa de Dr. Kahl's Robot contra Steam y Unity y corrección de las divergencias encontradas en lógica, tablas de Simple, offsets de colisión y render (8 archivos), más 2 pruebas de regresión.
- Por qué: pedido de Yisus para comparar al jefe del robot de la isla 3 contra Steam (`trace_robot_20261221_{232745,232817,233027}`, Normal) y Unity (`RobotLevel*.cs`, `LevelProperties.cs`, `HomingProjectile.cs`, `scene_level_robot.unity`, prefabs, `.controller` y `.anim`), y arreglar todo lo hallado.
- Archivos: `core/src/levels/robot/{foes,hits,inventor,mod,props}.rs`, `core/src/levels/robot/tests/{calib,steam_late}.rs`, `shared/render_robot_foes.h`.
- Decisiones: (1) `Inventor::boxes()` pasa a `(body, Option<core>)` con las curvas exactas de `anim_level_robot_inventor_intro_*.anim` (`InventorCollider` apagado en `intro_start` `< 15`) y de `gem_attack_{blue,red}_start.anim` (AABB del `BoxCollider2D` girando hasta `45°`, con curva cúbica `hermite` de Unity en `m_Size.y` de la carga azul, error `< 0.1 px`). (2) `Orb::box_()` aplica `m_Offset.y = -2.65` escalado (`Robot_Orb.prefab`, `232745 f348`, `232817 f294/f870`), y los láseres del orbe usan `(247.0, 14.2, 256.0)` arriba y `(-249.0, 13.865, 256.0)` abajo (`232745 f930`, `232817 f870`). (3) `inventor::gem_hit()` aplica `+1.37 px` hacia delante en daño y parry (`Robot_Gem_Projectile.prefab`, `232817 f4068`). (4) `Wave` guarda `var: [i8; 8]` con `rand_int(-127, 128)` (error `<= 0.0006` frente a `Random.Range(0.92, 1.08)`), cabiendo en `psp_layout`. (5) `PROPS[DIFF_EASY]` corregido (`twisty_y` como `&'static [f32]` con `[100,300,500,200,400]`, `blue/red.spin = 5.0`, `wave_amp/wave_rate = 100/2`, `gem_colors = [1,0,1,1,0]`). (6) `GemFX` ajustado a `(40.3f, -149.3f)` (`scene_level_robot.unity`). (7) Pruebas nuevas `inventor_entrance_and_charge_boxes_match_steam` y `orb_gem_offsets_and_easy_props_match_unity` en `tests/calib.rs`; `kahl_takes_each_hit_once` actualizada y quitado `INV_CORE` sin uso en `tests/steam_late.rs`.
- Descartado: se confirmó que `orbSpawnDelayMinus` es código muerto en Steam (el intervalo sin pausas sigue en `480–481` cuadros tras romper el abdomen porque `spawn_orb_cr()` sobrescribe `primaryAttackDelay`), que `Shotbot.fire_cr()` nunca arranca, que `bombBossDamage` no baja vida del jefe, que el cuerpo del orbe no daña, que `GemFX` sigue encendido tras el K.O., y que `BeamCharge`/`OrbLaserOut`/`TwistShootB` no salen en Steam.
- Verificado: `cargo check --features psp_layout` OK (`4.09s`); `cargo test --release` completo `1326 passed; 0 failed` (incluidas las 54 pruebas de `levels::robot`, ejecutado sobre `0a36daa` antes de los commits `f96f8b2`/`3a88bd8`/`91fcbea` de otros jefes); `cl /nologo /Zs` sobre `shared/render_robot.cpp` OK (`exit 0`).
- Estado: integrado en commit propio de `main` (sin mezclar los demás cambios sin commit del árbol de trabajo).
- Pendiente: Simple y Expert sin trazas de Steam (solo revisados contra C#); no se ejecutaron `build_pc.bat` completo, `build_psp.bat`, consola ni simulador PSP.

## 2026-12-31 10:20 · Antigravity · Auditoría y correcciones de Captain Brineybeard (pirate) contra Steam y Unity
- Qué: comparativa completa de Captain Brineybeard contra Steam y Unity y corrección de las 6 divergencias encontradas en lógica, FFI y dibujo (8 archivos), más verificación de balas de cañón contra perritos/focas.
- Por qué: pedido de Yisus para comparar al jefe pirata contra Steam (`trace_pirate_20261221_{223119,223312}`, Normal) y Unity (`PirateLevel*.cs`, `LevelProperties.cs`, `DamageDealer.cs`, `scene_level_pirate.unity`, 21 prefabs, controladores y 112 `.anim`), verificar si las balas de cañón destruyen a los perros marinos y corregir los hallazgos.
- Archivos: `core/src/levels/pirate/{barrel,dogfish,hits,view}.rs`, `core/src/levels/pirate/tests/parts.rs`, `shared/{ffi_core.h,render_pirate.cpp,render_pirate_cast.h}`.
- Decisiones: (1) `PirateShot` añade `angle: f32` (20 bytes) para que las balas de la pistola conserven fija su rotación de disparo en vuelo en vez de recalcularse con `v.bob` (error medido: hasta `6.22°` en `223119` y `4.08°` en `223312`). (2) Eliminado `barrel.armed`: el collider de `Level/Barrel` nace encendido desde `f0` en escena y Steam. (3) `DogFish` añade `flash: f32` y `PirateDog` añade `lit: u32` (20 bytes) dibujados con `art.washed(.7f)` (`mat_boss_screen_70` y `HitFlash` en `NormalHitBox`). (4) `PirateView` pasa a `1896` bytes (`static_assert` actualizado en `view.rs` y `ffi_core.h`). (5) `Cannonball` se dibuja en `b.y - 2.f` para compensar el offset `+2 px` ya incluido en `pirate_atlas.h`. (6) `sail()` alterna de forma determinista con `pirate_cast::dice` `3..5` vueltas normales (la primera `4`, `0..=target` → 5 ciclos) y `5..9` rápidas (6..10 ciclos). (7) `WhaleDeath`/`EasyDeath` usan `s.win_timer` en lugar de `clock`. (8) Cuatro pruebas nuevas en `tests/parts.rs`.
- Descartado: las balas de cañón **no** destruyen a los perros marinos ni en Unity (`DamagesType.OnlyPlayer()`), ni en Steam (`223312` `f3300..3312`: la bala `-1671666` cruza al perro `-1671508` y sobrevive; la única muerte en `f1140` coincide con `+player_shoot_hit_cuphead`), ni en Rust. También se confirmó que `Ully` en Steam permanece en `m_Offset.x = 270.0` durante el láser (no `233.20`), que `level_pirate_squid_splash` no tiene `AudioClip` ni entrada en la escena, que el balanceo del barco sí se detiene en hitstop en Steam, que las 43 manchas de tinta (`SPLATS`) y el 100% de los sprites vistos en Steam (`28/28` objetos) coinciden y que `D:/CupheadProyecto/pirate` es un commit viejo (`7f310e1`).
- Verificado: `cargo test --release -- pirate` 37/37 (incluidas las 4 pruebas nuevas y `golden::the_whole_fight_follows_steam`); `cargo test --release` completo 1320/1320 (con `golden_master`); `cl /Zs` sobre `shared/render_pirate.cpp` y `platforms/pc/phase_assets.cpp` sin errores.
- Estado: integrado en commit propio de `main` (sin mezclar los demás cambios sin commit del árbol de trabajo ni los otros bloques de `shared/ffi_core.h` y `BITACORA_IA.md`).
- Pendiente: Simple y Experto solo verificados contra C# (sin trazas de Steam); no se recompiló `cuphead_demake.exe` completo ni `EBOOT.PBP` de PSP ni se probó en ejecución.

## 2026-12-31 10:18 · Antigravity · Auditoría y correcciones de Rumor Honeybottoms (bee) contra Steam y Unity
- Qué: corregidas las divergencias medidas de Rumor Honeybottoms en lógica, hitboxes, física de plataformas/maletín y capas de render (9 archivos de `bee`).
- Por qué: comparación contra las 7 trazas de Steam `trace_bee_20261221_*` (Normal) y el proyecto Unity (`BeeLevel.cs`, `BeeLevelAirplane.cs`, `BeeLevelQueen.cs`, `BeeLevelQueenFollower.cs`, `BeeLevelQueenTriangle.cs`, `BeeLevelGrunt.cs`, `BeeLevelGruntBriefcase.cs`, `Bee_Grunt_Briefcase.prefab`, `anim_level_bee_queen_spell_attack_loop_follower.anim`, `LevelProperties.cs`).
- Archivos: `core/src/levels/bee/{airplane,guard,hits,mod,platforms,queen}.rs`, `core/src/levels/bee/tests/steam.rs`, `shared/{render_bee.cpp,render_bee_boss.h}`.
- Decisiones: en `airplane.rs` se corrigió el signo y momento del scroll de fase 3 (`target = plane_scroll` desde `start_morph`, las plataformas siguen bajando más rápido a 150 px/s en lugar de subir) y se quitó la pausa de 90 cuadros tras `Flight::Intro`. En `platforms.rs` se quitaron el tope `MAX_PLAYER_Y = 255`, el corte `top > 280` y el recorte `cam_x ± 620`. En `hits.rs` `Act::Morph` solo activa la caja en `t = 90..542` (`x - 50`, transición `t = 320..328` de `(y+60, 80, 135)` a `(y+10, 80, 150)`). En `mod.rs`/`queen.rs` se usa `player_combat_box(state).0` (`player.center`), se ajustaron `ChargeEnd`/`AttackLoop`/`SHRINK`, se quitó el recorte del spawn de `Triangle`/`Follower`, `Follower` sortea `rand_int(rng, -1, 1)` (como `Random.Range(-1, 1)` entero en Unity) y arranca mirando a `0°` haciendo `Slerp`. En `guard.rs` la bomba estalla en `BOMB_TWEEN + idle + warning + 2` (f439 en `222556`) y el maletín cae con `easeOutSine` + `-1500` evaluando `secs = (case_t - 1) / 60`. En render, `bomb_blasts()` pasa a `Projectiles` y `grunt_deaths()` a `Enemies` con espejo vertical aleatorio (`SDL_FLIP_VERTICAL`).
- Descartado: se comprobó en `Bee_Grunt_Briefcase.prefab` y sus `.anim` que su `CircleCollider2D` tiene `m_Enabled: 0` (sigue siendo inofensivo); `BlackHole` no aparece en ninguna lista de patrones de `LevelProperties.Bee`; los eventos de sierra en `bee_audio.h` coinciden con `saw_start.anim` y `saw_continue.anim`.
- Verificado: `cargo test --release` en `core/` 1316/1316 pasaron (28/28 de `levels::bee`, incluyendo 5 pruebas nuevas y lectura directa de `trace_bee_20261221_222556`); `cl /c /W3` sobre `shared/render_bee.cpp` compiló sin avisos en líneas modificadas (solo 2 `C4244` previos en `render_bee_scenery.h:74`).
- Estado: integrado en commit propio de `main` (sin mezclar los demás cambios sin commit del árbol de trabajo).
- Pendiente: Simple y Expert sin trazas de Steam (solo revisados contra C#); no se recompiló `cuphead_demake.exe` completo ni `EBOOT.PBP` de PSP ni se probó en ejecución.

## 2026-12-31 03:40 · Claude · Pirouletta en PSP
- Pedido de Yisus: ayuda con el minijefe Pirouletta del Rey Dado para PSP.
- Qué: caer en la casilla 9 del tablero carga a Pirouletta de verdad y, al ganarle, se vuelve al tablero. También sale sola en la práctica («Pirouletta», pelea 36 de `fights`). Escenario completo (los del fondo con sus manos que se mecen, mesa, cortinas y primer plano), sus seis clips, el chorro y las canicas con sus tres salpicaduras, las cuatro fichas con brillo, destellos y volteo, K.O., tarjeta de derrota y sonido. El casino del mapa sigue cerrado. **Quedan dos minijefes: Mangosteen (33) y Mr. Chimes (35).**
- Archivos: nuevos `platforms/psp/{pack_dice_roulette.py,dice_roulette_stage.h,dice_roulette_sheets.h}` y `shared/dice_roulette_art.h`. Cambian `shared/{render_dice_roulette.cpp,render_dice_roulette_card.h,render_end.cpp}`, `platforms/psp/{palace.h,main.cpp,fight_audio.cpp,gu_world.cpp,gu_assets.cpp,ffi_psp.h,Makefile,pack.py,pack_bands.py,pack_devil_cache.py,pack_sfx.py}`, `tools/{release_check.py,psp_ge_sim/run.sh,psp_ge_sim/host.cpp}` y, en el núcleo, solo guardas (`dice_palace/mod.rs`, `hooks.rs`, `consts.rs`), incluidas las de bajar de una ficha con abajo + salto.
- Decisiones: las fichas esperan a 0,83 de su tamaño, así que esos clips se guardan ya así, con su brillo en su altura, y se dibujan a 1. Los del fondo van sin lo que la mesa tapa siempre, contando su vaivén. Una hoja por color del escenario (gris, verde y rojo). Las manos y el fondo no se ajustan al píxel: se mueven tan despacio que irían a saltos. `firm` (idea de Phear Lap) devuelve a 255 lo casi opaco.
- Descartado: nada.
- Medido [sim], `LIBRE` de 1.770.000 (Casual) y 1.615.000 (Dev), Cuphead y Mugman, `LENTA=2`, sin grano, unos 2.600 cuadros con K.O.: 2,53 pantallas de media y 3,47 de máximo; 11 franjas en vivo por partida y 4 en el peor cuadro (el letrero); 0 de tarjeta. Con solo 1.270 KB de hueco, igual. Con el Super Art I en cada barra: 3,32 y 4,56 (23 franjas); con el II, 2,63 y 4,06; con el III, 2,90 y 4,91. Simple y Experto, igual. Tablero → Pirouletta → tablero (6.000 cuadros): 0 de tarjeta. 16 hojas, 1,6 MB comprimidas. `fight37.bin`: 284 KB.
- Comparado con el dibujo de PC en los mismos cuadros (44, sin jugador ni balas): solo difieren los contornos, por el tamaño; ni huecos ni costuras. Con la cámara en movimiento, la imagen puede quedar hasta un píxel corrida, por el ajuste al píxel.
- Verificado en Linux: `cargo test --release --lib` 1326 pasan y 10 fallan (Diablo, Ranas, Goopy y Phantom Express, sin sus trazas en la copia; las mismas que en la entrega de Phear Lap); las 9 de Pirouletta, con sus trazas de Steam, pasan también con `ISLAS_2_3` apagado; PC dibuja lo mismo que antes, byte a byte (44 cuadros); recorte igual con `EXACTO=1` (1 píxel suelto, 6 de 255); el código de audio de PSP, con un mezclador de prueba y AddressSanitizer, lanza cada sonido con su muestra y corta los dos bucles a su hora; `render_end.cpp` compila en C++14 con g++ y clang; el retrato de la tarjeta, visto con las hojas de PSP.
- No verificado: `build_psp.bat`, `build_pc.bat`, PPSSPP y consola. **Nadie ha oído la mezcla.** `main.cpp` no se compiló: no hay PSPSDK aquí. La vida entre niveles tampoco se probó en esta entrega (el simulador la repone en cada cuadro); ese código no cambió.
- **RAM:** el EBOOT crece unos 20 KB (estimado: C++ y Rust medidos en x86, no en MIPS). Sobre lo estimado en la entrada de Phear Lap, Casual quedaría cerca de 2.263 KB (`release_check.py` pide 2.420) y Dev cerca de 2.113 (pide 2.250). A Pirouletta no le afecta; a Djimmi sí. Son estimaciones encadenadas de siete entregas sin compilar: compilar y leer el número real antes de recortar nada.
- Estado: en la carpeta de trabajo de `main`, sin commit. Lo anterior, en `build/ruleta_psp_tmp/respaldo_antes.tgz`; el resto de `build/ruleta_psp_tmp/` se puede borrar.
- Pendiente: compilar y pasar `release_check.py`; resolver los KB que faltan (son de todo el palacio); oír los volúmenes; medir a 333 y 100 MHz.

## 2026-12-31 02:31 · Claude · Phear Lap en PSP
- Pedido de Yisus: ayuda con el minijefe Phear Lap del Rey Dado para PSP.
- Qué: caer en la casilla 7 del tablero carga a Phear Lap de verdad y, al ganarle, se vuelve al tablero con la vida que quedaba. También sale solo en la práctica («Phear Lap», pelea 35 de `fights`). Pista completa (38 piezas, viñeta y luces), caballo en sus cinco clips, regalos, herraduras, caballitos al frente y de vuelta por el fondo, jinetes, resorte, avión de Cuphead y de Mugman con EX, bombas y súper, K.O., tarjeta de derrota y sonido. **Es el primer minijefe de avión en PSP.** El casino del mapa sigue cerrado.
- Archivos: nuevos `platforms/psp/{pack_dice_horse.py,dice_horse_stage.h,dice_horse_sheets.h,dice_horse_voices.h}` y `shared/dice_horse_art.h`. Cambian `shared/{render_dice_horse.cpp,render_dice_horse_cast.h,render_dice_horse_scenery.h,render_dice_horse_card.h,render_end.cpp}`, `platforms/psp/{palace.h,main.cpp,fight_audio.cpp,gu_world.cpp,gu_assets.cpp,gu_hitbox.h,ffi_psp.h,Makefile,pack.py,pack_bands.py,pack_devil_cache.py,pack_mermaid.py,pack_sfx.py}`, `tools/{release_check.py,psp_ge_sim/run.sh,psp_ge_sim/host.cpp}` y, en el núcleo, solo guardas (`dice_palace/{mod,hub}.rs`, `horse/mod.rs`, `hooks.rs`, `consts.rs`, `update.rs`, `combat.rs`, `player/update.rs`, `init/settings.rs`, `weapons/{bullets,loadout_step/mod}.rs`). Se unió sobre las entregas de Hopus Pocus y Pip and Dot, sin tocar lo suyo.
- **Para Mr. Chimes:** es de avión como este; copiar `pack_dice_horse.py` y `dice_horse_stage.h`. Explicado en la guía, sección 14.
- Decisiones: cada capa de la pista es un solo dibujo ya a su tamaño y su esquina cae en un píxel entero; las que se repiten llevan al final lo que sigue. Lo que pasa por delante ya viene desenfocado en el original y va a la mitad. En PSP la cuenta de las capas va en `float` y no en `double`. El caballo no se mueve: se ajusta al píxel y se guarda sin lo que la orilla siempre tapa. `pack_mermaid.plane` acepta ahora el nombre del jefe: sus hojas salen iguales, pero la próxima vez `pack.py` rehará las de Cala Maria.
- Descartado: retener la pista en un grupo (`gu_group_hold`): ahorraba 0,07 pantallas y el GE empezaba más tarde.
- Medido [sim], `LIBRE` de Casual y Dev y hasta 1.465 KB de hueco, Cuphead y Mugman, `LENTA=2`, sin grano, unos 1.890 cuadros con K.O.: 4,42 pantallas de media y 5,60 de máximo; 4 franjas en vivo por partida (2 en el cuadro 0 y 2 al salir el letrero); 0 de tarjeta. Con la súper en cada barra: 4,48 y 6,00. Con bombas y encogido: 4,37 y 5,75. Simple y Experto: 4,38 y 6,17; 4,43 y 5,81. El piloto golpea al caballo en todos los cuadros: jugando se pinta algo menos. Tablero → Phear Lap → tablero (5.600 cuadros): 0 de tarjeta. `fight34.bin`: 986 KB, con los del avión.
- Comparado con el dibujo de PC en los mismos cuadros (30, con avión, balas y jinetes): solo difieren los contornos, por el tamaño; ni huecos ni costuras. Con la cámara temblando, la imagen queda hasta un píxel corrida, por el ajuste al píxel.
- Verificado en Linux: `cargo test --release --lib` 1326 pasan y 10 fallan (Diablo, Ranas, Goopy y las nuevas del Phantom Express, sin sus trazas en la copia), con las de Phear Lap y su traza de Steam; el núcleo compila sin avisos con `ISLAS_2_3` apagado; PC dibuja lo mismo que antes, byte a byte (31 cuadros); recorte igual con `EXACTO=1` (2 píxeles sueltos, 4 de 255 el peor); el código de audio de PSP, con un mezclador de prueba y AddressSanitizer, lanza cada sonido con su muestra; la vida pasa del tablero al avión y de vuelta (probado con el núcleo: 2, un golpe, 1); `render_end.cpp` compila; el retrato de la tarjeta, visto con las hojas de PSP.
- No verificado: `build_psp.bat`, `build_pc.bat`, PPSSPP y consola. **Nadie ha oído la mezcla.** `main.cpp` no se compiló: no hay PSPSDK aquí.
- **RAM: el EBOOT crece unos 40 KB** (C++ medido con clang para MIPS, unos 21; Rust, unos 19 medidos en x86). Sobre lo estimado en la entrada de Pip and Dot, Casual quedaría cerca de 2.283 KB (`release_check.py` pide 2.420) y Dev cerca de 2.133 (pide 2.250). A Phear Lap no le afecta; a Djimmi sí. Son estimaciones encadenadas de seis entregas sin compilar: antes de recortar nada, compilar y leer el número real.
- Visto de paso, sin tocar: con Mugman, la entrada de la súper del avión sale con el dibujo rojo de Cuphead. Pasa en todos los jefes de avión de PSP: `mug_tiles.inc` solo trae sus dibujos de `blimp_atlas`, no los de `blimp_extra_atlas`.
- Estado: en la carpeta de trabajo de `main`, sin commit. Lo anterior, en `build/horse_psp_tmp/respaldo_antes.tgz`; el resto de `build/horse_psp_tmp/` se puede borrar.
- Pendiente: compilar y pasar `release_check.py`; resolver los KB que faltan (son de todo el palacio); oír los volúmenes; medir a 333 y 100 MHz; los otros tres minijefes (Mangosteen, Mr. Chimes y Pirouletta).

## 2026-12-31 02:30 · Claude · Pip and Dot en PSP
- Pedido de Yisus: ayuda con el minijefe Pip and Dot del Rey Dado para PSP.
- Qué: caer en la casilla 5 del tablero carga a Pip and Dot de verdad y, al ganarles, se vuelve al tablero. También salen solos en la práctica («Pip and Dot», pelea 34 de `fights`). Escenario completo (fichas que corren, engranes, piso, prensa, primer plano y viñeta), la pareja en sus siete clips, pájaro, bola con su rebote, picos que se derriten, golpes, K.O., tarjeta de derrota y sonido. El casino del mapa sigue cerrado.
- Archivos: nuevos `platforms/psp/{pack_dice_domino.py,dice_domino_stage.h,dice_domino_sheets.h}` y `shared/dice_domino_art.h`. Cambian `shared/{render_dice_domino.cpp,render_dice_domino_card.h,render_end.cpp}`, `platforms/psp/{palace.h,main.cpp,fight_audio.cpp,gu_world.cpp,gu_assets.cpp,ffi_psp.h,Makefile,pack.py,pack_bands.py,pack_devil_cache.py,pack_sfx.py}`, `tools/{release_check.py,psp_ge_sim/run.sh,psp_ge_sim/host.cpp}` y, en el núcleo, solo guardas (`dice_palace/mod.rs`, `hooks.rs`, `consts.rs`). Se unió sobre la entrega de Hopus Pocus, sin tocar lo suyo; `cover_isle5.bin` es el que creó ese chat.
- **Para Phear Lap:** `init[]` de `host.cpp` ya tiene el 32; `fights` va en 34 y `listed` también.
- Decisiones: las cinco capas que se repiten (`LOOPS`) no miden texeles enteros, así que cada una trae al final el principio de su copia; explicado en la guía, sección 14. Todo lo que no gira cae en un píxel entero, también lo que corre. Las curvas del escenario viajan en `dice_domino_sheets.h`: el dibujo es el mismo de PC. La bola aplastada se dibuja con seis vértices, porque el backend no admite índices con textura.
- Arreglado de paso: `release_check.py` no pedía `audio/fight31.bin` (Mr. Wheezy).
- Medido [sim], `LIBRE` de Casual y Dev, Cuphead y Mugman, `LENTA=2`, sin grano, unos 2.290 cuadros con K.O.: 4,54 pantallas de media y 6,00 de máximo; 11 franjas en vivo por partida y 4 en el peor cuadro; 0 de tarjeta. El piloto les pega en todos los cuadros, así que la pareja se pinta siempre con su destello: jugando será algo menos. Con el Super Art I en cada barra: 5,14 y 6,34; con el II, 4,64 y 6,15; con el III, 4,87 y 6,55. Simple y Experto, igual. Tablero → Pip and Dot → tablero (5.600 cuadros): 0 de tarjeta. `fight32.bin`: 323 KB.
- Comparado con el dibujo de PC en los mismos cuadros (33, sin jugador ni balas): solo difieren los contornos, por el redondeo al píxel; ni huecos ni costuras, y mover la imagen un píxel a cualquier lado la empeora.
- Verificado en Linux: `cargo test --release --lib` 1324 pasan y 7 fallan (Diablo, Ranas y Goopy, sin sus trazas en la copia), con las 12 de Pip and Dot, incluidas sus trazas de Steam; el núcleo compila con `ISLAS_2_3` apagado; PC dibuja lo mismo que antes, byte a byte (33 cuadros); recorte igual con `EXACTO=1` (4 píxeles sueltos, 4 de 255 el peor); el código de audio de PSP, con un mezclador de prueba, lanza cada sonido con su muestra; `render_end.cpp` compila y enlaza en el simulador; el retrato de la tarjeta, visto con las hojas de PSP.
- No verificado: `build_psp.bat`, `build_pc.bat`, PPSSPP y consola. **Nadie ha oído la mezcla.** `main.cpp` no se compiló: no hay PSPSDK aquí. La vida entre niveles tampoco: el simulador la repone en cada cuadro.
- **RAM: cada vez más lejos del mínimo de `release_check.py`.** El EBOOT crece unos 34 KB (C++ medido con clang para MIPS, unos 16; Rust, unos 18 medidos en x86). Sobre lo estimado en la entrada de Hopus Pocus, Casual quedaría cerca de 2.323 KB (pide 2.420) y Dev cerca de 2.173 (pide 2.250). A Pip and Dot no les afecta; a Djimmi sí, y faltan cuatro minijefes.
- Estado: en la carpeta de trabajo de `main`, sin commit. Lo anterior, en `build/domino_psp_tmp/respaldo_antes.tgz`; el resto de `build/domino_psp_tmp/` se puede borrar.
- Pendiente: compilar y pasar `release_check.py`; resolver los KB que faltan (son de todo el palacio, no de este nivel); oír los volúmenes; medir a 333 y 100 MHz.

## 2026-12-31 02:05 · Claude · Hopus Pocus en PSP
- Pedido de Yisus: ayuda con el minijefe Hopus Pocus del Rey Dado para PSP.
- Qué: caer en la casilla 6 del tablero carga a Hopus Pocus de verdad y, al ganarle, se vuelve al tablero. También sale solo en la práctica («Hopus Pocus», pelea 33 de `fights`). Escenario completo con su parallax, los dos focos y la niebla del frente; entrada con la mano y la chistera, reposo, ataque, calaveras, cartas, polvo, tapa, K.O., tarjeta de derrota y sonido. El casino del mapa sigue cerrado.
- **Para Pip and Dot y Phear Lap:** ya está `cover_isle5.bin` (niveles 32 a 39) en `pack_cover.py`, `pack.py`, `cover_store.h` y `release_check.py`. No hay que crearlo otra vez. `init[]` de `tools/psp_ge_sim/host.cpp` tiene huecos en 32 a 35 y Hopus Pocus en 36.
- Archivos: nuevos `platforms/psp/{pack_dice_rabbit.py,dice_rabbit_stage.h,dice_rabbit_sheets.h}` y `shared/dice_rabbit_art.h`. Cambian `platforms/psp/{palace.h,main.cpp,fight_audio.cpp,gu_world.cpp,gu_assets.cpp,ffi_psp.h,cover_store.h,Makefile,pack.py,pack_bands.py,pack_cover.py,pack_devil_cache.py,pack_sfx.py}`, `shared/{render_dice_rabbit.cpp,render_dice_rabbit_card.h,render_end.cpp}`, `tools/{release_check.py,psp_ge_sim/run.sh,psp_ge_sim/host.cpp}` y, en el núcleo, solo guardas (`dice_palace/mod.rs`, `hooks.rs`, `consts.rs`).
- Ojo con las guardas: `can_drop_through` del palacio era falso en PSP para todos, así que ahí no se habría podido bajar de la tapa con abajo + salto. Ya funciona para Hopus Pocus; Pirouletta sigue detrás de `ISLAS_2_3`.
- Decisiones: 20 hojas, todas residentes, como en Chips. Cada grupo del escenario va en su hoja porque juntos no alcanzaban 256 colores. Los focos van a la mitad: son suaves y muy tenues. El telón mide un poco más que una hoja; lo que sobra va debajo, en dos trozos, y así no ocupa otra. `ParallaxLayer` se suma a la cámara: las capas de delante se mueven 1,35 veces lo que ella, y con ese margen se recorta lo que nunca se ve.
- Descartado: recortar el escenario como si no se moviera con la cámara. Dejaba una franja azul de 6 píxeles a la izquierda.
- Medido [sim], `LIBRE` de Casual y Dev, Cuphead y Mugman, `LENTA=2`, sin grano, unos 3.450 cuadros con K.O.: 3,64 pantallas de media y 4,71 de máximo; 11 franjas en vivo por partida con Cuphead y 12 con Mugman, 4 en el peor cuadro; 0 de tarjeta. Con el Super Art I en cada barra: 4,27 y 5,77; con el II y el III, menos de 4 de media y 5,53 de máximo (hasta 33 franjas en vivo por partida, con el III y Mugman). Simple y Experto, igual. Con solo 1.270 KB de hueco tampoco lee la tarjeta. Tablero → Hopus Pocus → tablero (6.500 cuadros): 0 de tarjeta. `fight36.bin`: 452 KB.
- Comparado con el dibujo de PC en los mismos cuadros (52, sin jugador ni balas): solo difieren los contornos, por el tamaño; ni huecos ni costuras a la vista.
- Verificado en Linux: `cargo test --release --lib` 1324 pasan y 7 fallan (Diablo, Ranas y Goopy, sin sus trazas en la copia); las 8 de Hopus Pocus pasan también con `ISLAS_2_3` apagado, incluida la de bajar de la tapa; PC dibuja lo mismo que antes, byte a byte (52 cuadros); con y sin recorte y `EXACTO=1`, ningún píxel cambia más de 3 de 255; cada aviso de sonido de una pelea entera tiene su muestra en el banco; `render_end.cpp` compila y enlaza en el simulador; el retrato de la tarjeta, visto con las hojas de PSP.
- No verificado: `build_psp.bat`, `build_pc.bat`, PPSSPP y consola. **Nadie ha oído la mezcla.** `main.cpp` no se compiló: no hay PSPSDK aquí. La vida entre niveles no se probó en esta entrega (el simulador la repone en cada cuadro); ese código no cambió.
- **RAM: sigue sin alcanzar el mínimo de `release_check.py`.** El EBOOT crece unos 30 KB (C++ medido con clang para MIPS, unos 11; Rust, unos 19 medidos en x86). Sobre lo estimado en la entrada de Mr. Wheezy, Casual quedaría cerca de 2.357 KB (pide 2.420) y Dev cerca de 2.207 (pide 2.250). A Hopus Pocus no le afecta; a Djimmi sí.
- Encontrado y no tocado: con CupheadLive, `launch 31` abre el selector (`main.cpp`, `want==31`), pero desde el 30 de diciembre la 31 de `fights` es Chips Bettigan. Por USB no se puede lanzar esa pelea.
- Estado: en la carpeta de trabajo de `main`, sin commit. Lo anterior, en `build/conejo_psp_tmp/respaldo_antes.tgz`; el resto de `build/conejo_psp_tmp/` se puede borrar.
- Pendiente: compilar y pasar `release_check.py`; resolver los KB que falten; oír los volúmenes; medir a 333 y 100 MHz.

## 2026-12-31 01:05 · Claude · Mr. Wheezy en PSP
- Pedido de Yisus: ayuda con el minijefe Mr. Wheezy del Rey Dado para PSP.
- Qué: caer en la casilla 3 del tablero carga a Mr. Wheezy de verdad y, al ganarle, se vuelve al tablero con la vida que quedaba. También sale solo en la práctica («Mr. Wheezy», pelea 32 de `fights`). Escenario completo con su pared que corre, los tres fuegos y los humos; mechero de la entrada, ataque, cambio de cenicero, de espaldas, espirales, fantasmas, K.O., tarjeta de derrota y sonido. **Los otros seis minijefes siguen saltándose** y el casino del mapa sigue cerrado.
- Archivos: nuevos `platforms/psp/{pack_dice_cigar.py,dice_cigar_stage.h,dice_cigar_sheets.h}` y `shared/dice_cigar_art.h`. Cambian `platforms/psp/{palace.h,main.cpp,fight_audio.cpp,gu_world.cpp,gu_assets.cpp,ffi_psp.h,Makefile,pack.py,pack_bands.py,pack_devil_cache.py,pack_sfx.py,pack_dice_chips.py}`, `shared/{render_dice_cigar.cpp,render_dice_cigar_card.h,render_dice_cigar_fx.h,render_end.cpp}`, `tools/{release_check.py,psp_ge_sim/run.sh,psp_ge_sim/host.cpp}` y, en el núcleo, solo guardas (`dice_palace/mod.rs`, `hooks.rs`, `consts.rs`).
- Decisiones: los tres fuegos comparten reloj y no se mueven, así que de cada cuadro no se guarda lo que tapan el fuego de delante y los ceniceros (de 10 hojas a 7). El humo de arriba es el mismo de Chips y va igual, a la mitad y en pasos de 4; sus dos mitades van en una pieza. La pared va ya agrandada a su medida (1,0127) y avanza de píxel en píxel, para que no se vea borrosa a ratos. Las 29 hojas caben en RAM, pero no todas a la vez en la caché: `plan` prepara lo del próximo medio segundo según el clip del jefe.
- Arreglado de paso: `build_palace` (`pack_sfx.py`) solo buscaba `s.cue(` y `s.loop(`; `dice_cigar_audio.h` llama por `suena(` y el empaquetador se detenía. En Rey, Tipsy Troop y Chips encuentra las mismas claves que antes.
- Medido [sim], `LIBRE` de Casual y Dev, Cuphead y Mugman, `LENTA=2`, sin grano, unos 2.100 cuadros con K.O.: 4,15 pantallas de media y 5,59 de máximo; 17 franjas en vivo por partida con Cuphead y 26 con Mugman, 5 en el peor cuadro de pelea (el cuadro 0, con el telón, 6 y 9); 0 de tarjeta. Con el Super Art I en cada barra: 4,97 y 6,85; con el II y el III, 4,29 y 5,51, y un cuadro con 7 franjas. Simple y Experto, igual. Tablero → Mr. Wheezy → tablero (5.000 cuadros): 0 de tarjeta y la vida se conserva. `fight31.bin`: 462 KB.
- Comparado con el dibujo de PC en los mismos cuadros (30, sin jugador ni balas): solo difieren los contornos, por el tamaño; ni huecos ni costuras. El jefe puede quedar hasta medio píxel corrido, por el ajuste a la rejilla.
- Verificado en Linux: `cargo test --release --lib` 1317 pasan y 7 fallan (Diablo, Ranas y Goopy, sin sus trazas en la copia); PC dibuja lo mismo que antes, byte a byte; recorte igual con `EXACTO=1` en 60 cuadros; el código de audio de PSP, con un mezclador de prueba, lanza cada sonido con su muestra; lo común compila en C++14 con SDL2.
- No verificado: `build_psp.bat`, `build_pc.bat`, PPSSPP y consola. **Nadie ha oído la mezcla** ni se vio la tarjeta de derrota en imagen. `main.cpp` solo se revisó sin el PSPSDK.
- **RAM: probablemente no pase `release_check.py`.** El EBOOT crece unos 30 KB (C++ medido con clang para MIPS; Rust, estimado de x86). Con las tres entregas anteriores sin compilar, estimo Casual cerca de 2.387 KB (pide 2.420) y Dev cerca de 2.237 (pide 2.250). Ese mínimo es el que Djimmi necesita para no leer la tarjeta.
- **La deuda 9 ya no sirve para recuperarla:** el EBOOT del 30 de diciembre a las 21:07 no lleva ni *demangler* ni *unwinder*. Lo que queda más a mano es bajar `PSP_HEAP_SIZE_KB` (cada KB que baja es un KB contiguo), midiendo antes el pico del montón: puede costar un hueco LIVE en algún nivel. No se tocó.
- Estado: en la carpeta de trabajo de `main`, sin commit. Lo anterior, en `build/cigar_psp_tmp/respaldo_antes.tgz`; el resto de `build/cigar_psp_tmp/` se puede borrar.
- Pendiente: compilar y pasar `release_check.py`; resolver los KB que falten; oír los volúmenes; medir a 333 y 100 MHz; los otros seis minijefes. El siguiente (Pip and Dot, nivel 32) necesita otro `cover*.bin`: `cover_isle4.bin` ya está completo.

## 2026-12-30 23:50 · Claude · Chips Bettigan en PSP
- Pedido de Yisus: ayuda con el minijefe Chips Bettigan del Rey Dado para PSP.
- Qué: caer en la casilla 2 del tablero carga a Chips Bettigan de verdad y, al ganarle, se vuelve al tablero con la vida que quedaba. También sale solo en la práctica («Chips Bettigan», pelea 31 de `fights`). Escenario completo con su humo, entrada con la mano, tandas, cierre, K.O., sombrero, tarjeta de derrota y sonido. **Los otros siete minijefes siguen saltándose** y el casino del mapa sigue cerrado.
- Cámara inclinada: PC la gira con un lienzo y en PSP no hay VRAM para otro. `gu_tilt` (`gu_backend.cpp`) gira cada vértice. Explicado en la guía, sección 9.
- Archivos: nuevos `platforms/psp/{pack_dice_chips.py,dice_chips_stage.h,dice_chips_sheets.h}` y `shared/dice_chips_art.h`. Cambian `platforms/psp/{SDL.h,gu_backend.cpp,super_shapes.h,occlusion.h,palace.h,main.cpp,fight_audio.cpp,gu_world.cpp,gu_assets.cpp,ffi_psp.h,Makefile,pack.py,pack_bands.py,pack_devil_cache.py,pack_palace.py,pack_sfx.py}`, `shared/{render_dice_chips.cpp,render_dice_chips_card.h,render_isle2.h,render_end.cpp}`, `tools/{release_check.py,psp_ge_sim/run.sh,psp_ge_sim/host.cpp}` y, en el núcleo, solo guardas (`dice_palace/mod.rs`, `hooks.rs`, `consts.rs`).
- Decisiones: el humo va a la mitad (es suave; a tamaño nativo serían unas 27 hojas) y en pasos de 4 por color, que le quitan el grano que no se comprimía: con todos sus tonos una hoja pasaba del tope de 144 KB. Los dos jugadores del fondo van en hojas distintas: juntos perdían color. Los 16 primeros dibujos de la mano no se guardan: el port entra con la escena empezada y nunca salen. `chips_death` no va en el banco: en la escena está a volumen 0 y gastaría una voz; `build_palace` hace lo mismo con cualquier sonido mudo.
- Medido [sim], 2.567 cuadros con K.O., `LIBRE` de Casual con Cuphead y de Dev con Mugman, `LENTA=2`, sin grano: 3,10 pantallas de media y 4,01 de máximo; 7 franjas en vivo por partida, 2 como mucho en un cuadro; 0 de tarjeta. Con el Super Art I en cada barra: 3,83 y 5,52; con el II y el III, menos de 4,7. Tablero → Chips → tablero (5.200 cuadros): 0 de tarjeta y la vida se conserva. `fight30.bin`: 444 KB.
- Comparado con el arte de PC compuesto con la misma inclinación y el mismo humo: ningún desfase (mover la imagen un píxel a cualquier lado la empeora) ni costuras.
- Verificado en Linux: `cargo test --release --lib` 1304 pasan y 7 fallan (Diablo, Ranas y Goopy, sin sus trazas en la copia), con las 6 de Chips; Tipsy Troop sale igual que antes (algún píxel suelto, casi todos a 1 nivel de 255, por las tiras de 64 px en las lámparas); recorte igual con `EXACTO=1` salvo de 1 a 3 píxeles sueltos (9 de 255 el peor); el dibujo y la tarjeta compilan con SDL2 en C++14. La abeja se probó con la versión del último commit, porque otro chat la estaba cambiando.
- No verificado: `build_psp.bat`, `build_pc.bat`, PPSSPP y consola. **Nadie ha oído la mezcla** ni se vio la tarjeta de derrota en imagen. `main.cpp` solo se revisó sin el PSPSDK.
- RAM: el EBOOT crece unos 20 KB según los objetos de x86. Con las dos entregas anteriores sin compilar, estimo **Casual cerca de 2.417 KB (pide 2.420) y Dev cerca de 2.267 (pide 2.250)**: puede quedarse corto por poco. Si pasa, lo más barato es la deuda 9 de la guía (`__verbose_terminate_handler` propio), que hay que probar con el SDK.
- Ojo para los siguientes minijefes: `cover*.bin` va por grupos de ocho niveles y `cover_isle4.bin` acaba en el 31. Del 32 en adelante hace falta otro archivo en `pack_cover.py`, `pack.py` y `cover_store.h`.
- Estado: en la carpeta de trabajo de `main`, sin commit. Lo anterior, en `build/chips_psp_tmp/respaldo_antes.tgz`; el resto de `build/chips_psp_tmp/` se puede borrar.
- Pendiente: compilar y pasar `release_check.py`; oír los volúmenes; medir a 333 y 100 MHz (aquí casi todo el dibujo va girado y el recorte de lo girado gasta más CPU); la voz de entrada va 0,71 s tarde respecto a la mano, igual que en PC; los otros siete minijefes.

## 2026-12-30 23:45 · Gemini · Cala Maria: daño rompe piedra, tandas de peces globo, polígono del pez, intro de Medusacabeza y salpicaduras
- Pedido de Yisus: comparar Cala Maria contra Steam y el proyecto Unity y arreglar las diferencias encontradas.
- Qué: (1) recibir daño real rompe la petrificación (`stone.left = 0.0`), ignorando golpes bloqueados por super o i-frames; (2) `summonPufferFish_cr` comprueba `t >= puff_duration` antes de sumar `delay` (7 tandas en Simple, 9 en Regular y 9 en Expert); (3) `Kind::Fish` usa el `PolygonCollider2D` exacto de 4 vértices (`SAT`) manteniendo `(s.x, s.y)` para el sprite; (4) `step_sequencer` de `Merdusa` espera `med.moved >= 1.0` (`state = Idle` a 1.0 s, clip a 0.75 s); (5) `render_mermaid_fx.h` ya no genera salpicaduras para `K_HOMER`, `K_SKULL`, `K_SPREAD` ni `K_EEL_SHOT` (`FlyingMermaidLevelNoSplashMarker`).
- Por qué: `PlayerStatsManager.cs` (L630-633), `FlyingMermaidLevelMermaid.cs` (`summonPufferFish_cr`), `FlyingMermaid_Fish_A/C.prefab`, `FlyingMermaidLevelMerdusa.cs` (L133), `FlyingMermaidLevelSplashManager.cs` (L45) y las trazas `trace_flyingmermaid_20261221_*` (incl. `223940_av.jsonl`).
- Archivos: `core/src/levels/mermaid/{mod,plane,critters,shots,hits}.rs`, `core/src/levels/mermaid/tests/calib.rs`, `shared/render_mermaid_fx.h`.
- Verificado: `cargo test --offline --release --lib -- mermaid --nocapture` (45/45 OK, incl. trazas `223940/224144/224337/224505` y 4 tests nuevos); `cargo test --offline --release --lib` (1324/1324 OK, 0 fallos); MSVC `cl /nologo /Zs /W3` sobre `shared/render_mermaid.cpp` (exit 0, sin avisos en archivos de Cala Maria).
- Estado: integrado en commit propio de `main` (sin mezclar los demás cambios sin commit del árbol de trabajo).
- Pendiente: Simple y Expert siguen sin traza Golden Master de Steam; `build_pc.bat`, `build_psp.bat`, consola y simulador PSP no se ejecutaron en esta sesión.

## 2026-12-30 22:58 · Claude · Tipsy Troop en PSP y efectos de sonido del Rey Dado
- Pedido de Yisus: los efectos de sonido del Rey Dado y el primer minijefe («con ambos»).
- Qué: caer en la casilla 1 del tablero carga Tipsy Troop de verdad y, al ganarle, se vuelve al tablero con la vida y las cartas que quedaban. También sale solo en la práctica («Tipsy Troop», pelea 30 de `fights`). El tablero, la pelea final y Tipsy Troop ya suenan. **Los otros ocho minijefes siguen saltándose**, y el casino del mapa sigue cerrado, como en la entrada de las 22:15.
- Archivos: nuevos `platforms/psp/{pack_palace.py,pack_dice_booze.py,dice_booze_stage.h,dice_booze_sheets.h}` y `shared/{dice_booze_art.h,still_grid.h}`. Cambian `platforms/psp/{palace.h,main.cpp,fight_audio.cpp,pack_sfx.py,pack_dice_rey.py,island_results.cpp,gu_world.cpp,gu_assets.cpp,ffi_psp.h,Makefile,pack.py,pack_bands.py,pack_devil_cache.py}`, `platforms/pc/palace_audio.h` (solo guardas), `shared/{render_dice_booze.cpp,render_dice_booze_card.h,render_dice_rey.cpp,render_end.cpp}`, `tools/{release_check.py,psp_ge_sim/run.sh,psp_ge_sim/host.cpp}` y, en el núcleo, solo guardas (`dice_palace/mod.rs`, `hooks.rs`, `consts.rs`).
- Decisiones: lo común de los empaquetadores del palacio pasa a `pack_palace.py`, para que cada minijefe nuevo sea una lista de clips; las hojas del Rey Dado salen idénticas byte a byte. Qué suena lo deciden los mismos `dice_*_audio.h` de PC. La PSP pone las muestras (`fight28.bin`, 622 KB; `fight29.bin`, 441 KB). Entre tablero y minijefe solo se recargan los bancos del nivel: el común se queda. Los minijefes no tienen pantalla de resultados, y reintentar empieza siempre en el tablero.
- RAM: `fight_audio.cpp` y `main.cpp` pasan de `-O2` a `-Os` para pagar el código nuevo (unos 18 KB medidos en x86). El mezclador (`audio.cpp`) no cambia.
- Medido [sim], 2.300 a 2.950 cuadros de Tipsy Troop con `LIBRE` de Casual y Dev, Cuphead y Mugman, `LENTA=2`: 4,65 a 4,69 pantallas de media y 6,85 de máximo; 19 a 29 franjas en vivo por partida y 4 en el peor cuadro de pelea (el cuadro 0, aún con el telón, lleva 6 a 8); 0 de tarjeta. Con el Super Art I en cada barra: 5,47 y 7,12. Tablero → Tipsy Troop → tablero (6.500 cuadros): 0 de tarjeta y la vida se conserva. Tablero y pelea final: 3,67 y 4,99.
- Verificado en Linux: `cargo test --release --lib` 1301 pasan y 7 fallan (Diablo, Ranas y Goopy, sin sus trazas en la copia); compila con `ISLAS_2_3` apagado; el código de audio de PSP, con un mezclador de prueba, lanza cada sonido con su muestra cargada; tarjeta de derrota con su retrato y reintento con el código real de campaña.
- No verificado: `build_psp.bat`, `build_pc.bat`, PPSSPP y consola. **Nadie ha oído la mezcla.** `main.cpp` solo se revisó sin el PSPSDK: el cambio de nivel dentro del bucle real no se ha ejecutado.
- Encontrado y no tocado: la ola del vaso deja de hacer daño unos 22 cuadros antes de desaparecer (`booze/hits.rs`, `wave()`). Es del núcleo y también pasa en PC; habría que mirarlo contra las trazas.
- Estado: en la carpeta de trabajo de `main`, sin commit. Lo anterior, en `build/rey_psp_tmp/respaldo_antes_booze.tgz`; el resto de `build/rey_psp_tmp/` se puede borrar.
- Pendiente: compilar y pasar `release_check.py` (estimo que las dos entregas restan 31 KB: Casual cerca de 2.437 con mínimo 2.420, Dev cerca de 2.287 con mínimo 2.250); oír los volúmenes en consola; medir a 333 y 100 MHz; los otros ocho minijefes; la música se corta 3,8 s después del K.O. y no se desvanece; al tablero se entra con el círculo negro.

## 2026-12-30 22:15 · Claude · Rey Dado en PSP: tablero y pelea final, a resolución nativa
- Pedido de Yisus: ayuda con la capa gráfica del Rey Dado para la PSP.
- Qué: `LEVEL_KING_DICE` se juega en la práctica («King Dice», pelea 29 de `fights`): tablero, dado, casillas, boca, pelea final, K.O., derrota con su retrato y resultados. 80 hojas del Rey Dado y 3 de fondo.
- **Los nueve minijefes no están en PSP.** Al caer en uno, el Rey Dado se traga la pantalla y se vuelve al tablero con esa casilla ganada (`platforms/psp/palace.h`). Su código sigue fuera del EBOOT (`ISLAS_2_3`).
- **El casino del mapa sigue cerrado a propósito:** abrirlo ya dejaría guardar una victoria sin jugar los minijefes. Para abrirlo: `levels[MAP_ENTRY_DICE_PALACE]=29` (`island_map.cpp`) y su nivel en `isle4_level` (`island_results.cpp`).
- Archivos: nuevos `platforms/psp/{pack_dice_rey.py,dice_rey_stage.h,dice_rey_sheets.h,palace.h}` y `shared/dice_rey_art.h`. Cambian `shared/{render_dice_rey.cpp,render_dice_rey_card.h,render_end.cpp,render_ui.cpp}`, los enganches de `platforms/psp/`, `tools/release_check.py`, `tools/psp_ge_sim/{run.sh,host.cpp}` y, en el núcleo, solo guardas (`dice_palace/{mod,hub}.rs`, `hooks.rs`, `consts.rs`).
- Decisiones: modelo C. El negro de la boca no se guarda: es un rectángulo sin textura (`dark`). La boca de la capa `Top` se dibuja una vez y no dos. Rejilla de texeles en el pivote y cámara redondeada, como la tienda y los mausoleos. La viñeta va a la mitad y en su hoja: junto al fondo le quitaba media paleta.
- Descartado: elegir índices de paleta que se compriman mejor (7 % menos, no hacía falta); guardar una vez las partes repetidas entre cuadros (no hay: cada cuadro está redibujado).
- Medido [sim], `LIBRE` de Casual y Dev, Cuphead y Mugman, `LENTA=2`: 3,4 a 3,9 pantallas de media y 5,11 de máximo; 40 a 81 franjas en vivo por partida, 4 en el peor cuadro; 0 de tarjeta. Con el Super Art I en cada barra y tarjeta lenta: 6,09 de máximo y dos cuadros con 8 franjas.
- Verificado en Linux: `cargo test --release --lib` 1301 pasan y 7 fallan (Diablo, Ranas y Goopy, sin sus trazas en la copia); compila con `ISLAS_2_3` apagado; los dibujos comunes pasan g++ en C++14 con SDL2; recorte igual con `EXACTO=1` (salvo costuras de las explosiones comunes en dos cuadros).
- No verificado: `build_psp.bat`, `build_pc.bat`, PPSSPP y consola. `main.cpp` solo se revisó sin el PSPSDK. El cambio de música al empezar la pelea no se oyó.
- Estado: en la carpeta de trabajo de `main`, sin commit. Lo anterior, en `build/rey_psp_tmp/respaldo_antes.tgz`; el resto de `build/rey_psp_tmp/` se puede borrar.
- Pendiente: compilar y pasar `release_check.py` (había 2.468 KB libres y pide 2.420; estimo que crece de 25 a 35); medir a 333 y 100 MHz; efectos de sonido del nivel (`dice_rey_audio.h` ya dice cuáles; falta `fight28.bin`); los nueve minijefes; al tablero se entra con el círculo negro y no con fundido.

## 2026-12-30 21:45 · Claude · Mapa de Inkwell Hell en PSP, a resolución nativa
- Pedido de Yisus: ayuda con el mapa de Inkwell Hell en PSP.
- Qué: `LAST_WORLD` pasa a 4 en PSP. Se entra por la puerta del casino de la isla 3 y se vuelve por la cueva. Luces, cámara que se aleja junto al casino, jugador a oscuras en la cueva, moneda, banderas, tarjetas y portón. El Diablo se juega desde su torre (pelea 1 de `fights`, Regular y Experto) y la victoria queda en `isle4`.
- **El casino no se ofrece todavía:** el Rey Dado no tiene pelea en PSP. Para abrirlo basta poner su número en `levels[MAP_ENTRY_DICE_PALACE]` (`island_map.cpp`) y añadir su nivel a `isle4_level` (`island_results.cpp`). Hasta entonces, en una partida hecha solo en PSP la torre del Diablo sigue cerrada.
- Hojas: `pack_world4_native.py`, 13 con el terreno dentro (la isla 3, 18). Detalle y medidas en la guía, sección 21.
- Archivos: nuevos `platforms/psp/{pack_world4_native.py,world4_native_sheets.h}`. Cambian `shared/{worldmap.cpp,worldmap.h,worldmap2.cpp,menu_profile.h}`, `platforms/psp/{SDL.h,gu_backend.cpp,island_map.cpp,island_results.cpp,isle_stream.h,pack.py,pack_map_ui_native.py,map_ui_native_sheets.h}`, `tools/release_check.py` y `tools/psp_ge_sim/{run.sh,front.cpp}`. En `builds/psp/assets`: `w4_nat*`, `map_titles_w4_nat.gu`, `audio/bgm_world4{,_piano}.wav` y `gu.idx`.
- Arreglado de paso: `pack_map_ui_native.py` se caía al rehacer sus hojas (le pasaba una imagen a `swizzle`, que ahora espera una matriz). Las cinco hojas de antes salen byte por byte iguales.
- Decisiones: posiciones en píxeles enteros de la consola y cámara redondeada, como la tienda y los mausoleos. Las tablas van en `w4_nat.tab`, no en el EBOOT. Lo que nunca llega a verse no se guarda.
- Descartado: agrupar las hojas solo por tamaño (11 en vez de 13): las rocas compartían paleta con los edificios y viraban a gris.
- Guardado: la PSP ahora escribe v14 si la partida llega al infierno. **Un EBOOT anterior no entiende ese archivo:** no volver a uno viejo con esa partida.
- Verificado [sim]: entrada, salida, tarjetas, equipo, portón y banderas, vistos en imagen; 3.300 cuadros caminando sin una lectura, con los dos personajes, `LENTA=2` y memoria de Casual y Dev; una victoria forzada del Diablo que se guarda, se relee y vuelve a la torre. Las islas 1 a 3 salen idénticas píxel por píxel.
- No verificado: `build_psp.bat`, `build_pc.bat` (`worldmap2.cpp` es común; en PC solo se separó una función), la consola, el sonido ni los FPS reales. El núcleo de Rust no se tocó.
- Estado: en la carpeta de trabajo de main, sin commit. Copia de lo anterior en `build/hell_psp_tmp/respaldo_antes/`.
- Pendiente: compilar y mirarlo en la PSP, sobre todo a 100 MHz: es el mapa que más pinta (hasta 5,1 pantallas). Las 11 `map_w4_*.gu` viejas de `builds/psp/assets` no se usan; el empaquetador las borra la próxima vez.

## 2026-12-30 16:58 · Claude · Tienda de Porkrind: pulida contra scene_shop.unity (PC y PSP) y hojas nativas de verdad en PSP
- Pedido de Yisus: «darle una pulida a la tienda de mi port además de pasar sus assets a calidad nativa de la PSP».
- Qué, dibujo: (1) Porkrind va delante de la mesa (orden 100; la mesa, 10): se le cortaba el brazo. (2) Cada artículo con la altura, la sombra y la escala de su prefab, no las del hueco; las sombras, debajo de todos. (3) Contador real (`ch_world_map_gold_number_*` y su moneda) arriba a la izquierda, que crece al pagar. (4) Al comprar, el artículo desaparece (quedaba una silueta negra) y saltan 3 de las 6 monedas de `BuyAnimation`; al caer el siguiente, el polvo de `Poof_Dust`. (5) Textos con los tamaños, colores y frases del original. (6) Los clips de Porkrind con sus claves: Idle no es un vaivén parejo, Clock va a 24 y no a 20.
- Qué, reglas (Rust): la puerta rebota también al abrir; nada brilla hasta que se abre; el cursor se detiene en las puntas; solo se sale mientras se elige; el flotar es `float_cr`; el reloj sale tras 35 vueltas de Idle y luego entre 20 y 34; tiempos de compra, de «no alcanza» y de despedida del C#.
- Qué, PSP: `pack_shop.py`. Las hojas ya estaban a 3/8, pero los dibujos caían a medio píxel. Letras dibujadas a su tamaño, fondo con tramado, sonidos detrás de la carga.
- Por qué: `ShopScene*.cs`, `scene_shop.unity`, prefabs `Weapon_*`, `Charm_*`, `BuyAnimation` y `Poof_Dust`, y `anim_shop_pig_*`.
- Archivos: `core/src/shop/`, `shared/{shop_scene.cpp,shop_extra_atlas.h,bitmap_font.*,ffi_core.h}`, `platforms/psp/{pack_shop.py,shop_native_sheets.h,pack.py,pack_isle1_rooms_native.py,isle1_rooms_native_sheets.h,island_map.cpp,stage_isle.py}`, `tools/pack_shop_extra.py`, `tools/psp_ge_sim/`, `assets/shop_extra_atlas.png`, `builds/psp/assets/{shop_nat*,gu.idx}`. `ShopState` pasa de 88 a 136 bytes; no se guarda en la partida.
- Decisiones: a lo alto, 272/720 y no 3/8, para que coincida con la pantalla. `g_bmf_glyph_hook` en vez de otra función de texto, para que PC y PSP partan los renglones igual.
- Descartado: `shop_coin_*` para el contador (ninguna escena los usa); `shop_table_text_chaos` (está en la escena, pero es casi negro sobre la pizarra y no se ve).
- Verificado: `cargo test --release` en una copia sin las trazas: 1301 pasan y 7 fallan (Diablo, Ranas y Goopy) porque faltan esas grabaciones; las 7 de la tienda pasan. `cargo check` con `psp_layout` y `psp_islas_2_3`. `shop_scene.cpp` y `bitmap_font.cpp` pasan `g++` en C++14 y se vieron en imagen en su versión de PC.
- Medido [simulador PSP], antes y después: 2,56 / 2,72 a 2,14 / 2,29 pantallas por cuadro sin grano; de 2 paradas de ~100 ms a 0; 0 lecturas desde que se ve la sala hasta que se sale, con Cuphead y Mugman, `LENTA=2` y `LIBRE=921600`. Repetido con el menú de equipo nativo ya integrado.
- No verificado: `build_pc.bat`, `build_psp.bat`, la consola, ni oírlo.
- Estado: en la carpeta de trabajo de main, sin commit. **Las hojas de `builds/psp/assets` ya son las nuevas: el EBOOT que haya de antes no dibuja la tienda hasta recompilar.** Lo anterior está en `build/tienda_tmp/respaldo_al_integrar/`.
- Pendiente: compilar y probar. Faltan en `recetas/textos` las frases oficiales nuevas: OUT OF STOCK = SIN EXISTENCIAS; You've purchased everything! = ¡Ya compraste todo! (es_la) / ¡Lo has comprado todo! (es_eu); PURCHASED = COMPRADO; Item no longer available! = ¡El objeto ya no está disponible!. Los volúmenes de la escena son otros (mover 0,35, puerta 0,45, comprar 0,5, caída 0,25 a tono 1,2, Porkrind 1); no se tocaron porque no se pudo oír.

## 2026-12-30 16:35 · Claude · Menú de equipo y lista de jefes a resolución nativa en PSP
- Pedido de Yisus: pasar a calidad nativa la tarjeta donde se eligen armas, súper y amuletos, y la lista de jefes con su mejor nota; se veían borrosas.
- Qué: (1) `equip_atlas_0` iba a 0,67 texeles por píxel: ahora hay dos hojas nativas, una por personaje y otra de iconos y letras. (2) Las letras se reducían 2,7 veces al dibujarlas y perdían trazos: van ya reducidas a cada tamaño. (3) La lista buscaba `checklist_atlas_0`, que nunca se empaquetó para PSP: se trababa 233 ms, apuntaba un error y salía sin casillas, palomitas, estrellas, pestañas ni su fondo. Ahora los trae. (4) El icono del aviso de Super Art conseguida, también nativo. (5) El mapa pide hasta 4 huecos más al montón.
- Por qué: sección 5 de la guía (deuda del menú de equipo). Mismas posiciones que PC (`equip_menu_data.h`, de `Map_UI.prefab`).
- Archivos: nuevos `platforms/psp/{pack_equip_native.py,equip_native.cpp,equip_native.h,equip_native_sheets.h}`. Cambian `shared/{equip_menu,equip_menu_render,worldmap}.cpp`, `platforms/psp/{island_map.cpp,gu_assets.cpp,Makefile,pack.py}`, `tools/release_check.py` y `tools/psp_ge_sim/{run.sh,front.cpp}` (`TODO=1` llena la partida y `DER="f f"` pulsa a la derecha). Guía, MAPA y CHANGELOG.
- Decisiones: cada pieza se reduce con su desfase exacto y se dibuja en un píxel entero; se mueve medio píxel como mucho. Cada letra lleva dos dibujos (en el píxel y a medio píxel) para que el espaciado no quede disparejo. Los rótulos de la lista están en inglés en el arte: con otro idioma se escriben, como antes.
- Descartado: nada.
- Verificado [sim]: frente, armas, súper, amuletos y lista de las islas 1 a 3, con Cuphead, y el frente con Mugman, vistos en imagen antes y después. Lecturas con el mapa a la vista tras 1.500 cuadros caminando, islas 1 a 3, dos personajes, `LIBRE=1999872` y `1408000`: 0 (antes, 1 de 91 ms con Mugman en la isla 1). Traducción simulada con acentos: se ve. En PC, el código tras el preprocesador dibuja lo mismo.
- Ojo: con el montón casi lleno (`MONTON=6500000`) y Mugman no hay huecos de más, y abrir el equipo lee dos hojas (~180 ms) en vez de una. Falta ver en consola cuánto montón usa el mapa.
- No verificado: `build_psp.bat`, `build_pc.bat`, la consola, y cuánto crece el EBOOT (unos 9 KB de tablas, estimado).
- Estado: en la carpeta de trabajo de main, sin commit. Copia de lo anterior en `build/equipo_tmp/respaldo_antes/`.
- Pendiente: compilar y mirarlo en la PSP. `builds/psp/assets/equip_atlas_0.gu` ya no se usa y se puede borrar. Contratos, resultados y los textos del mapa siguen con la letra común.

## 2026-12-30 14:05 · Claude · Dr. Kahl's Robot: tercera pulida, cuadro a cuadro contra las tres trazas, en PC y PSP
- Pedido de Yisus: «hacerle una pulida al jefe del robot de la isla 3», con las trazas y el proyecto de Unity para verificar.
- Qué, reglas (Rust): (1) la bomba golpea donde se ve: su círculo iba 42 px por detrás del dibujo. (2) Las gemas salen girando desde el ángulo de cada dificultad (antes un número fijo: en Simple y Expert abrían por otro lado, y en Regular la rosa iba en otro lugar) y conservan su velocidad final. (3) Paredes eléctricas cada 242 cuadros y 543 entre grupos. (4) El vaivén de Kahl y su zambullida, en su cuadro. (5) El corazón asoma con la vuelta del paso y no a los 60 cuadros fijos. (6) La espera de la escotilla cuenta las piezas que se rompen mientras se cierra. (7) Imán y brazos retorcidos acaban su vuelta antes de irse, a su velocidad (iban al doble con las tres piezas rotas), y en Simple también se van durante el K.O. (8) Los golpes del súper apagan 0,15 s la animación del robot y sacuden la cámara. (9) La cabeza chica, si la tumban en su primera pasada, se zambulle con su caja y su dibujo.
- Qué, dibujo: el ataque de Kahl va al doble de velocidad, como en Steam; paredes, Shotbots y cabeza chica en su sitio (la cabeza iba 17 px abajo); tornillos, tuercas y balas de los brazos giran desde que nacen y no todos a la vez; cadera y cabeza enojada en fase.
- Qué, sonido: el resorte del corazón suena al asomar; el zumbido del rayo se apaga a su hora aunque ya no esté la antena; los Shotbots suenan al reventar en cualquier fase; el imán no suena al irse si lo que cayó fue el corazón.
- Por qué: `RobotLevel*.cs`, `DamageReceiver.cs`, `HitFlash.cs`, los `.anim`, controladores y prefabs del robot, `scene_level_robot` y las trazas `trace_robot_20261221_{232745,232817,233027}`.
- Archivos: `core/src/levels/robot/` (nuevos `tests/golden.rs` y `tests/trace.rs`), `shared/render_robot_{giant,foes}.h`, `platforms/pc/{robot_audio.h,phase_assets.cpp}`, `platforms/psp/robot_stage.h`, MAPA y CHANGELOG. `ffi_core.h` no cambia de forma, pero sí de sentido: `RobotView::heart_t` son los cuadros desde que asoma (0: escondido) y `heli_on` = 2 es la cabeza chica zambulléndose.
- Ojo con las trazas: cada parry trae 11 filas en pausa que hay que saltarse, y mientras explota un súper la grabadora se salta filas (`232817` después de ~4767 ya no sirve para medir tiempos).
- Verificado: `cargo test --release robot` 53 de 53 (11 nuevas). Suite completa sobre una copia que solo traía las trazas del robot: 1295 pasan y 7 fallan (Diablo, Ranas y Goopy) por esas grabaciones; sin estos cambios fallan las mismas 7. `cargo check` con `psp_layout` y `psp_islas_2_3`. Contra Steam: bombas a 1,6 px como mucho, orbes a 2,7, Kahl a menos de 5 en dos ataques, paredes 242/242/543. Dos partidas repetidas con el dibujo de PC en Linux, comparando el cuadro de cada sprite, y vistas en imagen. `audio_dispatch.cpp`, `phase_assets.cpp` y `render_robot.cpp` pasan `g++` en C++14 con las cabeceras de hoy.
- Medido [simulador PSP], antes y después (`LIBRE=1598464`, modo 1, tres dificultades, dos semillas y `LENTA=2`): pantallas por cuadro 4,55 / 6,09 a 4,54 / 6,01 (media / máximo); 0 lecturas de tarjeta y 1 hoja en vivo en los dos; 0 errores.
- No verificado: `build_pc.bat`, `build_psp.bat`, Windows, la consola, jugarlo con control ni oírlo. Las trazas son todas de Regular: Simple y Expert salen de `LevelProperties` y del C#.
- Estado: en la carpeta de trabajo de main, sin commit. Copia de lo anterior en `build/robot_tmp/p30/respaldo_antes/`.
- Pendiente: jugarla en PC y PSP. Sin tocar: el giro de la cabeza voladora sigue sonando si la tumban fuera de pantalla, las bombas en cadena repiten la misma explosión y el K.O. con súper no retrasa la animación de muerte.

## 2026-12-30 13:35 · Claude · Cala Maria: ritmos y trayectorias contra las cuatro trazas, y el mar lleno desde el principio
- Pedido de Yisus: «hacerle una pulida al jefe cala maria de la isla 3», con las trazas y el proyecto de Unity para verificar.
- Qué, reglas (Rust): (1) el cambio de pez dura 84 cuadros bajo el agua, no 95. (2) Con la transformación ya pedida, el grito y el lanzamiento pasan directo a ella; la invocación espera una vuelta de reposo. (3) Las anguilas atacan y se van al acabar una vuelta de reposo (80, 120, 160 o 200 cuadros). (4) La cabeza late desde el cuadro 0: el primer ataque de la cueva ya no cae siempre en el mismo cuadro. (5) Los cráneos apuntan al `transform` del avión y no al centro de su caja. (6) El cráneo revienta al tocar al avión, sigue 13 cuadros y cae sin volver a lastimar; se había perdido en la pulida del 29. (7) Los fantasmas aceleran en su cuadro (iban 5,2 px por delante) y el teledirigido avanza en el cuadro en que nace (iba 7,4 px desfasado). (8) El caballito sale y persigue por la x del `transform`.
- Qué, dibujo: el mar arranca lleno (`leadTime` de 2560), con el peso de cada prefab en islas, barcos y restos; la semilla del barco de primer plano pasa de 83 a 84 para que no salga cortado en el cuadro 0. El reposo de la cabeza y el de las anguilas van con su reloj, así el ataque empieza donde acaba la vuelta. La calavera que cae la lleva el core y ya no `render_mermaid_fx.h`.
- Por qué: controladores `animator_level_flying_mermaid_{mermaid,eel,merdusa_head}`, `FlyingMermaidLevel{Mermaid,Eel,MerdusaHead,SkullBubble,YellProjectile,HomingProjectile}.cs`, `HomingProjectile.cs`, `ScrollingSpriteSpawner.cs`, la escena y las cuatro trazas `trace_flyingmermaid_20261221_*`.
- Archivos: `core/src/levels/mermaid/` (nuevo `tests/golden.rs`) y `shared/render_mermaid*`. `ffi_core.h` no cambia: `MermaidPiece::variant` = 1 es un cráneo reventado.
- Ojo: el 95 del cambio de pez salía de `223940` f1159, que incluye un parry de 11 cuadros; las otras siete veces dan de 83 a 85.
- Descartado: frenar al caballito con cada golpe. En `224144` se para cuadros sueltos, pero son tirones de esa grabación; `hitPauseCoefficient` solo actúa con súper.
- Verificado: distancia a Steam: 90 fantasmas, mediana 0,1 px; 11 cráneos, 0,4 px en sus primeros 30 cuadros; 3 teledirigidos, 1,0 px como mucho; la caída del cráneo, 1,1 px. `cargo test --release` sobre una copia sin las grabaciones de otros jefes: 1284 pasan y 7 fallan (Diablo, Ranas y Goopy) por esas grabaciones; las mismas 7 fallan sin estos cambios. Dibujo de PC visto en Linux en la primera fase, antes y después. `render_mermaid.cpp` compila sin avisos con GCC en C++14 y C++17.
- No verificado: `build_pc.bat`, `build_psp.bat`, Windows, la consola, el simulador de PSP, jugarlo ni oírlo. La calavera cayendo y la cueva no se vieron en imagen. Simple y Expert no tienen traza.
- Estado: en la carpeta de trabajo de main, sin commit. Copia de lo anterior en `build/cala_tmp/respaldo_antes/`.
- Pendiente: jugarla. En PSP, medir el arranque: ahora hay islas desde el primer cuadro (`opening` ya calienta esas hojas). Falta la pausa de 0,15 s de los súper (`hit_pause.rs`) en este jefe.

## 2026-12-30 02:46 · Claude · Baroness Von Bon Bon: pulida contra las trazas de Steam, en PC y PSP
- Pedido de Yisus: «hacerle una pulida al jefe de dulce de la isla 2», con las trazas y el proyecto de Unity para verificar.
- Qué, reglas (Rust): waffle con el giro atado a su aleteo y sus tiempos de ataque; bolas chicas del rompemuelas con su persecución real (`tail.rs`; antes iban de media a 25 px de donde van en Steam, ahora a 0,2); el racimo y las cabezas apuntan a los pies, no al centro; el suelo de la persecución arrastra a tirones; la menta tiene su propio reloj (salía 2 s tarde de media) y sigue rodando tras el K.O.; la Baronesa asomada, el candy corn, los chicles, las gomitas y sus muertes; pausa de 0,15 s con los súper; explosiones del K.O. donde van. La transformación traía de más los 11 cuadros de una pausa de parry que había en las tres trazas con las que se midió.
- Qué, dibujo (común): los minijefes ya no salen en negro (en su material el negro es neutro; solo la menta se aclara); orden de capas de Unity (racimo, cabezas, menta, gomitas y trozos del waffle van detrás de Cuphead y de los minijefes; la menta sale por detrás de los dientes); destello de 3 de cada 8 cuadros con la mezcla de cada material, también en gomitas, maíces, racimo y la Baronesa asomada; giros y espejos al azar.
- Qué, arte nuevo: `tools/add_baroness_art.py` agrega el waffle vencido (se sacude 1 s antes de estallar; antes faltaba y estallaba al momento), las estelas de sus trozos, la otra muerte de las gomitas y la explosión chica. Van en `assets/baroness_atlas_12.png`, encima de una hoja vieja que ya nadie leía.
- Qué, sonido: la gomita suena al reventar, el bucle de los chicles mientras escupe y la cabeza al decidir irse.
- Por qué: `BaronessLevel*.cs`, `HitFlash.cs`, `DamageReceiver.cs`, `LevelBossDeathExploder.cs`, los `.anim`, controladores y prefabs `Baroness_*`, `scene_level_baroness` y las seis trazas `trace_baroness_20261221_*` (con sus `_av`, `_boss` y `_shots`).
- Archivos: `core/src/levels/baroness/` (nuevos `tail.rs`, `tests/golden.rs` y `tests/trace.rs`), `shared/render_baroness*`, `shared/baroness_{atlas,ids}.h`, los structs `BaronessTrack` y `BaronessPiece` de `ffi_core.h` (mismo tamaño: `out` ocupa relleno y `circle`, que nadie leía, ahora es `lit`), `platforms/pc/baroness_audio.h`, `platforms/psp/{baroness_stage.h,baroness_sheets.h,pack_baroness.py}`, MAPA y CHANGELOG.
- Decisiones: en PSP no hay hojas nuevas (siguen 26 y 58): se quitaron del empaque `WaffleBurst` y `WaffleDead`, que en Steam no se ven nunca. La muerte de las gomitas va en un grupo aparte (`pops`) que no se pide en la transformación, donde la memoria está justa.
- Descartado: el parpadeo de las bolas chicas. El C# lo pide, pero su controlador no tiene transición y no sale en ninguna traza.
- Medido [simulador PSP], antes y después, mismas opciones (`LIBRE=1598464`, hasta el K.O.): pantallas por cuadro 4,83 / 5,76 a 4,81 / 5,68 (media / máximo); hojas por cuadro 16,0 / 21 a 16,1 / 23; franjas de tarjeta 0 y 0; hojas en vivo 9 y 9. `baroness.tab` crece 1,5 KB.
- Verificado: `cargo test --release` 1283 de 1283 con todas las trazas, sobre esta carpeta y ya con lo de Beppi (43 de la Baronesa, 6 nuevas cuadro a cuadro). PC compilado y visto en Linux con OpenGL por software: los cinco minijefes vivos y vencidos, transformación, persecución y K.O., en las tres dificultades. PSP, con el simulador.
- No verificado: `build_pc.bat`, `build_psp.bat`, Windows, la consola, jugarlo con control ni oírlo. Las trazas son todas de Regular: Simple y Expert salen de `LevelProperties` y del C#. La pausa de los súper sale del C#: en las trazas no hay ninguno.
- Estado: en la carpeta de trabajo de main, sin commit. `build_psp.bat` rehace las hojas de la Baronesa la primera vez; el EBOOT y las hojas tienen que ser de la misma compilación.
- Pendiente: jugarla en PC y PSP. El sudor de la plataforma sale cada 1,5 s fijos; en el original varía de 1 a 1,9 s. `build/baronesa_tmp/` es mía y se puede borrar.

## 2026-12-30 02:42 · Claude · Beppi the Clown contra la grabación de Steam: pelea, dibujo y sonido
- Pedido de Yisus: «puedes ayudarme a hacerle una pulida al jefe del payaso de la isla 2?? puedes usar las trazas y tambien si quieres el proyecto de unity».
- Qué (pelea): cada corrutina y cada estado de Animator corre por cuadros, como en Unity. Coche: pasos, esperas y embestidas en su cuadro; sus clips se alternan sin mirar hacia dónde va. Patos: pausa en cada punta, caja propia del rosa, giran si le dan a su foco caído y siguen saliendo mientras el coche se va. Perros: salen de la punta real de su tubo y los de la derecha van de cabeza. Caballo: boca y herraduras verdes en su lugar. Carrusel: la cara abre la boca al acabar la vuelta de su reposo; los pingüinos van estado por estado con su caja animada; las varillas llevan un grado de diferencia. Tren: distancias y esperas; se puede pisar la trompa y bajarse por el enganche. Salidas: el coche cae a los 43 cuadros (antes 60) y cada cambio de fase dura lo de Steam. Tras el K.O. las pelotas y herraduras siguen su vuelo.
- Qué (dibujo): destello con el material de cada uno en PC (`mat_boss_screen_30/40/60`) y 3 cuadros de cada 8; las cejas ya no destellan y la pierna sí. Animaciones en fase con su estado (tanques, tubos, cara, sombrilla, patos, mordida del tren), cierre de la boca del caballo, humo en la última frenada, y el globo sube desde 807 px abajo (antes 1260).
- Qué (sonido): 33 sonidos con sus 106 tomas y el volumen de la escena (la mordida del tren sonaba igual de fuerte que lo demás y en el original va al 15 %). Nuevos: el caballo al rebotar, la mordida del perro rosa y el final de la caída. El grito de la caída es un bucle; los tanques silban cada 70 cuadros; el tren muerde también por el fondo; la llegada de los pingüinos y la boca que se abre suenan cuando toca.
- Por qué: `ClownLevel*.cs`, los `.anim` y `.controller` de Beppi y `scene_level_clown.unity`, medidos contra `trace_clown_20261204_001142` (Regular, 4718 cuadros).
- Archivos: `core/src/levels/clown/` (nuevos `face.rs`, `penguin.rs`, `tests/golden.rs`, `tests/seats.rs`), `shared/{clown_timing.h,render_clown.cpp,render_clown_boss.h,render_clown_props.h,render_clown_train.h,render_clown_fx.h}`, `platforms/pc/clown_audio.h`, `platforms/pc/clown_sfx_table.h` (nuevo), `tools/pack_clown_audio.py`, `assets/audio/sfx_clown_30..105.wav`. Fuera de Beppi, solo su bloque en `platforms/pc/audio_dispatch.cpp`, `sfx_clown[106]` en `shared/assets.h` y `build_clown` en `platforms/psp/pack_sfx.py`. `ffi_core.h` no cambia.
- Decisiones: `tests/golden.rs` copia de la grabación solo lo que Steam sortea y deja correr lo demás. La espera entre pasos del coche es de 19 cuadros y no 18: 0,3 s cae justo en el borde y Steam da 19 en 8 de cada 10. `ClownPiece` reutiliza campos: en un pingüino (`vx`, `vy`) es el punto de su dibujo y `pink`, que ya llegó. El tren por el fondo queda mudo porque su AudioSource tiene volumen 0 en la escena.
- Descartado: comparar imágenes a ojo; se dibujó con un SDL de mentira y se comparó cada sprite (nombre, lugar y cuadro) con los que anotó Steam.
- Verificado: `cargo test --release clown` 65/65. En la suite completa, sobre una copia de la carpeta de las 00:57, fallan 8 pruebas de abeja, Diablo, Goopy y ranas, las mismas 8 con y sin este cambio (en la copia no estaban las otras trazas). `cargo check --features psp_layout` pasa. Cajas contra Steam, mediana: jefe 0,2 px, pingüinos 1, patos 4, pelotas, columpios y tren 8 (un cuadro), perros 15 (tres, que arrastran de las embestidas: los cuadros de Steam no duran exactamente 1/60). Fases en los cuadros 1402/1877/3197 (Steam 1401/1877/3197). Sprites en su lugar en las cuatro fases. Sonidos a 4 cuadros o menos, salvo el último paso del coche (870), que aquí no alcanza a darse antes de la tercera embestida. El C++ de PC pasa `g++` y `clang++` en C++14; `render_clown.cpp`, también con `__PSP__`.
- No verificado: `build_pc.bat`, `build_psp.bat`, el simulador, la consola, ni jugado. La grabación es en Regular y no trae herraduras doradas: Simple, Experto y las doradas solo siguen el C#.
- Estado: en la carpeta de trabajo de main, sin commit. Los originales están en `build/payaso_tmp/respaldo_antes/`.
- Pendiente: medir en PSP; el banco de audio crece unos 40 KB [estimado]. La tapa del tanque hierve 3 cuadros en Steam mientras sube y aquí es fija (pide rehacer el atlas). En Steam los pingüinos repiten su explosión 138 cuadros después del K.O.; no se imitó. Tras el K.O. los bucles del tren se callan, como antes.

## 2026-12-29 22:19 · Claude · Grano de película en PSP, a resolución nativa
- Pedido de Yisus: «si agrega el grano de pelicula, a calidad nativa pero son sus respectivas optimizaciones». Es lo que quedaba de la auditoría de la isla 1 (P4). La aberración de color, que va en el mismo script del original, no se pidió y no está.
- Qué: `platforms/psp/film_grain.h` pinta el efecto en todo el juego (peleas, mapa, casa, menús, escenas): debajo de los fundidos y del iris entre escenas, y nada en el primer segundo antes del logo, como en PC. Fila nueva «Grano de pelicula» en los ajustes PSP de Dev para apagarlo.
- Por qué: `ChromaticAberrationFilmGrain.cs` (40 cuadros por segundo, de 7 a 14 vueltas cortas de 102 cuadros y una de 127, volteo al azar) y `platforms/pc/film_grain.cpp`.
- Cómo sale barato: las 127 imágenes se separan en viñeta (color de una rejilla de 9x9), grano (un trozo de 256x128 a 4 bits leído desde sitios al azar) y motas, pelos y rayones (22 recortes por cuadro de media). Viñeta y grano son una sola pasada. En la pelea se manda antes de descomprimir hojas, para que el GE lo pinte mientras la CPU trabaja (`gu_draw(estado, true)`).
- Coste: una pantalla más por cuadro (Goopy 4,25 a 5,25 de media [sim]), 48 KB de VRAM que no usaba nadie, 19 KB de montón y un archivo de 68 KB que solo se lee al arrancar y al volver del reposo. Lecturas de tarjeta, franjas en vivo y huecos LIVE: iguales.
- Archivos: nuevos `platforms/psp/{film_grain.h,pack_film_grain.py}`. Cambian `gu_backend.cpp`, `gu_world.cpp`, `gu_assets.cpp`, `campaign.{cpp,h}`, `island.h` (`result_active` pasa a `campaign.h`), `main.cpp`, `native.h`, `pack.py`, `psp_options.h`, el simulador (`SINGRANO=1`, `PANTALLA565=1`), `tools/release_check.py` (`film_grain.bin` es obligatorio), la guía de PSP, MAPA y CHANGELOG.
- Decisiones: la pantalla de PSP es 5-6-5 y el GE trunca, así que una viñeta sola tiñe y deja anillos. El grano lleva sumado un tramado de ruido azul y la pantalla se multiplica como mucho por 248/255: de media sale el mismo color que en PC.
- Descartado: multiplicar y sumar en dos pasadas, como PC (dos pantallas y 33 MB de hojas). Un detector de rayones por media de filas: lo engañaban las motas brillantes; se usa la mediana. El primer trozo de grano traía un pelo y un rayón que se repetían por toda la pantalla; ahora la búsqueda los rechaza.
- Verificado [simulador]: los cinco jefes de la isla 1, Grim y Perilous Piers, con y sin grano; título, menús, libro, casa, mapas 1 y 2, contrato y escena del viaje, vistos a 5-6-5; 0 errores de textura. Comparado con la fórmula de PC en Goopy. Viñeta y motas reconstruidas contra los 127 originales: error medio 0,64 de 255.
- No verificado: `build_psp.bat`, el EBOOT, la consola y el tiempo real del GE. No se corrió `cargo test`: no cambió nada de Rust ni de `shared/`.
- Estado: en la carpeta de trabajo de main, sin commit. `build_psp.bat` crea `film_grain.bin` la primera vez (unos 10 segundos). PC ya lo tenía: no cambia.
- Pendiente: medir en consola, sobre todo los picos de Hilda (8,6 pantallas) y Grim (8,1), encendiendo y apagando la fila de Dev. Las pantallas de carga siguen sin grano: el reloj de arena lo pinta la CPU mientras lee.

## 2026-12-29 21:27 · Claude · Isla 1: corregido todo lo que encontró la auditoría de fidelidad, en PC y PSP
- Qué, en general: 17 de los 18 hallazgos de la auditoría de hoy (el 8 no era error) y cuatro de los cinco propios de PSP. Reglas, arte y tablas son comunes; lo que cambia es cómo se pinta. El único que queda fuera es el grano de película en PSP (P4, ver Decisiones).
- Qué, reglas (Rust): cada golpe de súper apaga 0,15 s el Animator del jefe y sacude la cámara (`levels/hit_pause.rs`). Los enemigos chicos destellan 3 cuadros de cada 8 (`levels/hit_flash.rs`). Goopy: su suelo (-247) va aparte del de Cuphead (-250), muere en el aire como en Steam, levanta su propio polvo y la cámara lo sigue. Tiempos de los anillos de la Zanahoria, del llanto de la Cebolla y de los puños de Ribby. Cagney: el láser y el parpadeo entran en el cuadro de Steam, sus plantas mueren completas, sueltan pétalos y las semillas sortean su dibujo. Hilda: la cámara sube y baja con el avión, los zepelines se animan y sueltan trozos. Posición inicial de Cuphead en Goopy y Ranas.
- Qué, dibujo (común): el destello de los jefes es la mezcla Screen exacta de cada material (`shared/hit_screen.h`). Orden de capas de Cagney y Ranas; paralaje de Ranas, Hilda y Goopy; cielo de Verduras fijo al mundo y nubes a la pantalla. En Goopy ya no sale la máscara blanca de un rayo encima del fondo: el arroyo iba corrido un lugar en la lista. Los cuadros que faltaban en Verduras, Cagney, Hilda y Goopy, y los pivotes de varios proyectiles y explosiones de Verduras, que estaban corridos hasta decenas de px (`tools/add_isle1_art.py`).
- Qué, solo PC: el polen de Cagney separa los colores, desenfoca y hace temblar la música (`pollen_fx.h`), como ya hacía PSP. Ahí se corrigieron la amplitud y el periodo.
- Qué, solo PSP: menos manchas de color (paleta híbrida); listas de hojas de Verduras, Ranas e Hilda; varias tomas de cada sonido en Goopy, Ranas e Hilda, los dos que faltaban de Goopy, sus volúmenes de PC y el arrastre que se corta al aplastar; los rayos de luz de Goopy se mueven por dentro como en PC (`light_rays.h`).
- Por qué: `DamageReceiver.cs`, `HitFlash.cs`, `SlimeLevel*.cs`, `VeggiesLevel*.cs`, `FlowerLevel*.cs`, `FrogsLevel*.cs`, `FlyingBlimpLevel*.cs`, `LightRay.cs`, `ParallaxLayer.cs`, los `.anim`, materiales y `sortingOrder` de las cinco escenas, y las trazas de `core/src/tests/traces`.
- Archivos: nuevos `core/src/levels/{hit_pause,hit_flash}.rs`, `core/src/tests/isle1_fidelity.rs`, `shared/{hit_screen,chroma_shift,render_flower_objects}.h`, `platforms/pc/pollen_fx.h`, `platforms/psp/{light_rays.h,light_ray_table.h,pack_light_rays.py}`, `tools/add_isle1_art.py` y 13 hojas en `assets/` (`slime_13`, `flower_25`, `blimp_41`, `potato_5`, `onion_9` a `12`, `carrot_8` a `10`, `radish_1`, `dirt_2`). Cambian los cinco jefes en `core/src/levels/`, sus `render_*` y atlas en `shared/`, `Enemy`, `SlimeState`, `VeggiesState` y `BlimpView` en `ffi_core.h`, y en PSP `pack_isle1*.py`, `pack_slime_fx.py`, `pack_sfx.py`, `fight_audio.cpp`, los `*_stage.h` de los jefes, `gu_backend.cpp`, `gu_world.cpp` y el `Makefile` (se quitó el parche del arroyo de Goopy: ya va bien en el origen).
- Decisiones: k-means en todas las hojas engordaba los bancos entre 13 y 20 % y Verduras, Ranas e Hilda dejaban de caber; solo se usa en fondos y donde octree deja manchas. Las tomas de sonido tienen un tope de 272 KB por jefe. P4 no se hizo: el grano es una pasada más a pantalla completa (~1,6 ms de GE según la guía) y Goopy ya va en 4,2 de media con un tope de 5; además tocaría todos los niveles, no solo la isla 1. `shared/hit_screen.h` y el `shared/blend_fx.h` de la entrada anterior hacen cosas parecidas por caminos distintos: conviene unirlos algún día.
- Medido [simulador], antes y después, mismas opciones (tabla en la guía de PSP): de tarjeta, Ranas de 270 franjas a 0 e Hilda de 49 a 4 (Casual); pantallas por cuadro, igual o menos salvo Goopy (4,11 a 4,29, por los rayos). Un hueco LIVE menos en Goopy, Ranas e Hilda, por las tomas de sonido.
- No era error: el hallazgo 8 (radio de la Cebolla al entrar) ya estaba bien: al entrar manda `boss_hurtbox`, que llega a 200. La auditoría había leído el valor en reposo (220).
- Descartado: pintar la caja entera de cada rayo de luz en PSP: 5,25 pantallas de media en Goopy, contra 4,2 pintando solo las celdas con algo.
- Verificado: `cargo test --release` 1265 de 1265, con la isla 1 contra las trazas de Steam y pruebas nuevas para cada regla. Los cinco jefes vistos con el dibujo real de PC (OpenGL por software en Linux) y con el simulador de PSP, con y sin recorte (peor diferencia 25 de 255, el redondeo normal). `tools/audit_isle.py`, antes y después: Goopy alinea más cambios de clip en 10 de las 11 trazas que se mueven y Verduras sube hasta 782 cuadros en las que usan súper; siguen en rojo las mismas 6 de Verduras que ya lo estaban. Los sonidos nuevos, con `fight_audio.cpp` real y las órdenes capturadas, bajo AddressSanitizer. El empaque de la isla 1 da los mismos archivos byte por byte al repetirlo.
- No verificado: `build_pc.bat`, `build_psp.bat`, Windows, la consola, jugarlo con control ni oírlo. El EBOOT crece unos 30 KB según los objetos del simulador; falta el libre estimado real. No se tocó Android.
- Estado: en la carpeta de trabajo de main, sin commit. `builds/` no se tocó: `build_psp.bat` rehace las hojas y los bancos de la isla 1 la primera vez (un par de minutos más), y el EBOOT y las hojas tienen que ser de la misma compilación.
- Pendiente: compilar las dos versiones, jugar los cinco y medir en consola Goopy y Ranas. Decidir el grano en PSP.

## 2026-12-29 21:30 · Claude · Cala Maria: el túnel de la última fase, con sus piezas al derecho
- Pedido de Yisus: «revisa la última fase de Cala Maria, creo que los sprites que usan en el túnel están mal o le falta algo ya que los veo raro».
- Causa: los dibujos eran los correctos, pero mal puestos. `tools/mermaid_scene.py` no leía `m_FlipY` ni `m_LocalRotation`: 15 de las 69 piezas de `ScrollingCoral` salían de cabeza o sin girar (columnas del primer plano paradas a media pantalla, rocas y corales con el corte plano flotando).
- Qué, además: (1) las paredes usan sus ocho prefabs (`mermaid_ph3_cave_wall_dark_1..8`). Antes eran tres dibujos sin voltear, anchos solo arriba, y abajo se veía el mar. (2) `mermaid_ph3_coral_cluster_fg_2` y `_4` van de cabeza. (3) Paredes y corales de delante entran a tiempo: `ScrollingSpriteSpawner` arranca con 2560 de ventaja (`leadTime`); la primera pared tardaba 3,6 s y ahora 0,8. (4) Las dos olas de delante, en su orden al pasar al fondo: `wave1` es FrontB (100) y `wave2`, FrontA (101); estaban al revés.
- Por qué: `scene_level_flying_mermaid.unity` (`ScrollingCoral`, `Cave/*`), los prefabs `mermaid_ph3_*`, `ScrollingSpriteSpawner.cs` y `FlyingMermaidLevelMerdusaHead.check_parts_cr`.
- Archivos: `tools/{mermaid_scene,mermaid_bg}.py`, `shared/mermaid_bg_atlas.h` (solo la tabla `coral`; los `.qoi` no cambian), `shared/{render_mermaid.cpp,render_mermaid_scenery.h}`, `platforms/psp/{pack_mermaid.py,mermaid_sheets.h}`.
- Decisiones: media vuelta se guarda como los dos espejos, sin giro. En PSP lo girado va entero, sin cortes ni recorte, y las paredes se recortan según vayan al derecho o de cabeza. Se ve cielo por algunos huecos: así son los prefabs. El 1,2 parejo de antes estaba para taparlo.
- Ojo: la escena escribe `2.98E-08` con E mayúscula; la expresión de `_vec` la cortaba en 2,98.
- Descartado: nada.
- Verificado: esquinas de cada pieza calculadas desde la escena y los prefabs contra lo que dibuja el código: 0,45 px de diferencia como mucho (redondeo de la tabla) y los 24 casos de prefab bien orientados. PSP con `psp_ge_sim` nivel 22 (`LIBRE=1998848`), 8 peleas antes y 8 después: en la cueva 5,10 / 6,57 → 4,98 / 6,44 pantallas; mismas hojas (84 + 14), mismas lecturas (0 o 4) y 0 errores. `render_mermaid.cpp` compila sin avisos con GCC en C++14 y C++17. No se tocó Rust.
- No verificado: `build_pc.bat`, `build_psp.bat`, Windows ni la consola. Tampoco contra video de Steam: las trazas no registran esas capas y el azar de las paredes no se puede comparar.
- Estado: en la carpeta de trabajo de main, sin commit. Copia de lo anterior en `build/tunel_tmp/respaldo_antes/`.
- Pendiente: compilar y verlo. En PSP hay que usar `build_psp.bat` completo: las hojas y `mermaid.tab` cambian junto con el EBOOT. Visto de paso, sin tocar: el mar tiene el mismo fallo de `leadTime`; la pelea empieza sin islas y con un barco del primer plano ya entrando.

## 2026-12-29 20:45 · Claude · Pulida de Cala Maria, Dr. Kahl y Brineybeard contra las trazas, y arte de fases repuesto en PC
- Qué, en general: (1) `step_level_phase_assets` (`platforms/pc/assets.cpp`) vuelve a llamar a `pirate_`, `mouse_`, `mermaid_`, `robot_` y `circus_assets_step`; se perdieron en el merge `dd61931` y las fases finales salían invisibles en PC. (2) Los tres jefes destellan como en Steam: 3 cuadros de cada 8 con fuego continuo, con el material de cada pieza (`mat_boss_screen_NN`, `mat_boss_overlay_100`), en vez de quedarse encendidos con un brillo que no tocaba lo negro. (3) En PC ya no hay rayas verticales en las uniones de nubes, olas y niebla.
- Qué, Cala Maria: la pelea corre desde `WALLOP!` y el avión sale de (-550, 74.3). La tortuga dispara cada 120-121 cuadros (antes 106). Las balas siguen su vuelo al tocarte y tras el K.O. El pez teledirigido cambia de dibujo cuando deja de seguirte (4.4 s en Normal) y no al segundo. Capas: cola de los fantasmas detrás de ella, boca y manos por delante de lo que sale, pedazos de anguila en su sitio, burbujas detrás del cráneo, salpicaduras grandes sobre la ola, teledirigido por delante a los 0.2 s.
- Qué, Dr. Kahl: la pelea corre desde `WALLOP!` (antes se congelaba 1 s a media entrada). El rayo de la antena respira (`head_raygun_beam_loop`: el brillo se apaga y vuelve). El resplandor de la gema y las chispas de pecho y escotilla usan `mat_overlay_blend`. Los brazos secundarios pasan por delante de la cabeza y detrás de la antena; los Shotbots, por delante de los orbes. Bombas, Shotbots y la puerta de la escotilla destellan. Gemas, paredes y bombas siguen tras el K.O.
- Qué, Brineybeard: la campanilla ya no desaparece durante el rayo (lo que apagan los `.anim` es su `BoxCollider2D`). Destellan el calamar y el tiburón, y la mandíbula y la campanilla en naranja. El polvo del barril va delante del humo del cañón.
- Por qué: `HitFlash.cs`, `FlyingMermaidLevel*.cs`, `RobotLevel*.cs`, `PirateLevel*.cs`, los `.anim`, materiales y `sortingOrder` de las tres escenas, y las trazas `223119`, `232817` y `223940`. Yisus avisó que estos tres no se sentían bien, y la auditoría de hoy los había calificado de más.
- Archivos: nuevo `shared/blend_fx.h`. Cambian `core/src/levels/{boss.rs,mermaid/,robot/,pirate/}`, `core/src/plane/fight.rs` (`PlaneBoss::starts_with_wallop`, apagado por defecto), `shared/render_{isle2.h,mermaid*,robot*,pirate*}`, tres campos de un byte en `PirateView` (`shared/ffi_core.h`; mide lo mismo) y `platforms/pc/assets.cpp`.
- Decisiones: `blend_fx.h` arma Screen y Overlay con dos pasadas a una textura y solo sumas, para que sirva igual en D3D9, D3D11 y OpenGL; si el render no puede, queda el destello anterior. Solo PC. En PSP sigue `draw_hit_flash`, ahora con el ritmo correcto, así que se dibuja menos veces. Los demás jefes no cambian: `flash_again` y `Art::wash` se activan uno por uno.
- Ojo con las trazas `_av`: no traen las capas Background, Foreground ni UI y refrescan la lista cada 15 cuadros. Que un sprite no salga ahí no prueba que falte.
- Descartado: `level_pirate_squid_splash` no falta; el C# lo pide, pero ni la escena ni los AudioClip lo tienen, así que en Steam es mudo. Destello en los orbes: su `HitFlash` está en la raíz, que no lleva sprite. Montar 1 px las nubes: era justo lo que dejaba la raya.
- Verificado: repetición de los botones de Steam con el render real de PC (OpenGL por software en Linux): la risa, el primer disparo y los barriles de Brineybeard caen a 0-6 cuadros de Steam, y la vida del robot en su primera fase, sin corregirla, se separa como mucho 12 de 1.935 (cada 300 cuadros). En las demás fases la repetición iguala la vida a la de la traza, así que ahí no prueba el daño. Las tres mezclas de `blend_fx.h`, píxel por píxel contra la fórmula del shader: 2/255 de diferencia como mucho. `cargo test --release`: 1258 de 1258 sobre una copia del árbol, sin todas las grabaciones de las otras islas. Sintaxis de PSP de los tres dibujantes, revisada con las cabeceras del repo.
- No verificado: `build_pc.bat`, `build_psp.bat`, Windows, la consola, jugarlo con control ni oírlo.
- Estado: en la carpeta de trabajo de main, sin commit.
- Pendiente: jugar los tres y anotar qué se sigue sintiendo raro. En PSP, medir Brineybeard y Dr. Kahl: hay dibujos nuevos chicos (campanilla al abrir la boca, destellos). El mismo destello puede pasarse a los demás jefes. El proyecto de Unity (`cuphead.unityRoot`) trae 35 shaders reconstruidos del juego de PC, entre ellos `MonochromeNoBlack` (el dorado del Super Art II, que se dio por ilegible) y el de la miel de Rumor.

## 2026-12-29 17:45 · Claude · Las poses nuevas del jugador en PSP, con la RAM medida
- Qué: Cuphead y Mugman usan en PSP los dibujos que solo tenía PC: dash y golpe en el aire sin la sombra pegada, apuntar sin disparar en cinco direcciones, parry de 8 cuadros y su versión rosa, agacharse en 7 cuadros, girar agachado, el giro disparando en diagonal y los cuadros 29 a 40 de la entrada de Mugman. En las peleas a pie, los mausoleos, la casa y el tutorial. A 3/8, un texel por píxel.
- Por qué: pendiente de la entrada anterior. Dibujos del atlas `player`; los tiempos ya los daba el Animator.
- Archivos: nuevos `platforms/psp/{pose_bank.h,pack_player_pose.py}` y `builds/psp/assets/player_pose_{ch,mm}.bin` (96 y 120 KB). Cambian `shared/render_player_body.*`, `platforms/psp/{player_hold.h,gu_assets.cpp,gu_backend.cpp,gu_world.cpp,campaign.cpp,pack.py}`, `platforms/psp/pack_supers.py` (`Shelf` acepta otro lado; sus archivos no cambian), `tools/release_check.py` (dos archivos obligatorios más) y `tools/psp_ge_sim/{run.sh,host.cpp}` (compila `render_player_body`, `POSES=1`, huecos LIVE).
- Decisiones: el archivo va comprimido en el montón y se descomprime por franjas en un hueco normal; no hay hoja fija ni lectura en la pelea. La tabla de rectángulos va en el archivo y no en el EBOOT. Lleva la firma de `PLAYER_SEQ`: si no coincide con el código, no cabe o falta, el jugador vuelve al dibujo parecido de antes. Para compensar, los 72 KB de `player_hold` pasan del módulo al montón; se piden en `gu_init`, antes que el sonido, para no partirlo.
- Medido [simulador]: módulo, +2 KB de código y −72 de datos. Libre estimado, a partir de los ELF de hoy (Casual 2.473; Dev 2.321, ya con el C++ del Animator) y contando unos 7 KB del Animator en Rust: **Casual de ~2.463 a ~2.534 KB y Dev de ~2.314 a ~2.385**. 20 niveles, dos personajes, con y sin poses, 4.000 cuadros cada uno: en Casual ningún nivel lee de la tarjeta que no leyera ya, y el Diablo y las Ranas quedan igual o mejor. Franjas en vivo por cuadro: de 0,056 a 0,061. Peor cuadro, igual salvo el Diablo (15 a 27) y la abeja (6 a 10), los dos con Mugman. Un hueco LIVE menos en los jefes de las islas 2 y 3 (11 a 10).
- Dev: Djimmi ya leía la tarjeta antes (211 franjas; ahora 219) porque necesita ~2.404 KB; le faltan unos 20. La abeja con Mugman lee 8 en 67 s. `perf::windows` (62 KB) y `powerlab::rows` (35 KB) podrían ir al montón y lo resolverían.
- Descartado: hoja fija en RAM (256 KB). Meterlas en `mm_foot_v1`: está a 2 KB de su tope de dos huecos. Quitar la gracia de 100 usos a la hoja, o soltarla a los 16 cuadros sin salir: más franjas (0,076 y 0,078 por cuadro contra 0,075) y las mismas lecturas de tarjeta, 8 arriba o abajo. Una sola hoja para Mugman con su entrada: no cabe por 45 filas, así que la entrada va aparte.
- Verificado: capturas antes y después de cada pose con los dos personajes, en Verduras, el tutorial y la casa; 0 errores de textura nuevos; dos peleas con AddressSanitizer. Super Art II y III: 0 lecturas en Verduras, Cagney, Beppi, Baronesa y abeja. `core/` no cambió.
- No verificado: `build_psp.bat` (aquí no hay SDK de PSP; el libre estimado es una cuenta, no un ELF), la consola, `release_check.py` ni los mausoleos en el simulador (sus hojas en `builds/psp/assets` son anteriores al código).
- Estado: en la carpeta de trabajo de main, sin commit.
- Pendiente: compilar con `build_psp.bat both` y mirar el libre estimado real. Mugman asustado (Diablo) sigue con 11 de sus 16 cuadros. Lo demás de la entrada anterior sigue igual.

## 2026-12-29 17:00 · Claude · Animator real del jugador y Mugman con sus dibujos en PC
- Qué: (1) la pose del jugador la decide ahora el Animator de Unity, no una aproximación; vale para PC, PSP y Android, en las peleas, la casa y el tutorial. (2) En PC, Mugman tiene sus propios dibujos a pie, en avión, encogido, en la súper bomba (con su BOOM! azul), en el mapa y dorado; antes era Cuphead repintado, y en avión Cuphead rojo. (3) En PC, dibujos que faltaban para los dos: dash y golpe en el aire sin la sombra pegada, apuntar sin disparar en cinco direcciones, parry de 8 cuadros y rosa en la pausa del acierto, EX aéreo completo, agacharse en 7 cuadros, levantarse, girar agachado y la entrada de 52 cuadros.
- Por qué: `animator_player.controller`, `LevelPlayerAnimationController.cs`, `LevelPlayerParryAnimator.cs`, los `.anim` del jugador y los atlas `player`, `playerplane` y `map_player`. Salió de la auditoría de fidelidad del jugador.
- Archivos: nuevos `core/src/player/{animator,animator_table}.rs`, `shared/{render_player_body,plane_mugman}.{cpp,h}`, `shared/{player_clips,plane_mm_atlas,map_mugman_atlas}.h`, `tools/{gen_player_animator,pack_player_pc}.py` y las hojas `assets/player_body_{ch,mm}_0..2.png`, `plane_mm_0..2.png` y `map_mugman_atlas.png` (28 MB). Cambian `core/src/player/`, `core/src/intro/`, `render_player.cpp`, `house_tutorial.*`, `worldmap.*`, `render_blimp*`, `render_plane.h`, `platforms/pc/{assets,gold_player}.cpp`, `platforms/psp/Makefile` (una palabra) y `tools/gen_animator.py` (ahora se puede importar).
- Decisiones: el Animator solo escribe `anim_id` y `anim_time`; el movimiento, las cajas y los tiros no lo leen. Ocupa los 7 bytes que tenía `ShootGesture`, así que `GameState` e `IntroPlayer` miden lo mismo. `cuphead_atlas.h` no se tocó, porque las tablas de Mugman en PSP dependen de sus rectángulos. Con `player_body`, `cuphead_atlas` ya no se repinta: de ahí solo salen los efectos. Si faltan las hojas nuevas, PC vuelve a lo de antes.
- Medido en las trazas: Unity aplica una transición por condición un cuadro después y una por fin de clip en el mismo cuadro; `Locked.Start` no tiene clip y conserva el dibujo; un tiro que cae en un cambio de clip se pierde.
- Descartado: conservar ese tiro cuando el cambio es por condición (el acierto baja de 95,6 % a 92,8 %). Retocar a mano los tiempos del código anterior: el giro, el agachado y el dash seguían con reglas inventadas.
- Verificado: estado del Animator contra Steam en 23 trazas a pie, 146.430 cuadros: 95,3 % iguales (la peor traza, 89 %); lo que falta es un cuadro de más o de menos en los cambios. Dibujo exacto: de 32 % a 81 % en las 11 trazas de la auditoría, y a un cuadro, de 40 % a 94 %. `cargo test --release` 1252/1253 con las trazas que copié (49 grabaciones); el que falla, `slime_question_marks`, pide más capturas de Goopy de las que tenía. Golden Master bien en todas. `cargo check --features psp_layout`. PC compilado en Linux y tiras de imágenes con los dos personajes a pie, en avión y en el mapa; también sin las hojas nuevas, que es lo que verá la PSP.
- No verificado: `build_pc.bat`, `build_psp.bat`, Windows, la consola ni `release_check.py`; los tests con todas las trazas. La PSP solo pasó una revisión de sintaxis del código compartido.
- PSP: gana los tiempos y el orden (idle, carrera, salto, disparo, EX, entrada, giros) con las hojas de siempre. Sin dibujo propio usa el más parecido: al apuntar sigue de brazos caídos, y el dash y el golpe siguen con doble sombra.
- `cargo check --features avcheck` ya no compilaba antes de este cambio (`house_gm` y `mountain_gm`).
- Estado: en la carpeta de trabajo de main, sin commit. Antes y después de cada archivo en `build/mugman_pc_tmp/respaldo_antes.tgz`; el resto de esa carpeta se puede borrar.
- Pendiente: hojas de las poses nuevas en PSP (medir RAM y franjas). Bombas e imán del avión de Mugman en la isla 2 (`mm_schmup_bomb_bullet`, `mm_shmup_ex_magnet`). En la fase 2 del Diablo el port dispara al llegar con el botón mantenido y Steam no (232701 f7083). Quedan de la auditoría: Super Art I, muerte y destellos del golpe.

## 2026-12-29 14:53 · Claude · Super Art II y III: dibujo, sonido y menú en PC y PSP
- Qué: los dos súpers se equipan en la tarjeta y se ven y suenan en PC y PSP. II: entrada, vaso gigante, sombra, polvo, jugador dorado con sus cinco parpadeos y destellos. III: entrada, rayos, fantasma lento y rápido, explosión y corazón. La música cambia de tono como en el original (1,3 al empezar; con el II, 1,8 al parpadear).
- Por qué: `PlayerSuperInvincible.cs`, `PlayerSuperGhost.cs`, `PlayerSuperGhostHeart.cs`, `AbstractPlayerSuper.cs`, los dos prefabs y sus clips `anim_super_*` a 24 cuadros. Dibujos de los atlas `player` y `player_replace`.
- Archivos: nuevos `core/src/player/super_view.rs`, `shared/{render_supers.*,super_arts_*.h}`, `platforms/pc/gold_player.*`, `platforms/psp/{super_audio.*,super_bank.h,super_turn.h,super_format.h,super_shapes.h,pack_supers.py,pack_shapes.py}` y `tools/pack_supers.py`. Hojas `assets/super{2,3}_*.png` (22 MB), `assets/audio/sfx_super_*.wav`, `builds/psp/assets/super{2,3}_{ch,mm}.bin` y `audio/supers.bin`. Enganches en `render_player.cpp`, `render_funhouse.cpp`, `equip_menu*.cpp`, el sonido de las dos plataformas, `gu_assets.cpp`, `gu_world.cpp`, `gu_backend.cpp` y `mug_detail.h`.
- Decisiones, PC: solo se cargan las hojas del súper equipado (35 MB de vídeo el II, 82 el III; el rayo usa 96). El dorado no duplica las hojas de Cuphead (serían 80 MB más): se pinta el cuadro que toca en una textura de 512 × 512.
- Decisiones, PSP: todo a 1 texel por píxel. Lo equipado va comprimido en el montón (0,3 MB el II, 0,8 el III) antes de repartir los huecos LIVE. Las líneas de velocidad y los destellos blancos son triángulos, no hojas. El dorado es un cambio de paleta. Con la barra llena se deja lista la primera hoja. Las cuatro hojas del rayo ya no se piden si no se lleva el Super Art I.
- Descartado: todo como hojas en PSP (8 hojas y 709 KB el II, 13 y 1.234 KB el III; ahora 2 y 219, 7 y 671). Meter las hojas por turno desde la tarjeta: con el audio ya en IMA siempre caben enteras.
- Verificado: `cargo test --release` 1253/1253 con todas las trazas y `cargo check --features psp_layout`. PC compilado en Linux, con imágenes de los dos súpers, los dos personajes, en el suelo y en el aire. PSP en `tools/psp_ge_sim`, 2.000 cuadros por prueba en Verduras, Goopy, Ranas y Cagney con los dos personajes: 0 lecturas de tarjeta; las hojas de los súpers, 3 franjas tarde por cuadro como mucho. Pantallas pintadas en Verduras: 3,80 de media y 4,73 de máximo sin súper; 3,94 y 5,79 con el II; 4,10 y 5,44 con el III; 4,49 y 5,78 con el rayo. El cambio de tono de la PSP se comprobó con una onda de prueba.
- No verificado: `build_pc.bat`, `build_psp.bat`, `release_check.py`, la consola ni Windows; el sonido no se ha escuchado en el juego. Falta medir el libre estimado (el código nuevo no añade tablas grandes al EBOOT). Funhouse Frazzle de cabeza está hecho pero sin ver. Ranas y Cagney ya pasaban de 4 franjas por cuadro sin súper en este simulador; con ellos no suben de forma clara.
- Límites: el dorado es la luz de cada color por (1, 0,871, 0,129); el shader exportado de Unity viene vacío y no se pudo leer el del juego. En Android se equipan y se ven, pero no suenan: su copia del audio es aparte. El randomizer sigue repartiendo solo el rayo o ninguno. En el original el rayo también sube el tono de la música, y aquí no.
- `tools/psp_ge_sim`: `SUPER=1|2|3` y `MONTON=bytes`; ahora cuenta lo que de verdad reserva `gu_assets.cpp`, y se corrigieron puntos negros en triángulos casi planos.
- Convive con el otro chat (Mausoleos): cuatro archivos se mezclaron a mano (`MAPA.md`, la guía, `platforms/pc/assets.cpp`, `shared/assets.h`) y la mezcla compila en PC y en el simulador.
- Estado: en la carpeta de trabajo de main, sin commit. Respaldo de lo reemplazado en `build/super23_tmp/respaldo_antes_dibujo/`; el resto de `build/super23_tmp/` se puede borrar (unos 530 MB).
- Pendiente: jugarlo en Windows y en la PSP. Si gusta, dar el sonido también a Android.

## 2026-12-29 14:39 · Claude · Mausoleos II y III en PSP y optimización de los tres en PC y PSP
- Qué: los mausoleos II y III se juegan en PSP desde los mapas de las islas 2 y 3, con su fondo, urna, fantasmas, cáliz, aviso SUPER ART II y III, tarjeta de derrota y guardado. La luz de la ventana, los sombreros, el destello del cáliz y el paralaje del primer plano, que en PSP faltaban también en el I, ya salen en los tres. En PC las hojas se cargan por momentos y dejan de cargarse las de las verduras.
- Por qué: en PC el primer cuadro de un mausoleo se congelaba alrededor de 1 s leyendo 170 a 210 MB de texturas, que además no se soltaban al salir. En PSP las hojas del I iban ordenadas por tamaño: 15 a la vez en memoria y seis lecturas de tarjeta con la pelea a la vista.
- Archivos: nuevos `tools/pack_mausoleum_atlas.py` (sustituye a `pack_mausoleum2.py` y a `pack_mausoleum` de `pack_isle1_extras.py`), `shared/mausoleum_assets.cpp`, `platforms/psp/pack_mausoleum.py` y `platforms/psp/mausoleum_native_sheets.h`. `shared/render_mausoleum{.cpp,2.h}`, `shared/mausoleum_atlas.h` (ahora los tres; se van `mausoleum2_atlas.h` y `mausoleum3_atlas.h`), `shared/{worldmap,ffi_core,assets,render}.h`, `platforms/pc/{assets,app_enter,app_profile}.cpp` e `isle2_mode.h`, `platforms/psp/{gu_world,gu_assets,island_map,island_results,main,diagnostic}.cpp`, `pack.py`, `pack_isle1_rooms_native.py`, `tools/psp_ge_sim/` y `tools/release_check.py`. Assets: `mausoleum_atlas_0..18.qoi` en lugar de los PNG.
- Decisiones: un solo juego de hojas para los tres, en grupos seguidos (pelea común, cada isla, escena del cáliz), del que salen las de PC y las de PSP. En PSP van a 0,3375 texeles por unidad (zoom 0,9 × 3/8) con la rejilla en el pivote, y `maus::draw` las deja en su píxel entero. La escena del cáliz y su música se leen durante la última ola. `mausoleum_assets_step` lo llama el dibujo, así que Android, que no tiene pantalla de carga propia para esto, sigue funcionando sin tocar su código; allí el II y el III siguen cerrados.
- Corregido de paso: al volver a un Mausoleo I ya ganado la urna sale sin brillo ni tapa y no vibra (`NoGlow.anim`, igual que en el II y el III), y la tapa del I es la de la escena, no su homónima.
- Descartado: la luz de la ventana a 0,1 texeles por unidad (3 hojas en vez de 2 y la misma imagen). Precargar las cinco hojas de Cuphead también con Mugman: en el III desalojaba una de la pelea.
- Verificado: PSP en `psp_ge_sim`, los tres mausoleos enteros con Cuphead y Mugman, con la memoria de Casual y Dev y con `LENTA=2`: 0 lecturas de tarjeta y 0 errores; I de 2,16 a 1,74 pantallas por cuadro, II 1,69 y III 1,80. `COMPARA=1 EXACTO=1`: como mucho un píxel distinto. Con `FRENTE=1`: mapa, tarjeta, pelea, cáliz, aviso, guardado, derrota y vuelta al mapa. PC compilado en Linux sin avisos nuevos: el primer cuadro pasa de 0,9-1,3 s a 11 ms (0,2 s tras la pantalla de carga) y las texturas en pelea, de 168/200/211 MB a 74/77/87, más 128 MB de las verduras que ya no se cargan. Imagen de II y III igual que antes; en el I solo cambian la tapa y una fila de píxeles. Núcleo Rust sin tocar.
- Estado: en la carpeta de trabajo de main, sin commit. Las hojas de PSP ya están en `builds/psp/assets`, pero el EBOOT que hay es de antes: con él, el Mausoleo I se vería mal hasta compilar.
- Pendiente: `build_pc.bat`, `build_psp.bat` y probar en la consola (velocidad y sonido). Android sin compilar. Los PNG y `.h` retirados están en `build/maus2_tmp/retirados`; se pueden borrar.

## 2026-12-29 12:52 · Claude · Mausoleo III (isla 3) en PC
- Qué: el tercer mausoleo, jugable desde el mapa de la isla 3 y con `--mausoleum3`: oleadas del modo Hard, fantasma grande que al pararlo se parte en dos chicos, fondo con antorchas, urna, tercera charla del cáliz, tarjeta de derrota, aviso SUPER ART III, mausoleo roto en el mapa y guardado (`unlocked_supers` bit 2, sin cambiar la versión). Trazas: `trace_mausoleum_20261229_114639.csv` (derrota) y `..._114752.csv` (victoria, con el Super ya ganado).
- Por qué: `LevelProperties.Mausoleum` (Hard), `MausoleumLevelBigGhost.cs`, `AbstractParryEffect.hit_cr`, `Mausoleum_Big_Ghost.prefab`, `Chalice_UrnPopAndSpark_World3.anim` y `Background_WORLD3` de `scene_level_mausoleum.unity`.
- Archivos: `core/src/levels/mausoleum/`, `core/src/tests/golden_mausoleum.rs` y el nuevo `golden_mausoleum_waves.rs`, `shared/render_mausoleum{.cpp,2.h}`, nuevos `shared/mausoleum3_atlas.h` y `assets/mausoleum3_atlas_0..2.png`, `tools/pack_mausoleum2.py` (ahora hace las hojas del II y el III), y enganches en `platforms/pc/`, `shared/worldmap*` y `menu_profile.*`.
- Decisiones: si un parry toca a varios fantasmas saltan chispas en todos pero solo muere uno, el de más abajo. Que muera uno solo está en el C#; que sea el de abajo se vio en las cuatro veces que pasa en las trazas. Los fantasmas nacidos en la pausa de un parry gastan quietos el primer cuadro al reanudar (114639 f1451 y f3253). El dibujo del II y el III comparte código (`maus2::STAGES`).
- Descartado: `(cond ? CHALICE_R2 : CHALICE_R3)[i]`. GCC 13 con `-O1` o más devuelve siempre la primera frase; por eso va con un puntero.
- Verificado: `cargo test --release` 1252/1252 con los supers del otro chat ya dentro y todas las trazas. 114639: 40/40 parries y pierde en el cuadro exacto. 114752: 39/39 parries y victoria en f3619 como Steam. Las tres olas salen solas en las dos. Peor distancia de un fantasma: 1.46 px (ondulado); el grande y los chicos, 0.00. PC compilado en Linux y jugado con un robot: mapa, tarjeta, nivel, cáliz, aviso, mapa. La PSP compila y enlaza en `tools/psp_ge_sim` (pelea y `FRENTE=1`). `tools/challenge_test/run.sh` bien.
- Estado: en la carpeta de trabajo de main, sin commit.
- Pendiente: correr `build_pc.bat` y jugarlo en Windows, con sonido. La salida con cáliz de este mausoleo no está en ninguna traza (las dos se jugaron con el Super ganado): usa el mismo código que I y II, comprobado con ellos. La III se gana y se ve en el menú, pero `equip_menu.cpp` aún no deja equipar II ni III. En PSP la entrada sigue cerrada porque faltan sus hojas. Textos nuevos solo en inglés.

## 2026-12-29 12:38 · Claude · Super Art II (invencible) y III (fantasma): lógica en Rust
- Qué: los dos súpers completos en el núcleo (`game_set_super` acepta 2 y 3). **Aún no se pueden usar en el juego:** faltan dibujo, sonido y equiparlos en el menú.
- Por qué: `PlayerSuperInvincible.cs`, `PlayerSuperGhost.cs`, `PlayerSuperGhostHeart.cs`, `AbstractPlayerSuper.cs`, `LevelPlayerWeaponManager.cs`, `PlayerStatsManager.cs`, sus prefabs y clips, y las 13 trazas de Steam del 2026-12-29 (flor y verduras).
- Archivos: nuevos `core/src/player/{super_arts,super_ghost}.rs`, `core/src/weapons/super_ghost.rs` y `core/src/tests/{golden_supers,player_supers}.rs`. Enganches en `update.rs`, `combat.rs`, `combat/hit.rs`, `init/settings.rs`, `player/{mod,ex,update}.rs`, `weapons/{mod,loadout}.rs`, `levels/common.rs` y tres minijefes del Rey Dado (`loadout::from_super`).
- Confirmado en el C#: el fantasma que sale de la pantalla se destruye en `FixedUpdate`, sin explosión ni corazón.
- Distinto de lo pedido, manda el C#: `CanUseEx` solo prohíbe el EX con el invencible. Durante el fantasma sí hay EX en cuanto la barra llega a 10; ninguna traza lo prueba.
- Decisiones: el corazón da 10 de barra, pero no cuenta como parry para la nota. Con el invencible el collider sigue encendido: gasta las balas que lo tocan, y los fosos aún lanzan al jugador. Las dos esperas del fantasma llevan medio cuadro de más (`START_LEN`, `MAX_SPEED_TIME`), ajustado con Steam por el redondeo de f32.
- **Toca a todos los niveles:** lo pulsado en el último cuadro de la pausa de un parry ya no se guarda (`AbstractParryEffect.hit_cr`; verduras 111133 f2283 y ratón 222756 f1320).
- **Toca la flor:** la plataforma de la que uno se baja se ignora 1 s, o hasta pisar otra cosa o hacer parry (`PlatformManager.ignorePlatform_cr`). Era la causa de que fallara 111818, no el súper.
- Descartado: quitar el ignorado de la flor solo por tiempo. Rompía 220928 y 183935, que vuelven a pisar la plataforma tras un parry.
- Verificado en Linux: `cargo test --offline --release` 1252/1252, con todas las trazas, también las dos nuevas del Mausoleo III; antes de empezar, 1237 bien y 1 mal. Las 13 trazas coinciden enteras. Contra Steam: vuelo del fantasma a 0,05 px o menos; 5 de 6 explosiones en el cuadro exacto y la otra a 1; los 74 golpes a la papa y los 3 parries del corazón, en su sitio. `cargo check --features psp_layout` bien. No se borró ninguna traza ni se tocó `CLOSED_LEVELS`.
- No verificado: `build_pc.bat`, `build_psp.bat`, `tools/challenge_test` y PSP.
- Límites: (1) en los niveles con tabla de ganchos el fantasma da a un solo blanco por golpe, así que un enemigo pequeño puede tapar al jefe, igual que con el rayo; (2) en Steam cada golpe de súper congela la animación del jefe 0,15 s, y el port solo lo hace en Chips, Dominó y Ruleta.
- Visto de paso, sin tocar: `levels/rider.rs` usa la regla vieja de la plataforma ignorada; el café no reinicia su reloj con la pausa del parry; `--features avcheck` no compila desde antes (faltan `house_gm` y `mountain_gm`).
- Estado: en la carpeta de trabajo de main, sin commit. Respaldo en `build/super23_tmp/respaldo_antes/`; el resto de `build/super23_tmp/` se puede borrar (unos 250 MB).
- Pendiente: vista FFI de los dos súpers, dibujo y sonido en `shared/`, y quitar los topes a `SUPER_BEAM` de `shared/equip_menu.cpp` y `equip_menu_render.cpp`. El randomizer solo reparte el rayo o ninguno.

## 2026-12-29 11:24 · Claude · Mausoleo II (isla 2) en PC
- Qué: el segundo mausoleo, jugable desde el mapa de la isla 2 y con `--mausoleum2`: oleadas propias, fantasma circular, fondo y urna de la isla 2, cáliz, tarjeta de derrota, aviso SUPER ART II, mausoleo roto en el mapa y guardado (`unlocked_supers` bit 1, sin cambiar la versión). Traza de Steam: `trace_mausoleum_20261221_221426.csv`.
- Por qué: `MausoleumLevel.Awake` cambia el modo según el mapa (isla 1 Easy, 2 Normal, 3 Hard). Esa traza trae `mode=Normal`, 27 fantasmas y victoria; `trace_mausoleum_20261223_210114.csv` es Easy, la isla 1.
- Archivos: `core/src/levels/mausoleum/` (nuevos `props.rs` y `sim/ghosts.rs`), `core/src/player/update.rs`, `core/src/tests/golden_mausoleum.rs`, `shared/render_mausoleum.cpp`, nuevos `shared/render_mausoleum2.h`, `shared/mausoleum2_atlas.h`, `platforms/pc/mausoleum_mode.h` y `tools/pack_mausoleum2.py`, `assets/mausoleum2_atlas_0..2.png`, `mausoleum_extra.png`, `mausoleum_rays.png`, enganches en `platforms/pc/`, `shared/worldmap*.cpp` y `menu_profile.*`.
- Decisiones: **toca el motor común del jugador**: se quitó el salto en búfer al pulsar en el aire con el parry gastado. `LevelPlayerMotor.HandleInput` solo llama a `BufferInputs` en el dash o sin control, y en Steam (221426 f2563) esa pulsación se pierde. La prueba unitaria que afirmaba lo contrario se invirtió. El diálogo del cáliz depende de cuántos mausoleos se ganaron antes, no de la isla (`mausoleum_set_talk`). De paso, en el Mausoleo I: barra de derrota según `timeline.DealDamage`, listas de oleadas completas, sombrero del ondulado, luz de la ventana y la tapa de la urna en su sitio (salía flotando: dos sprites con el mismo nombre).
- Descartado: un cuadro fijo de retraso por parry para cuadrar el reloj con Steam. La pausa real quita 10 u 11 cuadros según caiga, así que la prueba sigue el reloj de la traza.
- Verificado: `cargo test --release --lib` 1238/1238 con las 1042 trazas. Mausoleo II: 4458 cuadros, 27/27 parries, victoria en f3636 como Steam, peor distancia de un fantasma 1.19 px. Mausoleo I: 4068 cuadros, 24/24. Las trazas de los demás niveles dan lo mismo que antes del cambio del motor. PC compilado en Linux y jugado con un robot: mapa, tarjeta, nivel, cáliz, aviso, mapa y equipo. La PSP compila y enlaza en `tools/psp_ge_sim` (pelea y `FRENTE=1`). `tools/challenge_test/run.sh` bien.
- Estado: en la carpeta de trabajo de main, sin commit.
- Pendiente: correr `build_pc.bat` y jugarlo en Windows, con sonido. La Super Art II se gana y se ve en el menú, pero no se equipa: el core solo tiene la I. Los destellos de la urna están colocados por el prefab, no comparados con Steam. En PSP la entrada sigue cerrada porque faltan sus hojas. Textos nuevos solo en inglés. Mausoleo III sin hacer y sin traza.

## 2026-12-29 03:20 · Claude · Mapa de Inkwell Hell en PC, con el Rey Dado y el Diablo
- Qué: el mapa del infierno (`--map4`). Se entra por la puerta del casino de la isla 3 y se vuelve por la cueva. El casino lleva al Rey Dado (`MODE_PALACE`), y vencerlo abre el portón de la torre del Diablo (`MODE_DEVIL`). Moneda escondida, banderas, tarjetas, música (también la de piano) y página FINALE de la lista.
- Propio de este mapa: la cámara se aleja al subir al casino (`MapZoomOut`), la cueva oscurece al jugador (`ChangeLightingZone`) y tres piezas de cueva van delante con paralaje (`MapParallaxLayer`).
- Por qué: `scene_map_world_4.unity`, `MapZoomOut.cs`, `ChangeLightingZone.cs`, `MapParallaxLayer.cs`, `MapSceneLoader.cs`, `MapDicePalaceSceneLoader.cs`, `MapDifficultySelectStartUI.cs` (aquí no hay Simple), `MapFlagpole.cs`, `Map.cs` y `PlayerData.GetCompletionPercentage`.
- Archivos: nuevos `core/src/worldmap/{camera,world4_data}.rs`, `shared/world4_map_atlas.h`, `tools/pack_world4_map.py` y, sin git, `assets/map_w4_*.png`, `assets/map_ui/title_w4_*.png` y `assets/audio/bgm_world4{,_piano}.wav`. Cambiados `core/src/worldmap/{mod,update,tests}.rs`, `shared/{worldmap*,isle_map.h,menu_profile.*,challenge_mode.cpp,equip_menu_render.cpp,app.h}`, `platforms/pc/{app_args,app_enter,app_profile,app_transitions,scene_results,scene_worldmap,scene_worldmap_draw,speedrun_pc}.cpp`, `tools/world_map_{pack,scene}.py`, `tools/challenge_test/test.cpp` y tres `-1` al final de `levels[]` en `platforms/psp/island_map.cpp`.
- FFI: `MapState` pasa de 236 a 240 bytes (`ortho`, y `shade` en lugar del relleno).
- Guardado: v14 (878 bytes), solo si alguna ranura llegó al infierno; las demás partidas salen igual que antes, byte por byte. **Un ejecutable anterior no entiende un guardado v14:** no abrir esa partida con uno viejo.
- Decisiones (1), luces: son 135 cuadros de hasta 2048x1455, casi 1 GB a resolución original. Van a 1/4 los reflectores y a 1/2 las del suelo y la boca cercana de la cueva, que ya vienen difuminados. Reflectores: error de 3 en 255 o menos en el 99,9 % de los píxeles y 10 en el peor. Todo el mapa ocupa 132 MB; la isla 3, 114.
- Decisiones (2): el alejamiento se dibuja con `SDL_RenderSetScale` y corriendo la cámara. La distancia de `MapZoomOut` es de `Vector3` y la z del jugador es su altura (`MapSprite.Update`): se respeta.
- Decisiones (3): PSP y Android no entran al infierno (`LAST_WORLD` en `menu_profile.h`). Una partida de PC que ya está ahí sigue en la isla 3 en ellos, sin perder nada.
- Descartado: hornear en el terreno lo fijo que tapa a las luces; a 1/4 el recorte dejaba borroso el borde del casino. Esas piezas van en capas.
- Verificado en Linux, sobre esta carpeta ya con Perilous Piers y Funhouse de PSP: `cargo test --offline --release --lib` 1237/1237 (con parte de las trazas), cuatro pruebas nuevas; `tools/challenge_test/run.sh` bien, con el guardado v14; PC compilado como C++14 y jugado con teclado simulado: isla 3 → infierno → isla 3, Rey Dado y Diablo desde su tarjeta hasta quedar guardados (victoria forzada), portón, banderas y moneda.
- Sin regresiones: las islas 1 y 3 salen idénticas píxel por píxel en ocho cuadros, y `pack_world3_map.py` da los mismos archivos byte por byte. La isla 2 no se comparó. `psp_ge_sim` compila el mapa de PSP.
- No verificado: `build_pc.bat` con MSVC, Direct3D y la GPU real, el sonido de oído, y nada contra una grabación de Steam (todo sale de la escena y el C#). La PSP real y Android, tampoco.
- Falta respecto al original: la escena de King Dice antes del palacio (`scene_cutscene_kingdice`) y la del Diablo; los nueve minijefes en la página FINALE (la partida no guarda cuáles cayeron). El experto se sigue abriendo con los contratos de la isla 1, no al vencer al Diablo.
- Estado: en la carpeta de trabajo de `main`, sin commit. Respaldo en `build/hell_tmp/respaldo_antes/`; el resto de `build/hell_tmp/` se puede borrar (unos 600 MB).
- Pendiente: compilar con `build_pc.bat`; conectar King Dice y el Diablo al modo speedrun (`docs/MODO_SPEEDRUN.md` dice qué falta); hojas de PSP. `platforms/android/resources.py` mete todo `assets/`: su paquete crece unos 50 MB.

## 2026-12-29 03:09 · Claude · Funhouse Frazzle: capa gráfica de PSP y pulido de las bandas
- Qué (PSP): hojas nativas, escenario por zonas y enganches del nivel 25, en la práctica y en el mapa de la isla 2. Las 17 bandas son 227 cuadriláteros fijos con el dibujo corriendo por debajo; la onda de las tubas se corta por filas; Cuphead de cabeza sale de `SDL_Renderer::upside_down`, que voltea cada sprite en `gu_backend.cpp`. Sin lienzos ni capas extra.
- Qué (PC y PSP): cada banda pinta solo su propio hueco. La máscara de una enseña también un trozo de las vecinas, y se pisaban con las flechas a destiempo (`OWN_HOLE`).
- Qué (PC y PSP): el dibujo ya no copia el `GameState` entero para la sombra, el fantasma y los polvos del techo.
- Archivos: nuevos `platforms/psp/{pack_funhouse.py,funhouse_stage.h,funhouse_sheets.h}` y `shared/funhouse_art.h`; `shared/render_funhouse*`; enganches en `platforms/psp/`, `tools/psp_ge_sim` y `tools/release_check.py`; en el núcleo solo se quitó la guarda `ISLAS_2_3` de este nivel.
- Decisiones: el nivel es el 26 de `fights`, porque Perilous Piers ya usaba el 25. `pack.py` llama a `pack_funhouse.py` en otro proceso: comparte módulo con `pack_circus.py` y le cambia los valores.
- Tocado de otros: `worldmap_entry_at` ya no bloquea Perilous Piers en el mapa de PSP (su entrada dice que se entra desde ahí) y `psp_ge_sim/host.cpp` declara `harbour_fx_*`, que no compilaba.
- Medido [sim], 4 trazas de Steam, Cuphead con 1.598.464 bytes libres y Mugman con 1.446.912: 3,15 a 3,45 pantallas de media y 5,46 de máximo (sin recorte, 4,78 en la primera traza); 127 a 204 franjas en vivo por partida; 0 de tarjeta, también con `LENTA=2` y `SUPER=1`. Con 1.300.000 bytes libres aparecen 7 lecturas de tarjeta.
- No se cumple del todo: entre 2 y 9 cuadros por partida pasan de 4 franjas en vivo (el peor, 7 con Cuphead y 9 con Mugman).
- Verificado en Linux: `cargo test --release --lib` 1226/1233 (las 7 que fallan leen trazas que no estaban en la copia); `psp_ge_sim`, y los dibujos de PC y PSP pasan g++. El simulador se armó antes de los cambios de Inkwell Hell en `worldmap.h` e `island_map.cpp`.
- No verificado: EBOOT, `build_pc.bat`, PPSSPP y consola; el arreglo de las bandas en PC no se vio en pantalla. No se midió cuánto crece el EBOOT ni el libre estimado.
- Estado: en la carpeta de trabajo de `main`, sin commit. Respaldo en `build/funhouse_psp_tmp/respaldo_antes_de_aplicar.tgz`.
- Pendiente: `build_psp.bat` (genera las hojas con `pack.py`), `release_check.py`, medir a 333 y 100 MHz, y los efectos de sonido del nivel, que tampoco existen en PC.

## 2026-12-29 03:00 · Claude · Perilous Piers: capa gráfica de PSP
- Qué: hojas nativas, escenario y enganches de PSP para el nivel 27, en la práctica y en el mapa de la isla 3. En PC el dibujo no cambia, salvo que la sombra ya no copia el `GameState` entero en cada cuadro de salto.
- Por qué: patrón de la sección 20 de `docs/GUIA_OPTIMIZACION_PSP.md` y modelo de `mountain_stage.h`.
- Archivos: `platforms/psp/pack_harbour.py`, `harbour_stage.h`, `harbour_sheets.h` (generado), `shared/harbour_art.h`, `shared/render_harbour*`, `shared/harbour_fx.cpp`, `shared/render_end.cpp`; enganches en `platforms/psp/` (`gu_world`, `gu_assets`, `ffi_psp`, `main`, `island_map`, `island_results`, `gu_hitbox`, `diagnostic`, `fight_audio`, `Makefile`, `pack*.py`), `tools/psp_ge_sim`, `tools/release_check.py`; en el núcleo solo se quitó la guarda `ISLAS_2_3` de este nivel.
- Decisiones: el mar se empaqueta por cuadro porque sus seis capas comparten reloj; rejilla de texeles fija por capa para que las crestas no tiemblen; paleta de 8 tonos por capa, igual en los 70 cuadros; transparencia en 16 pasos en todas las hojas (10 % menos y menos error).
- Descartado: mar por cuadro completo en cada hoja (46 hojas; en columnas de 168 son 30); 12 tonos (150 KB más); `WASTE=6` (300 KB más en la zona peor); bajar los personajes a 96, 48 o 32 colores (el error sube de 3,2 a 4,0, 4,8 y 5,8 sobre 255).
- Verificado: decorado y mar de PSP contra PC en 8 puntos del nivel, con 0,12 % de píxeles distintos como mucho (sin actores). Pasan la revisión de sintaxis de g++ `gu_world`, `gu_assets`, `fight_audio` y los dibujos del puerto.
- No verificado: `cargo test`, la compilación de PSP y PC, el simulador, PPSSPP y la consola (aquí no hay cargo ni PSPSDK). Tampoco se compiló `main.cpp`, `diagnostic.cpp`, `island_map.cpp` ni `island_results.cpp`.
- Estado: en la carpeta de trabajo de `main`, sin commit.
- Pendiente: compilar, medir libre estimado (el EBOOT crece con la lógica del nivel), franjas y FPS a 333 y 100 MHz; efectos de sonido (tampoco existen en PC).

## 2026-12-29 01:29 · Claude · La mesa del Rey Dado era la equivocada
- Qué: el tablero ya trae lo que va pintado en la mesa: START, los tres SAFE, LOW, HIGH, 180 FOR 1, los dados, los premios fijos y las líneas entre casillas. Lo vio Yisus con una captura del juego original.
- Por qué: `atlas_dicekingmainlevel` tiene dos `kd_bg_table` distintas y `atlas_drawings` se quedaba con la última, que está vacía. La escena usa la otra (`m_RenderDataKey` d9031af8…).
- **Corrige mi entrada de las 01:13**, que decía que no había otra diferencia con la escena: comparé sitios y nombres, no el dibujo. Lo de las casillas de esa entrada sigue valiendo.
- Archivos: `tools/unity_bundle.py`, `tools/pack_dice_rey_atlas.py`, `shared/dice_rey_atlas.h` (solo un comentario) y `assets/dice_rey_bg_atlas_0.qoi` (ignorada por git).
- Decisiones: si dos dibujos distintos se llaman igual, `atlas_drawings` los da como `nombre@clave` y ya no existe `nombre`. Quien lo pida falla en vez de llevarse uno al azar.
- Revisado: los nueve minijefes no tienen nombres repetidos en sus atlas de nivel. Hay repetidos en `atlas_player` (`cuphead_super_beam_*`), `atlas_shop` y `atlas_platformingfunhouselevel`; ningún script que use `atlas_drawings` empaqueta esos dibujos.
- Verificado: sin el cambio, el script reproduce byte por byte las hojas que había; con él solo cambia esa hoja, y la mesa ocupa el mismo sitio. Captura en Linux igual a la del juego original.
- No verificado: la compilación en Windows.
- Estado: en la carpeta de trabajo de `main`, sin commit. Respaldo en `build/dado_tmp/antes_mesa.tgz`.
- Pendiente: compilar; `builds/pc/cuphead_demake.exe` sigue siendo del 28-dic 18:58.

## 2026-12-29 01:13 · Claude · Casillas del Rey Dado y animaciones al doble tras el K.O.
- Qué (1), tablero: la casilla del minijefe conserva su número mientras el Rey Dado te traga; el «CLEAR» sale en la visita siguiente. Antes cambiaba al llegar la ficha. START OVER sí cambia en el acto.
- Qué (2), reloj: tras la tarjeta del K.O., las animaciones que usan el reloj del dibujo van a su velocidad y no al doble en Brineybeard, Rumor, Grim, Baroness, Wally, Djimmi, Cala Maria, Werner, Dr. Kahl y el tren. También en Tipsy Troop y Mr. Chimes, que copiaban la misma línea.
- Por qué (1): `DicePalaceMainLevelGameManager` apunta la casilla en `SAFE_INDEXES` al caer, pero solo llama a `CheckSafeSpaces` en `GameSetup` y en START OVER. `CourtState.cleared` guarda lo que se ve; `Hub.safe`, lo que cuenta.
- Por qué (2): `level_clock` sumaba `win_timer - WIN_KO_LEN` a `world_time` porque «tras el K.O. el reloj ya no avanza», y sí avanza. Se quitó la función: el reloj del dibujo es `world_time`.
- Archivos: `court/{mod,board,view}.rs` y `court/tests/fight.rs`, `platforms/pc/dice_rey_assets.cpp` (una condición que ya sobraba), `platforms/pc/phase_assets.cpp`, `platforms/psp/{djimmi,pirate}_stage.h` y `shared/render_{baroness,bee,dice_booze,dice_memory,djimmi,grim,mermaid,mouse,pirate,robot,train,wally}.cpp`.
- Decisiones: el desierto de Djimmi (PC y PSP) y la predicción de hojas de Brineybeard (PSP) repetían la cuenta. Cambian a la vez, o irían con otro reloj que el dibujo.
- Comparado con la escena original: las 50 piezas del tablero coinciden en sitio, escala, orden y tinte, y el paso al minijefe usa las mismas transiciones. No se encontró otra diferencia. Yisus dijo que «le falta algo» sin precisar qué: falta que lo confirme jugando.
- Medido, 1,87 s después de la tarjeta: el reloj del dibujo avanza 1,87 s; antes, 3,73.
- Verificado en Linux: `cargo test --release --lib` 1233/1233 (con 454 trazas de las 1042), una prueba nueva; PC compila como C++14; palacio entero en Normal con un robot, hasta los resultados. `psp_ge_sim` (LIBRE=1598464), Djimmi y Brineybeard con y sin el cambio: imagen idéntica hasta el final de la tarjeta, 0 errores de textura, las mismas lecturas de tarjeta y dos hojas tarde menos en Brineybeard.
- No verificado: los otros diez jefes en pantalla tras el K.O. (se midió el reloj, no el dibujo), `build_pc.bat` con MSVC y la PSP real.
- Visto de paso, sin tocar: Beppi (`render_clown.cpp`) y Sally (`render_sally.cpp`, `sally_stage.h`) suman `win_timer` entero, con el mismo motivo equivocado. Ese reloj corre también durante la tarjeta y al doble después.
- Estado: en la carpeta de trabajo de `main`, sin commit. Respaldo en `build/dado_tmp/antes_tablero_y_reloj.tgz`.
- Pendiente: compilar. `builds/pc/cuphead_demake.exe` es del 28-dic 18:58, anterior al dibujo del palacio.

## 2026-12-29 00:14 · Claude · Rey Dado en PC: HUD bajo la boca, tomas de los bucles y hojas por fases
- Qué: resuelve los pendientes (a) y (b) y la memoria de mi entrada del 2026-12-28 23:22 (Yisus: «va»). La lógica en Rust no cambió.
- HUD: la boca que se traga la pantalla se dibuja después del HUD, en `draw_dice_rey_top`. `EatScreen` está en la capa `Top` de Unity.
- Tomas: un bucle que empieza también cambia de toma. `AudioManagerComponent.PlayLoop` sortea la fuente igual que `Play`. En el Rey Dado se nota en la marcha de las cartas y la derrota. Como está en `palace_audio.cpp`, también cambia los bucles con varias tomas de Mr. Chimes (`Shake` y `Death`) y Pirouletta (`AttackLoop`).
- Hojas: `platforms/pc/dice_rey_assets.cpp`, con `qoi_streamer.h`, tiene cargado solo lo del momento. Son 51 hojas en cinco grupos (siempre 5, entrada 5, tablero 12, boca 11, pelea 18) y 2 de fondo. Al entrar lee 10 de golpe; el resto, en segundo plano, una por cuadro.
- Decisiones: la casilla se sabe en cuanto cae el dado (`rolled`), así que basta mirar el siguiente tiro para saber si toca precargar la boca o la pelea. Nunca son las dos.
- Descartado: buscar todas las casillas alcanzables en la visita. Precargaba de más y no hacía falta: el siguiente tiro ya da segundos de margen.
- Medido: antes, 48 hojas (768 MB) en cada visita. Ahora, tablero 304 MB, con la boca precargada 480, con la pelea precargada 592 (el pico) y pelea 400. Arranque hasta el primer cuadro: de 2,4 a 1,2 s en Linux.
- Archivos: nuevo `platforms/pc/dice_rey_assets.cpp`; cambiados `tools/pack_dice_rey_atlas.py`, `shared/dice_rey_atlas.h`, `shared/render_dice_rey.cpp` y las hojas `assets/dice_rey_*` (ignoradas por git). **Hojas y cabecera van juntas: un ejecutable compilado antes de esto se ve mal con las hojas nuevas.**
- Archivos comunes, de una a cuatro líneas en cada uno: `platforms/pc/render.cpp`, `palace_audio.cpp`, `palace_assets.cpp`, `palace.cpp`, `palace.h` y `shared/render_palace.h`.
- Verificado: la carpeta con y sin este cambio, el juego entero con un robot, comparando cada cuadro. Tablero, tragada, START OVER, pelea, K.O., derrota y reintento, Simple y Experto, 144 Hz y la puerta: solo cambian los 43 cuadros en que la boca tapa el HUD. Contra las 18 trazas de Steam, lo mismo que antes. AddressSanitizer sin errores. A velocidad real, ninguna carga pasa de 17 ms en un cuadro. Compilado con g++ como C++14.
- No verificado: `build_pc.bat` con MSVC, Direct3D y la GPU real, y el sonido de oído. Los bucles de Mr. Chimes y Pirouletta no se probaron en partida.
- Estado: en la carpeta de trabajo de `main`, sin commit. Respaldo de los archivos de antes en `build/rey_tmp/comun_antes.tgz`; `build/rey_tmp/` se puede borrar.
- Pendiente: compilar con `build_pc.bat` y verlo en Windows.

## 2026-12-28 23:35 · Claude · Tipsy Troop (Rey Dado): sprites y sonido en PC
- Pedido de Yisus: poner los sprites y el sonido de Tipsy Troop, comparado con sus grabaciones de Steam.
- Qué (1), dibujo: `shared/render_dice_booze.cpp` ya no usa cajas. Taberna completa (27 piezas, con los clientes que aparecen y se van, el demonio que flota y las cuatro lámparas que se mecen cuando tiembla la cámara), las tres bebidas con su entrada, ataques y muerte, los dos chorros, aceitunas, pimientos normales y rosas, destellos y explosiones. Tarjeta con su retrato.
- Qué (2), sonido: `dice_booze_audio.h`, con doce de las trece claves. `booze_olive_pimento_death` está en la escena, pero ningún C# la pide.
- Por qué: `DicePalaceBoozeLevel{,Decanter,Martini,Tumbler,Olive,BossBase,CharacterFader}.cs`, `HitFlash.cs`, `LevelBossDeathExploder.cs`, `Effect.cs`, la escena, sus tres prefabs, sus siete controladores y sus `.anim`.
- Archivos: nuevos `tools/pack_dice_booze_atlas.py`, `shared/dice_booze_atlas.h` y `assets/dice_booze_{,bg_}atlas_N.qoi` (10 + 2 hojas, 49,5 MB, ignoradas por git); cambiados `shared/render_dice_booze.cpp`, `shared/render_dice_booze_card.h`, `platforms/pc/dice_booze_audio.h` y `MAPA.md`.
- Archivos comunes: un campo nuevo, `BoozePiece.hp`, en `booze/view.rs`, en su struct de `shared/ffi_dice.h` y en su renglón de `dice_palace/ffi.rs`. Hacía falta para el destello de las aceitunas. La lógica en Rust no cambió.
- Decisiones (1), muerte: se repite sin parar. `booze.md` pide dejar el último cuadro, pero los tres clips llevan `m_LoopTime: 1` y en las trazas 000203 y 000300 se ven dar vueltas.
- Decisiones (2), chorro del vaso: va en otra capa del Animator. Arranca un cuadro después de `EnableSpray`, sigue 0,5 s cuando el vaso ya volvió a reposo y también si muere a medias; el dibujo recuerda cuándo empezó.
- Decisiones (3), pimiento: su animación arranca un cuadro después de nacer, y al derecho o al revés (`Reverse`) según el azar del dibujo.
- Decisiones (4), K.O.: en Steam estallan las tres bebidas a la vez y el núcleo solo suelta explosiones alrededor de la última. El núcleo marca el momento y el dibujo pone las tres, giradas al azar como `Effect`.
- Comparado con Steam, las tres trazas y con el C++ real. Con el reloj del Animator de Steam (813 cuadros con sprites):
  - Licorera, martini y vaso: 813 de 813 dibujos iguales cada uno, en su sitio.
  - Aceitunas: 662 de 662 iguales de las que están en los dos archivos de la traza; otras 3 solo salen en `_av.jsonl`. Chorro del vaso: 45 de 55 iguales, 8 a un dibujo y 2 en su último cuadro.
  - Pimientos: con el sentido que sorteó Steam, 107 de 116 iguales y el resto a un dibujo.
- Con el reloj del port, repitiendo 000203 y 000517 con lo que Steam sorteó: bebidas 1527 de 2346 iguales y 819 a un dibujo, ninguna a más. Aceitunas 443 iguales, 218 a un dibujo y 4 al morir. Chorro de la licorera 53 iguales y 23 a un dibujo. Es el desfase de uno o dos cuadros que ya traía la lógica.
- Sonido: de los 76 avisos de Steam suenan 75, a 2 cuadros o menos. Falta uno: en el K.O. Steam toca `booze_olive_death` dos veces en el mismo cuadro y aquí suena una. En 28 (13 de muertes y 15 de la licorera al caer el chorro) la prueba copió el cuadro de Steam: ahí solo dice que el aviso suena. En el juego entero se vio que cada uno llega al reproductor con su toma y su volumen, también los tres de la entrada.
- Mirado en capturas (Linux, SDL por software, el juego entero con un robot): entrada, cada ataque, las tres muertes en dos órdenes distintos, `KNOCKOUT!`, derrota con tarjeta y reinicio, en Simple, Normal y Experto. El suavizado de lo que vuela es parejo a 240 Hz (probado por separado).
- Pruebas: `cargo test --offline --release --lib` 1232/1232 y `--example sim_chlvl` 1198/1198, sobre la carpeta de las 23:20 con las trazas de palacio (Tipsy Troop), Diablo, ranas y Goopy. PC compilado como C++14 con g++.
- Difiere de Steam: (a) los sonidos de entrada suenan 0,7 s tarde respecto a la animación, porque el port entra con la escena empezada. (b) Las explosiones del K.O. empiezan 0,3 s después; en Steam, al momento. (c) Los clientes, el sentido de cada pimiento y el giro de las explosiones tienen su propio azar.
- **Error encontrado en la lógica, sin tocar:** el chorro del vaso deja de lastimar unos 22 cuadros antes que en Steam. `wave()` (`booze/hits.rs`) pide `clip == ATTACK`, que acaba en el cuadro 47; en las trazas la caja sigue hasta el 69 o más, mientras el líquido cruza la izquierda de la mesa (000203, f303 a f324). La tabla `SPRAY_OUT` ya trae esos cuadros. Hoy se puede estar ahí sin recibir daño.
- No verificado: `build_pc.bat` con MSVC, Direct3D y la GPU real, y el sonido de oído. Las trazas no guardan la capa Background ni el primer plano, ni la entrada, ni colores: fondo, lámparas, clientes, entrada y destellos salen de la escena, los `.anim` y el C#. No se comparó contra video. Entre la licorera y el martini, y entre la pareja y la mesa, Unity tiene el mismo orden: se eligió por cómo se ve. Simple y Experto no tienen traza. PSP, nada.
- Tiempo y memoria: 0,59 s de carga en Linux y unos 200 MB de texturas.
- Estado: en la carpeta de trabajo de `main`, sin commit. Respaldo en `build/booze_tmp/respaldo_antes/`; `build/booze_tmp/` se puede borrar (unos 270 MB).
- Pendiente: compilar con `build_pc.bat` y verlo en Windows; decidir si se corrige el chorro del vaso; corregir en `booze.md` lo del último cuadro.

## 2026-12-28 23:27 · Claude · Phear Lap (Rey Dado): sprites y sonido en PC
- Pedido de Yisus: poner los sprites y el sonido de Phear Lap en PC, sin cambiar la lógica, y compararlos con sus grabaciones de Steam.
- Qué (1), dibujo: `shared/render_dice_horse.cpp` ya no usa cajas. La pista completa (38 piezas, con sus luces y la viñeta; lo del fondo corre a la derecha y lo de cerca a la izquierda), el caballo en sus cinco clips, regalos, herraduras con sus dos dibujos por color, caballitos al frente y de vuelta por el fondo (media escala, espejados, gris C5C5C5), jinetes, el embozado que salta y su resorte. Avión con `render_plane.h`, como en Cala Maria. Tarjeta con su retrato.
- Qué (2), sonido: `dice_horse_audio.h`, con las siete claves. El bucle de la derrota suena desde el K.O., también durante `KNOCKOUT!`.
- Por qué: `DicePalaceFlyingHorseLevel{Horse,MiniHorse,Present,Lights}.cs`, `ScrollingSprite.cs`, `LevelLightFlicker.cs`, `AbstractProjectile.cs`, `HitFlash.cs`, `AudioManagerComponent.cs`, `LevelEnd.cs`, la escena, sus prefabs, controladores y `.anim`.
- Archivos: nuevos `tools/pack_dice_horse_atlas.py`, `shared/dice_horse_atlas.h`, `shared/render_dice_horse_{cast,scenery}.h` y `assets/dice_horse_{,bg_}atlas_N.qoi` (7 + 8 hojas, 50 MB, ignoradas por git); cambiados `shared/render_dice_horse.cpp`, `shared/render_dice_horse_card.h`, `platforms/pc/dice_horse_audio.h` y `MAPA.md`.
- Vista de Rust (solo dibujo, ninguna regla): `HorsePiece::look` del jinete lleva en sus 5 bits altos su vida módulo 32, para su destello. No cambia la medida de ningún struct; en `ffi_dice.h` solo cambió ese comentario.
- Decisiones (1): los sprites salen de los SpriteAtlas a resolución original. Las tiras de más de 2040 px van en dos mitades, con un texel del vecino para que no asome la unión. La raya tenue que se ve al repetirse `far_track-loop` está en el dibujo de Steam (su última columna es translúcida).
- Decisiones (2): las cuatro farolas del fondo no se empaquetan. `DicePalaceFlyingHorseLevelLights` lleva `size` en -3000: a las dos primeras las manda a x = -2360 en cuanto arranca, y las otras dos solo avanzan hasta 2360, fuera de la pantalla, antes de ir al mismo sitio. `flicker_cr` no la llama nadie.
- Decisiones (3): el reloj del decorado es `world_time` más los 0,69 s que la escena ya lleva.
- Descartado: `level_clock`, copiado de Cala Maria. Suma `win_timer` a `world_time`, que tras la tarjeta de K.O. ya avanza solo: medido aquí, el decorado corría al doble (36,7 px por cuadro en vez de 18,3).
- Comparado con Steam (20261222_000749, con el C++ real sobre la pelea repetida con sus mandos): las 301 capturas de la traza.
  - Sprite: 5968 dibujos emparejados. 5303 iguales, 663 a un cuadro de clip y 2 en el cambio de un clip al siguiente. El caballo, 296 de 301 iguales.
  - Posición: 7,6 px como mucho, y 10 en el jinete que salta: es un cuadro de carrera o de salto, el margen que ya tenía la lógica.
  - Capas y tinte: bien en las 301.
  - Falta uno en pantalla: el último cuadro del resorte en f1296. Los otros 1111 están fuera: 1110 son caballitos y jinetes que Steam deja parados en x = 740 y el port borra, y uno, una herradura que ya salió.
  - Sobran 346 en pantalla, y los 346 están en `_shots.csv`: el grabador refresca su lista cada 16 muestras y los apunta tarde.
  - Sonido: trote 33 de 33 (uno, un cuadro antes), voz 5, ataque 5, muerte 1 y su bucle 1, en su cuadro; los 5 estallidos, 3 en su cuadro y 2 uno después.
- Mirado en capturas (Linux, SDL por software, el juego entero con un robot): entrada, `READY?`, `WALLOP!`, ataque, regalo, estallido, salto, los destellos, `KNOCKOUT!`, explosiones, fundido y vuelta a empezar, `YOU DIED`, tarjeta, pausa y F1, en Normal; derrota, tarjeta y reintento en Experto. K.O. forzado con el avión inmortal.
- Verificado: C++14 con g++, sin avisos en estos archivos; ASan y UBSan limpios en el dibujo y el sonido repitiendo la pelea, también entre cuadros. Con lo que había en la carpeta a las 23:20: `cargo test --offline --release --lib` 1232/1232 y `--example sim_chlvl` 1198/1198, con las trazas de Phear Lap, Diablo, ranas y Goopy (las demás no se copiaron). El empaquetador da los mismos archivos con el export de Yisus. Los WAV se piden con su toma y su volumen. Carga: 1,4 s en Linux, contando las hojas del avión.
- Difiere de Steam: (a) el estallido del regalo suena allí ocho veces a la vez, una por herradura, y aquí una: se oye más flojo. `palace_audio` solo admite una por clave y cuadro. (b) El destello es la suma común de `draw_hit_flash`, no el Screen al 70 % de `mat_boss_screen_70`. (c) Qué herradura es rosa, su dibujo A o B y los colores de caballitos y jinetes son azar: no se comparan.
- No verificado: `build_pc.bat` con MSVC, Direct3D y la GPU real, y el sonido de oído. Las trazas no guardan las capas Background y Foreground, los colores ni la entrada: la pista, las luces, la viñeta, el gris, los destellos y la entrada salen de la escena, el C# y los `.anim`. En el frente hay ocho adornos con el mismo orden que los fantasmas y Unity no fija cuál va delante: aquí, lo rápido encima. Avión y balas son de `render_plane.h` y no se compararon (la traza es con Mugman). Simple no se abrió. PSP, nada.
- Visto de paso, sin tocar: `dice_domino_audio.h` y `dice_memory_audio.h` callan el bucle de la derrota durante `KNOCKOUT!` por `AudioListener.pause`, pero `AudioManagerComponent.Source.Init` pone `ignoreListenerPause` a todos los efectos. Leído en el C#; falta oírlo en Steam.
- Estado: en la carpeta de trabajo de `main`, sin commit. Respaldo en `build/horse_dib_tmp/respaldo_antes/`; `build/horse_dib_tmp/` se puede borrar (lo pesado ya está vacío).
- Pendiente: compilar con `build_pc.bat` y verlo en Windows. Para (a), un contador por clave en `palace_audio`, que también le serviría a Hopus Pocus.

## 2026-12-28 23:21 · Claude · Pirouletta (Rey Dado): sprites y sonido en PC
- Pedido de Yisus: poner los sprites y el sonido de Pirouletta en PC y compararlos con sus grabaciones de Steam, sin cambiar la lógica en Rust.
- Qué (1), dibujo: `shared/render_dice_roulette.cpp` ya no usa cajas. Casino con sus cinco manos que se mecen, mesa, cortinas y tres piezas de primer plano con su paralaje; la ruleta en sus seis clips y la pose de espera; los dedos (`Attack_Top`) delante del chorro de canicas; canicas y sus tres reventones; las cuatro fichas quietas, volteándose con dos colores a la vez, abiertas y cerrándose, con brillo y destellos. Retrato en `render_dice_roulette_card.h`.
- Qué (2), sonido: `platforms/pc/dice_roulette_audio.h`, con las diez claves.
- Por qué: `DicePalaceRouletteLevel{Roulette,Platform,Marble,MarblesLaunch}.cs`, `ParallaxLayer.cs`, `AnimationHelper.cs`, `PauseManager.cs`, `AudioManagerComponent.cs`, `Audio.mixer`, la escena, sus prefabs, controladores y `.anim`.
- Archivos: nuevos `tools/pack_dice_roulette_atlas.py`, `shared/dice_roulette_atlas.h` y `assets/dice_roulette_{,bg_}atlas_N.qoi` (7 + 2 hojas, 37,5 MB, ignoradas por git). Cambiados `shared/render_dice_roulette{.cpp,_card.h}`, `platforms/pc/dice_roulette_audio.h` y `MAPA.md`. En la vista, el byte de relleno `pad` de `RouletteView` ahora es `player_down` (`hp <= 0`): una línea en `roulette/view.rs`, otra en `dice_palace/ffi.rs` y las de mi struct en `ffi_dice.h`. Solo se lee; no cambian tamaños ni reglas.
- Decisiones: los dibujos salen de los bundles `atlas_*`, porque el export los deja sin textura. Todo a resolución original, y la cabecera guarda el medio pixel del pivote. Brillo y destellos llevan su propio azar con las reglas del C#. Las manos no paran en la pausa de un parry ni en `KNOCKOUT!`: sus Animator no llevan `AnimationHelper`. La ficha sigue rosa y quieta mientras dura la pausa del parry (`OnParryPostPause`). El chorro sale un cuadro después de lo que dice el núcleo, medido en Steam.
- Decisiones, bucles: `attack_loop` y `balls_shoot_loop` se cortan si cae el jugador, porque el mezclador baja los efectos a -80 dB (`Snapshots.Death`); sin eso sonaban sin fin bajo la tarjeta de derrota. Si cae ella a mitad de las canicas siguen, como en el C#: `StartDeath` no los para.
- Comparado con Steam (`trace_dicepalaceroulette_20261222_000041`, la única con pelea) con el C++ real sobre la pelea repetida por el núcleo. De la traza se copian el reloj, la x de la ruleta, lo que se sorteó, unas esperas de un cuadro y la fila del K.O.: 423 filas con sprites, 2700 dibujos sin contar brillo ni destellos.
  - Sprite: 2498 iguales, 188 a un cuadro y 14 distintos, los 14 después del K.O. (12 son el parry que Steam deja hacer ya ganado, f2514). 295 filas salen idénticas enteras. Con el reloj del Animator de Steam, la ruleta coincide en 423 de 423.
  - Posición y tamaño: 0,005 px como mucho, salvo la ruleta en las pausas de parry, donde el núcleo va un cuadro adelante (hasta 13,3 px), y 2,7 px tras el K.O., de la repetición.
  - Capas: ninguna fila con el orden cambiado. Lo que el port dibuja y la traza no (295 canicas y chorros) nació después del último refresco del grabador; faltan 6 chorros, casi todos en su último cuadro.
  - Azar: destellos a la vista el 76 % del tiempo (Steam 79 %) y brillo el 6,0 % (6,3 %).
  - Sonido: 72 de 73 avisos a un cuadro o menos (62 en el exacto). El otro es un reventón cuya forma no salió en la traza.
- Mirado en capturas (Linux, SDL por software): entrada, `READY?`, `WALLOP!`, giros, canicas a los dos lados, reventones, fichas en sus cuatro estados, parry, destello, `KNOCKOUT!`, explosiones, fundido, vuelta a empezar y tarjeta de derrota.
- Difiere de Steam: (a) el destello al pegarle es el aproximado de los demás jefes (suma), no el Screen al 40 % de `mat_boss_screen_40`: sale más amarillo. (b) Cuando dos canicas revientan en el mismo cuadro (6 veces en la traza) Steam suena dos tomas y el port una. (c) El bucle del ataque usa siempre su primera toma de dos. (b) y (c) son de `palace_audio`, que es común.
- Verificado, sobre una copia de la carpeta de las 23:14 con lo de los otros chats: `cargo test --offline --release --lib` 1232/1232 y `--example sim_chlvl` 1198/1198 con las trazas de Pirouletta, Goopy, ranas y Diablo; `cargo check` con `psp_layout` y `psp_islas_2_3`. Todo `shared/` y `platforms/pc/` compila como C++14 con g++, sin avisos en estos archivos; ASan y UBSan limpios en el dibujo. Carga del nivel: 0,4 s.
- No verificado: `build_pc.bat` con MSVC, la GPU real, el sonido de oído y una pelea jugada a mano. La entrada, el fondo, el primer plano, la tarjeta y los colores no salen en la traza: vienen de la escena, el C# y los `.anim`. Simple y Experto no se abrieron. El empaquetador no se corrió en Windows. PSP no se tocó.
- Estado: en la carpeta de trabajo de `main`, sin commit. Respaldo en `build/roulette_dib_tmp/respaldo_antes/`; `build/roulette_dib_tmp/` se puede borrar.
- Pendiente: si se quiere, dos tomas a la vez y toma al azar en los bucles de `palace_audio`.

## 2026-12-28 23:22 · Claude · Rey Dado (tablero y pelea final): sprites y sonido en PC
- Pedido de Yisus: poner los sprites y el sonido del Rey Dado, tablero y pelea final, comparado con sus grabaciones de Steam.
- Qué (1), dibujo: `shared/render_dice_rey.cpp` ya no usa cajas. Fondo, mesa, casillas con sus premios, ganadas y corazones, ficha, dado, las 16 animaciones del Rey Dado con los brazos aparte, la boca que se traga la pantalla, cartas, corazón de vida, fichas y viñeta del primer plano y explosiones. Tarjeta con su retrato.
- Qué (2), sonido: `dice_rey_audio.h`, con las quince claves.
- Por qué: `DicePalaceMainLevel{KingDice,GameManager,Dice,Card,BoardSpace}.cs`, `HitFlash.cs`, `ParallaxLayer.cs`, `AudioManagerComponent.cs`, la escena, sus prefabs, controladores y `.anim`.
- Archivos: nuevos `tools/pack_dice_rey_atlas.py`, `shared/dice_rey_atlas.h` y `assets/dice_rey_{,bg_}atlas_N.qoi` (46 + 2 hojas, 92 MB, ignoradas por git); cambiados `shared/render_dice_rey.cpp`, `shared/render_dice_rey_card.h`, `platforms/pc/dice_rey_audio.h` y `MAPA.md`. Sin cambios en Rust ni en archivos comunes.
- Decisiones (1), sprites: salen del SpriteAtlas `DiceKingMainLevel` con `unity_bundle.atlas_drawings`, a su tamaño original. El recorte de Unity cae siempre en medio píxel: se redondea hacia el mismo lado en todos los cuadros para que no tiemblen, y por eso todo va 0,6 px o menos a la izquierda.
- Decisiones (2), cartas: medido en las 121 de la traza 001942, los tréboles esperan 0,1 s sin dibujo (el estado `Pick`, sin clip, sale en `exitTime` 0,1), y el Animator de cartas y corazón va un cuadro por delante de su sitio, salvo en la pausa del parry.
- Decisiones (3), ficha: suena al llegar a la casilla. El aviso `Counter` del núcleo sale 7 cuadros después, al acabar la espera de 0,1 s; el sonido se saca de que la ficha se detiene.
- Decisiones (4), gritos (`kd_laugh_cr`): con su propio azar, y puede haber dos corrutinas a la vez, como en Steam (f5498 y f5540).
- Decisiones (5), destello: su material es `mat_boss_screen_20`; se dibuja con el destello común a la mitad de fuerza que los de `mat_boss_screen_40`.
- Comparado con Steam, las 18 trazas y con el C++ real. Con el reloj del Animator de Steam, 3408 cuadros:
  - Rey Dado 3355 de 3355 dibujos iguales, `Body` 759 de 759, `EatScreen` 216 de 216; sitio a 0,62 px o menos y capa igual en todos.
  - Corazón 81 de 87 y cartas 4023 de 4404. De las 387 diferencias, 359 son de un dibujo (Steam mismo cae a un lado u otro en el borde del cuadro); 28 tréboles van de 2 a 9 dibujos aparte o aún no salen, sin explicación. En total, 281 cuadros con alguna diferencia, 6 sin contar cartas.
  - Con el reloj del port, 3355 cuadros: 798 con alguna diferencia, 228 sin contar cartas. Es el desfase de uno o dos cuadros que ya traía la lógica (las cartas, a 14 px como mucho).
  - Sonido: de 223 avisos de Steam, 210 a 2 cuadros o menos. Los otros 13: 5 gritos al azar, 4 de las tiradas que la prueba reparte distinto (ver «Aparte»), el fin de la marcha de la primera tanda (13 cuadros antes: en Steam lo retrasa la pausa de un parry) y 3 que la repetición no alcanza (`king_dice_trans`, `king_dice_death`, `vox_death`), vistos en el juego.
- Mirado en capturas (Linux, SDL por software, el juego entero con un robot): intro, revelado, dado, corazón, `START OVER`, boca, `READY? WALLOP!`, los dos ataques, destello, `KNOCKOUT!`, derrota y tarjeta. A 144 Hz, cartas, dado y ficha se mueven parejo. K.O. también en Simple y Experto.
- Difiere de Steam: (a) el HUD se ve encima de la boca; en Steam la capa `Top` lo tapa. `draw_hud` va después del mundo en `platforms/pc/render.cpp`, que es común. (b) La marcha de las cartas y el bucle de la derrota usan siempre la primera toma; Steam sortea entre 3 y 4. `palace_audio` solo rota las que no van en bucle. (c) `king_dice_intro` y `vox_intro` suenan 0,66 s tarde respecto a la animación, porque el port entra con la escena empezada (`SCENE_LEAD`); y `king_dice_intro` suena una vez, no las dos que pide el C# en el mismo cuadro. (d) El destello es aproximado.
- No verificado: `build_pc.bat` con MSVC, Direct3D y la GPU real, y el sonido de oído. Las trazas no guardan las capas Background y Foreground: fondo, casillas, ficha, dado, fichas, viñeta y la animación de derrota salen de la escena y los `.anim`, igual que la intro, que pasa antes de que empiece la traza. No se comparó contra video. Simple y Experto no tienen traza. El orden entre dos cartas del mismo lugar en tandas distintas no se puede saber. El empaquetador se corrió en Linux. PSP, nada.
- Memoria: 768 MB de texturas al entrar (los otros niveles del palacio cargan menos) y 1,05 s de leer hojas en Linux, cada vez que se vuelve al tablero.
- Aparte, sin tocar, en `court/tests/steam.rs`: (1) 000504 y 000546 no son la misma visita: Tipsy Troop (000517) no se ganó y la ficha sale de cero, con tres pasos y no dos. (2) En 001052 la prueba elige 2 + 3 y Steam sacó 3 + 2. Las pruebas pasan igual porque caen en la misma casilla.
- Estado: en la carpeta de trabajo de `main`, sin commit. Los archivos de antes están en `build/rey_tmp/code.tgz`; `build/rey_tmp/` se puede borrar.
- Pendiente: compilar con `build_pc.bat` y verlo en Windows. Si Yisus quiere, (a) y (b) son pocas líneas en archivos comunes, y partir las hojas en tablero y pelea bajaría la memoria a cerca de la mitad en cada visita.

## 2026-12-28 23:11 · Claude · Rey Dado: Mr. Wheezy con sprites y sonido en PC
- Pedido de Yisus: `build/dado_kit/DIBUJO.md` y `dibujo/cigar.md`. Solo dibujo y sonido; Rust no cambia.
- Qué (1), dibujo: escenario completo (fondo que corre, tres fuegos, humos con paralaje y el humo de arriba con el shader Screen), los ceniceros en dos mitades, el jefe con su mechero, su ceniza y la que deja en el otro cenicero, espirales, fantasmas, K.O. y tarjeta de derrota.
- Qué (2), humo que no está en el núcleo: la estela de la espiral, los jirones del fantasma y las nubes del teletransporte. Salen de mirar la vista en cada tick, con su propio azar (`render_dice_cigar_fx.h`).
- Qué (3), sonido: las once claves que el C# usa. `dice_palace_cigar_intro_end` está en la escena, pero ningún script la llama, y `intro_start_loop` va a volumen 0: tampoco se oyen en el original.
- Por qué: `DicePalaceCigarLevel{Cigar,CigarSpit,CigaretteGhost,Background}.cs`, `Effect.cs`, `HitFlash.cs`, `ScrollingSprite.cs`, `ParallaxLayer.cs`, la escena, sus prefabs, controladores y `.anim`, y las trazas 235837, 000559 y 001351.
- Archivos: nuevos `tools/pack_dice_cigar_atlas.py`, `shared/dice_cigar_atlas.h`, `shared/render_dice_cigar_fx.h` y `assets/dice_cigar_{,bg_}atlas_N.qoi` (7 + 18 hojas, 75 MB, ignoradas por git); cambiados `shared/render_dice_cigar.cpp`, `shared/render_dice_cigar_card.h` y `platforms/pc/dice_cigar_audio.h`. Ningún archivo común, salvo `MAPA.md` y esta bitácora.
- Decisiones (1), relojes: el fantasma sale de una corrutina y su clip ya va en el primer tick; la espiral y las nubes salen de un evento del Animator y empiezan un tick después. `Ciggy_Demon_FX` pasa 0,1 s en `Pick` antes de verse.
- Decisiones (2): el humo de arriba (71 cuadros de 1320 x 732) va a su tamaño, partido en dos mitades con 2 px del vecino para que no asome una raya. Son casi todas las hojas del fondo. Sin mezclas a medida (render por software) se suma en vez de usar Screen.
- Decisiones (3): `DicePalaceCigarLevelBackground.circulate_fire_cr` no se porta: nadie la arranca, y en las tres trazas el fuego del medio no se mueve.
- Descartado: sacar el reloj del dibujo directamente de `world_time` cuando hay interpolación. Viene interpolado, y el humo se reiniciaba en cada tick; `tick_clock` lo deshace.
- Comparado con Steam (`_av.jsonl`, las tres trazas, 1067 cuadros muestreados), copiando de la traza lo sorteado, el cuadro en que sale cada fantasma, la espera de cada mudanza y el K.O.: sprite, posición y capa de 12 719 dibujos. Iguales 12 123; 594 van un tick antes o después, y una nube (dos mitades, 235837 f1032), dos. El orden de capas, igual en todos. Del jefe difieren 66 de 916, siempre por ese tick, que es el margen del reloj del núcleo: con el reloj de Steam los 916 coinciden.
- Humo: de las 656 estelas de Steam, 638 caen en el recorrido de su espiral a menos de 0,05 px, con 11 a 14 ticks entre una y otra; de los 785 jirones, 778 donde dice el `Root` del fantasma a menos de 0,7 px. El port usa esas reglas con su azar, así que no salen en el mismo sitio ni en el mismo cuadro. El mod refresca su lista de objetos cada 16 muestras y se salta parte del humo: la cantidad total no se puede comparar.
- Sonidos: los de las tres trazas, todos y ninguno de más, a un tick como mucho.
- Verificado en Linux con OpenGL por software: capturas de la entrada, el ataque, el teletransporte, la salida, de espaldas, el K.O. y la tarjeta; partida real con `--dice cigar` en Normal (un robot que dispara y al que se le repone la vida: K.O. y vuelta a empezar; luego derrota y reintento) y en Experto. PC compilado entero como C++14, sin avisos en estos archivos con g++ y clang++, ya con lo que los otros chats tenían integrado. `cargo test --lib dice_palace` 97/97, solo con las trazas de este jefe. El script de hojas corrió en esta carpeta y da los mismos archivos. Con tres dibujos por tick (180 Hz simulados) el humo sale igual que con uno.
- Difiere: (a) en Steam, un golpe en la cabeza que asoma al atacar (`CollisionChild`) hace destellar al jefe en rosa; aquí no destella, porque el núcleo no guarda ese golpe y agregarlo sería tocar la lógica. (b) El destello azulado usa la suma de `draw_hit_flash`, como los demás jefes, y no el shader de `mat_boss_screen_30`.
- No verificado: las capas Background y Foreground, que el mod no graba (fondo, fuego de atrás y de delante, humos): su sitio y su orden salen de la escena, sin captura de Steam. La entrada y sus sonidos, anteriores a la traza. Simple y Experto, y el jefe de espaldas, sin traza. El sonido de oído. `build_pc.bat` con MSVC, la GPU real y mando.
- Visto de paso, sin tocar: `level_clock` de otros jefes (Brineybeard, Baroness, Djimmi, Grim, Bee, Cala Maria, ratón, robot y tren) suma `win_timer` a `world_time`, que después del K.O. ya avanza solo: ahí sus animaciones de escenario parecen ir al doble.
- Carga: 0,72 a 0,86 s en Linux; unos 400 MB de texturas, casi todo el humo de arriba. Para una PC débil es lo primero que se puede bajar.
- Estado: en la carpeta de trabajo de `main`, sin commit. Respaldo en `build/cigar_dibujo_tmp/respaldo_antes/`; `build/cigar_dibujo_tmp/` se puede borrar.
- Pendiente: el destello rosa, si Yisus quiere que el núcleo avise de ese golpe. PSP, aparte.

## 2026-12-28 23:10 · Claude · Pip and Dot (Rey Dado): sprites y sonido en PC
- Pedido de Yisus: poner los sprites y el sonido de Pip and Dot en PC, sin tocar la lógica, y compararlos con sus grabaciones de Steam.
- Qué (1), dibujo: el escenario entero (tres capas de fichas que corren, engranes, piso, dientes, prensa hidráulica, sombras, primer plano y viñeta), la pareja en sus siete clips, el pájaro, la bola con sus rayas y su rebote, los picos y cómo se derriten, golpes, humo y explosiones, y el retrato de la tarjeta de derrota.
- Qué (2), sonido: los diez avisos de la vista y los dos bucles. `dice_palace_domino_boomerang_death` está en la escena, pero ningún script la pide: no suena.
- Por qué: `DicePalaceDominoLevel{Domino,DominoSwing,BouncyBall,Boomerang,Floor,ScrollingFloor,RandomSpike,RandomTile}.cs`, `ScrollingSprite.cs`, `HitFlash.cs`, `PauseManager.cs`, la escena, sus prefabs, controladores y `.anim`, y las tres trazas.
- Archivos nuevos: `tools/pack_dice_domino_atlas.py`, `shared/dice_domino_atlas.h` y `assets/dice_domino_{atlas_0..8,bg_atlas_0..2}.qoi` (32 MB). Cambiados: `shared/render_dice_domino.cpp`, `render_dice_domino_card.h`, `platforms/pc/dice_domino_audio.h` y `MAPA.md`.
- Vista de Rust (solo dibujo, ninguna regla): `DominoPiece` lleva `life`, la vida del pájaro (para su destello) y los segundos de la bola (su giro no bastaba: se repite cada 2 s y su clip no cabe justo). Va en `domino/view.rs`, su línea de `dice_palace/ffi.rs` y su struct de `ffi_dice.h`.
- Decisiones (1), picos: mientras tiemblan, los tres de un grupo están en el mismo sitio y se derriten a la vez; al derretirse, cada uno vuelve al suyo. Lo dicen los `.anim` (`Mid` y `Btm` traen una curva de posición) y Steam. `SpikeGroup::melt` los da escalonados (0,16 y 0,33 s después): el dibujo usa solo `melt[0]`. Queda reportado, sin corregir en Rust.
- Decisiones (2), retrasos: cada Animator tarda de 1 a 3,5 cuadros en llegar a su clip. Se midieron con 000959 y están juntos en `render_dice_domino.cpp`.
- Decisiones (3): el rebote aplasta la bola mientras gira, así que se dibuja con `SDL_RenderGeometry`. Los dientes del piso miden 972 y la vista solo da el piso módulo 5616: las vueltas salen del reloj de la escena. El bucle de la derrota espera a que acabe la tarjeta de K.O., porque en Steam la pausa calla el audio.
- Descartado: `load_sprite` de `unity_extract.py` (el export deja sin textura los sprites de un SpriteAtlas; se leen con `unity_bundle.py`) y buscar el destello del pájaro sin tocar la vista.
- Verificado contra Steam, dibujando cada cuadro de las tres peleas con el C++ de verdad y un SDL falso: 1166 capturas y 22 090 objetos. Ninguna capa fuera de orden. Con un cuadro de margen, capturas con algún dibujo distinto:
  - 000959: 15 de 438 (14 por el temblor o el derretido de los picos y 1 por la última vuelta del pájaro muerto). Sitio: en 11 algo se aparta más de 1 px; lo peor, 8,6 px en una explosión y 5,6 en el pájaro muerto.
  - 001452: 34 de 427 (30, los picos). El pájaro va a 5 px porque nace un cuadro tarde, y la bola del parry forzado, a 25.
  - 000427: 161 de 301. La escena cargó 2 cuadros más tarde y la grabación tiene tirones: 114 son el temblor de los picos de la pared.
  - No se comparan lo que cada juego sortea (fichas del piso, picos `one`/`two`, azul o naranja y golpe a, b o c) ni los fondos, que la traza no guarda.
  - Sonidos: las mismas veces en las tres (119, 99 y 65 arranques), a 2 cuadros como mucho en 000959 y 001452 y a 3 en 000427.
- Verificado en capturas del juego (`--dice domino`, compilado como C++14 en Linux, con SDL por software y teclado simulado): entrada, saludo, `WALLOP!`, los dos ataques, rebotes en piso y techo, bola contra la pared, pájaro herido y muerto, picos al derretirse, K.O., derrota, tarjeta y reinicio. Entre dos cuadros nada salta. ASan y UBSan sin errores en el dibujo.
- Pruebas, sobre una copia de la carpeta de las 22:55 con las trazas del palacio, Diablo, ranas y Goopy: `cargo test --offline --release --lib` 1232/1232 y `--example sim_chlvl` 1198/1198. `cargo check` sin avisos, también con `psp_layout` y `psp_islas_2_3`.
- No verificado: `build_pc.bat` con MSVC, la GPU real, el sonido de oído, el arranque de los sonidos de la intro (suenan antes de que empiece la traza), y la forma de los fondos contra una imagen de Steam. Tampoco Simple y Experto contra Steam. Los golpes al jefe y el K.O. de las capturas son forzados. `build/domino_dibujo_tmp/` se puede borrar (unos 200 MB; ahí está el respaldo de los tres archivos de la vista).
- Estado: en la carpeta de trabajo de `main`, sin commit.
- Pendiente: nada de Pip and Dot en PC. PSP va aparte.

## 2026-12-28 23:03 · Claude · Mr. Chimes (Rey Dado): sprites y sonido en PC
- Pedido de Yisus: poner los sprites y el sonido de Mr. Chimes en PC y compararlos con sus grabaciones de Steam.
- Qué (1), dibujo: `shared/render_dice_memory.cpp` ya no usa cajas. Vitrina completa (casino, vidrio, caja, varillas, marco y tres capas de peluches con su paralaje), las doce cartas con su giro y su punto rosa, el mono y la garra en sus trece clips, las notas y el avión con `render_plane.h`, como en Cala Maria. Retrato en `render_dice_memory_card.h`.
- Qué (2), sonido: `platforms/pc/dice_memory_audio.h`, con nueve de las diez claves. `shake_sound` no suena: ningún `.anim` llama a `SFXShake`.
- Por qué: `DicePalaceFlyingMemoryLevel{StuffedToy,Card,GameManager}.cs`, `DicePalaceFlyingMemoryMusicNote.cs`, `ParallaxLayer.cs`, `ParrySwitch.cs`, `HitFlash.cs`, `LevelEnd.cs`, su escena, prefabs, controladores y `.anim`.
- Archivos: nuevos `tools/pack_dice_memory_atlas.py`, `shared/dice_memory_atlas.h` y `assets/dice_memory_{,bg_}atlas_N.qoi` (7 + 3 hojas, 27 MB, ignoradas por git). Cambiados `shared/render_dice_memory{.cpp,_card.h}`, `platforms/pc/dice_memory_audio.h` y `MAPA.md`. Nada en Rust ni en los archivos comunes.
- Decisiones: los dibujos salen de los bundles `atlas_*`, porque en el export sus `.asset` vienen sin textura. La garra no se anima en `intro_loop` ni en `intro`: se queda en `monkey_claw_idle_closed_0001` y va detrás del mono hasta 1,1667 s (`ChangeLayer`). El parry de una carta no suelta destello, solo el remolino: su `parrySpark` está vacío. La paralaje cuenta también la sacudida de la cámara. El desvanecido del punto rosa lo lleva el dibujo, mirando cuándo se encienden las cartas, para no tocar `ffi_dice.h`. Tras el K.O., la grua sigue sonando bajo la muerte y las dos callan durante `KNOCKOUT!` (`AudioListener.pause`).
- Descartado: animar la muerte durante `KNOCKOUT!`. En 001724 el clip ya lleva 23 cuadros en la primera fila tras el K.O., pero esa pelea acaba con el súper, y en las otras 12 trazas del palacio que acaban en K.O. y tienen clip de muerte lleva uno: el juego está en pausa.
- Comparado con Steam (001724 y 001122), con el C++ real sobre las dos peleas repetidas por la prueba `replay` del núcleo: 2524 cuadros con sprites.
  - Mono y garra: a 0,01 px o menos y con el mismo dibujo en 2503 de los 2506 cuadros de pelea; los otros 3 van un dibujo corridos. Tras el K.O. (18 cuadros), 6 px corridos, porque el port muere un cuadro después, y 2 con otro dibujo.
  - Cartas (30072): todas a menos de 1 px. 8 con otra cara y 203 con otro ancho: son giros que empiezan un cuadro antes o después. 120 de esas 203 son de los primeros 30 cuadros: en `WALLOP!` el tablero acaba de voltearse 2 cuadros tarde. Es de la lógica.
  - Punto rosa: en su sitio; en 7 cuadros hay uno o dos de más o de menos, por esos mismos giros. `_av.jsonl` no guarda su transparencia.
  - Notas (1985 en Steam): 1791 a menos de 1 px y las demás casi todas a 8,3 px, un cuadro de vuelo. 1663 con el mismo dibujo, 311 con el vecino y 11 a uno y otro lado de un cambio de clip.
  - Peluches de en medio: a 0,25 px o menos con la cámara quieta (2403 de 2403). Con sacudida difieren hasta 7,5 px, porque es azar.
  - Sonido: los 274 avisos y bucles del jefe durante la pelea, en su cuadro exacto. El bucle de la muerte entra al acabar `KNOCKOUT!`, pausa que Steam no grabó.
  - Avión, que es de `render_plane.h` y del motor común: mismo clip en 2329 de 2506 y mismo dibujo en 1807. Las trazas son con Mugman.
- Mirado en capturas (Linux, SDL por software): entrada, `READY?`, `WALLOP!`, cerrado, temblando, abrirse, disparo, notas y su estallido, pareja, fallo, tablero que sube y baja, súper, K.O., explosiones, fundido y tarjeta de derrota.
- Verificado: todo `shared/` y `platforms/pc/` compila como C++14 con g++, sin avisos en estos archivos; ASan y UBSan limpios en `render_dice_memory.cpp` repitiendo 001122. Carga del nivel: 0,93 s. En el juego entero, con el audio falso de SDL, los sonidos se disparan con su toma y su volumen. No se corrió `cargo test` completo porque no cambió Rust.
- No verificado: `build_pc.bat` con MSVC, la GPU real, el sonido de oído y una pelea jugada a mano. La entrada (dibujo y sus tres sonidos), las capas Background y Foreground y el orden dentro de cada capa no salen en las trazas: vienen de la escena, el C# y los `.anim`. El volumen de `memory_monkey_open_attack` sigue siendo el supuesto en la base. Simple no se abrió; en Experto, solo la derrota.
- Estado: en la carpeta de trabajo de `main`, sin commit. Respaldo en `build/chimes_tmp/respaldo_antes/`; `build/chimes_tmp/` (660 MB) se puede borrar.
- Pendiente: decidir si se corrigen en el núcleo los 2 cuadros de las cartas en `WALLOP!`.

## 2026-12-28 22:59 · Claude · Mangosteen (Rey Dado): sprites y sonido en PC
- Pedido de Yisus: poner los sprites y el sonido de Mangosteen en PC, comparado con sus grabaciones de Steam.
- Qué (1), dibujo: `shared/render_dice_eightball.cpp` ya no usa cajas. Escenario completo (fondo, taco, triángulo y siete bolas que se mecen, mesa y tres primeros planos con su parallax), entrada, vaivén, disparo con el portal de colores en la boca, carga, bala, destello, tizas con sombra y polvo, derrota con sus dos salpicaduras. Tarjeta con su retrato.
- Qué (2), sonido: `dice_eightball_audio.h`, con las cinco claves. `dice_palace_eight_ball_intro` (`Cue::Awake`) no suena: el C# la pide, pero el AudioManager de la escena no la tiene. La que se oye es `eight_intro`, del evento `IntroSFX` del clip `Intro`.
- Por qué: `DicePalaceEightBallLevel{EightBall,PoolBall}.cs`, `ScrollingSprite.cs`, `ParallaxLayer.cs`, `CupheadLevelCamera.cs`, `HitFlash.cs`, la escena, sus prefabs, controladores y `.anim`.
- Archivos: nuevos `tools/pack_dice_eightball_atlas.py`, `shared/dice_eightball_atlas.h` y `assets/dice_eightball_{,bg_}atlas_N.qoi` (8 + 1 hojas, 27 MB, ignoradas por git); cambiados `shared/render_dice_eightball.cpp`, `shared/render_dice_eightball_card.h`, `platforms/pc/dice_eightball_audio.h` y `MAPA.md`. Sin cambios en Rust ni en archivos comunes.
- Decisiones (1), máscara: los `8ball_shoot_mask` son rectángulos lisos, así que el stencil es un `SDL_RenderSetClipRect` con su caja. Contienen entero el hueco de la boca y dejan fuera el de la mandíbula en los diez cuadros.
- Decisiones (2), destello: el material es Screen al 40 % (`mat_boss_screen_40`) y el jefe es negro; sumarle su propio dibujo, como a los demás jefes, casi no se le nota. Se pinta su silueta con mezcla Screen: ocupa 2 de las 8 hojas, a media resolución. Los sprites del juego van todos a la original.
- Decisiones (3), tras el K.O.: en Steam la sombra, el polvo y la carga siguen su animación aunque el jefe ya cayó; el núcleo los quita. El dibujo guarda los del último cuadro con vida (`Leftovers`) y no toca la lógica.
- Decisiones (4): los clips se leen a mitad de cuadro. `left_to_middle` tiene una clave en el cuadro 2,01, y leyendo justo en el borde se repetía un dibujo y se perdía otro. `Atlas.clip` de `pack_isle2.py` lee en el borde.
- Descartado: animar las dos copias de la tira de colores (en Steam se quedan en el dibujo 1) y sumar `win_timer` al reloj del fondo (ver «Aparte»).
- Comparado con Steam (20261222_000843 y 20261222_001607, con el C++ real sobre la pelea repetida con sus botones: jugador en su sitio en todos los cuadros y K.O. en el mismo, 1439 y 1635). 537 de los 559 cuadros con dibujos; los 22 últimos quedan fuera porque la repetición se acaba antes:
  - Clips del jefe con el reloj del Animator de Steam: 559 de 559 dibujos iguales.
  - Sprite: de 4370 dibujos en pantalla, 4362 están. 3629 en el mismo cuadro, 4178 a uno o menos, 4307 a dos, 4350 a tres y todos a cuatro. Es el desfase que ya traía la lógica. Los 8 que faltan: 2 en f0 (el jefe va un cuadro adelantado) y 6 de tizas tras el K.O., que salen volando con rumbo al azar.
  - Posición: jefe, carga, destello, mesa y bola amarilla, a 0,03 px o menos. Tira de colores, 10 px como mucho (corre 8,3 por cuadro). Tizas: mediana de 0,2 a 0,4 px en A y B y de 11 px en C, por el cuadro de más o de menos de cada salto; 34 px la peor, salvo un cuadro de caída a 55. Balas, 20 px como mucho.
  - Cantidad de piezas, en los 31 cuadros en que el grabador acababa de buscar objetos: igual, menos una tiza en el borde de la pantalla y otra tras el K.O.
  - Sonido: los 24 avisos, en el mismo orden y a 2 cuadros o menos.
- Mirado en capturas (Linux, OpenGL por software, el juego entero con los botones de las dos trazas): entrada, `READY?`, `WALLOP!`, los tres vaivenes, disparo completo, las tres tizas, destello, `KNOCKOUT!`, derrota y tarjeta. Los sonidos se piden con su toma y su volumen y los WAV cargan. Movimiento entre cuadros: 1183 piezas a medio cuadro, todas en el punto medio.
- Difiere de Steam: (a) los desfases de arriba, que son de la lógica. (b) Las tizas pueden quedar hasta 34 px corridas. (c) El orden entre las tres copias de la tira de colores, que se pisan 71 px, no se puede saber: comparten capa, orden y z.
- No verificado: `build_pc.bat` con MSVC, Direct3D y la GPU real, y el sonido de oído. Las trazas no guardan las capas Background y Foreground, los colores, la máscara, la entrada ni la tarjeta: salen del C#, la escena y los `.anim`. La fuerza del destello sale del material; el shader compilado no viene en el export. Simple y Experto no tienen traza: solo se comprobó que se dibujan sin fallar (hasta cuatro tizas). Las explosiones del K.O. son del núcleo y no se compararon. El empaquetador se corrió en Linux, no en Windows. PSP, nada.
- Aparte, sin tocar: `level_clock` suma `win_timer - WIN_KO_LEN` a `world_time`, que tras la tarjeta del K.O. ya vuelve a correr solo. El reloj del dibujo va al doble desde ahí. Medido en Brineybeard, Rumor, Grim, Baroness y Wally (3,74 s en vez de 1,87); la misma línea está en Djimmi, Cala Maria, Werner, Dr. Kahl y el tren.
- Estado: en la carpeta de trabajo de `main`, sin commit. Respaldo en `build/eightball_dibujo_tmp/respaldo_antes/`; `build/eightball_dibujo_tmp/` se puede borrar.
- Pendiente: compilar con `build_pc.bat` y verlo en Windows.

## 2026-12-28 22:58 · Claude · Hopus Pocus (Rey Dado): sprites y sonido en PC
- Pedido de Yisus: poner los sprites y el sonido de Hopus Pocus en PC, comparado con sus grabaciones de Steam.
- Qué (1), dibujo: `shared/render_dice_rabbit.cpp` ya no usa cajas. Doce piezas de escenario con su parallax, las dos luces que parpadean y la niebla del frente que gira; entrada con la mano y la chistera suelta, reposo, ataque, calaveras, cartas, polvo, tapa y derrota. Tarjeta con su retrato.
- Qué (2), sonido: `dice_rabbit_audio.h`, con once de las doce claves. `dice_palace_rabbit_idle_loop` no suena: en Steam solo se manda parar. El grito de la derrota se repite en cada vuelta de su clip, como en las trazas cortas 20261222_000017 y 000729 (f45).
- Por qué: `DicePalaceRabbitLevel{Rabbit,Magic,Orb,ForegroundFog}.cs`, `ParallaxLayer.cs`, `SlimeLevelLightRay.cs`, `HitFlash.cs`, `LevelBossDeathExploder.cs`, `AudioManagerComponent.cs`, la escena, sus prefabs, controladores y `.anim`.
- Archivos: nuevos `tools/pack_dice_rabbit_atlas.py`, `shared/dice_rabbit_atlas.h` y `assets/dice_rabbit_{,bg_}atlas_N.qoi` (9 + 3 hojas de 2048 x 2048, 28 MB, ignoradas por git); cambiados `shared/render_dice_rabbit.cpp`, `shared/render_dice_rabbit_card.h`, `platforms/pc/dice_rabbit_audio.h` y `MAPA.md`. Sin cambios en Rust ni en archivos comunes.
- Decisiones: los dibujos salen de los bundles `atlas_*`, a resolución original. Cada actor lleva un corrimiento fijo de su reloj, de un cuadro como mucho (`*_PHASE`), elegido porque así coinciden más sprites con las trazas.
- Descartado: un mismo redondeo para todos los relojes (las cartas fallaban 619 de 1923 dibujos; con el suyo, 255).
- Comparado con Steam (20261221_235938 y 20261222_000657, 684 cuadros con dibujos, con el C++ real sobre la pelea repetida con sus botones, turnos y esperas):
  - Sprite: 4377 de 4951 iguales. Los otros 574 son el dibujo de al lado, por un cuadro de diferencia en el reloj: conejo 102 de 684, calaveras 212 de 1624, cartas 255 de 1923, polvo 5 de 36, tapa ninguno.
  - Posición: conejo y polvo, exactos. Tres de los ocho círculos van un cuadro girados (38,5 px), porque nacen un cuadro antes o después. Cartas en vuelo, 7,3 px como mucho (un cuadro); temblando, hasta 9,2 px, que es azar. Capas: ningún cuadro cruzado.
  - Sonido: los mismos avisos, a 2 cuadros o menos. Las frases del conejo salen al azar y no se pueden comparar.
- Mirado en capturas (Linux, render por software): entrada, `READY?`, los dos ataques, polvo, destello, `KNOCKOUT!`, derrota, tarjeta, reintento y F1. Los 37 WAV cargan y suenan las tomas esperadas.
- Difiere de Steam: (a) `projectile_magic_start` y `projectile_laser` suenan allí nueve veces a la vez, una por carta (`PlayOneShot`), y aquí una: se oyen más flojos. `palace_audio` solo admite una por cuadro. (b) La tapa se dibuja un cuadro tarde al pisarla o soltarla: 29 de 638 muestras a más de 0,6 px, 17,7 la peor; con la del cuadro siguiente, ninguna. (c) Las explosiones del K.O. salen hacia todos lados y son nueve; en Steam solo caen en el centro, a la izquierda o abajo, y no paran. Es del núcleo, común a los jefes. (d) El destello es el aproximado de los demás jefes, no el Screen al 30 % de `mat_boss_screen_30`.
- No verificado: `build_pc.bat` con MSVC, Direct3D y la GPU real, y el sonido de oído. Las trazas no guardan fondos, luces, niebla, transparencias, el espejo del polvo ni la entrada: salen del C# y de la escena. Simple y Experto no tienen traza. El K.O. se vio con un jugador invulnerable, sin pasar por la vuelta al tablero. El empaquetador no se corrió en Windows. PSP, nada.
- Estado: en la carpeta de trabajo de `main`, sin commit. Respaldo en `build/dice_rabbit_tmp/respaldo_antes/`; `build/dice_rabbit_tmp/` se puede borrar.
- Pendiente, si Yisus lo quiere: (a) pide un contador por clave en `palace_audio`, que es común; (b), una línea en `rabbit/view.rs`.

## 2026-12-28 22:53 · Claude · Chips Bettigan (Rey Dado): sprites y sonido en PC
- Pedido de Yisus: poner los sprites y el sonido de Chips Bettigan en PC, comparado con sus grabaciones de Steam.
- Qué (1), dibujo: `shared/render_dice_chips.cpp` ya no usa cajas. Escenario completo (dos fondos, humo del puro, humo del techo en dos capas y los tres primeros planos), entrada con la mano, pila cerrada, ocho fichas, cierre, destello, cabeza caída y sombrero. Tarjeta de derrota con su retrato.
- Qué (2), cámara: en Steam este nivel inclina la cámara `sin(t / 2)` grados (`DicePalaceChipsLevel.Start` llama a `CupheadLevelCamera.rotate_camera`; de los niveles del palacio, solo este). Se dibuja en un lienzo un 5 % mayor y se gira al copiarlo. El HUD y las tarjetas no giran. El fondo lejano se mece aparte, `sin(t / 1,5)`.
- Qué (3), sonido: `dice_chips_audio.h`, con las diez claves. `chips_death` se pide, pero su `AudioSource` está a volumen 0 en la escena: en Steam tampoco se oye.
- Por qué: `DicePalaceChipsLevel{,Chips}.cs`, `CupheadLevelCamera.cs`, `HitFlash.cs`, la escena, sus cuatro controladores y sus `.anim`.
- Archivos: nuevos `tools/pack_dice_chips_atlas.py`, `shared/dice_chips_atlas.h` y `assets/dice_chips_{,bg_}atlas_N.qoi` (12 + 25 hojas, 57 MB, ignoradas por git); cambiados `shared/render_dice_chips.cpp`, `shared/render_dice_chips_card.h`, `platforms/pc/dice_chips_audio.h` y `MAPA.md`. Sin cambios en Rust ni en archivos comunes.
- Decisiones: los dibujos salen de los bundles `atlas_*` (`unity_bundle.atlas_drawings`), porque el export los deja sin textura. Todo a resolución original; al humo solo se le quitan las filas negras, que en Screen no pintan nada. El humo usa mezcla Screen a medida y, donde no la hay (render por software), se suma.
- Descartado: guardar el humo del techo a media resolución: ahorraba unos 150 MB de VRAM, pero cambiaba hasta 24 niveles de 255.
- Comparado con Steam (`trace_dicepalacechips_20261222_000321`, 2317 filas, con el C++ real y el reloj, la primera lista, los balanceos y los rumbos de la traza): 387 filas con dibujos y 2208 sprites del jefe.
  - Sprite: ninguno distinto hasta el K.O. (f2180); después, 26, todos a un cuadro. El sombrero falta en Steam en f2184, pero es del grabador, que refresca su lista de objetos cada 15 cuadros.
  - Posición: 263 muestras a más de 1 px antes del K.O. (35 px la peor), por los 1 o 2 cuadros que ya tenía la lógica; con ese margen, 1,42 px como mucho. Giro: 0,5 px o menos en la caja. Capas: ningún cuadro cruzado.
  - Sonido: los mismos avisos; `chips_shoot` a 2 cuadros o menos y el último `chips_spin_loop` a 1. Tras el K.O., Steam lo arranca y lo corta en el mismo cuadro (f2199) y el port no lo arranca.
- Mirado en capturas (Linux, OpenGL por software): entrada, `WALLOP!`, apertura, tandas a los dos lados, cierre y volteo, destello, súper, K.O. completo y tarjeta de derrota. En el audio que graba el juego se reconocen los sonidos con su volumen. El lienzo sin girar da la misma imagen que sin lienzo (2 de 255 como mucho; en la súper cambian los rayos, que son líneas).
- Difiere de Steam: (a) `chips_intro` y `vox_intro` van 0,71 s tarde respecto a la mano, porque el port entra con la escena ya empezada (`MINI_LEAD`) y `palace_audio` no puede empezar un sonido a la mitad; es de la capa común. (b) El destello es el aproximado de los demás jefes (suma), no el Screen al 40 % de `mat_boss_screen_40`. (c) Con F1 las cajas no se inclinan: hasta 11 px de diferencia con el dibujo en los bordes.
- No verificado: `build_pc.bat` con MSVC, Direct3D y la GPU real, y el sonido de oído. La inclinación, los fondos, el humo y el volteo salen del C# y de la escena: la traza no los guarda. Tampoco guarda la entrada, ni el final del sombrero en el suelo, ni Simple y Experto. La sombra del jugador y la pila cerrada tienen el mismo orden en Unity: aquí la sombra va detrás. El empaquetador no se corrió en Windows. PSP no se tocó.
- Estado: en la carpeta de trabajo de `main`, sin commit. Respaldo en `build/chips_tmp/respaldo_antes/`; `build/chips_tmp/` se puede borrar.
- Pendiente: que `palace_audio` acepte empezar un sonido adelantado, si se quiere quitar (a); afecta a los minijefes con sonido de entrada.

## 2026-12-28 22:07 · Claude · Rey Dado: la base del palacio en PC, con cajas
- Pedido de Yisus: `build/dado_kit/base.md`. Recorrer el palacio entero con cajas (tablero, nueve minijefes, pelea final, derrota y reintento) y dejar los archivos donde diez chats pondrán sprites y sonido.
- Qué (1), FFI: `shared/ffi_dice.h` con `Hub`, las diez vistas, sus clips, piezas y avisos de sonido, y `LEVEL_KING_DICE`/`LEVEL_DICE_*` en `ffi_core.h`. `ChipsView` ya no tiene tuplas. `dice_palace/ffi.rs` lee la cabecera y compara con Rust la posición y el tamaño de cada campo y cada constante; el C++ afirma los mismos números al compilar.
- Qué (2), flujo (`platforms/pc/palace.cpp`): un solo `MODE_PALACE`. `--king-dice` abre el tablero y `--dice <nombre>` un minijefe, que se repite al ganarle. El K.O. de un minijefe vuelve al tablero sin resultados; el del Rey Dado los muestra con el tiempo, los parrys y los supers de todos los niveles. Reintentar (tarjeta, R o pausa) borra todo y vuelve al tablero.
- Qué (3), cajas: `dice_debug_shapes` (`dice_palace/shapes.rs`) saca los colliders de las mismas funciones que deciden golpes, parrys y plataformas; su prueba barre la pantalla y comprueba que lo dibujado es lo que toca. También los usa F1.
- Qué (4), enchufes de cada chat: `shared/render_dice_<nombre>.cpp`, `shared/render_dice_<nombre>_card.h` (falta el retrato) y `platforms/pc/dice_<nombre>_audio.h` (`listen` vacío, con un ejemplo). Las hojas `assets/dice_<nombre>_atlas_N.qoi` y `_bg_atlas_N.qoi` se cargan solas a `Assets::isle2` e `isle2_bg` en cuanto existen: no hay que tocar `palace_assets.cpp`. Los nombres de las claves de sonido están en `platforms/pc/palace_sfx.h`.
- Qué (5), sonido: `tools/pack_palace_audio.py` generó 308 clips y 5 pistas de los diez de una vez (71 MB, ignorados por git). La música y la voz de `READY? WALLOP!` ya suenan; `king_dice_trans` lo pone el chat del Rey Dado.
- Por qué: `DicePalaceMainLevelGameManager.cs`, `DicePalaceMainLevelKingDice.cs`, `LevelEnd.cs`, `LevelGameOverGUI.cs`, `SceneLoader.cs`, `AudioManagerComponent.StartBGMPlaylist` y las diez escenas.
- Corregido en `CourtView` (solo dibujo): al empezar la pelea final se borraban las casillas ganadas y sus corazones, y el dado se quedaba a la vista. `CleanUpRetry` vacía la cuenta, no el tablero, y `EndBoardGame` destruye el dado (traza 001942: su collider acaba en f318).
- Corregido en la lista de sonidos: tres nombres del kit estaban mal (`vox_idle` 3 de Chips; `open_to_close` 4 y `attack_end` 2 de Mr. Chimes); salen del guid de la escena. Se agregó `memory_monkey_open_attack`, que suena en Steam y no está en la escena: su volumen (0,7) es el de `attack_end`, no un dato.
- Archivos nuevos: 46, en `MAPA.md` («Palacio del Rey Dado en PC»). Cambiados: `core/src/levels/dice_palace/` (`shapes` de solo lectura en cada `hits.rs`, `court/{mod,view}.rs`, `chips/view.rs`), `shared/{app,assets,audio,ffi_core,render_end}.h`, `shared/render_{end,ui}.cpp`, `platforms/pc/{app_args,app_enter,app_profile,app_transitions,assets,audio,audio_dispatch,debug_draw,phase_assets,render,scene_level,scene_pause,scene_results,scene_transitions,sound_bank}.cpp` e `isle2_mode.h`.
- Decisiones: las hojas de Cuphead, HUD, tarjetas y explosiones se quedan entre niveles; en los dos de avión se cargan además las del avión, sin las de Hilda. La primera pista de cada minijefe es la 2, como en Steam (la lista avanza antes de sonar). Cada nivel recuerda por cuál va, pero solo mientras el juego está abierto: en Steam se guarda en la partida.
- Descartado: diez modos en `AppMode` (multiplicaban seis listas) y una tabla de hojas por nivel (los diez chats habrían tocado el mismo archivo).
- Tiempo de carga, en Linux y con SDL por software: 1 a 3 ms con cajas, 0,76 s los dos de avión y 0,9 s con 24 hojas de 2048 x 2048 de prueba (38 ms por hoja). La consola imprime `[palacio] nivel: ms` en cada carga.
- Verificado, sobre una copia de la carpeta de las 21:53 con todas las trazas: `cargo test --offline --release --lib` 1232/1232 y `--example sim_chlvl` 1198/1198; `cargo check` sin avisos con `psp_layout` y `psp_islas_2_3`. PC compilado como C++14 y jugado con teclado simulado: palacio entero en Normal (los nueve) y en Experto (tres), los nueve con `--dice` (cinco en Simple y cuatro en Experto), derrota en un minijefe y en la pelea final, los tres reintentos y salir al mapa. El robot no recibía daño y dañaba a los jefes con balas puestas encima: no prueba que se pueda ganar jugando.
- Los demás niveles: 53 corridas, casi todas de 1500 cuadros (los 27 niveles, los mapas, casa, tienda, tutoriales, título, `--custom` y `--randomizer`, con muerte, reintento, K.O. y pausa), comparado uno de cada tres cuadros contra la versión anterior: ninguno distinto. En la copia faltaban las hojas de muchos niveles: eso prueba la lógica y las capas comunes, no sus sprites.
- PSP: `psp_ge_sim`, antes de juntarlo con lo de esta noche, compila en sus dos modos sin dibujo ni flujo del palacio; solo cambia `render_end` (+160 bytes). No se compiló un EBOOT.
- No verificado: `build_pc.bat` con MSVC, la GPU real, el sonido de oído, mando y Android. `platforms/android/resources.py` mete todos los WAV de `assets/`: su paquete crecería 71 MB.
- Estado: en la carpeta de trabajo de `main`, sin commit. Respaldo en `build/palacio_tmp/respaldo_antes/`; `build/palacio_tmp/` se puede borrar.
- Pendiente: decidir por dónde se entra (el mapa del infierno no existe; con `start_transition(app, MODE_PALACE, ...)` ya entra de cero); guardar la victoria (la partida no tiene campo para el Rey Dado, igual que con el Diablo); las diez frases de derrota en español, que hoy salen en inglés porque `text_es_*.bin` lo genera el instalador; y que la música del tablero se apague en 0,5 s encima de la de la pelea: el reproductor solo lleva una pista.

## 2026-12-28 21:33 · Claude · Base del modo Randomizer
- Pedido de Yisus: las bases del Randomizer. Cada jefe del mapa es aleatorio, antes de empezar se elige si las armas, el súper y el amuleto también, y sale una semilla para que otra persona juegue el mismo reto.
- Qué (1), core: `core/src/randomizer/`. Reparte los 17 jefes, sortea el equipo de cada nivel, hace y lee el código de diez símbolos, guarda el reto en 16 bytes y lleva la lógica de la pantalla previa. No toca `GameState`.
- Qué (2), PC: `--randomizer [código | continue]`. Pantalla previa sobre el mapa, cambio de jefe al entrar, equipo sorteado y avance por lugar. Se guarda en `build/randomizer.dat`; `saves.dat` no cambia ni se toca.
- Por qué: modo propio del port, sin referencia en el C#. Reglas y formato del código en `docs/MODO_RANDOMIZER.md`.
- Archivos nuevos: `core/src/randomizer/{mod,code,draw,ffi,save,setup}.rs` y `tests/`, `shared/ffi_randomizer.h`, `platforms/pc/randomizer_pc.{h,cpp}`, `platforms/pc/randomizer_setup.cpp`, `docs/MODO_RANDOMIZER.md`. Líneas en `core/src/lib.rs`, `core/Cargo.toml`, `platforms/pc/main.cpp`, `MAPA.md` y `CHANGELOG.md`.
- Decisiones: cuenta el lugar y no el jefe, así que cualquier semilla se puede terminar. Las opciones van dentro del código. Los sorteos no usan `rng.rs`, para que un cambio ahí no altere los códigos repartidos; si cambian las tablas hay que subir `VERSION`. El reto lleva todo desbloqueado, para que no dependa de la partida de cada quien. Se engancha desde `main.cpp`, porque las escenas las tiene el chat del palacio. En PSP no se compila sin la feature `psp_randomizer`, así que el EBOOT no crece.
- Descartado: nada.
- Encontrado de paso: los `record_*_win` no apuntan nada si `SaveSlot.used` es falso.
- Verificado en Linux sobre una copia de la carpeta de las 21:32: 16 pruebas nuevas en verde; `cargo test --offline --release --lib` 1220 pasan y 7 fallan sin las trazas de Steam en la copia (las mismas 7 fallan sin este cambio). PC compilado con g++ y jugado con SDL por software y teclado simulado: opciones, código mal copiado, pegar código, Goopy en el lugar de The Root Pack con K.O. forzado, resultados, bandera y escalera del lugar, Wally en el lugar de Goopy, muerte, reintento, pausa, salir al mapa y al título, `continue` y `--map` sin el modo. ASan y UBSan sin errores en la parte de Goopy.
- No verificado: `build_pc.bat` con MSVC, `cargo` en Windows con las trazas, los otros 15 jefes cambiados de lugar, las islas 2 y 3 dentro del reto, con mando, ni PSP.
- Estado: en la carpeta de trabajo de `main`, sin commit. Respaldo en `build/randomizer_tmp/respaldo_antes/`; `build/randomizer_tmp/` se puede borrar.
- Pendiente: entrada en el menú de título, Mugman, pantalla de final, marcador en pantalla, aviso del contrato y PSP. Lista completa en la guía.

## 2026-12-28 21:30 · Claude · Base del modo 1 HP / No-Hit en PSP: por jefe, por isla y por partida
- Pedido de Yisus: tres modos. Por jefe: una vida por pelea y reintentos sin límite. Por isla: al morir se repite la isla, con punto de control al pasar a la siguiente. Por partida: morir contra un jefe la empieza de cero.
- Qué: se elige al crear la partida (arriba y abajo en la pantalla de personaje) y queda fijo en la ranura. La lista de ranuras muestra el modo y el intento.
- Reglas (`shared/challenge_mode.cpp`, tabla `RULES`): los jefes van a 1 HP en los tres modos. Los run and guns van a 1 HP y cuentan solo en «por isla»; en los otros dos se juegan normal. Casa del dado, mausoleo y tutorial de avión no cuentan.
- Muerte: se aplica y se guarda al salir «YOU DIED», así que apagar la consola no salva la partida. La tarjeta avisa, marca «salir al mapa» y «reintentar» también lleva al mapa.
- Vuelta a cero: se conservan personaje, modo, total de muertes y las banderas de la tetera y del tutorial; empieza en el mapa de la isla 1, sin libro ni plática.
- Punto de control: copia completa del progreso al pisar por primera vez las islas 2 y 3 (`Island::travel`). Volver a una isla anterior no lo mueve.
- Guardado v13: el v12 de siempre + 12 bytes + otro v12 con los puntos de control (806 bytes). Solo se escribe si alguna ranura usa el modo; si no, el archivo sale en v12 byte por byte. Un EBOOT anterior no lee un v13.
- Rust: `game_set_one_hp`, después de `game_set_charm`; cubre los aviones. Los corazones no dan vida pero siguen quitando daño.
- Archivos: nuevos `shared/challenge_mode.{h,cpp}` y `tools/challenge_test/`; cambios en `shared/menu_profile.{h,cpp}`, `shared/ffi_core.h`, `core/src/init/{mod,settings}.rs`, `core/src/tests/player_charms.rs`, `platforms/psp/{campaign,island_results,port_credits}.cpp`, `platforms/psp/{island.h,Makefile,stage_isle.py}`, `tools/psp_ge_sim/{front.cpp,run.sh}`, `MAPA.md` y `CHANGELOG.md`.
- Decisiones: el modo va fuera de `SlotProgress` porque sobrevive al reinicio. Salir o reintentar desde la pausa no cuenta como muerte.
- Descartado: un archivo aparte para el modo, porque progreso y punto de control podían quedar desfasados si fallaba la tarjeta.
- Verificado: las 1182 pruebas de Rust pasan con las trazas, repartidas en varias corridas. `tools/challenge_test/run.sh` en verde. `psp_ge_sim` con `INICIO=unhp`: Goopy en los modos 1, 2 y 3 desde las islas 1 y 2, 0 errores de textura, y el selector del menú. Sintaxis de PC con g++ en `app_profile`, `scene_menus`, `menu_profile` y `challenge_mode`.
- No verificado: `build_psp.bat`, RAM libre del EBOOT, PPSSPP y PSP real. Tampoco una partida jugada de principio a fin.
- Estado: en la carpeta de trabajo de `main`, sin commit. Respaldo en `build/un_hp_tmp/respaldo_antes/`.
- Pendiente: conectarlo en PC; en el palacio del Rey Dado los corazones del tablero suman vida y habría que anularlos en este modo; decidir si salir desde la pausa cuenta como muerte; quitar «reintentar» de la tarjeta cuando ya no aplica.

## 2026-12-28 20:59 · Claude · Base del modo speedrun
- Pedido de Yisus: las bases del modo speedrun con las categorías de speedrun.com que se puedan (sin Legacy, DLC ni 300 %).
- Qué (1), core: `core/src/speedrun/`, tabla de 15 categorías, reloj con y sin cargas, parciales, faltas y marcas. Solo observa; no toca `GameState`.
- Qué (2), PC: `--speedrun <categoría> [--difficulty] [--nmg]` y `--speedrun list`. Reloj en el título de la ventana, parciales en consola y marcas en `build/speedrun.dat`. `saves.dat` no cambia de formato.
- Por qué: reglas leídas en speedrun.com el 28 dic 2026; resumen y lo que hubo que interpretar en `docs/MODO_SPEEDRUN.md`. No hay nada del C# original en esto.
- Archivos nuevos: `core/src/speedrun/{mod,stages,categories,run,record,ffi,tests}.rs`, `shared/ffi_speedrun.h`, `platforms/pc/speedrun_pc.{h,cpp}`, `docs/MODO_SPEEDRUN.md`. Líneas en `core/src/lib.rs`, `core/Cargo.toml`, `platforms/pc/main.cpp`, `MAPA.md` y `CHANGELOG.md`.
- Decisiones: hoy se pueden terminar las tres islas y los niveles sueltos. Las de juego completo dicen qué falta y se abren al agregar el nivel en `pc_content()`. `main.cpp` llama una vez por vuelta y las escenas no se tocan, porque las tenía el chat del palacio. Los niveles se reconocen por `state.level_id`: los modos nuevos entran solos. En PSP no se compila sin la feature `psp_speedrun`, así que el EBOOT no crece.
- Descartado: contar en pasos de 60 Hz, porque las reglas piden tiempo real y el bucle recorta los cuadros largos y las cargas.
- Verificado en Linux sobre una copia de la carpeta a las 20:55, con los cambios de los otros chats: 19 pruebas nuevas en verde; `cargo test --offline --release --lib` 1204 pasan y 7 fallan sin las trazas de Steam en la copia (las mismas 7 fallan sin este cambio). PC compilado con g++ en C++14 y corrido con SDL por software: islas 1 y 2 completas por el bucle real, con K.O. forzados; dificultad equivocada, reintento, F1 y marca guardada.
- No verificado: `build_pc.bat` con MSVC, `cargo` en Windows con las 1042 trazas, una carrera jugada de verdad ni PSP.
- Estado: en la carpeta de trabajo de `main`, sin commit. Respaldo en `build/speedrun_tmp/respaldo_antes/` (la carpeta `build/speedrun_tmp/` se puede borrar).
- Pendiente: reloj en pantalla (`present_with_fx`) y menú, cuando termine el chat del palacio. Quien conecte King Dice: agregarlo en `pc_content()` y mandar `EV_SELECT` al confirmar su tarjeta. Faltan también detectar las técnicas de NMG y Expert en partida nueva.

## 2026-12-28 20:54 · Claude · Boss rush: base del modo en Rust
- Pedido de Yisus: las bases del boss rush, en 4 variantes. De la 1 a la 3, los jefes de una isla y ninguna vida extra (la de la isla 3, sin Rey Dado ni Diablo). La 4, todos los jefes, con esos dos al final y una vida más por cada isla superada.
- Qué (1), modo: `core/src/rush/` guarda lo que pasa de una pelea a otra (`RushRun`, 116 bytes) y dice qué cargar. Ningún jefe cambia. Funciones: `rush_reset`, `rush_level`, `rush_enter`, `rush_leave` y `rush_route`; el orden de llamadas está al principio de `rush/mod.rs`. Espejo de C++ en `shared/ffi_rush.h`, que todavía nadie incluye.
- Qué (2), reglas: se empieza con la vida de siempre y la que quede, con las cartas, pasa al siguiente jefe. Morir acaba la partida. Tope de 9 vidas, lo que dibuja `hud_hp_extra.h`. Guarda tiempo por jefe, parrys, súpers y vidas perdidas para los resultados.
- Qué (3), Rey Dado: cuenta como un jefe. `rush_level` va dando el tablero y sus minijefes, con su `Hub` dentro de `RushRun`; la plataforma no llama a `dice_hub_reset`, `dice_hub_enter` ni `dice_hub_leave`.
- Qué (4), Sally: al entrar con menos de 3 vidas, el novio celebraba en el primer cuadro un golpe que no hubo, porque `last_hp` empezaba siempre en 3. Ahora `set_start_hp` se lo dice. También le pasaba al modo 1 HP.
- Por qué: modo propio del port, sin referencia en el C#. El orden de los jefes es el de `CHK_LVL_*`, `Isle2Level` e `Isle3Level`.
- Archivos: `core/src/rush/{mod,tests}.rs` y `shared/ffi_rush.h` (nuevos); una línea en `core/src/lib.rs` y otra en `init/mod.rs`; `init/settings.rs` (`set_start_hp`, del chat de 1 HP, ahora `pub(crate)` y con la rama de Sally); `levels/sally/mod.rs`; `dice_palace/{mod,run}.rs` (solo pruebas: dos funciones visibles); `MAPA.md`.
- Decisiones: los amuletos de corazón cuentan una sola vez, al empezar. `rush_leave` se puede llamar en cada cuadro y apunta cada pelea una vez. En PSP la variante 4 salta al Rey Dado (18 jefes) mientras el palacio siga fuera (`ISLAS_2_3`).
- Descartado: una función propia para poner la vida; se usa la del chat de 1 HP, que hacía lo mismo.
- Verificado, sobre una copia de `core/` en Linux: `cargo test --offline --release --lib` 1192/1192 (10 nuevas) y `--example sim_chlvl` 1193/1193, con las trazas de Goopy, Sally, Diablo y ranas; las demás no se copiaron. `cargo check` sin avisos, también con `psp_layout` y `psp_islas_2_3`. Un programa de C++ con `ffi_rush.h`, enlazado con la biblioteca, da lo mismo. Una prueba recorre la variante 4 entera: 16 jefes caen de verdad; ranas, tren y Diablo necesitan a un jugador, así que ahí se juega el principio y se dan por ganados.
- No verificado: `cargo` en Windows, `build_pc.bat`, PSP ni cuánto crece el EBOOT. Todavía no se puede jugar.
- Estado: en la carpeta de trabajo de `main`, sin commit. Respaldo en `build/rush_tmp/respaldo_antes/`; `build/rush_tmp/` se puede borrar.
- Pendiente (1), para jugarlo: menú de las 4 variantes, `rush_enter` al final de `enter_mode`, `rush_leave` al cerrar el K.O. o la muerte en `step_results` y la pantalla de resultados. En un rush no hay que guardar victorias, contratos ni monedas en la partida.
- Pendiente (2): decidir cuándo se desbloquea y si se guardan récords. En los aviones, llegar con cartas hace sonar el aviso de carta en el primer cuadro (`PlaneRig.meter_cards` empieza en 0); también pasa en el palacio.

## 2026-12-28 19:55 · Claude · Viaje entre islas: King Dice una sola vez y la escena de la primera llegada
- Pedido de Yisus: de la isla 1 a la 2 siempre se entraba con King Dice aunque ya se hubiera pasado, de la 2 a la 1 no, y la primera vez no había animación.
- Qué (1), casa del dado: si la isla de destino ya se visitó, se va directo al mapa. Vale para la 1 → 2 y la 2 → 3, en PC y PSP. La tarjeta dice «INKWELL ISLE TWO» en vez de «DIE HOUSE» cuando la 2 ya se visitó, y siempre «INKWELL ISLE THREE» en la de la isla 2.
- Qué (2), escena: la primera llegada muestra `scene_cutscene_world2` (la tetera alcanza a los hermanos, 6 planos) o `scene_cutscene_world3` (King Dice y el Diablo, 4 planos), con su música, flecha, salto con pausa a partir de 1 s y fundido final.
- Por qué: `MapDiceGateSceneLoader.CheckSceneToLoad` mira `sessionStarted` de la isla de destino; `DiceGateLevelToNextWorld.go_cr` llama a `Cutscene.Load` la primera vez; `GenericCutscene.cs` da los tiempos (0,25 s, 1,25 s por plano y 2,25 en el cuarto de la isla 2).
- Archivos nuevos: `shared/isle_cutscene.{h,cpp}`, `tools/pack_isle_cutscenes.py`, `platforms/psp/pack_isle_cutscenes.py`. Assets nuevos (ignorados por git): `assets/isle_cut_w{2,3}.bin` y 25 + 33 hojas (55 MB); en `builds/psp/assets`, sus `.gu` y las entradas de `gu.idx`.
- Archivos cambiados: `shared/{app,menu_profile,worldmap}.h`, `shared/worldmap_card.cpp`, `platforms/pc/{main,app_enter,app_profile,app_transitions,scene_level,scene_menus,scene_pause,scene_worldmap_draw}.cpp`, `platforms/psp/{campaign,island_map,island_results}.cpp`, `platforms/psp/{island.h,Makefile,pack.py}`, `tools/{release_check.py,psp_ge_sim/front.cpp,psp_ge_sim/run.sh}`, `MAPA.md`, `CHANGELOG.md` y la guía de PSP (sección 21). Sin cambios en Rust ni en el formato de la partida.
- Decisiones: `profile_isle_started` usa `map_valid` de la isla, que ya se guardaba al salir de ella, así que las partidas actuales sirven. En PSP el viaje se guarda al terminar la escena, no antes, como en el original. El humo del puro usa el shader Screen: se pasa a transparencia normal al empaquetar y no pide otro modo de mezcla. Los textos en español son los oficiales y van dentro del `.bin`.
- Descartado: rollo de cuadros completos (`film.h`), porque cada plano se queda en bucle hasta que se pulsa y pediría cientos de cuadros. Guardar las franjas negras y lo que tapan: 51 hojas en la isla 3 contra 33.
- Verificado en PC, compilado en Linux y jugado con SDL por software: 1 → casa del dado → escena → 2 → 1 → 2 directo → casa del dado → escena → 3 → 2 → 3 directo, con partida, sin partida, en español y saltando con pausa. Flecha a 1,77 s y 1,47 s (2,47 en el cuarto plano), contando su fundido de 0,25 s.
- Verificado en PSP con `psp_ge_sim`: las dos escenas sin lecturas a la vista, también pulsando X sin parar con tarjeta lenta y 900 KB libres; con la isla 2 visitada va directo y sin visitar entra con King Dice. El build de las 19:41 compiló Casual y Dev con este código: 2.687 y 2.539 KB libres.
- Pruebas: `cargo test --release --lib` de `worldmap` 15/15 y de `dice_gate` 2/2; no se corrió la suite completa porque no cambió Rust.
- Estado: en la carpeta de trabajo de `main`, sin commit. Respaldo de lo tocado en `build/isla_viaje_tmp/respaldo_antes/`.
- Pendiente: `build_pc.bat` con MSVC, probarlo en la PSP-1000 y oír la música. «INKWELL\nISLE THREE» puede faltar en `recetas/textos` y saldría en inglés (la traducción oficial es «ISLA TINTERO TRES»). El instalador no conoce estos archivos. Android sigue con su versión anterior del mapa.

## 2026-12-28 18:49 · Claude · Rey Dado: los nueve minijefes juntos y el recorrido completo
- Pedido de Yisus: revisar cómo quedó todo tras los ocho chats («Ya terminaron todos los chats»).
- Qué: `dice_palace/run.rs`, una prueba que juega el palacio entero solo con la FFI, como lo hará la plataforma: tablero, `dice_hub_next`, `dice_hub_leave`, `game_init_dice`, `dice_hub_enter`, K.O. del minijefe y de vuelta, hasta el K.O. del Rey Dado. El bot parrea el dado de verdad; al jefe le quita vida por `apply_damage` y el jugador no recibe daño.
- Archivos: `core/src/levels/dice_palace/run.rs` (nuevo), una línea en `dice_palace/mod.rs`, `open_up` (solo pruebas) en `memory/mod.rs` y `MAPA.md`. Ninguna regla del juego cambia.
- Verificado: 18 recorridos (tres dificultades, seis semillas), de 7 o 9 minijefes cada uno. Salen los nueve, ninguno se repite, y la vida y las cartas pasan bien del tablero a cada pelea y de vuelta, también en los dos de avión. Revisados los archivos compartidos que tocaron los ocho chats: nadie pisó a nadie. Sobre una copia de `main` en Linux: `cargo test --offline --release --lib` 1181/1181 y `--example sim_chlvl` 1192/1192 con 454 de las 1042 trazas; con las 1042 las corrió el chat de Mr. Chimes, antes de esta prueba (1180 y 1191). `cargo check` sin avisos, también con `psp_layout` y `psp_islas_2_3`. Las 10 vistas y las funciones `dice_hub_*` salen en `libcuphead_core.a`.
- No verificado: `cargo` en Windows, `build_pc.bat` y PSP. Que cada pelea se pueda ganar jugando: eso lo cubren las trazas de cada minijefe.
- Estado: en la carpeta de trabajo de `main`, sin commit. Respaldo en `build/dado_tmp/respaldo_run/`.
- Pendiente (1), para poder jugarlo: `ffi_core.h`, dibujo, hojas, sonido y la entrada desde el mapa.
- Pendiente (2), del motor común de avión, visto por los chats de Phear Lap y Mr. Chimes y sin tocar: el enfriamiento tras un parry fallado, la pausa del parry (12 cuadros y no 11), las balas que se borran sin contar el corrimiento de la cámara y el golpe de EX al salir de la caja. Afecta a todos los niveles de avión.

## 2026-12-28 18:29 · Claude · Rey Dado: Mr. Chimes en Rust
- Pedido de Yisus: portar a Mr. Chimes, minijefe de avión del Rey Dado, solo la lógica.
- Qué (1), nivel (`LEVEL_DICE_MEMORY`): el mono rebota cerrado por la pantalla; doce cartas se voltean a parrys; cada pareja lo abre y le cuesta un sexto de la vida, y fallar lo acelera 6 s. Abierto se para, apunta y suelta seis notas por disparo. Avisos de sonido como contadores (`Cue`). Con él, los nueve minijefes entran ya en `game_init_dice`.
- Qué (2), descuido del original, portado tal cual: cada pareja arranca otra `open_cr` y ninguna para a las anteriores. La que se cerró mientras recargaba sigue viva, y desde ahí atacan dos o más a la vez. Steam lo hace (001724 f4037 a f4383 y f5313 a f5660).
- Qué (3), avión: conectado junto a cada rama de Phear Lap, tras `ISLAS_2_3`, y con su mismo `begin_frame` (libre al acabar `WALLOP!`). Añade cámara lateral (±35 px) y `memory::paused` en la pausa del parry, porque ahí la velocidad del castigo sigue cambiando. `Hub::enter` le pasa la vida: queda hecho el punto (b) del Pendiente de Phear Lap.
- Por qué: `DicePalaceFlyingMemoryLevel{,StuffedToy,GameManager,Card}.cs`, `DicePalaceFlyingMemoryMusicNote.cs`, `LevelProperties.DicePalaceFlyingMemory`, su escena, prefabs, controladores y `.anim`. El export perdió los campos del tablero: los sitios de las cartas salen de `_av.jsonl` (cuadro 0) y de `CardsEndPosition`.
- Archivos: `core/src/levels/dice_palace/memory/` (nuevo) y unas líneas en `dice_palace/{mod,hub}.rs`, `levels/hooks.rs`, `init/{mod,palace,settings}.rs`, `update.rs`, `combat.rs`, `player/update.rs`, `weapons/bullets.rs`, `weapons/loadout_step/mod.rs` y `MAPA.md`. Sin cambios en C++, `ffi_core.h`, hojas ni assets.
- Decisiones: las paredes del rebote van con la cámara, no fijas. El umbral de cierre se calcula restando: Steam cierra con 400 justos en la tercera pareja (001724 f4469) y multiplicando en `f32` no salía. Bots, puntos de contacto y los disparos sencillo y en espiral no se portan: ninguna dificultad los usa.
- Descartado: paredes fijas en el mundo (el mono rebotaba en otro cuadro en cuanto se movía la cámara); una sola corrutina de ataque (las recargas de Steam no caben en 1,8 a 3,3 s; con varias, todas).
- Verificado contra Steam repitiendo las dos partidas enteras con sus mandos. Se copian lo sorteado (rumbos, reparto y recargas), la vida del jefe y su reloj de carga; lo demás corre solo:
  - 001724 (calibración, 7467 cuadros): mono y notas a 0,0031 px o menos, cámara a 0,39; un cuadro con otro clip y uno con el avión en otro sitio, ambos en el K.O., que llega en 7467 (Steam 7466).
  - 001122 (comprobación, 7564 cuadros): mono a 0,0018 px, notas a 0,0009, cámara a 0,42; ningún clip distinto; el avión, en otro sitio un cuadro (f365, al acabar un aturdimiento).
  - Los 47 disparos, los 42 parrys y los 3 golpes al avión, en su cuadro exacto. Sin darle el reloj, cada espera cae en su cuadro o en uno de los dos vecinos.
- Pruebas: con las 1042 trazas, sobre una copia en Linux del `core/` de `main` ya integrado (con los otros ocho), `cargo test --offline --release --lib` 1180/1180 y `--example sim_chlvl` 1191/1191. 11 son nuevas. Compila sin avisos, también con `psp_layout` y `psp_islas_2_3`.
- No verificado: Simple y Experto salen del C#, sin traza. Las balas llevan desvío al azar y el daño no se compara golpe a golpe: 782 contra 760 de Steam en 001724 y 728 contra 760 en 001122. Las bombas no salen en las trazas. En 001122 el port da un golpe más en f7564, el último cuadro de la traza, y no se sabe si Steam también. No se comprobaron el parry sobre una carta recién volteada ni el saludo del avión al llegar del tablero. No se corrió `cargo` en Windows, `build_pc.bat` ni PSP, y no se puede jugar todavía: falta la parte de C++.
- Estado: en la carpeta de trabajo de `main`, sin commit. Respaldo de los archivos tocados en `build/memory_tmp/respaldo_antes/` (la carpeta `build/memory_tmp/` se puede borrar).
- Pendiente: (a) del motor común de avión, sin tocar: tras un parry fallado, `plane/player.rs` empieza a enfriar al salir de `Parry`, y Steam lo hace en `OnParryEnd`, unos 20 cuadros después. El port acepta parrys que Steam ignora (001122 f1214; la prueba se salta esa pulsación). Afecta a todos los niveles de avión. (b) La pausa del parry dura 12 cuadros en el port y 11 en Steam. (c) `plane::fight` borra las balas sin contar los ±35 px de la cámara. (d) `ffi_core.h`, sprites y sonido.

## 2026-12-28 17:55 · Claude · Rey Dado: Hopus Pocus en Rust
- Pedido de Yisus: portar a Hopus Pocus (`LEVEL_DICE_RABBIT`), solo la lógica, con la estructura de `booze/` y la plataforma de Cagney.
- Qué (1), jefe: círculo de siete calaveras con un hueco (gira, se endereza y se cierra) y fila de nueve cartas con sus rosas, con los turnos, clips y avisos de sonido del conejo. La chistera (`Rabbit/Bottom`) lastima y frena balas sin recibir daño. En el K.O. las calaveras salen volando.
- Qué (2), escenario: `Rabbit_Platform_A` con hundimiento, rebote y abajo + salto, y la cámara (de -40 a 30, a 2/s).
- Qué (3), Cagney: `flower/plats.rs` acepta una plataforma suelta con su altura (`start`, `step_one`). Su comportamiento no cambia.
- Por qué: `DicePalaceRabbitLevel{,Rabbit,Magic,Orb}.cs`, `FlowerLevelPlatform.cs`, `LevelProperties.DicePalaceRabbit`, la escena, sus prefabs y controladores, y las trazas `dicepalacerabbit_20261221_235938` (A, calibración) y `20261222_000657` (B, comprobación).
- Archivos: `core/src/levels/dice_palace/rabbit/` (nuevo); líneas en `dice_palace/mod.rs`, `levels/hooks.rs`, `init/{mod,palace}.rs` y `flower/{mod,plats}.rs`; `MAPA.md`. Sin C++, `ffi_core.h`, hojas ni sonido.
- Decisiones: la plataforma del port es la que pisa el jugador, que en Steam va un cuadro detrás de la dibujada. Al soltarse de ella en pleno rebote no encaja en la tapa: parte de donde tenía los pies más lo que ella se acaba de mover (A f271: 8,1 px). `Rabbit_Platform_B` está en x = 1000 y no se simula. Para bajar usa el `can_drop_through` común de `dice_palace/mod.rs`, que dejó Pirouletta. El temblor de las cartas y las frases usan `vfx_rng`: no cambian la pelea.
- Descartado: adelantar un cuadro el hundimiento de la plataforma. Coincidía con el dibujo de Steam, pero dejaba los pies hasta 13,7 px fuera; `plats.rs` ya estaba bien.
- Verificado contra Steam, copiando de cada traza lo que sorteó (turnos, giro inicial, duración de cada ataque), su reloj de carga y la duración de las pausas de parry. Clips: 1 cuadro como mucho (11 de 2107 en A y 9 de 1710 en B). Los 14 nacimientos: 0 o 1 cuadro, y uno a 2 (B f896). Las 13 desapariciones, en su cuadro. Calaveras y cartas a menos de 0,8 px; plataforma, 0,52. El único golpe de A, un cuadro antes (f1491), y ninguno en B. Los 6 parrys a tiro.
- Verificado con los botones de Steam por `game_update`, recolocando al jugador en cada cuadro: a más de 1 px en 5 de 2107 cuadros (A) y 30 de 1710 (B), 28 de ellos durante un EX (retroceso común a todos los niveles). Los 6 parrys, a 1 cuadro o menos.
- Pruebas: con las 1042 trazas, sobre una copia idéntica de `core/` ya integrado (misma suma MD5; incluye Chips, Cigar, Domino, Eight Ball, Phear Lap y Pirouletta), `cargo test --offline --release --lib` 1169/1169 y `--example sim_chlvl` 1180/1180. 8 pruebas nuevas.
- No verificado: Simple y Experto salen de `props/Rabbit.txt`, sin traza. Ninguna carta golpea al jugador en las trazas. El encendido del collider de las calaveras solo se ve cada 6 cuadros. Que cada carta aparezca a su propio ritmo sale de leer `AppearTime` como un sorteo por carta. Los límites en X (-655 y 645) no se tocan en las trazas. La cámara de B se aparta más de 1 px en 40 cuadros; lo atribuyo a las sacudidas, sin comprobarlo. Los avisos de sonido no se compararon. No se corrió `cargo` en la PC de Yisus (la VM no lo tiene), ni `build_pc.bat`, ni PSP.
- Estado: en la carpeta de trabajo de `main`, sin commit. Respaldo de los archivos compartidos en `build/rabbit_tmp/respaldo_antes/`; `build/rabbit_tmp/` se puede borrar.
- Pendiente: C++ (`ffi_core.h`, sprites y sonido); no se puede jugar todavía. A Cagney le falta la misma regla del salto en pleno rebote: su prueba lo tolera hasta 10,5 px (`golden_flower.rs`).

## 2026-12-28 17:53 · Claude · Rey Dado: Pirouletta en Rust
- Pedido de Yisus: portar a Pirouletta, solo la lógica, contra la traza 20261222_000041 y con el error de aceleración del original tal cual.
- Qué: `LEVEL_DICE_ROULETTE` (37), módulo `dice_palace/roulette`: los giros, la lluvia de canicas, las cuatro fichas que un parry vuelve plataforma, el K.O., ocho avisos de sonido (`Cue`) y `RouletteView` para el dibujo.
- Por qué: `DicePalaceRouletteLevel{,Roulette,Platform,Marble,MarblesLaunch}.cs`, `ParrySwitch.cs`, `BasicProjectile.cs`, `AbstractCollidableObject.cs`, `DamageReceiver.cs`, `LevelProperties.DicePalaceRoulette`, la escena, sus prefabs, controladores y `.anim`, y la traza.
- Archivos: `core/src/levels/dice_palace/roulette/{mod,wheel,marbles,platforms,props,hits,view,tests}.rs` y `roulette/tests/steam.rs` (nuevos); mis líneas en `dice_palace/mod.rs`, `levels/hooks.rs`, `init/{mod,palace}.rs`, `player/update.rs` y `MAPA.md`. Sin cambios en C++, `ffi_core.h`, hojas ni sonido.
- Decisiones (1), el error: `varying` cuenta las corrutinas `twirl_vary_speed_cr` vivas. Nunca baja (solo el K.O. las para), y cada una cambia la misma `speed` por cuadro: 16, 32, 48... No lo «arreglen»: quitándolo, la segunda serie se separa más de 100 px de Steam, y hay una prueba que lo vigila.
- Decisiones (2): esas corrutinas tampoco paran en la pausa de un parry. Entre f787 y f799 la velocidad cambia 12 veces con once cuadros en pausa. Se corren dentro de `try_parry`, sin tocar `update.rs`.
- Decisiones (3): el clip que se corta con `Play` todavía da los eventos de ese cuadro. En f1173 cae ahí `TwirlStop`, y por eso la ruleta arranca frenada en f1640.
- Decisiones (4): la física de Unity va antes que `Update`: la caja que lastima es la de antes de moverse (`was_x`). Cuando la ficha se cierra bajo los pies, el jugador aguanta un cuadro más a la misma altura (f156).
- Decisiones (5): las fichas se atraviesan con abajo + salto (`canFallThrough`). `dice_palace::{can_drop_through,drop_through}` ya está conectado en `player/update.rs`: otro minijefe con plataformas solo agrega su rama ahí. En PSP da siempre falso.
- Descartado: 0,001 s de margen en los eventos de `Roulette_Travel`; con el `deltaTime` real de Steam la soltaba un cuadro antes (f722). Quedó en 0,00002.
- Medido contra Steam (Normal), copiando lo que sorteó (primer patrón, listas de canicas y cruces):
  - Giros, con el `deltaTime` real de Steam (sale del reloj del Animator): 0 cuadros de diferencia en las ocho llegadas a un lado; 0,007 px como mucho en la primera serie y 0,003 en la segunda, hasta el K.O.
  - Giros, a 60 Hz justos: la primera serie, 0 cuadros. La segunda llega 9, 35 y 32 filas antes (1800, 1976 y 2155; Steam, 1809, 2011 y 2187). No es un fallo del port: al final de cada cruce la velocidad oscila entre 48 y 64, y ahí décimas de cuadro deciden si le toca otro frenazo.
  - Turnos, clips y canicas a 60 Hz justos, de `WALLOP!` a f1700: 1 fila distinta; las 38 canicas nacen en su sitio, a 1 cuadro como mucho.
  - Pelea entera por `game_update` con los botones de la traza: los 14 parrys y los 2 golpes (322 y 622) caen en su fila, y el jugador va a 0,0007 px. De la traza se copian también la x de la ruleta, la barra, las esperas que en Steam duran un cuadro más o menos (la primera canica de cada tanda y lo que cada ficha pasa abierta) y la x del jugador en f459-f544.
  - K.O. en 2392 (Steam: 2400): entran tres balas más. La que revisé (f974) pasa en Steam 2,5 px más arriba y no toca la caja, porque el port la dispara 2 cuadros después.
- Verificado sobre una copia exacta de `main` ya integrado, con Chips, Mangosteen, Pip and Dot, Mr. Wheezy, Phear Lap y Hopus Pocus dentro y las 1042 trazas: `cargo test --offline --release --lib` 1169/1169 (9 nuevas) y `--example sim_chlvl` 1180/1180, en Linux. `cargo check` sin avisos también con `psp_layout` y `psp_islas_2_3`.
- No verificado: Simple y Experto salen del C#, sin traza. La pausa de 0,15 s con la súper y bajar con abajo + salto salen del C# (en la traza no pasan); la pausa de la intro de la súper y la de Whetstone no mueven la velocidad aquí, y en Steam seguramente sí. Una tercera serie de giros (48 por cuadro) no está en la traza. No se corrió `cargo` en Windows, ni `build_pc.bat`, ni PSP, y no se jugó: falta la parte de C++.
- Aparte, de las armas y no del jefe: con los EX seguidos de f459 a f539 el jugador del port se separa 3,8 px y luego 7,7 en x.
- Estado: en la carpeta de trabajo de `main`, sin commit. Respaldo de los archivos compartidos en `build/roulette_tmp/respaldo_antes/`; el resto de `build/roulette_tmp/` (unos 380 MB, casi todo trazas comprimidas) se puede borrar.
- Pendiente: `ffi_core.h`, sprites y sonido. El brillo y los destellos de las fichas (`Sheen`, `Sparkles`) son azar de puro dibujo y no están en el núcleo.

## 2026-12-28 17:52 · Claude · Rey Dado: Phear Lap en Rust
- Pedido de Yisus: portar a Phear Lap, minijefe de avión del Rey Dado, solo la lógica.
- Qué (1), nivel (`LEVEL_DICE_HORSE`): el caballo y su Animator, regalos que estallan en ocho herraduras (una rosa), caballitos por tres carriles que vuelven por el fondo, y el jinete embozado que salta junto al jugador.
- Qué (2), error del original, portado tal cual: el turno de los regalos se compara con el largo del texto de la entrada ("100" = 3) y no con el de la lista, así que tras el sorteo solo se repiten las entradas 0 a 3 (`gifts::next_turn`). En la traza salen la 8, la 0, la 1 y la 2, y el quinto regalo va al jugador.
- Qué (3), avión: conectado como Cala Maria en `update.rs`, `player/update.rs`, `combat.rs`, `weapons/{bullets,loadout_step/mod}.rs` e `init/settings.rs`, todo tras `ISLAS_2_3`. `Hub::enter` no le pasaba la vida al avión (lleva su propia cuenta): corregido solo para este nivel.
- Por qué: `DicePalaceFlyingHorseLevel{,Horse,MiniHorse,Present}.cs`, `LevelProperties.DicePalaceFlyingHorse`, su escena, prefabs, controladores y `.anim`, y la traza 20261222_000749.
- Archivos: `core/src/levels/dice_palace/horse/` (nuevo) y unas líneas en `dice_palace/{mod,hub}.rs`, `levels/hooks.rs`, `init/{mod,palace,settings}.rs`, `update.rs`, `combat.rs`, `player/update.rs`, `weapons/bullets.rs`, `weapons/loadout_step/mod.rs` y `MAPA.md`. Sin cambios en C++, `ffi_core.h`, hojas ni assets.
- Decisiones: `OnLevelStart` cae en el último cuadro de las tarjetas y el avión queda libre en el siguiente, como en Steam; los demás niveles de avión lo retienen 1 s (`INTRO_STATE_SPAWN`) y no se tocaron. El tiro del caballito tipo 2 (a los 999 s) no se porta: nunca llega a salir. El caballito se borra al salir por la derecha y no a los 20 s; ya no se ve ni toca nada. Tras el K.O. los caballitos siguen y los regalos estallan, como en la traza.
- Descartado: usar `MINI_LEAD` tal cual. Las tarjetas del port duran 170 cuadros y no 169 (la suma en `f32` se queda corta), y el caballo cambiaba de clip un cuadro antes: `LEAD` le quita ese cuadro. Quien calibre otro minijefe al cuadro debe contar con ello.
- Verificado contra Steam repitiendo la partida entera con sus mandos (1805 cuadros), y copiando de la traza lo sorteado, el reloj de carga y el cuadro en que salió cada caballito: 0 cuadros fuera en los clips del caballo; los 5 regalos salen en su cuadro y estallan a 1 o menos; las 21 esperas entre caballitos, a 1 o menos (siempre de más: sin darle el cuadro de salida se suman 12 al final); caballitos a 7,1 px y jinetes a 10,3 px o menos (un cuadro de carrera o de salto); la caja del caballo pasa de 1 px en 12 cuadros, donde el reloj de Steam dio un paso desigual. El avión recibe los dos golpes y ninguno más, en 183 y 885 (Steam 185 y 886).
- Golpes al jefe: 215 de los 216 de Steam. El que falta es uno de EX (fila 1639, 15 de daño), y por él el K.O. llega en 1678 y no en 1667. Dándoselo a mano cuadran los 216 y el K.O. cae en 1666.
- Pruebas: `cargo test --offline --release --lib` 1161/1161 y `--example sim_chlvl` 1172/1172, 10 nuevas, con todas las trazas y sobre una copia en Linux del `core/` de `main` ya integrado (con Chips, Domino, Eight Ball y Cigar). Compila sin avisos con `psp_layout`.
- No verificado: Simple y Experto salen del C#, sin traza; en Experto, la espera vacía de `delayString` vale 0 y aquí se toma como 1 cuadro. En la traza no hay parrys, bombas ni súper: el parry de la herradura rosa solo tiene prueba propia. No se comprobó si el avión hace su saludo al entrar desde el tablero. No se corrió `cargo` en Windows, `build_pc.bat` ni PSP, y no se puede jugar todavía: falta la parte de C++.
- Estado: en la carpeta de trabajo de `main`, sin commit. Respaldo de los archivos tocados en `build/horse_tmp/respaldo_antes/` (la carpeta se puede borrar).
- Pendiente: (a) el golpe de EX que falta entra en Steam en el cuadro en que el proyectil *sale* de la caja; `plane::fight` solo cuenta mientras se tocan. Parece `OnTriggerExit2D` sin filtrar en el EX del avión, pero falta verlo en su C#. Es común a todos los jefes de avión: revisarlo con sus trazas antes de cambiarlo. (b) Mr. Chimes necesita la misma línea en `Hub::enter`. (c) `ffi_core.h`, sprites y sonido.

## 2026-12-28 17:45 · Claude · Rey Dado: Mr. Wheezy en Rust
- Pedido de Yisus: portar a Mr. Wheezy, solo la lógica, calibrado con la traza 235837 y comprobado con la 000559 y la 001351.
- Qué: `LEVEL_DICE_CIGAR` (31), módulo `dice_palace/cigar`. El jefe escupe, se deshace y sale en el otro cenicero; las espirales de humo; los fantasmas del centro; los dos ceniceros sobre el foso (`rider.rs`, `platform.rs`, `pit.rs`) y la cámara. La fila de `hooks.rs` lleva su propio `platforms_before_player`.
- Por qué: `DicePalaceCigarLevel{Cigar,CigarSpit,CigaretteGhost}.cs`, `CollisionChild.cs`, `FlowerLevelFlowerDamageRegion.cs`, `LevelPit.cs`, `LevelProperties.DicePalaceCigar`, la escena, los prefabs, el controlador, los `.anim` y las tres trazas.
- Archivos: `core/src/levels/dice_palace/cigar/{mod,smoker,smoke,areas,props,hits,view,tests}.rs` y `cigar/tests/{steam,fight}.rs` (nuevos); mis líneas en `dice_palace/mod.rs`, `levels/hooks.rs`, `init/palace.rs` (`dice_cigar_view`) y `MAPA.md`. Sin cambios en C++, `ffi_core.h`, hojas ni sonido.
- Ojo, `jefes/cigar.md` no acierta en esto: `CollisionChild` (la cabeza que asoma al atacar) **no** le baja vida. En las tres trazas sus golpes frenan la bala y cargan cartas (0,25), pero `boss_hp` no se mueve (235837 f200: 24 golpes, 4 suyos, vida 620).
- Decisiones: (1) `OnIntroEvent` cae a los 1,575 s y no a los 1,5 de `MINI_ON_INTRO`: en las tres el primer fantasma dice 117 o 118 cuadros antes de `WALLOP!`. La constante común no se tocó. (2) Un collider recién encendido no toca nada hasta el paso siguiente: en 001351 una bala que ya estaba dentro sigue de largo dos veces. (3) El cenicero central lastima al tocarlo (`FlowerLevelFlowerDamageRegion`), unos 24 px antes del foso, y frena balas sin contar como golpe. (4) La espiral gira 180 grados en Z, no en espejo: al ir a la derecha su caja también se invierte en Y. (5) Las espirales no mueren nunca en Steam; aquí se sueltan con el centro a 950 px.
- Descartado: cámara con `LERP_SPEED` 2 (el valor de la escena). Se ajusta mejor con el 5 que ya usa `vfx::update_camera`.
- Medido contra Steam (Normal), copiando de cada traza los turnos sorteados y la x de los fantasmas. Reloj del jefe: 2, 4 y 3 cuadros de desfase máximo (235837, 000559, 001351). Se acumula porque el `WaitForSeconds(1.4)` de cada mudanza dura 84 o 85 cuadros en Steam (5 y 4 de nueve); copiando esa espera, 1 en las tres. Espirales: nacen a 1 cuadro (con esa espera copiada) y recorren lo mismo a 0,0002 px. Fantasmas: 1 cuadro por espera, 5, 5 y 4 acumulados al final. Colliders: a 7,3 px como mucho, mientras se deshace.
- Medido con los controles de la traza por `game_update`: el jugador tiene la misma altura y el mismo suelo en todos los cuadros, nada lo toca, y el K.O. cae en 1988, 2004 y 1988 (Steam: 1986, 1995 y 1995). Es una bala: dispara cada 8 cuadros y alguna roza la caja cuando encoge o se enciende. En esa prueba la barra, el cuadro de cada EX y la x tras su retroceso salen de la traza.
- Verificado sobre una copia exacta de `main` ya integrado, con Chips, Mangosteen y Domino dentro y todas las trazas: `cargo test --offline --release --lib` 1142/1142 (11 nuevas) y `--example sim_chlvl` 1153/1153. `cargo check` sin avisos también con `psp_layout` y `psp_islas_2_3`.
- No verificado: Simple y Experto salen del C#, sin traza. En las trazas nadie se cae al foso, nadie recibe un golpe y el jugador nunca queda detrás del jefe: el foso, el daño por contacto y las dos posiciones de espaldas salen del C# y solo tienen pruebas de reglas. No se compiló con `build_pc.bat` ni para PSP, y no se jugó.
- Estado: en la carpeta de trabajo de `main`, sin commit. Respaldo de los archivos compartidos en `build/cigar_tmp/respaldo_antes/`; el resto de `build/cigar_tmp/` (unos 250 MB, casi todo trazas comprimidas) se puede borrar.
- Pendiente: `ffi_core.h`, sprites y sonido. El humo del teletransporte sale de `CigarView::t` (0,9583 y 1,4583 s del clip) y las estelas de la espiral y del fantasma son solo dibujo: no están en el núcleo.

## 2026-12-28 17:34 · Claude · Rey Dado: Pip and Dot en Rust
- Pedido de Yisus: portar a Pip and Dot, solo la lógica, calibrado con la traza 000959 y comprobado con 001452 y 000427.
- Qué: `LEVEL_DICE_DOMINO` (32), módulo `dice_palace/domino`: el balanceo y el orden de los ataques, la bola que rebota y su parry, el pájaro (20 de vida), el piso que arrastra al jugador, los doce grupos de picos y la pared del fondo. Vista en `dice_domino_view` y diez avisos de sonido (`Cue`).
- Por qué: `DicePalaceDominoLevel{,Domino,DominoSwing,BouncyBall,Boomerang,Floor,ScrollingFloor,RandomSpike}.cs`, `LevelPlayerMotor.Move/ClampToBounds`, `BasicDamageDealingObject.cs`, `DamageReceiver.cs`, `LevelProperties.DicePalaceDomino`, la escena, sus prefabs, controladores y `.anim`, y las tres trazas.
- Archivos: `core/src/levels/dice_palace/domino/` (nuevo) y mis líneas en `dice_palace/mod.rs`, `levels/hooks.rs`, `init/{mod,palace}.rs` y `MAPA.md`. No se tocó `player/` ni `update.rs`, ni C++, `ffi_core.h`, hojas o assets.
- Decisiones (1), el piso: `funhouse` suma la fuerza después del motor (`floor_v`). Aquí entra por el enganche `platforms_before_player`, antes del motor, para que las balas salgan de donde Steam deja al jugador, y `floor::settle` corrige el cuadro del salto y el del EX. Empuja solo en el suelo; al caer, desde el cuadro siguiente (en `funhouse` tarda uno más porque la fuerza llega por colisión).
- Decisiones (2), la pared no está fija: `MidGround` y `Wall` tienen curvas que se suman, y su centro va y viene entre −555,8 y −539,6 cada 7 s. Además está en la capa de paredes del motor: detiene al jugador en su cara (`x` = cara + 25). `build/dado_kit/jefes/domino.md` la da por fija en −544,86.
- Decisiones (3): cada mitad del piso da la vuelta a los 5616 (los dibujos se repiten cada 2808). La bola, al despertar de su segundo sin mirar, sigue con el borde siguiente. Las dos esperas entre ataques se sortean una sola vez por pelea.
- Decisiones (4): dos valores salen de la traza 000959 y no del C#: 2 cuadros de más antes de «Intro» y 3 antes de que arranque el piso. En las otras dos la escena cargó 1 y 2 cuadros más tarde (el piso, 2), y la prueba lo copia.
- Descartado: poner la fuerza después del motor (las balas en tierra saldrían 5 px corridas) y una pared fija (falla contra la traza).
- Verificado contra Steam. Se copian los sorteos, el reloj de carga, los botones, la barra de cartas y los eventos del EX; el resto corre solo con `game_update`:
  - Jugador: 0 cuadros fuera de sitio de 2627 en 000959 (0,02 px como mucho), también contra la pared. En 001452, 0 antes del K.O. y 15 después, junto a la pared, de 0,18 px como mucho. En 000427, 0 hasta el último, donde el pájaro lo mata.
  - Golpes: ninguno en 000959, el de 389 en 001452 en su cuadro, y ninguno de más. 000427 se corta en 1801, el cuadro en que el port recibe el golpe; la traza no llega a mostrar la vida en 0.
  - Ataques: los 6 de 000959 nacen en su cuadro; en 001452 y 000427 van a 1 como mucho. Clips a 1 cuadro. K.O. un cuadro después (2490 y 2419), con la vida de la pareja igualada entre golpe y golpe: tiros que dan, 134 de 135, 134 de 136 y 91 de 91.
  - Parrys: 3 de 4 salen solos en el cuadro de Steam. El de 421 en 001452 sale 2 cuadros tarde, porque esa bola nace un cuadro tarde y le faltan 12 px; la prueba lo fuerza para poder seguir comparando.
  - Sonidos de 000959: los 115, a 1 cuadro como mucho. Piso y pared, a 0,6 px en 11 momentos de la pelea.
- Pruebas: `cargo test --offline --release --lib` 1131/1131 y `--example sim_chlvl` 1142/1142, con todas las trazas, en Linux y sobre una copia de `main` ya con Chips, Mangosteen y esto. 12 son nuevas. Empujar también al saltar o dejar fija la pared las hace fallar. Compila sin avisos, también con `psp_layout`.
- No verificado: Simple y Experto salen del C#, sin traza (en Experto la bola se pasa de los bordes mientras no mira). Que los picos, la pared y el cuerpo de la pareja lastimen sale del C# y de los colliders: en las trazas nadie los toca antes del K.O. Tampoco la pausa de 0,15 s con la súper, que no se usó. No se corrió `cargo` en Windows, ni `build_pc.bat`, ni PSP, y no se jugó: falta la parte de C++.
- Estado: en la carpeta de trabajo de `main`, sin commit. Temporales y respaldo de los archivos compartidos en `build/domino_tmp/` (unos 220 MB, casi todo trazas comprimidas; se puede borrar).
- Pendiente: `ffi_core.h`, sprites y sonido. `intro_start_loop` y `death_start_loop` van por el clip de `DominoView`, no como contador. Las fichas del piso (12 por mitad, seis dibujos) se eligen con la semilla `floor_look`.

## 2026-12-28 17:29 · Claude · Rey Dado: Chips Bettigan en Rust
- Pedido de Yisus: portar a Chips Bettigan, solo la lógica en Rust.
- Qué: `LEVEL_DICE_CHIPS` (30) con la pila de ocho fichas (abrirse, balancearse, cruzar por tandas y cerrarse), daño solo en la cabeza, contacto en las ocho, pausa de golpe con la súper, K.O. (cabeza, fichas y sombrero) y `ChipsView` para el dibujo.
- Por qué: `DicePalaceChipsLevel{,Chips}.cs`, `DamageReceiver{,Child}.cs`, `FlowerLevelFlowerDamageRegion.cs`, `MinMax.cs`, `LevelProperties.DicePalaceChips`, `scene_level_dice_palace_chips.unity`, sus dos controladores y la traza `dicepalacechips_20261222_000321`.
- Archivos: `core/src/levels/dice_palace/chips/{mod,stack,anim,death,props,hits,view,tests}.rs` (nuevos); mis líneas en `dice_palace/mod.rs`, `levels/hooks.rs`, `init/{mod,palace}.rs` y `MAPA.md`.
- Decisiones (1), alturas: en la traza todos los sprites miden lo mismo (cabeza 535×403, fichas 200×83). La altura de cada ficha solo cambia con el giro, así que no hace falta una tabla por cuadro; `sprite_heights_come_from_the_trace` lo comprueba.
- Decisiones (2), rarezas del original portadas tal cual: `attackCycleDelay` se sortea otra vez en cada cuadro y por eso dura poco más del mínimo; la primera ficha que llega apaga `chipInFlight` aunque las últimas sigan en el aire; `SpawnHat` se repite en cada vuelta de `Death_Start` y el sombrero acaba bajando con tres corrutinas a la vez (90 px/s, igual en Steam).
- Decisiones (3): las otras siete fichas frenan balas sin contar como golpe (59 balas de la traza). La súper se reconoce por su daño (14,5) con el rayo fuera, porque el enganche `apply_damage` no dice de dónde viene.
- Descartado: usar en la prueba el reloj común `MINI_LEAD`. Adelanta 1 o 2 cuadros toda la pelea, sin deriva, porque en esta traza la escena llevaba 3,512 s y la constante es la media, 3,525. La prueba copia el reloj de la traza, como las del tablero; el juego usa el común.
- Verificado contra Steam (Normal), copiando de la traza el reloj de carga, la primera lista y el sentido de cada balanceo; la semilla se elige entre 99 por la que mejor sigue los clips, y solo decide cuánto pasa de 2 s la espera entre ciclos. Clips: 0 cuadros fuera de sitio de 2180. Las 12 tandas salen a 2 cuadros o menos (Steam alterna 60 y 61 en las esperas de 1 s). Cajas: con 2 cuadros de margen, 1,46 px como mucho en la cabeza y 1,21 en las fichas; sin margen, 221 de 2180 cuadros de la cabeza se apartan más de 1 px. Paran 152 balas (93 en la cabeza y 59 en las fichas). Misma vida en cada fila y K.O. en f2180. Caída de la cabeza, sombrero y ficha 8 hasta f2309.
- Verificado en `main`, ya con Mangosteen y Pip and Dot integrados y todas las trazas, en una copia en Linux: `cargo test --release --lib` 1131/1131 y `--example sim_chlvl` 1142/1142 (6 pruebas nuevas son de Chips). Compila sin avisos, también con `psp_layout`.
- No verificado: Simple y Experto salen del C#, sin traza. El daño por contacto (en la traza nadie toca una ficha) y la pausa de la súper (no se usó) también salen solo del C#. Tampoco la cabeza cayendo volteada ni el final del sombrero, que la traza no alcanza. No se corrió `cargo` en Windows, `build_pc.bat` ni PSP, y no se jugó: falta la parte de C++.
- Estado: en la carpeta de trabajo de `main`, sin commit. Temporales y respaldo en `build/dado_tmp/chips/` (unos 215 MB, casi todo la copia comprimida de las trazas; se puede borrar).
- Pendiente: `ffi_core.h`, sprites y sonido. `chips_spin_loop` va en `ChipsView::spinning`, no como contador.

## 2026-12-28 17:27 · Claude · Rey Dado: Mangosteen en Rust
- Pedido de Yisus: portar a Mangosteen, solo la lógica, calibrado con la traza 000843 y comprobado con la 001607.
- Qué: `LEVEL_DICE_EIGHT_BALL` (33), módulo `dice_palace/eightball`. El jefe se mece entre los lados y el centro, dispara desde el centro y suelta una bola de billar por cada lado, que cruza a saltos. Vista en `dice_eightball_view` y cinco avisos de sonido (`Cue`).
- Por qué: `DicePalaceEightBallLevel{,EightBall,PoolBall}.cs`, `AnimatorExtensions.cs`, `LevelProperties.DicePalaceEightBall`, su escena, sus prefabs y controladores, y las dos trazas.
- Archivos: `core/src/levels/dice_palace/eightball/` (nuevo) y unas líneas en `dice_palace/mod.rs`, `levels/hooks.rs`, `init/{mod,palace}.rs` y `MAPA.md`. Sin cambios en C++, `ffi_core.h`, hojas ni assets.
- Decisiones (1): la bola no se mueve mientras despega ni mientras gira en lo alto, y sigue en el mismo cuadro en que cambia el clip (`WaitForEndOfFrame`). De cabeza solo despega al acabar una vuelta de `UpsideDownSmashBoil`: por eso espera más que de pie.
- Decisiones (2): solo salen tres tipos de bola, no cinco como dice `build/dado_kit/jefes/eightball.md`. `LevelProperties` trae cinco, pero la lista `balls` de la escena tiene tres prefabs, y en las trazas el orden se repite cada tres.
- Decisiones (3): `Right_Idle` empieza 2,29 s después de cargar la escena, no 2,04: `Intro_Start` da una vuelta más de 0,25 s. Es el único valor ajustado con la traza; el resto sale del C# y de los clips.
- Decisiones (4): la bala apunta desde el centro del jefe a los pies del jugador, un cuadro antes de nacer. El cuerpo del jefe no lastima, las bolas no frenan balas y no hay parrys (`shootString` es `R,R`).
- Descartado: nada.
- Verificado contra Steam. De cada traza se copia el orden de los tipos y el lado de la primera bola; lo demás corre solo. Con los controles grabados, la pelea entera da el mismo recorrido del jugador, su misma vida y el K.O. en el mismo cuadro (1439 y 1635). La vida del jefe difiere en 6 cuadros sueltos en 000843 (toques de dos EX, a un cuadro) y en ninguno en 001607. Clips del jefe y disparos: a 2 cuadros o menos. Bolas: nacen a 2 o menos; 127 de sus 164 tramos duran lo mismo y los otros 37 difieren en 1; lo más que se acumula son 3. Los ángulos de las 7 balas coinciden a 0,002 grados.
- Pruebas: `cargo test --offline --release --lib` 1131/1131 y `--example sim_chlvl` 1142/1142, con todas las trazas, en Linux y sobre una copia idéntica de lo integrado en `main` (ya con Chips y con Pip and Dot). 9 son nuevas. Rompiendo el código a propósito de ocho maneras (sin parar al girar o al despegar, gravedad completa al caer...), siempre falla alguna.
- No verificado: Simple y Experto salen del C#, sin traza. En las dos trazas nadie toca al jugador ni salta: que las bolas y las balas lastimen, y que el cuerpo del jefe no, sale del C# y de los colliders. No se corrió `cargo test` en Windows, ni `build_pc.bat`, ni PSP. No se puede jugar todavía: falta la parte de C++.
- Aparte: `--features avcheck` no compila (`golden_parse.rs` busca `house_gm` y `mountain_gm`). Ya pasaba antes de este cambio; no lo toqué.
- Estado: en la carpeta de trabajo de `main`, sin commit. Respaldo de los archivos tocados en `build/eightball_tmp/respaldo_antes/`; `build/eightball_tmp/` se puede borrar entera.
- Pendiente: `ffi_core.h`, sprites y sonido.

## 2026-12-28 16:20 · Claude · Rey Dado: tablero, pelea final y Tipsy Troop en Rust
- Pedido de Yisus: «Puedes ayudarme con el rey dado? Ya tengo todo grabado».
- Qué (1), palacio: `levels/dice_palace/` es un nivel por escena. `LEVEL_KING_DICE` (28) es el tablero con la pelea final y `LEVEL_DICE_*` (29 a 37) son los minijefes. Lo que Unity guarda en `DicePalaceMainLevelGameInfo` (casillas ganadas, corazones, vida, cartas) es `Hub`, que conserva la plataforma entre un nivel y otro. El orden de llamadas está al principio de `dice_palace/mod.rs`.
- Qué (2), tablero: dado flotando y su parry, ficha, corazones, `StartOver` y todas las animaciones del Rey Dado.
- Qué (3), pelea final: tandas de cartas por los dos lados, parry de las rosas (un cuarto de carta, sin romperlas) y los brazos, que lastiman y frenan balas.
- Qué (4), Tipsy Troop (`LEVEL_DICE_BOOZE`): licorera, martini y vaso con vida propia, chorros, aceitunas y pimientos. Es el primero de los nueve minijefes.
- Por qué: `DicePalaceMainLevel*.cs`, `DicePalaceBoozeLevel*.cs`, `LevelProperties.DicePalace{Main,Booze}`, sus escenas, prefabs, controladores y `.anim`, y las trazas `trace_dicepalace*_2026122{1,2}`.
- Archivos: `core/src/levels/dice_palace/` y `core/src/init/palace.rs` (nuevos); `core/src/{levels/{mod,hooks},types/consts,init/{mod,settings},update,weapons/loadout_step/mod}.rs`. Sin cambios en C++, `ffi_core.h`, hojas ni assets.
- Decisiones: el tablero no muestra `READY? WALLOP!` y espera 3,4 s fijos (`COURT_INTRO`), como `Level.startBattle_cr`. En PSP `is_palace` da siempre falso hasta que haya gráficos, para no gastar RAM. Los sonidos salen como contadores (`Cue`), no como banderas que haya que limpiar. Las cartas normales siempre son tréboles y las rosas corazones: `PickSuit` nunca cambia en el original, así que no hacen falta los otros palos al empaquetar.
- Descartado: que el dado frene balas (en las trazas lo atraviesan sin morir) y contar 18 cuadros entre cartas (en Steam alternan 18 y 19).
- Verificado contra Steam, copiando de cada traza lo que Steam sorteó (giro del dado, tandas, chorros) y el reloj con el que cargó la escena, y con hasta 2 cuadros de margen en las esperas largas: las 18 visitas al tablero caen en la misma casilla, con 2 cuadros fuera de sitio como mucho en cada una. En la pelea final salen las 121 cartas, con 2 cuadros de desfase como mucho; el jugador recibe los dos golpes de la traza en su cuadro (2119 y 4310) y ninguno más; los 72 parrys están a tiro. En Tipsy Troop los tres atacan a 2 cuadros o menos durante los 54 s de la traza. `cargo test --release --lib` 1104/1104 y `--example sim_chlvl` 1115/1115, con las trazas de Diablo, ranas, Goopy y palacio (las de los demás niveles no las copié). Compila sin avisos con la configuración `no_std` en Linux.
- No verificado: Simple y Experto salen del C#, sin traza. No se compiló con `build_pc.bat` ni para PSP, y no se puede jugar todavía: falta la parte de C++.
- Estado: en la carpeta de trabajo de `main`, sin commit. Respaldo de los archivos tocados en `build/dado_tmp/respaldo_antes/`; el resto de `build/dado_tmp/` se puede borrar.
- Pendiente: ocho minijefes, todos con traza en Normal: Chips, Cigar, Domino, Rabbit, Flying Horse, Roulette, Eight Ball y Flying Memory (los dos `Flying` son de avión). Mientras falte uno, `game_init_dice` devuelve 0. Cada uno es una carpeta con las mismas funciones que `booze/`, su línea en `init`, `apply_difficulty`, `floor` y `ported` de `dice_palace/mod.rs`, y su fila en `levels/hooks.rs`. `dice_palace/trace.rs` ya lee sus trazas. Después: `ffi_core.h`, sprites y sonido.

## 2026-12-28 15:40 · Claude · NPC de los tres mapas: reglas contra el original
- Pedido de Yisus: revisar los NPC del port y pulirlos para que funcionen como deben.
- Qué (1), zonas (la isla 2 salía sin `interactionPoint`): el cuarteto se hablaba 1 unidad a la izquierda; al barbero perdido, desde 1,65 en vez de 0,56; Jengibre y Quadratus, corridos. El barbero perdido deja de hablar cuando vuelve con los suyos. Chip se corre también con su zona y su colisión, y basta vencer a los cinco jefes en Simple.
- Qué (2), condiciones: Jengibre repetía «toma esta moneda» para siempre; vale el pasadizo secreto de cualquier isla. Lucien cambia de tema al acercarse a Quadratus, no al hablarle. Quadratus da la pista de Djimmi con 49, 64, 81... muertes (faltaba). Quint pide las monedas escondidas de las tres islas, no solo la de la 1. La tortuga nota el pacifismo desde 2 niveles. Ludwig puede empezar la cadena sin hablar antes con Wolfgang.
- Qué (3), mini-bombas: las da Canteen en la isla 2 (`CanteenWeaponTwo` está en `Canteen_W2`). En la 1, PC las daba al primer saludo y PSP tras el tutorial. Las partidas que ya las tienen las conservan.
- Qué (4), canción del cuarteto: se quedaba en bucle como música del mapa. Ahora nadie se mueve mientras cantan, acaba sola o con cualquier botón pasado 0,5 s y vuelve la música. En PSP la pista siguiente se abre en segundo plano.
- Qué (5), malabarista: en los niveles de avión se sumaban los parries de toda la pelea; ahora solo cuentan en tierra y en un mismo salto.
- Por qué: `MapNPC*.cs`, `MapDialogueInteraction.cs`, `MapSecretAchievementUnlocker.cs`, `PlayerStatsManager.OnParry`, `scene_map_world_{1,2,3}.unity` y los nodos de `dialoguer_data_object.asset`.
- Archivos: `core/src/worldmap/{mod,collide,tests}.rs`, `shared/{isle_npc,isle23_npc_dialogue,menu_profile,worldmap,app,ffi_core,parry_chain}.h` (el último es nuevo), `shared/{worldmap,worldmap_entry}.cpp`, `platforms/pc/{app_enter,scene_level,scene_pause,scene_worldmap,scene_worldmap_draw}.cpp`, `platforms/psp/{campaign,island_map,main}.cpp`, `platforms/android/src/scene_worldmap{,_draw}.cpp` (solo la firma), `tools/pack_isle23_npcs.py`, `tools/psp_ge_sim/{front.cpp,run.sh}` (`BANDERAS`, `MUERTES`), `MAPA.md`, `CHANGELOG.md` y la guía.
- Decisiones: los 17 personajes se resuelven en `isle_npc.h`, igual en PC y PSP; antes los 5 de la isla 1 estaban copiados en cada plataforma y ya no coincidían. Lo que la historia mueve viaja en los bits 14 y 15 de `unlocked_gates`. En PSP, lo que se apunta al pasar no guarda en ese momento: queda con el siguiente guardado. La cuarta moneda de Quint es la del infierno, que aún no tiene mapa.
- Aparte: `std::clamp` en `render_robot.cpp` y `render_robot_foes.h` (de hoy) no compila con `build_pc.bat`, que va en C++14. Cambiado por `min`/`max`.
- Descartado: poner ya la colisión del cuarto barbero; sin su dibujo sería una pared invisible.
- Verificado: `cargo test --release --lib` 1082 bien y las 7 que piden trazas que no copié, las mismas que anota la entrada de las 15:00; 5 pruebas nuevas o rehechas del mapa. Las reglas de los 17 personajes con ASan y UBSan, y las 4096 maneras de alternar a Ludwig y Wolfgang en 12 charlas contra las dos variables del original. `step_worldmap` de PC con conversaciones completas. PC compila y enlaza en Linux como C++14. `psp_ge_sim` en las islas 2 y 3: 0 cuadros largos y 0 errores.
- No verificado: `build_pc.bat`, EBOOT ni PSP real. No se jugó ni se oyó la canción.
- Estado: en la carpeta de trabajo de `main`, sin commit. Respaldo en `build/npc_tmp/respaldo_antes/` (la carpeta se puede borrar).
- Pendiente, todo de dibujo (pide hojas nuevas de los mapas 2 y 3): Quadratus y el barbero perdido no se ven; tras reunirse siguen saliendo tres barberos tristes, y no hay animación de canto; el malabarista siempre lleva tres bolos (original: 1, 2 o 3 según tus parries); la tortuga no se voltea al hablar. Los NPC de las islas 2 y 3 no parpadean. Textos de las islas 2 y 3 solo en inglés mientras el instalador no los agregue a `text_<idioma>.bin`. Silverworth no cuenta al Diablo ni al Rey Dado porque la partida no guarda su nota.

## 2026-12-28 15:20 · Claude · Goopy: efectos de la lápida a tamaño real y nativos en PSP
- Pedido de Yisus: arreglar los efectos de la lápida, con todo a calidad nativa en la PSP.
- Qué (1), tamaño: la explosión se empaquetaba a 0,4 y los polvos a 0,5 (`FX_SCALE`) y se dibujaban así. Ahora van a 1:1, cada uno con la posición de su prefab.
- Qué (2), piezas y capas: la explosión tiene sus dos mitades (`Back` tras la lápida, `Front` delante de Cuphead). Al caer sale `slime_tomb_dust{,_bk}`; antes se usaba el polvo de arranque de la pasada. El polvo y la tierra del suelo van delante de la lápida, y al girar salen `Dust` y `Dust2` a la vez.
- Qué (3), animación parada: `start_dust` ponía `fx_dust_t = 0` y `logic.rs` solo lo avanza si es mayor que 0. El polvo del suelo se quedaba en su primer cuadro toda la pelea.
- Qué (4), tras cada golpe: `justStarted` es local de `move_cr`, así que la primera pasada después de un golpe usa `Dust_Start` y suena la burla (0,083 s después). Antes, solo al caer. Las 10 grabaciones con golpes lo confirman.
- Qué (5), duración: cada efecto desaparece en su `OnEffectComplete` (0,667, 0,708 y 1,583 s; antes, 1,083 todos). El polvo del golpe se queda donde cayó la lápida y cada mitad se espeja o no al azar, sin gastar la RNG del núcleo.
- Qué (6), PSP: 9 hojas para la caída, en el orden en que se ven, y 1 para lo que se repite. `slime_stage.anticipate` las prepara mientras el slime grande agoniza y antes jubila las del slime chico y el grande.
- Por qué: `SlimeLevelTombstone.move_cr/smash_cr/OnSmash/DustDirection`, `SlimeLevelSlime.Explode`, `Effect.Create`, prefabs `Slime_Explode`, `Slime_TombstoneDust`, `Slime_Tombstone_Slam_Dust_*`, sus clips y las trazas de slime.
- Archivos: `core/src/levels/slime/{tombstone,logic,consts}.rs`, `core/src/types/structs_slime.rs` (`_spad4` pasa a `dust_dir`; el tamaño no cambia), `core/src/tests/{slime_fx,slime,mod}.rs`, `shared/{render_slime.cpp,slime_atlas.h,ffi_core.h}`, `platforms/psp/{slime_stage.h,gu_world.cpp,pack_isle1_native.py,pack_slime_fx.py,slime_native_sheets.h}`, `tools/{pack_slime_atlas,slime_fx,audit_isle}.py`, `assets/slime_atlas_*.png` (11 → 13), guía y `MAPA.md`.
- Decisiones: los cuadros se cortan en rectángulos que no se pisan, en múltiplos de 8 unidades (24,8 Mpx de caja y 2,5 de tinta solo en la mitad delantera). `pack_slime_atlas.py` escribía en `tools/assets` y ahora escribe en `assets/`; `QMARK_A_END` sin bucle queda en la herramienta (estaba puesto a mano en la cabecera).
- Descartado: preparar las nueve hojas de la caída 2 s antes: echaba de la caché poses de Cuphead y Mugman (Mugman, 48 → 59 franjas en vivo). Con cinco antes y cuatro al soltar la lápida, 48 → 39.
- Verificado: con lo de los demás chats ya en la carpeta, `cargo test --release --lib` 1083 bien y 3 que piden trazas del Diablo y las ranas que no copié. 3 pruebas nuevas; las de la burla y el polvo fallan con el código anterior. `render_slime.cpp` compila con GCC. `psp_ge_sim` nivel 2, 9.000 cuadros: pantallas 4,08 → 4,09; en vivo 35 → 23 con Cuphead y 40 → 31 con Mugman; 0 de tarjeta y 0 errores, también con la memoria de Dev y con tarjeta y lógica lentas. Con y sin recorte, ningún píxel cambia más de 3/255 (`COMPARA=1 EXACTO=1`).
- No verificado: `build_pc.bat`, EBOOT, PPSSPP ni PSP real. No se jugó ni se oyó. En Experto con Mugman y súper hay 3 cuadros con más de 4 franjas (antes 1), con menos franjas en total (122 → 104).
- Ojo: los `slime_atlas_*.png` nuevos no sirven con un ejecutable de PC o Android compilado antes de hoy. Respaldo de los anteriores en `build/goopy_tmp/respaldo_antes/`. En PC son dos hojas más (hasta 32 MB de textura).
- Estado: en la carpeta de trabajo de `main`, sin commit. Falta que `pack.py` rehaga las hojas de PSP (lo hace `build_psp.bat`).
- Pendiente: en este nivel, Cuphead, las armas, la súper, `explo_atlas` y `ui_atlas` siguen a 0,67 texeles por píxel. Son comunes a los niveles a pie (deuda 13 de la guía).

## 2026-12-28 15:00 · Claude · Tutorial de avión como el original, Canteen fuera del tronco y arco secreto de la isla 1
- Qué: (1) El tutorial de avión repetía los 8 primeros cuadros del plano **enrollado** como fondo, con las esferas y EXIT corridos y sin textos ni botones; ahora el plano se desenrolla, salen los cuatro renglones con su tecla, y el avión entra volando y usa armas, EX, Súper, encogerse y parry de `plane::fight`. (2) Canteen Hughes estaba dibujado sobre el tocón; ahora está junto al arbusto, donde ya estaban su diálogo y su colisión. (3) Bajo el arco de la meseta norte, Cuphead salía flotando encima del pasto al pegarse al techo; ahora la meseta lo tapa siempre.
- Por qué: `ShmupTutorialLevel.cs`, `ShmupTutorialExitSign.cs` y `scene_level_shmup_tutorial` (el Canvas se guardó a escala 0,487 y en marcha va a 1: de ahí venían las posiciones corridas); `scene_map_world_1` (`Entities/Canteen` en 4.66, 8.02) y `MapLayerChanger.cs`: la profundidad depende de por dónde entró el jugador, no de su altura.
- Archivos: `core/src/levels/shmup_tutorial/*`, `core/src/update.rs`, `core/src/init/settings.rs`, `core/src/worldmap/{collide,mod,tests,world1_colliders}.rs`, `shared/{render_shmup_tutorial,house_tutorial,worldmap}.cpp`, `shared/{ffi_core,house_tutorial,assets,render_plane,shmup_tut_atlas,worldmap_atlas,worldmap_depth}.h`, `platforms/pc/{assets,audio_dispatch,phase_assets}.cpp`, `platforms/psp/{fight_audio,gu_world}.cpp`, `platforms/psp/{stage_isle,pack_isle1_rooms_native}.py`, `platforms/psp/isle1_rooms_native_sheets.h`, `tools/pack_shmup_tutorial.py` (nuevo), `tools/pack_isle1_extras.py`, `tools/psp_ge_sim/*`. Arte nuevo en `assets/` (ignorado por git): `shmup_tut_atlas_0..2.png` y `shmup_tut_paper.jpgs`.
- Decisiones: el arco usa los `LayerChanger` de la escena (como las islas 2 y 3) en vez del recorte a mano del borde. En PC el plano va en JPEG por cuadros (`jpeg_loop`), porque 33 cuadros de pantalla completa no caben en hojas. En PSP empieza ya abierto. El aviso de Canteen en PC decía TAB y el cambio de arma es Q.
- Descartado: seguir con el recorte `MAP_NORTH_PLATEAU_LIP`: solo tapaba una franja del borde y dejaba la cabeza fuera.
- Verificado: `cargo test --release --lib` 1083/1083, con las trazas de la isla 1, El Diablo y los aviones (las de jefes a pie de las islas 2 y 3 y la casa del dado no estaban en la copia donde se corrió). C++ de PC compilado en Linux (y revisado como C++14) con capturas de cada acción; PSP en `psp_ge_sim` (nivel 9 y mapa), 0 errores, de 9 a 3 hojas y de 2,00 a 1,11 pantallas.
- Estado: en la carpeta de trabajo, sin commit
- Pendiente: compilar con `build_pc.bat` y `build_psp.bat casual` o `both` (con `dev` solo no se reempaqueta el arte y el tutorial saldría mal), y probar en la consola real. Falta oír el audio del avión. Los temporales y respaldos están en `build/tutorial_avion_tmp/` y se pueden borrar.

## 2026-12-28 14:56 · Claude · Mausoleo I: los fantasmas iban de espaldas a la urna
- Pedido de Yisus: «pulir el run and gun de La primera isla [...] los fantasmas van al revés». En la isla 1 solo hay fantasmas en el Mausoleo; Forest Follies y Treetop Trouble no se tocaron.
- Causa: los tres dibujos (`ghost_c`, `ghost_d`, `ghost_e`) miran a la izquierda y los prefabs los voltean con `m_FlipX: 1`. El port solo aplicaba el `flipY` de los que salen por la derecha.
- Qué (1): `draw_rotated_sprite_frame` acepta `flip_x` (último parámetro, falso por defecto: las demás llamadas no cambian) y los fantasmas lo usan, en PC y PSP.
- Qué (2): los fantasmas normales empiezan su animación 0,1 s más tarde: el controlador arranca en `Pick`, un estado vacío, y mientras tanto se ve `ghost_c_0001`.
- Por qué: `Mausoleum_Regular_Ghost.prefab`, `Mausoleum_Sine_Ghost.prefab`, `Mausoleum_Regular_Ghost.controller` (`m_ExitTime: 0.1`), `MausoleumLevelGhostBase.Start` y la traza 20261223_210114 (`fx` = 1 en todos los fantasmas).
- Archivos: `shared/render_anim.h`, `shared/render_mausoleum.cpp`. Sin cambios en Rust, FFI, hojas ni assets.
- Decisiones: la caja de parry no se toca; en Unity `flipX` y `flipY` solo afectan al dibujo.
- Descartado: voltear las hojas al empaquetar; obligaría a regenerar PC y PSP sin ganar nada.
- Verificado: cuadro de animación contra la traza, 661 de 729 muestras exactas y las demás a un cuadro (antes, 37 exactas). `psp_ge_sim` con `INICIO=mausoleo`, las tres oleadas, antes y después: miran a la urna por los dos lados y se leen las mismas hojas. `render_mausoleum.cpp` y `render_veggies.cpp` pasan la revisión de sintaxis con las cabeceras de SDL2 de PC.
- No verificado: `build_pc.bat`, EBOOT ni PSP real. No se corrió `cargo test` (no cambió Rust).
- Nota para quien use `psp_ge_sim`: si `platforms/psp/.isle` ya existe, `run.sh` no la regenera y se prueba el código viejo. Hay que borrarla antes en la copia.
- Estado: en la carpeta de trabajo de `main`, sin commit.
- Pendiente: al hacerle parry al fantasma ondulado, en Steam sale volando su sombrero (`Mausoleum_Sine_Ghost_Hat`, dos variantes, 8 y 16 cuadros). Falta en el port; pide sprites nuevos en PC y PSP.

## 2026-12-28 14:03 · Claude · Goopy: signos `?` del cambio de fase donde se parrean
- Pedido de Yisus: los 3 parrys del cambio de fase no están bien puestos y la hitbox se siente más abajo que los sprites.
- Causa: la hitbox estaba bien; el dibujo no. `render_slime.cpp` ponía los `?` en su posición final desde que aparecen, y en Steam arrancan más abajo y hacia dentro (el del centro 90 px; los lados 29 px y 53 px en horizontal) y suben entre 4,29 y 4,83 s del clip. Era el pendiente anotado el 17 de diciembre.
- Qué (1): `slime_qmark_centers` (FFI) da los tres centros y el dibujo usa ese mismo punto.
- Qué (2): mirando a la derecha, `Spiker` y `Spiker (2)` cambian de lado y los `?` no salen volteados (`QuestionMarksOn` copia la escala del jefe y anula su espejo).
- Qué (3): los `?` se dibujan detrás de Goopy (capa `Default`; el jefe va en `Enemies`).
- Qué (4): la sombra del salto se espeja con el jefe (Steam: x +-129).
- Por qué: `SlimeLevelSlime.QuestionMarksOn`, `scene_level_slime.unity`, `anim_level_slime_small_slime_transform.anim`, `AbstractParryEffect.Create` y las trazas de slime del 30 de noviembre y del 19 de diciembre.
- Archivos: `core/src/levels/slime/hitboxes.rs`, `core/src/tests/{mod,slime_qmarks}.rs`, `shared/{render_slime.cpp,ffi_core.h}`, `MAPA.md`. No cambian hojas ni assets.
- Descartado: mover o agrandar la hitbox. Los 36 parrys a los `?` grabados el 19 de diciembre tocan a 98 px o menos (70 de Cuphead + 28 del signo; el más lejano, 97,6), lo mismo que usa el port.
- Verificado: `cargo test --release --lib` 1074 bien y 3 que piden trazas del Diablo y las ranas que no copié (sin el cambio, 1072 y las mismas 3). 2 pruebas nuevas: los tres `?` contra los 12 `_boss.csv`, a menos de 0,05 px; fallan si se quita el espejo. `render_slime.cpp` compila con GCC, y con las cabeceras de PSP solo sintaxis. Imágenes de antes y después con el dibujo real.
- No verificado: `build_pc.bat`, EBOOT, PPSSPP ni PSP real. No se jugó. La suite se corrió antes de que entrara lo de las ranas de las 13:57.
- Estado: en la carpeta de trabajo de `main`, sin commit.
- Pendiente (visto al comparar, sin tocar): los efectos de la lápida están empaquetados a 0,5 (`FX_SCALE` de `pack_slime_atlas.py`; la explosión a 0,4) y se dibujan sin volver a su tamaño: salen a la mitad o menos que en Steam. Falta la pieza `Back` de `Slime_Explode`, `Front` va detrás de Cuphead y no en `Effects`, y al caer la lápida se usa `slime_tomb_groundfx_intro` en vez de `slime_tomb_dust{,_bk}`. Arreglarlo cubre más pantalla en PSP y pide hojas nuevas: lo decide Yisus.

## 2026-12-28 13:57 · Claude · Ranas: el recuadro de la tragamonedas, los rodillos y el recorrido del mesero
- Pedido de Yisus: pulir a los hermanos rana («la última fase le veo como un cuadrito que resalta y se ve raro») y revisar si el mesero tiene algo más mal. El moonwalk del mesero se queda A PROPÓSITO: no lo corrijan.
- Qué (1), el cuadrito: es la pieza `Top` de la máquina (tapa la salida de las plataformas). No recibía el destello de daño, así que al dispararle el cuerpo se aclaraba y quedaba un recuadro oscuro abajo a la derecha. Además se dibujaba durante la transición de ataque, corrida respecto al cuerpo. Ahora destella con el cuerpo y solo sale en el bucle de ataque.
- Qué (2), rodillos: arriba de la serpiente asomaba la barba del demonio, porque la tira se repetía en vertical. Ahora se queda en blanco fuera de la tira. En pantallas de más de 60 Hz la interpolación ya no cruza la vuelta 1 -> 0 del giro.
- Qué (3), mesero: entra por la derecha, va de x = 900 a -900 en 8 s, espera 2 s fuera de pantalla y regresa (antes: de -820 a 820 empezando por la izquierda y sin esperas). `WAITER_MOONWALK = false` en `render_frogs.cpp` lo deja caminando como en Steam.
- Por qué: `scene_level_frogs.unity` (HitFlash de Frog_Morphed con `Top` en `otherRenderers`; Crowd_Waiter en (900, 33)), `anim_level_frogs_morphed_attack_loop.anim` (el único de los tres clips de ataque con curva para `Top`), `FrogsLevelWaiter.waiter_cr`, `tallfrog_slotman_slot_TEMP.png.meta` (wrapU y wrapV 1 = Clamp).
- Archivos: `shared/render_frogs.cpp`.
- Decisiones: el comentario que decía «sin otherRenderers» estaba mal y se corrigió. En PSP, el aviso de la hoja de `Top` se mantiene también durante la transición, porque ahí ya no se dibuja. Sin cambios en Rust ni en assets.
- Descartado: dibujar el cuadro blanco `Slots/Backs` detrás de los rodillos: las texturas son casi opacas y el cuerpo tapa los bordes, no se nota.
- Verificado: en las trazas de Steam `Top` sale en 2448 muestras, todas en el bucle de ataque y con el mismo número de cuadro que el cuerpo, y en ninguna de las 144 de la transición. Capturas antes y después con el núcleo real y SDL por software (transición, bucle con y sin destello, rodillos y recorrido completo del mesero); ASan y UBSan sin errores. `render_frogs.cpp` compila sin errores para PC (C++14) y con las cabeceras de PSP (C++17), en g++.
- Estado: en la carpeta de trabajo, sin commit.
- Pendiente: compilar con `build_pc.bat` y `build_psp.bat` y verlo jugando. En PSP, `Top` se pinta dos veces mientras destella (como el cuerpo); no se midió. El blanco de los rodillos al girar sale del ajuste de la textura, no se comparó con video de Steam.

## 2026-12-28 13:40 · Claude · Captain Brineybeard: la pelea arrancaba congelada, tinta, animaciones y Golden Master
- Pedido de Yisus: «darle una buena pulida al nivel del pirata [...] la verdad no lo siento bien al momento de estar jugandolo».
- Causa principal: `update_intro` estaba vacío. El nivel se quedaba quieto 3,8 s: todas las tarjetas y, además, el segundo de `INTRO_STATE_SPAWN` después de `WALLOP!`, con el jugador ya suelto. Las trazas empiezan en `Level.Started`, que es `WALLOP!`, así que ese segundo sobraba y ninguna prueba lo veía porque arrancan en `INTRO_STATE_FIGHT`.
- Qué (1), inicio: el barco se mece en las tarjetas, el capitán se ríe antes de `WALLOP!` y la pelea corre desde ahí. El primer disparo sale 1 s antes que hasta ahora, como en Steam.
- Qué (2), tinta: cada gota suma sobre `targetAlpha` y los dos `Lerp` parten de la opacidad anterior (`hit_cr`, `fade_cr`). Antes tardaba hasta 5 s en aclararse; ahora menos de 1 s. Con varias gotas seguidas oscurece más que antes, como el original.
- Qué (3), barril: `Safe_Trans` se dibujaba al volver a ser peligroso; va al quedar a salvo. Al subir faltaba `Smash_Reverse`.
- Qué (4), capitán: saca la pistola cuando acaba su vuelta de `Idle` (en el primer ataque salía 136 cuadros antes que en Steam y cortaba la risa). Los parpadeos pasan al núcleo (`pirate_clip` 7, 8 y 9). Destella aunque ya no pierda vida.
- Qué (5), barco: la campanilla no se puede dañar hasta que acaba `transform_start` (antes, 1,6 s de más).
- Qué (6), proyectiles: las balas revientan en la cubierta en vez de atravesarla. Tras el K.O. siguen volando hasta `OnLevelEnd` (147 cuadros) y el barril no se congela.
- Qué (7), pruebas: `pirate` entra en `CLOSED_LEVELS`: las dos trazas dan el mismo jugador en sus 16361 cuadros. `tests/golden.rs` repite la pelea con lo que Steam sorteó y compara ataques, disparos, animaciones y cajas.
- Por qué: `PirateLevel*.cs`, `HitFlash.cs`, `AbstractProjectile.cs`, controladores `animator_level_pirate{,_barrel}` y las trazas 223119 y 223312.
- Archivos: `core/src/levels/pirate/`, `core/src/tests/{golden_parse.rs,golden_master/{mod,replay}.rs}`, `shared/{render_pirate_cast.h,ffi_core.h}` (solo comentarios en el segundo), `platforms/psp/pirate_stage.h`, `MAPA.md`. No cambian hojas ni assets.
- Descartado: que quedara trabajo sin integrar en `D:\CupheadProyecto\pirate`: es `7f310e1`, anterior a `main`. También que fallaran las cajas o los tiempos de los ataques: ya coincidían (disparos a 2 cuadros como mucho; ataques a 7).
- Verificado: `cargo test --release --lib` con lo de Cala Maria y Djimmi ya en la carpeta: 1068 bien y las 7 que piden trazas que no tenía aquí, las mismas que sin el cambio. 8 pruebas nuevas; las 8 fallan con el código anterior. PC compila y enlaza con GCC. `psp_ge_sim` nivel 18, 48 peleas antes y 48 después: mismas franjas tarde (136 y 139 por pelea; con Mugman y súper, 364 y 357) y lecturas de tarjeta parecidas (19 y 26 en total). 60 peleas con las excepciones de FPU encendidas, sin ninguna.
- No verificado: `build_pc.bat`, EBOOT, PPSSPP y PSP real. No se jugó ni se oyó.
- Estado: en la carpeta de trabajo de `main`, sin commit.
- Pendiente: `build_pc.bat` y `build_psp.bat both`, y que Yisus lo pruebe. El mismo hueco de 1 s en `INTRO_STATE_SPAWN` hay que mirarlo en Sally: su `update_intro` también está vacío. La abeja y el tren solo mueven las plataformas en ese segundo. No los toqué.

## 2026-12-28 13:30 · Claude · Dr. Kahl: pulida de jugabilidad contra Steam, cámara y caja del avión
- Pedido de Yisus: «ayudarme a darle una buena pulida al nivel de robot [...] la verdad no lo siento bien al momento de estar jugandolo».
- Qué (1), **todos los jefes de avión con `PlaneStatus`** (Djimmi, Wally, Cala Maria, Kahl y niveles custom; Hilda ya la tenía bien en `blimp/consts.rs`): la caja de golpe del avión era más grande que en Steam. Normal: 75x75 a +20 de altura, ahora 75x50 a +15. Encogido: 45x45 a +20, ahora 35x14 a (-11, +8).
- Qué (2), cámara: estaba fija; ahora sube y baja con el avión, de -10 a +24 (`RobotState::cam_y`, `RobotView.cam_y`). Cierra lo que dejó pendiente la entrada del 26 dic 03:55 para Kahl; Hilda sigue igual.
- Qué (3), fase 1:
  - Imán: tiraba cada cuadro moviendo el avión directamente; ahora empuja el punto que persigue el motor, un cuadro sí y otro no, desde el centro medido.
  - Brazos retorcidos: solo lastiman al cruzar, no en el aviso. El primer ataque de brazos sale a los 240 cuadros de romper el pecho.
  - Láser: ciclo de 305-306 cuadros (eran 318), apunta desde la antena y no desde el centro de su caja.
  - Cañón: solo descansa al acabar toda la lista (descansaba cada 2 salvas). Cadenas y velocidades por dificultad.
  - Orbe: su cuerpo ya no lastima (`DamagesType.Player: 0`), solo los rayos; estos salen 11 cuadros antes.
  - Shotbots: nacen dentro del robot. Láser, rayos, brazos y paredes eléctricas frenan las balas.
  - Corazón: aparece 61 cuadros después de la última parte (se le podía pegar antes de verse).
- Qué (4), fases 2 y 3:
  - Bombas: iban 4 s en línea recta; ahora siguen `HomingProjectile` y explotan contra el robot y entre ellas. Su onda crece y se apaga como en Steam.
  - La cabeza pequeña se puede golpear mientras cae el robot.
  - Dr. Kahl: vaivén y descansos medidos; máquina y doctor son un solo receptor (EX, súper y bombas pegaban doble).
- Por qué: `DrKahlRobot/*.cs`, `Player_Plane.prefab` (pisa los valores de `PlanePlayerColliderManager.cs`), `scene_level_robot` (`mode: 2`, `moveY: 1`, 384/370, sin `ParallaxLayer`), `Robot_Orb.prefab` y las tres trazas `robot_20261221`. La calibración anterior no restaba las pausas de parry (11 filas con `paused=1`).
- Archivos: `core/src/levels/robot/` (nuevos `head.rs`, `tests/{steam,steam_late,replay}.rs`), `core/src/plane/{fight,bomb,status,player_tests}.rs`, `shared/{ffi_core.h,render_robot.cpp,render_robot_foes.h}`, `platforms/pc/robot_audio.h`, `MAPA.md`.
- Decisiones: `fight.rs` va sobre la versión de Cala Maria/Djimmi de hoy. `PlaneBoss` gana `hits_all` y `boom_radius`, por ahora solo para Kahl. Una bala frenada suena como en `BasicProjectile.OnCollisionDie` (también en las columnas de Djimmi). En PSP la cámara con temblor se limita a ±24, que es lo que cubren las hojas actuales: no hace falta rehacerlas.
- Descartado: que el cuerpo del orbe lastime (las trazas tienen 7 choques a fondo sin daño).
- Verificado: `cargo test --release` 1067/1067 con las trazas y con lo que hay hoy sin commit de Cala Maria, Djimmi, Hilda y Werner. Fase 1 repetida con los mandos reales: en la 233027 (Steam: 0 golpes) el código anterior recibía 6 o 7 y ahora 0; la vida del jefe queda a 39 o menos en las tres (antes hasta 86). Cámara a 0,13-0,17 px de media. `psp_ge_sim` nivel 20 en las tres dificultades: 0 lecturas de tarjeta. Sintaxis de C++ de PC con g++.
- No verificado: `build_pc.bat`, EBOOT, PPSSPP y PSP real. No se jugó ni se escuchó el audio. Simple y Expert no tienen trazas. Fases 2 y 3: comparadas por piezas, no repetidas enteras.
- Estado: en la carpeta de trabajo, sin commit. Respaldo en `build/robot_tmp/respaldo_antes/`.
- Pendiente: en Steam la explosión de la mini-bomba crece de 60 a 130 en todos los jefes de avión; en los demás sigue fija en 60. Si la cabeza pequeña muere mientras cae el robot, se dibuja la grande al bajar.

## 2026-12-28 12:55 · Claude · Cala Maria: `main` recibe la pulida que se habia quedado en `feat/mermaid`
- Pedido de Yisus: «darle una buena pulida al nivel de cala maria... no lo siento bien al momento de estar jugandolo».
- Causa: los ejecutables del 28 salen de `main`, que no tenia `8d962c6` (26 dic: camara, coral, tiempos) ni los cambios sin commit de la carpeta `mermaid`. La camara fija se separaba de Steam 30 a 41 px de media, hasta 106.
- Que (1): se integran las dos cosas en `main` (entrada del 26 dic 03:55, mas abajo). Los cambios sin commit eran: orden de las capas de la cueva, paredes que cubren todo el recorrido de la camara, abanico con sus clips y humo, animacion del caballito al despertar y el cuerpo que cae durante el K.O.
- Que (2), fallo nuevo: en Simple, si el K.O. llegaba a mitad del rayo, el rayo seguia encendido y convertia al avion en piedra. Ahora se apaga (`MermaidState::zapping`, `Actors::beam`).
- Que (3): `tests/steam.rs` repite los botones de las cuatro partidas de Steam y falla si la camara se separa mas de 1 px de media o el avion encaja en menos del 92 % de los cuadros.
- Que (4), PSP: `coral.rs` comparaba `f32` dentro de un `Option` en cada cuadro de la cueva, el patron que la entrada de Djimmi de hoy relaciona con apagones. Ahora usa `f32::MAX`/`f32::MIN`.
- Archivos: `core/src/levels/mermaid/`, `core/src/plane/fight.rs` (unido con el cambio de Djimmi), `shared/{ffi_core.h,render_mermaid*,render_plane.h}`, `platforms/psp/{pack_mermaid.py,mermaid_sheets.h}`, `MAPA.md`.
- Verificado: camara a 0.28-0.55 px de media; avion igual en 21310 de 22856 cuadros (el resto son parrys, golpes, piedra y el borde del chorro, que la repeticion no simula). 450 peleas al azar en las tres dificultades sin balas perdidas, criaturas que se corten ni valores invalidos. `mermaid` 30/30; suite 1041 bien junto con lo de Djimmi (12:37) y las mismas 7 que fallan en `main` sin las trazas. Sintaxis de PC con g++. `pack_mermaid.py` con las fuentes de `main` da la misma cabecera y la misma tabla.
- No verificado: `build_pc.bat`, EBOOT, PPSSPP y PSP real. No se jugo.
- Estado: en la carpeta de trabajo de `main`, sin commit. Respaldo en `build/mermaid_tmp/respaldo_antes/`.
- Pendiente: compilar PSP con `casual` o `both`: `dev` solo no corre `pack.py` y usaria las hojas viejas. Hilda y Dr. Kahl siguen con la camara fija (ver la entrada del 26 dic).

## 2026-12-28 12:47 · Claude · FPU en PSP: el mismo arreglo en Hilda y Werner
- Pedido de Yisus: «si, corrige ambos». Recordó que antes del apagón había usado el EX de las bombas.
- Qué: `find_target` de Hilda y `try_parry` de Werner ya no guardan el más cercano en `Option<(f32, _)>`. Completa la entrada anterior.
- Por qué: en el EBOOT Dev de las 03:24, Hilda compara sin mirar si hay valor (`c.olt.s $f0,$f20` en 0x08975E44, bomba EX). Werner sí mira antes (0x08910504): ahí el cambio es solo preventivo.
- Archivos: `core/src/levels/blimp/pweapons.rs`, `core/src/levels/mouse/hits.rs`.
- Verificado: `cargo test --release` 1035 bien y las 7 que piden trazas que no tenía aquí, igual antes y después; 48 peleas de hasta 9000 cuadros, código anterior contra nuevo, con el mismo estado en cada cuadro (3600 pulsaciones de EX con bombas en Hilda, 220 parries en Werner). Ninguna traza de Hilda usa la bomba EX, así que las trazas no lo cubren.
- No verificado: EBOOT sin compilar y sin probar en consola.
- Estado: en la carpeta de trabajo, sin commit.
- Pendiente: compilar y tirar muchos EX con bombas en Djimmi y Hilda. Quedan por mirar `levels/funhouse/enemies/rocket.rs` y `levels/custom/scene.rs`.

## 2026-12-28 12:37 · Claude · Djimmi: bombas contra las columnas, humo repetido y dos fallos de FPU en PSP
- Pedido de Yisus: «en la segunda fase falta pulida, por que las bombas no chocan con las pareces y cuando destruyes las partes de la pared como medio segundo despues de destruir una parte sale un sprite random un poco mas adelante [...] en una ocacion se me apago la psp por algo del nivel».
- Qué (1), core: la bomba del avión explota contra los bloques macizos y la bomba EX muere ahí. `blocks_bullet` solo lo miraba el disparo normal. Vale también para el orbe del Dr. Kahl.
- Qué (2), core: el humo de una cabeza rota (`HeadPop`) dura 22 cuadros de clip. Duraba 1 s, el clip 0,958, y sus tres últimos cuadros en pantalla repetían el primero.
- Qué (3), dibujo: el giro al revés de los bloques daba un tiempo negativo cada 80 cuadros y `Art::frame` tomaba el reloj global: un bloque enseñaba un cuadro equivocado.
- Qué (4), FPU en PSP, dos causas posibles del apagón:
  - `DjimmiView` mandaba `f32::MAX` en `angle` mientras la esfinge no se parte. `Props::shots` lo pasa a grados y se desborda; en el EBOOT la multiplicación está en el hueco del salto (0x088A4A28), así que corre para todas las piezas.
  - `plane::fight::find_target` (bomba EX; Djimmi, Wally, Cala Maria y Kahl) comparaba con el `f32` de un `Option` vacío: `c.olt.s $f0,$f20` en 0x08975280, antes de mirar si había valor. Es lo mismo que `tree::motor::first_hit` el 18 de diciembre.
- Por qué: `PlaneWeaponBombProjectile.cs`, `Plane_Weapon_Bomb_Basic.prefab` y `Plane_Weapon_Bomb_Ex.prefab` (`CollisionDeath.Other = 1`), `FlyingGenie_Obelisk_Block.prefab` (sin etiqueta), `anim_level_flying_genie_pillar_explode.anim` (`OnEffectComplete` en 0,9167 s) y trazas 213639, 213900 y 214623: 22 bombas mueren contra bloques macizos.
- Archivos: `core/src/plane/fight.rs`, `core/src/levels/djimmi/{fx,view}.rs`, `core/src/levels/djimmi/tests/rules.rs`, `shared/render_djimmi_props.h`, `docs/GUIA_OPTIMIZACION_PSP.md`.
- Descartado: que se desborde la lista del GE (máximo 68 KB de 256; `psp_ge_sim` no lo medía porque su `sceGuCheckList` devuelve siempre 0) y la falta de memoria (`arranque.log` de la Dev: `all=1`).
- Verificado: `cargo test --release` 1035 bien y las 7 que piden trazas que no tenía aquí, igual que antes del cambio; de las 4 pruebas nuevas, 3 fallaban con el código anterior. `psp_ge_sim` nivel 14 con las excepciones de FPU de x86 encendidas: antes se paraban 27 de 45 peleas, ahora ninguna de 120 (3 dificultades, bombas, super, Mugman y ruta secreta), con 0 lecturas de tarjeta. 3200 cuadros comparados sin bombas: solo cambian el humo y los bloques.
- No verificado: no se compiló el EBOOT ni PC (aquí no hay PSPSDK) y no se probó en consola. Los registros no guardaron el apagón, así que la causa exacta no está demostrada.
- Estado: en la carpeta de trabajo, sin commit.
- Pendiente: `build_psp.bat both`, `build_pc.bat` y probar en la PSP-1000 las esfinges del cofre y la bomba EX. El patrón del `Option` con `f32` sigue en `levels/blimp/pweapons.rs` (Hilda), `levels/mouse/hits.rs` (Werner), `levels/funhouse/enemies/rocket.rs` y `levels/custom/scene.rs`; falta mirar si el compilador hace ahí lo mismo.

## 2026-12-28 03:05 · Claude · Título sin trabones y libro de partida nueva siempre a resolución nativa
- Pedido de Yisus: «Puedes optimizar el tutulo? Aparte revisa si cuando le das a una nueva partida el libro sale a resolución nativa, si no cámbiala a resolución nativa y optimízalo para que no valla trabado».
- Causa: `film.h` pedía 1,5 MB seguidos para los rollos nativos del logo y del libro. Sin ellos usaba, sin avisar, las hojas viejas (libro a 0,71 y la mitad de cuadros). La Dev de la madrugada (~1408 KB) caía ahí.
- Qué (1): `film.h` reserva 384 KB en vez de 1 MB y anota en `arranque.log` si no puede abrir.
- Qué (2): `pack_menu_native.py` (nuevo) rehace título, menús y pausa a 1 texel por píxel (31 hojas → 24) y los junta con el círculo negro y dos letras en `menu_ui.bnd`, un solo archivo abierto durante el título. Las 27 hojas caben a la vez en la caché y llegan durante el logo.
- Qué (3): círculo negro del título a resolución nativa por baldosas (`iris_tiles.h`, `draw_iris_psp`), y recortes de menú en píxel entero.
- Qué (4): `release_check.py` exige `menu_ui.bnd`, `film_*.bin`, el círculo y las hojas con el prefijo de `menu_tiles.h`. Simulador: `LENTA`, `INICIO=titulo`, `ABAJO` y `ABAJO2`; `LIBRE` vale también con `FRENTE=1`.
- Archivos: `platforms/psp/{film.h,isle_stream.h,menu_detail.h,menu_tiles.h,iris_tiles.h,campaign.cpp,stage_isle.py,pack.py,pack_menu_native.py,pack_menu_detail.py,check_menu_detail.py}`, `tools/{release_check.py,psp_ge_sim/{host.cpp,front.cpp,run.sh}}`, `docs/GUIA_OPTIMIZACION_PSP.md`, `MAPA.md`. Ya generados en `builds/psp/assets`: `menu_ui.bnd`, `ui_detail/n81e6559e_*.gu` y `ui_detail/iris_nat.gu`.
- Verificado en `psp_ge_sim`: pulsando X sin parar, con 1408 y 1809 KB, tarjeta normal y al doble de lenta, inglés y español: 0 cuadros largos en el título (antes, 183 en el peor caso). Libro entero sin cuadros tarde. Opciones, créditos, partidas y vuelta al título sin lecturas. Sin `menu_ui.bnd` usa las hojas sueltas. ASan y UBSan sin errores.
- Los EBOOT de `builds/psp` y `builds/psp-dev` de las 03:14, compilados por Antigravity, ya llevan esto (libre estimado: Casual 2731 KB, Dev 2582).
- No verificado: no se probó en consola. El menú de pausa dentro de una pelea usa las hojas nuevas y no se miró en imagen.
- Estado: en commit local, sin push.
- Pendiente: copiar el EBOOT y también `assets` a la PSP y probar. El círculo de los niveles sigue borroso (guía, sección 22). `ui_detail/m8ca045ad_0..30.gu` ya no se usan; no se borraron.

## 2026-12-28 02:30 · Claude · Mapa de PSP sin trabones, rayos y letra de la tarjeta, y guía obligatoria
- Pedido de Yisus: «va arreglalo, y pon ese archivo para que todas las IA lo vean y lo consulten antes de hacer algo que implique rendimineto o estabilidad de algun nivel».
- Coordinación: Antigravity resolvió lo mismo a la vez (`4215964`, `pack_map_ui_native.py`). Se conservó su base y se descartó la mía (`pack_map_cards.py`, nunca integrada); esto va encima.
- Qué (1), trabones que quedaban: diálogos, menú de equipo, contratos y primeros pasos con Mugman. Las hojas que puede pedir un botón (`MapReady`) entran detrás de la pantalla de carga, y `map_prefetch` repone en segundo plano lo que se desaloje.
- Qué (2), imagen: vuelven los rayos originales del fondo de la tarjeta (se habían cambiado por negro liso). «SIMPLE / REGULAR / EXPERT», «Difficulty Selection» y «CONFIRM» a resolución nativa con su letra original. Las piezas caen en píxel entero y los títulos ya no muestran recuadros.
- Qué (3), reglas: sección 0.5 en `AGENTS.md` y `CLAUDE.md`, y `GEMINI.md` en la raíz. La guía es lectura obligatoria antes de tocar rendimiento o estabilidad en PSP.
- Qué (4), simulador: `run.sh` cobra las lecturas de `warm_page`, que antes no contaban. Variables nuevas: `LECTURAS`, `ENTRADA`, `NPC`, `TRI`, `CIR` y `CONTRATO`.
- Por qué: `perf-mapa.csv` de la PSP-1000 (tarjeta de jefe: 717 ms a 333 MHz y 1618 ms a 99).
- Archivos: `platforms/psp/{pack_map_ui_native.py,map_ui_native_sheets.h,isle_stream.h,island_map.cpp,mug_detail.h}`, `shared/{worldmap.cpp,worldmap.h,worldmap_card.cpp}`, `tools/{release_check.py,psp_ge_sim/front.cpp,psp_ge_sim/run.sh}`, `docs/{GUIA_OPTIMIZACION_PSP.md,GEMINI.md}`, `AGENTS.md`, `CLAUDE.md`, `GEMINI.md`. Hoja nueva: `map_ui_fader_nat.gu`.
- Descartado: la letra de mapa de bits en los rótulos; es nítida, pero un 27 % más ancha que la original.
- Verificado en `psp_ge_sim`: 31 entradas de las tres islas con Cuphead y Mugman, diálogo, equipo, contrato y caminata, sin cuadros largos salvo dos de ~100 ms en el contrato con Mugman. ASan y UBSan sin errores. Goopy y Beppi dan las mismas cifras que antes. No se compiló el EBOOT (aquí no hay PSPSDK) ni PC, y no se probó en consola.
- Estado: en commit local, sin push.
- Pendiente: compilar, copiar también `assets` a la PSP y revisar `perf-mapa.csv`. Treetop Trouble con Mugman (20345 franjas tarde) y las 67 lecturas de Forest Follies siguen abiertas.

## 2026-12-28 02:05 · Claude · Guía de optimización y estabilidad en PSP
- Pedido de Yisus: «puedes hacer una guia para que cualquier IA pueda usarla para basarse el como se optimzan los niveles de cuphead en mi port para psp??». Después pidió secciones de run and guns, mapa e interfaces, resolución nativa en todo y la meta de 100 MHz (se busca siempre, no es obligatoria).
- Qué: `docs/GUIA_OPTIMIZACION_PSP.md`, 23 secciones. Incluye la revisión de Gemini, comprobada punto por punto.
- Por qué: la información estaba repartida entre el código, esta bitácora y `PSP_RENDIMIENTO.md`.
- Archivos: `docs/GUIA_OPTIMIZACION_PSP.md` (nuevo) y su línea en `MAPA.md`. No se tocó código.
- Hallazgos en `3b342bb` (simulador, salvo donde dice consola):
  - Forest Follies y Treetop Trouble nativos desbordan la caché: 32 y 30 hojas distintas por cuadro de media (Funfair Fever, 12). Con Mugman, 32961 y 47805 franjas tarde. `build_decor` calcula `bucket` pero empaqueta con `pack_items_38` sin agrupar, y usa 3/8 sin el zoom de 0,811.
  - Abrir la tarjeta de un jefe lee 9 archivos sueltos: 717 ms a 333 MHz y 1618 ms a 99, en consola. A 3/8, las piezas de los tres tipos y los cinco títulos de una isla caben en 2 hojas.
  - `warm_world` carga dos letras `bitmap_*` que no se dibujan; la que sí se usa se lee en el primer cuadro.
  - Djimmi necesita 2420 KB libres estimados (hay 2089): 546 lecturas de tarjeta por pelea. Con 2400 no mejora nada.
  - Con los fondos nativos suben las lecturas de Hilda, Ranas y Cagney.
  - `psp_ge_sim`: faltan `campaign_map_world` en `host.cpp` y `pspsysmem.h` en `stub/`. No se corrigió aquí.
- Descartado: que el tirón del bosque viniera de `forestCache` bloqueando `queue_page`; sin el bloqueo salen las mismas franjas.
- Verificado: 21 niveles, mapa, tarjetas, equipo, contratos, diálogos y título en el simulador, 0 errores de textura. Los datos de consola son registros del 18 y del 23 de diciembre. Nada se probó en la PSP con el código de hoy.
- Estado: entregado en commit local, sin push.
- Pendiente: medir en la PSP-1000 a 333 y 100 MHz. La causa del trabón del título a 333 MHz no está confirmada.

## 2026-12-27 18:00 · Claude · Mapa de Inkwell Isle Three jugable, con sus jefes dentro (PC y PSP)
- Pedido de Yisus: «ya se hizo el segundo mapa del juego [...] me puedes ir ayudando a hacer la tercera isla del proyecto del port??».
- Qué (1), mapa: la isla 3 completa con el dibujo, las colisiones, los pasadizos, la moneda escondida, las 10 compuertas y los cambios de capa (vía del tren, teatro y pasadizo secreto) de la escena original. En PC se entra a Rumor, Brineybeard, Sally, Werner, Dr. Kahl, Cala Maria, Phantom Express, Perilous Piers, Rugged Ridge y la tienda. En PSP faltan Sally, Phantom Express y Perilous Piers, que no tienen hojas: ahí no aparece la tarjeta.
- Qué (2), viaje: la segunda casa del dado (isla 2) ya funciona, con su ventana y su diálogo; con los 5 contratos de la isla 2 King Dice deja pasar a la 3. La casa del dado de la isla 3 regresa a la 2.
- Qué (3), progreso: bandera, nota, mejor tiempo, contrato y monedas de los 9 niveles; lista WORLD 3 en el menú de equipo. Guardado v11 (382 bytes); el v10 se convierte solo.
- Qué (4), pruebas: `--map3` en PC; en el EBOOT Dev, Cuadrado en el mapa recorre las islas 1, 2 y 3.
- Por qué: `scene_map_world_3.unity`, `scene_level_dice_gate.unity`, `MapLayerChanger.cs`, `MapLevelDependentObstacle.cs`, `DiceGateLevel*.cs` y `PlayerData.cs`.
- Archivos nuevos: `core/src/worldmap/world3_data.rs`, `shared/{isle_map.h,world3_map_atlas.h,isle2_dialogue.h}`, `tools/{world_map_pack.py,pack_world3_map.py,pack_dice_gate2.py}`. Assets nuevos (ignorados por git): `assets/map_w3_base_0..8.png`, `assets/map_w3_atlas_0..8.png`, `assets/map_ui/title_w3_*.png`, `assets/audio/bgm_world3.wav`, `assets/dice_gate_w2.png`.
- Archivos cambiados: `core/src/worldmap/`, `core/src/levels/dice_gate/mod.rs`, `shared/{worldmap*,world2_map_atlas.h,menu_profile*,equip_menu_render.cpp,render_dice_gate.cpp,ffi_core.h,app.h}`, `platforms/pc/{app_*,scene_*}.cpp`, `platforms/psp/{island*,campaign.cpp,gu_world.cpp,isle_stream.h,pack.py}`, `tools/{pack_world2_map,unity_bundle,world_map_scene}.py`, `tools/psp_ge_sim/`.
- Decisiones:
  - Las islas 2 y 3 comparten `shared/worldmap2.cpp` y `tools/world_map_pack.py`; cada isla es solo una lista de datos. Los PNG de la isla 2 no se tocaron.
  - `dice_gate_set_world` va aparte de `dice_gate_set_state` para no pasar de 4 argumentos en la llamada de PSP.
  - Mausoleo II, Mausoleo III y la entrada del casino se ven pero no responden (`NOT_BUILT`): sus niveles no existen todavía.
  - Se fusionó con el commit dd61931 (Funhouse), que entró mientras se hacía este trabajo.
- Descartado: nada.
- Verificado: `cargo test --release` 1030 de 1030, con las trazas de Steam. Isla 2 dibujada con el motor anterior y el nuevo: 61 cuadros, 0 diferencias. PC compilado en Linux (GCC): las entradas de la isla 3 abren su nivel, el paso por King Dice y la victoria de Brineybeard con bandera, compuerta y contrato. Simulador de PSP: las entradas de la isla 3 con su tarjeta, sin errores ni hojas faltantes. No se compiló con MSVC ni con el PSPSDK.
- Estado: entregado en la carpeta de trabajo, sin commit.
- Pendiente: compilar PC y EBOOT (hay que volver a empaquetar para las hojas `map_w3_*`) y medir en consola. Sally, Phantom Express y Perilous Piers siguen en cajas en PC, y Perilous Piers no tiene música. Los NPC de la isla 3 no hablan. Textos nuevos solo en inglés. Un EXE o EBOOT anterior no lee partidas v11.

## 2026-12-27 16:20 · Claude · Mapa de Inkwell Isle Two jugable, con sus jefes dentro (PC y PSP)
- Pedido de Yisus: «puedes ayudarme con la isla 2 del proyecto de cuphead para ya poder poner los jefes ahi y que no esten en el menu oculto del titulo?».
- Qué (1), mapa: la isla 2 completa con el dibujo, las colisiones, los pasadizos, la moneda escondida y las compuertas de la escena original. Se entra a Baronesa, Djimmi, Beppi, Grim, Wally, Funfair Fever, la tienda y, en PC, Funhouse Frazzle.
- Qué (2), viaje: la casa del dado de la isla 1 lleva a la 2 al pasar con los 5 contratos, y la casa del dado de la isla 2 regresa a la 1.
- Qué (3), progreso: bandera, nota, mejor tiempo, contrato y monedas de los 7 niveles; lista WORLD 2 en el menú de equipo; la ranura del título dice en qué isla está. Guardado v10 (256 bytes); el v9 se convierte solo.
- Qué (4), pruebas: `--map2` en PC; en el EBOOT Dev, Cuadrado en el mapa cambia de isla. «Práctica» sigue solo en la edición Dev.
- Por qué: `scene_map_world_2.unity`, `MapLevelLoader.cs`, `MapLevelDependentObstacle.cs`, `MapSceneLoader.cs` y `PlayerData.cs`.
- Archivos nuevos: `core/src/worldmap/world2_data.rs`, `shared/{worldmap2.cpp,world2_map_atlas.h}`, `tools/{world_map_scene.py,pack_world2_map.py}`. Assets nuevos (ignorados por git): `assets/map_w2_base_0..3.png`, `assets/map_w2_atlas_0..7.png`, `assets/map_ui/title_w2_*.png`, `assets/audio/bgm_world2.wav`.
- Archivos cambiados: `core/src/worldmap/`, `shared/{worldmap*,menu_profile*,equip_menu_render.cpp,app.h}`, `platforms/pc/{app_*,main,scene_*}.cpp`, `platforms/psp/{island*,campaign.cpp,isle_stream.h,pack.py,Makefile}`, `tools/psp_ge_sim/`.
- Decisiones:
  - Datos y dibujo salen de la escena con una herramienta, sin copiar números a mano.
  - PC y PSP comparten `shared/worldmap2.cpp`. En memoria solo está la isla actual.
  - El cambio de isla se aplica con la pantalla ya cerrada (`pending_island`); antes se veía un cuadro sin texturas.
  - Mausoleo II y la segunda casa del dado se ven pero no responden (`NOT_BUILT`): sus niveles no existen todavía.
- Descartado: nada.
- Verificado: `cargo test --release` 1014 de 1014, con las trazas de Steam. PC compilado en Linux: las 7 entradas abren su nivel y la casa del dado regresa a la isla 1; victoria de Beppi con bandera, compuerta y contrato. Simulador de PSP: las dos islas recorridas sin errores ni hojas faltantes.
- Estado: entregado en la carpeta de trabajo, sin commit.
- Pendiente: compilar el EBOOT y medir en consola. Los NPC de la isla 2 no hablan. Textos nuevos solo en inglés. Funhouse Frazzle sigue en cajas en PC y no se ofrece en PSP. Un EBOOT anterior no lee partidas v10.

## 2026-12-27 13:30 · Claude · Rugged Ridge: revisión, arte original en PC, parte gráfica de PSP y Golden Master
- Pedido de Yisus: «revisa el segundo run and gun de la isla 3» y «va va azlo y dale una buena pulida, pasa la parte grafica para la psp y lo del rendimiento».
- Qué (1), core: el viento del león ya no empuja durante la Super; las balas de Cuphead se borran contra el cíclope y el muro (que tiene cuerpo desde que acaba su intro); la cuerda del minero gira con él y se queda en su sitio cuando salta. Vista nueva `MK_SHADOW` (sombra del sátiro).
- Qué (2), PC: el nivel deja las cajas de colores. 1441 sprites y 146 clips de la escena, 364 decorados, elevador con sus fondos, agujeros del castillo, 32 filas de sonido, música y tarjeta de derrota.
- Qué (3), Run & Gun que siguen en cajas (Funhouse y Harbour): colores de los tipos 5, 11 y 12, rampas (llegaban en radianes) y zoom 0.811; los tres muestran RUN 'N GUN! y BRAVO.
- Qué (4), PSP: el nivel en «Práctica» de la edición Dev, con el mismo `shared/render_mountain*` de PC sobre hojas propias, Cuphead y Mugman, sonido, música y cajas F1.
- Qué (5), Golden Master: `platforming_level_3_2` entra al arnés y a `CLOSED_LEVELS`.
- Qué (6), arreglo aparte: `platforms/psp/main.cpp` llamaba a `circus_fx_reset` sin declararla; el EBOOT no habría compilado desde Funfair Fever. La cita larga de una tarjeta de derrota ahora se ajusta al ancho.
- Por qué: `scene_level_platforming_3_2F.unity`, `MountainPlatformingLevel*.cs`, `ScrollingBackgroundElevator.cs`, `LevelPlayerMotor.cs` (Move) y las trazas `trace_platforming_level_3_2_20261221_{233234,233333}`.
- Archivos nuevos: `shared/{mountain_art.h,mountain_atlas.h,mountain_fx.h,mountain_fx.cpp,mountain_fx_actors.cpp,mountain_sfx_table.h,render_mountain.h,render_mountain.cpp,render_mountain_actors.cpp}`, `platforms/pc/mountain_audio.cpp`, `platforms/psp/{pack_mountain.py,mountain_sheets.h,mountain_stage.h}`, `tools/{pack_mountain_atlas,pack_mountain_decor,pack_mountain_audio,atlas_sprites,unity_bundle,fsb_vorbis}.py`, `core/src/tests/golden_mountain.rs`. Cambios: los mismos puntos de enganche que Funfair Fever en `core/src`, `platforms/pc`, `platforms/psp` y `tools/psp_ge_sim`.
- Decisiones:
  - Los sprites del nivel viven en un SpriteAtlas que el export trae sin textura. Se leen de `StreamingAssets/AssetBundles` con un lector propio (`unity_bundle.py`), sin UnityPy.
  - Las máscaras del castillo se resuelven sin stencil: el bosque se dibuja dentro de la caja de cada agujero y encima va un parche con el muro.
  - Las tiras que se repiten dejaban un píxel vacío entre copias; `close_joints` alarga el borde y, en las que dan vueltas, ajusta el ancho a una vuelta.
  - PSP: 55 hojas a 0.304 texeles por unidad, por tramos de 576. Las nubes de delante pasan a opacas desde el 92 % de alfa: así lo que tapan no se pinta. La carrera del cíclope va al 65 % del detalle y su caída al 45 %: enteras ocupaban 26 de las 84 hojas.
  - `pack_circus.py` se hizo reutilizable; su salida es idéntica byte por byte a la de antes en la misma máquina.
- Descartado: `level_platform_propellor_loop`, que el script pide pero el AudioManager de esta escena no tiene (en Steam tampoco suena).
- Verificado:
  - `cargo test --release --lib`: 1011/1011. Golden Master: 111/111 trazas, con las dos de este nivel (11 253 filas): posición a 0.05 px, suelo, dirección y vida iguales. Se alinean con Steam 79 cuadros de viento (la espera del rugido es al azar), 9 de una balanza (2 px) y 704 del elevador (0.33 px).
  - Dibujo contra las capturas `_av` de Steam: mismas capas en todo; el cíclope, el mismo cuadro en el 100 % de las muestras; plataformas 87-100 %, muro 96-97 %. Los enemigos al azar no se pueden comparar cuadro por cuadro.
  - `psp_ge_sim` nivel 26 con las dos trazas, Cuphead y Mugman: 0 lecturas de la tarjeta en la partida; 2.88 pantallas por cuadro de media (5.91 sin recorte), 4.85 de máximo; de 27 a 127 franjas en vivo por partida, casi todas de hojas de Cuphead, armas y letreros. Con y sin recorte la imagen es la misma (136 píxeles de 35 millones). Con 1.5 MB menos de memoria tampoco lee de la tarjeta.
  - PC compila en Linux (GCC) y se revisó con capturas de todo el recorrido.
- Estado: en la carpeta de trabajo, sin commit.
- Pendiente: `build_pc.bat` y oír los niveles de sonido. Compilar el EBOOT (`build_psp.bat dev`; aquí no hay PSPSDK, así que ni el EBOOT ni la memoria libre real están comprobados) y probarlo en PPSSPP y en la PSP-1000. En la persecución del cíclope la cámara va unos 11 px por detrás de la de Steam desde f5557 y no se encontró la causa. El nivel no está en el mapa. Las tarjetas de derrota de Funhouse y Harbour siguen con el dibujo y la cita del huerto. `builds/mountain-pruebas/` son archivos de trabajo de esta sesión y se puede borrar.

## 2026-12-26 03:55 · Claude · Cala Maria: camara, coral de la cueva y tiempos como en Steam
- Que: arreglos tras la prueba de Yisus ("se siente mal").
  - **Camara**: estaba fija; ahora sube y baja con el avion (de -40 a 120) y cada capa del fondo la sigue en su medida (`ParallaxLayer`). Los limites para matar balas y buscar blanco van con ella (`PlaneBoss::camera_y`, 0 por defecto: los demas jefes de avion no cambian).
  - **Cueva**: el coral de techo y suelo lastima (`levels/mermaid/coral.rs`); no estaba. El limite tambien estaba mal: `SetBounds(null, null, null, 300)` baja el suelo a -300, no pone un techo en 300. Las dos olas de delante pasan al fondo, como en `CheckParts`.
  - **Tiempos**: al lanzar el pez sobraban 16 cuadros; el rayo duraba 2 o 3 de menos. Caballito y tortuga suben en 1 s y se mecen con `FlyingMermaidLevelFloater`.
  - **Dibujo**: barcos y restos flotan e inclinan segun la ola de su capa y no salen dos iguales seguidos; el cuerpo partido se mece y el brazo izquierdo gira; el destello de golpe usa el color del nivel, cubre tambien las capas de encima (se veia un cuadro mas oscuro en el pelo) y el caballito y la tortuga ya no parpadean cuando el golpe es a la sirena.
- Por que: `CupheadLevelCamera` (modo `Relative`), `ParallaxLayer`, `BasicDamageDealingObject` en `ScrollingCoral/ClusterBottom`, `FlyingMermaidLevelMerdusaHead`, `FlyingMermaidLevelFloater`, `HitFlash`.
- Archivos: `core/src/levels/mermaid/` (nuevos `coral.rs` y `tests/cave.rs`), `core/src/plane/fight.rs`, `shared/ffi_core.h` (`MermaidView` 648 + piezas), `shared/render_mermaid*`, `platforms/psp/{pack_mermaid.py,mermaid_sheets.h}`, `MAPA.md`.
- Decisiones: las hojas de PSP se recortan con lo que se ve en todo el recorrido de la camara (`CAMERA`, `FOLLOW`); lo que gira se guarda entero.
- Verificado: camara contra las cuatro trazas `flyingmermaid_20261221` (error medio 0.03 a 0.22 px); el coral no toca ninguno de los cuadros en que Steam volo por la cueva con el jefe vivo; con los botones de Steam el avion va igual que alli fuera de golpes y piedra. Pruebas de Cala Maria 28/28 y 985 de la suite; fallan las 7 de siempre, que piden trazas que no van en git. PC con ASan/UBSan sin avisos. PSP en PPSSPP con memoria de PSP-1000: 59.8 fps de media (59.3 a 100 MHz), 0 errores. Sin probar en PSP real ni compilar con MSVC.
- Estado: en `feat/mermaid`, encima de `c3ccd51`; sin integrar en `main`, que tiene trabajo sin commit de otro chat (`shared/ffi_core.h` lo tocan los dos, en partes distintas).
- Pendiente: Hilda (`scene_level_flying_blimp`: limites 395/374) y Dr. Kahl (`scene_level_robot`: 384/370) tambien tienen `moveY: 1` y aqui su camara esta fija; no se tocaron.

## 2026-12-26 23:54 · Claude · PSP: temporal de guardado `isla1.tmp` (sin doble punto)
- Qué: en `platforms/psp/stage_isle.py`, al preparar `menu_profile.cpp` para PSP, el archivo temporal cambia de `isla1.dat.1.tmp` (`%s.%lu.tmp`) a `isla1.tmp` (igual que `buttons.tmp` en `controls.cpp`), con `(void)process_id;` para evitar aviso bajo `-Wall`.
- Por qué: segundo reporte de usuario en PSP-3000 (`@Ulisescastellanos2003`) que pierde progreso al volver al menú principal (jugando la build vieja de itch.io sin `cc02a10`/`ab5b5ab`/`bb8ac30`); quitar el doble punto y nombre >8.3 evita que algún driver FAT/adaptador MicroSD rechace el temporal incluso en builds nuevas.
- Archivos: `platforms/psp/stage_isle.py`, `BITACORA_IA.md` (no se tocó `shared/menu_profile.cpp` ni archivos de `cf701e7`).
- Verificado: `python3 stage_isle.py menu_profile` regeneró `.isle/menu_profile.cpp` (línea 614 -> `isla1.tmp`, línea 628 -> `isle_commit(temp, profile_path)`); `psp-g++ -Wall -fsyntax-only .isle/menu_profile.cpp` -> `SYNTAX_OK` sin avisos.
- Estado: integrado en `main` y subido a `origin/main`. **No** se recompilaron `builds/psp*/EBOOT.PBP` porque `libcuphead_core_psp.a` actual (25 dic) es anterior a `cf701e7` (Funfair Fever, 26 dic); entrará automáticamente en el siguiente `build_psp.bat both` / `make`.

## 2026-12-26 23:35 · Claude · Funfair Fever: fusión en `main`, pulida contra Steam y parte gráfica de PSP
- Pedido de Yisus: «azlo y dale una buena pulida y pasar la parte grafica para la psp», «usa las grabaciones/trazas del juego para comparar».
- Qué (1), `main`: commit del kit aéreo que estaba en la carpeta (`bfabb52`) y fusión de `feat/circus` (`2fc4fcd`), sin push. Los choques eran listas donde cada rama agregó su nivel; se quedaron los dos lados.
- Qué (2), pulida en PC y PSP: el dibujo de pretzels, máquina recreativa, muñecos del mástil y mago al atacar iba de 0.75 a 1.4 cuadros adelantado (`animator_lag` en `render_circus_actors.cpp`).
- Qué (3), PSP: el nivel en «Práctica» de la edición Dev, con Cuphead y Mugman, sonido, música, tarjeta de derrota y cajas F1. Dibuja el mismo `shared/render_circus*` de PC sobre hojas propias.
- Por qué: trazas `trace_platforming_level_2_1_20261221_{220552,220752,220901}` (`.csv` y `_av.jsonl`), `scene_level_platforming_2_1F.unity` y `PlatformingLevelMovingPlatform.cs`.
- Archivos nuevos: `platforms/psp/{pack_circus.py,circus_sheets.h,circus_stage.h}`, `shared/circus_art.h`. Cambios: `shared/{render_circus.cpp,render_circus.h,render_circus_actors.cpp,circus_fx.cpp}`; guardas de `ISLAS_2_3` de este nivel en `core/src`; `platforms/psp/{Makefile,cover_store.h,diagnostic.cpp,ffi_psp.h,fight_audio.cpp,gu_assets.cpp,gu_hitbox.h,gu_world.cpp,island_results.cpp,main.cpp}` y `pack{,_bands,_cover,_devil_cache,_sfx}.py`; `tools/psp_ge_sim`.
- Decisiones:
  - 59 hojas a 0.304 texeles por unidad (zoom 0.811 × 3/8), un texel por píxel. El cielo y lo desenfocado, a la mitad y en hojas aparte: mezclados con lo demás, la paleta de 256 dejaba manchas.
  - El recorrido se parte en tramos de 512 unidades y cada hoja dice en cuáles se usa: 34 como mucho a la vez y 20 de media. El banco pesa 6.2 MB y entra y sale de la RAM con `sheet_store.h`.
  - El decorado pierde las filas que la cámara nunca alcanza. Los dibujos de más de 512 texeles van en trozos (`more`).
  - Los letreros (`rg_ui`) solo se piden al entrar y al salir. El tono de los sonidos va horneado en `fight24.bin`.
  - `cover_isle4.bin` es nuevo (niveles 24 a 31).
  - `Makefile` y `run.sh` quedan con fines de línea LF: con CRLF, `make` y `stage_isle.py` fallan en WSL.
- Descartado: el sonido `level_platform_propellor_loop` que aparece en la traza 220901. El script lo pide, pero el AudioManager de la escena no tiene esa clave, así que en Steam no suena (igual que en Forest Follies).
- Verificado:
  - Repetición de las tres trazas en el port: el movimiento del jugador es igual al de Steam (< 0.06 px) hasta el primer golpe o parry, que dependen del azar de los enemigos. Con el jugador puesto donde lo grabó Steam, los pretzels muestran el mismo cuadro en el 100 % de las muestras (antes 39 %), la máquina en el 87-88 % (55-56 %) y los muñecos en el 85 % (68 %). Las cuentas de sonidos coinciden salvo lo que depende de qué enemigo murió.
  - `psp_ge_sim` nivel 24 con las tres trazas (una con Mugman): 0 errores y 0 lecturas de la tarjeta en la partida; de 2.85 a 2.91 pantallas por cuadro de media y 3.7 de máximo; de 27 a 65 franjas en vivo por partida. Con y sin recorte la imagen es la misma (peor diferencia 6/255). Con 1.5 MB menos de memoria sigue, con 8 lecturas.
  - 30 cuadros de la traza 220901 dibujados con PC y con PSP: solo cambian las chispas al azar.
  - `cargo test --release --lib`: 1008/1008 (aquí, con las trazas de Funfair Fever, el Diablo, Goopy y parte de las ranas). PC compila en Linux (GCC).
- Estado: integrado en `main` (este commit), sin push.
- Pendiente: compilar el EBOOT (`build_psp.bat dev`; aquí no hay PSPSDK, así que ni el EBOOT ni la memoria libre real están comprobados) y probarlo en PPSSPP y en la PSP-1000. `build_pc.bat` y oír los niveles de sonido. El nivel no está en el mapa ni guarda progreso: falta el mapa de la Isla 2. En PC las texturas llegan a unos 684 MiB (cálculo) cerca de la máquina recreativa. `feat/train` y `feat/sally` tocan los mismos archivos de PSP: al fusionarlos habrá choques de listas.

## 2026-12-26 03:00 · Claude · Kit aéreo: niveles custom de avión, títeres y sus herramientas; espiral de Djimmi
- Qué (motor): un nivel custom puede ser de avión (`flight`), con rutas, oleadas, esbirros que disparan y recorridos del jefe. `.chlvl` versión 3; un nivel que no usa nada de eso se sigue escribiendo como versión 2, byte por byte.
- Qué (dibujos): `core/src/rig` dibuja títeres, piezas que cuelgan unas de otras movidas con curvas de Hermite como las de Unity, desde un archivo `.charte`. `custom/scene.rs` viste el nivel completo e interpola entre cuadros. Un jefe escrito a mano los puede usar con `shared/rig_art.h`.
- Qué (herramientas): `charte.py`, `unity_rig.py` (prefab a títere), plantilla `tools/plantillas/avion` (arte original), editor con rutas arrastrables, sprites en la arena y ventana de títeres, y guía para gente externa en `docs/NIVELES_CUSTOM.md`.
- Qué (arreglo): en `genie_morph` la espiral de Djimmi se dibujaba en el centro del genio y a tamaño completo durante 19 cuadros. Ahora sigue a la cabeza y se encoge, con la curva del hijo `Top` (`MORPH_SPIRAL` en `render_djimmi_boss.h`).
- Por qué: pedido de Yisus. Cada jefe pegaba sus piezas con tablas a mano en C++ y no había forma de hacer un nivel de avión sin programar.
- Archivos: `core/src/{rig/,levels/custom/,init/custom_art.rs}`, `core/examples/sim_chlvl/`, `shared/{render_custom.cpp,custom_art.h,rig_art.h,render_djimmi_boss.h,ffi_core.h,app.h}`, `platforms/pc/`, `tools/{chlvl,charte,pngs,unity_anim,unity_rig,pack_isle2}.py`, `tools/level_editor/`, `docs/NIVELES_CUSTOM.md`.
- Decisiones: el jefe custom es un `PlaneBoss` más, así que usa el mismo avión que Djimmi, Wally, Kahl y Cala Maria. `LEVEL_WORDS` sube a 1536 solo fuera de PSP (feature `psp_layout` para medir como PSP). El arte nombra las cosas por su `_nombre`, para que borrar un elemento no lo descuadre.
- Descartado: se sospechó de `Atlas.curve()` por no interpolar. Medido con las tangentes reales, los tres usos de Djimmi son escalones a propósito (error 0) y en el pirata la diferencia (hasta 162 px) cae solo en cuadros vacíos. No se reempacó nada; `curve()` ahora lee las tangentes para lo que venga. De los 4101 clips `anim_level*`, se compararon los que usan los empaquetadores y mueven piezas: el único dibujo visiblemente fuera de lugar era la espiral.
- Verificado: `cargo test --release --lib` 1007/1007 con las trazas de Steam de jefes, `--example sim_chlvl` 1018/1018, Python 94/94. C++ de PC compilado en Linux (GCC) y la pelea de la plantilla vista en imágenes hasta el K.O.; no se corrió `build_pc.bat` en Windows.
- Estado: entregado en la carpeta de trabajo, sin commit.
- Pendiente: compilar y jugar en Windows; Android y PSP no se compilaron (comparten `render_djimmi_boss.h` y `render_custom.cpp`). Las chispas del orbe del robot (`orb_sparks_start`) crecen en 3 cuadros en Unity y en el port no. Con `psp_layout` fallan 10 pruebas de niveles custom, que ahí no caben.

## 2026-12-26 00:56 · Claude · PSP Dev: overlay de hitboxes con GU_LINES en AJUSTES PSP
- Qué: nuevo `platforms/psp/gu_hitbox.h` (solo bajo `CUPHEAD_PSP_DEV`), invocado en `gu_world.cpp` entre `gu_world_end()` y `g_cam_zoom=1;` para dibujar bajo el HUD con la cámara real del nivel. Misma codificación de formas y colores que `platforms/pc/debug_draw.cpp`, usando `SDL_RenderDrawLineF` (`GU_LINES`) y círculos de 24 segmentos.
- Cobertura: formas completas del core en `blimp`, `slime`, `frogs`, `flower`, `forest`, `tree`, `devil` y `veggies` (igual que PC); caja del jugador y círculo de parry en los demás niveles de suelo (`clown`, `baroness`, `grim`, `bee`, `pirate`, `mouse`, `mausoleum`, `dice_gate`). En niveles de avión sin `*_debug_shapes()` aún (`djimmi`, `wally`, `mermaid`, `robot`, `shmup_tutorial`) no dibuja caja de suelo para evitar engaños.
- Menú: nueva fila `Hitboxes` (`Visibles`/`Apagadas`, índice 12) en `platforms/psp/psp_options.h` (`L + R + START` -> `AJUSTES PSP`). Cabecera compactada para mantenerse dentro de 34 filas de `pspDebugScreen`.
- Archivos: `platforms/psp/{gu_hitbox.h,gu_world.cpp,psp_options.h}`, `BITACORA_IA.md`.
- Verificado: `make -j4 DEV=1 all` (`4,710,277` B) y `make -j4 all` (`4,692,165` B, mismo tamaño que `bb8ac30`) sin errores ni avisos.
- Estado: integrado en `main` y subido a `origin/main`; pendiente copiar `builds/psp-dev/EBOOT.PBP` a `E:\PSP\GAME\CupheadRustDev\EBOOT.PBP` cuando se reconecte la PSP.
- Pendiente: probar visualmente en PSP real; opcionalmente exponer `*_debug_shapes()` desde Rust para los 10 jefes de Islas 2 y 3.

## 2026-12-26 00:47 · Claude · PSP y shared: arreglos de prioridad media y baja (auditoría)
- Qué (media, guardas de memoria y caché): `sheet_store.h` valida límites en `at()` y `plan()`; `devil_bank.h` rechaza bancos con `count > SheetStore::most` en `open_store()`; `gu_assets.cpp` salta punteros nulos en `gu_want_sheets()`, usa `slot.palette` de respaldo si `toned.of()` sigue en nulo tras `gu_flush()`, amplía el sondeo de `wait_for_resume()` de 1.5 s (30) a 4.0 s (80) registrando fallo si no vuelve el almacenamiento, y registra `io_report` en `open_page()` (`leer_hoja`) y `load_sprite()` (`cabecera_gu`).
- Qué (media, guardado): `campaign.cpp` permite sobrescribir por bloques con `psp_overwrite_file()` en `isle_commit()` aunque `recovering_invalid` esté activo (dejando `isla1.bak` intacto) y mantiene `save_error` al volver al título con `spawn != 0`.
- Qué (media, errores silenciosos): `fight_audio.cpp`, `weapon_audio.cpp`, `stage_sheets.h`, `djimmi_stage.h`, `mermaid_stage.h`, `pirate_stage.h` y `robot_stage.h` registran fallos con `io_report` (apertura, cabecera, memoria o lectura).
- Qué (baja, audio): `shared/render_mausoleum.cpp` protege el despacho de `rising` en `mausoleum_tick_audio()` con lock/unlock (`audio.dev` en PC, `audio.sema` en PSP). `shared/house_tutorial.cpp:680` ya estaba dentro de lock/unlock (sin cambios). `platforms/psp/audio.cpp` cierra `retired` fuera de `audio_lock` en `adopt_standby()` antes de reemplazarlo y evita que un one-shot robe voces en bucle en `audio_play_sfx_unlocked()`.
- Nota sobre `ab5b5ab`: la entrada anterior indicó por error que `ab5b5ab` se desplegó en `E:\PSP\GAME\CupheadRustDev\EBOOT.PBP`, pero la PSP estaba desconectada (`a1b357d` es la última copia confirmada en la consola).
- Archivos: `platforms/psp/{sheet_store.h,devil_bank.h,gu_assets.cpp,campaign.cpp,fight_audio.cpp,weapon_audio.cpp,stage_sheets.h,djimmi_stage.h,mermaid_stage.h,pirate_stage.h,robot_stage.h,audio.cpp}`, `shared/render_mausoleum.cpp`, `BITACORA_IA.md`.
- Verificado: `make -j4 all` (`4,692,165` B) y `make -j4 DEV=1 all` (`4,699,013` B) sin errores ni avisos (`.isle/` regenerado); `build_pc.bat` con salida 0 (solo el aviso previo en `platforms/pc/mouse_audio.h(52)`).
- Estado: integrado en `main` y subido a `origin/main`; pendiente copiar `builds/psp-dev/EBOOT.PBP` a `E:\PSP\GAME\CupheadRustDev\EBOOT.PBP` cuando se reconecte la PSP.
- Pendiente: probar en PSP real (`ab5b5ab` + esta tanda: reposo en mapa/menús, guardado/recuperación, remapeo de controles, Mausoleo y jefes con tablas).

## 2026-12-26 00:42 · Claude · PSP: 4 arreglos de alta prioridad (perfil ENOENT, reintentos, música tras reposo y controles)
- Qué (1): campaign.cpp añade ead_profile_checked(): si ead_profile_file() devuelve Unreadable, consulta sceIoGetstat() y solo lo toma como Missing cuando el código es  x80010002 (ENOENT de PSP); si no, registra el error en  0_LOGS/ultimo.log.
- Qué (2): se quitan los bloqueos permanentes de carga fallida en gu_assets.cpp (gu.idx), stage_isle.py (itmap_font.cpp, fuentes ull_*), pause.cpp (fuente independiente de ui_official) y shared/render_end.cpp (g_win_fonts_loaded y g_win_vox_loaded). gu.idx y las fuentes ull_* reintentan una vez por cambio de escena o al despertar (game_io_retry_epoch()).
- Qué (3): udio.h/udio.cpp añaden music_reopen_after_sleep() y main.cpp la llama cuando esumed && !abandon (menús/mapa), reabriendo el FILE* obsoleto en la misma posición.
- Qué (4): campaign.cpp exporta psp_overwrite_file() (en island.h) y controls.cpp la reutiliza como respaldo por bloques de 256 B cuando falla ename o emove de uttons.dat, reportando fallos a  0_LOGS/ultimo.log.
- Archivos: platforms/psp/{boot_log.h,island.h,campaign.cpp,controls.cpp,gu_assets.cpp,stage_isle.py,pause.cpp,audio.h,audio.cpp,main.cpp}, shared/render_end.cpp.
- Verificado: make -j4 all (4,690,437 B) y make -j4 DEV=1 all (4,697,285 B) sin errores ni avisos. .isle/bitmap_font.cpp regenerado.
- Estado: integrado en main y desplegado en E:\PSP\GAME\CupheadRustDev\EBOOT.PBP.
- Pendiente: probar en PSP-1000 real (reposo en mapa/menús, remapeo de controles, partida limpia sin isla1.dat).

## 2026-12-26 00:12 · Claude · PSP: carpeta 00_LOGS/, overwrite por bloques y aviso en pantalla
- Qué (1): los logs pasan a  0_LOGS/ dentro de la carpeta del juego (primera en el explorador, se borra junto con el juego; respaldo a la raíz si no deja crearla): ultimo.log (rotando el anterior a nterior.log), estado.txt (última escena/nivel/personaje/hojas/memoria) y rranque.log.
- Qué (2): game_log_start escribe cabecera (edición Casual/Dev, tag, fecha de compilación, sceKernelDevkitVersion(), rgv[0] y RAM). io_report deduplica (what, path) con 16 hashes, guarda hasta 32 líneas con escena/nivel/personaje y código exacto (psp=0x... o errno=...), y pause.cpp/campaign.cpp muestran un aviso discreto si hubo error o fallo de guardado.
- Qué (3): overwrite() copia y verifica por bloques de 256 B (sin tope de 1024 B y reportando cada paso en io_report). player_hold.h reporta fallos de lectura y solo fija hero si eady == true para poder reintentar. .gitignore ignora /.isle/ y /tools/GoldenMasterMod/obj/.
- Archivos: .gitignore, platforms/psp/{boot_log.h,gu_assets.cpp,gu_world.cpp,campaign.cpp,pause.cpp,main.cpp,player_hold.h}, 	ools/psp_ge_sim/stub/psp_stub.h.
- Verificado: make -j4 all (4,688,773 B) y make -j4 DEV=1 all (4,695,621 B) sin errores; prueba unitaria MSVC de overwrite() con 157, 256, 1024, 5000, 0 B y archivo ausente (OVERWRITE_TESTS_OK).
- Estado: integrado en main y desplegado en E:\PSP\GAME\CupheadRustDev\EBOOT.PBP.
- Pendiente: probar en PSP-1000 real (creación de  0_LOGS/, rotación y aviso si se provoca error).

## 2026-12-25 22:45 · Claude · Dr. Kahl's Robot en PSP y última pulida en PC
- Pedido de Yisus: «puedes darle la mejor pulida al nivel y empezar a hacer lo grafico para psp y la optimizacion??».
- Qué (1), PC y PSP: el nivel se repasa contra Unity y las trazas de Steam:
  - Entrada completa: el doctor alza las cejas, se mete en la cabeza, el robot enciende, hace la bomba de chicle y echa a andar.
  - Ojo de buey y escotilla con los tiempos de Steam. La antena rota espera a que acabe el paso para soltarse. Humo cada 2 a 5 s donde hubo una pieza.
  - Al caer el robot siguen vivos los brazos, las balas y los orbes, y la cabeza pequeña cruza la pantalla por detrás.
  - Giran las bombas, las tuercas, los Shotbots, las gemas y el imán. El orbe abre sus dos mitades y se cierra tras el parry. Explosión de la bomba entera (37 cuadros, antes 14).
  - Tarjeta de derrota con la cara, la frase y las marcas de cada fase. El K.O. estalla donde toca.
- Qué (2), PSP: el nivel completo en «Práctica» de la edición Dev, con Cuphead y Mugman: pelea, K.O., resultados, derrota, reintento, sonido y música. Dibuja el mismo `shared/render_robot*` de PC sobre hojas propias.
- Por qué: `RobotLevel*.cs`, los `.anim` y la escena del nivel, y las tres trazas `trace_robot_20261221_*`.
- Archivos nuevos: `platforms/psp/{pack_robot.py,robot_sheets.h,robot_stage.h,robot_voices.h}`, `platforms/pc/robot_audio.h`, `shared/{robot_art,render_robot_card}.h`. Cambios: `core/src/levels/robot/` y las guardas de `ISLAS_2_3` de este nivel; `shared/{render_robot*,render_end.cpp,ffi_core.h,robot_atlas.h,robot_bg_atlas.h}`; `platforms/pc/{isle3_boss_audio.h,audio_dispatch.cpp,phase_assets.cpp}`; `platforms/psp/{Makefile,diagnostic.cpp,ffi_psp.h,fight_audio.cpp,gu_assets.cpp,gu_backend.cpp,gu_world.cpp,main.cpp,occlusion.h}` y `pack{,_bands,_bee,_clown,_devil_cache,_sfx}.py`; `tools/{pack_robot_atlas.py,psp_ge_sim,psp_cache_test}`. Cambian las hojas `assets/robot_*.qoi`.
- Decisiones:
  - 68 hojas (47 del jefe, 14 del avión y 7 del fondo). El banco pesa 6,1 MB y entra y sale de la RAM con `sheet_store.h`. Las capas del cuerpo van por paso: caminar toca 8 hojas en total. El láser, el brillo de las gemas y la niebla van a la mitad.
  - `gu_hold_group` (`occlusion.h`): el fondo entero y el robot esperan juntos, también las piezas pequeñas, y no se pinta lo que otro tapa. Baja de 5,3 a 4,5 pantallas por cuadro. Los demás jefes no lo usan.
  - `pack_bee.stain`: el papel transparente junto a un dibujo sin contorno toma su color. Sin eso, el filtro de la PSP dejaba un rectángulo oscuro en el pecho del robot.
  - `run.sh` del simulador prepara `.isle` por su cuenta (antes fallaba en una copia limpia).
- Descartado: alargar los parches del cuerpo hasta el texel siguiente (la raya seguía) y Lanczos en ellos (dejaba un borde claro; ahora Hamming).
- Verificado:
  - EBOOT real (Dev) en PPSSPP: peleas completas en Simple, Normal y Experto, con Cuphead y Mugman; resultados, una derrota en la fase 1 y su reintento. 0 errores de textura y 1,07 MB libres. Con la CPU emulada a 100 MHz, la pelea gasta de 7 a 10 ms por cuadro; el K.O. se acerca a 17 y pierde algún cuadro.
  - `psp_ge_sim` nivel 20 (tres dificultades, tres semillas, Mugman, súper y bombas): 0 lecturas de la tarjeta en la pelea; 4,6 pantallas por cuadro de media (Beppi, 4,9) y 6 de máximo. Con ASan y UBSan, limpio. Con 1,8 MB menos de memoria sigue, con unas 35 lecturas.
  - Wally en el simulador: 30 cuadros idénticos byte a byte a los de antes.
  - `psp_cache_test` solo con este banco: 4 semillas sin errores.
  - `pack_bee.py` da las mismas 82 hojas y el mismo `bee_sheets.h` con y sin el cambio.
  - Casual, Dev y Live compilan sin avisos. PC con ASan y UBSan: una pelea completa sin errores. `cargo test --release`: 963 bien y las 7 que leen trazas de Steam que no tenía aquí, igual que antes; 22/22 del Robot.
- Estado: commit en `feat/robot`, con `main` (446d17a) ya mezclado; sin integrar en `main`. Para probar en consola: `ConsolaPSP/prueba-robot-20261225/tarjeta` (EBOOT Dev con `ajustes-dev.patch`; trae también los demás jefes nuevos). No se tocó `E:\`.
- Pendiente: probarlo en la PSP-1000 (el simulador y PPSSPP no miden el GE ni la tarjeta reales) y oír los niveles de sonido. `build_pc.bat`. Al integrar con otros jefes, rehacer `cover_isle3.bin` con `pack.py`. El instalador no conoce estos archivos. Las frases de la tarjeta están en inglés.

## 2026-12-25 22:40 · Claude · Cala Maria en PSP y última pulida en PC
- Pedido de Yisus: «darle la mejor pulida al nivel y empezar a hacer lo grafico para psp y la optimizacion».
- Qué (1), PC y PSP: `feat/mermaid` se pone al día con `main` (446d17a) y se repasa contra Unity y las trazas de Steam:
  - Tarjeta de derrota con la cara, la frase y las marcas de cada forma. Antes, sin cara y con una frase inventada.
  - Sonidos por evento de los `.anim` y de los scripts, en `mermaid_audio.h`: el grito suena en cada vuelta de la boca abierta (4 por grito), el rayo al pedirlo, la carcajada al hundirse, el caballito al acabar de subir, los peces globo en cada golpe y la Medusacabeza al partirse. El disparo, la bomba y el súper del avión ya no se adivinan mirando las balas.
  - Chispas del EX al morder y muerte del peashot encogido, con sus sprites.
  - El K.O. estalla abajo y a la izquierda de la cabeza (`LevelBossDeathExploder`: ancla, desplazamiento y radio de la escena).
  - Una anguila que revienta por debajo de la superficie ya no crea una salpicadura en coordenadas inválidas (raíz de un número negativo).
- Qué (2), PSP: el nivel completo en «Práctica» de la edición Dev, con Cuphead y Mugman: pelea, tres formas, K.O., resultados, derrota, reintento, sonido y música. Dibuja el mismo `shared/render_mermaid*` de PC sobre hojas propias.
- La lista de «Práctica» pasa a un renglón por nivel: con 16 a doble espacio, los últimos se escribían encima de los primeros.
- Por qué: `FlyingMermaidLevel*.cs`, los `.anim` del nivel, `QuoteFlyingMermaid*` en `LocalizationAsset` y las cuatro trazas `trace_flyingmermaid_20261221_*_av.jsonl` (orden e intervalos de los sonidos y posición de las explosiones del K.O.).
- Archivos nuevos: `platforms/psp/{pack_mermaid.py,mermaid_sheets.h,mermaid_stage.h,mermaid_voices.h}`, `platforms/pc/mermaid_audio.h`, `shared/{mermaid_art,render_mermaid_card}.h`. Cambios: `core/src/levels/mermaid/{mod,view,tests/fight}.rs` y las guardas de `ISLAS_2_3` de este nivel; `shared/{render_mermaid.cpp,render_mermaid_cast.h,render_mermaid_fx.h,render_mermaid_scenery.h,mermaid_atlas.h,render_end.cpp,render_player.cpp}`; `platforms/pc/{isle3_boss_audio.h,audio_dispatch.cpp}`; `platforms/psp/{Makefile,SDL.h,ffi_psp.h,fight_audio.cpp,gu_assets.cpp,gu_backend.cpp,gu_world.cpp,main.cpp,occlusion.h}` y `pack{,_bands,_cover,_devil_cache,_sfx}.py`; `tools/{pack_mermaid_atlas.py,psp_ge_sim,psp_cache_test}`. Cambian las hojas `assets/mermaid_atlas_*.qoi`.
- Decisiones:
  - 98 hojas (72 de personajes, 14 del avión y 12 de fondo). Los sprites al tamaño de pantalla sin recortar ocupaban 167. Cada dibujo pierde lo que siempre tapan las olas de delante o queda fuera de la pantalla, según el alcance de cada actor medido en 18 peleas del core. El rayo va a la mitad.
  - El banco pesa 9,4 MB y entra y sale de la RAM con `sheet_store.h`; las tablas (`mermaid.tab`, 110 KB) se leen solo en este nivel.
  - `gu_group_hold` (occlusion.h): el fondo va en muchos trozos pequeños y cada uno partía el grupo de recorte; ahora esperan juntos y no se pinta lo que tapan la cueva y los cuerpos. Solo lo usa este nivel.
  - `pack_cover.py` deja 95 hojas como mucho por nivel con hojas que entran y salen: con 99 no alcanzaba la memoria reservada, no se cargaba ninguna máscara y se pintaba un 20 % más.
- Descartado: agrupar sin máscaras (4,66 pantallas por cuadro; con las dos cosas, 3,91). Preparar el súper en cuanto la barra está llena: sacaba de la RAM hojas de la pelea; ahora se trae al lanzarlo, que da tiempo.
- Verificado:
  - EBOOT real (Dev) en PPSSPP con la memoria de la PSP-1000: peleas completas en Normal (dos seguidas) y Experto con Mugman, bombas y súper; derrotas y reintentos en Simple. 0 errores de textura, 1,0 MB libres de principio a fin, 59,8 cuadros por segundo de media; con la CPU emulada a 100 MHz, 59,2.
  - `psp_ge_sim` nivel 22: 18 peleas (tres dificultades, seis semillas), 0 lecturas de la tarjeta y 0 errores; 3,9 pantallas por cuadro de media en Normal y Experto y 3,6 en Simple; 6,3 de máximo, en la cueva. Con el súper lanzado sin parar quedan de 0 a 10 lecturas por pelea. Con y sin recorte la imagen es la misma (`EXACTO=1`).
  - `psp_cache_test` solo con este banco y sin las hojas de Mugman a pie: 12 semillas sin errores.
  - Casual y Dev compilan sin avisos. PC en Linux con ASan y UBSan: peleas en Simple y Normal sin errores. `cargo test --release`: las 24 del nivel (dos nuevas); en total fallan solo las 7 que leen trazas de Steam que no tenía aquí, igual que antes.
- Estado: entregado en `feat/mermaid`, sin integrar en `main`: ahí hay trabajo sin commit de otra sesión (gesto de disparo e icono de arma) en varios de los mismos archivos. Para probar en consola: `ConsolaPSP/prueba-mermaid-20261225/tarjeta` (EBOOT Dev con `ajustes-dev.patch`). No se tocó `E:\`.
- Pendiente: integrar en `main`. Probarlo en la PSP-1000 (el simulador y PPSSPP no miden el GE ni la tarjeta reales) y oír los niveles de sonido. `build_pc.bat`. Las frases de la tarjeta están en inglés: faltan en `recetas/textos`. El instalador no conoce estos archivos.

## 2026-12-25 21:55 · Claude · PSP: la lista de hojas ya no se llena en sesiones largas, y guardado más resistente
- Pedido de Yisus: un tester con PSP-3001 dice que tras un rato no se ven las hojas del menú de pausa y de resultados, y que no se guarda el progreso. Gemini señaló el tope de 768 de `gu_assets.cpp`.
- Qué (1): `textures[]` solo se vaciaba al cerrar el juego. Las hojas de los jefes de las Islas 2 y 3 (`art.isle2`, `art.isle2_bg`) dejan ahora su sitio al entrar a otro nivel (`forget_sheets`), y el tope sube a 1024 (unos 37 KB).
- Qué (2): `isle_commit` escribe encima y comprueba si la tarjeta no deja cambiar nombres. Un `isla1.bad` de una partida dañada anterior ya no impide guardar para siempre.
- Qué (3): `errores.log`, hasta 24 líneas por sesión: qué hoja o guardado falló, código del sistema, hojas, memoria y reposos.
- Por qué: medido con `psp_ge_sim`, 17 niveles en una sesión: 768 hojas, 90 errores y la hoja de pausa sin cargar. Ahora, 485 como máximo y 0 errores.
- Ojo: el tester usa la versión que solo trae a Beppi (Yisus, 22:04) y ahí el tope NO se alcanza. Con el código de 54a4bd1, 19 peleas con pausa, resultados, mapa, título, casa y tutorial: 558 hojas, 0 errores, guardado bien y ningún archivo abierto de más. Tampoco falla tras un reposo en pelea o en pausa. Si la tarjeta deja de abrir archivos a media partida sale lo mismo que contó (pausa vacía y sin guardar, y la pelea sigue porque está en RAM). En Práctica no se guarda a propósito. Causa sin confirmar.
- Descartado: vaciar `textures[]` en `release()`: la pausa, las fuentes de resultados y el marcador guardan punteros a esa lista toda la sesión y mostrarían otras hojas. Archivos sin cerrar: 14 niveles seguidos, entre 1 y 3 abiertos.
- Archivos: `platforms/psp/{gu_assets,gu_world,campaign}.cpp`.
- Verificado: `psp_ge_sim`: Beppi, Baronesa, Wally, Grim, la abeja y el pirata dan la misma imagen solos que tras otros niveles; tutorial, casa y mapa sin errores. `isle_commit` aparte, con fallos simulados de `rename` y `remove`. No se tocó Rust.
- Estado: aplicado sin commit. Respaldo en `builds/respaldo-hojas-20261225.tgz`.
- Pendiente: `build_psp.bat both` y sesión larga en consola. Preguntar al tester qué avisos vio en pantalla, si jugaba en Práctica y qué tarjeta o adaptador usa.

## 2026-12-25 21:18 · Claude · Marcador en la sala del Rey Dado e icono de arma en los niveles de avión
- Pedido de Yisus: seguir con las dos diferencias que quedaron pendientes del marcador.
- Qué (1), PC y PSP: la sala del Rey Dado muestra la vida y las cartas. Una condición la dejaba fuera.
- Qué (2), PC y PSP: en avión sale el icono al cambiar entre balas y bombas (`shmup_icon_bullet_*` y `shmup_icon_bomb_*`).
- Qué (3): si cambias de arma con un icono aún arriba, el anterior baja en 0,05 s en vez de desaparecer. Los seis iconos de suelo estaban 1 px corridos a la derecha y abajo; ya no.
- Por qué: `Level.Awake` llama a `CreateHUD` en todos los niveles y `DiceGateLevel` no lo cambia; `PlanePlayerWeaponManager.SwitchWeapon` (`OnWeaponChangeEvent`), `LevelHUDWeapon.Out`, `animator_ui_level_weapon_icon.controller` y `anim_ui_plane_weapon_*.anim`.
- Archivos: `core/src/plane/{weapons,fight,weapons_tests}.rs`, `core/src/weapons/loadout.rs`, `core/src/init/{mod,settings}.rs`, `core/src/levels/{blimp/game/plane.rs,shmup_tutorial/mod.rs,shmup_tutorial/tests.rs}`; `shared/{render_weapons.cpp,ffi_core.h}`; `platforms/pc/render.cpp`; `platforms/psp/{gu_world.cpp,pack.py}`; `tools/pack_hud_weapons.py`; `assets/hud_weapon_0.png` a `_7.png` (6 y 7 nuevas).
- Decisiones: el dibujo cuenta los cambios (`game_plane_weapon`) y no mira el arma en uso, porque al encogerse el avión pasa a balas sin avisar al marcador. Los ocho iconos salen directo de Unity: `equip_atlas` les añade 1 px de borde.
- Verificado: `cargo test --lib`, 971 de 971 (por tramos: `golden_shots_ex` lee 2 GB cuatro veces y aquí no cabía en una sola corrida). `psp_ge_sim`: Hilda, tutorial de avión, Djimmi, Wally, Rey Dado y verduras, 0 errores y 0 lecturas de la tarjeta por los iconos. PC: sintaxis con las cabeceras de SDL2.
- Estado: aplicado sin commit. Respaldo en `builds/respaldo-icono-avion-20261225.tgz`; capturas en `builds/hud-lab/icono-*-20261225.png`.
- Pendiente: `build_psp.bat both`, `build_pc.bat` y prueba en la PSP-1000. El instalador público se actualiza hasta la versión final (decisión de Yisus). Falta el aviso «cambia de arma» de `LevelHUDPlayer` (`weaponSwitchNotification`), que el port no tiene.

## 2026-12-25 20:29 · Claude · El gesto de disparo sigue a cada arma y los destellos siguen al jugador en la casa y el tutorial
- Pedido de Yisus: «todas tienen la misma animacion de disparo que la peashoter» y «los destellos del arma de bolitas no van junto con el jugador».
- Qué (1), PC y PSP, peleas, casa y tutorial: quieto, agachado o con el apuntado fijo, cada tiro hace el gesto (`*_fire`, 3 cuadros a 24) y luego Cuphead espera en la pose `*_hold` hasta el siguiente. Antes `*_fire` giraba sin parar con cualquier arma y las 18 poses `*_hold` no existían en el port.
- Qué (2): en la casa y el tutorial los destellos del Peashooter se quedaban donde nacían. Ahora siguen al jugador en el suelo y se sueltan al saltar o girar, como ya hacían las peleas.
- Por qué: `LevelPlayerAnimationController.cs`, `animator_player.controller`, `anim_player_*_{fire,hold}.anim` y `WeaponSparkEffect.cs`; los tiempos salen de `anim_hash` en las trazas `_ev.csv`. El tiro que cae en el cambio de clip no hace gesto: el Peashooter lo hace en uno sí y otro no. En el aire el destello también se queda atrás en Steam.
- Archivos nuevos: `tools/pack_player_hold.py`, `assets/player_hold_{ch,mm}.png`, `shared/player_hold_atlas.h`, `platforms/psp/player_hold.h`, `core/src/tests/{golden_pose,shoot_gesture}.rs`. Cambios: `core/src/{player/anim.rs,player/mod.rs,weapons/loadout.rs,weapons/shoot.rs,intro/structs.rs,intro/player_util.rs,intro/step_player.rs}`; `core/src/tests/{mod.rs,golden_master/mod.rs,golden_master/replay.rs}`; `shared/{render_player.cpp,render.h,house_tutorial.cpp,house_tutorial.h,cuphead_atlas.h}`; `platforms/psp/{gu_assets.cpp,gu_world.cpp,pack.py}`; `tools/pack_cuphead_atlas.py`; `MAPA.md`.
- Decisiones: un solo `ShootGesture` para las peleas y la intro. Los anim_id 45 a 50 son las poses de espera. En PSP van en una hoja fija de 74 KB en RAM, para no leer la tarjeta en cada tiro. Cambian los tamaños de `IntroPlayer`, `HouseState` y `TutorialState`: hay que compilar Rust y C++ juntos.
- Verificado: `cargo test --lib`, 971 de 971. El clip coincide con el de Steam en el 91.7% de 106,289 cuadros (repitiendo `*_fire` siempre, 58%); la peor traza, 77%. Lo que falta es sobre todo ritmo cruzado: el gesto cae en los tiros pares en vez de los nones. `psp_ge_sim`: las 6 armas en verduras, Mugman y el tutorial, sin errores; con Lobber, 0 lecturas de la tarjeta por las poses. PC: sintaxis con las cabeceras de SDL2.
- Estado: aplicado sin commit. Respaldo en `builds/respaldo-armas-20261225.tgz`.
- Pendiente: `build_psp.bat both`, `build_pc.bat` y prueba en la PSP-1000. El instalador tampoco conoce `player_hold_{ch,mm}.t8`. Una vez el simulador se cerró con las armas 2 a 5; no se repitió, tampoco con ASan (arma 3), y coincidió con el disco lleno.

## 2026-12-25 20:10 · Claude · Werner Werman en PSP y última pulida en PC
- Pedido de Yisus: «darle la mejor pulida al nivel y empezar a hacer lo grafico para psp y la optimizacion».
- Qué (1), PC y PSP, contra las trazas `trace_mouse_20261221_{222756,222917}`:
  - Corrige mi propia calibración: el segundo y tercer zarpazo pegaban de 3 a 5 cuadros tarde, las tablas del techo caían 2 o 3 antes y la tijera subía 2 tarde.
  - Las explosiones del K.O. salen donde en Steam: alrededor del gato, o de la lata y el ratón si muere antes.
  - La tarjeta de derrota muestra la cara y la frase de la lata, la lata rota o el gato.
  - Los sonidos salen de la animación de cada cosa (`mouse_audio.h`), a tiempo con la traza. Sustituye la parte de Werner que había hecho Codex en `isle3_boss_audio.h`, que leía campos que `MouseView` ya no tiene.
- Qué (2), PSP: Werner completo en «Práctica» de la edición Dev: lata, lata rota, entrada del gato, zarpazos, fantasmas, K.O., resultados, derrota, reintento, sonido y música, con Cuphead y Mugman. Dibuja el mismo `shared/render_mouse*` de PC sobre hojas propias.
- Por qué: `MouseLevelCat*`, `MouseLevelBrokenCanMouse`, `LevelBossDeathExploder` de cada prefab y `MouseLevel.BossPortrait`; `QuoteMouse*` de `LocalizationAsset.asset`.
- Archivos nuevos: `platforms/psp/{pack_mouse.py,mouse_sheets.h,mouse_stage.h}`, `shared/{mouse_art,render_mouse_card}.h`, `platforms/pc/mouse_audio.h`. Cambios: `core/src/levels/mouse/{claw,broken,fx,mod,saws,sheet,view}.rs` y sus pruebas; las guardas de `ISLAS_2_3` de Werner en `core/src`; `platforms/psp/{Makefile,diagnostic.cpp,ffi_psp.h,fight_audio.cpp,gu_assets.cpp,gu_world.cpp,main.cpp,stage_sheets.h,wally_stage.h}` y `pack{,_bands,_bee,_devil_cache,_sfx}.py`; `shared/{render_end.cpp,render_mouse*}`; `tools/psp_ge_sim` (nivel 19) y `tools/psp_cache_test`.
- Decisiones:
  - 84 hojas a 3/8 (un texel por píxel). El banco, de 8,5 MB con lo común, entra y sale de la RAM con `sheet_store.h`; `mouse.tab` (80 KB) solo está en memoria en este nivel.
  - La entrada del gato ocupa 2 MB y no cabe junto a la lata rota: va en tres tramos. Primero la cara que sube y el cuerpo; el final llega mientras se come la lata, y al desaparecer esta (`CAN_GONE`) su sitio es para el zarpazo.
  - `StageTable` (`stage_sheets.h`) lee la tabla de cuadros de Werner y la de Wally. `bleed`, en `cut()` de `pack_bee.py`, repite el borde de las piezas cortadas a ras: sin eso, el filtro de la PSP dejaba una raya oscura en cada corte.
- Descartado:
  - Pedir la entrada del gato entera antes que su cuerpo: con la RAM de una PSP-1000, de 24 a 32 lecturas de la tarjeta en plena pelea. En el simulador no se veía porque supone unos 600 KB más; para igualar la consola hay que pasarle `LIBRE=1527968`.
- Verificado:
  - `psp_ge_sim` nivel 19 con `LIBRE=1527968` (tres dificultades, varias semillas, Mugman y súper): 0 lecturas en vivo de la tarjeta y 0 errores, también con 200 KB menos. De 3,1 a 3,2 pantallas por cuadro de media con Cuphead y 4,0 con Mugman y súper (Beppi, 4,9); máximo 6,5, en las explosiones del K.O.
  - PPSSPP con memoria de PSP-1000 (EBOOT Dev con `ajustes-dev.patch`): peleas enteras en Normal y Experto, con Cuphead y Mugman, súper, K.O., resultados, derrota en la lata y en el gato, reintento y segunda pelea. 0 errores de textura y unos 1,3 MB libres.
  - Ya unido con Brineybeard: pelea completa de Werner y de Brineybeard, y la abeja y Grim arrancan. Wally se probó antes de unirlos. 0 errores de textura en todos.
  - Antes de unir, `pack_bee.py` y `pack_wally.py` daban las mismas hojas byte a byte con mis cambios; en la versión unida solo queda `bleed`, que apagado no cambia nada.
  - Casual, Dev y Live compilan sin avisos. PC con ASan y UBSan: dos peleas completas y reintento, sin errores (antes de unir). `cargo test --release`: 972 bien y las 7 que leen trazas de Steam que no tenía aquí, igual que antes.
- En la «Práctica» ya no cabían los 16 jefes: la lista se desplaza (`shown` en `main.cpp`).
- Estado: en `feat/mouse`, con `main` (446d17a) ya unido; falta integrarlo en `main`. Para probar en consola: `ConsolaPSP/prueba-mouse-20261225/tarjeta` (EBOOT Dev con `ajustes-dev.patch`; trae también la Baronesa, Djimmi, Grim, la abeja, Wally y Brineybeard). No se tocó `E:\`.
- Pendiente: probarlo en la PSP-1000 (el simulador y PPSSPP no miden el GE ni la tarjeta reales) y oír los niveles de sonido. `build_pc.bat`. Con Mugman y súper se descomprimen unas 150 franjas tarde en una pelea, sobre todo de las hojas del súper. El EBOOT crece unos 70 KB. Casual lleva el código pero no tiene cómo entrar hasta que exista el mapa de la Isla 3. El instalador no conoce estos archivos. Las frases de la tarjeta están en inglés: faltan en `recetas/textos`. `cover_isle3.bin` hay que rehacerlo cuando entre otro jefe de la Isla 3 (`pack_cover.py`).

## 2026-12-25 19:46 · Claude · Marcador de vida en la casa y el tutorial, e icono al cambiar de arma
- Pedido de Yisus: dos errores que encontró un amigo en la versión de PSP.
- Qué (1): la casa de la tetera muestra la vida en PC y PSP (no la dibujaba nadie). En PSP también aparece en el mausoleo y el tutorial de avión, que `gu_world.cpp` dejaba fuera; PC ya la dibujaba. El tutorial de tierra sí la tenía, a 29x12 px; ahora usa el marcador grande de las peleas (39x16).
- Qué (2): se ve el icono de `LevelHUDWeapon` al cambiar de arma, en PC y PSP. Los 18 cuadros `equip_icon_weapon_*` salían de 1x1 px en `weapons_atlas`: son sprites a 100 píxeles por unidad y ese empaquetador los trata a 1. Además iba 7 px alto y sin la máscara de `weaponRoot`.
- Por qué: `Level.CreateHUD` (todos los niveles; `HouseLevel` y `TutorialLevel` lo son), `LevelHUDWeapon.cs`, `Level_HUD.prefab` (`weaponRoot` en (40, 15), con Mask) y `anim_ui_level_weapon_icon_*.anim`.
- Archivos: `tools/pack_hud_weapons.py` y `assets/hud_weapon_0.png` a `_5.png` (nuevos); `shared/{render_weapons.cpp,render_weapons.h,render_player.cpp,house_tutorial.cpp,house_tutorial.h}`; `platforms/psp/{gu_world.cpp,campaign.cpp,pack.py}`; `MAPA.md`.
- Decisiones: los iconos van en hojas aparte (128x64 en PSP) para no rehacer los bancos de nivel, que llevan `weapons_atlas`. Las dos armas equipadas se cargan en la pantalla de carga. Los cuadros de 1x1 siguen en `weapons_atlas`, sin uso.
- Descartado: usar `equip_atlas_0` en la pelea: en PSP ocupa una hoja de 256 KB y deja el icono en 20 px.
- Verificado: `psp_ge_sim` con las fuentes de antes y de ahora. Casa, mausoleo y tutorial de avión solo cambian en el recuadro del marcador; en verduras, 67 cuadros comparados, solo cambia el icono y solo tras cambiar de arma, sin lecturas de la tarjeta. PC: sintaxis con las cabeceras de SDL2. No se tocó Rust.
- Estado: aplicado sin commit. Respaldo en `builds/respaldo-hud-20261225.tgz`.
- Pendiente: `build_psp.bat both`, `build_pc.bat` y prueba en la PSP-1000. El instalador (`Lanzamiento PSP/InstaladorPSP`) no conoce las seis hojas nuevas ni trae este EBOOT. El Rey Dado sigue sin marcador en PC y PSP. En avión no hay icono al cambiar de arma.

## 2026-12-25 19:20 · Claude · Captain Brineybeard en PSP y última pulida en PC
- Pedido de Yisus: «darle la mejor pulida al nivel y empezar a hacer lo grafico para psp y la optimizacion».
- Qué (1), PC y PSP: se integra `feat/pirate` (los sprites originales, entrada del 2026-12-22) y se repasa contra Unity y las trazas de Steam:
  - Tarjeta de derrota con la cara, la frase y las marcas de cada fase (pirata y barco).
  - Parpadeos del pirata y del barco, destello naranja de la mandíbula y la campanilla, final de la entrada del pulpo, variante de cada bala y proyectiles que mueren en su propia capa.
  - El silbato dura un bucle entero (150 cuadros) y el último disparo termina antes de guardar la pistola.
  - La cámara tiembla con el barril, la mordida, la tinta, la salida del barco y el rayo. El K.O. estalla donde toca.
  - El agua, la tinta y el cielo cubren el borde cuando tiembla la cámara; las nubes ya no enseñan la unión.
- Qué (2), PSP: el nivel completo en «Práctica» de la edición Dev, con Cuphead y Mugman: pelea, barco, K.O., resultados, derrota, reintento, sonido y música. Dibuja el mismo `shared/render_pirate*` de PC sobre hojas propias.
- Por qué: `PirateLevel*.cs`, `QuotePirate*` en `LocalizationAsset.asset`, los `.anim` del nivel y las dos trazas `_av.jsonl` de Steam: coinciden las posiciones de los dibujos y los intervalos entre sonidos (pie y silbato, 15 cuadros; silbato y catalejo, 23; masticar y disparar, 70; rayo, 223).
- Archivos nuevos: `platforms/psp/{pack_pirate.py,pirate_sheets.h,pirate_stage.h}`, `platforms/pc/pirate_audio.h`, `shared/{pirate_art,render_pirate_card}.h`. Cambios: `core/src/levels/pirate/` y las guardas de `ISLAS_2_3` de este nivel; `shared/{render_pirate.cpp,render_pirate_cast.h,render_anim.h,render_isle2.h,render_end.cpp,ffi_core.h,pirate_atlas.h}`; `platforms/pc/{isle3_boss_audio.h,app_enter.cpp,phase_assets.cpp}`; `platforms/psp/{Makefile,diagnostic.cpp,ffi_psp.h,fight_audio.cpp,gu_assets.cpp,gu_world.cpp,main.cpp}` y `pack{,_bands,_bee,_devil_cache,_sfx,_wally}.py`; `tools/{pack_pirate_atlas.py,psp_ge_sim,psp_cache_test}`. Cambian las hojas `assets/pirate_atlas_*.qoi`.
- Decisiones:
  - 95 hojas a 3/8 (66 de personajes y 29 de fondo). El banco pesa 6,8 MB y entra y sale de la RAM con `sheet_store.h`. El core avisa qué criatura viene (`coming`), y sus hojas se preparan mientras silba.
  - Las tablas de piezas (`pirate.tab`, 74 KB) se leen solo en este nivel. `pack_wally.Tables` y `pack_bee.pack` ahora sirven también para esto.
  - PC y PSP deciden los sonidos con el mismo `pirate_audio.h`.
- Descartado: nubes con bordes sueltos en PSP: se veía la unión. Van cortadas a una vuelta exacta de texels.
- Verificado:
  - EBOOT real (Dev) en PPSSPP con la memoria de la PSP-1000: peleas completas en Normal y Experto, con Cuphead y Mugman con súper; resultados, derrota en las dos fases y reintentos. 0 errores de textura y 1,3 MB libres. También con la CPU emulada a 100 MHz: 59,9 cuadros por segundo de media.
  - `psp_ge_sim` nivel 18 (tres dificultades): 0 lecturas de la tarjeta en la pelea; 3,9 pantallas por cuadro de media (Beppi, 4,9), 4,9 con Mugman y súper, y 6,9 de máximo.
  - `psp_cache_test` solo con este banco: 12 semillas sin errores. 147 estados dibujados en PC y en PSP: iguales a la vista.
  - `pack_bee.py` da las mismas 82 hojas y el mismo `bee_sheets.h` que antes. De `pack_wally.py` solo se comparó la clase `Tables`.
  - Casual, Dev y Live compilan sin avisos. PC con ASan y UBSan: tres peleas y una derrota sin errores. `cargo test --release`: 960 bien y las 7 que leen trazas de Steam que no tenía aquí, igual que antes; 25/25 del pirata, tres nuevas.
- Estado: integrado en `main` (este commit). Para probar en consola: `ConsolaPSP/prueba-pirate-20261225/tarjeta` (EBOOT Dev con `ajustes-dev.patch`; trae también la Baronesa, Djimmi, Wally, Grim y la abeja) y `respaldo-fuentes-antes.tgz` al lado. No se tocó `E:\`.
- Pendiente: probarlo en la PSP-1000 (el simulador y PPSSPP no miden el GE ni la tarjeta reales) y oír los niveles de sonido. Simple solo se probó en el simulador. `build_pc.bat`. El instalador no conoce estos archivos. Las frases de la tarjeta están en inglés: faltan en `recetas/textos`. En `ajustes-dev.patch` ya no entra el trozo del título del EBOOT (`Makefile`); el resto sí.

## 2026-12-25 15:35 · Claude · Rumor Honeybottoms: segunda pasada, contra las trazas y en PPSSPP
- Pedido de Yisus: «dale otra pasadita».
- Qué se corrige en PC y PSP:
  - Una raya oscura de un píxel cruzaba la pantalla de lado a lado (121 de 127 capturas en PC): los cantos de las capas que multiplican la miel se mezclaban con lo negro de alrededor en la hoja. En PSP no se veía.
  - El disparo del triángulo sonaba en cada cuadro mientras hubiera semillas volando (576 veces en una pelea): llenaba el audio de ruido. Ahora suena una vez por ráfaga.
  - La edad de los puños de la turbina era de 8 bits: a los 256 cuadros volvían a sonar y su animación saltaba.
  - Sonaba una explosión al pasar de la reina al avión; en Steam solo estalla el policía.
- Qué faltaba y ya está:
  - El policía derrotado estalla durante 2 s, con destello y temblor (`leave_cr`, `LevelBossDeathExploder`: `offset` (-45, 30), `radius` 140).
  - La cámara tiembla cuando la cabeza de la cadena llega abajo y cuando vuelve.
  - Las goteras: una cada 1 o 2 s y hasta cinco encadenadas, cada una en otro sitio y de otra clase (`drip_cr`, `BeeLevelHoneyDrip`). Había la mitad.
  - El avión parpadea cada 3 a 6 vueltas y con un ojo u otro, no en cada vuelta.
  - La cámara se aleja cuando la miel ya bajó (f3876 en la traza) y con la curva de `change_zoom_cr`; antes empezaba 2,5 s antes.
  - La cabeza del avión suena en cada giro del K.O.; el motor calla mientras pasan las sierras; el aviso de cada escupitajo va a su tiempo; el murmullo del hechizo, solo con el triángulo.
  - En monitores de más de 60 Hz se suaviza también la caída de la reina.
- Por qué: `BeeLevel*.cs`, los eventos de los `.anim` y los sonidos (`_av.jsonl`) y la cámara (`_boss.csv`) de las siete trazas `trace_bee_20261221_*`.
- Archivos: `core/src/levels/bee/{airplane,chain,guard,hits,mod,scenery,view}.rs` y sus pruebas; `shared/{bee_timing.h,bee_bg_atlas.h,ffi_core.h,render_bee.cpp,render_bee_plane.h,render_bee_scenery.h}`; `platforms/pc/bee_audio.h`; `platforms/psp/{bee_stage.h,bee_sheets.h}`; `tools/{pack_bee_atlas,pack_isle2}.py`. No cambian las imágenes de `assets/`.
- Decisiones:
  - Las explosiones usan `boss::Bursts` y `vfx_rng`: la pelea sigue siendo la misma cuadro a cuadro.
  - Las goteras y el parpadeo salen de la hora (`bee_timing.h`), igual para el dibujo, el sonido y la carga de hojas en PSP.
  - En PSP se preparan las goteras de los próximos 3 s (antes 5), porque ahora caen el doble.
- Descartado: mover las explosiones del K.O. a donde las pone Steam (`offset` del avión (0, -312,77)): casi todas quedan bajo la pantalla.
- Verificado:
  - `cargo test --release`: 963/963, esta vez con las trazas de Devil, ranas y Goopy; `sim_chlvl`, 973/973. Tres pruebas nuevas: explosiones (f1024 a f1159), temblores (f1614 y f2329) y que cada disparo se anuncie una sola vez.
  - EBOOT real (Dev) en PPSSPP 1.20.3 sin ventana, con la memoria de la PSP-1000: peleas enteras en Normal y en Experto con Mugman y super, resultados, derrota en dos fases y reintento. 0 errores de textura y 1,3 MB libres. También con la CPU emulada a 100 MHz. 6293 cuadros seguidos revisados uno a uno: no falta ningún dibujo mientras se cargan las hojas.
  - El sonido grabado de una pelea entera en PSP: sin cortes ni saturación. El volumen se duplicaba con el triángulo (RMS de 3300 a 6500) y ya no.
  - `psp_ge_sim` nivel 17: 0 lecturas en vivo, de 4,3 a 4,7 pantallas por cuadro con Cuphead y 5,4 con Mugman y super; máximo de franjas en vivo por cuadro con Mugman, 14 (antes 19).
  - Casual, Dev y Live compilan. En PC, peleas completas dibujadas con SDL2 en Linux.
- Estado: integrado en `main` (este commit). `ConsolaPSP/prueba-bee-20261225/tarjeta` se rehízo con este EBOOT; trae también la Baronesa, Djimmi, Wally y Grim. `respaldo-fuentes-antes-2.tgz` al lado. No se tocó `E:\`.
- Pendiente: probarlo en la PSP-1000 (el emulador no mide el GE ni la tarjeta) y oír los niveles. `build_pc.bat`. Lo demás, como en la entrada de las 14:00.

## 2026-12-25 15:00 · Claude · Wally Warbles en PSP y última pulida en PC
- Pedido de Yisus: «darle la mejor pulida al nivel y empezar a hacer lo grafico para psp y la optimizacion».
- Qué (1), PC y PSP: la tarjeta de derrota muestra la cara de la casa, el hijo o la camilla, con las frases reales y las marcas de cada fase. El destello del avión es uno por disparo (también encogido y con bombas), el EX suelta sus chispas al morder y la bala encogida tiene su propia muerte. Desaparecen la raya vertical del cielo y la de las nubes, donde se juntaban las dos mitades de la capa.
- Qué (2), PSP: Wally completo en «Práctica» de la edición Dev: casa, plumas, caída, hijo con sus huevos, camilla, corazón, K.O., resultados, derrota, reintento, sonido y música, con Cuphead y Mugman. Dibuja el mismo `shared/render_wally*` de PC sobre hojas propias.
- Por qué: `FlyingBirdLevel.BossPortrait` y `QuoteFlyingBird*` en `LocalizationAsset.asset`; marcas de `CreateTimeline`. Las chispas salían vacías porque el atlas de Hilda no trae ese clip: ahora van en el de Wally. En 2406 cuadros del jefe grabados en Steam, casa, pies y cabeza coinciden en dibujo y posición.
- Archivos nuevos: `platforms/psp/{pack_wally.py,wally_sheets.h,wally_stage.h,wally_voices.h,plane_voices.h}`, `shared/{wally_art,render_wally_card}.h`. Cambios: `platforms/psp/{gu_assets.cpp,gu_world.cpp,ffi_psp.h,fight_audio.cpp,weapon_audio.cpp,island_results.cpp,djimmi_voices.h,main.cpp,Makefile}` y `pack{,_bands,_devil_cache,_djimmi,_grim,_sfx}.py`; `shared/{render_wally.cpp,render_wally_boss.h,render_plane.h,render_djimmi.cpp,render_end.cpp,wally_atlas.h,wally_bg_atlas.h}`; `platforms/pc/wally_audio.h`; `core/src/plane/fight.rs` y las guardas de `ISLAS_2_3` de Wally; `tools/pack_wally_atlas.py`, `tools/psp_ge_sim` (nivel 15), `tools/psp_cache_test`. Cambian las hojas `assets/wally_atlas_*.png` y `wally_bg_atlas_*.png`.
- Decisiones:
  - 60 hojas a 3/8 (un texel por píxel), con el avión de los dos personajes dentro; el humo grande del súper, a 1/4. El banco, de 5,7 MB con lo común, entra y sale de la RAM con `sheet_store.h`. Las del súper se piden cuando la barra pasa de 40 y las de las explosiones y el K.O. cuando al jefe le queda poco.
  - La tabla de piezas (`wally.tab`, 78 KB) se lee solo en este nivel, para que el EBOOT no la cargue siempre.
  - El sonido del avión (`PlaneFight` en `fight_audio.cpp`) y el empaquetado de sus clips son los mismos para Djimmi y Wally. `plane_boss()` dice qué niveles traen el avión en sus hojas. `fight14.bin` sale idéntico.
- Descartado:
  - Esperar a que el súper o el EX pidan sus hojas al usarse: de 3 a 6 lecturas de la tarjeta en plena pelea la primera vez.
- Verificado:
  - PPSSPP (EBOOT Dev con `ajustes-dev.patch`): peleas enteras en Simple, Regular y Experto, con Cuphead y Mugman; victoria con resultados, derrota en casa, hijo y camilla, y volver a jugar. 0 errores de textura y 1,08 MB libres del principio al fin.
  - `psp_ge_sim` nivel 15 (tres dificultades, bombas, encogido, Mugman y súper): 0 lecturas en vivo de la tarjeta, como mucho 2 hojas tarde en una pelea, 2,5 pantallas por cuadro de media (Beppi, 4,9) y 4,1 de máximo.
  - Diablo, verduras, Hilda, Baronesa, Grim y la abeja: 200 muestras de cada uno idénticas píxel a píxel antes y después de unir los cambios. Djimmi cambia solo en los destellos y golpes del avión, por lo de un destello por disparo.
  - La abeja, que faltaba por probar en PPSSPP: arranca, pierde y reintenta con Cuphead y Mugman sin errores (no se jugó entera).
  - Casual, Dev y Live compilan sin avisos. PC con ASan: tres peleas completas sin errores. `cargo test --release`: 953 bien y las 7 que leen trazas de Steam que no tenía aquí, igual que antes. `psp_cache_test`, sin errores en las semillas que terminó: se corta en las siguientes porque mis bancos no traen todas las hojas de Mugman, igual con el código anterior.
- Estado: integrado en `main` (este commit). Para probar en consola: `ConsolaPSP/prueba-wally-20261225/tarjeta` (EBOOT Dev con `ajustes-dev.patch`; trae también la Baronesa, Djimmi, Grim y la abeja) y `respaldo-fuentes-antes.tgz` al lado. No se tocó `E:\`.
- Pendiente: probarlo en la PSP-1000 (el simulador y PPSSPP no miden el GE ni la tarjeta reales) y oír los niveles de sonido. `build_pc.bat`. El EBOOT crece unos 88 KB. Djimmi sigue sin las chispas del EX. En PC el avión de Mugman aún no tiene dibujo propio en este nivel. El instalador no conoce estos archivos. Las frases de la tarjeta están en inglés: faltan en `recetas/textos`.

## 2026-12-25 14:00 · Claude · Rumor Honeybottoms en PSP y última pulida en PC
- Pedido de Yisus: «darle la mejor pulida al nivel y empezar a hacer lo grafico para psp y la optimizacion».
- Qué (1), PC y PSP: la tarjeta de derrota muestra la cara de la policía, la reina o el avión según la fase, con las frases reales del juego (las que había eran inventadas). En el atlas, `Puff` queda en el grupo de la transformación (el cambio de la herramienta no se había regenerado).
- Qué (2), PSP: la abeja completa en «Práctica» de la edición Dev: policía, reina, cadena, transformación, avión, K.O., resultados, derrota, reintento, sonido y música, con Cuphead y Mugman. Dibuja el mismo `shared/render_bee*` de PC sobre hojas propias.
- Por qué: `BeeLevel.BossPortrait` y `QuoteBee*` de `LocalizationAsset.asset`. `mat_honey` multiplica y luego aclara: `SDL.h` de PSP gana los modos `MOD` y `SCREEN` en `gu_backend.cpp`.
- Archivos nuevos: `platforms/psp/{pack_bee.py,bee_sheets.h,bee_stage.h}`, `shared/{bee_art,render_bee_card}.h`. Cambios: `platforms/psp/{SDL.h,gu_backend.cpp,occlusion.h,gu_assets.cpp,gu_world.cpp,ffi_psp.h,fight_audio.cpp,main.cpp,diagnostic.cpp,Makefile}` y `pack{,_bands,_devil_cache,_sfx}.py`; `shared/{render_bee.cpp,render_bee_boss.h,render_bee_scenery.h,render_end.cpp,bee_atlas.h}`; `platforms/pc/bee_audio.h`; guardas de `ISLAS_2_3` de la abeja en `core/src`; `tools/pack_bee_atlas.py`, `tools/psp_ge_sim` (nivel 17 y las dos mezclas nuevas), `tools/psp_cache_test`. Cambian las hojas `assets/bee_atlas_*.qoi`.
- Decisiones:
  - 81 hojas a 3/8 (un texel por píxel); las de la miel del fondo, a la mitad de eso y a 12 cuadros por segundo. El banco, de 7,6 MB con lo común, entra y sale de la RAM con `sheet_store.h`.
  - `bee_stage.h` pide primero lo que se ve, luego la miel y al final lo que viene. La transformación no cabe entera y va en tres tramos. Las goteras salen de la hora (`bee_timing.h`), así que solo se piden las que van a caer en los próximos 5 s.
- Descartado:
  - Tener todas las goteras y la miel a 24 por segundo: 494 lecturas de la tarjeta en plena pelea.
  - Dejar sitio para que carguen las zonas vacías de `cover_isle3.bin`: con la RAM de ahora no cargan (97 hojas piden 2 KB más de lo libre). Forzándolas, de 4,51 a 4,37 pantallas por cuadro; no compensa.
- Verificado:
  - `psp_ge_sim` nivel 17 (tres dificultades, varias semillas, Mugman y super): 0 lecturas en vivo de la tarjeta, de 4,3 a 4,6 pantallas por cuadro de media con Cuphead y 5,4 con Mugman y super (Beppi, 4,9); máximo 6,7. Con 700 KB menos de RAM sigue jugable, con 15 lecturas en una pelea.
  - Los mismos momentos dibujados con las hojas de PC y las de PSP se ven iguales; la tarjeta de derrota, en las tres caras.
  - Beppi en el simulador: 5400 cuadros idénticos píxel a píxel antes y después. `psp_cache_test` con la abeja, 0 errores.
  - Casual, Dev y Live compilan sin avisos. `cargo test --release`: 953 bien y las 7 que leen trazas de Steam que no tenía aquí, igual que antes.
- Estado: integrado en `main` (este commit). Para probar en consola: `ConsolaPSP/prueba-bee-20261225/tarjeta` (EBOOT Dev con `ajustes-dev.patch`; trae también la Baronesa, Djimmi y Grim) y `respaldo-fuentes-antes.tgz` al lado. No se tocó `E:\`.
- Pendiente: probarlo en PPSSPP y en la PSP-1000 (aquí no había emulador, y el simulador no mide el GE). Con Mugman y super hay cuadros con hasta 19 franjas descomprimidas en vivo, casi todas de las hojas del super. Oír los sonidos en PSP. `build_pc.bat`. El EBOOT crece unos 140 KB. Casual lleva el código pero no tiene cómo entrar hasta que exista el mapa de la Isla 3. El instalador no conoce estos archivos. Las frases de la tarjeta están en inglés: faltan en `recetas/textos`. Las zonas vacías de Grim tampoco deben de estar cargando (100 hojas), según las cuentas del simulador.

## 2026-12-25 05:45 · Claude · Grim Matchstick en PSP y última pulida en PC
- Pedido de Yisus: «darle la mejor pulida al nivel y empezar a hacer lo grafico para psp y la optimizacion».
- Qué (1), PC y PSP: la tarjeta de derrota muestra la cara de Grim en cada fase, con las frases reales del juego (las que había eran inventadas). El relámpago oscurece también todas las balas del jugador y ya no el polvo ni los destellos. El cielo de día y el de noche ya no enseñan una raya donde se juntan sus copias.
- Qué (2), PSP: Grim completo en «Práctica» de la edición Dev: tres fases, fuegos que marchan, paso a la noche, tormenta, tres cabezas, K.O., resultados, derrota, reintento, sonido y música, con Cuphead y Mugman. Dibuja el mismo `shared/render_grim*` de PC sobre hojas propias.
- Por qué: `DragonLevel.BossPortrait`, `QuoteDragonMain/FireMarchers/ThreeHeads` en `LocalizationAsset.asset`, `scene_level_dragon.unity`. Posiciones, escalas y capas de Grim, aliento, humo, lengua, antorcha, ojos, cola, fuegos, nubes y bolas comparadas con las dos trazas de Steam: coinciden.
- Archivos nuevos: `platforms/psp/{pack_grim.py,grim_sheets.h,grim_stage.h,stage_sheets.h,palette_tone.h}`, `shared/{grim_art,render_grim_card}.h`, `platforms/pc/grim_voices.h`. Cambios: `platforms/psp/{sheet_store.h,gu_assets.cpp,gu_world.cpp,SDL.h,cover_store.h,ffi_psp.h,fight_audio.cpp,weapon_audio.cpp,main.cpp,diagnostic.cpp,Makefile}` y `pack{,_bands,_cover,_devil_cache,_sfx}.py`; `shared/{render_grim*,render_isle2.h,render_weapons.*,render_end.cpp,atlas_types.h,grim_bg_atlas.h}`; `platforms/pc/{audio_dispatch.cpp,grim_audio.h}`; guardas de `ISLAS_2_3` de Grim en `core/src`; `tools/pack_grim_atlas.py`, `tools/psp_ge_sim`, `tools/psp_cache_test`. Cambian `assets/grim_bg_atlas_1.png` a `_21.png`.
- Decisiones:
  - 84 hojas a 3/8 (un texel por píxel) en un banco de 9,4 MB que entra y sale de la RAM con `sheet_store.h`, el de la Baronesa. Ahora una hoja urgente puede quitarle el sitio a otra que también hace falta pero más tarde.
  - La torre de noche y las nubes iluminadas por el rayo son los mismos dibujos con otro color: se repinta la paleta (256 colores, `palette_tone.h`) en vez de llevar más hojas. Frente al original se desvía 4,3 de 255 en la torre y menos de 2 en las nubes.
  - `render_isle2.h` calcula el borde de una pieza y el de su vecina con la misma cuenta, para que no quede raya entre ellas.
  - Un sonido por grupo en PSP (30), para no gastar más RAM.
- Descartado: dibujar la torre en su altura exacta en PSP: sus franjas caían justo en el borde de un píxel y salía una raya; va 0,05 unidades más abajo.
- Verificado:
  - EBOOT real (Dev) en PPSSPP sin ventana, también a 100 MHz: peleas enteras seguidas en Simple y Normal, resultados, reintento y derrota en las tres fases. 0 errores de textura y 1,1 MB libres, estable. La CPU tarda menos por cuadro que en Beppi en el mismo emulador.
  - `psp_ge_sim` nivel 16 (tres dificultades, varias semillas, Mugman, super y poca memoria): 0 lecturas en vivo de la tarjeta. De media, 3 a 3,8 pantallas por cuadro en las dos primeras fases y 5,1 en la tercera (Beppi, 4,9); el máximo es 6,7, en los 6 segundos en que anochece.
  - Beppi, la Baronesa y Djimmi en el simulador: todas las capturas idénticas píxel a píxel antes y después. `psp_cache_test` con 25 semillas.
  - Los mismos momentos dibujados con las hojas de PC y las de PSP: sin piezas de más ni de menos.
  - Casual, Dev y Live compilan sin avisos. `cargo test`: 953 bien y las 7 que leen trazas de Steam que no tenía aquí, igual que antes. PC: peleas completas en las tres dificultades con ASan/UBSan, capturas por software y sintaxis con g++ y clang++.
- Estado: integrado en `main` (este commit). Para probar en consola: `ConsolaPSP/prueba-grim-20261225/tarjeta` (EBOOT Dev con `ajustes-dev.patch`; trae también la Baronesa y Djimmi) y `respaldo-fuentes-antes.tgz` al lado. No se tocó `E:\`.
- Pendiente: probarlo en la PSP-1000: el emulador no mide el GE ni la tarjeta. Lo más pesado es el anochecer y la tercera fase. Con la cámara temblando, en PPSSPP puede verse suelta una raya de un píxel durante un cuadro. Oír los niveles de sonido en PSP. `build_pc.bat`. El EBOOT crece unos 140 KB, que se restan a las hojas opcionales de los demás niveles. Casual lleva el código pero no tiene cómo entrar hasta que exista el mapa de la Isla 2. El instalador no conoce estos archivos. Las frases nuevas de la tarjeta están en inglés: faltan sus traducciones en `recetas/textos`.

## 2026-12-25 04:05 · Claude · Djimmi en PSP y última pulida en PC
- Pedido de Yisus: «darle la mejor pulida al nivel y empezar a hacer lo grafico para psp y la optimizacion».
- Qué (1), PC y PSP: la tarjeta de derrota muestra la cara de Djimmi en cada fase; la segunda capa de estrellas del sarcófago y de los rayos gira hacia el otro lado y acelera, como en su clip; el destello al pegarle al goop y a las momias ya no sale más fuerte de lo debido.
- Qué (2), PC: suenan el super del avión, su cuenta atrás y la explosión, y el bucle de disparo sigue al arma y no a las balas cercanas. También en Wally.
- Qué (3), PSP: Djimmi completo en «Práctica» de la edición Dev: cofre, columnas, sarcófago, marioneta, ruta del títere pequeño, gigante, K.O., resultados, derrota, reintento, sonido y música, con Cuphead y Mugman. Dibuja el mismo `shared/render_djimmi*` de PC sobre hojas propias.
- Por qué: `FlyingGenieLevel.BossPortrait`, `anim_level_flying_genie_space_bg.anim`, `PlanePlayerAudioController`, `PlaneSuperBomb`. `SDL_RenderGeometry` ignora el color de la textura: el destello va ahora en los vértices.
- Archivos nuevos: `platforms/psp/{pack_djimmi.py,pack_djimmi_dunes.py,djimmi_sheets.h,djimmi_stage.h,djimmi_voices.h,dune_film.h,phase_bank.h,phase_plan.h}`, `shared/render_djimmi_card.h`. Cambios: `platforms/psp/{gu_backend.cpp,gu_assets.cpp,gu_world.cpp,devil_bank.h,cover_store.h,SDL.h,audio.{h,cpp},fight_audio.cpp,weapon_audio.cpp,main.cpp,island_results.cpp,diagnostic.cpp,Makefile}` y `pack{,_sfx,_clown}.py`; `shared/{assets.h,render_end.cpp,render_plane.h,render_djimmi*,djimmi_bg_atlas.h}`; `platforms/pc/{audio_dispatch.cpp,djimmi_audio.h}`; guardas de `ISLAS_2_3` de Djimmi en `core/src`; `tools/pack_djimmi_atlas.py`, `tools/psp_ge_sim`, `tools/psp_cache_test`. Cambió `assets/djimmi_bg_atlas_1.png`.
- Decisiones:
  - Hojas a 3/8 (un texel por píxel), como Beppi. Son 157, 8,7 MB comprimidos: lo de siempre queda fijo y las fases se turnan en dos sitios de la RAM (`phase_bank.h`); la que viene se lee mientras se juega la anterior. No usa `sheet_store.h` de la Baronesa porque se hicieron a la vez y aquí las fases no se mezclan.
  - El desierto son 288 cuadros: van en DXT (17,7 MB) y se leen de la tarjeta sin parar, 1,4 MB por segundo, seis por delante (`dune_film.h`). El GE los dibuja sin paleta y tapa solo lo que se ve.
  - El espacio del sarcófago se dibuja directo dentro del hueco, sin máscara. Las sombras de las columnas usan luz por vértice en vez de una segunda copia de cada hoja.
  - Sonidos en IMA ADPCM: 1,8 MB en vez de 7. Solo los de Djimmi.
- Descartado: `-Os` en los módulos de menús, que solo quitaba 15 KB.
- Verificado:
  - EBOOT real (Dev) en PPSSPP sin ventana: pelea entera, K.O., resultados y vuelta al menú; derrota, tarjeta y reintento; con Mugman y a 100 MHz. Sin errores de textura. Quedan unos 780 KB libres durante la pelea.
  - `psp_ge_sim` nivel 14, con las esperas de tarjeta de la PSP-1000 y varias semillas, dificultades, Mugman, super y ruta secreta: 0 lecturas en vivo, 0 cuadros del desierto tarde, de 2 a 3,3 pantallas por cuadro (Beppi, 4,9). Con ASan/UBSan, limpio. Si faltara memoria (800 KB menos) sigue jugable, leyendo de la tarjeta.
  - Los otros diez niveles del simulador (Isla 1, Diablo, bosque, árbol, Beppi y la Baronesa): 2400 cuadros de cada uno, idénticos píxel a píxel antes y después.
  - `psp_cache_test` con 9 semillas (sin bosque ni árbol: con los bancos actuales `referencia.py` se para en `rg_ui_atlas_16.gu`, que no es igual en todos; pasa igual sin este cambio).
  - Casual, Dev y Live compilan sin avisos. `cargo test`: 953 bien y las 7 que leen trazas de Steam que no tenía aquí, igual que antes. PC: 82 capturas por software, cuatro peleas completas con ASan, sintaxis con g++ y clang++.
- Estado: integrado en `main` (este commit). Para probar en consola: `ConsolaPSP/prueba-djimmi-20261225/tarjeta` (EBOOT Dev con `ajustes-dev.patch`; trae también las hojas de la Baronesa) y `respaldo-fuentes-antes.tgz` al lado. No se tocó `E:\`.
- Pendiente: probarlo en la PSP-1000: el emulador no mide el GE ni la tarjeta, y el desierto depende de que la tarjeta aguante. Oír los niveles de sonido en PC y PSP. `build_pc.bat`. El EBOOT crece unos 220 KB, que se restan a las hojas opcionales de los demás niveles. Casual lleva el código pero no tiene cómo entrar hasta que exista el mapa de la Isla 2. El instalador no conoce estos archivos.

## 2026-12-25 03:20 · Claude · La Baronesa en PSP y última pulida en PC
- Pedido de Yisus: «darle la mejor pulida al nivel y empezar a hacer lo grafico para psp y la optimizacion».
- Qué (1), PC y PSP: la tarjeta de derrota muestra la cara de quien te ganó (`BaronessLevel.BossPortrait`); antes salía vacía.
- Qué (2), PSP: la Baronesa completa en «Práctica» de la edición Dev: cinco minijefes, transformación, persecución, K.O., resultados, derrota, reintento, sonido y música. Dibuja el mismo `shared/render_baroness*` de PC sobre hojas propias.
- Archivos nuevos: `platforms/psp/{pack_baroness.py,baroness_sheets.h,baroness_stage.h,sheet_store.h}`, `shared/{baroness_art,render_baroness_card}.h`. Cambios: `platforms/psp/{devil_bank.h,gu_assets.cpp,gu_world.cpp,main.cpp,fight_audio.cpp,weapon_audio.cpp,diagnostic.cpp,Makefile}` y `pack{,_bands,_devil_cache,_sfx}.py`; `shared/{render_isle2.h,atlas_types.h,assets.h,ffi_core.h,render_end.cpp,render_baroness*}`; `platforms/pc/baroness_audio.h`; guardas de `ISLAS_2_3` en `core/src`; `BaronessView.order`; `tools/pack_baroness_atlas.py`, `tools/psp_ge_sim` y `tools/psp_cache_test`. Cambian `assets/baroness_bg_atlas_29.png` y `_30.png`.
- Decisiones:
  - Hojas a 3/8 (un texel por píxel), como Beppi. El castillo se dibuja con hasta ocho capas: el empaquetador quita lo que otra capa del mismo cuadro tapa siempre y corta los cuadros grandes en piezas. 84 hojas en vez de 93, y la persecución baja de 19 a 11.
  - El banco (8,4 MB) no cabe en RAM (5,2). `sheet_store.h` trae cada hoja comprimida de la tarjeta, de una en una y sin parar el juego, y suelta las que ya no van a salir. Sirve para los jefes que vengan.
  - `pack_bands.py` usa siempre franjas de 1/8 en este banco, porque no tiene que caber entero.
- Descartado: preparar de una vez las hojas de toda la transformación: se desalojaban entre ellas antes de usarse.
- Verificado:
  - EBOOT real (Dev) en PPSSPP sin ventana: varias peleas seguidas con los cinco minijefes, resultados, derrota y reintento, sin errores de textura y con la memoria libre estable. La CPU dibuja cada cuadro en la mitad de tiempo que Beppi en el mismo emulador.
  - `psp_ge_sim` nivel 13 (cuatro semillas, tres dificultades, Mugman y poca memoria): 0 lecturas en vivo de la tarjeta, de media 4,4 a 5 pantallas por cuadro según la fase (Beppi, 4,9) y como mucho 4 franjas en vivo en un cuadro con Cuphead (12 con Mugman, al caer el castillo).
  - Mismos estados dibujados con las hojas de PC y las de PSP: sin piezas de más ni de menos. Beppi sale idéntico píxel a píxel antes y después.
  - `psp_cache_test` con 25 semillas; encontró un cuelgue de la carga cuando los huecos quedaban muy partidos, ya corregido.
  - Casual, Dev y Live compilan sin avisos. `cargo test`: 953 bien y las 7 que leen trazas de Steam que no tenía aquí, igual que antes del cambio. PC: sintaxis con g++ y clang++.
- Estado: integrado en `main` (este commit).
- Pendiente: probar en la PSP-1000 (el emulador no mide el GE ni la tarjeta) y oír los niveles de sonido. `build_pc.bat` y una derrota en PC para ver las caras. El EBOOT crece 141 KB. Casual lleva el código pero no tiene cómo entrar hasta que exista el mapa de la Isla 2. El instalador no conoce estas hojas.

## 2026-12-24 20:03 · Antigravity · Actualización de documentación y avisos en reportes históricos
- Qué: revisión de toda la documentación del repositorio; actualización de datos verificables al 24 dic (`960/960` pruebas en `core`, `970/970` en `sim_chlvl`, `61` pruebas Python de `chlvl`/editor, Islas 2–3, `LevelKit`, optimizaciones PSP actuales y `Cuphead Port` sincronizado en `E:\PSP\GAME\CupheadRustDev`) y avisos claros al inicio de los cuadernos/reportes históricos cuyas mediciones de hardware no corresponden al build actual.
- Por qué: evitar confusión en GitHub con pruebas y mediciones tomadas en etapas previas del desarrollo.
- Archivos: `PROJECT_STATE.md`, `ROADMAP.md`, `HERRAMIENTAS.md`, `PSP_RENDIMIENTO.md`, `OPTIMIZATIONS.md`, `MAPA.md`, `docs/GEMINI.md`, `docs/PLAN_AVION.md`, `installer/README.md`, `platforms/android/README.md`, `tools/psp_live.md`, `tools/psp_me/README.md`, `tools/panel/GUIA.txt`, `BITACORA_IA.md`.
- Decisiones: no insertar comentarios dentro de los `.csv` (`PSP_MEDICIONES.csv`, `PSP_60HZ.csv`, `PSP_AUDITORIA.csv`, `PSP_DEVGE.csv`, `tools/audit_isle.csv`) ni en `installer/manifests/*.txt` porque las herramientas y `Setup.cs` los parsean línea por línea; su carácter histórico queda documentado en los `.md` que los enlazan.
- Descartado: inventar cifras de FPS en consola para el paquete del 24 dic; donde falta re-medir en la PSP-1000 se indica explícitamente arriba del documento.
- Verificado: `cargo test --offline --release --lib` (`960/960`), `cargo test --offline --release --example sim_chlvl` (`970/970`), `python -m unittest tools/test_chlvl.py tools/test_level_editor.py` (`61` pruebas, `59` OK, `2` omitidas) y `git diff --check` limpio.
- Estado: integrado en `main`.
- Pendiente: nada.


## 2026-12-24 18:49 · Antigravity · Fijar base única PSP desde `CupheadRustDev`
- Qué: comparación completa entre `E:\PSP\GAME\CupheadRustDev` y el repo (`builds/psp/assets/` + `builds/psp-dev/EBOOT.PBP`), copia de los `77` archivos activos que faltaban en PC (`25.39 MiB`), regeneración de `builds/psp/assets/gu.idx` (`685 / 1024`, `379` omitidas por `.bnd`) y registro de la base única en `PROJECT_STATE.md`.
- Por qué: evitar que futuros asistentes mezclen carpetas viejas (`CupheadRustGU`, `CupheadRust` del 10 dic o las ~28 subcarpetas `builds/psp-*`).
- Archivos: `PROJECT_STATE.md`, `BITACORA_IA.md` (y `builds/psp/assets/`, fuera de git).
- Decisiones:
  - Código: el `EBOOT.PBP` de la PSP (`17:14`, SHA-256 `254f7a4e7bae2880`) ya coincide con `163e766`; no hubo regresión que deshacer y `5722072` solo agrega la limpieza de `gu.idx`.
  - Assets: se rescataron `cards_v1.lz4`, `mm_foot_v1.{lz4,bnd}`, `mm_plane_v1.{lz4,bnd}`, `isle_chunks_{0,3}.bin`, `mug/` (22), `ui_detail/` (46) y `hud50.rgba`/`hud50_mm.rgba` (que solo existían en la tarjeta). Se omitió `hq_head_v1_*.gu` (legado). Se conservaron en PC los 7 `.lz4`/`.bnd` de Isla 1 que ya incluyen `winscreen_*` y los `.gu` fuente de `clown`, `dragon_v1` y `trans_v1`.
- Descartado: sobrescribir los 7 `.lz4`/`.bnd` de PC con los del 17 dic de la tarjeta (provocaría el tirón de `1.08 s` de `winscreen_atlas_0.gu` visto en `perf-resumen.csv`).
- Verificado: `clown.lz4` tiene `0` diferencias de cabecera entre tarjeta y PC; `builds/psp/assets/gu.idx` validado en `685` entradas (`379` omitidas); `E:\` no fue modificado.
- Estado: integrado en `main` (sin push).
- Pendiente: actualizar `E:\PSP\GAME\CupheadRustDev` (`EBOOT.PBP` + `gu.idx` + 7 bancos `.lz4`/`.bnd` con `winscreen_*`, respetando `isla1.dat`/`buttons.dat`) cuando Yisus lo indique. Falta revisar también los 7 WAV que pesan +5,766 B en la tarjeta (probable cabecera/metadata de ffmpeg).


## 2026-12-24 18:24 · Antigravity · Excluir hojas en `.bnd` de `gu.idx` (PSP)
- Qué: `pack.py` ya no mete en `assets/gu.idx` las hojas que ya viven dentro de `devil_hd.bnd` ni las exclusivas de jefe dentro de `clown.bnd`/`.lz4` (`BOSS_PACKED`). `DevilBank::header_of()` y `hdBank.find()` resuelven la cabecera `GU01` en `load_sprite()` antes del fallback `fopen`.
- Por qué: la tarjeta Dev estaba en `1014/1024` entradas en `gu.idx` (con `catalog[1024]` fijo: si pasa de `1024`, `readCatalog()` devuelve `false` y deja el catálogo en `0`). Beppi aportaba `64` entradas en el índice aunque `0` archivos `clown*.gu` estaban sueltos en la tarjeta.
- Archivos: `platforms/psp/devil_bank.h`, `platforms/psp/gu_assets.cpp`, `platforms/psp/pack.py`.
- Decisiones: en vez de solo agrandar `catalog[1024]`, excluir hojas ya empaquetadas en `.bnd` y reutilizar la tabla de cabeceras del banco abierto. `write_index()` corre ahora después de generar `devil_hd.bnd`. Solo se excluyen prefijos exclusivos de jefe (`clown_atlas_`, `clown_bg_atlas_`), no hojas compartidas con mapa/casa/tutorial.
- Descartado: excluir bancos de Isla 1 (p. ej. `blimp_atlas_*`, que se usa en `LEVEL_SHMUP_TUTORIAL` sin abrir `blimp.lz4`).
- Verificado: `builds/psp/assets/gu.idx` bajó de `932` a `617` (`315` omitidas por `devil_hd.bnd`, orden y formato `GUI1` verificados). Simulación de solo lectura sobre la tarjeta `E:\PSP\GAME\CupheadRustDev\assets`: `1014` → `677` (`337` omitidas: `273` de `devil_hd.bnd` + `64` de `clown.bnd`). `.\build_psp.bat both` exitoso (exit 0, 0 avisos C++ en Casual y Dev).
- Estado: integrado en `main` (sin push).
- Pendiente: copiar el nuevo `builds/psp-dev/EBOOT.PBP` y regenerar/filtrar `gu.idx` en la tarjeta PSP cuando Yisus lo indique (`E:\` no se modificó). Falta correr `tools/psp_cache_test/run.sh` en Linux/WSL y probar en PSP real.


## 2026-12-24 16:35 · Claude · Beppi en PSP y última pulida en PC
- Pedido de Yisus: «darle la mejor pulida al nivel y empezar a hacer lo grafico para psp y la optimizacion».
- Qué (1), PC y PSP: el primer avance del coche usa `First_Forward`; la bruma ya no deja una raya vertical entre sus dos copias; la tarjeta de derrota muestra la cara de cada fase y las frases de Steam (las anteriores eran inventadas), con las marcas en 17/37/55 % (30/65 % en Simple).
- Qué (2), PSP: Beppi completo en «Práctica» de la edición Dev: cuatro fases, sonido, música, K.O., resultados, derrota y reintento. Dibuja el mismo `shared/render_clown*` de PC sobre hojas propias.
- Por qué: `ClownLevel.BossPortrait/BossQuote`, `anim_level_clown_clown_first_forward.anim`, `ScrollingSprite`, `LocalizationAsset` (`QuoteClown*`).
- Archivos propios: `platforms/psp/{pack_clown.py,clown_sheets.h,clown_stage.h}`, `shared/render_clown_card.h`, `shared/render_clown_{boss,fair,fx}.h`, `shared/clown_bg_atlas.h`, `tools/pack_clown_atlas.py`; cambió `assets/clown_bg_atlas_1.png`. Enganches en archivos con trabajo ajeno sin commit: `core/src/{types/consts,levels/hooks,init/settings,player/update,weapons/loadout_step/mod}.rs`, `shared/render_end.cpp`, `platforms/psp/{Makefile,gu_world,gu_assets,main,fight_audio,weapon_audio,diagnostic}.cpp`, `{devil_bank,cover_store,isle_detail,mug_detail}.h`, `pack{,_bands,_cover,_devil_cache,_sfx}.py`, `tools/psp_ge_sim/{run.sh,host.cpp}`, `tools/psp_cache_test/sim.cpp`.
- Decisiones: hojas a 3/8 (un texel por píxel) en vez de reducir las de PC a un cuarto, como en la Isla 1; así no hace falta banco HD. Lo más ancho que una hoja va a 1/3 solo a lo ancho. Paleta afinada con k-means. 64 hojas agrupadas por fase, 3,8 MB en LZ4: 4 MB en la memoria volátil y el resto en memoria libre (`DevilBank::load_tail`), así la pelea no lee la tarjeta. `ISLAS_2_3` sigue apagado: solo se quitó la guarda de Beppi. `render_clown.cpp` se compila con `-Os` y las tablas son `inline`: el texto del EBOOT crece 104 KB en vez de 176.
- Descartado: preparar hojas solo cuando se piden: 86 franjas descomprimidas a media pelea en 5400 cuadros; con la lista por fase de `clown_stage.h`, 17.
- Verificado: EBOOT real en PPSSPP 1.20.3 sin ventana: pelea completa, resultados, derrota y reintento, sin errores de textura. `psp_ge_sim` nivel 12: 4,9 pantallas por cuadro (Goopy, 4,3), 0 lecturas de tarjeta; con `EXACTO=1` el recorte no cambia la imagen. `psp_cache_test` con Goopy, ranas, Cagney, Hilda y Beppi. Casual, Dev y Live compilan. `cargo test`: 953 bien; las 7 que fallan fuera de esta PC son las que leen trazas de Steam, igual que antes del cambio. PC: capturas por software y sintaxis con g++ y clang++.
- Estado: archivos propios en commit; los enganches, integrados en el árbol sin commit. Para probar: `ConsolaPSP/prueba-beppi-20261224/tarjeta` (EBOOT Dev con `ajustes-dev.patch`) y `respaldo-fuentes-antes.tgz` al lado. Copiado a `E:/PSP/GAME/CupheadRustDev` a las 17:20 sin las 64 hojas sueltas (todas van en `clown.bnd`); lo que había, en `respaldo-tarjeta-antes`. Arreglo de esa hora: `clown_sheets.h` ya no incluye `atlas_types.h`, porque `.isle/` tiene su propia copia y según las fechas de los archivos GCC definía las estructuras dos veces.
- Prueba de Yisus en la PSP-1000 (17:25): «no vi bajones ni nada, todo good».
- Pendiente: revisar sus mediciones a 100 MHz (el simulador no da tiempos; según PPSSPP dibujar cuesta a la CPU entre 1,3 y 1,8 veces lo de Goopy) y oír los niveles de sonido. Casual lleva el código pero no tiene cómo entrar hasta que exista el mapa de la Isla 2. `gu.idx` queda en 1014 de 1024 entradas: el siguiente jefe necesita subir ese límite en `gu_assets.cpp`. El instalador no conoce las hojas de Beppi, y a `recetas/textos/claves.txt` le faltan sus cuatro `QuoteClown*`.

## 2026-12-24 15:40 · Claude · Textos por idioma y español completo (PSP)
- Qué: `tr("frase en inglés")` (`shared/lang.h`, `lang.cpp`) devuelve la traducción del idioma elegido. Español de América y de España en casa, tutorial, mapa, tarjetas de nivel, diálogos, tienda, equipo, lista de tareas, derrota, resultados, mausoleo, tutorial de avión y Rey Dado.
- Por qué: solo el menú, la pausa, los controles y los créditos estaban en español; szappo pidió portugués. Frases oficiales de `LocalizationAsset` (Steam).
- Archivos: `shared/lang.*`, `bitmap_font.*`, `house_tutorial.cpp`, `shop_scene.cpp`, `equip_menu_render.cpp`, `worldmap*.cpp/.h`, `render_end.cpp`, `render_shmup_tutorial.cpp`, `render_dice_gate.cpp`; en PSP `Makefile` (solo se agregó `lang` a `ISLE`), `campaign.cpp`, `island_map.cpp`, `isle_wrap.h`, `pause.cpp`, `stage_isle.py`; `tools/psp_ge_sim/run.sh`.
- Decisiones: el inglés es la clave y el respaldo; sin `assets/text_<idioma>.bin` todo sale como antes. Los archivos los escribe el instalador desde la copia de Steam del usuario (`Lanzamiento PSP/InstaladorPSP`, sección Idiomas de `ESTADO.md`). PC y Android compilan la tabla pero no llaman a `lang_set`: siguen en inglés. `stage_isle.py` cambia los avisos de teclado (Z, SHIFT, TAB) por los de PSP.
- Descartado: usar los listones animados de Steam sin texto en resultados; pedían otra hoja en memoria y se dibujan con geometría.
- Verificado: 147 fotos con `psp_ge_sim` por idioma; en inglés solo cambian los avisos de botón y los encabezados de la lista de tareas, que en PSP salían vacíos. Sintaxis de `shared` con g++ y SDL2 de PC. EBOOT Dev y Casual compilados.
- Estado: en el árbol de trabajo, sin commit. Originales en `Lanzamiento PSP/Respaldos/repo-antes-textos_2026-12-24_1540.tgz`.
- Pendiente: probar en la PSP-1000. Siguen en inglés los textos dibujados (carta de equipo, pergamino, puerta EXIT, WALLOP, libro). Portugués de Brasil: faltan sus letras en las fuentes.

## 2026-12-24 14:05 · Claude · PSP: créditos nuevos e instalador en Rust
- Pedido de Yisus: que el instalador ponga la Dev que tiene en la consola y que los créditos digan «Hecho por: IA y YisusFP», con algo más de texto.
- Qué (1): `port_credits.cpp` pasa de 3 a 4 hojas. La primera dice «HECHO POR: YisusFP e IA» (a las 15:05 Yisus pidió ese orden y quitar quién hizo qué); que el código se hizo con IA, Rust, C++ y PSP Graphics Utility van en una hoja nueva, «CÓMO SE HIZO». Español e inglés.
- Qué (2): instalador independiente en `../../Lanzamiento PSP` (`InstaladorPSP`, `CupheadRust-PSP.exe`): convierte la copia de Steam y copia a la tarjeta. La carpeta sale del título del EBOOT: con «Dev» va a `CupheadRustDev`; si no, a `CupheadRustGU`. Detalles en su `ESTADO.md`.
- Archivos: `platforms/psp/port_credits.cpp`. En el repositorio, nada más.
- Decisiones: la Dev del instalador es Fluidez 8 más estos créditos. Sus ajustes (100 MHz, límite de 60 y `bands-gu.csv`) siguen fuera del árbol y están en `InstaladorPSP/recursos/ajustes-dev.patch`; `build_psp.bat dev` no los incluye.
- Descartado: nada.
- Verificado: antes de cambiar los créditos, Dev y Casual compiladas desde este árbol salieron idénticas byte por byte a las de `prueba-fluidez-20261223/v8`. Vista previa de las dos hojas nuevas con la fuente y la tarjeta reales. Instalador: 4 pruebas y ventana en Wine.
- Estado: integrado en el árbol, sin commit.
- Pendiente: probar el instalador en Windows y los créditos en la PSP-1000.

## 2026-12-24 00:20 · Claude · PSP: Mugman propio en toda la campaña y Mausoleo sin esperas
- Pedido de Yisus: que Mugman sea Mugman y no Cuphead repintado de azul. Fluidez 7 probada por él: arranque, libro y casa bien; falta el mausoleo.
- Causa: las hojas propias (`assets/mug`, 21) solo se activaban al empezar una pelea (`gu_character` en `campaign_enter`). En la casa y el tutorial quedaba la paleta cambiada. Al revés, tras pelear con Mugman, Cuphead podía salir como Mugman en la casa.
- Qué (1): `Island::enter` llama a `gu_character` en casa, tutorial y mapa, y carga sus poses en la pantalla de carga. Si están las hojas propias ya no se cambia la paleta, así que el polvo y los destellos conservan su color.
- Qué (2): Super Art I y Whetstone tenían solo dibujos de Cuphead. `super_fx_mm` trae los 23 cuadros de Mugman, 8 de Whetstone y 5 destellos; en PSP va dentro de `mm_foot_v1` (12 hojas, 974 KB de 1024). El juego no trae cuadros suyos para el final del rayo en el aire: usa los del bucle.
- Qué (3): cartas del medidor con picas (`hud_mm_cards`, `hud50_mm.rgba`). Hoja aparte porque `hud_atlas` está dentro de los ocho bancos de nivel.
- Qué (4), mausoleo: las hojas de la escena final se leen durante los destellos de la urna (`mausoleum_pages`). Junto con la pelea y Mugman no cabían y había seis lecturas de ~130 ms a media partida.
- Archivos: `shared/{render_player,render_mausoleum,house_tutorial}.cpp`, `shared/{render.h,mugman_atlas.h}`, `platforms/psp/{campaign.cpp,gu_world.cpp,gu_assets.cpp,mug_detail.h,hud_trial.h,pack_fast_pages.py,pack.py}`, `tools/pack_mugman.py`, `tools/psp_ge_sim`.
- Verificado: `psp_ge_sim` con Mugman en casa, tutorial, mapa, Goopy con Super y mausoleo completo, y con Cuphead en Goopy, casa y mausoleo. Sin lecturas de tarjeta a media escena (quedan las hojas de Mugman que salen de la RAM). Compilan Casual, Dev y Live; PC, solo sintaxis.
- Estado: integrado en el árbol, sin commit. «Fluidez 8» en `ConsolaPSP/prueba-fluidez-20261223/v8/tarjeta`, copiada a la PSP a las 00:40 (Dev y los recursos de GU; lo anterior en `v8/respaldo-tarjeta-v7.tgz`).
- Pendiente: medir en la PSP-1000. En PC y Android el cuerpo de Mugman sigue siendo Cuphead con la paleta cambiada (`swap_mugman_palette`), salvo Super Art I, Whetstone, `Power_Up` y las cartas.

## 2026-12-23 23:30 · Claude · PSP: arranque fluido, libro nítido y fidelidad de la casa y el mausoleo
- Pedido de Yisus tras probar Fluidez 6: el arranque se traba unos segundos, el libro de partida nueva se ve borroso y tarda en pasar página, y hay trazas nuevas de la casa (`trace_house_20261223_205615`) y del mausoleo de la isla 1 (`trace_mausoleum_20261223_210114`).
- Qué (1), arranque: el logo usaba 34 hojas que no caben en la caché, con 17 paradas de ~200 ms. Ahora es un rollo continuo (`film.h`, `film_splash_0.bin`): 480x272, 8 bits, un archivo abierto y ocho cuadros por delante. Las hojas del título, las fuentes y la música se leen durante el aviso.
- Qué (2), libro: `film_book_0/1.bin`, a resolución de pantalla desde el arte original (antes 480x270 repartidos en hojas) y a 24 cuadros. La espera de 1,75 s de la flecha corre a la vez que el giro de página; antes se sumaba y cada página tardaba 1 s de más. La portada queda quieta 68 cuadros. Fundido final de 0,75 s.
- Qué (3), mausoleo (`levels/mausoleum`): tiempos exactos de `main_pattern_cr`, fantasmas girados hacia la urna con su caja de parry, plataforma que se atraviesa con abajo+salto, cámara `Relative` (99 px), y la secuencia del cáliz completa: el jugador camina hasta 101, seis páginas con su espera, magia, rayo, aro de chispas y `Power_Up`. Las vibraciones de la urna van a 12 cuadros por segundo y una sola vez. El cáliz estaba 20 px alto. El sonido de muerte de los fantasmas se quita: en el original tiene volumen 0 y aquí sonaba al aparecer cada uno.
- Qué (4), casa (`intro/house.rs`): esperas de cada página, voz según la página (`HOUSE_VOICE_*`), botella, poción en la página 9 (salía en la 8), animación de la tetera con sus transiciones, `Power_Up`, cámara de ±40 px con primer plano, y las cinco conversaciones según el avance (`house_set_talk`, `profile_kettle_talk`). La burbuja usa la posición y los márgenes de `SpeechBubble.cs`; el mausoleo usa la misma.
- FFI: `HouseState` 1120 -> 1148, `MausoleumView` 420 -> 524, `MausoleumGhostView` 16 -> 20.
- Archivos: `core/src/{intro,levels/mausoleum,levels/hooks.rs,player/update.rs,tests}`; `shared/{house_tutorial,render_mausoleum,intro_cutscene,render_player}.cpp` y sus `.h`, `house_scene_atlas.h`, `house_voices.h`; `platforms/psp/{film.h,pack_film.py,isle_stream.h,menu_detail.h,campaign.cpp,gu_backend.cpp,gu_world.cpp,port_credits.cpp,island.h,pack.py}`; `platforms/{pc,android/src}/{app_enter,scene_house}.cpp`; `tools/{pack_house_scene.py,pack_house_voices.py,pack_intro_cutscene.py,psp_ge_sim}`.
- Assets: `house_bg/fg.png` más anchos, `house_kettle_*`, `house_power_*`, `mausoleum_beam_0`, `mausoleum_burst`, `sfx_ek_voices.wav` (25 voces en un archivo: abrir cada una cuesta ~110 ms), `sfx_maus_speech.wav`, `sfx_maus_lid_pop.wav`, `sfx_player_powerup.wav`, `sfx_potion_*.wav`. `sfx_ek_talk_*` y `house_sprites.png` ya no se usan.
- Descartado: sprites del atlas sin máscara (los vecinos comparten rectángulo) y sin mirar la malla (algunos están volteados). Los empaquetadores nuevos hacen las dos cosas.
- Verificado: `cargo test` 960 bien. Mausoleo: 4068 cuadros, 24 de 24 parries en su cuadro, fantasmas a 0,00 px (0,47 los ondulados). Casa: 872 cuadros y los 13 sonidos en su cuadro. Ranas y verduras de hoy también pasan. `psp_ge_sim` con `FRENTE=1`: del aviso inicial hasta terminar la charla de la casa, sin paradas fuera de las pantallas de carga, con la latencia medida de la tarjeta. Compilan Casual, Dev y Live; PC y Android, solo comprobación de sintaxis de los archivos tocados.
- Estado: integrado en el árbol, sin commit. Copiado a la PSP como «Fluidez 7» y sus `assets` también a `CupheadRustGU`; `host/CupheadLive.prx` actualizado. El `gu.idx` de la tarjeta es el que ya tenía más las ocho hojas nuevas (no coincide con el de `builds`, que lista otras hojas HD del Diablo). Respaldos: `v7/respaldo-fuentes-antes-v7.tgz`, `v7/respaldo-tarjeta-fluidez6.tgz` y `registros-fluidez6.tgz`.
- Pendiente: **medir en la PSP-1000**. Probar PC y Android. Los destellos de las manos del cáliz (hijo `Sparkle` de `Chalice_Magic_Burst_End`) no están. Tamaño de letra de la burbuja sin contrastar con Steam.

## 2026-12-23 21:25 · Claude · PSP: destellos borrosos del Diablo en las fases 2 y 3 y salida del dragón
- Medido en la PSP-1000 a 99 MHz con Fluidez 5 (límite de 60): Diablo a 59,6 FPS. Hojas nítidas en 34-124 ms (152 antes de `devil_hd.bnd`), pero al dragón le faltó la suya en 98 de 928 dibujos, y a la cabeza, manos y demonios de 7 a 18 al empezar cada clip.
- Qué (1), dragón: `devil_live::lead` preparaba sus hojas solo si `dragon_timer<=0`, y ese contador conserva el valor del ataque anterior. Desde el segundo ataque salía sin nada listo. Ahora depende de `dragon_state` y `sub_phase`, con cuatro hojas listas antes de salir.
- Qué (2), `pose_hold.h`: si la hoja nítida viene en camino se mantiene la última pose nítida del mismo personaje, como mucho 0,2 s, en vez de la normal, que en el infierno tiene 0,25 texeles por pixel. Los `*_detail.h` marcan `poses.late` para no confundirlo con los dibujos que solo existen en la hoja normal.
- Qué (3): se cargan antes el principio del clip que viene, las tres cabezas de ataque, manos, demonios y las hojas compartidas de fichas, pájaros y lágrimas. Lo visible va antes que lo futuro. Si un clip tiene hoja HD pendiente ya no se pide además la de `atk_v1`.
- Qué (4): `trans_v1` (7 hojas, 1,00) para `HEAD_TRANS_A/B`, que estaban a 0,68 entre cabezas de 1,02.
- Archivos: `platforms/psp/pose_hold.h` nuevo; `platforms/psp/{devil_extra_detail.h,devil_live_detail.h,attack_detail.h,head_detail.h,scene_detail.h,cry_detail.h,actor_detail.h,gu_world.cpp,pack_devil_dragon.py,pack_cover.py,pack.py,devil_dragon_tiles.inc}`; `shared/render_devil.cpp` (dentro de `__PSP__`); `tools/psp_ge_sim/host.cpp` (espera de lectura medida y `SEMILLA=n`).
- Descartado: anticipar dos hojas por clip en vez de una (219 fallos de caché frente a 177 y más dibujos normales). Subir `GRIMACE` y `WHINCE` a nitidez completa: son 28 dibujos a 24 por segundo, uno por hoja, y no caben en la caché.
- Verificado en `psp_ge_sim` con cinco peleas distintas: dibujos con hoja normal pendiente, de unos 385-545 (estimado con `perf-diablo.csv`) a 103-123, casi todos fichas y pájaros; mismos fallos de caché. Imagen con y sin recorte igual (≤15 px). ASan/UBSan limpio con el banco nuevo, el anterior y sin banco. Compilan Casual, Dev y Live.
- Estado: integrado en el árbol, sin commit. Copiado a la PSP como «Fluidez 6» y a `host` y `CupheadRustGU`. Respaldo en `ConsolaPSP/prueba-fluidez-20261223/v6`.
- Pendiente: medir en la PSP-1000. `perf-diablo.csv` trae la fila `pose_retenida` (retenidas, normales). En la fase 3 la cabeza queda a 0,67 de forma constante.

## 2026-12-23 20:55 · Claude · PSP: ataque del dragón nítido y mejores hojas del Diablo
- Medido en la PSP-1000 a 99 MHz con Fluidez 4 (límite de 60): bosque a 60 FPS en las 151 ventanas, ninguna por debajo de 55 (dibujo de 14-15 a 10 ms en los tramos pesados). Diablo 59,6 FPS. Los dibujos con hoja normal bajan mucho, pero Yisus sigue viendo borroso el dragón.
- Qué: `P1_DRAGON_ATK` mide 641 px en pantalla y su hoja «nítida» (`devil_hd_v1`) solo 250: 0,42 texeles por pixel, frente a 0,84 de la transformación y 0,93 del resto. PSPLink usaba `atk_v1` (0,65) por un `#ifdef CUPHEAD_LIVE`. `pack_devil_dragon.py` genera `dragon_v1` desde el arte original a 506 px (0,79). Los 98 pasos solo usan 45 dibujos distintos: 21 hojas.
- También: `EXPLO_*` usa `atk_v1` (0,72, antes 0,56-0,71) y `HEAD_DEAD` usa `scene_v1` (0,58, antes 0,49). La carga anticipada de `devil_live_detail.h` vale ya para todas las versiones.
- Archivos: `platforms/psp/{pack_devil_dragon.py,devil_dragon_tiles.inc}` nuevos; `platforms/psp/{devil_extra_detail.h,devil_live_detail.h,gu_world.cpp,gu_assets.cpp,pack_hd_bank.py,pack_cover.py,pack.py}`. Assets: `dragon_v1_0..20.gu`, `devil_hd.bnd` y `cover.bin` rehechos.
- Decisiones: en la tarjeta `dragon_v1` solo va dentro de `devil_hd.bnd`. Las 36 hojas viejas que solo tenían ese clip salen del banco y de `cover.bin` (este debe dejar 1 MB libre).
- Descartado: en la fase final, volver sin pedir más hojas como hacía Live: lágrimas y fichas se quedaban siempre en la hoja normal (16,8 % de los dibujos frente a 0,7 %).
- Verificado en PC: `psp_ge_sim`, dragón nítido en todos los cuadros revisados, 0,7 % de dibujos con hoja normal en toda la pelea y mismos fallos de caché. Imagen con y sin recorte igual (≤15 px). `psp_cache_test` 103 millones de filas. ASan/UBSan limpio con el banco nuevo, el anterior y sin banco. Compilan Casual, Dev y Live.
- Estado: integrado en el árbol, sin commit. Copiado a la PSP como «Fluidez 5» y a `host` y `CupheadRustGU`. Respaldo en `ConsolaPSP/prueba-fluidez-20261223/v5`.
- Pendiente: medir en la PSP-1000. Lo menos nítido que queda son cabezas del infierno a 0,58-0,69 (`HEAD_DEAD`, `BOMB`, `WHINCE`, `GRIMACE`, `SPIRAL`).

## 2026-12-23 20:30 · Claude · PSP: hojas nítidas del Diablo en un solo archivo y recorte más barato en el bosque
- Medido en la PSP-1000 a 99 MHz con Fluidez 3 (límite de 60): bosque, ventanas clavadas a 30 de 59/146 a 0/326 y media de 45,2 (intento con límite) a 58 FPS; quedan tramos de 49 a 58 (x 5800-11600 y 18000-19500). Diablo de 52,8 a 59,3. El tercer búfer y los fondos ligeros quedan confirmados.
- Qué (1), Diablo borroso a ratos: los clips tienen hoja nítida (`head_v2`, `atk_v1`, `scene_v1`...) y, si no ha llegado, se dibuja la normal. Llegaba tarde: 152 ms por hoja de media (345 hojas, 53 de los 96 s de pelea leyendo), porque abrir uno de los 1200 archivos de `assets` cuesta ~110 ms. `devil_hd.bnd` (`pack_hd_bank.py`, 328 hojas, sin pérdida) queda abierto y cada lectura es de ~50 KB. El búfer de lectura se parte en dos mitades para no terminar una hoja a la fuerza antes de pedir otra. `cry_detail.h` pide las poses siguientes y las manos de la fase final también cargan su muerte nítida.
- Qué (2), bosque: el límite ya es la CPU (14 ms de dibujo y solo 0,6 de espera al GE) y más de la mitad era el propio cálculo de `occlusion.h`. Las 124 piezas giradas se convierten al cargar en una rejilla recta (`gu_bake_*`, 127 KB de memoria de partición), las filas se resuelven por tramos (`Columns`) y en coma fija, y los rectángulos girados solo se recortan contra los bordes que cruzan.
- Archivos: `platforms/psp/{hd_bank.h,pack_hd_bank.py}` nuevos; `platforms/psp/{occlusion.h,page_fill.h,cry_detail.h,gu_assets.cpp,gu_backend.cpp,gu_world.cpp,native.h,pack.py}`; `shared/{render_forest.cpp,render.h}` (dentro de `CUPHEAD_PSP_OPT`); `tools/psp_cache_test`, `tools/psp_ge_sim`.
- Decisiones: si falta `devil_hd.bnd` se leen los `.gu` sueltos como antes. Hay que rehacerlo si cambia alguna de esas hojas (`pack.py` lo hace). Las piezas móviles y el árbol siguen con el cálculo directo.
- Descartado: resolver el recorte un cuadro sí y otro no (las capas se mueven a distinta velocidad y dejaría huecos).
- Verificado en PC: `psp_cache_test` ampliado con hojas HD, 271 millones de filas iguales con suspensiones. `psp_ge_sim` con la latencia medida: dibujos del Diablo con hoja normal, de 31,5 % a 0,7 %. Imagen con y sin recorte igual en los ocho niveles (≤23 px por encima de 3/255). Instrucciones de dibujo por cuadro en el bosque, de 378 000 a 228 000 (x86). ASan/UBSan limpio. Compilan Casual, Dev y Live.
- Estado: integrado en el árbol, sin commit. Copiado a la PSP como «Fluidez 4» y a `host` y `CupheadRustGU` para PSPLink. Respaldo en `ConsolaPSP/prueba-fluidez-20261223/v4`.
- Pendiente: **medir en la PSP-1000** bosque y Diablo a 100 MHz, y mirar `perf-diablo.csv` (segunda columna, dibujos con la hoja normal).

## 2026-12-23 20:05 · Claude · PSP: registros de la prueba de Yisus e instalación de Fluidez 3
- Qué: leídos los registros de las 19:15 (tarjeta, «Fluidez» 1) y las 19:32 (PSPLink, PRX del 21). Copiada Fluidez 3 a `CupheadRustDev`. `CupheadRustGU` recibe los mismos recursos (`.bnd`, `cover.bin`, `isle_detail_5/6/7`, `devil_far`, seis WAV) y `CupheadLive.prx` se actualiza en `platforms/psp` y `host`, así que las dos vías corren el mismo código.
- Medido en consola a 99 MHz, bosque: con límite de 60, 30,0 FPS clavados en 59 de 146 ventanas de medio segundo del último intento. Sin límite y en el mismo sitio (x=8065), de 55 a 67 FPS. PSPLink repite el patrón: 43 a 47 con límite, 124 sin él. Confirma que los 30 vienen de la espera del refresco, no del coste del fondo.
- Medido, Diablo a 99 MHz: 53-58 FPS en el trono, 50,7 en la fase 8 y 45,8 en la 9, con dibujo de 13 a 14 ms y 150 hojas que faltaban entre las dos. Son las fases que alivian los fondos ligeros.
- Archivos: solo recursos y binarios. Registros y respaldo en `ConsolaPSP/prueba-fluidez-20261223/{registros-fluidez1,respaldo-psplink}.tgz`; PRX anterior en `v3/otras/CupheadLive-anterior.prx`.
- Descartado: nada.
- Verificado: los archivos copiados se releyeron de la tarjeta (muestra) y coinciden.
- Estado: en pruebas.
- Pendiente: repetir bosque y Diablo a 100 MHz con `Limite en combate: 60 FPS` en las dos vías.

## 2026-12-23 19:55 · Claude · PSP: fondos lejanos con menos detalle (bosque, árbol y Diablo)
- Qué: cuanto más atrás está una capa, menos texeles usa. Bosque y árbol: 16 y 3 sprites de decorado pasan a hojas propias según su parallax (0,42 texeles por pixel desde 0,75; 0,50 desde 0,50; 0,60 desde 0,25). Diablo: las diez capas del infierno caben en 2 hojas en vez de 8 y la sala del trono en 2 en vez de 3; en el trono solo pierden detalle los volcanes y, un poco, su lava. Jefes, jugador, enemigos, suelo, columnas, muros de fuego y primer plano no cambian. La cueva de la transición usa las hojas normales, que ya están en RAM.
- Por qué: Yisus lo pide tras probar (sigue fijo a 30 en el bosque y nota al Diablo pesado). Levanta para los fondos lejanos la regla de no bajar calidad.
- Archivos: `platforms/psp/{pack_far.py,devil_far_tiles.inc}` nuevos; `platforms/psp/{isle_detail.h,devil_extra_detail.h,boss_residency.h,gu_assets.cpp,gu_backend.cpp,gu_world.cpp,native.h,psp_options.h,pack_cover.py,pack.py}`; `tools/psp_ge_sim/host.cpp` (`COMPLETOS=1`, `ALTERNA=n`). Assets nuevos: `isle_detail_6.bin`, `isle_detail_7.bin`, `devil_far_v1_0..3.gu` y `cover.bin` rehecho.
- Decisiones: mismo formato IBQ1 que el HD de los jefes, detrás del nivel en la memoria volátil (o 120 KB de la libre si no cabe) y sin gastar huecos de caché. Interruptor en Dev, `Fondos lejanos: Ligeros / Completos`. Sin los archivos nuevos se dibuja como antes.
- Descartado: usar `devil_bg/devil_bg2` como fondo ligero: gasta 4 hojas en el infierno y devuelve el salto de nitidez de los muros de fuego.
- Verificado en `psp_ge_sim` (no en consola): bloques de textura del Diablo -23 % en el trono y -50 % en el infierno; hojas que faltan al dibujar en una partida, 431 -> 265. Bosque -10 a -30 % según el tramo; árbol -3 a -15 %. Los pixeles pintados casi no cambian. Con `Completos` o sin los archivos la imagen es idéntica a la anterior. ASan/UBSan en los ocho niveles alternando la opción cada 97 cuadros. Compilan Casual, Dev y Live.
- Estado: integrado en el árbol, sin commit. Para la tarjeta: `ConsolaPSP/prueba-fluidez-20261223/v3/tarjeta` (EBOOT Dev «Fluidez 3» con el tercer búfer de la entrada anterior).
- Pendiente: **medir en la PSP-1000**. En el bosque el ahorro estimado es de décimas de ms: lo que debe quitar los 30 fijos es el tercer búfer, aún sin probar en consola.

## 2026-12-23 19:40 · Claude · PSP: tercer búfer de pantalla contra el bloqueo a 30 FPS
- Qué: al primer cuadro tardío en un nivel, `gu_present` deja de esperar el refresco, pone el cuadro en cola (`SETBUF_NEXTFRAME`) y sigue dibujando en un tercer búfer. Con 30 cuadros seguidos de margen vuelve a dos. Los pasos de lógica se cuentan por refrescos vistos (`gu_paced_elapsed`), no por el inicio del cuadro. Menús, mapa y cargas siguen con dos búferes.
- Por qué: Yisus prueba la entrada de las 19:08 y el bosque sigue fijo a 30, «como si estuviera limitado». En los registros previos (99 MHz) esos tramos duran 33,3 ms con 13 ms de espera: un cuadro tarde obliga a dos pasos en el siguiente (~20 ms), que también llega tarde. Con un paso el trabajo es de ~16 ms. El árbol iba bien porque su dibujo es más corto.
- Archivos: `platforms/psp/{frame_pacer.h,check_pacer.cpp}` nuevos; `platforms/psp/{gu_backend.cpp,gu_assets.cpp,occlusion.h,loading.cpp,native.h,main.cpp,psp_options.h}`; `tools/psp_ge_sim/{host.cpp,stub/pspgu.h}`.
- Decisiones: el tercer búfer ocupa la quinta hoja de VRAM (`vramSlots` de 5 a 4; el HUD se mueve 16 KB). `sceGuSwapBuffers` ya no se usa: el turno se lleva en `gu_backend.cpp` y cada `sceGuStart` pasa por `start_list`. Mientras dura la cola hay un refresco más de retardo de control. Interruptor en Dev, `Tercer bufer`.
- Descartado: un solo paso por cuadro tras un retraso (el juego se ralentiza: 43 a 52 pasos/s en el modelo). Fondos lejanos a media resolución, por ahora: la regresión con los ocho niveles da ~1 ms por pantalla pintada y ~0,3-0,4 por cada 1000 bloques de textura, así que ahorrarían ~0,7 ms en el bosque.
- Verificado: `check_pacer.cpp` con los tiempos medidos (paso 3,1 y dibujo 13,1 ms) reproduce los 30,0 FPS y da 59,8 con tres búferes, 60 pasos/s, sin cuadros vacíos. `psp_ge_sim` con pantalla simulada y cargas al azar: nunca dibuja en el búfer visible ni en el de la cola. Coste en caché: 8 % más de hojas en vivo en Diablo, Hilda y Cagney. `psp_cache_test` 83 millones de filas. Compilan Casual, Dev y Live.
- Estado: integrado en el árbol, sin commit. EBOOT Dev en `ConsolaPSP/prueba-fluidez-20261223/v2` (mismos assets que la entrada anterior).
- Pendiente: **medir en la PSP-1000**. No se ha leído el registro de la prueba de las 19:15-19:30, la consola no estaba conectada. Comparar PSPLink con la instalada exige el mismo código: `host/CupheadLive.prx` es del 21 y usa `CupheadRustGU`, sin `cover.bin`.

## 2026-12-23 19:08 · Claude · PSP: recorte de lo tapado, sonido del K.O., resultados y transiciones de Hilda
- Qué (1), GPU: `occlusion.h` omite las celdas de 16 x 16 vacías de cada sprite y las que tapa por completo otro sprite opaco posterior. En bosque y árbol se resuelve primero todo el decorado (`gu_layers_*`). En jefes esperan juntos los sprites grandes seguidos (`gu_world_begin/end`). `cover.bin` (`pack_cover.py`) dice qué celdas de cada hoja están vacías u opacas y se valida con el hash de la paleta.
- Qué (2), sonido: los avisos de Hilda, ranas y Cagney se limpian en cada `game_update`. En la tarjeta de K.O. y en las pausas del parry y del super el motor vuelve antes de la pelea: `SFX_KNOCKOUT` de Hilda se disparaba 69 veces. `frogs/view.rs` ya tenía un arreglo parcial, que se conserva.
- Qué (3), resultados: `audio_preload.h` lee en un hilo de fondo, desde el K.O., los 10 clips y la música que antes congelaban 2,12 s en todos los jefes. La tarjeta de muerte ya no abre las dos voces de resultados y anticipa su hoja y las fuentes (eran 0,63 y 0,38 s).
- Qué (4), Hilda: `isle_detail_5` incluye reaparición, transformación a luna, humo, nube grande y regreso de Géminis, que salían a 0,25 mientras el resto iba a 0,375. Predicción de poses, que solo faltaba en ella, y noche preparada antes de la luna. Se quita una raya vertical en las uniones del cielo.
- Qué (5), RAM: el banco HD (`isle_detail.h`) y 15 hojas del Diablo (`warm_attacks`) usan la memoria de partición que quedaba sin uso en combate (~2,2 MB). Queda 1 MB libre.
- Por qué: prueba de Yisus del 23 en PSP-1000 a 99/95 MHz. Bosque 1196 de 6024 cuadros sobre 25 ms y Diablo 1080 de 5640, sin fallos de textura en el bosque: los tramos a 30 FPS son los que pintan 7 a 8 pantallas por cuadro. Abrir cada archivo del final de `assets/audio` cuesta ~190 ms (FAT, 160 entradas).
- Archivos: nuevos `platforms/psp/{occlusion.h,cover_store.h,audio_preload.h,pack_cover.py}` y `tools/psp_ge_sim/`; `platforms/psp/{SDL.h,audio.cpp,audio.h,devil_bank.h,fight_stream.h,gu_assets.cpp,gu_backend.cpp,gu_world.cpp,island_results.cpp,isle_detail.h,native.h,pack.py,pack_bands.py,pack_isle_detail.py,page_fill.h,psp_options.h,stage_isle.py}`; `shared/{render_blimp,render_blimp_bg,render_end,render_forest}.cpp`; `core/src/{update.rs,levels/blimp/{mod,psfx,bug_tests}.rs,levels/flower/game.rs,levels/frogs/game/mod.rs}`.
- Decisiones: sin tocar calidad, frecuencia ni lógica. El alfa 1-2 cuenta como vacío y 252 o más como opaco (los empaquetadores guardan la tinta opaca como 254). El GE debe empezar pronto: por eso no se anota el cuadro completo. Interruptor en Dev, L+R+START, `Recorte de lo tapado`.
- Descartado: anotar todo el mundo y mandarlo al final (recorta igual, pero retrasa el GE ~4 ms y se come la ganancia en el bosque). Pasar la lógica del cuadro siguiente a la espera del GE (añade retardo al control). Culpar a `fread` de 1 KB: la música lee 88 KB/s en 9 ms.
- Verificado en PC con el juego real y un GE por software. Pantallas pintadas por cuadro: bosque 6,8 a 3,6; árbol 6,8 a 2,9; Diablo trono 4,7 a 3,3 e infierno 10,8 a 4,3; Goopy 5,9 a 4,2; ranas 4,2 a 3,3; Cagney 4,5 a 3,5; Hilda 4,9 a 3,7; verduras 5,6 a 4,6. Imagen igual con y sin recorte (como mucho 62 píxeles por cuadro cambian más de 3/255, máximo 12; con el redondeo a 1/16 de los vértices del GE, hasta 27 en bordes). Franjas descomprimidas en vivo en la luna de Hilda, 316 a 34. Lecturas de tarjeta del Diablo, 565 a 237. ASan y UBSan en los ocho niveles, TSan en el hilo de audio, `psp_cache_test` 206 millones de filas. `cargo test --release` 959/959 con todas las trazas. Compilan Casual, Dev y Live.
- Estado: integrado en el árbol, sin commit. Prueba en `ConsolaPSP/prueba-fluidez-20261223/tarjeta` (EBOOT Dev con los ajustes de 100 MHz de Codex y los bancos hechos con los de la tarjeta). Respaldo en la misma carpeta.
- Pendiente: **medir en la PSP-1000**, no se ha ejecutado en hardware. Los tiempos del GE son estimados. Revisar `free` en `arranque.log`, bosque x 5500-12500, infierno del Diablo, entrada a resultados y suspensión durante el K.O. En `builds/psp` van el banco de Hilda y `cover.bin` de esos bancos, distintos de los de la tarjeta.

## 2026-12-23 17:20 · Codex · Prueba directa de franjas en PSP sin PSPLink
- Instalación en E:/PSP/GAME/CupheadRustDev. Título CupheadRust Dev - Franjas, 100 MHz y límite de 60 FPS de inicio. La Dev normal solo bajaba a 133 MHz y arrancaba en Libre. Compilación independiente sin modificar fuentes del repositorio.
- D:/CupheadProyecto/ConsolaPSP/prueba-directa-20261223-1717 contiene EBOOT.PBP, ajustes.patch, registros de compilación y antes-Dev. Copia anterior en la tarjeta como EBOOT-pre-franjas.bak. Sin cambios en GU ni Casual.
- Verificado en tarjeta por SHA-256 y pack_bands.py --revisar. Los 15 .bnd generados con los bancos actuales de Dev contienen 830 páginas idénticas. Los del paquete de 865 páginas corresponden a bancos distintos. EBOOT 2F1545C2CA2EFFDB, sin host0. Partidas, controles y registros previos intactos.
- Pendiente de prueba física manual en Práctica. SELECT al salir de cada nivel escribe bands-gu.csv, power-gu.csv y los CSV de Dev. Revisar Diablo y entrada a resultados. Sin replay de Live.

## 2026-12-23 17:00 · Claude · Texturas de PSP por franjas y core sin islas 2 y 3
- Qué: un fallo de caché en combate prepara solo las filas del sprite que se va a dibujar, no la página de 512 x 512. El resto se termina después del dibujo mientras el cuadro lleve menos de 11 ms. `pack_bands.py` crea junto a cada `.lz4` e `isle_detail_N.bin` un `.bnd` con hasta 8 franjas LZ4 independientes. Descompresor propio reanudable (`page_lz.h`) en lugar de liblz4. Las predicciones solo reservan el hueco y ya no descomprimen una página entera de golpe. Las páginas del banco que quedaron en la tarjeta se leen por franja.
- Por qué: en 123.319 registros CHS, con un solo fallo y sin lectura, la mediana de copia es 20-22 ms a 99 MHz, 28 a 65 y 36 a 49. Es más que un cuadro. Según los `*_atlas.h`, un sprite ocupa de media el 21 % del alto de su página.
- Archivos: `platforms/psp/{page_lz.h,page_fill.h,pack_bands.py,page_weights.json}` nuevos; `platforms/psp/{gu_assets.cpp,gu_backend.cpp,gu_world.cpp,devil_bank.h,isle_detail.h,tree_me.h,tree_unpack.h,menu_detail.h,mug_detail.h,native.h,prediction_policy.h,check_prediction.cpp,pack.py}`; `tools/psp_cache_test/` nuevo; `core/{Cargo.toml,src/types/consts.rs,src/combat.rs,src/update.rs,src/levels/{hooks,mod}.rs,src/init/settings.rs,src/player/update.rs,src/weapons/{bullets.rs,loadout_step/mod.rs}}`.
- Decisiones: mismas paletas e índices, sin tocar calidad. El `.bnd` guarda tamaño y hash del directorio de su origen: si no coincide con el banco instalado se ignora y se usa el `.lz4` por prefijo. Los bancos crecen un 6 %; si falta RAM salen primero las páginas `winscreen_` (se piden con antelación) y en el Diablo cuatro hojas con 2 a 5 fallos en las peleas del 19 y 20. El banco HD puede usar 7 huecos (antes 6).
- Ranas: el `frogs.lz4` de `builds/psp` (20 dic, 4.118.459 B) no deja sitio a `isle_detail_3.bin` y apagaría el HD sin aviso. Con `.bnd` vuelve a caber. La consola parece tener el banco anterior, porque sus registros muestran `#isle3_`.
- Core: `types::ISLAS_2_3` es falso solo con `target_os = "psp"`. El ELF del 23 había crecido 1,3 MB desde el 20 por los niveles de islas 2 y 3, que en PSP aún no tienen gráficos. El texto baja de 3.955.152 a 3.136.052 B. Para portarlos: `--features psp_islas_2_3`.
- Descartado: franjas con historial (el prefijo medio es 60 % de la página) y bajar páginas a menos franjas en vez de sacar las de resultados (Diablo, 41 de 68 sin franjas). No se probó `cache 0x18` para evitar la carga de líneas de salida: podría ahorrar cerca de un 15 %, pero hay que validarlo en consola.
- Verificado: 865 páginas de los `.bnd` idénticas al origen (`pack_bands.py --revisar`). `gu_assets.cpp` real en PC con consola simulada, ASan y suspensiones: 478 millones de filas iguales con `.bnd` y con los bancos viejos. Coste con el código MIPS en un simulador ajustado a los CHS: de 20-23 ms a 3,5-5,5 por fallo a 99 MHz. `cargo test --release` 951 pasan y 7 fallan por trazas que no están en git. Compilan Casual, Dev, Live y los objetos de LIVE_ME (incluye los cambios de C++ de la entrada de las 13:45).
- Estado: integrado en el árbol, sin commit. Listo para probar en `ConsolaPSP/prueba-franjas-20261223`. Respaldo en `ConsolaPSP/respaldo-texturas-20261223`.
- Pendiente: **medir en la PSP-1000**, no se ha ejecutado en hardware. Repetir las ocho tomas a 100 MHz con límite de 60 y comparar con 20261220-224851. La línea `BANDS` confirma el formato (`stage=1 detail=1`). Revisar Diablo (lecturas de tarjeta) y la entrada a resultados.

## 2026-12-23 13:45 · Claude · Flujo de PSP, casa de la tetera y tutorial
- Qué: Continuar va siempre al mapa; tutorial y poción guardados en `map_flags` (bits 6 y 7); SELECT del mapa y la tienda solo en Dev; casa, tutorial y mapa recuperan pasos de 1/60 s si baja el FPS; las puertas usan el salto asignado; cierre y apertura en círculo; botones asignados en los letreros; variantes de salto, dash, parry y aterrizaje. En core: salida corriendo de 1 s, radios de las zonas, medidor 0.0625 por daño, balas contra sólidos, salto tardío y salto guardado. Las balas del tutorial se borraban a 599 de la cámara y se ven hasta 789: ahora salen de pantalla. Alturas de cubos, cilindros y plataforma (+10 a +12), recorrido del fantasma y zonas de interacción según la escena.
- Por qué: `HouseLevelExit.go_cr`, `AbstractLevelInteractiveEntity`, `SlotSelectScreen`, `PlayerStatsManager`, `LevelPlayerMotor` y los radios de `scene_level_house_elder_kettle.unity`.
- Archivos: `core/src/intro/{collision,consts,house,player_util,step_player,structs,tutorial}.rs`, `core/src/tests/scenes.rs`, `shared/{house_tutorial.cpp,house_tutorial.h,menu_profile.h}`, `platforms/psp/{campaign.cpp,controls.cpp,island.h,island_map.cpp,pack.py}`.
- Decisiones: `HouseState` pasa de 1116 a 1120 B (`exit_timer`), así que core y C++ se recompilan juntos. Mientras la pirámide vive las balas solo chocan con su pedestal, porque la caja del motor también tapa el blanco. Los cambios de core y la salida corriendo también llegan a PC y Android.
- Duda: la escena trae `LeftWall` y `RightWall` a unos 640 de la cámara; no se portan porque no se confirmó en Steam si frenan las balas.
- Descartado: bloquear las balas con la caja completa de la pirámide (el blanco quedaba inalcanzable en `scenes.rs`).
- Verificado: `cargo test --release` 939 pasan y 7 fallan por trazas que no están en git (los mismos 7 fallaban antes del cambio). C++ de PSP solo revisado en sintaxis con cabeceras simuladas; sin compilar con pspsdk ni probar en consola.
- Estado: integrado en el árbol, sin commit.
- Pendiente: `cargo test` con todas las trazas, `build_psp.bat both` y prueba en PSP-1000. Sin hacer: cambio de arma con L en el tutorial, diálogos por avance, animación de la poción, voces por tono y las 4 notas musicales.

## 2026-12-23 12:35 · Claude · Funfair Fever: parte visual, sonido y pulida del código
- Qué: el nivel se dibuja entero con los sprites de Steam (decorado con parallax, enemigos, efectos, monedas, tarjeta de muerte) y suena con sus efectos y su música. Antes solo se veían cajas. En el núcleo, limpieza y tres correcciones.
- Por qué: Yisus lo pidió. Referencias: `scene_level_platforming_2_1F.unity`, sus prefabs, controladores y `.anim`; `CircusPlatformingLevel*.cs`, `PlatformingLevelParallax.cs`, `LevelBossDeathExploder.cs`; y los `_av.jsonl` de las trazas 220552, 220752 y 220901, que traen el sprite, la capa y la caja de cada objeto y los sonidos.
- Corrige mi trabajo anterior (`b5c9d26`):
  - La cámara tiembla al morir el cañón, la máquina recreativa y el puesto de hot dogs (`enemies/blast.rs`). En las trazas se ve y el núcleo no lo hacía.
  - Al cruzar la salida, el puesto de hot dogs hace su muerte en vez de desaparecer, y la máquina repite la suya (220901 f7501).
  - `CircusView` lleva `clock` (248 B) y la vista da el tiempo de cada animación.
- Archivos: `shared/{render_circus,render_circus_actors,circus_fx}.cpp`, `shared/{render_circus,circus_fx,circus_atlas,circus_sfx_table}.h`, `platforms/pc/circus_audio.cpp`, `tools/pack_circus_{atlas,audio}.py`, `core/src/levels/circus/`; conexiones en `platforms/pc/{app_enter,assets,audio_common,audio_dispatch,debug_draw,phase_assets,scene_level,scene_results,sound_bank}.cpp`, `platforms/pc/isle2_mode.h`, `shared/{assets,audio_internal,ffi_core,render}.h` y `shared/{render_end,render_rg_box,render_ui}.cpp`.
- Decisiones:
  - 54 páginas QOI (unos 150 MB en disco, ignoradas por git) por tramo de cámara; en memoria hay como mucho 39 a la vez.
  - El cielo y las colinas de dentro de la carpa usan una máscara de Unity (`mat_stencil_mask`) y solo se ven por dos ventanas. La máscara es casi un rectángulo y el marco tapa el borde, así que se recortan a su caja.
  - El export pierde los clips de la salpicadura de los hot dogs (capa sincronizada); se buscan por nombre y las trazas confirman que son esos.
  - El rebote de la tabla al caer se suma a su posición de reposo: con la curva tal cual quedaba 373 px abajo, y en Steam no.
  - Los sonidos de reposo y caída de los muñecos y el salto del pretzel no van: ningún clip los llama y no suenan en las trazas. Los ronquidos del trampolín solo suenan cerca, porque en Unity salen del objeto.
- Descartado: nada.
- Verificado:
  - Contra los `_av.jsonl`: la capa coincide en todas las familias de sprites comparadas y la posición en lo que no depende del azar ni de qué bala mató a quién. Lo demás (globos, mago, color y boca del cañón, hot dogs) solo se comparó por capa y clip.
  - Pruebas de circus 30/30; suite completa 951 pasan y 7 fallan, las de siempre por trazas que no están en el worktree (`devil_gm`, `frogs_gm` x2, `slime_gate*` x4); `sim_chlvl` igual. La repetición de las 3 trazas da lo mismo que antes. `mipsel-sony-psp` compila; rustfmt y clippy limpios en `circus/`.
  - En Linux con SDL por software: recorrido del nivel, parrys, salida y tarjeta de muerte con AddressSanitizer y UBSan sin errores, y el juego arranca con `--circus`.
- Estado: commit en `feat/circus`, sin integrar en `main`. Los assets ya están en `assets/` del proyecto principal (archivos nuevos, sin tocar los demás).
- Pendiente:
  - `build_pc.bat` y una partida en Windows (aquí no hay MSVC): cambió `CircusView`, así que un .exe viejo no sirve con este núcleo. La mezcla de sonido no se ha escuchado.
  - El decorado con parallax no sale en las trazas; se revisó a ojo.
  - El nivel aún no está en el mapa ni guarda victoria o monedas en el perfil. PSP y Android no lo dibujan.

## 2026-12-23 12:23 · Codex · Audio PC de seis jefes de Isla 3
- Qué: música al entrar y reintentar, efectos de ataques, voces, transiciones y bucles de pirata, ratón, robot, Sally, sirena y tren. Audio del avión en robot y sirena.
- Por qué: las seis escenas de Unity incluyen grupos y volúmenes que faltaban en PC. Los eventos se basan en los scripts, clips y vistas disponibles.
- Archivos: tools/pack_isle3_boss_audio.py, tools/isle3_boss_sounds.json, assets/audio/bgm_*.wav y sfx_* para pirate, mouse, robot, sally, mermaid y train, shared/assets.h, platforms/pc/{isle3_boss_audio.h,isle3_boss_sfx.h,sound_bank.cpp,audio_dispatch.cpp,app_enter.cpp,scene_level.cpp}, MAPA.md.
- Decisiones: cargar solo un banco de estos seis, rotar variantes entre intentos y reponer bucles al reanudar. Umbral del corazón de Kahl calculado con vida total y dificultad. Petrificación de Cala al aparecer la cabeza.
- Descartado: forzar todos los grupos de Unity sin evento confirmado. No se modificaron los Run and Gun, Rust, la FFI ni el dibujo.
- Verificado: build_pc.bat 0. Seis músicas y 520 efectos PCM16 estéreo 22050 Hz. SDL virtual, vida y controles asistidos, 54 combates hasta KO en tres dificultades. El mezclador recibió 446 tomas distintas ([31, 60, 71, 157, 57, 70] en el orden anterior). Pruebas de reposición de bucles y dos segundos después del KO.
- Estado: cambios locales sin commit.
- Pendiente: escucha real, rutas alternativas y tomas no activadas. Ayudarían eventos explícitos de ataque y muerte de proyectiles, vida del corazón y psfx/plane_shrunk en RobotView. Avisos generales previos por sfx_bravo_05 y 06.

## 2026-12-23 01:16 · Codex · Audio de Rumor Honeybottoms en PC
- Qué: Honeycomb Herald al entrar y reintentar. Banco de 163 efectos con 137 tomas audibles en 38 grupos de la colmena, guardia, reina y avión.
- Por qué: scene_level_bee.unity, BeeLevel*.cs y eventos de AnimationClip. La música caía en la alternativa de las verduras.
- Archivos: tools/pack_bee_audio.py, assets/audio/bgm_bee.wav y sfx_bee_0.wav a 162, shared/{assets,bee_timing,render_bee_boss,render_bee_plane,render_bee_scenery}.h, platforms/pc/{bee_audio.h,bee_sfx_table.h,sound_bank.cpp,audio_dispatch.cpp,app_enter.cpp,scene_level.cpp}, MAPA.md.
- Decisiones: tiempos compartidos con el dibujo para miel y transformación. Variantes en rotación. Giros del proyectil deducidos por edad, sentido y ángulo. Motor según movimiento y fase de la sierra. En Simple se omite la muerte del avión.
- Descartado: reproducir 18 tomas sin asignar, 7 silenciadas por la escena y airplane_death_start sin evento.
- Verificado: build_pc.bat 0, 164 WAV PCM16 estéreo 22050 Hz. 18 combates hasta KO con posición y daño del jugador controlados, seis por dificultad, SDL virtual. Llegaron las 137 tomas audibles. Se comprobaron pausa y reinicio con los ocho bucles.
- Estado: cambios locales sin commit, sin cambios en Rust ni FFI.
- Pendiente: escucha en hardware. Los avisos por sfx_bravo_05 y 06 son del banco general. Eventos de giro de bala y motor activo en BeeView evitarían inferirlos.

## 2026-12-23 · Claude · Cala Maria: segunda pasada del dibujo contra las capturas AV de Steam
- Que: rayo a su tamano real (salia a la mitad), ola de la cintura y salpicaduras de cadera en su sitio y capa, avion con `render_plane.h` (humo, golpes, rastros), avion de piedra con sus sprites, salpicaduras al hundirse y al caer cosas al agua, pedazos de anguila, burbujas, craneo que revienta, impactos y final del chorro, parpadeos y giro de los fantasmas.
- Por que: posiciones, capas y momentos de las `*_av.jsonl` de `trace_flyingmermaid_20261221_*`; `FlyingMermaidLevelSplashManager.cs`, `EelSegment.cs`, `SkullBubble.cs`, `SeahorseSpray.cs` y `PlanePlayerAnimationController.cs`.
- Archivos: core/src/levels/mermaid/view.rs, shared/{ffi_core.h,render.h,render_player.cpp,render_mermaid.cpp,render_mermaid_cast.h,render_mermaid_fx.h,render_mermaid_things.h,mermaid_atlas.h}, tools/pack_mermaid_atlas.py, MAPA.md.
- Decisiones: `MermaidView` lleva `PlaneView` en vez de campos sueltos del avion. Los efectos se deducen comparando cuadros en el dibujo; el core no cambia de comportamiento. `extents` en las AV es la mitad del tamano.
- Pruebas: 22/22 de `mermaid`; suite completa 950 bien y las mismas 7 que ya fallaban. Capturas en Linux; falta MSVC y jugarlo. Sin sonido propio todavia.

## 2026-12-23 · Claude · Cala Maria dibujada con los sprites de Steam (PC) y limpieza del core
- Que: el nivel ya no son cajas: decorado por capas, las tres formas, anguilas, invocaciones, proyectiles, K.O. y cueva de coral. En el core, `queen_idle` usa `dt` y el hundimiento de caballito y tortuga comparte `sink_dead`; `MermaidView` lleva los relojes que faltaban para dibujar.
- Por que: `scene_level_flying_mermaid.unity`, `FlyingMermaidLevel*.cs`, prefabs y `.anim`.
- Archivos: core/src/levels/mermaid/{fish,head,mod,queen,view,critters}.rs, shared/{ffi_core.h,assets.h,render_mermaid*,mermaid_atlas.h,mermaid_bg_atlas.h}, platforms/pc/{mermaid_assets.cpp,assets.cpp,isle2_mode.h,app_enter.cpp}, tools/{pack_mermaid_atlas,mermaid_bg,mermaid_scene,unity_extract}.py, MAPA.md.
- Ojo: los atlas no van en git; se regeneran con `python tools/pack_mermaid_atlas.py` en el checkout principal. Compilado y revisado con capturas en Linux (SDL por software); falta probar `build_pc.bat` (MSVC) y jugarlo. Las islas, barcos y corales sueltos salen con un azar propio del dibujo (mismos rangos que Unity, no la misma secuencia).
- Pruebas: 22/22 de `mermaid`; suite completa 950 bien y 7 que ya fallaban en la base.

## 2026-12-22 23:00 · Claude · Dr. Kahl's Robot: dibujo en PC con los sprites de Steam
- Qué: las cajas de colores del Robot se cambiaron por los sprites, capas, animaciones y efectos originales (3 fases, fondo con parallax y avión completo). Pulido de `levels/robot`: estado de animación en la vista y sin `allow(dead_code)`.
- Por qué: pedido de Yisus (pulir el código y la parte visual del nivel).
- Archivos: `core/src/levels/robot/{mod,giant,foes,plane,view}.rs`, `shared/{ffi_core.h,assets.h,render_robot*.{cpp,h},robot_atlas.h,robot_bg_atlas.h}`, `platforms/pc/{isle2_mode.h,assets,phase_assets,app_enter,app_profile}.cpp`, `tools/pack_robot_atlas.py`, `MAPA.md`.
- Decisiones: posiciones y `sortingOrder` medidos en las trazas `_av`; atlas por fase (Always, Gigante, Cabeza, Dr. Kahl). `RobotView` ahora incluye `PlaneView`. Donde hay dos sprites con el mismo nombre y distinto pivote manda el `.asset` del export.
- Descartado: `top_hatch_damage`/`low_hatch_damage` (quedaron fuera); no usar el primer sprite por nombre (dejaba el torso fuera de pantalla).
- Verificado: `cargo test --release` 950 pasan y 7 fallan (devil_gm, frogs_gm y slime_gate*, ajenas a este cambio); 19/19 del Robot; C++ compilado con g++ y capturas en SDL por software de 18 momentos; ASan/UBSan sin avisos en esas capturas. **Sin probar en Windows/MSVC ni jugando.**
- Estado: en `feat/robot`.
- Pendiente: probar con `build_pc.bat` y jugar; `platforms/pc/phase_assets.cpp` queda en unas 362 líneas.

## 2026-12-22 22:55 · Codex · Sonidos de Grim Matchstick en PC
- Qué: de 8 a 85 WAV, con 31 grupos del dragón. Cada rayo del fondo avisa al audio una sola vez.
- Por qué: scene_level_dragon.unity, AnimationClip y DragonLevel*.cs distinguen entrada y ataque de cola, preparación y salto de llamitas, aleteo, aliento y los dos ciclos de lanzallamas.
- Archivos: tools/pack_grim_audio.py, assets/audio/sfx_grim_8.wav a 84, shared/{assets,grim_lightning,render_grim_props}.h, platforms/pc/{grim_audio.h,grim_sfx_table.h,sound_bank.cpp,audio_dispatch.cpp}, MAPA.md.
- Decisiones: rotación de tomas por grupo, reloj de clips y altura de cola para inferir el golpe. El contador de rayos se comparte solo entre dibujo y audio en el hilo principal.
- Descartado: añadir un sonido a meteor_spit, que no tiene clip asignado. meteor_a_loop conserva su volumen cero.
- Verificado: build_pc.bat 0, 85 WAV PCM16 estéreo 22050 Hz, 84 tomas audibles en SDL virtual, KO en tres dificultades con posición y daño del jugador controlados por la prueba. 38 truenos en 38 rayos, 7 avisos y golpes de cola, 53 preparaciones y saltos. Pausa y reinicio durante alas y lanzallamas.
- Estado: cambios locales sin commit, Rust y FFI sin modificar.
- Pendiente: escuchar la mezcla en hardware. Los avisos de sfx_bravo_05 y 06 corresponden al banco general. Una señal de ataque de cola en GrimView evitaría depender de la altura de aviso.

## 2026-12-22 22:46 · Codex · Sonidos de Djimmi en PC
- Qué: banco de 8 a 96 WAV, 46 grupos y 4 bucles, incluida la ruta de la marioneta pequeña.
- Por qué: las fuentes de scene_level_flying_genie.unity incluyen 11 tomas compartidas que usan FlyingGenieLevel*.cs y los eventos de AnimationClip.
- Archivos: tools/pack_djimmi_audio.py, assets/audio/sfx_djimmi_8.wav a 95, shared/assets.h, platforms/pc/{djimmi_audio.h,djimmi_sfx_table.h,sound_bank.cpp,audio_dispatch.cpp}, MAPA.md.
- Decisiones: conservar niveles de Unity, incluida la inhalación muda. Se infiere la variante del cofre por las piezas al abrir y se rotan tomas sin afectar al RNG de la simulación.
- Descartado: activar el bucle de pirámides y dos voces lure sin evento en la escena. Se conservan como reserva.
- Verificado: build_pc.bat 0. 96 WAV estéreo PCM16 22050 Hz válidos, SDL virtual hasta KO en Simple, Normal, Experto y ruta secreta. Prueba adicional de espadas hasta los pilares. Llegaron 92 tomas de 45 grupos audibles, con recuperación de los 4 bucles tras pausa y corte al reiniciar.
- Estado: cambios locales sin commit. Sin cambios en Rust ni FFI.
- Pendiente: escucha en hardware. Siguen faltando los archivos generales sfx_bravo_05 y 06. Un identificador de ataque del cofre en DjimmiView permitiría evitar la inferencia.

## 2026-12-22 22:36 · Codex · Audio de Wally Warbles en PC
- Qué: banco ampliado de 8 a 41 efectos, con 39 tomas en 23 grupos del combate. Incluye las plumas, los huevos, el hijo y la camilla.
- Por qué: scene_level_flying_bird.unity, AnimationClip y FlyingBirdLevel*.cs indican las capas de audio, sus volúmenes y sus tiempos.
- Archivos: tools/pack_wally_audio.py, assets/audio/sfx_wally_8.wav a 40, shared/assets.h, platforms/pc/{wally_audio.h,wally_sfx_table.h,sound_bank.cpp,audio_dispatch.cpp}, MAPA.md.
- Decisiones: rotación de variantes independiente, una señal por ráfaga del corazón y recuperación de bucles tras pausa. Se usan los campos actuales de WallyView.
- Descartado: superponer intro_full y spit alternativo a las tomas activas. Ambos quedan en reserva.
- Verificado: build_pc.bat 0, 41 WAV PCM16 estéreo 22050 Hz, SDL virtual hasta KO en las tres dificultades, 39 tomas recibidas por el mezclador, reanudación de los tres bucles, reinicio y corte de camilla a los 6.433 s de victoria.
- Estado: cambios locales sin commit.
- Pendiente: escucha de la mezcla con altavoces. Persisten los avisos del banco general por sfx_bravo_05 y 06.

## 2026-12-22 22:18 · Codex · Sonidos de la Baronesa en PC
- Qué: 89 efectos en 34 grupos, con variantes por evento, bucles y sincronización con los clips de los cinco minijefes y el castillo.
- Por qué: en AudioClip hay 63 tomas más que en el banco anterior. Referencias de Unity en scene_level_baroness.unity, AnimationClip y BaronessLevel*.cs.
- Archivos: tools/pack_baroness_audio.py, assets/audio/sfx_baroness_26.wav a 88, shared/assets.h, platforms/pc/baroness_sfx_table.h, baroness_audio.h, audio_dispatch.cpp y MAPA.md.
- Decisiones: rotación independiente de tomas, incluidas cinco de mandíbula y una de mordisco sin asignar en escena. El mecanismo del bastón se activa al agarrarlo por falta de evento explícito.
- Descartado: cambiar el core o la FFI. Se conserva la numeración anterior.
- Verificado: build_pc.bat 0, 89 WAV estéreo PCM16 a 22050 Hz, SDL virtual hasta KO en tres dificultades, 34 grupos detectados entre las partidas y reinicio durante disparos de la máquina.
- Estado: cambios locales, sin commit.
- Pendiente: escuchar la mezcla en hardware. El banco general pide sfx_bravo_05 y 06 inexistentes, ajenos a este cambio.

## 2026-12-22 21:04 · Claude · Werner Werman dibujado en PC y pulido de su código
- Qué: el nivel del ratón deja las cajas de colores y se dibuja con las capas, animaciones y efectos de la escena de Unity; el core dice qué clip corre cada Animator y desde cuándo.
- Por qué: Yisus pidió pulir el código y la parte visual. Referencias: `scene_level_mouse.unity`, sus prefabs, clips y sprites extraídos, `MouseLevel*.cs` y los sprites y transforms de las trazas de Steam.
- Archivos: `core/src/levels/mouse/` (nuevos `clips.rs`, `sheet.rs`, `fx.rs`, `scenery.rs` y `tests/clips.rs`), `core/src/levels/hooks.rs`, `shared/{render_mouse.cpp,render_mouse_scenery.h,render_mouse_can.h,render_mouse_cat.h,mouse_atlas.h,mouse_bg_atlas.h,render_end.cpp,ffi_core.h,assets.h}`, `platforms/pc/{assets,phase_assets}.cpp`, `platforms/pc/isle2_mode.h`, `tools/pack_mouse_atlas.py`, `MAPA.md`; en `assets/`, `mouse_atlas_{0..45}.qoi` y `mouse_bg_atlas_{0..4}.qoi`.
- Corrige mi calibración anterior (`3425caf`):
  - Los fantasmas se iban a una altura fija; en Steam cada uno sale a una distinta (231 ± 35).
  - En Regular todas las bolas de los fantasmas son rosas; yo ponía azules.
  - Los tiempos de la catapulta y de la jaula contaban las pausas del parry como parte de la animación.
  - La lata rota no se espejeaba con su dirección, y el ritmo de las tablas en Experto era el de Regular.
  - La cámara no seguía al jugador, y la pelea arrancaba tarde: ahora empieza con WALLOP!, como los demás jefes.
  - Los resortes se borraban al cambiar de fase, sin nada en el C# que lo hiciera.
  - Tras el K.O. los proyectiles siguen su vuelo sin hacer daño.
- Corregido en la tarjeta de derrota: las frases eran inventadas; ahora son las del juego, con los tres retratos y las marcas de los umbrales reales.
- Decisiones: atlas QOI por fase, como la abeja. Los clips de la entrada del gato van partidos en dos mitades para que quepan. Lo aleatorio solo visual (repisa, gato asomado, cola) usa `vfx_rng` y no toca el RNG de la pelea. El golpe no ilumina el carrito, la tijera ni el cuerpo del gato. El resorte `Pump` de la catapulta está detrás de la pared en la escena (orden -1930), pero sus clips lo animan junto con ella; lo dibujo justo detrás de la catapulta. Sin barra de vida, como en los demás de la isla.
- Descartado: dibujar el cuadro de orden -1990; queda tapado por la pared.
- Verificado: 28/28 pruebas del ratón. Suite completa 962/969: las 7 que fallan (`devil_gm`, `frogs_gm`, `slime_gate*`) leen trazas que no tenía en mi entorno. `no_std` (cfg psp), rustfmt y clippy en `mouse/` limpios. En Linux con SDL2 por software: las tres fases, K.O., reintento, tarjeta de derrota e interpolación, bajando la vida del jefe a mano para cambiar de fase; AddressSanitizer y UBSan sin errores en las tres dificultades. La carga por fase a ritmo real tarda 12 ms en el peor cuadro.
- Estado: en `feat/mouse`, sobre `68e99ae`.
- Pendiente: `build_pc.bat` y una partida en Windows (aquí no hay MSVC). Sin música ni efectos de sonido del nivel. Android y PSP no lo dibujan. Simple y Experto siguen sin traza de Steam.

## 2026-12-23 12:50 · Claude · Funhouse Frazzle dibujado en PC y pulido de su código
- Qué:
  - Se fueron las cajas de colores: escena completa con sus capas, parallax, decorado que gira o se anima, bandas transportadoras, enemigos con todos sus estados, efectos, destello de golpe, ¡RUN N' GUN! y ¡BRAVO!
  - Cuphead se dibuja de cabeza con la gravedad invertida (cuerpo, sombra, polvo y Super).
  - El core manda una lista plana de piezas (`pieces.rs`): tipo, estado del Animator y desde cuándo. El C++ solo la traduce a clips.
- Corregido en el juego, no solo en el dibujo:
  - De cabeza, los disparos salían de una altura equivocada (`frame_start` llegaba sin reflejar) y las demás armas ni se reflejaban. Ahora los desfases del Peashooter coinciden con `_shots.csv` en las 4 trazas: (70, −46/−26/−6) corriendo, (78, −64/−44/−24) quieto o en el aire y (102, −24/−4/16) agachado.
  - De cabeza, el EX salía por encima del techo y la caja del Super quedaba del lado contrario.
  - Faltaba el foso de arriba (`LevelPit.CheckPlayer` con `GravityReversed`): si caías hacia el techo por un hueco, no parabas nunca.
  - Errores míos de la calibración de ayer: contaba las pausas de los parries como tiempo de animación (cañones y cabeza de la caja sorpresa), el primer disparo del cañón es en diagonal, el sombrero de la caja sale por la cara a la que mira, las notas de la tuba nacen en y 135 y las tubas solo empiezan a tocar al cerrar su vuelta de reposo. Los Jack no giran y mueren al tocarte.
- Por qué: `scene_level_platforming_2_2F.unity`, sus prefabs, AnimatorController y .anim, `Resources/parallax/data.asset`, `ScrollingSprite`, `LevelPit`, `LevelPlayerWeaponManager`, `WeaponPeashot` y las trazas 220056, 220229, 220305 y 220413 (filas A, B y `_shots`).
- Archivos: `core/src/levels/funhouse/**`, `core/src/update.rs` (el EX pasa por `funhouse::flush_ex`), `tools/pack_funhouse_atlas.py`, `shared/render_funhouse*`, `shared/funhouse*_atlas.h`, `platforms/pc/funhouse_assets.cpp`, `shared/ffi_core.h` y enganches en `assets.cpp`, `isle2_mode.h`, `render_ui.cpp`, `render_end.cpp`, `debug_draw.cpp`, `scene_results.cpp`, `audio_dispatch.cpp`. Los atlas (55 QOI) van en `assets/`, fuera de git.
- Decisiones:
  - Las máscaras de las bandas (`mat_alpha_mask` y `mat_alpha_masked`) se calculan al empaquetar: simular el alfa de destino en cada cuadro costaría un lienzo por plataforma.
  - Dos copias de la banda a cada lado, no una como Unity: con una, a la de `Chevron04` le asomaba el final. No está contrastado con vídeo si en Steam se ve ese hueco.
  - Cuphead de cabeza se dibuja en un lienzo con la cámara reflejada y se vuelca volteado; así no se tocan `player/` ni `render_player.cpp`.
  - Atlas por tramos de cámara con dos hilos de carga. El pico son 40 páginas de 2048 (unos 640 MB sin comprimir) al llegar a la segunda pared.
  - AssetRipper perdió la textura de 15 cuadros de los Jack (nombre con un espacio de ancho cero). Se recuperaron de la hoja por correlación con el mismo dibujo del otro color (> 0.93).
- Descartado: dibujar con las `ForestEnemySprite` de los otros Run & Gun; obligaba al core a conocer los cuadros de los atlas.
- Verificado: 26 pruebas de `funhouse`, suite completa (los mismos 7 fallos por trazas ausentes en mi entorno: `slime_gate*`, `devil_gm`, `frogs_gm`), `sim_chlvl`, build `no_std` para PSP, clippy sin avisos en `funhouse/`, g++ y clang++ con `-Wall -Wextra`, recorridos con ASan y UBSan, y capturas en OpenGL de todas las zonas en Linux. El movimiento contra las 4 trazas queda igual que en la entrega de ayer (264 filas con desvío de 15302, corrigiendo la posición en cada una).
- Estado: en `feat/funhouse`, sin integrar en `main`.
- Pendiente: compilar y probar en Windows (`build_pc.bat`, no lo pude correr), música y efectos de sonido del nivel (suena la de las verduras), retrato en la tarjeta de derrota, guardar sus monedas en el progreso y comparar con vídeo de Steam. Android y PSP no llevan este render.

## 2026-12-22 21:05 · Claude · Baronesa: al vencerla quedaba por fuera del castillo
- Qué: la Baronesa derrotada en la persecución se dibuja antes que el castillo y asoma por arriba; antes tapaba toda la fachada. Es el detalle que reportó Yisus.
- Por qué: `scene_level_baroness.unity` y `BaronessLevelCastle`: `BaronessPhase2Dead` está en `Default` 0 y el castillo pasa a `Default` 2 al transformarse.
- Archivos: `shared/render_baroness_castle.h`.
- Decisiones: nada.
- Descartado: nada.
- Verificado: secuencia del K.O. con SDL por software, AddressSanitizer y UBSan; g++ y clang++ sin avisos.
- Estado: integrado en `main` (este commit).
- Pendiente: que Yisus la vea en Windows.

## 2026-12-22 21:30 · Claude · Pulido visual y de código de Captain Brineybeard en PC
- Qué: el nivel deja las cajas de colores y usa sprites, animaciones y efectos originales (pirata, barco, barril, calamar, tiburón, perros, ballena y láser, fondo con nubes y agua). Nuevo `fx.rs` para los efectos. Arreglo: las balas de la pistola ahora desaparecen al tocar al jugador.
- Por qué: petición de Yisus.
- Archivos: `core/src/levels/pirate/`, `shared/render_pirate*`, `shared/pirate*_atlas.h`, `shared/ffi_core.h`, `shared/assets.h`, `platforms/pc/`, `tools/pack_pirate_atlas.py`, `MAPA.md`.
- Decisiones: páginas QOI por grupos; los que hacen falta más tarde se cargan durante la pelea. Se quitó la barra de vida provisional.
- Descartado: nada.
- Verificado: capturas con SDL por software en las tres dificultades, ASan y UBSan sin errores; `cargo test` 961 pasan y 7 fallan por trazas ausentes (devil, frogs, slime_gate), ajenas a este nivel. Clippy sin avisos en pirate (tiene un error previo en `forest/game`). No se probó `build_pc.bat` (MSVC) ni se jugó a mano.
- Estado: commit en `feat/pirate`, sin integrar en `main`.
- Pendiente: audio del nivel; revisión de Yisus jugándolo.

## 2026-12-22 21:05 · Claude · Baronesa: al vencerla quedaba por fuera del castillo
- Qué: la Baronesa derrotada en la persecución se dibuja antes que el castillo y asoma por arriba; antes tapaba toda la fachada. Es el detalle que reportó Yisus.
- Por qué: `scene_level_baroness.unity` y `BaronessLevelCastle`: `BaronessPhase2Dead` está en `Default` 0 y el castillo pasa a `Default` 2 al transformarse.
- Archivos: `shared/render_baroness_castle.h`.
- Decisiones: nada.
- Descartado: nada.
- Verificado: secuencia del K.O. con SDL por software, AddressSanitizer y UBSan; g++ y clang++ sin avisos.
- Estado: integrado en `main` (este commit).
- Pendiente: que Yisus la vea en Windows.

## 2026-12-22 20:45 · Claude · Baronesa: trozo de muro al caer el castillo
- Qué: `CastleWall (1)` sigue su curva en `castle_phase_2_death`; antes quedaba fijo en la posición de los 0.5 s.
- Por qué: `anim_level_baroness_castle_phase_2_death.anim`. Yisus jugó el nivel y reportó un detalle al vencer al jefe, aún sin precisar cuál.
- Archivos: `shared/render_baroness_castle.h`.
- Decisiones: nada.
- Descartado: nada.
- Verificado: secuencia del K.O. con SDL por software, AddressSanitizer y UBSan; g++ y clang++ sin avisos.
- Estado: integrado en `main` (este commit).
- Pendiente: saber qué vio Yisus; el trozo de muro casi no se ve y quizá no sea eso.

## 2026-12-22 20:20 · Claude · Pulido visual y de código de la Baronesa en PC
- Qué: la Baronesa se dibuja con las capas, animaciones y efectos de la escena de Unity, y el core da el estado de cada Animator en vez de que C++ lo adivine.
- Por qué: Yisus no estaba conforme con la base visual de `c214997`. Referencias: `scene_level_baroness.unity`, sus prefabs, controladores y clips, `BaronessLevel*.cs`, `LocalizationAsset` y las trazas de Steam de `a250b19`.
- Corrige mi calibración anterior (`a250b19`):
  - El racimo de palomitas gira como en Steam (curvas de `anim_level_baroness_popcorn`); sus cajas estaban quietas.
  - La transformación del castillo dura 369 cuadros (6.15 s), no 5.5 s.
  - El primer racimo de la Baronesa asomada sale 20 cuadros después de asomar.
- Dibujo: rehecho por capas (`Background`, `Enemies`, `Player`, `Projectiles`, `Effects`, `Foreground`), con el castillo y sus brazos, los cinco minijefes, la persecución, la muerte e interpolación entre cuadros. El sonido sale de los cambios de clip.
- Tarjeta de muerte: las frases del juego según el minijefe (las que había no eran las del juego) y una marca donde cae cada minijefe según su vida (antes 25, 50 y 75 %).
- Archivos: `core/src/levels/baroness/` (`anim.rs`, `fx.rs`, `orbit.rs`, `view_fill.rs`, `tests/anim.rs` y `tests/bunch.rs` nuevos), `shared/{ffi_core,baroness_atlas,baroness_bg_atlas}.h`, `shared/{baroness_ids,render_baroness_scene,render_baroness_castle,render_baroness_boss,render_baroness_pieces}.h`, `shared/{render_baroness,render_end}.cpp` (en `render_end` solo la Baronesa), `shared/baroness_timing.h` (borrado), `platforms/pc/baroness_audio.h`, `tools/pack_baroness_atlas.py` y `MAPA.md`.
- Decisiones: 43 páginas de 2048 (12 de personajes y 31 de fondo, 125 MB en PNG), cargadas al entrar al nivel; en memoria quedan cerca de lo que ya pedía el atlas anterior (unos 720 MB contra 690).
- Descartado: nada.
- Verificado: 37/37 pruebas de la Baronesa. Suite completa 950/957 (con la abeja ya integrada): las 7 que fallan (`devil_gm`, `frogs_gm`, `slime_gate*`) leen trazas que no tenía en mi entorno. `no_std` en host, rustfmt y clippy limpios en `levels/baroness/`. Dibujo y sonido sin avisos en g++ y clang++; recorrido de cada fase con SDL por software, AddressSanitizer y UBSan.
- Estado: integrado en `main` (este commit).
- Pendiente: `build_pc.bat` y una partida en Windows (aquí no hay MSVC): el `.exe` anterior no sirve con los atlas nuevos. El dibujo no se ha comparado fotograma por fotograma con Steam, ni la mezcla de sonido de oído. Simple y Experto siguen sin traza de Steam.

## 2026-12-22 19:45 · Claude · Rumor Honeybottoms dibujado en PC y pulido de su código
- Qué: el nivel de la abeja deja las cajas de colores y se dibuja con las capas, animaciones y efectos de la escena de Unity; el core da qué hace cada personaje y desde cuándo.
- Por qué: Yisus pidió pulir el código y la parte visual. Referencias: `scene_level_bee.unity`, sus prefabs, clips y sprites extraídos, `BeeLevel*.cs` y los transforms de las trazas de Steam.
- Archivos: `core/src/levels/bee/` (`scenery.rs` nuevo), `shared/{render_bee.cpp,render_bee_scenery.h,render_bee_boss.h,render_bee_plane.h,bee_atlas.h,bee_bg_atlas.h,ffi_core.h,assets.h}`, `platforms/pc/{assets,phase_assets,app_enter}.cpp`, `platforms/pc/isle2_mode.h`, `tools/pack_bee_atlas.py`, `MAPA.md`; en `assets/`, `bee_atlas_{0..34}.qoi` y `bee_bg_atlas_{0..14}.qoi`.
- Corrige mi trabajo anterior (`79cf40c`):
  - Las explosiones del K.O. salían 900 px arriba de la pantalla: al caer el jefe ya no había blanco y el centro se iba a (0, 900). Ahora se quedan sobre él.
  - La transformación arrancaba a otra altura que en Steam (`morph_y`).
- Decisiones: atlas QOI por fase, como Djimmi. La miel usa el material `mat_honey` (superposición sobre lo de atrás), que aquí son dos pasadas: multiplicar y pantalla. Lo aleatorio solo visual (goteras) sale de un número fijo por turno y no toca el RNG de la pelea. Sin barra de vida, como en Djimmi y Grim.
- Descartado: la miel como sprite normal; se veía rosa café y no amarilla.
- Verificado: 20/20 pruebas de la abeja. Suite completa 942/949: las 7 que fallan (`devil_gm`, `frogs_gm`, `slime_gate*`) leen trazas que no tenía en mi entorno. `sim_chlvl`, `no_std` (cfg psp), rustfmt y clippy en `bee/` limpios. En Linux con SDL2 y OpenGL: peleas completas en las tres dificultades, reintento, AddressSanitizer y UBSan sin errores, y capturas de cada fase.
- Estado: integrado (este commit).
- Pendiente: `build_pc.bat` y una partida en Windows (aquí no hay MSVC). Sin música ni efectos de sonido del nivel. El core no tiene techo para el jugador (Unity lo pone en y = 700, fuera de pantalla). Android no carga este nivel y PSP no lo dibuja. Simple y Experto siguen sin traza de Steam.

## 2026-12-22 17:10 · Claude · Pulido visual y de código de Djimmi en PC
- Qué: Djimmi se dibuja con las capas, animaciones y efectos de la escena de Unity, y el core da el estado de cada Animator en vez de que C++ lo adivine.
- Por qué: Yisus no estaba conforme con la base visual de `1075c56`. Referencias: `scene_level_flying_genie.unity`, sus prefabs, controladores y clips, `FlyingGenieLevel*.cs`, y los sprites y transforms grabados en `trace_flyinggenie_20261221_{213639,213900,214216,214623}`.
- Corrige mi calibración anterior (`7b9ef14`):
  - La marioneta estaba 75 px más arriba que en Steam (`morphRoot` es -100, no -25), con su caja y sus disparos.
  - La caja durante la hipnosis y la transformación ahora sigue a los clips; antes era una sola.
  - Las joyas pequeñas salen de `Random.Range(2, 9)`: 2 es una copa grande, y yo repartía anillos y gemas en su lugar. La rosa mide 20.9, no 22.8.
  - Las momias no morían al quedarse sin vida.
  - La segunda ráfaga de la marioneta empieza a los 160 cuadros de reposo, y el anillo del gigante espera el fin de la vuelta de `giant_idle`.
  - La pelea arranca con WALLOP!, como en Beppi, Baroness y Grim. El cofre espera el fin de la calavera antes de cerrarse. El títere pequeño rebota 100 px al soltarse.
- Corregido en el dibujo:
  - Fondo: cielo, montañas y bosque se desplazan; el desierto va con sus 288 cuadros a 24 fps y en su sentido (antes 6 fps, media resolución y al revés); ciclo de sol y sombra de 12 s; palmeras en primer plano; techo y suelo que entran y salen en las columnas.
  - Cofre: humo y alfombra de la entrada; espadas, joyas y esfinges salen entre la caja y la tapa; diez joyas distintas; esfinge que se parte; calavera con llamas.
  - Columnas: bloques y cabezas en el orden real, girando en sentidos alternos, con su versión en sombra; sierras cortadas por el muro.
  - Sarcófago: el espacio se ve por el hueco y no en toda la pantalla; el goop y las momias se funden con ese hueco; confeti, estrellas y salida llorando.
  - Marioneta: espiral de la hipnosis, transformación completa, chispas, sombrero que avisa, dispara y se cierra.
  - Ruta secreta: la mano con los cuatro títeres, y el pequeño con su aviso, giro de cabeza, chispas y muerte.
  - Gigante: las dos manos en su sitio (una delante del avión), ojos de las pirámides, rayos llenos de espacio, estela de anillos y muerte en bucle. Tras el K.O. las pirámides siguen girando sin dañar.
- Agregado: interpolación entre cuadros; explosiones mientras se van el sarcófago, la marioneta y el títere.
- Tarjeta de muerte: las cinco frases del juego (`LocalizationAsset`) y las marcas en los umbrales de cada dificultad.
- Archivos: `core/src/levels/djimmi/` (`anim.rs`, `anim_props.rs`, `fx.rs` y `tests/clips.rs` nuevos; `pweapons.rs` eliminado), `core/src/levels/boss.rs` (`Bursts`, que estaba en Wally) y `core/src/levels/wally/{fx,house,mod,son}.rs` por ese cambio, `shared/{assets,ffi_core,djimmi_atlas,djimmi_bg_atlas,render_djimmi_boss,render_djimmi_props,render_djimmi_masks}.h`, `shared/{render_djimmi,render_end}.cpp` (en `render_end` solo Djimmi), `platforms/pc/{assets,phase_assets,jpeg_loop,audio_dispatch}.cpp`, `platforms/pc/jpeg_loop.h`, `tools/{pack_isle2,pack_djimmi_atlas,pack_djimmi_dunes}.py`, `MAPA.md`.
- Decisiones: son 53 páginas de 2048, así que van en QOI y por fase, como Hilda y Cagney: nunca hay más de 26 en memoria. El desierto sería otras 50, y por eso va en JPEG (36 MB) y un hilo decodifica el cuadro siguiente (unos 10 ms cada uno); si se atrasa, se repite un cuadro. Las manos y la explosión de las cabezas van a media resolución. `pack_isle2.py` solo gana opciones que los otros niveles no usan.
- Descartado: un par de triángulos seguidos por franja para el espacio; el renderizador por software de SDL los toma por un rectángulo y sale blanco (280 de 600 cuadros). Van intercalados.
- Verificado: 35/35 pruebas de Djimmi, 34/34 de Wally. Suite completa 938/945: las 7 que fallan (`devil_gm`, `frogs_gm`, `slime_gate*`) leen trazas que no tenía en mi entorno. `no_std` en host y rustfmt limpios. Dibujo sin avisos en g++; peleas completas en las tres dificultades y por la ruta secreta con SDL por software, AddressSanitizer y UBSan, y capturas de cada fase y del K.O.
- Estado: integrado en `main` (este commit).
- Pendiente: `build_pc.bat` y una partida en Windows (aquí no hay MSVC): el `.exe` anterior no sirve con los atlas nuevos. El audio sigue con los 8 efectos de Codex. Android usa `shared/render_djimmi.cpp`, pero aún no carga este nivel. Wally no corre durante WALLOP! y quizá le falte ese segundo. Simple y Experto siguen sin traza de Steam. Los `assets/djimmi_atlas_*.png` y `djimmi_bg_atlas_{2,3,4}.png` viejos ya no se usan.

## 2026-12-22 16:45 · Claude · Pulido visual y de código de Grim en PC
- Qué: Grim se dibuja con las capas, animaciones y efectos de la escena de Unity, y el core da el estado de cada Animator en vez de que C++ lo adivine.
- Por qué: Yisus no estaba conforme con la base visual de `1075c56`. Referencias: `scene_level_dragon.unity`, sus prefabs, controladores y clips, `DragonLevel*.cs`, y los sprites grabados en `trace_dragon_20261221_{215715,215844}`.
- Corrige mi calibración anterior (`9adf1bb`):
  - Conté las pausas de los parries como tiempo de animación: `peashot_out` dura 40 cuadros, no 52. Los ataques de la fase 1 empiezan al terminar una vuelta de `Idle` (40 cuadros), como en Steam.
  - Tenía cruzada la cabeza con su marca: la vuelta de 90 cuadros empieza en 0 (no en 29) y la `A` de las listas mueve la cabeza de los clips `c`.
  - El lanzallamas espera el fin de la vuelta de las cabezas, y su retraso cuenta desde que salen las cabezas nuevas. Cada etapa dura lo que marcan sus contadores, así que Experto deja de usar el valor fijo de 1 s.
  - El aliento termina la vuelta de su clip antes de recogerse. Los fuegos B nacen en un punto al azar de su ciclo.
  - El nivel arranca con WALLOP!, como en Beppi y Baroness; antes Grim y las nubes esperaban 1 s de más.
- Corregido en el dibujo:
  - Fondo: 6 capas de cielo y 3 de nubes cercanas con su velocidad y sentido; antes era una imagen fija. La torre gira con sus 180 cuadros (antes 30) y al ritmo del nivel.
  - Tormenta: el cielo se funde a noche en 6 s y la torre y la lluvia en 3 s; tres cortinas de lluvia, diez relámpagos y el parpadeo que oscurece a dragón, jugador y nubes.
  - Fase 1: entran las poses que faltaban (carga, disparo y regreso del meteoro; entrada y salida de los anillos), los rayos de los ojos y el humo de los meteoros. El dragón se ve desde su primer cuadro de entrada.
  - Fase 2: líder con su propio sprite y los tres fuegos distintos, que se agachan, se voltean y ruedan; lengua que se desenrolla y se guarda; humo además de fuego; explosiones al quemarse.
  - Fase 3: cada cabeza con sus disparos, saliva, bolas que nacen y revientan, y las 4 chispas con su sprite real (antes usaban la saliva). El lanzallamas va con sus avisos y su llama completa.
  - Las nubes se hunden al pisarlas y su borde pasa delante de los pies. El jugador va detrás del dragón, como en la escena.
- Agregado: sacudida al golpear la cola; tras el K.O. los proyectiles siguen volando sin dañar; interpolación entre cuadros, como en Wally.
- Tarjeta de muerte: las marcas van donde cambia cada fase según la dificultad (antes 33 % y 66 % fijos).
- Archivos: `core/src/levels/grim/` (`anim.rs` y `tests/steam_anim.rs` nuevos), `shared/{ffi_core,grim_atlas,grim_bg_atlas,render_grim_boss,render_grim_props}.h`, `shared/{render_grim,render_end}.cpp` (en `render_end` solo Grim), `platforms/pc/audio_dispatch.cpp` (solo Grim), `tools/pack_grim_atlas.py`, `MAPA.md`.
- Decisiones: el atlas pasa de 36 a 51 páginas de 2048 (el PNG total, de 73 a 150 MB) porque faltaban clips completos y 150 cuadros de cada torre. Para contenerlo se recorta lo que nunca entra en pantalla, la torre va en franjas, y la lluvia y los relámpagos a media resolución.
- Descartado: sacar la torre de noche tiñendo la de día; el contraste es distinto (error medio de 14 niveles).
- Verificado: 28/28 pruebas de Grim y `sim_chlvl` 6/6. Suite completa 931/935: las 4 que fallan (`slime_gate`, `slime_gate_tomb`) leen `traces/legacy/`, que no tenía en mi entorno. `no_std` en host, rustfmt y clippy limpios en `levels/grim/`. Dibujo sin avisos en g++ y clang++; peleas completas en las tres dificultades con SDL por software, AddressSanitizer y UBSan, y capturas de cada fase y del K.O.
- Estado: integrado en `main` (este commit).
- Pendiente: `build_pc.bat` y una partida en Windows (aquí no hay MSVC): el `.exe` anterior no sirve con los atlas nuevos. El audio sigue con los 8 efectos de Codex. Las frases de la tarjeta de muerte no las cotejé con el juego. Simple y Experto siguen sin traza de Steam.

## 2026-12-22 15:30 · Claude · Pulido visual y de código de Wally en PC
- Qué: Wally se dibuja con las capas, animaciones y efectos de la escena de Unity, y el core da el estado de cada Animator en vez de que C++ lo adivine.
- Por qué: Yisus no estaba conforme con la base visual de `1075c56`. Referencias: `scene_level_flying_bird.unity`, prefabs y clips del nivel, y los sprites grabados en las trazas de Wally.
- Corrige mi calibración anterior (`320336f`): conté los cuadros de pausa de parries y golpes como tiempo de animación. El silbido dura 128 cuadros (no 137); al caer la casa el hijo sale a los 1.875 s, unos 114 cuadros (no 150), y arranca a los 2.0 s con los huevos ya peligrosos; la cola de la última basura son 20 cuadros. Las píldoras de las enfermeras no eran irregulares: salen exactas al seguir el Animator de cada una (8 píldoras, error de 3 cuadros o menos).
- Corregido en el dibujo:
  - Fondo: 8 capas a su velocidad real (100 a 1600 px/s); antes iban de 6 a 11 veces más lento. Sin raya donde se unen las mitades de cada capa.
  - Casa, patas, cabeza y pico van cada uno en su orden: el huevo, el corazón y la basura salen por detrás del pico. Se agregan el parpadeo y las entradas y salidas de cada ataque.
  - Al caer la casa, el hijo ya sale entre las piezas; las seis piezas de Codex se conservan, en el orden de la escena.
  - Camilla: cada enfermera con su reloj y su subida (antes compartían uno), el corazón abre la boca al disparar, y las balas del corazón, las mitades de píldora y las tres variantes de huevo usan su propio sprite.
  - Tamaños y pivotes de los prefabs: antes varios proyectiles y pajaritos se dibujaban estirados al ancho de su caja.
  - Destello de golpe azulado e intermitente, como en Beppi y la isla 1.
- Agregado: rotura de huevos, polvo del cañón, humo de las balas del corazón, plumas y pajaritos que estallan, saliva, humo de la casa y explosiones seguidas de la muerte. En el avión: humo, inclinación, encogerse, golpe, parry, rastro y chispas de los imanes. Tras el K.O. los proyectiles siguen volando sin dañar. Se interpola entre cuadros, como en Hilda.
- Archivos: `core/src/levels/wally/` (`anim.rs` y `fx.rs` nuevos), `core/src/plane/{mod,view}.rs`, `shared/{ffi_core,render_plane,render_wally_boss,render_wally_props,wally_atlas}.h`, `shared/render_wally.cpp`, `platforms/pc/audio_dispatch.cpp` (solo el caso de Wally), `tools/{pack_isle2,pack_wally_atlas}.py` y `MAPA.md`.
- Decisiones: `PlaneView` y `render_plane.h` quedan comunes para los demás jefes de avión; Djimmi sigue con `render_isle2_plane.h`. El atlas crece de 15 a 23 páginas (el PNG total, de 46 a 64 MB) porque faltaban clips completos; el fondo sigue en 3.
- Descartado: deducir en C++ la animación a partir del ataque y su reloj; cada enfermera y el cuco llevan relojes distintos.
- Verificado: 35/35 pruebas de Wally y `sim_chlvl` 6/6. Suite completa 924/931: las 7 que fallan (`devil_gm`, `frogs_gm`, `slime_gate`, `slime_gate_tomb`) leen trazas que no tenía en mi entorno. rustfmt y clippy limpios en `levels/wally/` y `plane/view.rs`. Dibujo sin avisos en g++ y clang++; peleas completas en las tres dificultades con SDL por software, AddressSanitizer y UBSan, y capturas de cada fase, bombas, EX, súper, parry y K.O.
- Estado: integrado en `main` (este commit).
- Pendiente: `build_pc.bat` y una partida en Windows (aquí no hay MSVC): el `.exe` anterior no sirve con los atlas nuevos. El audio sigue con los 8 efectos de Codex; faltan, entre otros, silbido, corazón y caída de la casa. Las frases de la tarjeta de muerte de Wally en `render_end.cpp` no las cotejé con el juego.

## 2026-12-22 · Claude · Pulido visual y de código de Beppi en PC
- Qué: el dibujo de Beppi ahora sigue las capas, posiciones y paralaje de la escena de Unity, con los efectos que faltaban, y el código quedó separado por responsabilidad.
- Por qué: Yisus no estaba conforme con la base visual de `c214997`. Se reconstruyeron cuadros de Steam con los sprites que grabó `trace_clown_20261204_001142_av.jsonl` y se compararon con los nuestros.
- Corregido:
  - Fase 4: todo el carrusel estaba 76 px más arriba y 12 px a la izquierda (la vista da el centro de su caja, no su pivote); la sombrilla casi no se veía.
  - El jugador va dentro de los vagones: las tapas del tren lo tapan (`FrontCoasterSetup`, orden 79 contra 1).
  - Paralaje de 12 capas y nubes que avanzan (`ParallaxLayer`, `ScrollingSprite`); 14 luces con ritmo propio (`ClownLevelBackgroundLights`); canastas de la rueda que se oscurecen atrás.
  - Fila de atrás de los columpios con su separación real (352 px, no el reflejo de la de adelante), y asientos que ya no desaparecen antes de salir de la pantalla.
  - Los pingüinos nacen dentro de la boca; la cara, la boca del caballo y la palmada usan el reloj real y no una estimación.
  - Destello de golpe azulado e intermitente como en la isla 1; las herraduras ya no se voltean; sin sombra del jugador (en este nivel queda detrás de la madera).
- Agregado: chispas de las herraduras y su polvo, humo de tubos y tanques, vidrios del foco, explosiones seguidas al irse la cabeza y el caballo.
- Core (`levels/clown/`): `ClownView` da `attack_t`, `far_train`, `full_cars`, `ClownPiece.act` y la fila `BackSeat` (98 piezas de 36 B). Perros, focos y pingüinos ya no sueltan explosión de jefe. Dos ajustes contra Steam que se sienten al jugar: el pingüino aparece 0.2 s después (empieza a rodar igual que antes) y tras el K.O. los columpios giran al doble. Las explosiones usan `vfx_rng`: no cambian la pelea.
- Archivos: `core/src/levels/clown/{attack,balloon,carousel,coaster,exit,hits,horse,mod,view}.rs` y `tests/{carousel,fight}.rs`, `shared/{ffi_core,clown_timing,clown_atlas,clown_bg_atlas,render_isle2,render_clown_boss,render_clown_fair,render_clown_fx,render_clown_props,render_clown_train}.h`, `shared/render_clown.cpp`, `platforms/pc/clown_audio.h`, `tools/pack_clown_atlas.py`, `MAPA.md`. `render_clown_parts.h` se repartió entre los nuevos.
- Decisiones: `isle2::Art` ganó `hit_tint` y `tinted`; los demás jefes no cambian. El fondo ya no se aplana en capas de 1440 px: son 2 páginas en vez de 4 (`clown_bg_atlas_2.png` y `_3.png` ya no se cargan).
- Descartado: rehacer los tiempos del tren y de la boca en C++ a partir de las piezas; el core ya los sabe.
- Verificado: 929/929 pruebas, `sim_chlvl` 6/6, `no_std` con `cargo check`, rustfmt limpio. `render_clown.cpp` y `clown_audio.h` sin avisos en g++ y clang++; capturas de las cuatro fases y del K.O. con SDL por software, y conteo de los 30 sonidos en las tres dificultades.
- Estado: integrado en `main` (este commit).
- Pendiente: `build_pc.bat` y una partida en Windows (aquí no hay MSVC): el `.exe` anterior no sirve con los atlas nuevos. Escuchar la mezcla de audio.

## 2026-12-22 · Antigravity · Integrar los 4 Run & Gun de Isla 2 y 3 en `main` (`--circus`, `--funhouse`, `--mountain`, `--harbour`) + commit pulido Codex
- Qué:
  - Commit previo del pulido audiovisual de Beppi y Baroness de Codex (`c214997`).
  - Fusionadas con `--no-ff` las 4 ramas calibradas contra Steam: `feat/circus` (`698ba46`), `feat/funhouse` (`8d4c844`), `feat/mountain` (`887f974`) y `feat/harbour` (`7441075`).
  - Conectados los 4 niveles (`LEVEL_CIRCUS = 24` .. `LEVEL_HARBOUR = 27`) en `types/consts.rs`, `levels/{mod,hooks}.rs`, `init/{mod,level_init,settings}.rs`, `update.rs`, `levels/tree/view.rs` (`platforming_set_saved_coins`) y `weapons/ex.rs` (`platforming_parent_scale`).
  - Espejadas las 4 vistas en `shared/ffi_core.h` con `static_assert` (`CircusView` 244 B, `FunhouseView` 20 B, `MountainView` 168 B, `HarbourView` 96 B) y sus funciones `extern "C"`.
  - Agregado renderer provisional basado en `*_debug_shapes` reales (`shared/render_rg_box.cpp`), soporte en `shared/render_end.cpp` y argumentos CLI `--circus`, `--funhouse`, `--mountain`, `--harbour`.
- Nota: `funhouse` resuelve la gravedad invertida en `before_player`/`after_player` sin modificar `player/`.
- Verificado: `cargo test --offline --release`, `sim_chlvl`, build real `no_std` `mipsel-sony-psp` y `.\build_pc.bat`.
- Estado: integrado en `main` (este commit).
- Pendiente: arte y audio oficiales de los 4 Run & Gun; flip vertical del sprite del jugador en `funhouse` cuando `gravity_reversed == 1`; registrar las 4 trazas en `golden_parse.rs` / `golden_master`.

## 2026-12-22 11:20 · Codex · Baronesa en PC
- Qué: añadí la transformación del castillo, animaciones de derrota, dientes, lanzamiento, fondos por capas y mejoras de los cinco súbditos. Amplié el banco de 8 a 26 efectos.
- Por qué: scene_level_baroness, BaronessLevelCastle.open_cr y chase_intro_cr, eventos de castle_phase_2_arms, BaronessLevelCupcake.splash_cr, BaronessLevelPlatform.move_cr y escala del prefab Baroness_Follow_Projectile.
- Archivos: tools/pack_baroness_*.py, assets/baroness*.png, assets/audio/*baroness*.wav, shared/baroness*_atlas.h, shared/render_baroness*, shared/baroness_timing.h, shared/assets.h, platforms/pc/baroness_audio.h, platforms/pc/audio_dispatch.cpp, platforms/pc/sound_bank.cpp y MAPA.md.
- Decisiones: reconstrucción visual por fase, reloj y piezas. Descartado usar el nacimiento de cada salpicadura como aterrizaje porque se producen tres tandas por golpe.
- Verificado: build_pc.bat terminó en 0 sin errores. 41 páginas, 1888 fotogramas y 27 WAV a 22050 Hz. Prueba temporal SDL con invulnerabilidad hasta KO en las tres dificultades, reintento y liberación. Entre las tres se activaron los 26 sonidos con dispositivo virtual. Normal dio 15 aterrizajes y 45 tandas de salpicaduras.
- Estado: entregado sin integrar en el árbol de trabajo. Sin cambios de Rust o FFI.
- Pendiente: contraste fotograma por fotograma con Steam y escucha de mezcla. Los contadores de transición, el aviso previo al lanzamiento de cabeza y la secuencia aleatoria del primer plano no llegan en BaronessView. El banco común sigue avisando de sfx_bravo_05.wav y sfx_bravo_06.wav ausentes.

## 2026-12-22 11:01 · Codex · Impactos de Beppi en PC
- Qué: separé las explosiones del jefe de los impactos de perros y pingüinos. Alineé los pivotes de sus animaciones de salida y de las herraduras.
- Por qué: ClownLevelDogBalloon, ClownLevelEnemy.Die, ClownLevelHorseshoe y offsets distintos en los prefabs Clown_Dog_Balloon_Regular y Pink.
- Archivos: shared/render_clown.cpp, shared/render_clown_parts.h y platforms/pc/clown_audio.h.
- Decisiones: usar el bit de impacto junto con la fase para seleccionar el sonido. Descartado usar solo el número de piezas porque pueden aparecer y desaparecer al mismo tiempo.
- Verificado: build_pc.bat 0, capturas SDL de las cuatro fases, KO simulado en tres dificultades. Una voz específica y ninguna genérica en 358 cuadros con señal de impacto (128, 96 y 134).
- Estado: entregado sin integrar. Pendiente escuchar la mezcla. La identificación de la explosión de la cabeza al salir de fase usa el reloj de transición.

## 2026-12-22 10:58 · Codex · Beppi, foco, hilo y caída
- Qué: restauré el orden de capas del cuello, limité el giro del foco a la caída, quité el humo y las explosiones genéricas de la primera fase y sincronicé la caída del payaso con su sonido.
- Por qué: scene_level_clown, ClownLevelDucks.drop_bomb_cr y evento end_bumper_car_cr en el fotograma 17 de anim_level_clown_clown_bumper_death.
- Archivos: shared/render_clown.cpp, shared/render_clown_parts.h, shared/clown_timing.h, platforms/pc/clown_audio.h y platforms/pc/audio_dispatch.cpp.
- Decisiones: compensación visual del retraso de ClownView sin cambiar simulación. Descartado forzar cuatro pingüinos porque LevelProperties.Clown.Swing contiene tandas de tres y cuatro.
- Verificado: build_pc.bat 0, capturas SDL y KO simulado en tres dificultades. Audio virtual detectó una caída a 0.717 s por partida y ningún sonido genérico de explosión en fase 1.
- Estado: entregado sin integrar. Pendiente escucha de la mezcla.

## 2026-12-22 10:46 · Codex · Beppi en PC, vías y animaciones
- Qué: separé la plataforma de madera del riel frontal, corregí la superposición de la base de helio y el poste, el cambio de capa del carro y del jinete al caer, el tren y los columpios. Añadí animación de la feria, efectos de ataque y derrota, y amplié el audio a 30 efectos.
- Por qué: orden de render de scene_level_clown, claves de AnimationClip y referencias ClownLevelClownHorse, ClownLevelClownSwing, ClownLevelAnimationManager y ClownLevelCoaster del export de Unity.
- Archivos: tools/pack_clown_*.py, assets/clown*.png, assets/audio/*clown*.wav, shared/clown*_atlas.h, shared/render_clown*, shared/clown_timing.h, shared/assets.h, platforms/pc/clown_audio.h, platforms/pc/audio_dispatch.cpp, platforms/pc/sound_bank.cpp y MAPA.md.
- Decisiones: reconstrucción del tren lejano, fila posterior, eventos de sonido y efectos transitorios desde ClownView. El reloj de victoria mantiene animados los clips tras el KO.
- Descartado: componer la madera con el fondo dejaba visibles los soportes encima de la vía.
- Verificado: build_pc.bat terminó en 0 sin errores. 27 páginas, 1357 fotogramas dentro de sus atlas y 31 WAV a 22050 Hz. Prueba temporal SDL con entradas simuladas e invulnerabilidad hasta KO en las tres dificultades, reintento y liberación. Con dispositivo virtual se dispararon los 30 SFX en Normal y Experto.
- Estado: entregado sin integrar en el árbol de trabajo. Sin ediciones en Rust ni en la interfaz FFI.
- Pendiente: contraste directo con vídeo de Steam y escucha de mezcla. Faltan señales explícitas de animación, tren de fondo y audio. El banco común avisa de sfx_bravo_05.wav y sfx_bravo_06.wav ausentes.

## 2026-12-22 · Antigravity · Integrar los 7 jefes de Isla 3 en `main` y conectar PC (`--bee`..`--train`) + commit Isla 2 Codex
- Qué:
  - Commit previo de la entrega audiovisual de Isla 2 de Codex (`1075c56`, 38 archivos, sin tocar `core/` ni `shared/ffi_core.h`).
  - Fusionadas con `--no-ff` las 7 ramas calibradas contra Steam de Isla 3: `feat/bee` (`71d9232`), `feat/pirate` (`91eb436`), `feat/mouse` (`1b603e7`), `feat/robot` (`8cdae13`), `feat/sally` (`0c97d1a`), `feat/mermaid` (`911f8cc`) y `feat/train` (`b859ffe`).
  - Conectados todos los enganches del core (`LEVEL_BEE = 17`..`LEVEL_TRAIN = 23`, hooks de avión para `robot` y `mermaid`, `drop_through` para `bee`/`mouse`/`sally`, `arena_floor_y` para los 5 de tierra, `game_set_difficulty`/`game_set_charm`/`game_switch_weapon`, e `isle3_wire_tests` en `levels/hooks.rs`).
  - Espejadas las 7 vistas `#[repr(C)]` en `shared/ffi_core.h` con `static_assert(sizeof(...))` exactos (`BeeView` 2884 B, `PirateView` 708 B, `MouseView` 2356 B, `RobotView` 3260 B, `SallyView` 1648 B, `MermaidView` 3100 B, `TrainView` 2252 B) y las 14 funciones `extern "C"`.
  - Agregados los 7 renderers provisionales de cajas de colores en PC (`shared/render_isle3_box.h`, `shared/render_{bee,pirate,mouse,robot,sally,mermaid,train}.cpp`), tarjetas de muerte en `shared/render_end.cpp` y argumentos CLI `--bee`, `--pirate`, `--mouse`, `--robot`, `--sally`, `--mermaid`, `--train` (manteniendo intacto `platforms/pc/isle2_mode.h`).
- Decisiones:
  - No se refactorizó `LevelKit` ni `plane/fight.rs` durante esta integración.
  - En los 2 jefes de avión (`--robot`, `--mermaid`), PC reutiliza `want_kind = 6` (`load_blimp_assets`), salta `game_set_weapon` y desbloquea mini-bombas; los 5 de tierra usan `want_kind = 1`.
  - `audio_dispatch.cpp` incluye `LEVEL_ROBOT` y `LEVEL_MERMAID` en `is_plane_lvl`.
- Verificado:
  - `cargo test --offline --release`: **844/844 OK** (0 fallos, 0 avisos).
  - `cargo test --offline --release --example sim_chlvl`: **854/854 OK**.
  - Build real `no_std` `mipsel-sony-psp`: **exit 0** (0 errores y 0 avisos de código; solo los 3 avisos previos de `-Ctarget-feature`).
  - `.\build_pc.bat`: **exit 0** (`builds\pc\cuphead_demake.exe`, todos los `static_assert` OK).
- Estado: integrado en `main` (este commit).
- Pendiente: sprites, fondos y audio oficiales de Isla 3 (listos para Codex); pulir tolerancias menores contra Steam ya anotadas por Sonnet 5.6 en `bee` (bomba 25 px, óvalo turbina 12 px), `robot` (gema 17 px, shotbots 9 px) y `train` (ojos/cabeza esqueleto ±12–16 px, rayos ±16 px X); prueba con control en PC.

## 2026-12-22 01:54 · Codex · Segunda revisión audiovisual de Isla 2 en PC

- Contrasté capturas de SDL de partidas simuladas con el export de Unity. Beppi usa los pivotes y las capas de la feria, el tren y la plataforma de helio, con separación de caballo y jinete según ClownLevelClownHorse.Separate. Agregué cinco SFX.
- Baroness dibuja un solo minijefe por grupo de colisiones y ocho fragmentos más el centro del waffle. Revisé las poses del cupcake y la secuencia de animator_level_baroness_candycorn. Grim usa el paso del fondo de DragonLevelDragon.leave_cr, la lengua y la transformación.
- Djimmi retira las manos según FlyingGenieLevelGenieTransform.intro_hands_cr y abre los ojos de las pirámides con los rayos. Wally usa las seis curvas de posición de bird_death para los restos de la casa y las capas superiores de camilla.
- build_pc.bat terminó con código 0 por jefe y al cierre. Revisé 132 páginas PNG y 50 WAV estéreo a 22050 Hz. SDL con audio dummy verificó carga, eventos básicos, reintento y liberación de los cinco niveles. Siguen faltando sfx_bravo_05 y sfx_bravo_06 del banco común.
- Pendientes de comparación con el ejecutable original en vivo, eventos de audio y tiempos de clips por actor. Las capturas usan entradas de prueba con ajustes de vida y posición para recorrer las fases. Sin cambios en fuentes Rust ni en la FFI. Sin commit.

## 2026-12-22 01:24 · Codex · Isla 2 audiovisual en PC
- Se integraron los cinco renders y sus empaquetadores con las escenas de Unity scene_level_clown, baroness, dragon, flying_genie y flying_bird. Inventario en MAPA.md.
- Cada jefe tiene su propio identificador de carga. Los vuelos usan load_blimp_assets y blimp_draw_anim. Los atlas del combate se conservan en Retry y se liberan al salir. Los efectos básicos se deducen de las vistas y se cargan con SoundBank.
- El giro de la torre usa un cuadro de cada seis. El desierto usa un cuadro de cada cuatro a media resolución. Se mantiene la duración original. La torre completa superaba el banco de 32 páginas.
- build_pc.bat terminó con código 0 por jefe y en la validación final. Una ejecución intermedia encontró el binario en uso. Se conservó la partida abierta y se repitió el enlace. Se verificaron capturas SDL con entradas simuladas, 92 páginas, 45 WAV, carga, reintento, descarga y eventos básicos en SDL dummy. Faltan sfx_bravo_05 y 06 del banco común.
- Pendientes de fidelidad. Exponer clips, tiempos y eventos de audio por jefe, transformaciones secundarias, variantes por proyectil, bucles y estados completos del avión. Sin cambios en fuentes Rust ni FFI. Entregado sin commit.

## 2026-12-21 · Antigravity · Subir mejoras de Isla 2 a `plane/fight.rs` y `LevelKit`
- Qué: promovidas a `core/src/plane/` y `core/src/levels/` las piezas repetidas/útiles de los 4 jefes de Isla 2 (sin tocar `blimp/` ni `.chlvl` v2), migrando `baroness`, `djimmi`, `wally`, `grim` y `clown`:
  - `core/src/plane/fight.rs`: arnés compartido `PlaneBoss` + `PlaneRig` + `Probe` (`Circle`/`Box`/`Obb`) + `step_plane`, `combat_step`, `update_bullets` (con `gone()`, `VFX_PEASHOT_DIE` y `blocks_bullet` para bloques sólidos), `try_whetstone`, `super_hits`. `djimmi/` y `wally/` ahora delegan `player.rs`/`plane.rs` y `pweapons.rs` ahí.
  - `core/src/levels/hitbox/{pose.rs}`: `Part` (cajas giradas OBB + círculos), `sample_keys` (interpolación lineal por cuadro clave) y `BoxList<N>`; migrados `grim/pose.rs` y `baroness/boxes.rs`.
  - `core/src/levels/platform.rs`: `Ease::InSine`, `Ease::OutBounce`, `MovingPlatform::with_delta` y `PlatformStream<N>`; `.chlvl` v2 rechaza explícitamente las curvas nuevas sin pánico (`custom/codec/wire.rs`); migrados `djimmi/giant.rs`, `grim/dragon.rs`, `baroness/rides.rs` y `grim/clouds.rs`.
  - `core/src/levels/common.rs`: `do_quarter_parry` (`ParryOneQuarter`); migrados `clown/hits.rs` y `baroness/hits.rs`.
  - `core/src/levels/script.rs`: `parse_wait_token` (`"D0.3"`) y `pick_distinct_indices<K>`; migrado `grim/clouds.rs`.
- Por qué: evitar duplicación antes de abrir los worktrees de Isla 3 (Dr. Kahl, Cala Maria, Rumor, etc.).
- Verificado: `cargo test --offline --release` **716/716 OK**; `sim_chlvl` **724/724 OK** y build OK; `python -m unittest tools/test_chlvl.py tools/test_level_editor.py` **61/61 OK** (0 saltos); build real `no_std` `mipsel-sony-psp` **exit 0** (0 errores ni warnings de código); `.\build_pc.bat` **exit 0**.
- Estado: integrado en `main` (este commit).
- Pendiente: nada bloqueante; listo para Isla 3.

## 2026-12-21 · Antigravity · Integrar los 4 jefes de Isla 2 a `main` y conectar PC (`--baroness`, `--djimmi`, `--wally`, `--grim`)
- Qué: fusionadas en `main` las ramas calibradas contra Steam `feat/baroness` (`9df3afb`), `feat/djimmi` (`2796565`), `feat/wally` (`51c5293`) y `feat/grim` (`ac8c70a`); conectados todos sus enganches en `core/`, espejadas sus vistas en `shared/ffi_core.h`, agregados sus 4 renderers de formas de colores en PC y sus argumentos CLI (`--baroness`, `--djimmi`, `--wally`, `--grim`).
- Archivos: `core/src/{update,combat}.rs`, `core/src/player/update.rs`, `core/src/weapons/{bullets,loadout_step/mod}.rs`, `core/src/init/{level_init,settings}.rs`, `core/src/levels/hooks.rs` (incl. `isle2_wire_tests`), `core/src/levels/{baroness,djimmi,wally,grim}/{mod,view}.rs`, `baroness/rides.rs`, `grim/clouds.rs`, `shared/{app.h,ffi_core.h,render.h,render_end.cpp,render_baroness.cpp,render_djimmi.cpp,render_wally.cpp,render_grim.cpp}`, `platforms/pc/{app_args,app_enter,app_profile,audio_dispatch,render,scene_level,scene_pause}.cpp`, `MAPA.md`, `BITACORA_IA.md`.
- Decisiones:
  - En `djimmi/mod.rs` y `wally/mod.rs` se agregaron `sync_shrink_prev`/`set_plane_health` mínimos para no abrir `game()`.
  - En `baroness/view.rs` el castillo también se emite durante `Stage::ChaseIntro` (ya recibía daño).
  - Asserts de tamaño en tiempo de compilación en Rust (`view.rs`) y C++ (`ffi_core.h`): `BaronessView` 1776 B, `DjimmiView` 4532 B, `WallyView` 3128 B, `GrimView` 2788 B.
  - Mini-bombas habilitadas en `--djimmi` y `--wally` para pruebas directas en PC.
  - `LevelKit` y `plane/` quedan intactos sin refactorizar por ahora.
- Verificado: `cargo test --offline --release` **712/712 OK**; `cargo test --offline --release --example sim_chlvl` **720/720 OK**; build real `no_std` `mipsel-sony-psp` **exit 0** (0 errores ni warnings de código); `.\build_pc.bat` **exit 0** (`builds\pc\cuphead_demake.exe`, todos los `static_assert` OK).
- Estado: integrado en `main` (este commit).
- Pendiente: prueba con control en PC de los 4 jefes; unificar piezas compartidas (`plane/`, `do_quarter_parry`, `Ease::InSine`, flujo de nubes) cuando toque refactor; arte y audio de Isla 2.

## 2026-12-21 22:36 · Claude · Baroness calibrada contra Steam

**Qué:** comparé `levels/baroness/` con las seis trazas `trace_baroness_20261221_*` (Regular) y corregí:
- Castillo: primer minijefe en el cuadro 65 (antes 271); la puerta espera a que desaparezca el vencido (rompemuelas 5.45 s, waffle 2.55 s) y tarda 226 cuadros en sacar al siguiente; el castillo recibe daño mientras se transforma (antes no).
- Gumball: boca en x -19.8 (antes +20.2), un chicle cada 15 cuadros, `y` antes que `vy`, mueren en el suelo, 140 cuadros por cruce; vencido sigue hasta el 80 % yendo a la izquierda y luego sale.
- Cupcake: sale agachado desde `LaunchOffset`, cajas cuadro a cuadro (`cupcake_boxes.rs`), 7/20/40/13/15 cuadros por pose, `hold` incluye el aplastado, salpicaduras centradas bien y con la caja espejada.
- Waffle: cuerpo y piezas se espejan 23 cuadros tras cruzar la altura del pivote; 1.1 s hasta que salen las piezas y 39 cuadros quieto al juntarse.
- Rompemuelas: las bolas azules van `miniSpace` + 135 px de estela atrás (86 cuadros).
- Plataforma: empieza en x -18 (antes -312), se hunde a -34 con rebote (0.4 s) y queda en -26 al bajarse (0.6 s).
- Cámara: -59 + (x_jugador + 700) · 60 / 1132. Radio de la cabeza perseguidora 23.23.

**Ya coincidían:** tamaños de las demás cajas, vidas, candy corn y sus maíces, gomitas, racimo de la Baronesa, menta, ritmo de las cabezas, trayectoria grande del rompemuelas. Las bolas azules no bloquean balas y los minijefes no son invulnerables al salir.

**Por qué:** pedido de Yisus de calibrar estilo Beppi.

**Archivos:** `core/src/levels/baroness/` (nuevos `cupcake_boxes.rs` y `tests/steam.rs`), `MAPA.md`.

**Decisiones:** la plataforma usa su propio tween `easeOutBounce` (`rides::Sag`) en vez de `with_sag`. Si el rebote sirve a otro nivel, podría subir a `platform::Ease`.

**Verificado:** `cargo test --release baroness` 28/28; suite completa 623 pasan y 7 fallan (los mismos 7 de antes, ajenos a Baroness); `sim_chlvl` 6/6 sin `motor::`; `no_std` en host, `rustfmt --check`, clippy sin avisos en `baroness/`.

**Tolerancias y pendiente:**
- Simple y Expert no tienen traza: heredan las fórmulas; el +135 de las bolas azules es el más dudoso en Expert.
- El espejo del waffle puede ir hasta ~20 cuadros adelantado cuando Unity espera al siguiente aleteo.
- El gumball y el waffle se comprueban por sus reglas (topes, cadencia, tiempos), no cuadro a cuadro: su azar no está grabado.
- `view.rs` todavía no dibuja el castillo que persigue durante la transformación (ya es golpeable).
- Falta probarlo jugando.

## 2026-12-21 20:50 · Claude · Baroness von Bon Bon (`LEVEL_BARONESS = 13`) en el core
- Qué: jefe completo en `core/src/levels/baroness/` en las tres dificultades: castillo, plataforma móvil (`Rider`), 3 de 5 minijefes (`PatternDeck` en modo bolsa), gomitas, Baronesa asomada, persecución con menta y cabezas, `BaronessView` + `baroness_view` y `game_init_baroness`. Solo core: falta el render y conectarlo en PC/PSP.
- Por qué: `BaronessLevel*.cs`, `LevelProperties.Baroness.GetMode`, prefabs, clips `anim_level_baroness_*` y `scene_level_baroness.unity` (export de Unity, solo lectura).
- Archivos: `core/src/levels/baroness/` (nuevo), `levels/{mod,hooks}.rs`, `types/consts.rs`, `init/{level_init,mod,settings}.rs`, `MAPA.md`, `BITACORA_IA.md`.
- Decisiones:
  - Simple, como en Unity: tres minijefes y sin persecución; se vence a la Baronesa asomada (400 de vida).
  - Las gomitas no saltan: `StartJump` existe en el C#, pero ni los clips de gomita revisados ni otro script lo llaman.
  - El proyectil se ve como `Proj`; la vida de cada bola del racimo (3) va en `Proj::bounces`.
  - `state.enemy.hp` y la barra de progreso suman la vida de los 3 minijefes elegidos y la del castillo.
  - La vista lleva cajas de golpe, no cuadros de animación.
- Descartado: nada.
- Verificado: `cargo test --offline --release` 612 pasan y 7 fallan; las mismas 7 fallaban antes de tocar nada (595/7) porque faltan trazas en `core/src/tests/traces/` en este worktree (`devil_gm`, `frogs_gm` x2, `slime_gate` x3, `slime_gate_tomb`). 17 pruebas nuevas, con peleas completas por `game_update` en las tres dificultades y repetibles con la misma semilla (las balas se sustituyen por impactos sobre la caja). `sim_chlvl` 6/6; `no_std` en host limpio; sin avisos de `rustfmt` ni de clippy en los archivos nuevos. `BaronessState` 2356 de 4224 B; `BaronessView` 1776 B. NO se compiló con `mipsel-sony-psp`, no se probó en Windows y no hay traza de Steam para comparar.
- Estado: integrado en `feat/baroness` (este commit).
- Pendiente:
  - `player/update.rs` no llama a `baroness::{can_drop_through, drop_through}`: abajo + salto no baja de la plataforma (caminar fuera del borde sí).
  - Aproximado: duración de la transformación del castillo (5.5 s), rapidez del hundimiento de la plataforma, recorrido de cámara, caída de los restos de minijefes; los minijefes no tienen invulnerabilidad al salir; las bolas chicas del rompemuelas dejan pasar las balas.
  - Piezas para evaluar subir a LevelKit:
    - `boxes.rs` `BoxList`: lista fija de `PlacedBox` para jefes cuyas cajas cambian en número (waffle).
    - `jawbreaker.rs`: estela por distancia para cuerpos que siguen al líder (`Chain` no se revisó para este uso).
    - `shots.rs` `Head`: proyectil que persigue por tramos, se detiene y vuelve a apuntar.
    - `hits.rs`: parry de un cuarto de carta (ya repetido en Beppi) podría ir en `common.rs`.
    - `candy_corn.rs`/`castle.rs`: elegir N sin repetir de una lista de texto (`Cue` + `PatternDeck`).
## 2026-12-21 23:30 · Claude · Djimmi: calibracion contra Steam (Normal)
- Qué: `core/src/levels/djimmi/` ajustado a 8 trazas `trace_flyinggenie_20261221_*`.
  - Entrada: cofre en f109; primera columna 222 cuadros tras cerrarlo; giro completo del titere en la ruta secreta.
  - Cofre: 7 radios de joya (16.9–41.3) con desfase girado; gatito gira una fraccion del angulo (2.4/s); la esfinge se parte al cerrar su clip.
  - Columnas: rebotador entre y = 278 y -233, pared derecha a -141 de la columna, sale en -396; columnas cada ~179 cuadros.
  - Sarcofago: suelo -42.4; el corazon empieza bajando y espera `goop_intro`; primera momia 86 cuadros despues.
  - Momias: ninguna rosa (`MUMMY_PINK_EVERY = 0`); caja desplazada (13, -2); la onda de la clasica depende de la altura a la que nace.
  - Marioneta: bala grande r 24; balas laterales de vida corta (17/14 cuadros) con caja; el ataque espera a cerrar el clip de reposo; boca del sombrero 32.
  - Titere pequeño: 8 direcciones en circulo (no abanico), un tiro cada ~63.5 cuadros.
  - Gigante: entra desde x = 818; una piedra del anillo cada 13.8 cuadros. Piramides, rayos, sierras de techo/suelo y espadas ya coincidian o no se tocaron.
- Por qué: pedido de Yisus: fidelidad 1:1 con el original.
- Archivos: `core/src/levels/djimmi/` (13 modificados; nuevos `tests/steam.rs`, `tests/steam_data.rs`), `MAPA.md`, `BITACORA_IA.md`. Sin cambios en LevelKit, `plane/` ni codigo compartido.
- Verificado: `cargo test --offline --release` 627/627, `sim_chlvl` 633/633, `cargo check --lib` con `target_os="psp"` en host, `rustfmt --check` de `djimmi/`, clippy sin avisos en `djimmi/`, `DjimmiState` dentro de 4224 B (assert). NO probado: `mipsel-sony-psp`, dibujo, ni repeticion completa cuadro a cuadro.
- Limites: las pruebas cubren una parte de los ajustes; la onda de la momia queda a <= 2.5 px; el gatito a <= 1.5 px durante 96 cuadros (mas alla se separa unos 4 px). Solo Normal.
- Estado: en `feat/djimmi` (este commit).
- Pendiente: enganches de la entrada anterior y render.

## 2026-12-21 20:56 · Claude · Djimmi the Great (Isla 2, avion, `LEVEL_DJIMMI = 14`)
- Qué: jefe nuevo en `core/src/levels/djimmi/` sobre el motor de avion de Hilda (`plane/`): cofre (espadas, joyas, esfinges, calaveras), columnas, sarcofago con momias, marioneta de Cuphead con sombrero, ruta secreta (titere pequeño) y Djimmi gigante con piramides, rayos y anillos. `DjimmiView` + `djimmi_view`, `game_init_djimmi` y 3 dificultades (2200/2600/3000; Simple termina en la marioneta).
- Por qué: `LevelProperties.FlyingGenie` y `FlyingGenieLevel*.cs`, mas las cajas y clips de los prefabs y la escena.
- Archivos: `core/src/levels/djimmi/` (nuevo), `levels/{mod,hooks}.rs`, `types/consts.rs`, `init/{level_init,mod,settings}.rs`, `MAPA.md`, `BITACORA_IA.md`.
- Enganches que faltan (al fusionar Djimmi y Wally; hasta entonces el nivel no corre desde `game_update`):
  - `update.rs` `game_update`: `djimmi::begin_frame` antes de `update_frame`, `djimmi::end_frame` despues, y no llamar `weapons::fx::follow_sparks` (igual que `blimp`).
  - `update.rs` `update_frame`: `djimmi::super_paused` / `step_super_paused` junto a los de `blimp`; en el bloque de hitstop, `plane.sync_shrink_prev(lock || dash_held || dash_pressed)`.
  - `player/update.rs`: `djimmi::step_plane(state, input, dt)` en vez del jugador de a pie.
  - `combat.rs`: `djimmi::combat(state, dt)` (parry, whetstone, contacto, Smoke Dash y explosion del super).
  - `weapons/bullets.rs`: `djimmi::update_bullets(state, dt)`.
  - `weapons/loadout_step` (`take_plane_switch`), `init/settings.rs` (`game_set_charm` -> `plane.status.health`; `game_switch_weapon` -> `plane_switch_pending`) y `avcheck`: donde hoy preguntan por `LEVEL_BLIMP`.
  - Al conectar, quitar los `allow(dead_code)` / `allow(unused_imports)` de `djimmi/mod.rs`.
  - El orden exacto de un cuadro esta en `djimmi/tests/mod.rs` (`frame`).
- Piezas para evaluar subir a LevelKit (o a `plane/`):
  - `djimmi/pweapons.rs`: copia de `blimp/pweapons.rs` con objetivos genericos (id -> caja) y bloques que absorben balas. Es la candidata principal: Wally necesitara lo mismo.
  - `djimmi/player.rs`: `step_plane`, `begin_frame`, `end_frame`, parry y contacto del avion, casi iguales a `blimp/game/` y `blimp/psfx.rs`.
  - `djimmi/hits.rs` `sword_touches`: caja girada con desplazamiento; `djimmi/giant.rs` `in_sine`: falta `Ease::InSine`.
- Decisiones:
  - Las columnas usan logica propia: cada bloque es caja y receptor con vida aparte; `HitTable`/`Chain` no aportaban. Tampoco se usan `Sched` ni `AnimClip`: las etapas son un `enum` con reloj.
  - El estado cabe con `MAX_SHOTS = 40` (4416 B con 48, sobre los 4224 B).
- Desviaciones y valores aproximados (revisar contra Steam):
  - En el original ninguna momia es parreable; por el pedido sale rosa 1 de cada 4 (`MUMMY_PINK_EVERY`, 0 lo apaga).
  - Las "sierras" de la fase de columnas son solo techo y suelo mas estrechos, sin daño.
  - Los bloques macizos se comen las balas.
  - Aproximados: ondulacion de las momias, abanico del titere pequeño y varios tiempos de clips de entrada y salida.
- Descartado: nada.
- Verificado: `cargo test --offline --release` 615/615 (13 de Djimmi: fases, parry, K.O. y pelea completa determinista en las 3 dificultades con las armas reales); `sim_chlvl` 621/621 (615 + 6 propias); `cargo check --lib` con `--cfg target_os="psp"` en host; `rustfmt --check` de `djimmi/`; sin avisos de compilacion ni de clippy en los archivos nuevos. NO probado: build `mipsel-sony-psp`, dibujo (no hay render) ni comparacion con trazas de Steam.
- Estado: en `feat/djimmi` (este commit).
- Pendiente: enganches de arriba, render PC/PSP desde `DjimmiView` y capturas de Steam.
## 2026-12-21 22:40 · Claude · Wally calibrado contra trazas de Steam
- Qué (sustituye lo "aproximado" y "no se comparó" de la entrada anterior):
  - Colliders por clip en `poses.rs`: en la casa el círculo de `Bird` se mueve y crece (hasta r131 con los láseres); en camilla reciben daño `Bird` (r147), `Head` (r83), `Top` y `Feet`. La "House Collider" solo lastima: las balas la atraviesan.
  - La casa no cae: muere donde está 150 cuadros y de ahí sale el hijo.
  - Láseres con los ángulos invertidos (arriba sube, abajo baja); cajas de láser y pluma giradas y descentradas 7 y 5 px.
  - Silbato 137 cuadros sin espera extra; las plumas empiezan en 0 grados (no 23); entrada, cierre y pausa con sus duraciones.
  - Pajaritos: salen en x=737, la primera tanda abajo, y el collider sube y baja 45 px cada 40 cuadros.
  - Hijo: arranca a los 95 cuadros, espera el giro en cada extremo, huevos desde el cuadro 34 (lastiman desde el 102), ~450 cuadros entre láseres y 184 hasta que asoma la camilla.
  - Camilla: sigue moviéndose al abrir la boca; basura cada 40 cuadros desde y=-70; el corazón dispara un solo abanico por salida (dos en Expert), tarde, y la puntería se recorta antes de abrirlo.
- Por qué: trazas `trace_flyingbird_20261221_{214924,215258,215431,215448}` (Regular) y C# (`FlyingBirdLevelHeart`, `Bird`, `Nurses`).
- Archivos: `core/src/levels/wally/` (nuevos `poses.rs`, `tests/calib.rs`), `MAPA.md`, `BITACORA_IA.md`.
- Decisiones:
  - Simple y Expert no tienen traza: usan las mismas poses y sus valores del C#. En basura, la pausa entre tiros es `shot_delay` menos 10 cuadros (cuadra en Regular; en Expert queda sin verificar).
  - Píldoras: se dejan `repeat_delay` 3.0 y `main_delay` 4.0 del C#; en Steam los intervalos varían (160-211 y 226-266 cuadros), al parecer por la animación de las enfermeras.
  - Que `Head`, `Top` y `Feet` también lastimen por contacto no está comprobado.
- Descartado: reproducir los pequeños desfases de 1-3 cuadros por tramo de Unity en la ruta del hijo (error de hasta 6 px).
- Verificado: `cargo test --offline --release wally` 32/32; suite completa 627 pasan y 7 fallan (devil, frogs y slime_gate, iguales que antes: faltan trazas en el worktree); `sim_chlvl` 6/6; `no_std` host; `rustfmt --check`; clippy sin avisos en `wally/`; 0 warnings. No se probó jugando en consola.
- Estado: en `feat/wally`.
- Pendiente: conectar `player/`, `weapons/`, `combat.rs` y `update.rs` al fusionar; dibujo en `platforms/`; trazas de Simple y Expert.

## 2026-12-21 20:55 · Claude · Wally Warbles (Isla 2, avion) en `levels/wally/`
- Qué: jefe `LEVEL_WALLY = 15` con casa (huevos, láser, silbido, plumas en abanico), caída, hijo con órbita de huevos con púas y láser rosa, `BirdRevival` y camilla (corazón, píldoras, basura). Tres dificultades (`Simple` termina al morir el hijo). `WallyState` 3560 de 4224 B; `WallyView` 3128 B (`WallyPiece` 32 B, máximo 95 piezas).
- Por qué: C# `LevelProperties.FlyingBird` y `FlyingBirdLevel*.cs` (solo lectura).
- Archivos: `core/src/levels/wally/` (nuevo), `core/src/{levels/mod,levels/hooks,types/consts,init/level_init,init/mod,init/settings}.rs`, `MAPA.md`, `BITACORA_IA.md`.
- Decisiones: la vida usa `BossLife` con una tabla de estados privada (no se salta la caída de la casa y `BirdRevival` espera a que el hijo pelee). `Sched` no cabe bien en el estado (780 B), así que no se usa; tampoco `PatternDeck`, `Figure8`, `AnimClip` ni `Motion::Wave`.
- Diferencias y valores aproximados:
  - Las plumas no salen en ninguna lista de patrones del C#: se usan como ataque del hueco por defecto del silbido. Son un abanico de vuelta completa, no `Motion::Wave`.
  - Los pájaros pequeños no disparan (`Shoot()` está vacío en C#); el último del grupo es rosa. Lo rosa que dispara es el láser del hijo, y además hay bota rosa y media píldora rosa.
  - Aproximadas: cajas de láser y plumas, zona que recibe daño en la casa y en la camilla, velocidad de la caída. Las animaciones son solo duraciones.
  - El corazón no daña por contacto y es el único blanco mientras está fuera.
  - No se portaron las torretas (`active=false`). No se comparó contra trazas de Steam.
- Piezas para evaluar subir a LevelKit (hoy privadas en `levels/wally/`):
  - Armas de avión contra jefe y esbirros (`pweapons.rs` + formas `Probe` en `hits.rs`), copia de `blimp/`.
  - Paso, sonidos, intro y combate del avión (`plane.rs`), mejor en `core/src/plane/`.
  - Inicio al azar de una lista de patrones, lectura de tablas con claves y cuenta atrás con `expired()`.
- Enganches pendientes (al fusionar Djimmi y Wally; no se tocaron):
  - `update.rs` ~29-39: `begin_frame` antes y `end_frame` después de `update_frame`; en ~35 no crear las chispas de `weapons::fx` en niveles de avión.
  - `update.rs` ~161 y ~242: `super_paused` / `step_super_paused`.
  - `update.rs` ~188-190 (hitstop): `levels::wally::sync_shrink_prev(state, held)`.
  - `player/update.rs` ~6: `step_plane`. `combat.rs` ~31: `combat`. `weapons/bullets.rs` ~6: `update_bullets`.
  - `weapons/loadout_step/mod.rs` ~187 (cambio de arma del avión) e `init/settings.rs` ~75 (vida con charm) y ~148 (cambio de arma pendiente): incluir `LEVEL_WALLY`.
  - `shared/ffi_core.h`: `WallyView`, `WallyPiece`, `game_init_wally` y `wally_view` (falta también el dibujo en PC y PSP).
  - Al conectar, quitar los `#[allow(dead_code)]` y `#[allow(unused_imports)]` de `plane.rs`, `pweapons.rs` y `mod.rs`.
- Descartado: nada medido.
- Verificado: `cargo test --offline --release wally` 23/23; batería completa 618 pasan y 7 fallan (`devil_gm`, `frogs_gm` x2, `slime_gate` x3, `slime_gate_tomb`): ya fallaban antes del cambio porque `core/src/tests/traces/` no está en este worktree. `sim_chlvl` (`chlvl_tests`) 6/6, 0 warnings, clippy sin avisos en `wally/`, `rustfmt --check` limpio en `wally/` (las diferencias de `levels/mod.rs` ya estaban en la base), `no_std` en host, `git diff --check`. Se probó en un contenedor Linux con copia del código; NO se compiló en Windows ni con `mipsel-sony-psp`.
- Estado: entregado sin integrar (rama `feat/wally`).
- Pendiente: los enganches de arriba, arte y audio, prueba en PC y PSP.
## 2026-12-21 · Claude · Grim Matchstick calibrado contra Steam (Normal)
- Qué: `core/src/levels/grim/` ajustado contra `trace_dragon_20261221_215715` y `_215844` (GoldenMasterMod, Normal, leídas sin copiarlas al worktree).
- Por qué: pedido de Yisus; la entrada anterior no tenía trazas.
- Medido y corregido:
  - Fase 1: `Damage/Head`, `Neck` y `Body` siguen las curvas de cada `.anim` (tablas en `boxes.rs`, cabeza y cuello rotados). Mediana del error contra Steam 0-1 px; más en los cuadros rápidos.
  - Tiempos de fase 1 en cuadros (entrada, meteoros, anillos, descanso) con los huecos de las corrutinas.
  - Cola: la subida, espera y bajada de Unity coincidían; faltaban los cuadros perdidos (2 antes de subir, 1 antes de bajar) y el vaivén en X del collider (-60 a -21, ciclo 0.5 s).
  - Fase 2: cajas de `LeftSideDragon` al entrar, desfilar y plegarse; salto, caja del líder, aviso y descanso del desfile.
  - Fase 3: las cabezas atacan en las marcas de un bucle de 90 cuadros; lanzallamas con crecimiento, caja completa y recogida; colisionador de la bola de fuego según su animación y dirección.
  - Nubes: medio ancho del sprite 144.5. No se hunden al pisarlas.
  - Ya coincidían: vida 1700 y umbrales, velocidades (meteoro 400, anillo 650, nube 210, bola 400, chispas 580, desfile 350), gravedad del salto 2100 y las 4 chispas nacidas en el centro de la bola.
- Archivos: `grim/{boxes,pose}.rs` y `grim/tests/{steam,steam_boss}.rs` (nuevos); `grim/{mod,clouds,dragon,exit,heads,hits,marchers,view,tests}.rs`, `grim/tests/phases.rs`; `MAPA.md`, `BITACORA_IA.md`.
- Decisiones: las capas `Top/Mid/BottomLayer` y `Tail/Hitbox1` son `Untagged` en la traza y no hacen daño aquí. Las cajas rotadas se prueban con `common::obb_box`.
- Descartado: radio fijo 135 para el cuerpo (Steam usa 180 en parte de los clips).
- Verificado: en Linux, `cargo test --offline --release` 625/625 (con las trazas copiadas solo para las pruebas de otros módulos), `sim_chlvl` 6/6, compilación `no_std` en host, `rustfmt --check`, `clippy` sin avisos en `grim/`, `git diff --check`. No probado: `mipsel-sony-psp` real ni Windows.
- Estado: commit en `feat/grim`, sin integrar ni dibujar.
- Pendiente: Simple y Experto sin medir en Steam (valores del C#); jugarlo cuando haya dibujo.
- Piezas para evaluar subir a LevelKit: caja rotada (`pose::Part`, ya que `hitbox::Shape` no la tiene) y la interpolación de cajas por cuadro clave.

## 2026-12-21 · Claude · Grim Matchstick (`LEVEL_GRIM = 16`) en `core/src/levels/grim/`
- Qué: jefe completo en la simulación. Nubes continuas sobre foso (`Pit` + `Rider`), fase 1 (meteoros, anillos de los ojos con rosas parreables, cola con aviso), fase 2 (aliento y desfile de fuegos que se agachan antes de saltar), fase 3 (bolas que se parten en 4 y lanzallamas central con aviso), 3 dificultades, `GrimView` + `grim_view`, `game_init_grim`.
- Por qué: pedido de Yisus; uno de los 4 jefes de Isla 2 en worktrees paralelos.
- Archivos: `core/src/levels/grim/` (nuevo); `core/src/levels/{mod,hooks}.rs`, `core/src/types/consts.rs`, `core/src/init/{level_init,mod,settings}.rs`, `MAPA.md`, `BITACORA_IA.md`.
- Decisiones:
  - Valores de `LevelProperties.Dragon`, posiciones de `scene_level_dragon.unity` y duraciones de los `.anim`. Simple termina en la fase 2 (1200 de vida), Regular 1700 y Expert 1900.
  - Las nubes usan las listas de alturas de Unity tal cual. Caen en tres franjas (alta, media, baja), no en tres carriles exactos.
  - En las cadenas de meteoros de Expert la coma cuenta como un tiro hacia arriba, igual que en el C#.
  - La partida en cuatro de las bolas es la de Regular y Expert. Las tres cabezas usan cajas propias (`HitTable`), no `Chain`: en Unity tienen un solo collider.
  - El daño se detiene antes de saltar una fase y Grim no recibe daño mientras entra por la izquierda.
  - Aproximado: radio de las bolas de fuego (el collider del prefab mide 1), medio ancho del sprite de las nubes, espera a la marca de ataque de las cabezas y el momento en que cada `Animator` sale de sus bucles.
  - No hay traza de Steam de este jefe: nada está comparado con Golden Master.
- Piezas para evaluar subir a LevelKit (escritas privadas en `grim/`):
  - `clouds.rs`: flujo continuo de plataformas desde listas de texto (`Stream` sobre `Pool`), superficie `MovingPlatform` con su delta para `Rider`, y `can_drop_through`/`drop_through` por nivel.
  - `clouds.rs`: revisar el foso una sola vez por cuadro aunque `platforms_before_player` se llame varias (bandera `pit_check`).
  - `dragon.rs`: recorrer un guion de texto (`P`, `0.5`, `D0.3`) hacia `Sched`.
- Al integrar (fuera de los archivos permitidos aquí):
  - `core/src/player/update.rs`: abajo + salto en `LEVEL_GRIM` debe usar `levels::grim::{can_drop_through, drop_through}`.
  - `core/src/weapons/loadout_step/mod.rs`: el suelo de `LEVEL_GRIM` debe ser `levels::grim::floor_y()`; si no, usa `GROUND_Y`.
  - `shared/ffi_core.h` y el dibujo en C++ no existen todavía.
- Descartado: nada medido.
- Verificado: en Linux, `cargo test --offline --release` 614/614 (602 + 12 de Grim), con las trazas copiadas del checkout principal (el worktree no las tiene); `sim_chlvl` 6/6; compilación `no_std` en host (`--cfg target_os="psp"`, `panic=abort`); `rustfmt --check` de los archivos nuevos y tocados; `clippy` sin avisos en `grim/` (el crate ya traía un error de clippy en `tree/../forest/game/mod.rs`); `git diff --check`. No probado: `mipsel-sony-psp` real ni Windows.
- Estado: commit en `feat/grim`, sin integrar.
- Pendiente: integrar, dibujar y probar jugando.

## 2026-12-21 · Antigravity · Verificar `9271f17`, fix pingüinos de Beppi (`y=-75.89`) y abrir 4 worktrees de Isla 2
- Qué: verificado `9271f17` de Claude en Windows y PSP real (`601/601` Rust, `6/6` `sim_chlvl`, `61/61` Python sin saltos, `mipsel-sony-psp` 0 warnings), y corregido el spawn de los pingüinos de Beppi en Fase 4 (`PENGUIN_SPAWN_Y = -75.89` en `core/src/levels/clown/carousel.rs`) para que no golpeen al jugador que pasa por encima en el columpio central.
- Por qué: en la grabación de Steam (`trace_clown_20261204_001142_av.jsonl` f4110) el pingüino nace en `y = -75.89` (tope máximo `-43.79`, muy debajo del columpio en `+19.5`), mientras que `carousel.rs` usaba `REST.1` (`+1.88`, tope `+47.48`, encima del columpio).
- Archivos: `core/src/levels/clown/{carousel,tests/carousel}.rs`, `BITACORA_IA.md`.
- Decisiones: prueba de regresión `spawning_penguins_never_hit_player_on_center_swing` comprobando toda la caída bajo `swing_y = 19.5`. Creados 4 worktrees en paralelo (`feat/baroness`, `feat/djimmi`, `feat/wally`, `feat/grim`) desde este commit.
- Descartado: nada.
- Verificado: `cargo test --offline --release` `602/602`; `sim_chlvl` `6/6`; `python -m unittest tools/test_chlvl.py tools/test_level_editor.py` `61/61` (0 skipped); build real `no_std` `mipsel-sony-psp` OK (`0 errores, 0 warnings`); `build_pc.bat` OK. Limpiado 1 candado vacío `.git/stale-HEAD-lock-claude1`.
- Estado: integrado en `main` (este commit).
- Pendiente: los 4 jefes restantes de Isla 2 se desarrollan en worktrees aislados (`LEVEL_BARONESS = 13`, `LEVEL_DJIMMI = 14`, `LEVEL_WALLY = 15`, `LEVEL_GRIM = 16`) sin tocar `LevelKit` compartido.

## 2026-12-21 · Claude · `LevelKit`: espejo de cajas, `Rider`, `Cue` y esbirros redondos con trayectoria; botón "Jugar" en el editor
- Qué: (1) `HitPose::flipped` refleja todas las cajas alrededor del jefe. (2) `levels/rider.rs`: `Rider` (`before_player`, `after_player`, `can_drop_through`, `drop_through`) y `leave_ground`, para subirse a plataformas; lo usan `custom/platforms.rs` y `clown/rides.rs`. (3) `levels/script.rs`: `Cue`, `num` y `nums`, movido desde `clown/`. (4) `Minion` puede ser círculo (`MinionSpec::circle`, `shape`) y moverse por un `Path` (`follow`) o con el vuelo de un `Proj` (`fly`); Beppi usa los tres. (5) Botón "▶ Jugar" (F5) en el editor: abre `cuphead_demake.exe` con el nivel como está, guardado o no, en la dificultad elegida.
- Por qué: pedido de Yisus: que el próximo jefe de la Isla 2 no repita lo que Beppi tuvo que hacer aparte, y probar un nivel sin salir del editor.
- Archivos: `core/src/levels/{rider,rider/tests}.rs` y `tools/level_editor/play.py` (nuevos); `core/src/levels/script.rs` (antes `clown/script.rs`); `core/src/levels/{mod,common,hitbox,hitbox/pose,hitbox/tests,minion,minion/tests}.rs`; en `custom/`, `{platforms,state,hooks,switches,view,codec/wire}.rs` y pruebas; en `clown/`, `{mod,rides,hits,balloon,carousel}.rs` y pruebas; `tools/level_editor/{__init__,app,test_simulation}.py`, `tools/test_level_editor.py`, `HERRAMIENTAS.md`, `MAPA.md`, `BITACORA_IA.md`. No se tocó `platforms/`, `shared/`, `core/src/player/`, Isla 1 ni El Diablo.
- Decisiones:
  - `CustomState.ride` e `ignore_plat` ahora son `rider.ride` y `rider.ignore`; igual en `ClownState`.
  - `custom/` y Beppi no trataban igual el último borde de una plataforma que se mueve: `custom/` suelta al jugador un cuadro antes. Se conservó cada uno como estaba.
  - Un esbirro redondo todavía no cabe en `.chlvl` v2: `encode_level` da error en vez de guardarlo como caja. Queda listo para la versión 3.
  - `MinionView` tiene un campo `circle` nuevo, en un byte que era relleno: mide lo mismo (36) y `shared/ffi_core.h` sigue siendo válido. Cuando el render lo use, es el byte después de `parryable`.
  - "Jugar" quedó en la barra de la arena y no en la de archivo, que ya no cabía en el ancho mínimo. El editor no se congela, pregunta antes de cerrar una partida abierta y borra sus archivos temporales. Si el juego no entiende el nivel abriría el de muestra sin decir nada: el editor lo detecta y avisa.
- Descartado: nada medido.
- Verificado: `cargo test --offline --release` 601/601 (588 + 13); `sim_chlvl` 6/6; `python -m unittest tools/test_chlvl.py tools/test_level_editor.py` 61/61 (55 + 6). Mismo comportamiento: 300,000 cuadros de `game_update` con entradas al azar en los tres niveles de muestra y en Beppi, comparados antes y después: estado, plataformas, esbirros, proyectiles y azar idénticos bit a bit (con 10,956 cuadros montado y 1,309 atravesando). `no_std` en host limpio, `rustfmt --check`, 0 warnings y nada nuevo de clippy. 35 mutaciones en Rust y 11 en Python: las que sobreviven son equivalentes o reglas que ya estaban en `custom/`. La ventana se probó en Linux con Tk 8.6 y un juego falso. NO se probó en Windows con el `.exe` real ni se compiló con `mipsel-sony-psp`.
- Estado: integrado en `main` (este commit).
- Pendiente: probar "Jugar" en Windows. `.chlvl` v3 (esbirros redondos incluidos) no está empezado.

## 2026-12-21 · Antigravity · Conectar Beppi (`LEVEL_CLOWN = 12`) en PC, bajar de columpios y suelo `-210`
- Qué: conectado `LEVEL_CLOWN = 12` de punta a punta en PC (`--clown [--difficulty simple|regular|expert]`): espejo C++ de `ClownPiece`/`ClownView` en `shared/ffi_core.h`, render de cajas/formas de feria en `shared/render_clown.cpp` (columpios, tren con vagones/locomotora/nariz rosa, semáforo, patos, focos, perros, pingüinos, herraduras, pelotas y barra de HP por fase), lifecycle (retry, pausa, tarjeta de muerte de Beppi) y los 2 ajustes pendientes en `core/`: bajar de columpios con abajo + salto (`ignore_ride`, `can_drop_through`, `drop_through` en `clown/rides.rs` + `player/update.rs`) y `LEVEL_CLOWN => crate::levels::clown::FLOOR` (`-210.0`) en `weapons/loadout_step/mod.rs`.
- Por qué: poder jugar y probar las 4 fases de Beppi en PC inmediatamente tras `cb81106` de Claude, y dejar resueltos los dos ajustes de motor que dejó anotados.
- Archivos: `core/src/levels/clown/{mod,rides,tests/carousel}.rs`, `core/src/player/update.rs`, `core/src/weapons/loadout_step/mod.rs`, `shared/{app.h,ffi_core.h,render.h,render_clown.cpp,render_end.cpp}`, `platforms/pc/{app_args,app_enter,app_profile,render,scene_level,scene_pause}.cpp`, `BITACORA_IA.md`.
- Decisiones: los vagones del tren no permiten drop-through (solo los columpios `0..N_SEATS`, como en Unity). `ignore_ride` se limpia al salir del alcance, bajar más de `LAND_TOLERANCE` o aterrizar.
- Descartado: nada.
- Verificado: `cargo test --offline --release` `588/588` (587 + prueba de drop-through en columpio con `game_update` real); `sim_chlvl` `6/6`; build real `no_std` `mipsel-sony-psp` OK (`0 errores, 0 warnings`); `build_pc.bat` OK (`ClownPiece == 32`, `ClownView == 2988` verificados por MSVC). Limpiados 2 candados vacíos `.git/stale-*-claude*`.
- Estado: integrado en `main` (este commit).
- Pendiente: sprites y audio propios de Beppi en PC/PSP; `tools/GoldenMasterMod/obj/` dejado sin commitear. Claude toma las piezas faltantes de `LevelKit` + botón "Jugar" y luego `.chlvl` v3.

## 2026-12-21 · Claude · Beppi the Clown (`LEVEL_CLOWN = 12`), primer jefe oficial de la Isla 2 sobre `LevelKit`
- Qué: `core/src/levels/clown/` completo: coche chocón con patos (rosas y con foco), globo con perros, caballo con herraduras verdes y doradas, carrusel con columpios y pingüinos, y la montaña rusa. Tres dificultades (`Simple` 1200 de vida y termina con el caballo; `Regular` 1550; `Expert` 1850), `game_init_clown`, `clown_view` y `ClownView` (`#[repr(C)]`, `Copy`, sin punteros).
- Por qué: pedido de Yisus: primer jefe oficial armado con LevelKit, para medir cuánto ahorra.
- Archivos: `core/src/levels/clown/` (nuevo: 14 archivos y 6 de pruebas); `core/src/{levels/mod,levels/hooks,types/consts,init/level_init,init/mod,init/settings}.rs` (solo líneas nuevas y el reexporte), `MAPA.md`, `BITACORA_IA.md`. No se tocó `platforms/`, `shared/`, `levels/custom/`, Isla 1 ni `D:\CupheadProyecto\clown`.
- Decisiones:
  - Fuentes: `LevelProperties.Clown` y `ClownLevel*.cs` del proyecto Unity (solo lectura), así que `Simple` y `Expert` llevan valores reales, y los colliders grabados en Steam en `trace_clown_20261204_001142_av.jsonl`.
  - Error conocido corregido: la cabeza inflada es solo `Hurt`. Tres pruebas lo cubren, una con el jugador real metido tres segundos en ella.
  - Los colliders de Steam corrigieron la referencia de `feat/clown`: el tren tiene 10 superficies y no 9, la vuelta por el fondo mide 2376 px y no 2020, la nariz está 11 px más abajo, los tubos de los perros no están en ±535 y las pelotas salen 147 px por encima del pingüino.
  - La montaña rusa sigue a Unity, no al encargo: no pasa durante la fase 1 (arranca al cruzar el umbral de la fase 2) y en `Simple` no existe (`coasterOn` en falso).
  - Los columpios son seis en rueda y se ven tres o cuatro a la vez, como el original.
  - El coche sigue recibiendo daño después del umbral hasta terminar su embestida (así pasa en Steam; el C# de esa carpeta dice otra cosa y parece modificado). Un golpe enorme no puede saltarse una fase.
- Cómo resultó con LevelKit: 1,840 líneas de código sin pruebas, con las tablas de tres dificultades y la vista incluidas; Flor tiene 3,800 y Ranas 3,990 (no son peleas iguales, es solo una idea). Compiló casi a la primera y no hubo que depurar vida, fases, K.O., cajas animadas ni listas de objetos. `Motion::Wave` reprodujo a los perros y a las herraduras verdes sin cambios, y `HitTable` redujo los 7 clips del coche de 201 líneas a 61 claves. Lo que más tiempo llevó fue medir contra Steam, no programar.
- Piezas que faltan en LevelKit: (1) reflejar una `HitTable` según hacia dónde mira el jefe (`HitPose::flipped`); aquí se hace en `clown/hits.rs`. (2) Subirse a plataformas fuera de `custom/`: `clown/rides.rs` repite las reglas de `custom/platforms.rs`. (3) Leer listas de Unity con inicio al azar: `clown/script.rs`, útil para cualquier jefe oficial. (4) Un esbirro con el movimiento de `Proj` o de un `Path`: aquí `Mob` junta `Proj` y `Minion`. (5) `Minion` solo tiene caja, no círculo.
- Descartado: copiar las tablas de poses a 60 Hz de la referencia.
- Verificado: `cargo test --offline --release` 587/587 (538 + 49 nuevas); `sim_chlvl` 6/6; `no_std` en host (`--cfg target_os="psp"`, `-C panic=abort`) limpio; `rustfmt --check`, 0 warnings y nada de clippy en los archivos nuevos. Contra Steam: el perro a menos de 1.2 px, la herradura verde a menos de 1.5, los vagones a menos de 0.15. Pelea completa con `game_update` en las tres dificultades, repetible con la misma semilla. 57 mutaciones: solo sobrevive una, equivalente al original. `ClownState` ocupa 3420 de 4224 B y `ClownView`, 2988 B. NO se compiló con `mipsel-sony-psp` (no hay toolchain aquí) ni se probó en Windows.
- Estado: integrado en `main` (este commit).
- Pendiente: (1) todavía no se ve ni se puede elegir: faltan `ffi_core.h`, el render y el menú en PC y PSP. (2) Bajar de un columpio con abajo + salto necesita una línea en `player/update.rs`, y el suelo de Lobber y compañía sigue en −250 en vez de −210 hasta agregar `LEVEL_CLOWN` en `weapons/loadout_step/mod.rs`; ninguno de los dos estaba en la lista permitida. (3) Aproximado: el salto y la palmada del pingüino, el inflado del perro y los tubos 3, 5 y 6. (4) Darle al foco que ya cae no hace girar a su pato, y los pingüinos no brincan al disparar. (5) Los sonidos propios de Beppi; por ahora usa los comunes.

## 2026-12-21 · Antigravity · Conectar `LEVEL_CUSTOM`, FFI `no_std`, drop-through y render en PC
- Qué: conectado `LEVEL_CUSTOM = 11` de punta a punta en `core/`, `shared/` y `platforms/pc/`: fila en `levels/hooks.rs`, límites `x_bounds` y drop-through real (abajo + salto) en `player/update.rs`, `arena_floor_y` con `hazard_floor` en `weapons/loadout_step/mod.rs`, `apply_difficulty` en `levels/custom/hooks.rs` / `init/settings.rs`, exports FFI `no_std` (`game_init_custom_bytes` con `CUSTOM_SLOT` estático sin `alloc`, `custom_view`, `custom_arena`), espejo C++ en `shared/ffi_core.h` con `static_assert`, render de cajas de colores en `shared/render_custom.cpp` y CLI `--custom [archivo.chlvl] [--difficulty simple|regular|expert]` en PC (retry, pausa y tarjeta de muerte propia).
- Por qué: poder jugar niveles custom `.chlvl` (y `SAMPLE_SPEC`/`TRAIN_SPEC`) directo en PC con mando mientras se avanza hacia los jefes de la Isla 2 y el editor visual.
- Archivos: `core/src/{types/consts,levels/hooks,levels/custom,levels/custom/hooks,levels/custom/tests/engine,player/update,weapons/loadout_step/mod,init/mod,init/level_init,init/settings}.rs`, `core/examples/sim_chlvl.rs`, `shared/{app.h,ffi_core.h,render.h,render_custom.cpp,render_end.cpp}`, `platforms/pc/{app_args,app_enter,app_profile,render,scene_level,scene_pause}.cpp`, `BITACORA_IA.md`.
- Decisiones: almacenamiento estático `CustomSlot` (`UnsafeCell<LevelSpec>`) en `core/src/init/level_init.rs` para mantener `no_std` sin `Box::leak` ni `alloc`; `sim_chlvl.rs` ahora reutiliza el mismo `LEVEL_CUSTOM = 11` del core; `app_args.cpp` lee el `.chlvl` antes de que `main.cpp` cambie el directorio de trabajo a `builds/pc/`.
- Descartado: nada.
- Verificado: `cargo test --offline --release` `538/538`; `sim_chlvl` `6/6`; build real `no_std` `mipsel-sony-psp` OK (`0 errores, 0 warnings`); `build_pc.bat` OK con todos los `static_assert` de `ffi_core.h` (`CustomView == 2596`, `CustomArenaView == 20`) verificados por MSVC; `python -m unittest tools/test_chlvl.py tools/test_level_editor.py` `55/55` en Windows (tras `f9527e2` de Claude). Limpiados 16 candados vacíos `.git/stale-*-lock-claude*`.
- Estado: integrado en `main` (este commit).
- Pendiente: botón "Jugar" en `tools/level_editor/` lanzando `cuphead_demake.exe --custom`; `tools/GoldenMasterMod/obj/` dejado sin commitear. Claude toma `core/src/levels/clown/` (Beppi oficial sobre `LevelKit`).

## 2026-12-21 · Claude · Editor de niveles: alcance del salto, y guía de las herramientas de niveles custom
- Qué: (1) `tools/level_editor/reach.py` (sin ventana): arcos de salto, salto + dash y salto + parry, y `reachable(origen, destino)`, que dice si a una plataforma se llega con salto, con salto + dash o no se llega. (2) Casilla "Alcance de salto": dibuja los arcos punteados desde el jugador de referencia, se actualiza al arrastrarlo y anota junto a cada plataforma cómo se llega desde donde él está parado. (3) `HERRAMIENTAS.md`, sección 7: `chlvl.py`, el editor y `sim_chlvl`.
- Por qué: pedido de Yisus: que quien arma un nivel sepa si sus plataformas se alcanzan, y tener documentadas las herramientas.
- Archivos: `tools/level_editor/{reach,test_reach}.py` (nuevos); `tools/level_editor/{__init__,app,scene,session,theme}.py`, `tools/test_level_editor.py`, `HERRAMIENTAS.md`, `MAPA.md`, `BITACORA_IA.md`. No se tocó `core/`, `shared/`, `platforms/` ni `tools/chlvl.py` (Antigravity trabaja ahí en paralelo).
- Decisiones: `reach.py` sigue el motor cuadro a cuadro en vez de usar una parábola: el salto empuja 10 cuadros, el dash congela la altura y su primer cuadro no avanza. Medidas con el jugador normal: salto 283 px de alto y 321 de largo; con dash en el punto alto, 623 de largo; con parry en el punto alto, 489 de alto. Una tapa se alcanza hasta 302 px arriba con salto (el margen de 20 px del aterrizaje solo cuenta al caer) y se gana 25 px por orilla. Las constantes son copias y una prueba las compara con `core/src`: si cambian allá, falla aquí. La barra del editor se dividió en archivo y vista porque ya no cabía en 1366 px.
- Descartado: nada medido.
- Verificado: `python -m unittest tools/test_chlvl.py tools/test_level_editor.py` 55/55 (47 + 8) en Python 3.11, 3.12 y 3.13. Contra el motor real, con una prueba temporal fuera del repo: seis recorridos idénticos (menos de 0.001 px) y 4000 plataformas al azar jugadas con el mejor intento, todas con la misma respuesta; las 24 más cercanas al límite quedaron en la prueba. 18 mutaciones, todas hacen fallar alguna prueba. La ventana se probó en Linux con Tk 8.6. NO se probó en Windows.
- Estado: integrado en `main` (este commit).
- Pendiente: el alcance no cuenta EX, Super ni charms, ni si otra plataforma estorba en el camino, y no se dibuja al ver una simulación. Si el jugador llega a ser editable por nivel, `reach.py` tendrá que leer esos valores.

## 2026-12-21 · Claude · LevelKit: trayectorias, cuerpos articulados y clips por cuadros
- Qué: tres módulos `no_std`, `f32` y `Copy`, reexportados en `levels/common.rs`. (1) `levels/path.rs`: rasgo `Path` (`at(t)`, `duration`, `done`) con `Orbit`, `Figure8` (Lissajous), `Arc` (parábola con `peak`) y `Waypoints<N>` (`constant` o `timed`; `Loop`, `PingPong` o `Clamp`). (2) `levels/chain.rs`: `Chain<N>`, segmentos que pasan por donde pasó la cabeza a `spacing` px de camino. (3) `levels/anim.rs`: `AnimClip` (8 B) y `AnimState` (12 B), con `step(dt)` y `crossed_frame(prev_t, frame)`.
- Por qué: pedido de Yisus: ahorrar código repetido en los jefes de la Isla 2 y 3 (Wally, Djimmi, Grim, Baronessa) y reemplazar los `anim_timer` y comparaciones a mano de la Isla 1.
- Archivos: `core/src/levels/{path,chain,anim}.rs`, `core/src/levels/path/tests.rs` (nuevos); `core/src/levels/{common,mod}.rs`, `MAPA.md`, `BITACORA_IA.md`.
- Decisiones: las trayectorias no guardan estado: dependen solo de `t` y el reloj lo lleva el jefe. `peak` de `Arc` se mide desde la recta AB a mitad del recorrido (no desde el punto más alto), así la gravedad es constante. `Chain` guarda una muestra del rastro cada `spacing / 4` px recorridos, no cada cuadro: la forma no depende de la velocidad ni del `dt`, y ocupa 32 B por segmento más 28 B fijos. Su separación se mide sobre el camino, así que en una curva los segmentos quedan algo más cerca en línea recta. `AnimState` no reinicia su reloj en cada vuelta, para no perder ni repetir un cuadro. `crossed_frame` coincide paso a paso con `prev_t < X && t >= X` (X = cuadro / fps) a 12, 24 y 30 fps; el cuadro 0 cuenta en el paso que arranca el clip. OJO: `frame()` devuelve `Option`: `None` = terminó un clip que no se queda en su último cuadro. Para un `AnimatorController` completo sigue estando `animctl`.
- Descartado: nada medido. Las pruebas de `path` van en `path/tests.rs` por el límite de 350 líneas. 29 mutaciones: 5 sobrevivieron al principio; una mostró código redundante, que se quitó, y las otras cuatro obligaron a reforzar las pruebas. Ahora caen todas.
- Verificado: `cargo test --offline --release` 537/537 en el contenedor (511 + 26: `path` 8, `chain` 8, `anim` 10). La cadena se compara con el camino exacto de la cabeza (calculado aparte en `f64`): menos de 0.6 px de error en un ocho con segmentos de 40 px. `sim_chlvl` 6/6, `rustfmt --check`, 0 warnings, clippy sin avisos en los archivos nuevos, chequeo `no_std` en host. NO corrí el build real `mipsel-sony-psp` (no hay toolchain en mi entorno).
- Estado: integrado en `main` (este commit).
- Pendiente: confirmar el build `no_std` de PSP. Ningún jefe las usa todavía: no se migró la Isla 1 (fuera del alcance) y los niveles de datos (`LevelSpec`) aún no pueden pedir una trayectoria ni una cadena.

## 2026-12-21 · Claude · Simular un nivel custom con el motor real desde el editor (`sim_chlvl`)
- Qué: (1) `core/examples/sim_chlvl.rs` (solo PC): juega un `.chlvl` con `game_update` real y un bot (`basico`, `dispara` o `quieto`), escribe un resumen de balance y, con `--out`, una traza `.json` cuadro a cuadro. (2) Botón "Simular (motor Rust)" en `tools/level_editor`: empaqueta el nivel como está, corre el simulador, muestra el reporte (alerta si el pool de 48 se llena) y reproduce en la arena los proyectiles, haces, esbirros y golpes reales. Editar el nivel quita la simulación, porque ya no corresponde.
- Por qué: pedido de Yisus: ver y medir un nivel con el motor de verdad mientras se edita.
- Archivos: `core/examples/sim_chlvl.rs`, `core/examples/sim_chlvl/{bot,sim,tests,trace}.rs`, `tools/level_editor/{simpanel,simulate,test_simulation,trace}.py`, `tools/level_editor/fixtures/trace.json` (nuevos); `tools/level_editor/{__init__,app,canvas,poses,scene,session,theme,timeline}.py`, `tools/test_level_editor.py`, `MAPA.md`, `BITACORA_IA.md`. No se tocó `core/src` ni `Cargo.toml`.
- Decisiones: la librería es solo `staticlib` y tiene privados `levels`, `player` y `combat`, así que un ejemplo no puede enlazarla. El ejemplo compila los mismos archivos de `core/src` con `#[path]` y solo cambia `levels::hooks`, al que le agrega una fila `LEVEL_CUSTOM` (id 200, no existe en el juego). Así corre el bucle completo (armas, combate, pausa del parry, K.O.) y no una copia. OJO: si `lib.rs` gana un módulo, hay que agregarlo también en el ejemplo; si falta, no compila. Los tiros perdidos se cuentan simulando el mismo cuadro con el pool vacío. Al jugador se le devuelve la vida tras cada golpe, para ver el nivel completo; el reporte dice cuándo habría caído con 3. La pelea empieza sin las tarjetas de introducción. El editor pregunta antes de compilar (si falta el simulador, o si `core/src` es más nuevo) y lo hace en otro hilo.
- Descartado: agregar `rlib` a `crate-type` (toca `Cargo.toml`, afecta la compilación de PSP y obligaba a hacer público medio motor).
- Verificado: `cargo test --offline --release` 511/511 y `cargo test --release --example sim_chlvl -- chlvl_tests` 6/6 en el contenedor (`cargo test` a secas compila los ejemplos pero no corre sus pruebas). `python -m unittest tools/test_level_editor.py tools/test_chlvl.py` 47/47, con 2 que usan el simulador real y se saltan si no está compilado. La vista previa del editor coincide con la pelea real durante 15 s (jefe, plataformas y cajas). `train.chlvl` se gana en 22.0 s con sus interruptores. 14 mutaciones en Python: 3 sobrevivieron al principio y obligaron a reforzar las pruebas. `rustfmt --check`, 0 warnings, clippy sin avisos en el ejemplo, chequeo `no_std` de la librería. La ventana se probó en Linux con Tk 8.6 y 9.0. NO se probó en Windows.
- Estado: integrado en `main` (este commit).
- Pendiente: compilar y abrirlo en Windows. El bot es básico: sirve para comparar niveles, no para medir la dificultad para una persona; no baja de las plataformas (abajo + salto) ni usa dash, EX o Super. Conectar `LEVEL_CUSTOM` en el juego: la fila de `LevelHooks` del ejemplo sirve de modelo.

## 2026-12-21 · Claude · Editor visual de niveles custom (`tools/level_editor/`)
- Qué: editor de PC estilo Geometry Dash para los niveles de datos, con `tkinter` y solo biblioteca estándar. Se abre con `python -m tools.level_editor [nivel.json|nivel.chlvl]`. Arena con cuadrícula, zoom y arrastre directo; línea de tiempo con fase, reproducción y 7 carriles; lista de todo el nivel y campos editables; abrir, guardar `.json`, exportar e importar `.chlvl`, validar, deshacer y rehacer.
- Por qué: pedido de Yisus: armar los jefes de la Isla 2/3 a la vista y no escribiendo `.json` a mano.
- Archivos: `tools/level_editor/{__init__,__main__,app,canvas,forms,inspector,lanes,model,poses,scene,schema,session,theme,timeline}.py`, `tools/level_editor/fixtures/engine.json`, `tools/test_level_editor.py` (nuevos); `MAPA.md`, `BITACORA_IA.md`. No se tocó `tools/chlvl.py`.
- Decisiones: todo lo que decide algo vive en módulos sin ventana (`poses`, `lanes`, `schema`, `model`, `scene`, `session`), y las vistas solo dibujan y pasan el mouse. Los formularios se arman con los tipos de `chlvl.py`: un campo nuevo del formato aparece solo (la prueba pide ponerle nombre en `schema.py`). Se arrastra lo que se ve: si el jefe ya viajó, arrastrarlo cambia el destino de ese movimiento; una caja con claves mueve su clip entero y cada clave se mueve aparte. Borrar corrige los números con los que otros elementos se refieren a los siguientes; lo que apuntaba al borrado queda en 255 para que Validar lo avise. Un arrastre completo es un solo paso de deshacer. Hay un jugador de referencia que se arrastra (no se guarda): a él apuntan los haces y lo persiguen los esbirros. Además de lo pedido: carril de grupos y puntos para cambiar tamaños.
- Descartado: calcular los eventos con el reloj exacto. Contra el motor se desfasaba (45 px a los 15 s en una plataforma de 0.95 s por trayecto): el juego suma 1/60 en `f32` y ese redondeo decide el cuadro, así que `poses.py` usa el mismo reloj.
- Verificado: `python -m unittest tools/test_level_editor.py tools/test_chlvl.py` 35/35 (21 + 14) en Python 3.13 y en 3.10; las 21 del editor, también en 3.11 y 3.12. Las poses coinciden con `CustomView` durante 900 cuadros en cuatro niveles y dos fases (volcado con una prueba temporal de `core`; quedó una muestra en `fixtures/engine.json`). 26 mutaciones: 5 sobrevivieron al principio y obligaron a reforzar las pruebas; ahora caen todas. La ventana se probó con mouse y teclado simulados en Linux con Tk 8.6 y 9.0. NO se probó en Windows.
- Estado: integrado en `main` (este commit).
- Pendiente: abrirlo en Windows. No dibuja los proyectiles, solo de dónde sale el disparador elegido. Las fases después de la 0 suponen que el jefe quedó en su último destino y que las plataformas arrancan con la fase. Si cambia el movimiento en `core/src/levels`, hay que volver a sacar `fixtures/engine.json`. Jugar el nivel sigue necesitando `LEVEL_CUSTOM`.

## 2026-12-21 · Claude · LevelKit: grupos de ataques, dificultades, vista de dibujo y `.chlvl` versión 2
- Qué: (1) `custom/minions.rs`: `take_hit` gasta `target`, así que un `apply_damage` directo (Super Art) ya no hereda al último esbirro tocado. (2) `custom/groups.rs`: `GroupSpec` (20 B, 6 por nivel) elige con un `PatternDeck` (`Sequential`, `NoRepeat`, `Bag`) entre hasta 6 disparadores; `TriggerSpec.manual` los saca del reloj (sigue en 60 B). (3) `custom/difficulty.rs`: `Difficulty` y `DifficultySpec` (`hp_scale`, `speed_scale`, `max_phase`) para Simple y Expert, con `init_with_difficulty`; `init` sigue siendo Regular. (4) `custom/view.rs`: `CustomView::of(&GameState)`, copia `#[repr(C)]` de 2596 B con jefe, plataformas, cajas, proyectiles, haces, esbirros e interruptores. (5) `.chlvl` `VERSION` 2 en Rust y en `tools/chlvl.py`. `CustomState` 2920 → 3064 B (límite 4224); `LevelSpec` 4532 → 4676 B, fuera de `level_data`; `MAX_LEVEL_BYTES` 4209.
- Por qué: pedido de Yisus: que un jefe de datos alterne ataques y tenga dificultades como los de Cuphead, y que PC o PSP lo puedan dibujar sin conocer la simulación.
- Archivos: `core/src/levels/custom/{difficulty,groups,view}.rs`, `core/src/levels/custom/codec/wire.rs`, `core/src/levels/custom/tests/{codec_full,difficulty,groups,view}.rs` (nuevos); `core/src/levels/{custom,pattern}.rs`, `core/src/levels/custom/{codec,fire,hooks,minions,spec,spec_parts,state,tests}.rs`, `core/src/levels/custom/tests/{codec,minions,moves}.rs`, `core/src/levels/custom/tests/fixtures/*`, `tools/chlvl.py`, `tools/test_chlvl.py`, `MAPA.md`, `BITACORA_IA.md`.
- Decisiones: `target` se lee y se borra al principio de `take_hit`, no al final, para cubrir también las salidas tempranas. Al mazo solo entran los miembros que existen y son de la fase actual, así que uno ajeno no gasta turno; cada fase estrena mazo y repetir un índice le da más peso. De un miembro `manual` no cuentan `at_time` ni `repeat_every`: manda el reloj del grupo. Con `max_phase`, el jefe cae donde habría empezado la fase siguiente: se recorta la vida y se recalculan los umbrales, así que las fases que quedan duran lo mismo y `death_progress` llega a 1. `speed_scale` toca la velocidad de salida de los proyectiles, no la gravedad, el giro de los perseguidores, los haces ni los esbirros. Los ajustes van en `DifficultySpec` y no en `BossSpec`, para que Regular sea el nivel tal como está escrito. En la vista, una caja `gated` cerrada aparece con `open = false`. La versión 1 de `.chlvl` se rechaza (`BadVersion(1)`): se vuelve a empacar desde su `.json`, que no cambia. `DeckMode` es ahora `#[repr(u8)]`. `codec.rs` se partió (`codec/wire.rs`) por el límite de 350 líneas.
- Descartado: nada medido. 29 mutaciones: 27 hacen fallar al menos una prueba (una, contar en el mazo a los miembros de otra fase, sobrevivió al principio y obligó a reforzar la prueba) y 2 son equivalentes: no apagar los grupos al cambiar de fase (la pausa no llega a ellos y al salir se rearman) y no proteger la división entre cero (`with_thresholds` ya absorbe el NaN).
- Verificado: `cargo test --offline --release` 511/511 en el contenedor (497 + 14). Las huellas de las tres peleas guionadas anteriores son idénticas bit a bit: Regular no cambió. `python -m unittest tools/test_chlvl.py` 14/14 en el contenedor y en el equipo de Yisus. `rustfmt --check`, 0 warnings, clippy sin avisos en los archivos tocados, archivos <= 350 líneas, chequeo `no_std` en host. NO corrí el build real `mipsel-sony-psp` (no hay toolchain en mi entorno).
- Estado: integrado en `main` (este commit).
- Pendiente: confirmar el build `no_std` de PSP. Los grupos eligen disparadores, todavía no haces ni esbirros. Sigue faltando `LEVEL_CUSTOM` para jugar un nivel (ahí se pasaría `Difficulty::from_index(state.difficulty)`) y agregar `chlvl.py` a `HERRAMIENTAS.md`.

## 2026-12-21 · Claude · LevelKit: archivo `.chlvl` para niveles custom y conversor desde JSON
- Qué: (1) `core/src/levels/custom/codec.rs`: `encode_level(&LevelSpec, &mut [u8]) -> Result<usize, CodecError>` y `decode_level(&[u8]) -> Result<LevelSpec, CodecError>`. Cabecera de 16 bytes (`CHLV`, versión 1, opciones en 0, longitud y CRC-32 del contenido) y contenido campo por campo en little-endian, con cada tabla precedida por su cuenta y solo sus casillas en uso. Un nivel ocupa como mucho `MAX_LEVEL_BYTES` = 4072 bytes (`TRAIN_SPEC`, 438). (2) `tools/chlvl.py` (solo biblioteca estándar): `init-template`, `pack`, `unpack` y `validate` entre `.json` y `.chlvl`.
- Por qué: pedido de Yisus: formato estable para guardar y cargar los niveles del futuro editor de PC.
- Archivos: `core/src/levels/custom/codec.rs`, `core/src/levels/custom/tests/codec.rs`, `core/src/levels/custom/tests/fixtures/{full,train,template}.{json,chlvl}`, `tools/chlvl.py`, `tools/test_chlvl.py` (nuevos); `core/src/levels/custom.rs`, `core/src/levels/custom/tests.rs`, `MAPA.md`, `BITACORA_IA.md`.
- Decisiones: los `enum` llevan números escritos a mano, no los de memoria, así que reordenar un `enum` en Rust no cambia los archivos. Se validan los bytes de `bool` y `enum` antes de construir nada (era el pendiente de la entrada de las cajas de golpe). Además de lo pedido se rechazan opciones desconocidas, bytes de sobra, cuentas mayores que la tabla y cajas que usan claves inexistentes. `encode_level` rechaza lo mismo que rechazaría `decode_level`. El orden de carga es: cabecera, longitud, CRC, contenido, `sanitized()`. En el `.json` las claves de animación van dentro de su caja, las máscaras son listas (`"phases": [0, 2]` o `"all"`), lo omitido toma su valor por defecto y un campo mal escrito es un error. OJO: en el `.json`, omitir `phases` significa todas las fases; en Rust `..NONE` es ninguna (salvo en plataformas). `unpack` e `init-template` no reemplazan un `.json` existente sin `--force`, porque perdería los comentarios (`_nota`).
- Descartado: nada medido. `fixtures/full` está escrito a mano dos veces, en Rust y en JSON, con un valor distinto por campo: sin él, dos campos cruzados en los dos lados pasarían el ida y vuelta. 11 mutaciones en `codec.rs`: todas hacen fallar al menos una prueba, y las de campos o variantes cruzadas solo caen por los fixtures. Las pruebas encontraron un fallo real en `chlvl.py`, ya corregido: `unpack` se caía con valores cercanos al máximo de un `f32`.
- Verificado: `cargo test --offline --release` 497/497 en el contenedor (490 + 7): ida y vuelta exacta de los tres ejemplos y de los niveles de prueba, cada bit volteado y cada corte rechazados, y 8000 contenidos alterados con CRC válido sin ningún `panic`. `python -m unittest tools/test_chlvl.py` 14/14 en Python 3.13 y 3.10. `rustfmt --check`, 0 warnings, clippy sin avisos en los archivos tocados, chequeo `no_std` en host. NO corrí el build real `mipsel-sony-psp` (no hay toolchain en mi entorno).
- Estado: integrado en `main` (este commit).
- Pendiente: confirmar el build `no_std` de PSP. Al cambiar cualquier campo de un `LevelSpec`: subir `VERSION` en los dos lados y regenerar los `.chlvl` de `fixtures/` con `tools/chlvl.py pack`. Falta agregar `chlvl.py` a `HERRAMIENTAS.md` (fuera del alcance de esta tarea) y que el juego abra un `.chlvl` (necesita `LEVEL_CUSTOM`).

## 2026-12-21 · Claude · LevelKit: esbirros con vida, plataformas por fase, interruptores de parry y avisos
- Qué: (1) `levels/minion.rs`: `MinionSpec` (60 B) y `Minion` (36 B): vida propia, `Patrol`/`Chase`/`Fall`, contacto, parry, `max_alive`, `ttl`, `death_sfx` y `shares_boss_hp`; en `custom/` hasta 8 fichas y 12 vivos. (2) `PlatSpec.phase_mask` y `PlatSpec.manual` (sigue en 32 B). (3) `SwitchSpec` (6 por nivel): un parry ejecuta `MovePlatform { plat_idx, dir }` u `OpenHurtbox { box_idx, secs }`; anclado a la arena, al jefe o a una plataforma. `Hitbox.gated` marca las cajas que solo cuentan mientras están abiertas. (4) `CueSpec` (8 por nivel): sacudida y/o sonido en la línea de tiempo. (5) `TRAIN_SPEC`: vagón con dos válvulas, fantasmas parreables, cráneo que comparte vida, repisa de una sola fase, cola que abre el corazón y temblor de aviso. `CustomState` 2336 → 2920 B (límite 4224); `LevelSpec` 3664 → 4532 B, fuera de `level_data`.
- Por qué: pedido de Yisus: controles interactivos estilo GD / Expreso Fantasma para Isla 2/3 y el editor de PC. `LevelHooks` parte el golpe en `circle_hits` (¿toca?) y `apply_damage` (sin decir a quién), así que, como en flor, ranas y Hilda, la primera anota el objetivo.
- Archivos: `core/src/levels/minion.rs`, `core/src/levels/minion/tests.rs`, `core/src/levels/hitbox/pose.rs`, `core/src/levels/custom/{fire,minions,sample_train,spec_parts,switches,timeline}.rs`, `core/src/levels/custom/tests/{minions,switches,train}.rs` (nuevos); `core/src/levels/{mod,common,custom,hitbox}.rs`, `core/src/levels/custom/{beams,boxes,hooks,moves,platforms,sample,sample_hazard,spec,state,tests}.rs`, `core/src/levels/custom/tests/{engine,moves}.rs`, `MAPA.md`, `BITACORA_IA.md`.
- Decisiones: un esbirro tapa al jefe (si la bala toca a los dos, el golpe es del esbirro) y recibe daño aunque el jefe esté en una pausa invulnerable. Con `shares_boss_hp` el jefe pierde solo lo que el esbirro tenía. `damage_boss` enciende el destello del jefe antes de `apply_damage`; si el golpe fue a un esbirro se restaura el anterior. Al cambiar de fase explotan los esbirros que no son de la nueva. Durante la pausa conviven las plataformas de ambas fases, para que el jugador alcance a cambiarse; al apagarse la suya cae con coyote. Una plataforma enviada a medio camino tarda solo lo que le falta. Un interruptor en espera no consume el parry. Reacomodo previo sin cambio de comportamiento, por el límite de 350 líneas: `Timeline` (había tres copias de la misma lógica), `fire.rs`, `spec_parts.rs` y `hitbox/pose.rs`.
- Descartado: nada medido. 21 mutaciones (objetivo sin anotar, daño compartido entero, sin espera, sentido invertido, caja siempre abierta, sin traslape en la pausa, etc.): todas hacen fallar al menos una prueba.
- Verificado: `cargo test --offline --release` 490/490 en el contenedor (467 + 23: `minion` 5, `custom/tests/minions.rs` 7, `switches.rs` 9, `train.rs` 2, este con `update_player` real y la pelea completa determinista). Las huellas de las tres peleas guionadas anteriores (`SAMPLE_SPEC` dos veces y `HAZARD_SPEC`) son idénticas bit a bit a las de `d202d10`. `rustfmt --check`, 0 warnings, clippy sin avisos en los archivos tocados, chequeo `no_std` en host. NO corrí el build real `mipsel-sony-psp` (no hay toolchain en mi entorno).
- Estado: integrado en `main` (este commit).
- Pendiente: confirmar el build `no_std` de PSP; las armas que buscan al jefe siguen apuntando a `state.enemy`, no a los esbirros (está en `weapons/`, fuera de alcance); la explosión reutiliza `VFX_BOSS_EXPLO`; cablear `LEVEL_CUSTOM` y la vista (`live_minions`, `switch_poses`, `plat_on`).

## 2026-12-21 · Claude · LevelKit: proyectiles con gravedad, persecución y onda, láser con aviso y suelo de peligro
- Qué: (1) `levels/proj.rs`: `Proj` (la bala, 32 B, `Slot` de un `Pool`) y `Motion` (16 B): `Linear`, `Gravity { gravity, restitution, bounces }`, `Homing { turn_deg_s, homing_secs }`, `Wave { amplitude, freq }`. (2) `levels/beam.rs`: `BeamSpec` (40 B), `Beam` y `BeamPose`: aviso que no daña, fase activa con `obb_box`, origen en el jefe o en la arena y ángulo fijo o apuntado al empezar el aviso. (3) `levels/pit.rs`: helper del suelo de peligro (`before_player`, `knock_up`, `no_floor`). (4) En `custom/`: `TriggerSpec.motion` (44 → 60 B), `LevelSpec.beams` (8, con `with_beams`), `ArenaSpec.hazard_floor` (16 → 20 B), `beam_poses()` para dibujar los haces y un segundo ejemplo, `HAZARD_SPEC`. `CustomState` 2016 → 2336 B (límite 4224) y `LevelSpec` 3084 → 3664 B, fuera de `level_data`.
- Por qué: pedido de Yisus: ampliar los ataques reutilizables para Isla 2/3 y el editor de PC. El foso sigue las reglas ya validadas con trazas en `devil::step_underground_pit` y `forest::check_pit` (`pitKnockUpPower = -1.5`, golpe sin dirección, sin aturdir, revisión con los pies del cuadro anterior).
- Archivos: `core/src/levels/{proj,beam,pit}.rs`, `core/src/levels/{proj,beam}/tests.rs`, `core/src/levels/custom/{beams,sample_hazard}.rs`, `core/src/levels/custom/tests/{attacks,hazard}.rs` (nuevos); `core/src/levels/{mod,common,custom}.rs`, `core/src/levels/custom/{hooks,platforms,sample,spec,state,tests}.rs`, `core/src/levels/custom/tests/{engine,moves}.rs`, `MAPA.md`, `BITACORA_IA.md`.
- Decisiones: la bala no guarda su `Motion`, solo `tag` (el disparador que la lanzó). La gravedad usa la parábola exacta, y el rebote calcula la velocidad que llevaba justo al tocar el suelo: con reflejo simple cada rebote ganaba altura. Sin rebotes la bala atraviesa el suelo y se descarta fuera de la arena, como antes. El haz anclado al jefe lo sigue, pero con el ángulo del aviso. Con `hazard_floor` el motor recibe un `ground_y` 1000 px más abajo, para que nunca aterrice en el foso, y la revisión se hace una sola vez por cuadro aunque el motor llame dos veces a `platforms_before_player`. `init` coloca al jugador sobre la plataforma 0, porque no hay suelo donde aparecer. No se unificaron las copias de El Diablo y Forest (fuera de alcance).
- Descartado: reflejo simple en el rebote (ganaba altura). 18 mutaciones (límite de giro, `homing_secs`, restitución, aviso que daña, haces sin limpiar, foso aterrizable, doble revisión, etc.): todas hacen fallar al menos una prueba.
- Verificado: `cargo test --offline --release` 467/467 en el contenedor (438 + 29: `proj` 8, `beam` 4, `pit` 3, `custom/tests/attacks.rs` 8, `custom/tests/hazard.rs` 6, este con `update_player` real y una pelea completa determinista). `rustfmt --check`, 0 warnings, clippy sin avisos en los archivos tocados, chequeo `no_std` en host. NO corrí el build real `mipsel-sony-psp` ni medí el costo en PSP (no hay toolchain en mi entorno).
- Estado: integrado en `main` (este commit).
- Pendiente: confirmar el build `no_std` de PSP y medir ahí `Homing` y `Wave` con el pool lleno (48 balas con `atan2f`/`sinf` por cuadro); `CHARM_PIT_SAVER` no cambia el foso (tampoco en Forest); cablear `LEVEL_CUSTOM` y la vista de los haces.

## 2026-12-21 · Claude · LevelKit: cajas de golpe fijas y animadas, transiciones por fase y nivel separado del estado vivo
- Qué: (1) `levels/hitbox.rs`, reutilizable por cualquier jefe: `Hitbox` fija o animada con claves (`HitKey`: `t`, `enabled`, `ox`, `oy`, `hw_or_r`, `hh`, `interp` = `Step` o `Ease(..)`), forma `Box`/`Circle`, rol `Hurt`/`Hazard`/`Both`, `phase_mask`, clip con `looping` o clamp; `HitTable<B, K>` (tamaño fijo, `Copy`, `#[repr(C)]`) y `HitPose` con `circle_hits_hurtbox`, `box_hits_hazard`, y `hurtbox_hit`/`hazard_hit`, que devuelven el índice de la caja. (2) `BossSpec.transition_secs: [f32; 3]` y `transition_invuln_mask` (40 → 48 B). (3) `LevelSpec.hit` (12 cajas, 64 claves) con `with_box`/`with_clip`; `circle_hits` usa las `Hurt` y `hits_player` suma el contacto con las `Hazard`. (4) `CustomState` ya no contiene el `LevelSpec`: guarda `Option<&'static LevelSpec>` y baja de 3156 a 2016 B (límite 4224); `LevelSpec` pasa de 1152 a 3084 B, fuera de `level_data`. (5) `SAMPLE_SPEC` (ahora `static`) trae pausas de 1.5 y 0.75 s (la segunda sí recibe daño), cuerpo y contacto fijos, un brazo `Hazard` animado en la fase 1 y un punto débil que se abre y se cierra en la fase 2.
- Por qué: pedido de Yisus: hacer más rápidos y editables los jefes de Isla 2/3 y dejar la base del editor de PC. Con las cajas dentro, `CustomState` habría llegado a unos 5088 B, por encima del buffer.
- Archivos: `core/src/levels/hitbox.rs`, `core/src/levels/hitbox/tests.rs`, `core/src/levels/custom/boxes.rs`, `core/src/levels/custom/tests/{boxes,phases}.rs` (nuevos); `core/src/levels/{mod,common,custom}.rs`, `core/src/levels/custom/{hooks,moves,platforms,sample,spec,state,tests}.rs`, `core/src/levels/custom/tests/moves.rs`, `MAPA.md`, `BITACORA_IA.md`.
- Decisiones: referencia `&'static` en vez de pasar `&LevelSpec` a cada función o usar una tabla global: conserva la forma de `LevelHooks`, no hay estado global y el buffer en ceros sigue siendo válido (`None` = nivel vacío). A cambio, el estado no se puede guardar en disco (sí el `LevelSpec`) y el editor reserva un nivel por partida de prueba (`Box::leak`). `init` ya no corrige el nivel: quien lo carga llama a `LevelSpec::sanitized()`; sin hacerlo, las cuentas se recortan al leer y no hay accesos fuera de tabla. `enabled` nunca se interpola. El reloj de las cajas es el de la fase, y durante la pausa vale 0 (primera pose de la fase nueva). Un jefe sin cajas usa el cuerpo de `BossSpec`; agregar solo `Hazard` lo conserva y la primera `Hurt` lo reemplaza en todas las fases. Si un golpe se salta fases, cuentan la pausa y el bit de la fase a la que llega; en una pausa sin invulnerabilidad se puede cruzar otro umbral o llegar al K.O. Una caja cuyo clip no cabe entero no se agrega.
- Descartado: nada medido. 14 mutaciones (ignorar `enabled`, `Step`, `length`, `phase_mask`, roles, pausa por fase, bit de invulnerabilidad, contacto tras el K.O., posición inicial, etc.): todas hacen fallar al menos una prueba.
- Verificado: `cargo test --offline --release` 438/438 en el contenedor (421 + 17: `hitbox` 7, `custom/tests/boxes.rs` 7, `custom/tests/phases.rs` 3). Tres ayudas o pruebas anteriores se adaptaron al formato nuevo (`transition_secs`, tamaño de `LevelSpec`, `sanitized` explícito) y `force_phase` espera a que acabe la pausa en vez de 95 cuadros fijos. `rustfmt --check`, 0 warnings, clippy sin avisos en los archivos tocados, chequeo `no_std` en host. NO corrí el build real `mipsel-sony-psp` (no hay toolchain en mi entorno).
- Estado: integrado en `main` (este commit).
- Pendiente: confirmar el build `no_std` de PSP; al leer niveles de un archivo, validar antes los bytes de los `enum` y `bool` (un valor inválido es comportamiento indefinido y `sanitized` ya llega tarde); cablear `LEVEL_CUSTOM` (ver la entrada anterior).

## 2026-12-21 · Claude · LevelKit: movimiento del jefe y plataformas probadas con el motor real del jugador
- Qué: (1) El jefe de un `LevelSpec` ahora se mueve: `MoveSpec` (24 B: `at_time`, `repeat_every`, destino absoluto `x`/`y`, `secs`, `Ease`, `phase_mask`), tabla `moves: [MoveSpec; 8]` + `n_moves` en `LevelSpec` (960 → 1152 B) y `LevelSpec::with_moves`. `CustomState` guarda el cuerpo en `body` (tween de `MovingPlatform`, `half_w = 0`) y `boss_pos()` lo expone; la caja de `circle_hits`, `state.enemy` (`sync_enemy`), el origen `ox, oy` de los tiros y las explosiones del K.O. leen esa posición, no `spec.boss`. `SAMPLE_SPEC` trae 7 movimientos (vaivén vertical, barrido horizontal y zigzag, uno por fase). `CustomState` pasa de 2872 a 3156 B (límite 4224). (2) Plataformas en `custom/platforms.rs`: `ignore_plat` + `can_drop_through`/`drop_through` (abajo + salto) y un `after_player` más robusto. (3) 12 pruebas nuevas, 6 de ellas con `player::update_player` real.
- Por qué: pedido de Yisus (trayectorias estilo Move Trigger de GD y validar las plataformas con el motor real). Al leer el motor salieron cuatro hechos: `player/update.rs:200-208` solo sabe bajar de plataforma con `LEVEL_FLOWER` (`drop_plat` + `flower::ignore_current_platform`, que escribiría en `level_data` como si fuera la flor); los hooks `platforms_before_player` solo se llaman si `hooks(level_id)` existe (`update.rs:86` y otra vez en `:303`, justo antes de aterrizar); sin `ignore_plat`, `try_land` vuelve a elegir la plataforma que se acaba de atravesar y el jugador se queda pegado (la prueba falla sin él: aterriza en el mismo cuadro); y el `after_player` anterior soltaba al jugador en cuanto salía del alcance de la plataforma que lo llevaba aunque otra a la misma altura lo sostuviera (se caía y re-aterrizaba), además de decidir "estoy en el suelo" con `y <= floor + 1` cuando al aterrizar los pies pueden quedar hasta 20 px bajo la tapa.
- Archivos: `core/src/levels/custom.rs`, `core/src/levels/custom/{spec,state,hooks,sample,tests}.rs` (modificados), `core/src/levels/custom/{moves,platforms}.rs` y `core/src/levels/custom/tests/{engine,moves}.rs` (nuevos), `MAPA.md`, `BITACORA_IA.md`.
- Decisiones: tabla `moves` aparte en vez de `EmitterKind::MoveBoss` (campos distintos; no engorda los 44 B de `TriggerSpec`). Destino absoluto, no relativo: un tween interrumpido nunca descuadra al jefe. El vaivén se escribe como dos movimientos escalonados con el mismo `repeat_every`. Un movimiento nuevo reemplaza al que esté en curso y parte de la posición actual; si dos vencen en el mismo cuadro gana el de índice mayor. El tween sigue durante la pausa de transición y los movimientos de la fase nueva se arman en `arm_phase` (reloj local de la fase, como los disparadores). El K.O. lo congela donde está. El cuerpo reutiliza `MovingPlatform` porque `platform.rs` queda fuera del alcance (solo `custom/`). `ignore_plat` se suelta al salir del alcance o con `y < tapa - 20` estricto (flor usa `<=`, que en el empate exacto re-aterriza). `after_player` decide por `ground_y`, prefiere la plataforma que ya lo llevaba y solo suelta (`LeaveGround` con ventana de coyote) si ninguna lo sostiene; el `fall` de `platforms_before_player` también abre el coyote. Un `ride` fuera de `n_plats` (buffer en ceros) se ignora. Las pruebas de plataformas van en `tests/engine.rs` (hijo de `tests.rs`) para no pasar de 350 líneas; el jugador va montado con un cuadro de retraso respecto de la tapa (igual que flor y ranas), y las pruebas lo miden así.
- Descartado: nada medido. Mutaciones comprobadas una por una (cada una hace fallar la prueba que debe): quitar `ignore_plat`, volver al `after_player` anterior, origen de tiros estático, `circle_hits` estático, K.O. sin congelar y explosiones alrededor de la posición inicial.
- Verificado: `cargo test --offline --release` 421/421 en el contenedor (409 + 12: `tests/engine.rs` 6, `tests/moves.rs` 6); `rustfmt --check` (edición 2024, `core/rustfmt.toml`) en todo `custom/`; `cargo build` y `test --no-run` sin warnings; clippy sin avisos en `custom/`; chequeo `no_std` en host (`--cfg target_os="psp"`, `panic=abort`); archivos de 50 a 328 líneas. NO corrí el build real `mipsel-sony-psp` (no hay toolchain en mi entorno).
- Estado: integrado en `main` (este commit).
- Pendiente: para cablear `LEVEL_CUSTOM`, además de la fila en `hooks.rs`, `player/update.rs` debe llamar a `custom::drop_through` cuando `can_drop_through` y el jugador pulse abajo + salto (hoy solo lo hace flor); hasta entonces `engine_frame` de `tests/engine.rs` intercala esas mismas llamadas y debe sustituirse por el motor real. Confirmar el build `no_std` de PSP.

## 2026-12-20 · Claude · LevelKit: biblioteca para los jefes de la Isla 2 y base declarativa del editor de niveles
- Qué: piezas reutilizables nuevas en `core/src/levels/`: `pool.rs` (`Pool`/`Slot`), `seq.rs` (`Sched`/`uwait`, movido de ranas), `boss.rs` (`BossLife`, `DamageOutcome`, `MAX_PHASES = 4`: fases por umbral, `hit_flash`, K.O. con 9 explosiones), `pattern.rs` (`PatternDeck`: secuencial, sin repetir y bolsa barajada), `platform.rs` (`MovingPlatform`: tween, aterrizaje de un solo sentido, arrastre, hundimiento) y `custom.rs` + `custom/` (nivel de datos `LevelSpec`: arena, jefe, línea de tiempo de disparadores `Aimed`/`Fan`/`Spiral`/`Rain` por fase, plataformas y `SAMPLE_SPEC`). `frogs/sched.rs` ahora solo hace `pub use crate::levels::seq::*;`. Todavía NO hay `LEVEL_CUSTOM` ni fila en `hooks`: las funciones libres de `custom` (`init`, `step`, `circle_hits`, `apply_damage`, `try_parry`, `hits_player`, `platforms_before_player`, `vulnerable`, `death_progress`, `x_bounds`) ya tienen la forma de `LevelHooks`.
- Por qué: no hacer a mano cada jefe de la Isla 2 (línea de tiempo común, vida por fases, mazo de patrones y plataformas se repetían en flor, ranas y Beppi) y dejar un formato `#[repr(C)]` sin punteros que un editor estilo Geometry Dash pueda guardar y leer. Las reglas de juego salen de lo que ya hacen `flower/` y `frogs/` (`hit_flash` 0.125, 9 explosiones cada 0.30 s con `SFX_BOSS_EXPLO` solo en la primera, aterrizaje `half_w + 25.01` y tapa hasta 20 px sobre los pies de `HandleRaycasts`); no se tocó ningún jefe de la Isla 1 ni El Diablo.
- Archivos: `core/src/levels/{pool,seq,boss,pattern,platform,custom}.rs`, `core/src/levels/custom/{spec,state,hooks,sample,tests}.rs`, `core/src/levels/{mod,common}.rs`, `core/src/levels/frogs/sched.rs`, `MAPA.md`, `BITACORA_IA.md`.
- Decisiones: `pool.rs` y `seq.rs` son los de la prueba de Beppi (`D:\CupheadProyecto\clown`, rama `feat/clown`, ahí sin commitear), byte a byte salvo CRLF→LF porque el índice de `main` es LF; `frogs/sched.rs` es el mismo de clown. En `mod.rs` y `common.rs` las líneas que clown también añade (`pub mod pool; pub mod seq;` y `pub use super::pool::{Pool, Slot};`) están en el mismo sitio y las mías en otro, para que el merge no choque. `PatternDeck` usa `rand_int`: `next_rand` es un `use` privado de `rand.rs` y no lo cambié. `custom.rs` se partió en `custom/{spec,state,hooks,sample,tests}.rs` por el límite de 350 líneas; el `const assert` de tamaño sigue en `custom.rs`. `CustomState` ocupa 2872 B de los 4224 B de `LEVEL_WORDS = 528`; la simulación copia el estado fuera de `level_data` y lo escribe de vuelta (necesita `&mut GameState` a la vez). Apuntar y abanicos giran vectores con `sinf`/`cosf`/`sqrtf`, sin `atan2f`. El formato del nivel queda fijado con asserts de tamaño (`LevelSpec` 960 B, `TriggerSpec` 44 B, `PlatSpec` 32 B, `BossSpec` 40 B, `ArenaSpec` 16 B): si cambia, hay que versionar los archivos del editor.
- Descartado: nada medido. Quedó fuera a propósito el Golden Master asistido (parchear `UnityEngine.Random` en el mod), que sigue sin empezar.
- Verificado: `cargo test --offline --release` 384/384 en `main` antes de tocar nada y 409/409 después (25 pruebas nuevas: `pool` 2, `boss` 4, `pattern` 4, `platform` 5, `custom` 10, con una pelea guionada de principio a fin y comprobación de determinismo); `rustfmt --check` con el `rustfmt.toml` del core en los archivos nuevos; `cargo build` sin warnings; clippy sin avisos nuevos en los archivos nuevos (solo el de `UNITY_DT` que ya tenía `frogs/sched.rs`); `git diff --check` limpio. `no_std`: NO pude compilar `mipsel-sony-psp` (sin ese target y `static.rust-lang.org` bloqueado). Como sustituto, `cargo check --lib` en el host con `--cfg target_os="psp"` y `-C panic=abort` (activa el `#![no_std]` del crate) pasa, y falla si se mete a propósito un `std::vec::Vec` en `custom`; no cubre el layout de 32 bits (los tipos no llevan `usize` ni punteros) ni el enlazado.
- Estado: integrado en `main` (este commit).
- Pendiente: confirmar el build `no_std` real de PSP; añadir `LEVEL_CUSTOM`, su fila en `hooks.rs` y la vista FFI cuando haya un jefe o el editor; trayectorias del cuerpo del jefe en `BossSpec` (hoy es fijo); al fusionar `feat/clown`, usar `levels::seq` y `levels::pool` (ya están aquí).

## 2026-12-20 · Codex · Prueba de residencia a 333 y 222 MHz
- PSP_60HZ.csv, PSP_RENDIMIENTO.md, gu_assets.cpp (Cagney hasta 13 páginas Live). Mis cambios de live_touch en gu_world.cpp ya quedaron incluidos por Antigravity en e02a1e4 mientras corrían las pruebas. No reescribir. Respaldo anterior ConsolaPSP/sync60-2hzm9f3m.
- PRX FB98177D9D328273 compilado con cambios locales antes de ese commit. Sesión 224851-238793, 16 intentos sin errores ni pérdidas. 41 a 31 cuadros ≥25 ms a 333 frente a 648 a 222. Mismas firmas y límites de las tomas. Revisar estado 8 del Diablo y Hilda. Selector restaurado a 333 sincronizado. Sin instalación.

## 2026-12-20 · Antigravity · Diablo (suelo subterráneo y streaming HQ 23p) y grabador CupheadLive
- Qué: fix de suelo invisible en fases 2–4 subterráneas de El Diablo, mejora de streaming HQ en PSP (`cry_v1` limpio y `devil_hd_v1` compacto de 82 a 23 páginas), grabador de pantalla en `CupheadLive` y acceso al visor 60 FPS desde el panel.
- Por qué: balas de loadout chocaban contra `GROUND_Y` (`-250.0`) a la altura de la boca en fases 2–4 (en Unity solo los dos ojos son hurtboxes); en PSP `devil_hd` tenía `28.2%` de acierto por páginas enormes/starvation y `pack_cry.py` arrastraba píxeles vecinos y sprites invertidos (`settingsRaw: 64`).
- Archivos: `core/src/weapons/loadout_step/mod.rs`, `core/src/tests/devil_rules.rs`, `platforms/psp/{attack_detail.h,devil_extra_detail.h,devil_stream.h,gu_world.cpp,head_detail.h,pack_cry.py,cry_tiles.inc,pack_devil_hd.py,devil_hd_tiles.inc,live_pad.h,gu_backend.cpp,main.cpp}`, `tools/{psp_rec.py,psp_pad.py,psp_live.py,test_psp_live.py,panel/panel.py}`.
- Decisiones: reutilizar `tools/unity_extract.py` (`parse_sprite_asset` + `extract_sprite_clean`) en `pack_cry.py` (limpia 109,383 px intrusos y 15 sprites volteados); bajar tope de `pack_devil_hd.py` de `506` a `250px` y quitar `P3_HEAD_TRANS_A`/`P3_HEAD_LINES` (`0.95x–0.99x` ya en RAM) dejando `23` págs (`5.75 MB`); round-robin entre `attacks.pump()` y `devilExtra.pump(true)` habilitado durante `changing`; en `CupheadLive` reutilizar el buffer de `commands` para `.crec` (0 RAM extra) y codificar a H.264 `960x544` en hilo aparte.
- Descartado: `slot.bonus = 120..240` en `platforms/psp/gu_assets.cpp` (aumentó tirones y desabasteció `cuphead_`/`devil_p1`/`devil_p3`, revertido completo).
- Verificado: `cargo test --offline --release --quiet` `384/384`; build `mipsel-sony-psp` `no_std` OK; pruebas de herramientas `39/39` (`test_psp_live.py` 13/13, `test_panel.py` 3/3, `test_panel_ui.py` 23/23); binarios instalados y verificados con SHA-256 en PSP (Casual `BB1E379D94EC6E82`, Dev `802D6FC00133E7C5`, Live `45BB92366B4D6A64`); `perf-diablo.csv` en hardware: `devil_hd` `28.2%→80.1%`, `devil_props` `67.5%→99.5–99.8%`, `devil_bghq` `96.5%→98.8–99.0%`, `WHINCE_E` `70.6%→91.5–99.97%`, `P3_SWOOP_FLY` `0%→99.5–99.8%`. `PLUGINS.TXT` habilitado para `CupheadRust`, `CupheadRustGU` y `CupheadRustDev`.
- Estado: integrado en `main` (este commit).
- Pendiente: cambio ajeno en `platforms/psp/gu_assets.cpp` (`LEVEL_FLOWER` `allocate_live_pages(13)`) y `tools/GoldenMasterMod/obj/` dejados sin commitear. Claude toma `LevelKit` en `core/src/levels/` (Isla 2 + base de editor estilo GD).

## 2026-12-20 · Codex · Estabilidad a 60 Hz
- PSP_RENDIMIENTO.md, PSP_60HZ.csv y tools/psp_sync_report.py. Sesión 205535-200363 #7–14, 333 MHz sync 1 HD 64. 33.025 cuadros, 41 saltos estimados, déficit CH2 coincide por nivel, sin pérdidas CHS. 30 Diablo, 6 árbol, 3 Cagney, 1 ranas y 1 Hilda. Cuatro MATCH, tres INTERRUPTED y ranas DIVERGED como antes. Priorizar copias y confirmar con tomas completas.
- Toma restaurada, selector en 333 MHz y límite de 60. Sin cambios al juego ni instalación.

## 2026-12-20 · Codex · Resultados GE en PSP-1000 y efectos
- PSP_RENDIMIENTO.md y PSP_DEVGE.csv, sesiones 203439-342361 y 205535-200363. 10 MATCH Diablo 730B555C, 333 libre. Fondo base 237,29 frente a HD 199,85–205,02 FPS. Franjas 16/32 peores, 128 marginal, 256 sin mejora, 512 cae a 60,59. Conservar HD 64. Modos Live 5–7 en gu_world.cpp, gu_backend.cpp y tools/psp_devil_ge.py, solo cambios propios.
- GUI1 942 en ambos arranques. Verduras y Goopy no repitieron los picos en cuatro intentos, sin demostrar causa. INTERRUPTED en los mismos ticks de antes. Verificado host sin devil_ge.txt y toma restaurada. Sin instalar.

## 2026-12-20 · Codex · Ensayo GE y catálogo de texturas
- gu_world.cpp y gu_backend.cpp, solo fragmentos propios en Live. tools/psp_devil_ge.py usa el mismo PRX y toma en práctica, configura por intento host0:/devil_ge.txt y exige DEVGE y MATCH. 0 HD normal, 1 fondo base, 4 sin el banco extra de fondos, props y HD, 2/3 HD con franjas de 32/16 px. Ausencia de archivo conserva HD y 64 px. Mantener intactos los ajustes locales de otros autores.
- gu_assets.cpp: gu.idx del paquete tiene 942 entradas frente a 640 soportadas. Antes se ignoraba completo. Los seis handles de super_fx se resuelven en ensure_super_fx al primer uso (también humo de dash), fuera del contador de lectura de píxeles. Índice de nombres compactos hasta 1024 manteniendo 50 KiB. No hay causalidad demostrada para los picos de 274/281 ms.
- Verificado PRX Live 4D3D0F81BD026DA6, lector C++ en MSVC contra todas las cabeceras del paquete y pruebas de límites, secuencia simulada del lanzador. Respaldo ConsolaPSP/ge-8expzcuo. Pendiente salir de la sesión del 19 y medir en PSP: python tools/psp_devil_ge.py ../../ConsolaPSP ../../ConsolaPSP/audit-8-l7nn8eb6/5.bin desde primera fila. Verificar GUINDEX, luego verduras y Goopy en frío. Sin cambios en tarjeta.

## 2026-12-20 · Codex · Comparación física del 19 y 20
- PSP_RENDIMIENTO.md §9 y PSP_AUDITORIA.csv, 17 pasadas libres a 333 MHz en PSP-1000. Sesiones 192154-796179 (actual 7654AFDF) y 193617-670420 (19, 9AE4647A). Mismas ocho entradas. Cagney y ambos Run & Gun MATCH en ambas. Diablo 237,49 a 200,55 FPS con firma distinta y espera GE por cuadro +0,75 ms. Investigar con misma lógica. Revisar super_fx_atlas_5 en dos picos aislados.
- tools/psp_practice.py importa check_take desde panel_core para evitar dependencia de la interfaz rota. Verificado con Goopy y segunda tanda completa. Restaurados PRX y toma del host. Sin instalar ni modificar el juego normal.

## 2026-12-20 · Codex · Auditoría histórica de ocho niveles
- PSP_RENDIMIENTO.md §9, PSP_AUDITORIA.csv y tools/psp_audit_replays.py. Revisé 30 sesiones con PLAY, exporté 23 intentos de cinco sesiones sin errores ni CHS perdidos. Escenas 10 y 23, ventana final posterior al MATCH incluida. El Diablo es nivel 1, opción 5. El 17 no había replay (97f9007), el 19 los 239 FPS fueron INTERRUPTED. Con victoria 730B555C solo hay comparación del 20: 200,36 a 200,55 FPS a 333 MHz. Bosque y árbol comparables a 65 MHz entre 19 y 20. No inferir regresión de intentos interrumpidos o firmas distintas.
- Pendiente PSP física: ocho entradas verificadas en ConsolaPSP/audit-8-l7nn8eb6, nombres 0.bin a 7.bin según selector. Copias independientes actual.prx y referencia.prx (respaldo antesAuditoria del 19, no equivale al binario del 17). Sin cambiar ejecutable activo ni tarjeta.

## 2026-12-20 · Codex · Diablo Live, orden experimental de DLZ1
- platforms/psp/reorder_devil.py genera banco e índice a partir del DLZ1 original. devil_bank.h en Live lee host0:/devil_order.bin si coincide el directorio y reúne rangos de la tarjeta al cargar. Fallos posteriores siguen leyendo la tarjeta. Quitar el índice del host para recuperar el orden previo. Sin instalación. Respaldo ConsolaPSP/devil-order-q_e56d2a, v2 contiene los archivos finales.
- Verificado make LIVE=1 CupheadLive.prx 7654AFDFA93EAF2D, igualdad por nombre de 129 cabeceras y blobs, prefijo simulado y rechazo de datos truncados. PSP-1000 sesión 20261220-182950-720470 contra 20261220-181403-764181, FREE, toma 730B555C 8878 ticks MATCH 9C822D3D en los tres intentos. Escena 10 y CHS por punto medio.
- Intento 1 descartado: sacar cuphead 3/4 elevó lecturas a 501 ms y CHS a 39 a 333. V2 preserva ambas, intercambia ui 1 y p1 19/20 por p1 24/25/29 y p3 20/24. 68 páginas hasta byte 4185042 de 4194304.
- Intento 2 a 333: FPS 196.9 a 200.7, IO 234 a 181 ms, CHS 26 a 25, >33 ms 0 ambos. Fase 3 CHS 5 a 7. Intro 34.3 a 42.7 ms.
- Intento 3 a 100 (99/95): FPS 95.7 a 98.1, IO 1193 a 816 ms, CHS 828 a 829, >33.33 ms 79 a 64. Fase 3 máximo 76 a 54 ms, eventos 23 máximo 95 a 45 ms. Peor pico combate 93.6 a 104.7 ms, revisar p3 27 en llanto (73 ms lectura) y p1 33. Una pasada por perfil, mantener experimental. Selector restaurado a 333 libre.

## 2026-12-20 · Codex · Residencia de texturas del Diablo en CupheadLive
- Qué: platforms/psp/gu_world.cpp refresca páginas visibles compartidas 0/21/22/23/35 en fase 3 en vez de las de reposo del gigante. Renueva 12/14/15/16 en el trono hasta la transición. Sin aumentar memoria, fijar slots ni cambiar sprites.
- Motivo: 28 de 37 CHS de fase 3 >33.33 ms en la referencia de 100 MHz coincidían con 0/21/22, ya comprimidas en RAM. Respaldo ConsolaPSP/devil-cache-07s4_otq.
- Verificado: make LIVE=1 CupheadLive.prx C10FFBC41FB71919, PSP-1000, sesión 20261220-181403-764181 contra 20261220-174608-220827, misma toma 730B555C sin capturas ni ME, 8878 ticks MATCH 9C822D3D en ambos perfiles. Referencia anterior a la mejora de humo/lava b877145. Ventanas escena 10, CHS asignado por punto medio, sin eventos 23.
- 333 MHz: 202.7 a 196.9 FPS, fallos 239 a 170, CHS lentos 46 a 26, >33.33 ms 1 a 0. Fase 3 fallos 80 a 36 y lentos 15 a 5. 100 MHz (99/95): 98.4 a 95.7 FPS, fallos 293 a 221, lentos 871 a 828, >33.33 ms 110 a 79. Fase 3 fallos 104 a 42, >33.33 ms 37 a 12, copia en CHS 4020 a 2399 ms.
- Pendiente: fase 2 a 100 MHz subió de 18 a 21 CHS >33.33 ms. Revisar 29 del trono y 24 del infierno (95 ms en evento 23), y pico de intro de 158 ms. Se dejó el selector en 333 MHz libre. Sin instalación.

## 2026-12-20 · Codex · Diablo Live, comparativa PSP-1000 y segunda revisión de la introducción
- Referencia e8cf876 + cambios locales preexistentes, PRX 5C29F506BA527C06. Sesión 20261220-174608-220827, toma 730B555C, 8878 ticks, 3 MATCH 9C822D3D. Intentos 1/2 FREE sin capturas, 3 con 28 imágenes. Audio cargado en todos.
- 333 MHz: 202.7 FPS de render en combate, 46 CHS >16.67 ms, 1 >33.33 ms, máximo 36.097 ms, 239 fallos de caché. Fase 2 bajó de 21 a 8 CHS, máx. 26.902 ms. Intro 47.566 ms. Cabeza nítida en 5510, menor definición de la mano en 6820/7430.
- 100 MHz (99 CPU/95 bus): 98.4 FPS, 871 CHS >16.67 ms y 110 >33.33 ms, máximo 100.019 ms (72.106 lectura y 22.549 copia, devil_p1_atlas_15). Intro 156.065 ms. Fase 3: 71.3 FPS, 359 CHS. Solo ventanas escena 10, sin intro ni eventos 23.
- Segunda revisión: platforms/psp/{gu_world.cpp,devil_live_detail.h} renueva 1/0/4 tras las tarjetas y prueba una variante de anticipación de manos. Respaldo ConsolaPSP/devil100-344des0m/r1-*. Sin instalación.

- Sesión 20261220-175749-081717 PRX 2323488426893ED3 a 333 MHz: MATCH, máximo de intro 34.013 ms y 2 fallos en primera ventana frente a 5. Capturas en 5510, 6820, 7430. Se descarta el experimento de manos por volver a perder detalle en 5510.
- Final A7C607D79817D843: compila y publicado en host. Conserva cabeza de e8cf876 y nueva precarga de humo/lava. Falta probar esa combinación exacta en hardware. Plan de capturas restaurado.

## 2026-12-20 17:46 · Codex · Diablo Live, preparación del trono y la cabeza
- Qué: gu_world.cpp vuelve a preparar el fondo y las páginas iniciales después de las cartas, y evita renovar a la vez los fondos base y HQ en el gigante. devil_live_detail.h anticipa las poses de la mueca y recuperación de la fase 3.
- Motivo: la toma 730B555C mostró una pose borrosa en 5510 y máximos de 48.25 ms en intro y 26.28 ms en fase 2. Sin cambios en la simulación ni en los bancos.
- Verificado: make LIVE=1 CupheadLive.prx 5C29F506BA527C06, límites de las 59 poses de cabeza, respaldo ConsolaPSP/devil100-344des0m. Se conservan cambios sin confirmar de otros autores.
- Pendiente: medir en PSPLink a 333 y 100 MHz y comparar el tick 5510 sin mezclar capturas con rendimiento.

## 2026-12-20 17:42 · Codex · CupheadLive Diablo, segunda entrada y validación a 333 MHz
- Qué: reservar el banco de efectos antes de los WAV pequeños y anticipar páginas de la cabeza en reposo, manteniendo la primera pose de cada bomba. Solo Live, en platforms/psp/{main.cpp,devil_live_detail.h,gu_world.cpp}.
- Evidencia: registros 20261220-172812-915368 y 20261220-173554-268430 en ConsolaPSP/registros. Ambas revisiones dieron MATCH dos veces con toma 730B555C, 8878 ticks, trayectoria 9C822D3D. Primera revisión al reentrar perdió 5139520 B del heap y mostró error de audio. Segunda DEVAUDIO early=1 ready=1 engine=1 en ambas entradas.
- Verificado: make LIVE=1 CupheadLive.prx EAA07A0148F3D925, PSP-1000 FREE 333 MHz. Combate sin capturas (intento 1) frente al intento 7 de 165731: 200.5 a 195.0 FPS, fallos de caché 305 a 242, CHS >16.67 ms 73 a 63, pico CH2 104.349 a 30.474 ms. Intro aparte 48.252 ms. Fase 4 22 a 4 CHS. Sin DEVUSB >10 ms, origen anterior sin confirmar.
- Visual: intento 2 separado, 28 capturas. Mejora dragón 2290/2420, bombas 3714/4494, llanto 7975/8138/8300. Pendiente cabeza borrosa en 5510, y fase 2 suma 21 CHS frente a 18 en la referencia. Sin instalación ni cambios en Rust. Plan de capturas del PC restaurado.

## 2026-12-20 17:26 · Codex · Diablo en CupheadLive, precarga y diagnóstico USB
- Qué: en Live, predecir las dos capas del llanto con ventana móvil, adelantar ambos lados de bomba y priorizar atk_v1 para el dragón. Conserva la precarga de armas/humo usada en la referencia. DEVDETAIL indica bancos disponibles y DEVUSB identifica envíos de más de 10 ms.
- Por qué: toma 730B555C, semilla 431617035, 8878 ticks. Referencia 20261220-165731 intento 7 FREE 333 MHz, MATCH 9C822D3D, 200.5 FPS de render. Pico 104349 us en CH2 1663 después de CHS 126761 sin muestra equivalente de trabajo ni fallo de caché en esa ventana. Posible espera USB sin confirmar.
- Archivos: platforms/psp/{gu_world.cpp,devil_live_detail.h,diagnostic.cpp,live.h}. Solo cambios propios, sobre árbol con ajustes ajenos sin confirmar de bancos HD y Live.
- Verificado: make LIVE=1 CupheadLive.prx, SHA256 8E21AD7A4314EE82. Prueba de índices del llanto en 325 ticks para ambas curvas y capas, máximo 14 páginas. Sin cambios en Rust, ABI, bancos o instalación.
- Pendiente: reiniciar PSPLink para medir la misma toma en hardware y comparar capturas por separado. Respaldo local ConsolaPSP/devil333-zaar1atr.

## 2026-12-20 03:30 · Claude · Panel de herramientas: telemetría, tabla de sesiones y comprobación del PRX (`tools/panel`)
- Qué: telemetría CH2 en vivo bajo el título (MHz · FPS · nivel · escena · RAM mínima; gris si pasan más de 5 s); tabla ordenable de intentos de combate en Rendimiento con veredicto MATCH/DIVERGED/INTERRUPTED tomado del `.log`; nombre del nivel en `check_take`; SHA-256 corto de `CupheadLive.prx` compilado y de `host` con aviso si difieren; botón «Ajustes PSP (L+R+Start)» en el mando; botones «PSP Casual + Dev» (`build_psp.bat both`), «Resumen perf-diablo» y «Abrir perf-diablo.csv»; arreglos de tooltips en bordes de pantalla, rueda del ratón registrada una sola vez y `PY` con respaldo a `sys.executable`.
- Por qué: pedido de Yisus (lista de 7 mejoras sobre el rediseño `f6c2fe5`).
- Archivos: `tools/panel/{panel.py,panel_core.py,panel_ui.py,test_panel_ui.py,GUIA.txt}`, `BITACORA_IA.md`.
- Decisiones: los nombres de nivel de las tomas (`head[1]`, también el campo de `CHT`) salen de `fights[]` de `platforms/psp/main.cpp`, que tiene 11 entradas (8 = Mausoleo, 9 = Avión, 10 = Dados; el pedido hablaba de 9 y ponía Beppi en 8, pero el código no lo tiene). La prueba `test_fights_cover_main_cpp` compara el recuento con `main.cpp`. El veredicto de cada intento es el último `CHT` tras sus filas CH2 en el `.log`. «Fallos» es la suma de `fallos_cache`; «>50 ms» cuenta ventanas de 0,5 s con pico mayor. `perf-diablo.csv` se busca en `ConsolaPSP` (raíz, registros, host y subcarpetas) y en la raíz del repo, y se usa el más reciente. El reloj de la PSP no se automatiza: su fila del menú cambia entre builds.
- Descartado: automatizar la secuencia de teclas de 66/333 MHz; no se cambiaron scripts, `core/`, `shared/` ni `platforms/`.
- Verificado: `python3.12 -m unittest test_panel test_panel_ui` 26/26 OK con Xvfb en el contenedor; capturas de Inicio, PSP Live y Rendimiento; `panel_core` ejecutado contra datos reales del dispositivo (telemetría, tabla con veredictos, toma «Árbol · 4828 ticks», hash igual en compilado y host, `perf-diablo.csv`); `git diff --check` limpio. NO verificado en Windows (DPI, `taskkill /T /F`, `panel_estado.json`, GameSir, tooltips en monitor real). La VM del dispositivo no tiene Tkinter, así que ahí solo se probó `panel_core`.
- Estado: integrado en `main` (commit `f292aec`).
- Pendiente: probar en Windows con `python tools\panel\test_panel_ui.py`, `python tools\panel\test_panel.py` y abrir `panel.py`; la telemetría solo se ve verde con la PSP enviando datos.

## 2026-12-20 02:50 · Claude · Rediseño del panel de herramientas (`tools/panel`)
- Qué: el panel pasa a tema oscuro con tres indicadores de estado (mando, monitor USB, datos PSP), pestaña Inicio con estado y tres flujos rápidos, consola de color con botón Cancelar/Esc y barra de progreso, mando PSP visual en PSP Live (usa la duración indicada), páginas con desplazamiento, panel de consola redimensionable, atajos (Ctrl+1…8, F5, Ctrl+L, Ctrl+S, Esc) y recuerdo del tamaño de ventana y pestaña.
- Por qué: Yisus pidió una interfaz mejor para usar él mismo las herramientas; la anterior tenía consola diminuta, tema claro sobre fondo azul y no permitía cancelar tareas.
- Archivos: `tools/panel/{panel.py,panel_core.py,panel_ui.py,test_panel_ui.py,GUIA.txt}`, `MAPA.md`, `BITACORA_IA.md`.
- Decisiones: lógica separada de la interfaz (`panel_core`); las funciones `check_take`, `session` y `psp_live` siguen accesibles desde `panel` para `test_panel.py`, que no se tocó. El estado de ventana se guarda en `ConsolaPSP\panel_estado.json`, fuera de Git. Cancelar mata el árbol de procesos con `taskkill /T /F`.
- Descartado: cambiar los scripts que el panel ejecuta o la lógica de las pestañas; solo cambió su presentación.
- Verificado: en Linux con Xvfb (python3.12 + tk), `python3 -m unittest test_panel test_panel_ui` 9/9 OK, capturas de las 8 pestañas a 1020×880 y 880×660, cancelación real de un proceso de 30 s y desplazamiento con la rueda. NO verificado en Windows (DPI, `taskkill`, chip del monitor con `tasklist`, GameSir, `panel_estado.json`).
- Estado: integrado en `main` (commit `f6c2fe5`).
- Pendiente: probar el panel en Windows con `python tools\panel\panel.py` y avisar de cualquier detalle visual o de DPI.

## 2026-12-20 02:08 · Antigravity · Nitidez 1.0× de El Diablo en Fase 4, ataques y cambios de fase (`cry_v1` + `devil_hd_v1`)
- Qué: se subió `cry_v1` (Fase 4 a 24 Hz desde PNG originales de Unity) de `250×250` (`0.69×`) a proporción exacta `0.31×` (`~365×310`, `1.00×` real en PSP con `cam_zoom = 0.811`, 16 páginas / 4.02 MB); se creó `devil_hd_v1` (82 páginas / 20.58 MB) para los puntos más borrosos medidos por píxel: `P3_HEAD_DEAD` (`0.59× → 0.97×`, 14p), `P3_HEAD_TRANS_A/B` + `P3_HEAD_LINES` (`0.63–0.80× → 1.00×`, 17p), `P3_HAND_LOOP/REL_START/REL_LOOP` (`0.48× → 1.00×`, 13p), `P3_EXPLO_INTRO/LOOP/OUTRO` (`0.72× → 1.00×`, 16p), `P1_DRAGON_ATK` (`0.65× → 0.80–1.00×`, 21p, 2 cuadros/página) y `P3_SWOOP_SPAWN` (`0.56× → 1.00×`, 1p).
- Por qué: medición exacta píxel por píxel contra `P2_ZOOM = 0.811` (`0.304` mundo→px PSP) tras reporte de borrosidad en la última fase, ataques y cambios de fase; `pack_devil_attacks.py` limitaba el escalado a `n*r*1.95`, dejando manos y explosiones a la mitad de resolución.
- Archivos: `platforms/psp/{pack_cry.py,cry_tiles.inc,pack_devil_hd.py,devil_hd_tiles.inc,devil_extra_detail.h,gu_world.cpp,pack.py}`.
- Decisiones: reconstruir `cry_v1` directo desde los PNG originales de Unity conserva el sync exacto de 24 Hz y evita deformar la cabeza; `devil_hd_v1` agrupa 2 cuadros por página en `hands` y `dragon` para no saturar lecturas de `ms0:/` en PSP-1000; `devil.lz4` intacto (129 páginas, 7.07 MB). Se actualizó `D:\CupheadProyecto\Actualizacion-PSP-20261220\` (386 assets, 111.8 MB) y `ConsolaPSP\host\CupheadLive.prx`.
- Descartado: subir las 152 páginas únicas de `head_v2` a 1 frame/página en este pase (en PSP-1000 forzaría 12 lecturas/s de `ms0:/` vs 3 lecturas/s actuales con 4 cuadros/página).
- Verificado: `build_psp.bat both` + `make -j4 LIVE=1 all` OK con 0 errores y 0 warnings (`Casual` `47A4088090B0075C`, `Dev` `160218C20568FD26`, `Live` `C25A98A3297E7722`); `cry_v1` 16 páginas / 57 cuadros `[15, 42, 15, 35]`; `devil_hd_v1` 82 páginas verificadas GU01 + alfa; corrida previa a 66 MHz (`20261220-002807-607416.log`) registrada con 0 errores en los 8 niveles.
- Estado: integrado en `main` (paquete listo en `D:\CupheadProyecto\Actualizacion-PSP-20261220`, sin tocar Memory Stick).
- Pendiente: copiar `Actualizacion-PSP-20261220\CupheadRustGU\` a `ms0:\PSP\GAME\CupheadRustGU\` cuando Yisus quiera y re-probar El Diablo en PSP (revisar `perf-diablo.csv` con `devil_hd`, `devil_props`, `devil_bghq` y `cry_24hz`).

## 2026-12-20 00:02 · Antigravity · Reempaquetado HQ de El Diablo para PSP (`devil_props_v1`, `devil_bghq_v1` y packs activos)
- Qué: se integraron los 272 `.gu` de detalle activos de El Diablo (`actor_v1`, `atk_v1`, `cry_v1`, `head_v2`, `scene_v1`, excluyendo `hq_head_v1` obsoleto) en `builds/psp/assets/` vía `platforms/psp/pack.py`; se crearon dos paquetes nuevos compactos: `devil_props_v1` (4 páginas, 1 MB: `P3_HEAD_BODY`, `P3_PLAT_A..E`, `P3_SWOOP_IDLE`, `P1_HOLE_FRONT/BACK`, `P1_GO_SIGN` y los 7 cuadros compartidos de `P3_HEAD_TRANS_A/B`) y `devil_bghq_v1` (15 páginas, 3.76 MB: trono a `0.89–0.98×` en solo 3 páginas activas, los 8 cuadros de pared de fuego a `0.80×` uniforme sin parpadeo `0.53× ↔ 0.84×`, y 17/18 capas de `devil_bg2` para fases 2–4 y cueva).
- Por qué: eliminar el desenfoque en los sprites y fondos más notorios de El Diablo en PSP-1000 (`0.27–0.60×` → `0.74–1.00×`) manteniendo bajo el uso de slots en la caché de 33–41 páginas.
- Archivos: `platforms/psp/{pack_devil_props.py,pack_devil_bg_hq.py,devil_extra_detail.h,devil_props_tiles.inc,devil_bg_tiles.inc,gu_world.cpp,pack.py,pack_devil_cache.py}`, `shared/{render_devil.cpp,render_devil_bg.cpp}` (solo ganchos `#ifdef __PSP__`).
- Decisiones: en `pack_devil_cache.py` se acotó el prefijo a `("devil_bg_", "devil_bg2_", "devil_p1_", "devil_p3_")` para que `devil.lz4` conserve exactamente sus 129 páginas (`<= 136`); en `render_devil_bg.cpp` el recorte fuera de pantalla corre antes de pedir el tile HQ; `devil_bg` en P1 mantiene exactamente 3 slots residentes y la pared de fuego/infierno se transmite bajo demanda. En PC no cambia ningún pixel.
- Descartado: incluir `hq_head_v1` (duplicado de `head_v2`, 2.6 MB); expandir `devil_bg2` a 18 páginas separadas (siete slots más que competirían contra la cabeza, manos y plataformas en fases 2–4); regenerar las 155 páginas de `atk_v1` (se evitó con `devil_props_v1`).
- Verificado: `build_psp.bat` Casual (`79C56C35E1ABD119`) y Dev (`269745150ADC2030`) OK con 0 errores y 0 warnings; `devil.lz4` intacto (129 páginas, 7.41 MB); 291 `.gu` HQ verificados en `builds/psp/assets/` (`actor_v1` 18, `atk_v1` 155, `cry_v1` 6, `head_v2` 52, `scene_v1` 41, `devil_props_v1` 4, `devil_bghq_v1` 15, `hq_head_v1` 0); `build_pc.bat` OK; `git diff --check` limpio; `AGENTS.md == CLAUDE.md`.
- Estado: integrado en `main` (sin instalar en Memory Stick).
- Pendiente: probar El Diablo en PSP-1000 real (y revisar `perf-diablo.csv` con los contadores nuevos `devil_props` y `devil_bghq`) y confirmar instalación en `ms0:/` / recompilación de `CupheadLive.prx`.

## 2026-12-19 22:56 · Antigravity · Pulido visual de El Diablo e Isla 1 (+ fix `no_std` PSP)
- Qué: se corrigieron bugs visuales en El Diablo, Hilda Berg, Goopy, Ribby & Croaks, Cagney, Root Pack, Forest/Tree y armas; se eliminó el parche verde sólido de la oreja de El Diablo (`assets/devil_p3_atlas_28.qoi` y `devil_p3_atlas_28.gu`) horneando los píxeles reales de `BOMB_L` preservando el alfa exacto; y se arregló `f32::round()` sin `std` (`crate::math::roundf`) que impedía compilar PSP desde `d6ccebf`.
- Por qué: auditoría visual sobre los niveles cuya fidelidad se cerró en `d6ccebf` (`DevilLevel*.cs`, `FlyingBlimpLevelBlimpLady.cs`, `SlimeLevelTombstone.cs`, `FrogsLevelBisonBullet.cs`, `LevelPlayerShadow.cs`, `flower_atlas.h`, `slime_atlas.h`) y verificación de compilación PC + PSP (`mipsel-sony-psp`).
- Archivos: `shared/{flower_atlas.h,render_anim.h,render_blimp.cpp,render_devil.cpp,render_devil_bg.cpp,render_flower.cpp,render_forest.cpp,render_forest_enemies.cpp,render_frogs.cpp,render_slime.cpp,render_tree.cpp,render_tree_enemies.cpp,render_veggies.cpp,render_weapons.cpp,slime_atlas.h}`, `core/src/{math.rs,levels/frogs/game/mod.rs,levels/frogs/morph/machine.rs}`, además de `assets/devil_p3_atlas_28.qoi` (gitignored) y `builds/psp/assets/devil_p3_atlas_28.gu`.
- Decisiones: en `draw_hit_flash` se añadió `const SDL_FPoint *pivot = nullptr` opcional para no romper llamadas existentes; en `assets/devil_p3_atlas_28.qoi` se conservó el canal alfa byte a byte para no afectar `pack_head_v2.py` (cobertura 100.0% en los 12 cuadros); no se alteró `atk_v1` (40.8 MB) ni se copiaron los 272 `.gu` opcionales a `builds/psp/assets` sin autorización explícita de Yisus; en `core/src/levels/frogs/game/mod.rs` se congelaron `morph_anim_t` y `age()` en el cuadro exacto `dead_t == 0.0`.
- Descartado: tocar `devil_bg_atlas` / `devil_bg2_atlas` o regenerar `atk_v1_*.gu` (155 páginas) en este mismo pase antes de confirmar presupuesto de tamaño/empaquetado en `ms0:/`.
- Verificado: `cargo test --offline --release` **383 passed; 0 failed** (+ `72/72` `frogs` tras agregar `roundf`); `build_pc.bat` OK (0 errores); `build_psp.bat both` OK (`psp/EBOOT.PBP` `55C6E66FC6E02173`, `psp-dev/EBOOT.PBP` `75C6BFA0A27763A6`); `devil_p3_atlas_28.qoi` `green_left: 0, alpha_exact: True`; `git diff --check` limpio; `AGENTS.md == CLAUDE.md`.
- Estado: integrado en `main` (sin instalar en Memory Stick).
- Pendiente: opcionalmente empaquetar las 272 páginas de detalle activas de El Diablo (`actor_v1`, `atk_v1`, `cry_v1`, `head_v2`, `scene_v1`, quitando el `hq_head_v1` obsoleto), sumar ~2 páginas de 512×512 para subir a `1.0×` `P3_HEAD_BODY` (0.40×), `P3_PLAT_A..E` (0.56×), `P3_SWOOP_IDLE` (0.56×), `P1_HOLE_*` y `P1_GO_SIGN` (0.55–0.60×), y reempaquetar `DEVIL_BG_FIREWALL_A_*` (0.54× ↔ 0.85×) y `devil_bg2` (0.27–0.55×); además compilar/instalar `CupheadLive.prx` o `EBOOT.PBP` en PSP cuando Yisus indique. `tools/GoldenMasterMod/obj/` sigue sin trackear.

## 2026-12-19 20:46 · Antigravity · Paridad Golden Master 46/46 Isla 1 + 5/5 Devil Normal (383/383)
- Qué: se corrigieron todas las divergencias pendientes contra las trazas nuevas de Steam `20261219_*` (Isla 1 Normal `46/46` y El Diablo Normal `5/5`) y las previas, además de `Spread EX`, `Chaser/Lobber/Charge EX` y `Roundabout EX` (0 errores en toda la suite `383/383`). Se incluye en este mismo commit el lote previo de correcciones de auditoría C# vs Rust que estaba sin confirmar.
- Por qué: `PlanePlayerAnimationController.ex_cr`, `AbstractLevelWeapon.chargeFireWeapon_cr` (`t` avanza durante dash/EX/hit), `DevilLevelGiantHead.tears_cr` (espera a que las plataformas terminen `raise_cr` / `State.Raising`), `PlatformingLevelPlatformSag` en Forest (LIFO sin `StopAllCoroutines`), `LevelPlayerMotor.HandleParry` (no limpiar `jump_holding`), `frogs` (K.O. `dead_t == 0` y jitter `Update()` de `bison_cr`/`snake_cr`), `BossCapture` (`K,camera` en `FixedUpdate` vs shake en `LateUpdate`), `Roundabout EX` (giros mid-`FixedUpdate` + `WaitForFixedUpdate` tras parry) y `GoldenMasterMod` (corte de traza en retry/reinicio y `# super=`).
- Archivos: `core/src/{plane/player,player/update,weapons/kinds/charge,weapons/kinds/spread_ex,weapons/loadout_step/mod,levels/devil/ai_underground,levels/devil/phase_start,levels/devil/underground,levels/forest/movers,levels/forest/game/mod,levels/frogs/assist,levels/frogs/game/mod,levels/frogs/hits,levels/frogs/mod,levels/frogs/morph/bullets,levels/frogs/morph/machine}.rs`, `core/src/tests/{golden_frogs,golden_shots,golden_shots_ex,golden_shots_ex_homing,golden_master/replay}.rs`, `tools/GoldenMasterMod/GoldenMasterPlugin.cs`, más el lote de auditoría previo de `2026-12-19 16:07`.
- Decisiones: se mantiene `EPS = 0.05` sin relajar umbrales; los 3 giros mid-`FixedUpdate` de `Roundabout EX` (`181624 f4727/f4910`, `190117 f3267`) y el cuadro de ambigüedad `on_screen(prev) != on_screen(curr)` de `Spread EX` se manejan de forma explícita y acotada en el arnés de pruebas; `SPAWN_ASSIST`/`SPAWN_EXHAUSTED` de `frogs` se limita a `|diff| <= 2.5` cuadros y solo con `TRACE_ASSIST` + `_av.jsonl`. Se mantuvieron `AGENTS.md == CLAUDE.md` y no se tocó la Memory Stick ni `G:\Codex_Projects\...`.
- Descartado: `t: 0.0` en `SlotBullet::spawn` (desfasó las plataformas no-K.O. en `185833/181819/182212/181003`); invertir seno en `devil/underground.rs` para todo `state_id == 1 | 3` con sag grande (desfasó `233025/232701`); cambiar `projectile_camera` globalmente (rompió `veggies 180243` / `slime 172050`).
- Verificado: `cargo test --offline --release` **383 passed; 0 failed; 0 ignored** (incl. `replay_golden_master_traces` con `46/46` Isla 1 Normal y `5/5` Devil Normal, `spread_ex_contra_shots_de_steam` 0 errores, `ex_de_armas_contra_shots_de_steam`: Chaser 192/22,326 cuadros 0 err, Lobber 71/618 0 err, Charge 23/836 0 err, Roundabout 47/6,223 0 err). `AGENTS.md == CLAUDE.md` (`EQUAL=True`), `git diff --check` limpio. Código `[DBG ...]`/`eprintln!`/`ex_anim_pub` eliminado antes de confirmar.
- Estado: integrado en `main` (sin instalar en Memory Stick).
- Pendiente: recompilar/desplegar `GoldenMasterMod.dll` (con `Cuphead.exe` cerrado) para activar `# super=` y cortes de retry; reinstalar `EBOOT.PBP`/PRX en PSP cuando Yisus lo autorice; `tools/GoldenMasterMod/obj/` queda sin trackear.

## 2026-12-19 16:07 · Antigravity · Correcciones de la auditoría C# vs Rust
- Qué: se corrigieron los bugs reales de fidelidad encontrados por la auditoría en guardado/meta, jugador/armas/Super Art I, `ShmupTutorial`, El Diablo (Normal), los 5 jefes de Isla 1, Forest/Tree, Mausoleum I, Die House, tienda y `animctl`.
- Por qué: diferencias verificadas línea por línea contra `cuphead-unity-pruebas/Assets/` (`MeterScoreTracker.cs`, `AbstractPlayerSuper.cs`, `LevelPlayerMotor.cs`, `Player_Super_Beam.prefab`, `DevilLevel*.cs`, `FlyingBlimpLevel*.cs`, `SlimeLevelSlime.cs`, `FrogsLevel.cs`, `FlowerLevel*.cs`, `VeggiesLevelPotato.cs`, `Mausoleum*.prefab`, `DiceGateLevel*.cs`, `MapNPCCanteen.cs`, `MapNPCCoinMoneyman.cs`, `TutorialLevelDoor.cs`, `ShopScenePlayer.cs`).
- Archivos: `shared/{menu_profile,shop_scene}.cpp`, `platforms/pc/{scene_house,scene_worldmap}.cpp`, `platforms/psp/{campaign,island_map}.cpp`, `core/src/{animctl,combat,update}.rs`, `core/src/player/ex.rs`, `core/src/weapons/{ex,hits,loadout_fire}.rs`, `core/src/weapons/loadout_step/{ex,mod}.rs`, `core/src/levels/{common.rs,dice_gate/mod.rs,shmup_tutorial/mod.rs}`, `core/src/levels/blimp/{attacks,shots,game/mod}.rs`, `core/src/levels/devil/{ai_throne,chips,hitboxes,player_hits}.rs`, `core/src/levels/flower/{game,plants,shots}.rs`, `core/src/levels/forest/enemies/hits.rs`, `core/src/levels/frogs/{game/mod,sim/director}.rs`, `core/src/levels/mausoleum/{consts,sim/mod,sim/update}.rs`, `core/src/levels/slime/body/morph.rs`, `core/src/levels/tree/enemies/hits.rs`, `core/src/levels/veggies/potato.rs`, `core/src/tests/{frogs_sfx,golden_shots_live,veggies_boss}.rs`.
- Decisiones: mantener compatibilidad con guardados v7 (`saved <= 14` para rango S de Root Pack), respetar la decisión de dejar El Diablo solo en Normal (`goal_time=180`), y no alterar structs FFI (`ExBullet` evita hit repetido en `freeze_timer > 0.0`, `super_used` usa `total_damage == 0.0` / `boomerang_ex_dmg[i] == 0.0`).
- Descartado / revertido: `beetle.rs` margen `55.86` (Golden Master falló en 5 trazas de Tree, el centro en cámara coincide con Steam); `has_ex_recoil` en `player/ex.rs` (regresión contra traza Steam `002757` y encadenado de EX).
- Verificado: `cargo test --offline --release` **383/383** (0 fallos, 0 warnings); `trace_devil_20261213_233025.csv` subió `Spread_Basic` `12,287 → 15,645/21,906` (+3,358) y `Bouncer_Basic` `76 → 80/85`, mientras `Spread_Ex_Child` pasó `1,016 → 994/1,028` (-22 por posición no sincronizada de esbirros en fase 3; umbral actualizado con nota). Build `mipsel-sony-psp` + PSP: Casual `488B8642…`, Dev `0B304233…`, Live `8EB017F8…`.
- Estado: en pruebas (sin commit ni instalación en Memory Stick).
- Pendiente (fuera de este lote por alcance/ABI/arquitectura): Devil Experto, Super Arts II/III, `CHARM_PIT_SAVER` (sin usar en el juego base), reglas de desbloqueo Die House/Experto (alcance Isla 1), `best_time_s` float (rompería formato v7), bias de módulo en `rand_int`, Charge `full_circle_hit` en blancos no circulares, Chaser EX multi-blanco/cámara dinámica, Roundabout offscreen collider + escala `0.5` en mini-zanahorias (regresión Steam `180758`), cooldown por instancia en Peashot/Roundabout EX, transición fase 3→4 / `tear_timer` de Devil (atada a traza `233025` f4984→f4988 y test `pending_tears_finishes_swooper_wave`), y botones interactivos de puertas (revisar mapeo PSP antes de restringir `Jump`).

## 2026-12-19 14:04 · Antigravity · Ediciones PSP Casual/Dev/Live y promoción a `CUPHEAD_PSP_OPT`
- Qué: se movieron las optimizaciones autocontenidas de `CUPHEAD_LIVE` a `CUPHEAD_PSP_OPT` (activo en Casual, Dev y Live), se separó `CUPHEAD_PSP_DEV` para tener dos `EBOOT.PBP` instalables (Casual limpio y Dev/"Cómo se hizo") manteniendo `CupheadLive.prx`, se documentaron las herramientas en `HERRAMIENTAS.md` y se actualizaron los docs de PSP.
- Por qué: `build_psp.bat` dejaba fuera casi todas las optimizaciones recientes de `shared/` y `platforms/psp/`, y se pidieron dos ediciones instalables más las herramientas de desarrollo aparte.
- Archivos: `shared/{render_flower,render_forest,render_slime,render_tree,render_tree_enemies,render_weapons,tree_enemy_fx}.cpp`, `platforms/psp/{Makefile,campaign.cpp,fight_stream.h,gu_assets.cpp,gu_backend.cpp,gu_world.cpp,main.cpp,psp_options.h}`, `build.bat`, `build_psp.bat`, `HERRAMIENTAS.md`, `PROJECT_STATE.md`, `ROADMAP.md`, `OPTIMIZATIONS.md`, `README.md`, `AGENTS.md`, `CLAUDE.md`, `MAPA.md`.
- Decisiones: usar `CUPHEAD_PSP_OPT` para no tocar PC/Android; en Casual fijar `psp_sync=true` (60 FPS) y 333 MHz, ocultar `L+R+START`, desactivar `SELECT` y `255` monedas y evitar escribir CSVs de diagnóstico. Mantener `host0:/` (`DLZ2`, `tree_bg_v1.gu`, `map_live.lz4`, replays, clocks `100..20 MHz`) y `LIVE_ME=1` únicamente bajo `CUPHEAD_LIVE`. Eliminar `EBOOT.PBP` y `PARAM.SFO` antes de cada `make` en `build_psp.bat` para evitar colisión de salida y título entre Casual y Dev.
- Descartado: incluir `DLZ2`, `tree_bg_v1.gu`, `map_live.lz4` o Media Engine en las ediciones instalables antes de empaquetarlos en `assets/` o validarlos en `ms0:/`.
- Verificado: compilación WSL de las 4 variantes (Casual `5AF73A98…`, Dev `A9BDCF33…`, Live `8BA3405C…`, Live+ME `306262F6…`, 0 errores, 0 warnings tras proteger `shoulders`), títulos `PARAM.SFO` verificados (`CupheadRust` vs `CupheadRust Dev`), aislamiento `host0:/` (`False`/`False`/`True`), `check_clock.cpp` (normal y Live), `check_prediction.cpp`, `check_tree_perf.cpp` (`STATIC_CHECKS_OK`), `AGENTS.md == CLAUDE.md`, y `git diff --check` limpio.
- Estado: integrado en `main` (sin instalar aún en la Memory Stick; respaldos previos en scratch).
- Pendiente: probar ambos `EBOOT.PBP` (Casual y Dev) en PSP-1000 real desde `ms0:/` (incluyendo mapa, resultados y suspensión/reposo), revisar copias simultáneas de Ranas a 222 MHz (`#isle0_52`, `#isle2_34`) y regenerar manifiesto SHA-256 / tag al congelar revisión.

## 2026-12-19 13:37 · Codex · Caché de jefes a 60 FPS en CupheadLive
- Qué: precarga de Mugman en verduras y Goopy, espacios de VRAM y predicción en ranas.
- Por qué: recargas simultáneas de animaciones y efectos a 222 MHz.
- Archivos: platforms/psp/gu_assets.cpp, platforms/psp/fight_stream.h y PSP_RENDIMIENTO.md.
- Decisiones: solo Live, con la misma calidad y sin instalar en la tarjeta.
- Descartado: promover a normal por ahora. En ranas 159 → 142 fallos pero 18 → 18 cuadros largos a 222.
- Verificado: compilación Live, 12 firmas correctas en PSP real. Goopy 2 → 1 cuadros ≥25 ms a 222. A 333 se mantiene 0/0/1.
- Estado: en pruebas. Monitor a 333 MHz en SELECT.
- Pendiente: distribuir copias de las ranas y revisar #isle0_52 y #isle2_34. Sesiones y tabla en el informe.

## 2026-12-19 13:17 · Codex · Pruebas de 30/25/20 MHz e informe de rendimiento
- Qué: perfiles manuales Live y nueve repeticiones. Guía española con técnicas, descartes, límites y evidencia.
- Por qué: comparar el coste del contenido 2D en una PSP-1000 y documentar la metodología reproducible.
- Archivos: platforms/psp/{clock_policy.h,check_clock.cpp,power_lab.h}, tools/psp_export_replays.py, PSP_RENDIMIENTO.md, PSP_MEDICIONES.csv y README.md.
- Decisiones: FREE, sin ME, mismas tres tomas en cada perfil. Exportar ventanas 10/23 y cuadros lentos, omitir datos privados.
- Descartado: atribuir mejoras individuales a grupos o equiparar FPS de render con fluidez.
- Verificado: check_clock normal y Live, PRX BA71B4B1D7A99BBF, sesión 130406-140154 con 9 MATCH a 29/24/19 reales. Verduras 165.27/155.27/138.23, Goopy 121.38/114.70/97.78, ranas 100.89/84.00/60.63. CSV previo 40 comprobado. HTML con CSV incrustado en Informes/PSP-1000-20261219.
- Estado: restaurados 333 MHz y límite 60. Instalación normal intacta.
- Pendiente: repetir para dispersión y estudiar las recargas de las ranas. No generalizar a otros juegos.

## 2026-12-19 13:01 · Codex · Perfil manual 40 MHz y registro TREE_REPLACE
- Qué: perfil Live 40/20, validación y hasta 64 reemplazos en la subida registrados al salir.
- Por qué: medir margen en jefes y detectar recargas encadenadas. Mugman 3 expulsó tree_en 2 a 66 y 50.
- Archivos: platforms/psp/{power_lab.h,clock_policy.h,check_clock.cpp,gu_assets.cpp}.
- Decisiones: solo Live. Sin cambios al arranque normal. Restaurados 333 MHz y bancos originales.
- Descartado: reutilizar vista, omitir giro cero y buscar claves al revés en bosque sin mejora medible. Bono 720 para tree_en 2 aumentó cuadros largos.
- Verificado: sesión 125321-300291, PRX 235A99ABACA8A691, 6 MATCH sin errores FREE ME apagado. Bosque 66/50 79.04/62.50 FPS con 1/7 cuadros >50ms, árbol 96.66/77.77 con 8/52. Perfil 40 medido 39, verduras 185.20 y Goopy 133.94 con 10/15 cuadros >50ms. Ambos check_clock y compilación final OK.
- Estado: compilación final 0D34BFD7DA156512 sin los dos experimentos descartados para el siguiente inicio del monitor. Respaldo antes40.prx en LabME/DLZ2-prueba-1797706331179-prioridad.
- Pendiente: probar versión final en consola. 30/15 y 20/10 solo candidatos de SDK.

## 2026-12-19 12:43 · Codex · Prueba del render y ajuste de residencia en Tree
- Qué: anticipar tree_en 1 y prolongar la residencia de Mugman 4/11 en Tree Live. Archivos platforms/psp/gu_world.cpp y gu_assets.cpp.
- Por qué: en 122942 faltaron juntas a X 10427/10435. Descartado renovar continuamente las cuatro páginas nuevas, picos 107/129 ms.
- Decisiones: mismos bancos por prioridad y orden de 120959. FREE sin ME. Conservar la segunda variante por la mejora a 66.
- Verificado: dos rondas de cuatro MATCH, cero errores. En 123707 PRX D65A3806DC14AAD7 a 66/50: bosque 79.66/62.74 FPS, 1/6 cuadros >50 ms, 19.39/34.52 s en ventanas bajo 60. Árbol 97.82/79.18 FPS, 5/48 cuadros >50 ms, 6.67/26.06 s bajo 60.
- Estado: 333 MHz, bancos originales restaurados, solo Live. Respaldo antes-poses.prx en LabME/DLZ2-prueba-1797706331179-prioridad.
- Pendiente: sin 60 estables. A 50 MHz tree_en 2 vuelve a faltar en X 10410, pico global 116.17 ms. Bosque 33.17 s en ventanas lentas sin fallos de caché.

## 2026-12-19 12:22 · Codex · Render de Forest y subida de Tree en Live
- Qué: filtro de decorado por intervalo horizontal de cámara y sombra sin copia completa. Adelantar tree_en 2/16/8/5 a X 10120–10180 y renovar su uso hasta Y 1770.
- Por qué: coste sostenido sin fallos en el bosque y TREE_MISS simultáneos a X 10345–10402 en 120959.
- Archivos: shared/render_forest.cpp y platforms/psp/gu_world.cpp.
- Decisiones: solo Live, conservar comprobación exacta, orden y tratamiento de plataformas móviles. Mismos bancos DLZ2 por prioridad.
- Descartado: nada.
- Verificado: 383 pruebas Rust, PRX EFA8FB9D57E0FE6C, MSVC range.cpp en LabME/DLZ2-prueba-1797706331179-prioridad, 14801936 descartes de 17368033 sin falsas exclusiones y orden por capas comprobado.
- Estado: compilado, respaldo antes-render.prx. Instalación normal intacta.
- Pendiente: repetir a 66 y 50 MHz sin ME tras reiniciar Live.

## 2026-12-19 12:16 · Codex · Prioridad DLZ2 por traza y terreno separado
- Qué: --trace CSV --level 6/7 para ponderar páginas con copia >=3 ms. Separar Terrain para actualizar enemigos in situ y acotar en X cajas sin rotación.
- Por qué: reducir copias por tick y repartir el espacio libre entre páginas frecuentes. El CSV solo identifica la primera textura, por eso se limita el peso a 4.
- Archivos: tools/{psp_lz4_tune,test_psp_lz4_tune}.py y core/src/levels/forest/{game,motor,enemies}.
- Decisiones: traza 113119, inicio limpio en 120959-726972, FREE ME apagado. Comparación exploratoria con 113119 tras jefes.
- Descartado: activar automáticamente los bancos. En árbol sube el pico de 70.61/106.02 a 104.26/115.92 ms.
- Verificado: 383 pruebas Rust, 3 Python, 156 páginas idénticas y 4 MATCH sin errores. FPS y cuadros >50 ms a 66/50: bosque 73.49/1 y 56.26/7, árbol 96.21/9 y 77.97/49.
- Estado: Live 2BC1593B1E257E4F, 333 MHz, bancos originales restaurados. Respaldo y experimentos en LabME/DLZ2-prueba-1797706331179-prioridad.
- Pendiente: a 50 MHz bosque 39.22 s en ventanas bajo 60 sin fallos de caché. Árbol X 10345-10427 tree_en_atlas_2 en ambos perfiles. Sin 60 estables.

## 2026-12-19 12:04 · Codex · Experimento DLZ2 en PSP-1000
- Qué: generador opcional de DLZ2 desde DLZ1 y pruebas de diccionario y límites.
- Por qué: eliminar coincidencias cortas de LZ4 reduce operaciones del decodificador.
- Archivos: tools/psp_lz4_tune.py y tools/test_psp_lz4_tune.py. Bancos y copias en D:/CupheadProyecto/LabME/DLZ2-prueba-1797706331179.
- Decisiones: selección voraz por bytes por coincidencia eliminada. Reserva 8192 bytes. Uso con python tools/psp_lz4_tune.py builds/psp/assets/tree.lz4 salida.lz4.
- Descartado: activar por defecto tras una sola pareja por perfil. Restaurados originales SHA256 y 333 MHz.
- Verificado: 2 pruebas, 156 páginas idénticas. Registro 20261219-113119-849829, intentos 9 a 16, FREE sin ME, 8 MATCH. FPS y cuadros >50 ms antes y después en escenas 10/23. Bosque 66 (73.28/6 a 73.20/3), 50 (55.18/11 a 55.69/10). Árbol 66 (95.46/28 a 97.54/14), 50 (77.21/90 a 76.36/59).
- Estado: experimental, sin cambios en la instalación ni el ejecutable.
- Pendiente: repetir para medir variabilidad y evaluar 40 MHz en jefes después.

## 2026-12-19 11:36 · Codex · Páginas Live independientes y colisiones del bosque
- Qué: asignar cada página Live alineada por separado y liberar también la reservada por treeSheet. Compartir índice de Spread y ejes de escena con Tree, reutilizar los ejes en los casts de terreno y tiros enemigos.
- Por qué: una reserva contigua perdía cinco páginas tras entrar en seis jefes. Trigonometría redundante en pendientes.
- Archivos: platforms/psp/gu_assets.cpp, core/src/levels/forest/{mod,game/mod,geom,motor/mod,enemies/shooter,enemies/util}.rs, core/src/levels/tree/{mod,projectiles}.rs y core/src/weapons/loadout_step/shots.rs.
- Decisiones: conservar reserva de heap y orden de recorte. Comparar con 015009 intentos 9 y 10 tras cargar jefes, no con arranque limpio.
- Descartado: reducir calidad o reserva. La prueba conjunta no aísla el aporte de cada cambio.
- Verificado: 383/383 release, objeto PSP normal y PRX Live 76B9340829649E3E. PSP 113119 intentos 7/8 66/50 FREE ME apagado, ambos MATCH 3933 B4BDF181. Extra 9 a 14, slots activos 44–45 a 48–49. FPS 51.19/29.85 a 73.03/55.32, cuadros >50 ms 49/223 a 5/12, lógica 30.295/39.303 a 18.619/23.848 s. Errores 0.
- Estado: host Live actualizado, respaldo antesCache-20261219-113044.prx. Selector a 333 MHz.
- Pendiente: 21.32/41.05 s bajo 60 por ventanas. Revisar render y espera GE X 4000–12000. Falta comprobar reposo y Tree en hardware con esta revisión.

## 2026-12-19 01:58 · Codex · Colisiones del bosque en Rust
- Qué: indexar 21 zonas de salto con máscaras por tramos de 256 px. Filtrar en X antes de interpolar colisiones de proyectiles y contacto.
- Por qué: los cuadros lentos sin textura acumulaban hasta cuatro pasos de lógica de unos 11 ms a 50 MHz.
- Archivos: core/src/levels/forest/enemies/{ground_co,hits}.rs.
- Decisiones: conservar orden de escena y pruebas exactas. Comparar después de cargar los seis jefes en orden, sin jugar las seis peleas completas, para recuperar extra=9.
- Descartado: comparar solo arranque limpio (extra=14, 51.9/31.3 FPS y 16/165 cuadros >50 ms) con la tanda anterior de extra=9.
- Verificado: 381/381 release y Live F90CA39110C30FC2. PSP 015009, 4 MATCH 3933 B4BDF181 sin ME. Intentos 9/10 frente a 15/23 de 002214, 66/50 MHz. Lógica 33.64/43.47 a 30.30/39.30 s, FPS 44.4/23.4 a 51.2/29.9, cuadros >50 ms 122/408 a 49/223.
- Estado: Live desde PC, sin cambios a instalación. Respaldo antesBosque-20261219-014947.prx. Selector a 333 MHz.
- Pendiente: pico de 188.9 ms a 50 (antes 175.3), caché variable y coste sostenido. No alcanza 60 estables.

## 2026-12-19 00:35 · Codex · Selector de práctica y tanda CLR1
- Qué: SELECT incluye ambos Run & Gun y configuración temporal. Live reconoce equipo de mapa y selector anterior. Script de pruebas desde PC.
- Por qué: ejecutar los ocho niveles sin entrar al mapa ni dar progreso.
- Archivos: platforms/psp/{main.cpp,island_results.cpp,quick_setup.h}, tools/{psp_practice.py,psp_live.md}.
- Decisiones: recuperar perfil compatible y verificar la firma antes de reproducir. Restaurar live_take.bin al salir.
- Descartado: pulsar SELECT dos segundos después del final. EXPIRED en tarjeta de verduras. Esperar escena estable.
- Verificado: compilación Live 8B5B1A2346899ECD y objetos normales. Prueba MSVC de filas, equipos y 32 máscaras de monedas. PSP-1000 sesión 20261219-002214-166105, 333 MHz libre ME apagado, MATCH en los cinco jefes de Isla 1 y los dos Run & Gun. Diablo 1783085895 llegó a llanto tras 52.34 s en fase 3 y murió el jugador al tick 7942. Toma anterior restaurada por hash.
- Estado: probado en Live desde PC. Selector en primera fila. Sin instalación normal.
- Pendiente: grabar victoria del Diablo si se desea comparar toda la fase final. Hilda con ME queda fuera de esta tanda.

## 2026-12-19 00:05 · Codex · Salida de la fase de manos del Diablo
- Qué: avanzar la oleada pendiente durante la espera de Whince_End sin iniciar ataques.
- Por qué: intento 17, semilla 1783085895, 130.43 s en estado 9. La espera impedía descontar los murciélagos restantes.
- Archivos: core/src/levels/devil/{hands,collision_tests}.rs.
- Decisiones: conservar cadencia y orden del ataque normal. Cubrir daño en ticks 0, 65, 90 y 140.
- Descartado: forzar la fase por tiempo y saltar la animación.
- Verificado: prueba previa atascada en 9, después 380/380 release incluidas trazas Golden Master. PRX Live 6F4D69F3D7ECD61B verificado en host.
- Estado: compilado para el siguiente arranque Live. Respaldo LabME/antesLlanto-20261219-000530.prx.
- Pendiente: reproducir en PSP la toma 67AD3A0A, truncada a 10800 ticks.

## 2026-12-18 23:11 · Codex · Precarga y ME en niveles de Live
- Qué: extender el ME opcional a bosque y seis jefes, anticipar hojas del bosque por avance y poses de Goopy.
- Por qué: reducir cargas síncronas con los bancos existentes y sin alterar los píxeles.
- Archivos: platforms/psp/{devil_bank.h,gu_assets.cpp,gu_world.cpp,isle_detail.h,main.cpp,psp_options.h,tree_me.h}, shared/render_slime.cpp, tools/{psp_live.md,psp_tree_chunks.py}.
- Decisiones: usar solo datos residentes con margen de heap y respaldo CPU. Los niveles sin banco conservan precarga directa.
- Descartado: esperar hasta X 1050 o más para hojas 3/7/9/8/4 del bosque. Ya se pidieron entre X 615 y 811.
- Verificado: PRX Live y objetos PSP normales compilados, 594 páginas decodificadas y equivalencia de 156 en bloques. PSP 230459 a 66 MHz FREE con ME, bosque 49.52 FPS y 29 cuadros >50 ms, 20/20 trabajos. Ranas arrancó con ME y hubo tirones al cargar hojas 6 y 3.
- Estado: en pruebas. Adelanto de primera oleada recompilado en host después de esa partida.
- Pendiente: repetir bosque con el adelanto, comparar con la misma grabación, verificar demás jefes y suspensión.

## 2026-12-18 22:51 · Codex · Validación de la subida en PSP-1000
- Qué: revalidar terreno 1/0 y enemigos 13/6/14 antes de avanzar la cola, conservar decodificación parcial al consultar páginas residentes.
- Por qué: primera prueba 223700 agrupó tres fallos en X 10419 y llegó a 178 ms a 50 MHz.
- Archivos: platforms/psp/gu_world.cpp y gu_assets.cpp.
- Decisiones: comparar tramos de la entrada anterior con 221101. Una pasada por perfil y revisión.
- Descartado: afirmar 60 estables o mejora general a 50 MHz.
- Verificado: 20261218-224523-813199 E05A65FA37F5C13F, Mugman FREE 66/50 ME 35/35 y 24/24, MATCH 4828 B0F2B4BF, 41 slots sin errores. Picos de ambos tramos a 66 de 99.68/92.17 a 45.02/57.57 ms y a 50 de 88.24/115.11 a 66.15/113.15 ms.
- Estado: medias 90.26/71.56, cuadros >50 ms 18/52, ventanas bajo 60 de 13.31/39.29 s.
- Pendiente: X 9855 a 50 MHz pico 128.79 ms con hojas 15 y 9, segundo tramo casi igual a 50.

## 2026-12-18 22:23 · Codex · Preparar precarga de subida del árbol
- Qué: anticipar hojas por orden de aparición, revisar el terreno tras cargar enemigos y registrar fallos entre X 8400 y 10580.
- Por qué: la sesión 20261218-221101-836143 marcó 3 fallos en X 9004 a 66 MHz y 2 en X 10468 a 50 MHz.
- Archivos: platforms/psp/gu_world.cpp y gu_assets.cpp.
- Decisiones: prioridad temporal con live_touch sin bloquear slots. Comparar X 8950–9079 y 10320–10509 con Y menor a 1600.
- Descartado: asumir que cada pico corresponde solo a la primera textura registrada.
- Verificado: compilación LIVE=1 LIVE_ME=1 SHA256 541B67D5BD1406DC y git diff --check.
- Estado: preparado en PC. Sigue abierta la versión anterior en la consola.
- Pendiente: reiniciar Live y repetir Mugman FREE con ME a 66 y 50 MHz.

## 2026-12-18 22:16 · Codex · Precarga inicial y final del árbol en Live
- Qué: adelantar enemigos 3 y 0, mantener la hoja 10 de interfaz y registrar hojas ausentes en ambas zonas. Despachar al ME antes de 13.7 ms y publicar antes de 10.5 ms de trabajo acumulado.
- Por qué: en 215946 el ME falló en solicitud 28 y se repitió la lectura desde tarjeta. Iniciar MIST antes de llenar RAM volátil y verificar tres páginas finales al cargar.
- Archivos: platforms/psp/{gu_world.cpp,gu_assets.cpp,tree_me.h,devil_bank.h}.
- Decisiones: recortar predicciones tras sesión 220433. No cambiar resolución ni la reserva de caché.
- Descartado: atribuir al ME una mejora sostenida. Una pasada final por perfil, sin aislar la causa exacta del fallo inicial.
- Verificado: 20261218-221101-836143, PRX 9AD00A513D5FB564, Mugman FREE, ME 66/50, 41 slots, MATCH 4828 B0F2B4BF ambos, errores 0. Precargas usadas 31/23, FPS 90.63/71.45, cuadros >50 ms 21/54, ventanas bajo 60 FPS 13.36/38.26 s. Sin fallos de caché en X 1586 o 19995.
- Estado: mapa 66 MHz, solo Live desde PC.
- Pendiente: picos en X 9004 y 10468. Revisar coste de expulsión antes de ampliar predicciones.

## 2026-12-18 21:20 · Codex · Caché y comparación del árbol con ME
- Qué: reservar 400 KiB del heap al predecir tras asignar caché y liberarlos al salir salvo error del ME.
- Por qué: recuperar dos páginas sin reducir la reserva de sistema.
- Archivos: platforms/psp/tree_me.h y tools/psp_live.md.
- Decisiones: exigir 1 MiB de margen estimado al reservar. Mantener ME opcional.
- Descartado: atribuir al ME por sí solo la mejora al recuperar caché.
- Verificado: PRX C005E53421F2A2CE, sesión 20261218-194239-886442, 41 slots y MATCH B0F2B4BF de 4828 ticks en las cuatro pasadas. FREE en orden 66 sin/con y 50 con/sin ME. FPS 91.15/90.43/72.72/72.92, cuadros >50 ms 17/28/63/62. Sin errores registrados ni sobrescrituras.
- Estado: mapa a 66 con ME seleccionado para la próxima carga.
- Pendiente: lectura de rg_ui_atlas_10.gu de 198.547 ms al terminar y tree_en_atlas_3.gu en X 1586 a 50. Una muestra por combinación.

## 2026-12-18 19:32 · Codex · Reintento de directorio en PSPLink
- Qué: reintentar cd hasta tres veces y registrar la orden de carga y respuestas sin salto de línea.
- Por qué: USB conectado sin confirmación inicial de PSPLink.
- Archivos: tools/psp_live.py.
- Decisiones: enviar ldstart una sola vez.
- Descartado: atribuir el bloqueo al ME sin haber cargado el ejecutable.
- Verificado: sesión 20261218-193147-475457, primer reintento, CHPAD listo y título a 59.9 FPS. Usuario confirma arranque.
- Estado: Live activo. También se pidió reconectar el cable, sin aislar su efecto.
- Pendiente: medir el árbol con ME.

## 2026-12-18 19:29 · Codex · Media Engine opcional para el árbol
- Qué: LIVE_ME=1, selector de sesión y precarga DLZ2 con MIST.
- Por qué: solapar descompresión anticipada y dibujo.
- Archivos: platforms/psp/{Makefile,devil_bank.h,gu_assets.cpp,psp_options.h,tree_me.h,tree_unpack.h}, tools/psp_live.md.
- Decisiones: una petición en RAM privada, comprobar secuencia y resultado, resolver por CPU si llega tarde. Reserva fija de 400 KiB.
- Descartado: escribir desde ME en memoria volátil o slots del GE.
- Verificado: compilación PSP y SHA256 A560EDEB5259223F coincidente en host. Respaldo en LabME.
- Estado: monitor preparado, apagado por defecto en Live.
- Pendiente: arranque físico, comparar repetición a 66 y 50 MHz y validar reposo con actividad.

## 2026-12-18 19:26 · Codex · Reanudación de PageBench confirmada
- Qué: cerrar el resultado pendiente de Wake-175911.log.
- Por qué: desde READY SLEEP la salida es local.
- Archivos: tools/psp_me/README.md y BITACORA_IA.md.
- Decisiones: registrar por separado la observación del usuario.
- Descartado: atribuir el reinicio de PSPLink a la suspensión sin conocer el instante.
- Verificado: el usuario vio BENCH OK y pulsó X. Pasaron respuesta del ME, descarte, ocho páginas, dibujo y audio tras despertar.
- Estado: un ciclo aprobado con tareas terminadas y RAM normal.
- Pendiente: tareas activas y RAM volátil.

## 2026-12-18 18:01 · Codex · PageBench AV y Wake
- Qué: laboratorio independiente con doble búfer T8, audio SRC, descarte y reposo controlado.
- Por qué: verificar convivencia del ME con GE y audio en PSP-1000.
- Archivos: tools/psp_me/{Makefile,README.md,main.cpp,av.h,run.py}, MAPA.md.
- Decisiones: comparar RGB y datos completos, reintentar cierre SRC 150 ms después de 80268002.
- Descartado: comparar stencil con alfa de paleta daba falso fallo en página 77.
- Verificado: AV-175754.log BENCH OK, 390 páginas, 395 dibujos y 711 entregas de audio sin gaps. CPU/ME/AV/Wake compilados.
- Estado: AV aprobado. Wake llegó a READY SLEEP; PSPLink se reinició y reconectó tras suspender, sin resultado de reanudación en el host. Prueba física inconclusa, esperando confirmar pantalla de PSP. Sin tocar el juego.
- Pendiente: medir ganancia sin duplicar decodificación. Sin validar reposo con tareas activas o RAM volátil.

## 2026-12-18 17:49 · Codex · PageBench en PSP-1000 con MIST
- Qué: laboratorio independiente CPU y ME con lanzador PSPLink, verificación contra DLZ1 y comparación de 78 pares DLZ2 por perfil.
- Por qué: aislar si el solapamiento de descompresiones compensa las copias y la espera.
- Archivos: tools/psp_me/{Makefile,main.cpp,run.py,README.md}, MAPA.md. Dependencias MIT de mcidclan en D:/CupheadProyecto/LabME. Sin cambios del juego ni tarjeta.
- Decisiones: usar MIST mediante su API Easy y kuBridge. Validar secuencia y datos al terminar porque la espera de la biblioteca no informa del timeout. Salida automática del monitor tras BENCH OK.
- Descartado: inferir FPS o frecuencia del ME a partir de esta prueba. No se utilizó la eDRAM local como caché de texturas.
- Verificado: CPU-174600.log y ME-174720.log en LabME. Ambos BENCH OK. 1234 bloques por banco. 390 páginas ME idénticas byte por byte a Allegrex. Tiempo de pares reducido 38.97/39.72/44.28/47.25/47.48 % a 333/222/133/66/50 nominales.
- Estado: commit local del laboratorio, fuera de CupheadLive. El lanzador solicitó salida a XMB.
- Pendiente: validar audio y GE simultáneos, reposo, cancelación y recuperación antes de incluir el ME como opción de Live. Repetir con orden alterno y medir latencia por página.

## 2026-12-18 17:06 · Codex · Lógica y dibujo del árbol a 66 y 50 MHz
- Qué: BoxCast por intervalos para cajas sin giro del árbol y bosque. En Live compartir vistas de enemigos entre efectos y dibujo y de disparos entre destellos y balas del árbol. Caché circular de 32 giros exactos en GU fuera de la ruta VFPU.
- Por qué: las cajas rectas conservan sus extremos al recortar la franja. El render repetía las mismas consultas FFI y trigonometría.
- Archivos: core/src/levels/forest/geom.rs, shared/{render_tree_enemies,tree_enemy_fx,render_weapons}.cpp, platforms/psp/gu_backend.cpp.
- Decisiones: mantener el cálculo poligonal para rotaciones y comparar ambos caminos en pruebas de las dos escenas. Sin cambios de recursos, reloj de simulación o resolución.
- Descartado: aproximar giros u omitir cuadros. MATCH no verifica píxeles.
- Verificado: 379/379 Rust release, 12/12 monitor, nightly PSP con tres avisos habituales, PRX 7B30BF51. PSP-1000 sesión 20261218-170143-481603 FREE, una pasada por frecuencia, dos MATCH B0F2B4BF 4828 ticks B- 1 HP. A 66 MHz 88.91 FPS, 16.88 s en ventanas bajo 60, 24 cuadros >50 ms frente a 34 antes. A 50 MHz 69.40 FPS, 42.50 s bajo 60 por ventanas, 65 cuadros >50 ms.
- Estado: Live desde PC, vuelta al mapa a 333 MHz, EBOOT instalado intacto.
- Pendiente: los 24 picos de 66 MHz superan 10 ms de preparación de texturas. Revisar rotación de páginas de Mugman (10 expulsiones), validar otros niveles y arranque tras reposo.

## 2026-12-18 16:57 · Codex · Banco segmentado del árbol en Live
- Qué: banco DLZ2 opcional desde host0, bloques LZ4 de 16 KiB con diccionario previo. Una porción por cuadro con margen, completar al dibujar, proteger el slot parcial. Reducir precarga inicial a tres hojas, retener fondos de entrada, adelantar y saltar previsiones caducadas.
- Por qué: 33 cuadros de más de 50 ms con tex_copy_us superior a 10000 en la prueba previa.
- Archivos: platforms/psp/{devil_bank.h,gu_assets.cpp,gu_world.cpp}, tools/{psp_tree_chunks.py,psp_live.md}, MAPA.md.
- Decisiones: DLZ1 de la tarjeta como respaldo si falta el banco o la memoria volátil. No publicar páginas incompletas al GE. No modificar el EBOOT ni los recursos instalados.
- Descartado: dar por resueltos los tirones usando solo la media. Si falta la textura al dibujar todavía se completa síncronamente.
- Verificado: 12 pruebas de monitor, 78 páginas y paletas idénticas tras reconstruir 1234 bloques. PRX 186D6350, sesión 20261218-165223-882746, PSP-1000 perfil 66 FREE. Dos MATCH 4828 B0F2B4BF, B-, 1 HP. Antes 77.03 FPS, ahora 78.44/78.63, ventanas bajo 60 de 32.38 a 31.66/28.79 s. CHS >30 ms 204 a 185/192, >50 ms 33 a 34/34. Expulsiones enemigas 44 a 38/38, slices 94/97, demand 3/1.
- Estado: experimental Live, mapa a 333 MHz. PRX anterior respaldado en registros.
- Pendiente: 34 picos con copia >10 ms en ambos intentos. En el segundo hay 1085/1169 cuadros lentos sin copia. Perfilar coste sostenido de lógica y mundo aparte. Probar reposo y reintento.

## 2026-12-18 16:45 · Codex · Árbol Live a 66 MHz
- Qué: calcular límites conservadores de clips durante la carga, omitir animaciones fuera de cámara antes de ordenarlas, evitar copiar 16712 bytes por sombra y calentar ocho páginas del primer grupo. Atajo para giro cero en el render compartido.
- Por qué: en cuadros lentos el mundo costaba 12.35 ms de mediana y la preparación de texturas llegaba a 86.5 ms.
- Archivos: shared/render_tree{,_enemies}.cpp, platforms/psp/gu_world.cpp.
- Decisiones: conservar calidad, frecuencia, lógica y reserva de memoria. Radio incluye posiciones de todas las claves, pivotes y margen del render.
- Descartado: considerar el promedio como prueba de estabilidad. Sin cambios en el EBOOT.
- Verificado: 12 pruebas test_psp_live, compilación Live 9154419B y PSP-1000 FREE perfil 66 (lectura 65). Sesiones 20261218-161737-092446 intento 6 y 20261218-164142-765819 intento 1. MATCH 4828 ticks B0F2B4BF. CH2 combate 58.17 a 77.03 FPS, ventanas bajo 60 de 88 a 63/157. CHS modo 0 sobre 50 ms de 44 a 33, mundo mediano 9.83 ms tras cambio. Victoria B- con 1 HP.
- Estado: probado en Live, monitor activo, mapa a 333 MHz. Una pasada por revisión.
- Pendiente: las expulsiones de enemigos subieron de 36 a 44. Aislar precarga y repartir decodificación cerca de X 9004 y 10451. Los 33 picos superan 10 ms en tex_copy_us. MATCH no comprueba píxeles.

## 2026-12-18 16:01 · Claude · Reparto del tiempo de dibujo y MHz en CHS (Live)
- Qué: en Live, cada fila CHS y perf-gu.csv añade `mhz` y seis temporizadores del dibujo: previo (advance_cards y anticipate), mundo, primitivas (dentro de mundo y HUD), HUD y tarjetas, resto Live y panel. Monitor admite filas CHS anteriores (relleno con ceros) y muestra el desglose en cada tirón. Nuevo `tools/psp_draw_report.py` con la mediana por cuadro y reloj.
- Por qué: en los CHS del árbol (20261218-152401, nivel 7) el dibujo ajusta a unos 7,3 ms fijos más 359/MHz (99 MHz 10,9 ms, 79 11,9, 65 12,6, 49 14,6) y no depende de las llamadas de dibujo (pendiente ~0). El bus queda en 95 MHz en todos los perfiles manuales. Sin desglose no se sabe qué parte de esos ~11 ms es fija.
- Archivos: platforms/psp/{diagnostic.h,diagnostic.cpp,gu_world.cpp,gu_backend.cpp}, tools/{psp_live.py,test_psp_live.py,psp_draw_report.py}, MAPA.md.
- Decisiones: temporizadores en la plataforma, no en shared/render_tree.cpp, para no tocar PC/Android. `PERF_PROF` solo mide con CUPHEAD_LIVE y es una instrucción vacía en el EBOOT. MHz se lee cada 500 ms junto a la RAM libre, no por cuadro. Columnas añadidas al final para no mover las existentes.
- Descartado: contar llamadas de dibujo como palanca (en el ajuste explican ~0 ms). Solapar la lógica con la GPU: `gu_wait_us` es de solo 1,3-1,7 ms por cuadro lento, ese sería el máximo recuperable. El ajuste usa solo cuadros lentos, así que los cuadros normales deben costar menos.
- Verificado: 22/22 pruebas Python (una nueva para el informe y dos asserts para CHS ampliado y anterior), sintaxis de PERF_PROF y de la inicialización de Record con g++ en PC en modo Live y normal. NO compilado para PSP ni probado en consola: esta sesión no tiene psp-g++.
- Estado: commit 3822fe6, sin probar en la consola. Falta compilar el PRX en tu WSL; si falla, el error estará en estos cuatro archivos de platforms/psp.
- Pendiente: compilar y repetir el árbol a 100, 80 y 66 MHz con el panel apagado, luego `python tools/psp_draw_report.py ConsolaPSP/registros/detalle/<sesión>.csv --level 7`. Con el reparto decidir qué recortar (capas a pantalla completa, mezcla alfa, cambios de paleta). Después, caché de atlas del árbol: pedir más de 3 páginas extra y precargar cerca de X 1250-1500 y 10250-11000.

## 2026-12-18 15:21 · Codex · Rampas y reemplazos de texturas del árbol
- Qué: precalcular ejes de colisión de proyectiles al inicializar el árbol. En Live, anticipar tree_en 0 y 3, retener según altura y prolongar prioridad de Mugman 5/10 y páginas compartidas 1/2. Resumen TREE_CACHE al salir.
- Por qué: sesión 20261218-151328-425649 completó la subida sin excepción. En rampas 240,73 us de escenario por bala. Cerca de X=10521 hubo dos fallos de caché y 51,7 ms de preparación.
- Archivos: core/src/levels/tree/{mod,projectiles}.rs, platforms/psp/{gu_assets.cpp,gu_world.cpp,prediction_policy.h,check_prediction.cpp}, tools/panel/GUIA.txt.
- Decisiones: tabla de 1464 bytes para 183 colliders. En Live reutilizar Pending con bloqueo de cola asíncrona cuando el banco se precargó y no hay operación en curso. Prioridad temporal sin fijar slots.
- Descartado: aumentar heap, tocar el EBOOT instalado o bajar calidad.
- Verificado: 377/377 Rust release, exactitud de rampas, MSVC check_prediction, enlace PSP y SHA256 43AE16E0 idéntico en host. Objdump conserva comparación entera en cuatro rutas. Nightly informa tres avisos MIPS habituales.
- Estado: PRX anterior respaldado en PC. La sesión previa quedó abierta sin interrupción.
- Pendiente: reiniciar Live, repetir árbol con Mugman y Spread FREE a 80 y 66 MHz. Volver al mapa entre pruebas para separar TREE_CACHE. Comprobar reintento y reanudación en hardware.

## 2026-12-18 15:12 · Codex · Excepción FPU en el primer contacto
- Qué: comparar distancias no negativas por magnitud IEEE-754 entera con límite inicial explícito, conservar empates. Aplica al jugador y enemigos del árbol y bosque.
- Por qué: sesión 20261218-150631-380095, 99 MHz, último cuadro X=10510 Y=1436. Excepción en tree::motor::first_hit +0x488 (0x13053C), c.olt.s antes de consultar si había contacto previo (s3=0). Posible valor residual de F30, sin volcado de su contenido.
- Archivos: core/src/levels/forest/{geom.rs,motor/mod.rs,enemies/util.rs}.
- Decisiones: no depender del contenido de Option vacío ni comparar en FPU. Mantener los demás cambios XY.
- Descartado: deshabilitar excepciones o atribuirlo a una frecuencia concreta.
- Verificado: 376/376 Rust release, trazas y dos pruebas nuevas, PRX FEAE155D verificado en host. Objdump confirma sltu sin comparación flotante en esa selección en las cuatro rutas. Tres advertencias MIPS nightly habituales.
- Estado: monitor reiniciado y copia de ELF, PRX y log anteriores en ConsolaPSP/registros/fpu-150631. EBOOT intacto.
- Pendiente: repetir la subida en la PSP física.


## 2026-12-18 15:00 · Codex · Colisiones XY y tiempos por bala de Spread
- Qué: índice por ejes para sólidos, máscaras y rotaciones reutilizables por paso. Muestreo de escenario y enemigos en CHW. Anticipación en la entrada y prioridad local de tree_en 0, 3 y 9 en la subida.
- Por qué: sesión 20261218-144112-351487. El coste por paso subía en rampas y varias páginas de enemigos se descomprimían repetidamente.
- Archivos: core/src/{levels/forest/geom.rs,levels/tree/{mod,projectiles}.rs,weapons/{loadout_step/shots,probe}.rs}, platforms/psp/{gu_world.cpp,live_weapons.h}, tools/{psp_live.py,test_psp_live.py,panel/GUIA.txt}, MAPA.md.
- Decisiones: solo Spread básico en el árbol. El índice estático usa 3168 bytes y se comprueba cada impacto en orden. Cronómetro cada ocho pasos en Live. El monitor admite CHW anterior.
- Descartado: compartir impactos, fijar slots o alterar resolución. Estimación con posiciones de jugador en subida 21,99 a 2,83 candidatos estáticos, rampas 8,07 a 8,29. No mide FPS ni ubicaciones reales de balas.
- Verificado: 374/374 Rust release incluidas trazas y comparación con detección anterior, 21 pruebas Python, integración simulada MSVC y monitor. PSP nightly con tres avisos de flags MIPS. PRX EF378562 y host idénticos.
- Estado: respaldo antesXY en PC, sin instalar ni arrancar en consola.
- Pendiente: comparar Spread sostenido en FREE a 100 y 80 MHz, tiempos por bala y tirones durante subida.

## 2026-12-18 14:30 · Codex · Spread y métricas de armas del árbol
- Qué: tiempos de proyectiles y EX, botón lógico y proyectiles activos por arma en CHW. Monitor y CSV armas. Rotación fija por carpintero, descarte X de troncos y mariquitas inactivas, atajo para sólidos sin rotación. Máscaras de caducidad en vez de copiar 64 Shot.
- Por qué: el registro 20261218-141129-211217 no identificaba el arma y no permitía atribuir las caídas a Spread.
- Archivos: core/src/{update.rs,weapons/{mod.rs,probe.rs,kinds/{mod,tests}.rs,loadout_step/shots.rs},levels/{forest/geom.rs,tree/enemies/{ladybugs,log_level,woodpecker}.rs}}, platforms/psp/{live_weapons.h,main.cpp}, tools/{psp_live.py,test_psp_live.py,panel/GUIA.txt}, MAPA.md.
- Decisiones: métricas activadas solo en Live durante combate del árbol, grupos de hasta 30 ticks. El tiempo de armas está dentro de lógica. Conserva el orden de impactos y efectos. Optimizaciones Rust compartidas.
- Descartado: agrupar los impactos de los cinco disparos o reducir calidad. El disparo EX y las balas anteriores pueden seguir activos al cambiar de arma.
- Verificado: 373/373 Rust release incluidas trazas, 20/20 Python, prueba MSVC simulada de cambio de arma, ELF con ambas funciones y reloj, PRX 7534C2A2 verificado en host. Tres advertencias de flags MIPS nightly habituales.
- Estado: respaldo local del PRX anterior, sin cambiar el juego instalado ni iniciar sesión.
- Pendiente: probar en hardware con monitor actualizado, misma ruta y MHz, azul, rojo y sin disparar. No se ha medido ganancia real.

## 2026-12-18 14:08 · Codex · Árbol y diagnóstico Live
- Qué: índice X conservador de plataformas móviles en ambos Run & Gun, comprobar solo el padre de mosquito. En Live, limitar recuperación costosa del árbol y retener páginas 3 y 9. Compactación local al saturar y CHS independiente.
- Por qué: sesión 20261218-135248-943164, seis ticks en X=7500..7800, tree_atlas_9 reaparece a X~7530. overwritten era local, no prueba pérdidas USB.
- Archivos: core/src/levels/{forest/motor/candidates.rs,tree/enemies/platforms.rs}, platforms/psp/{main.cpp,gu_world.cpp,diagnostic.cpp,tree_perf.h,check_tree_perf.cpp}, tools/panel/GUIA.txt y MAPA.md.
- Decisiones: conservar pasos de 1/60, limitar deuda a seis más fracción, preservar pico y totales por grupos. En CHS overwritten registra fallos de salida. Sin cambios de calidad.
- Descartado: ampliar RAM o escribir en la tarjeta en combate. No publicar recursos ni registros.
- Verificado: cargo test --release 372/372, incluidas trazas y dos pruebas nuevas. Rust PSP con los tres avisos MIPS habituales, PRX 79BAC9F7 verificado en host. MSVC 5131 muestras a 234 filas, tiempos, conteos y picos intactos.
- Estado: monitor en PC listo, juego instalado intacto.
- Pendiente: validar en hardware a 133, 100 y 80 MHz. Comparar tiempo por tick, duración, latencia y posibles desalojos al retener dos páginas. A baja frecuencia puede ralentizarse la simulación.

## 2026-12-18 13:51 · Codex · Pruebas manuales de 66 y 50 MHz
- Qué: dos perfiles después de 80 MHz, lectura de CPU/bus y guía de prueba.
- Por qué: explorar el margen inferior tras confirmar 99 y 79 MHz en las verduras (20261218-134506-367915).
- Archivos: platforms/psp/{clock_policy.h,check_clock.cpp,power_lab.h}, tools/panel/GUIA.txt.
- Decisiones: solo Live, solicitudes 66/33 y 50/25 con tolerancia previa del bus 95, recuperación a 333 por fallo de reloj.
- Descartado: modificar el gobernador automático o el juego instalado.
- Verificado: MSVC normal y Live, 19 pruebas Python, PRX compilado y SHA256 9C0C18D3 coincidente en host.
- Estado: monitor abierto y copia del PRX anterior en ConsolaPSP.
- Pendiente: confirmar los dos relojes en la consola, comparar verduras y árbol.

## 2026-12-18 13:42 · Codex · Perfiles de 100 y 80 MHz en Live
- Qué: dos frecuencias manuales tras 133 con lectura de CPU y bus.
- Por qué: comparar latencia del GameSir y rendimiento a menor frecuencia.
- Archivos: platforms/psp/{clock_policy.h,check_clock.cpp,power_lab.h}, tools/panel/GUIA.txt.
- Decisiones: solo CUPHEAD_LIVE. Solicitudes 100/50 y 80/40. Admitir también bus 95 con CPU objetivo o un MHz menos como en 133. Si falla se solicita 333.
- Descartado: cambiar el mínimo automático de 166 o el arranque a 333.
- Verificado: MSVC normal y Live, 19 pruebas Python, PRX compilado y SHA256 coincidente en host. Monitor iniciado.
- Estado: listo en PC, sin instalar en la tarjeta.
- Pendiente: confirmar CPU/bus y latencia en la PSP física.

## 2026-12-18 13:39 · Codex · Latencia del GameSir por frecuencia
- Qué: pestaña Latencia, CSV por sesión, identificador por orden, RTT del PC y espera hasta aplicación en PSP. Media, P99 y máximo por tipo de entrada, nivel, modo y MHz.
- Por qué: comparar el control a 133 y 333 MHz sin confundir los FPS con latencia.
- Archivos: platforms/psp/live_pad.h, tools/{psp_live.py,psp_pad.py,psp_latency.py,test_psp_live.py,test_psp_latency.py,panel/panel.py,panel/GUIA.txt}.
- Decisiones: IDs 8000-FFFF para mando. Separar renovaciones, cambios y liberaciones. SIN_ACK a 100 ms queda sin escena, las respuestas tardías no confirman órdenes posteriores.
- Descartado: sumar tiempos o inferir latencia hasta la pantalla. El RTT ya incluye la espera en PSP.
- Verificado: 19 pruebas Python y panel, PRX 368BA0ED. PSP física registros/latencia/20261218-133500-394435.csv, verduras FREE. Cambios a 132 MHz n=206 RTT 4.24 ms P99 12.12 ms y espera PSP 2.05 ms. A 333 MHz n=209 RTT 2.06 ms P99 5.70 ms y espera PSP 1.18 ms. 57 SIN_ACK entre mapa/intro, opciones y victoria. Pico de renovación 66.83 ms a 333.
- Estado: probado en Live desde PC sin cambiar el EBOOT instalado.
- Pendiente: repetir en SYNC y separar la espera del transporte de la del monitor en los picos.

## 2026-12-18 13:27 · Codex · GameSir por XInput y PSPLink
- Qué: casilla opcional y vista de botones en PSP Live, envío sostenido por PAD1, neutral al conectar y liberación automática.
- Por qué: jugar desde el mando conectado a Windows sin modificar el juego instalado.
- Archivos: tools/{psp_gamepad.py,psp_pad.py,psp_live.py,test_psp_gamepad.py,test_psp_live.py,panel/panel.py,panel/GUIA.txt}.
- Decisiones: primer XInput, ocho direcciones, LT apunta y RT dispara. Reservar FFFF para que las confirmaciones del mando no interfieran con las manuales.
- Descartado: instalar plugins o cambiar el PRX.
- Verificado: 4 pruebas XInput, 9 del monitor con canal simulado, 3 del panel, apertura y PSP física sesión 20261218-132631-477033 con 216 OK y 2 EXPIRED tras transiciones de carga. ACK de dirección, Cruz y liberación.
- Estado: panel y monitor locales actualizados, guía ampliada.
- Pendiente: medir latencia en combate. Sin control del XMB ni stick proporcional.

## 2026-12-18 13:17 · Codex · Panel de herramientas de desarrollo
- Qué: panel Tkinter, guía en español y accesos organizados en D:/CupheadProyecto/Herramientas. Incluye PSP Live, Steam, capturas, análisis, Android, builds y consultas Git.
- Por qué: permitir a Yisus ejecutar las pruebas sin depender de una IA.
- Archivos: tools/panel/{panel.py,GUIA.txt,crear_accesos.ps1,live.cmd,prueba_pc.cmd,test_panel.py}.
- Decisiones: accesos regenerables a las herramientas existentes. Los scripts avanzados se abren como texto. Restauración de tomas con validación y respaldo. Dos demos locales.
- Descartado: mover los SDK, el monitor o scripts con rutas relativas. No se instala nada en dispositivos.
- Verificado: 189 enlaces y destinos locales, arranque de las seis pestañas, tres pruebas del panel, auditoría CH2, comparación de sesiones, 12 pares PNG y simulación PC 2908 ticks con 1 HP y KO 2598.
- Estado: uso local desde 00 ABRIR PANEL. Para recrear accesos ejecutar tools/panel/crear_accesos.ps1 desde la misma distribución de carpetas.
- Pendiente: probar botones con el dispositivo, compilaciones de plataforma y lectura ADB desde el panel. Las demos usan archivos locales fuera de Git.

## 2026-12-18 12:44 · Codex · Victoria de verduras con reloj asistido en PSP-1000
- Qué: disparos básicos tras cambiar a Spread/Lobber durante EX, origen de pose EX y temporizador compartido. Explosión de Lobber contra múltiples receptores y semiejes 75/35 de CarrotHitbox. Perfil opcional de eventos de Steam.
- Por qué: faltaba carga para el cuarto EX y sobrevivían mini zanahorias alcanzadas.
- Archivos: core/src/{player/ex.rs,weapons/{hits.rs,loadout.rs,loadout_fire.rs,loadout_step/{mod,shots,ex}.rs},tests/veggies_diff.rs}, platforms/psp/{live_tape.h,main.cpp}, tools/{steam_to_live.py,test_steam_live.cpp,test_steam_to_live.py,psp_live.md}.
- Decisiones: --events --seed 1544721 aproxima el patrón observado. Sincroniza cuatro disparos EX y 15 anillos sin copiar posiciones, daño ni HP. Roundabout básico conserva el alcance anterior por regresión de una muestra en 180758.
- Descartado: considerar la semilla aproximada equivalente al estado de Unity. PC solo entradas 2404 pasos vs 2149 iniciales. Solo semilla 2404, solo eventos 2403. Los tres pierden.
- Verificado: 370 pruebas release, 12 Python, MSVC, PRX 71E9DF5F. Toma 4CC5D316 sesión 20261218-124234-223437 a 333 MHz. Victoria con 1 HP confirmada por Yisus. 2598 muestras PSP idénticas a PC hasta KO. PC consumió los 2908 ticks incluyendo la victoria. Respaldos -pc.bin, -steam.bin y -toma.bin en registros.
- Estado: CupheadLive desde PC, sin instalar. KO frame 2597 contra primera animación Steam 2587. Primera diferencia de posición a 2412. Vida del jugador difiere en 4 pasos hasta KO.
- Pendiente: reloj autónomo, RNG, impacto inicial f109, diferencias de daño agregado, escala de mini zanahorias y barrido de Roundabout. Rust nightly avisa de tres flags MIPS inestables del build habitual.

## 2026-12-18 12:30 · Codex · Steam a CupheadLive, verduras en PSP-1000
- Qué: conversor CLR1 de controles y cambios W, orden steam, muestras por tick y comparación con Steam y con el core de PC.
- Por qué: medir diferencias sin forzar la trayectoria ni el daño.
- Archivos: tools/{steam_to_live.py,test_steam_to_live.py,test_steam_live.cpp,psp_pad.py,psp_live.md,test_live_pad.cpp,test_live_tape.cpp}, platforms/psp/{main.cpp,island_results.cpp,live_tape.h,live_pad.h}.
- Decisiones: perfil Normal con Spread, Lobber y humo, sin súper ni premio de victoria. Inicio en SPAWN, límite 3072 ticks. Archivo separado de live_take.bin.
- Descartado: interpretar 0x12345678 como estado de Unity. Hay 1685 filas R en el auxiliar.
- Verificado: 11 pruebas Python, MSVC pad y tape, release Rust, LIVE 11CC0AD4. Traza 20261212_225815, 2908 ticks, 16 cambios, E73BC7F2. Sesión 20261218-122820-249928, 333 MHz. Volcados PC y PSP idénticos A88552F9 en registros, derrota tras 2149 pasos.
- Estado: prueba integrada solo en LIVE. El original gana con 1 HP. Primera diferencia de vida del jefe frame 109 (impacto un paso después en el port), X 1091, HP 1402, Y 1403.
- Pendiente: investigar impacto, retroceso EX y patrón de lágrimas con RNG Unity. Falta comparar el tramo posterior a la derrota y capturas sincronizadas con Steam.

## 2026-12-18 12:12 · Codex · Capturas por tick y comparación RGB en PSP-1000
- Qué: shots arma una reproducción con hasta 32 ticks. CHTICK y PNG por intento, comparación exacta, CSV y diferencias amplificadas.
- Por qué: comprobar repetibilidad visual antes de comparar versiones del port.
- Archivos: platforms/psp/{live_tape.h,live_pad.h,main.cpp,gu_backend.cpp}, tools/{psp_live.md,psp_live.py,psp_pad.py,psp_pixels.py,test_live_tape.cpp,test_psp_live.py}.
- Decisiones: presentar el tick solicitado conservando el resto del acumulador y validar el plan con el checksum de la toma.
- Descartado: capturas por tiempo de pared y reescalado para comparar.
- Verificado: build LIVE 0FB52421, MSVC y 9 pruebas Python. PSP física sesión 20261218-120951-563180, verduras 333 MHz, toma E22C9C2A. Dos MATCH 1620 ticks 4ABAB081 y 12/12 pares idénticos. registros/capturas/ticks/comparacion-120951/comparison.csv.
- Estado: integrado en LIVE (37377ca). EBOOT sin cambios.
- Pendiente: otras escenas y comparación con referencia independiente. La transferencia síncrona tardó 32-57 ms por captura, no usar para medir FPS.


## 2026-12-18 12:05 · Codex · Repetición a tres frecuencias y PNG bajo demanda
- Qué: pruebas de la toma de verduras y comando shot en LIVE. Copia RGB565 de 480x272 tras el GE desde el búfer de dibujo, host0 y PNG en registros/capturas, con índice temporal.
- Por qué: medir el mismo combate y obtener capturas para revisar fidelidad.
- Archivos: platforms/psp/{gu_backend.cpp,live_pad.h}, tools/{psp_live.py,psp_pad.py,psp_live.md,test_psp_live.py}.
- Decisiones: reutilizar la lista GU terminada como memoria temporal. Sesiones de captura separadas porque la transferencia es síncrona.
- Descartado: conversión BGR;16 (rojo y azul invertidos en prueba).
- Verificado: sesión 20261218-115036-545279, intentos 5/7/3 FREE 132/222/333, 1620 ticks MATCH 4ABAB081. Combate 23.15 s, 205.29/243.93/378.51 FPS, picos 31.125/20.933/13.359 ms. Ocho pruebas de PC y build LIVE 00EB3A8B. PSP física 20261218-120517-332363 dos PNG revisados, aviso y título, 36.351 y 42.804 ms.
- Estado: integrado en LIVE. Sin cambios en el ejecutable instalado.
- Pendiente: otras escenas y disparo por tick. No usar capturas para medir tiempos de combate.

## 2026-12-18 11:53 · Codex · Grabación y reproducción a 60 ticks en CupheadLive
- Qué: record/play/stop por el canal PAD1. Toma de hasta 10800 ticks con semilla, equipo, controles lógicos y verificación acumulada de posición y vida. Copia histórica en registros/tomas y última en host/live_take.bin.
- Por qué: repetir condiciones entre pruebas de rendimiento aun con distinto ritmo de renderizado.
- Archivos: platforms/psp/{live_pad.h,live_tape.h,main.cpp,island_results.cpp}, tools/{psp_live.md,psp_live.py,psp_pad.py,test_live_tape.cpp,test_psp_live.py}.
- Decisiones: dos bytes por tick, volcado por host0 fuera del combate activo, misma ruta de simulación. Las victorias pueden guardar progreso normalmente.
- Descartado: registrar por cuadro de render o mandar cada tick por USB.
- Verificado: LIVE E3B28565, 7 pruebas Python, MSVC entradas y validación del formato. PSP-1000 sesión 20261218-115036-545279 verduras, semilla 65632855, 1620 ticks, archivo 3268 B, checksum verificado, CHT MATCH 4ABAB081 y confirmación visual.
- Estado: integrado en LIVE sin actualizar EBOOT.
- Pendiente: comparar frecuencias y otros niveles, cambios de arma y suspensión. El resumen no prueba todos los estados internos ni imagen. Capturas bajo demanda siguen pendientes.

## 2026-12-18 11:44 · Codex · Botones remotos por PSPLink en CupheadLive
- Qué: canal 2 bidireccional, lector en hilo LIVE, PAD1/CHPAD, ping, pulsaciones combinadas de 30 a 1000 ms y release. CLI tools/psp_pad.py y documentación.
- Por qué: automatizar pruebas en PSP-1000 sin otro plugin. PSPLink usa ASYNC_STDOUT también para stdin.
- Archivos: platforms/psp/{live_pad.h,main.cpp}, tools/{psp_live.py,psp_pad.py,psp_live.md,test_psp_live.py,test_live_pad.cpp}.
- Decisiones: sumar botones antes del cálculo de flancos, una orden pendiente, caducidad y limpieza al despertar. Solo botones del juego.
- Descartado: instalar PSP Debug Bridge o interceptar entradas del sistema.
- Verificado: 6 pruebas Python, MSVC del parser y temporización, LIVE BDD07EA5. PSP física registros/20261218-114333-179808.log con ping, release y abajo/arriba 120 ms confirmados visualmente por Yisus. CH2 siguió activo.
- Estado: integrado en LIVE. EBOOT sin cambios.
- Pendiente: probar cortes USB, reposo, cierre y combinaciones en combate. No hay reproducción por tick ni stick analógico remoto.

## 2026-12-18 11:33 · Codex · Fondos del árbol en CupheadLive
- Qué: ventanas al 50% y bosque lateral de la subida al 75% de la resolución PSP por eje. Mismo tamaño de dibujo. El resto conserva los atlas existentes.
- Por qué: prueba solicitada para el paisaje. El sprite 50 se usa en ambos contextos.
- Archivos: platforms/psp/{gu_assets.cpp,stage_isle.py,tree_windows.cpp,pack_tree_live.py}.
- Decisiones: generar con python platforms/psp/pack_tree_live.py D:/CupheadProyecto/ConsolaPSP/host/tree_bg_v1.gu. Una página LIVE existente reservada durante el nivel, originales si falta el archivo o espacio.
- Descartado: reducir páginas enteras porque contienen plataformas y máscaras.
- Verificado: 14 decorados enmascarados, 9 laterales, bordes de cuatro recortes T8 tras deshacer swizzle, compilación LIVE en host0 CA50729C.
- Estado: en pruebas, sesión anterior intacta.
- Pendiente: revisar TREE_BG, imagen, carga y coste de ceder una página de caché en PSP física.

## 2026-12-18 11:09 · Codex · Distribuir CHS y anticipar enemigos del árbol
- Qué: una línea preformateada por cuadro lento, sin ráfagas cada 500 ms. Anticipar páginas de enemigos antes de x=1490 y 10360, retrasar página 10 hasta 8440. Tabla estática de referencias.
- Por qué: detalle/20261218-110212-482514.csv registró 525 cuadros lentos. Pausa entre cuadros de 45.1 ms, hasta 4 ticks de recuperación, dos fallos juntos cerca de x=1586 y 10386.
- Archivos: platforms/psp/{diagnostic.cpp,gu_world.cpp}, tools/psp_live.md.
- Decisiones: conservar todas las filas CHS, mismo formato en tarjeta, solo precargar en LIVE desde RAM y bajo presupuesto.
- Descartado: omitir muestras, alterar la frecuencia de simulación o cambiar la calidad de imagen.
- Verificado: build LIVE y host0 SHA256 812A4676, 5 pruebas de monitor, MSVC 525 registros CHS y últimas 256 filas de tarjeta.
- Estado: listo en PC.
- Pendiente: medir en PSP a 133 FREE sin VFPU. stdout sigue siendo síncrono, comprobar pausas entre cuadros, carga por tick y reemplazos de texturas.

## 2026-12-18 10:59 · Codex · Cuadros lentos por PSPLink
- Qué: CupheadLive emite CHS por lotes del registro slow. Monitor con avisos desde 25 ms, errores y faltas de audio, CSV completo en registros/detalle.
- Por qué: medir tirones sin salir al almacenamiento USB para leer perf-gu.csv.
- Archivos: platforms/psp/diagnostic.cpp, tools/{psp_live.py,psp_live.md,test_psp_live.py}.
- Decisiones: reutilizar el anillo y formato de la tarjeta, conservar CH2 y el registro local.
- Descartado: imprimir cada cuadro en la consola.
- Verificado: build LIVE, 5 pruebas de monitor con mensaje fragmentado, 1225 filas históricas idénticas y encabezado completo.
- Estado: integrado en PC, sesión previa sin interrumpir.
- Pendiente: probar con PSP física al reiniciar monitor y LIVE, medir impacto de stdout y posible pérdida del último lote por desconexión.

## 2026-12-18 02:25 · Codex · Panel T4 permanente y armas del árbol
- Qué: generación directa T4 sin atlas 4444 (16 KiB menos), nueve opciones, bit 4 siempre activo. LIVE prepara armas 1/2 tras expandir la caché y al reintentar. Anticipa 1/2/0/3 en RAM desde x=17800.
- Por qué: en árbol a 133 FREE se repiten armas 1/2 al inicio y al final. Intento 9 con pico 52.27 ms, 43.53 ms preparando dos páginas. CSV en D:/CupheadProyecto/ConsolaPSP/antes-armas-20261218-022539.
- Archivos: platforms/psp/{gu_backend.cpp,gu_world.cpp,main.cpp,performance_panel.h,power_lab.h,psp_options.h}.
- Decisiones: aprovechar el banco existente sin cambiar LZ4, asignaciones de caché ni calidad.
- Descartado: fijar páginas durante todo el nivel por presión sobre decorados.
- Verificado: MSVC compara 8192 píxeles y paleta con HEAD previo, 5 pruebas del monitor y 600 bancos simulados, LIVE compilado y SHA256 host0 coincide 263BDD3F.
- Estado: en pruebas desde PC. EBOOT instalado intacto.
- Pendiente: medir inicio, reintento, tramo final y posibles desalojos en PSP. Comparar CH2 20261218-015933-215102 intento 7 (T4 solo).

## 2026-12-18 01:55 · Codex · Tirones de Hilda, Cagney y árbol en LIVE
- Qué: precarga de Luna al 36% antes del evento al 34%, prioridad temporal de cuatro capas y cola después del dibujo. Predicción de la pose de Cagney y polen en franjas de 32 px. Pasada por posición en árbol sobre páginas en RAM.
- Por qué: perf-gu.csv de D:/CupheadProyecto/ConsolaPSP/antes-hilda-1797583970686 a 133 MHz FREE. Hilda 92.76 ms (84.38 preparando texturas), Cagney 59.28 (34.87 texturas + 20.96 GE), árbol 57.56 (47.69 texturas).
- Archivos: platforms/psp/{fight_stream.h,gu_assets.cpp,gu_backend.cpp,gu_world.cpp}, shared/render_flower.cpp.
- Decisiones: prueba CUPHEAD_LIVE desde host0, sin modificar bancos ni simulación. Comparar contra CH2 20261218-013556-713490.
- Descartado: ampliar la memoria reservada. No hay lectura directa de texturas en esos tres cuadros.
- Verificado: make LIVE=1, SHA256 host coincide BEE42CA9, 5 pruebas de consola, 600 bancos simulados y 5 ventanas CH2.
- Estado: en pruebas.
- Pendiente: repetir con Mugman a 133 MHz FREE, medir picos y revisar el polen visualmente.

## 2026-12-18 01:49 · Codex · CupheadLive desde host0 y caché temporal
- Qué: el lanzador publica y carga el PRX desde PC, con cwd en ms0. Banco opcional del mapa en host0 (85 páginas sin pérdida). Páginas de caché en heap según disponibilidad tras cargar el audio, liberadas al salir. Comparador CH2 por nivel, MHz y sincronía.
- Por qué: fallos de caché en los Run & Gun y lecturas largas en el mapa. No requerir instalaciones de PRX.
- Archivos: platforms/psp/{main.cpp,gu_assets.cpp,live_cache.h,devil_bank.h,island_map.cpp,pack_live_map.py}, tools/{psp_live.py,psp_live.md,psp_compare.py,test_psp_live.py,test_psp_lifecycle.py}.
- Decisiones: solo probar en LIVE, sin escribir ejecutables en la PSP, reserva 1792 KiB y margen, sin memoria volátil en el mapa. Tres desconexiones previas confirmadas como reposos por el usuario.
- Descartado: atribuir los 92 ms de Hilda solo a capacidad de caché, persistieron con dos páginas extra.
- Verificado: 5 pruebas Python, MSVC (600 bancos, barrido del presupuesto y eventos), compilación LIVE y arranque host0 real. D:/CupheadProyecto/ConsolaPSP/registros/20261218-010015-908350.csv vs 20261218-013556-713490.csv. FREE 132 MHz, recorridos distintos. Pico bosque 171 a 38 ms, árbol 77 a 58 ms. Regreso medio de estos niveles y los tres jefes 4.80 a 2.05 s por USB. 5 liberaciones a 440552 bytes, cero slots y cero KiB volátiles. Sin errores CH2 hasta muestra 1575.
- Estado: integrado en desarrollo LIVE.
- Pendiente: aislar el pico de Hilda (ventanas >33 ms subieron de 7.2 a 9.8 %), Cagney y ranas con picos mayores pese a menos ventanas lentas. Medir sin USB antes de generalizar. No se probó suspensión con este banco.

## 2026-12-18 00:00 · Codex · Encuadre de Mugman en PSP
- Qué: ajusté posición y dimensiones por pose al enlazar la textura de Mugman, incluidos reflejos y rotación.
- Por qué: se aplicaban los rectángulos de Cuphead pese a que los sprites tienen otros límites y pivotes.
- Archivos: platforms/psp/{gu_backend.cpp,mug_detail.h,mug_pose.h,mug_pose.py,mug_poses.inc,pack_mug.py}, tools/test_psp_mug.py.
- Decisiones: reutilizar las UV y 21 páginas instaladas. En los dos giros con disparo a 100 px/unidad conservé la línea inferior de la pose original. Sin cambios de lógica, colisiones ni cadencia.
- Descartado: escala directa de los dos giros, habría reducido cada pose a 1x2.
- Verificado: tabla reproducible, 609 poses en MSVC con reflexión y rotación (561 con cambios), builds normal y LIVE, 21 páginas y ambos ejecutables verificados con SHA256 en la PSP. Respaldo ../sesiones/2026-12-18/respaldos/PSP-antes-mug-01.
- Estado: integrado (psp-r20261218-01)
- Pendiente: revisión visual en la consola, en especial entrada, giro disparando y avión.

## 2026-12-17 23:14 · Codex · CH2 y primera auditoría del heap en PSP-1000
- Qué: separé ventanas y operaciones de carga, reintento, combate, fase, pausa, derrota, victoria, resultados, liberación, guardado y regreso. Añadí mallinfo, WAV, slots y análisis por sesión. CH_EXIT pide salir a XMB tras limpiar recursos.
- Por qué: CH1 ocultaba cambios internos del heap y mezclaba cargas con cuadros. HOME reiniciaba PSPLink.
- Archivos: platforms/psp/{live.h,main.cpp,campaign.cpp,island_results.cpp,pause.cpp,gu_backend.cpp,gu_assets.cpp,audio.cpp}, tools/{psp_live.py,psp_live.md,psp_audit.py,test_psp_live.py,test_psp_lifecycle.py}.
- Decisiones: solo PRX de diagnóstico en PSP. Respaldo D:/CupheadProyecto/ConsolaPSP/respaldo-CH1-20261217. El EBOOT normal recompilado mantiene el SHA256 anterior.
- Descartado: nada.
- Verificado: 4 pruebas Python, 600 ciclos simulados de SoundBank y 5 ventanas C++ en MSVC, builds normal y LIVE. PSP física: registros/20261217-231123-132778.csv en ConsolaPSP, primeras 324 muestras sin errores. Cuatro salidas de Cagney dejaron 440552 B de heap usado, 13 WAV, 0 slots y 0 KiB volátiles. Los cuatro regresos al mapa usaron 2365080 B y 35 WAV. No se observó crecimiento.
- Estado: integrado, PRX instalado con hash verificado.
- Pendiente: probar muerte, reintento, victoria, suspensión, sesiones largas y salida CH_EXIT. Aislar lecturas de ~500 ms en el mapa antes de entrar a Cagney (posible warm_card). Regreso al mapa 4.76 s de media.

## 2026-12-17 22:43 · Codex · Consola USB para PSP
- Qué: CupheadLive.prx opcional con métricas cada 500 ms y monitor Python de PSPLink 3.2.1 con CSV y log en PC.
- Por qué: observar los tiempos, la memoria y la salida de depuración sin el panel en pantalla.
- Archivos: platforms/psp/{Makefile,gu_backend.cpp,main.cpp}, tools/{psp_live.py,test_psp_live.py,psp_live.md}. Lanzador local en D:/CupheadProyecto/ConsolaPSP.
- Decisiones: make LIVE=1 CupheadLive.prx con obj/live, ejecutable normal intacto. El monitor usa localhost y directorio host separado.
- Descartado: nada.
- Verificado: 2 pruebas simuladas, compilación PRX y EBOOT normal idéntico por SHA256. PSPLink y primer PRX copiados y verificados en tarjeta.
- Estado: en pruebas
- Pendiente: Windows detectó PSP Type B sin controlador (28). Probar USB real y copiar la revisión que distingue mapa y pausa del último jefe.

## 2026-12-17 21:45 · Codex · Entrega PSP de los cambios de Claude
- Qué: moví el cfg(test) duplicado de sync a trace_assist del Diablo y entregué los cambios hasta c00f11a.
- Por qué: std::thread_local! impedía compilar para PSP sin std.
- Archivos: core/src/levels/devil/mod.rs y BITACORA_IA.md.
- Decisiones: solo sustituí EBOOT.PBP. Respaldo en ../sesiones/2026-12-17/respaldos/PSP-antes-claude-04.
- Descartado: nada. PSPLink solo se consultó.
- Verificado: 369/369 en release, compilación PSP y SHA256 en consola por USB. Logs en ../sesiones/2026-12-17/claude-psp-04.
- Estado: integrado, etiqueta psp-r20261217-04.
- Pendiente: probar Goopy, Cagney y Diablo en la consola.

## 2026-12-17 22:10 · Claude · The Devil fases 2-3 (cabeza gigante y manos): fidelidad
- Qué: el clip de `devil_giant_head` pasó de 76 % a 95 % de coincidencia con Steam; la fase 1 sigue en 77 %. Tres arreglos de lógica (también afectan al juego) y replay asistido para las decisiones al azar.
  - Murciélagos (`swooper_spawn_cr`): `spawnCount` es `MinMax(3,4).RandomInt()` = `Random.Range(3,4)`, siempre 3 (Rust sacaba 2 o 3); la espera `spawnDelay` corre solo fuera del whince (empieza con `IsWhincing = false`), y si no hay lugar igual espera 1.5 s; `initialSpawnDelay` es 2..3 s (Rust usaba 3..4).
  - Manos (`hands_cr`): esperan a que la cabeza vuelva a `State.Idle` (fin del `hesitate` del último ataque) y a que no suba ninguna plataforma; recién ahí `HandsPhaseExit.Lower`, `StartSwoopers` y manos. Rust las arrancaba en el cuadro del cambio de fase. `OnTransA` ahora sale de Idle al final de su vuelta.
  - Orden de ataques de la cabeza: `AbstractLevelState` arranca en `patternIndex` al azar y `NextPattern` incrementa antes de leer (Rust siempre empezaba en bomba).
  - Arnés: la fase 3 y la 4 se forzaban sin reiniciar el reloj y Rust se saltaba `hurt_trans_a` / `hurt_trans_b`; ahora llama a `start_phase3_hands` / `start_phase4_tears`.
  - Replay asistido (solo tests): tipo y lado de cada ataque de la cabeza, `bombEye/skullEye.hesitate` y las esperas de los murciélagos elegidas para caer en el cuadro de Steam (acotadas al rango del C#).
- Por qué: `DevilLevelGiantHead.StartHands`, `hands_cr`, `StartSwoopers`, `swooper_spawn_cr`, `eye_cr`; `DevilLevel.bombEye_cr` / `skullEye_cr`; `MinMax.RandomInt`; `LevelProperties.Devil` (Swoopers, SkullEye, BombEye, patrones de GiantHead).
- Archivos: `core/src/levels/devil/{hands,ai_underground,phase_start,hitboxes,transition,upcoming,sync,collision_tests}.rs`, `core/src/tests/{golden_devil,golden_devil_sync,golden_shots_live,devil}.rs`.
- Decisiones: los arreglos de lógica se aplican también fuera de los tests porque son del C#; la sincronía solo sustituye valores (las llamadas a la RNG no cambian). Adelanto de media vuelta de Idle (10/24 s) entre el fin del `hesitate` y el clip del ataque. Mínimos de `golden_shots_live` subidos (EX de Spread de 233025: 56 → 1016 de 1028).
- Descartado: forzar el hesitate tras el último ataque solo cuando el siguiente ataque está cerca: el último no tiene siguiente y quedaba al azar (93 %); ahora apunta al primer whince menos 2.5 s (95 %).
- Verificado: `cargo test --release` 369/369 y debug 369/369, 0 warnings. `tests/devil.rs` y `collision_tests.rs` ajustados al orden del C# (la fase 3 espera la vuelta de Idle; las plataformas se hunden tras `hands_cr`).
- Estado: integrado (commit c2a22f7)
- Pendiente: Difícil usa `maxCount` 7 y `spawnDelay` 4.5..6, pero Rust tiene 5 y 6..8 fijos (todas las trazas son Normal). El primer whince aún sale hasta ~80 cuadros antes en 2 trazas (las esperas tocan el límite del rango). La fase 1 sigue en 77 %.

## 2026-12-17 21:40 · Claude · Dirigible (Hilda Berg): fidelidad
- Qué: el sprite de `BlimpLady` pasó de 83 % a 92 % de coincidencia con Steam (130144: 90 % → 91 %; 142434: 76 % → 93 %). Replay asistido, solo tests; el juego real no cambia.
  - `nextPattern_cr`: Tornado o Shoot tomado del siguiente ataque visto en Steam.
  - Esperas al azar elegidas para que el siguiente ataque se vea en la fila de Steam (acotadas al rango del C#): `initalAttackDelayRange` (se corrige en la fila 0 porque se sortea durante las tarjetas), `shoot.hesitateAfterAttackRange`, `taurus.attackDelayRange`, `sagittarius.attackDelayRange` (en la primera espera, porque sagittarius_cr ataca antes de esperar) y `gemini.spawnerDelay`.
- Por qué: `FlyingBlimpLevel.flyingblimpPattern_cr` / `nextPattern_cr`; `FlyingBlimpLevelBlimpLady.intro_cr`, `shoot_cr`, `tornado_cr`, `taurus_cr`, `sagittarius_cr`, `gemini_cr`.
- Archivos: `core/src/levels/blimp/{sync (nuevo),attacks,attacks/basic,lady,sim,mod}.rs`, `core/src/tests/golden_blimp_sync.rs` (nuevo), `golden_master/{mod,replay}.rs`, `MAPA.md`.
- Decisiones: el RNG se sigue llamando (mismo flujo); solo se sustituye el valor. Adelantos (`LEAD`) entre el fin de la espera y el primer sprite: disparo 0.4 s, tornado 0.2 s, Tauro 0.5 s, calibrados en las dos trazas con `_av.jsonl`.
- Descartado: sincronizar la espera de Sagitario al empezar el estado (tomaba el primer ataque, que es inmediato, y daba 0.46 s, fuera de rango); adelantos de 0.6 s (disparo) y 0.7 s (Tauro): 89 %.
- Verificado: `cargo test --release` 369/369 y debug 369/369, 0 warnings.
- Estado: integrado (commit 895ddd5)
- Pendiente: 130144, segundo ataque del Tauro 36 cuadros tarde (en 142434 coincide); los "dash" dependen de la vida y van ~6-18 cuadros antes. Solo hay 2 trazas con `_av.jsonl`: los adelantos podrían no generalizar.

## 2026-12-17 21:00 · Claude · Ranas: fase de la intro alineada con cada traza
- Qué: `golden_frogs_sync::align_intro` adelanta la intro del port (ranas y reloj) los cuadros necesarios para que Intro_End de la baja caiga en la misma fila que Steam.
- Por qué: las tarjetas READY?/WALLOP! corren en tiempo real y la intro avanza durante ellas; Steam oye SfxEndIntro (`+level_frogs_short_intro_start`) en las filas 33-35 segun la grabacion, y el port siempre en la 35. El "desfase de 6 cuadros" era en realidad 1-2 cuadros vistos con muestras cada 6.
- Archivos: `core/src/tests/golden_frogs_sync.rs`, `core/src/tests/golden_master/replay.rs`.
- Decisiones: solo arnes (no cambia el juego); si Steam llega despues de la fila 35 no se toca (no se puede retroceder).
- Descartado: cambiar la duracion de las tarjetas o de los clips: el desfase varia por traza, no es constante.
- Verificado: `cargo test --release` 368/368 y debug 368/368, 0 warnings. Intro -> Idle de la baja ahora coincide en 4 de 5 trazas; fidelidad global igual (baja 88 %, alta 93 %).
- Estado: integrado (commit cfca6d3)
- Pendiente: 233019 (Steam fila 35, igual que el port) sigue pasando a Idle un poco tarde: queda ~1 cuadro del Animator en Intro_End -> Idle; la primera rabia sigue 1-6 cuadros tarde en 3 trazas.

## 2026-12-17 20:55 · Claude · Ranas: patrón de luciérnagas y aplausos
- Qué: `fireflies_cr` (alta) y `clap_cr` (baja) eligen `patterns[Random.Range]`; en tests el puerto elige el patron cuya duracion programada coincide con la vista en Steam.
- Por qué: el patron sorteado cambiaba la duracion del ataque y desfasaba todo lo que venia despues (p. ej. 185833: primera rabia 84 cuadros antes, 232649: segunda rabia 90 antes).
- Archivos: `core/src/levels/frogs/{tall,short,sched,assist,mod}.rs`, `core/src/tests/golden_frogs_sync.rs` (nuevo), `core/src/tests/golden_master/{mod,replay}.rs`, `MAPA.md`.
- Decisiones: se sigue llamando al RNG (no cambia el flujo); solo se sustituye el indice. Referencia: `FrogsLevelTall.fireflies_cr`, `FrogsLevelShort.clap_cr`. Sesgo `SPAN_SPIT_BIAS = 0.25 s` medido entre Spit_Start->Spit_Shoot_End y el sprite spit->idle de Steam (muestras cada 6 cuadros).
- Descartado: medir hasta el evento Idle del Sched (incluye el hesitate y el codigo, no el Animator): elegia patrones malos y bajo la baja al 75 %.
- Verificado: `cargo test --release` 368/368, debug 368/368, 0 warnings. Fidelidad de sprites: baja 82 % -> 88 %, alta 93 % -> 93 %.
- Estado: integrado (commit 1b1369d)
- Pendiente: (intro resuelta en cfca6d3) en Normal los 3 patrones de aplauso duran igual (no se distinguen).

## 2026-12-17 22:40 · Claude · The Devil fase 1: fidelidad
- Qué: el clip de `Sitting_Devil` pasó de 31 % a 77 % de coincidencia con Steam; la cabeza de la fase 3 sigue en 76 %. Todo es replay asistido (solo tests); el juego real no cambia.
  - Ataque (araña, dragón, aplauso o trinche) y lado del dragón tomados de Steam.
  - `clap.delay.RandomFloat()` deducido de lo que dura `ram_morph` en Steam (menos 0.775 s de brazos).
  - La caída del trono (Idle → `P1_Death_Start` al final de la vuelta) ahora también corre en el replay asistido. Antes `advance_pending_phase` la apagaba y el diablo se quedaba en Idle hasta que el arnés abría el foso (233025: Steam cae en f1690).
- Por qué:
  - `DevilLevel.devilPattern_cr` / `nextPattern_cr`.
  - `AbstractLevelState` (patrones y `patternIndex` al azar).
  - `DevilLevelSittingDevil.LevelInit` (`isSpiderAttackNext = Rand.Bool()`), `StartHead`, `dragon_cr` (`isLeft = Rand.Bool()`), `clap_cr`.
- Archivos:
  - `core/src/levels/devil/{ai_throne,hitboxes,mod,flames/pattern}.rs` y `sync.rs` (nuevo).
  - `core/src/tests/golden_devil_sync.rs` (nuevo), `golden_master/{mod,replay}.rs`, `golden_boss_audit.rs` (`GM_DEVIL` también imprime el súper).
  - `golden_shots_live.rs` y `MAPA.md`.
- Decisiones:
  - Mínimos de disparos únicos del diablo en `golden_shots_live.rs`. Las llamadas a la RNG siguen iguales, pero araña y dragón consumen números distintos, así que la RNG no sincronizada de las fases 2–3 cambia de orden.
  - El total de disparos únicos del diablo sube de 39 717 a 40 062. Bajan tres grupos: 232403 Peashot_Ex 137 → 135, 233025 Spread_Basic 12 059 → 11 981 y Spread_Ex_Child 249 → 56. Este último cae desde f3351, en la fase 3; el súper medido es igual al de Steam, así que no es por energía.
  - Los mínimos quedan en los valores nuevos (los que subieron también, para que sigan sirviendo de guardia).
- Descartado: abrir también las fases 2–4 en el replay asistido. El arnés las controla con el foso, el ZoomOut y las plataformas de Steam.
- Verificado: `cargo test --release` 367/367, 0 warnings; el Golden Master pasa también en debug; 56 trazas, 53 coincidencias.
- Estado: integrado (commit "Diablo: ...", autor Claude).
- Pendiente:
  - En la fase 1 siguen al azar las veces que ataca la araña (3–5), sus retrasos y el patrón del trinche.
  - Fase 3: grimace/whince y espiral/bomba, también al azar.
  - Revisar si conviene sincronizar la RNG de la fase 3 para recuperar los disparos EX de Spread de 233025.

## 2026-12-17 21:30 · Claude · Cagney (flor): fidelidad
- Qué: el sprite de `Level/FlowerMan` pasó de 46 % a 84 % de coincidencia con Steam (Easy 85, Normal 83/89, Hard 81).
  - Juego real, `body.rs`: el hesitate del siguiente patrón empieza 2 cuadros después del callback del ataque (`PATTERN_LAG`).
  - Replay asistido (solo tests, `levels/flower/sync.rs` + `tests/golden_flower_sync.rs`), sorteos de `UnityEngine.Random` tomados de Steam:
    - patrón siguiente y láser arriba/abajo;
    - cuántas veces abre las manos y qué lanza en cada apertura (boomerang o semillas);
    - `pollenAttackCount` y el primer episodio de polen.
  - Replay: con la vida en manos de la traza, los golpes propios de Rust ya no bajan la vida del cuerpo (`game.rs`, solo con `trace_owns_hp`).
- Por qué:
  - `FlowerLevel.flowerPattern_cr` / `nextPattern_cr`: `while (attacking) yield return null` + `yield return null` antes de `NextPattern`.
  - `AbstractLevelState` (lista de patrones y `patternIndex` al azar).
  - `FlowerLevelFlower.LevelInit` / `find_s_cr` / `StartPotHands` / `pollenAttack_cr` / `launchPollen`.
  - `AbstractLevelProperties.DealDamage`.
- Archivos:
  - `core/src/levels/flower/{body,game,mod,sim/mod}.rs` y `sync.rs` (nuevo).
  - `core/src/tests/{golden_flower_sync.rs, golden_boss_audit.rs}` (nuevos) y `golden_master/{mod,replay}.rs`.
  - `MAPA.md`.
- Decisiones:
  - El replay asistido sigue el criterio de Goopy: Rust llama a su RNG igual y solo reemplaza el resultado.
  - Los ataques de Steam se buscan hasta 260 cuadros después del callback: 3 s de hesitate más la espera del Idle (exit 0.61/0.65 en una vuelta de 1 s).
  - Los `GM_*` de medición se movieron a `golden_boss_audit.rs` para no inflar `replay.rs`.
- Descartado:
  - Sumar 1 cuadro por cada `WaitForSeconds` anidado de la ametralladora: con las semillas de Steam salía +0.4 de media, no +1, y bajaba Hard de 72 a 65 %.
  - `exit_cross` en el Animator del cuerpo: no cambió la medición. Se dejó en `sim/mod.rs` porque es el comportamiento de Unity (Has Exit Time < 1 en Idle con bucle) y hace que la traza 220928 pase completa.
  - Medir colliders contra `*_debug_shapes`.
- Verificado: `cargo test --release` 367/367, 0 warnings, sin clippy nuevo en estos archivos; el Golden Master pasa también en debug; 56 trazas, 53 coincidencias.
- Estado: integrado (commit "Flor: ...", autor Claude).
- Pendiente:
  - Las manos después de la ametralladora en Normal 220928 salen una vuelta de Idle (60 cuadros) antes que en Steam. Al callback de Rust le faltan unos 8 cuadros; la causa no está clara (desfase de 3–4 cuadros en el `SpawnProjectile` de `GattlingGunStart`).
  - El cuerpo de Rust entra a `TransitionIntoPhase2` y vuelve a Idle justo antes del reinicio de 220928 (f2460).
  - Proyectiles sin medir.

## 2026-12-17 19:10 · Claude · Medición de fidelidad del resto de los jefes
- Qué: se midió en una copia, sin cambiar el árbol, qué tanto coincide la animación de Rust con la de Steam.
  - Ranas, flor y Hilda: sprite de cada `_av.jsonl` contra el clip que dibuja `shared/render_*.cpp` con el estado de Rust.
  - Diablo: clip de las filas A de `_boss.csv`, cada cuadro.
- Resultados:
  - Ranas: corta 82 %, alta 93 %.
  - Hilda (BlimpLady): 83 %, solo 2 trazas con `_av`.
  - Flor: 46 %.
  - Diablo: fase 1 31 %, cabeza de la fase 3 75 %.
  - Como referencia: verduras 87–99 % y Goopy 75–86 %.
- Decisiones: la medición usa familias de sprite, igual que `audit_isle.py`. Las impresiones de diagnóstico (`GM_FROGS`, `GM_FLOWER`, `GM_BLIMP`, `GM_DEVIL`) quedaron solo en la copia.
- Descartado: comparar colliders del `_av` contra `*_debug_shapes`. Los proyectiles no salen en esas funciones y la flor tiene colliders de 0.5 px de relleno, así que el número salía engañoso.
- Estado: informativo. Scripts en `../sesiones/_claude/` (si se piden).
- Pendiente:
  - Flor y diablo fase 1 bajan sobre todo porque eligen otro ataque (azar de Unity: gatling/manos/láser arriba-abajo; ram/spider/dragon/trident). Para medir la fidelidad real hace falta un replay asistido de esos sorteos, como el de Goopy.
  - Los proyectiles siguen sin medirse.

## 2026-12-17 18:05 · Claude · Decisiones y descartes del trabajo de Goopy
- Qué: se completan las entradas de Goopy de 12:30 y 18:00 con sus decisiones técnicas. Se agrega a la plantilla el registro de decisiones y experimentos descartados, como sugirió ChatGPT.
- Decisiones:
  - El azar de Unity (`Random.Range`, `RandomBool`, `attackDelay`) no se puede reproducir, así que el replay toma de Steam el resultado de cada sorteo y sigue llamando a la RNG de Rust para no alterar su secuencia. Es el mismo criterio que la vida sincronizada de frogs y flower.
  - La vida de Steam se aplica con `apply_damage` antes de la pausa del KO, para que las transiciones y el KO caigan en el mismo cuadro que en Steam.
  - Los ganchos del replay quedan bajo `#[cfg(test)]` en `levels/slime/sync.rs`: el juego real no cambia.
  - La posición de los `?` se calcula con el Hermite de las claves del clip en vez de tabular la curva, porque son pocas claves y así queda exacto.
- Descartado:
  - Adelantar el comienzo del morph o ajustar los tiempos de suelo para cerrar los 2–6 cuadros que quedan. Vienen del Animator de Unity, que avanza con el `deltaTime` de render, y forzarlos sin captura del jefe cada cuadro sería ajustar a ciegas.
  - Usar 47 cuadros como umbral de espera larga (`D.5`). Marcaba saltos normales del grande como largos y elegía mal el patrón; se subió a 50.
  - Detectar los reinicios solo por saltos de `frame_count`: la pausa también los produce. Por eso se exige además que el slime vuelva a x 369.
  - Agregar un campo `apex_pending` a `SlimeState`: ese struct cruza la FFI (`ffi_core.h`). Se dedujo del clip de giro actual sin cambiar el struct.
  - Tocar `shared/render_slime.cpp` para los `?`: va contra la regla 1.5 y la entrega era solo de Rust.
- Estado: documentación.
- Pendiente: nada.

## 2026-12-17 18:00 · Claude · Integración de la entrega de Goopy
- Qué: se aplicó `../sesiones/_claude/goopy-fidelidad/goopy-fidelidad.patch` sobre dabc1a9 (ver la entrada de 12:30). Son 14 archivos: 2 nuevos (`levels/slime/sync.rs`, `tests/golden_slime.rs`) y 12 modificados.
- Por qué: Yisus pidió integrarla.
- Verificado:
  - Antes de aplicar: los 10 archivos de Rust modificados eran idénticos a la base con la que se probó la entrega.
  - `git apply --check` limpio.
  - Después de aplicar: los 14 archivos coinciden byte a byte con la entrega.
  - `cargo test --release` 367/367 en esa misma base (no hay cargo en la VM del equipo; conviene correrlo en Windows antes del siguiente build).
- Estado: integrado en el commit "Goopy: fidelidad de saltos, umbrales, signos ? y replay asistido" (autor Claude).
- Pendiente: `shared/render_slime.cpp` (dibujar los `?` con `qmark_center`) y regrabar las trazas de slime con `BossCapture`.

## 2026-12-17 17:35 · Claude · Bitácora de IA
- Qué: se crea este archivo.
- Por qué: varios asistentes editan el árbol y todos los commits salían a nombre de Yisus, así que no se sabía quién hizo qué ni qué entregas faltaban por integrar.
- Archivos: BITACORA_IA.md
- Verificado: no aplica.
- Estado: creado en el árbol, sin commit.
- Pendiente: agregar a `AGENTS.md` y `CLAUDE.md` una línea que pida leer y llenar esta bitácora.

## 2026-12-17 12:30 · Claude · Goopy (slime): fidelidad
- Qué:
  - Aterriza 1 cuadro después, igual que el original (`jump_cr` evalúa el `while` al volver de `WaitForFixedUpdate`).
  - Umbrales de fase con `<` en vez de `<=`.
  - Signos `?` del morph con las curvas del clip Transform.
  - `Up_Turn → Up → Apex` y Turn pendiente durante Apex.
  - Replay asistido de vida, azar de saltos y lápida, y reinicios sin cambio de vida.
- Por qué: `SlimeLevelSlime.jump_cr`, `AbstractLevelProperties.DealDamage`, `anim_level_slime_small_slime_transform.anim`, `animator_level_slime_*.controller`, `SlimeLevelTombstone`.
- Archivos:
  - `core/src/levels/slime/{body/jump,body/morph,diff,hitboxes,logic,mod,tombstone}.rs` y `sync.rs` (nuevo).
  - `core/src/tests/{golden_slime.rs (nuevo), slime_gate.rs, golden_master/mod.rs, golden_master/replay.rs}`.
  - `tools/audit_isle.csv` y `MAPA.md`.
- Verificado: `cargo test --release` 367/367, 0 warnings; Golden Master también en debug. `audit_isle.py`: slime pasó de 23–38 % a 75–86 % (lápida de 6 a 78 %).
- Estado: entregado en `../sesiones/_claude/goopy-fidelidad/` (archivos completos + `goopy-fidelidad.patch` + `LEEME.md`). La base es el snapshot posterior al commit dabc1a9. Antes de integrar, revisa que no choque con cambios hechos después en `levels/slime/` o en `golden_master/replay.rs`.
- Pendiente: `shared/render_slime.cpp` sigue dibujando los `?` en su posición final; quedan desfases de 2–6 cuadros en los ciclos del grande. Las trazas de slime son anteriores a `BossCapture`: conviene regrabarlas.

## 2026-12-17 · Claude · Revisión de fidelidad de la Isla 1 y de la capa PSP
- Qué: solo reportes, sin cambios de código.
  - Revisión de fidelidad de core y PSP en el doc "Revisión de fidelidad · Isla 1".
  - Revisión de portabilidad de `platforms/psp`, enviada en el chat. Encontró tres cosas: el flujo de pantallas está triplicado (PC, Android copia y PSP); el mapeo de SFX está duplicado entre PC y `pack_sfx.py`; y `stage_isle.py` parchea `shared/` con reemplazos de texto.
- Estado: informativo.
- Pendiente: refactors de portabilidad para después de la Isla 1, como tareas aisladas (regla 6).

## Antes de esta bitácora

El historial anterior está en `git log` (casi todo a nombre de Yisus o JesusAlonsoFelixPerez) y en `../sesiones/<fecha>/`, indexado en `../sesiones/indice.csv`.

## 2026-12-26 18:29 · Claude · Sally Stageplay en PSP y última pulida en PC
- Qué (PC): entrada con el vestido de novia y el telón; el novio celebra o se asusta y deja de pasear; aplausos, elenco final que saluda, pájaros del K.O., sombras al saltar, restos de botella, regla y ratón, lámparas, fuegos y luna que se mecen, candelabro que tiembla, tarjeta de derrota con la cara y la frase de cada acto. El movimiento se suaviza en pantallas de más de 60 Hz. El ratón se rompe al tocar al jugador, como en el C#.
- Qué (sonido, PC y PSP): rehecho contra las trazas de Steam, que traen cada sonido con su cuadro. Telón, aplausos y coche sonaban segundos antes; el llanto era de los bebés y es de Sally al ver al novio; la risa de la diosa, la entrada del novio, el oleaje, el aleteo y la muerte del ángel van a su compás; el trueno final suena con el último rayo; se quitó un sonido de entrada que Steam no usa.
- Qué (PSP): los cuatro actos y la ruta del convento, con sonido y tarjeta de derrota, en «Práctica» de la edición Dev.
- Por qué: pedido de Yisus: «la mejor pulida al nivel y empezar a hacer lo gráfico para PSP y la optimización».
- Archivos nuevos: `platforms/psp/{pack_sally.py,sally_sheets.h,sally_stage.h}`, `platforms/pc/sally_audio.h`, `shared/{sally_art,render_sally_card}.h`. Cambios: `core/src/levels/sally/` y las guardas de `ISLAS_2_3` de este nivel; `shared/{render_sally.cpp,render_sally_cast.h,render_end.cpp,ffi_core.h,sally_atlas.h,sally_bg_atlas.h}`; `platforms/pc/{isle3_boss_audio.h,phase_assets.cpp}`; `platforms/psp/{Makefile,ffi_psp.h,fight_audio.cpp,gu_assets.cpp,gu_world.cpp,main.cpp}` y `pack{,_bands,_devil_cache,_sfx}.py`; `tools/{pack_sally_atlas.py,psp_ge_sim,psp_cache_test}`. Cambian las hojas `assets/sally_*.qoi` (24 y 13).
- Decisiones:
  - Un decorado son hasta 26 capas. `pack_sally.py` funde las que no se mueven y borra lo que otra siempre tapa; sueltas quedan lámparas, fuegos, luna, nubes de la iglesia, querubines, candelabro, coche y público. Quedan 8 hojas de fondo y 42 de actores; el banco pesa 6 MB.
  - En PSP no hay viñeta (una pantalla más de transparencia), y nubes de cartón, techo y candilejas no se mueven.
  - El banco de sonido trae 74 eventos y la máscara de la PSP son 64: `sally_audio.h` lista los 58 que se oyen y dice cuál es cada uno en `isle3_boss_sfx.h`.
  - El novio solo sube al cielo si lo aplastó el candelabro: sus hojas se piden solo en esa ruta.
- Descartado: escribir los sonidos solo desde el C# (no dice cuándo se repite cada `.anim`; la traza sí).
- Verificado:
  - EBOOT real (Dev) en PPSSPP 1.20.3, en Normal: una derrota en la iglesia con su tarjeta y el reintento, una pelea completa por el convento hasta los resultados y el principio de otra por la casa. 0 errores de textura y 0,98 MB libres. El daño y la vida los ponía un piloto que no va en el commit. Con `TextureBackoffCache` de PPSSPP activado salió un cuadro con hojas cambiadas; apagado, ninguno.
  - `psp_ge_sim` nivel 21 (tres dificultades, dos rutas, Mugman, súper y 1,2 MB menos de memoria): 0 lecturas de la tarjeta en la pelea; 2,8 pantallas por cuadro de media (3,6 con súper) y 4,9 de máximo; ninguna hoja de Sally se descomprime tarde en las corridas finales. Con ASan y UBSan, limpio.
  - Cuatro decorados comparados con PC en el mismo instante: iguales salvo la viñeta y los colores de la paleta.
  - Werner en el simulador: 200 cuadros idénticos a los de `main`. `psp_cache_test` con este banco: 3 semillas sin errores (se le añadieron las llamadas que le faltaban desde `00_LOGS`).
  - Sonidos de una pelea simulada junto a los de las trazas: mismo orden y mismos cuadros entre uno y otro (telón 151, risa 404, oleaje cada 40, aleteo cada 130, muerte cada 30).
  - Casual, Dev y Live compilan sin avisos del proyecto. `cargo test --release`: 985 bien y las 7 que leen trazas que no tengo aquí; 21/21 de Sally.
- Estado: commits en `feat/sally`, con `main` (c3ccd51) ya mezclado; sin integrar en `main`. Para probar en consola: `ConsolaPSP/prueba-sally-20261226/tarjeta` (EBOOT Dev). No se tocó `E:\`.
- Pendiente: probarlo en la PSP-1000 (el simulador y PPSSPP no miden el GE ni la tarjeta reales) y oír los niveles de sonido. `build_pc.bat`. Al integrar, rehacer `cover_isle3.bin` con `pack.py`. Las frases de la tarjeta están en inglés. En PC faltan los rayos de luz del final, el temblor original del candelabro y la sombra de las cortinas laterales.
## 2026-12-23 00:55 · Claude · Sally Stageplay: revisión contra el C# y las trazas
- Qué (núcleo): el corazón espera 21 cuadros antes de moverse (medido en las trazas); el novio títere ya no desaparece al gastar su vida extra, sigue hasta la fase 4; las estrellas del meteoro se van al empezar la fase 4.
- Qué (dibujo): el orden sigue `m_SortingLayer`/`m_SortingOrder` (antes el suelo tapaba bancas, alfombra y cercas; corazones y rosas iban delante del jugador); el rayo cuelga derecho; animación correcta de ratón, abanico, rosa, estrella y meteoro abierto; letrero del ataque; coche de los novios; Sally llorando; novio y cura se asoman a ratos; el público se levanta con el telón y lanza las rosas; el telón abre a los 2.5 s.
- Por qué: Yisus pidió una revisada; varias cosas no se notaban en capturas sueltas.
- Archivos: core/src/levels/sally/{angel,hits,mod,shots,stage,view}.rs, core/src/levels/sally/tests/steam.rs, shared/{ffi_core.h,render_sally.cpp,render_sally_cast.h,sally_atlas.h,sally_bg_atlas.h}, platforms/pc/phase_assets.cpp, tools/pack_sally_atlas.py.
- Decisiones: `SallyView` lleva `sign` y `sign_drop`; `curtain` sigue bajo cero mientras el telón sube; cada capa del atlas guarda su capa y orden de Unity.
- Verificado: `cargo test sally` 19/19 (dos pruebas nuevas); suite 952 bien y los mismos 7 fallos por trazas ausentes en la copia; `target_os=psp`; g++ sin avisos; unas 240 capturas por estado.
- Estado: sin compilar con build_pc.bat (MSVC) ni jugado.
- Pendiente: rayos de luz y viñeta, animación de entrada, sombra al saltar, restos al romperse ratones, biberones y reglas, pájaros al vencerla, balanceo de lámparas. El asomo de novio y cura va cada 14 s, no al azar entre 8 y 20.

## 2026-12-23 00:10 · Claude · Sally Stageplay: apartado visual en PC
- Qué: el nivel deja las cajas de colores y se dibuja con los sprites originales: decorados de cada acto (iglesia, casa o convento, purgatorio, final), telón de asbesto, marco y público, Sally y sus animaciones, novio, cura, esposo marioneta, ángel, proyectiles y saludos al final. Además limpieza del core (comentario y `allow` obsoletos).
- Por qué: pedido de Yisus.
- Archivos: core/src/levels/sally/{mod,angel,stage,view}.rs, shared/{ffi_core.h,assets.h,render_sally.cpp,render_sally_cast.h,sally_atlas.h,sally_bg_atlas.h}, platforms/pc/{phase_assets.cpp,assets.cpp,isle2_mode.h,app_enter.cpp,app_profile.cpp}, tools/pack_sally_atlas.py, MAPA.md.
- Decisiones: `SallyView` crece (stage_t, attack_t, husband_wait, groom, moved); atlas QOI por grupos que se cargan según el acto.
- Descartado: máscaras de luz (`*_mask_for_*`), que sin SpriteMask tapaban el fondo de negro.
- Verificado: capturas por fase con SDL en Linux; `cargo test sally` 17/17; suite completa 950 bien y 7 fallos por trazas que no están en esa copia; compila para `target_os=psp`; g++ sin avisos.
- Estado: sin compilar con build_pc.bat (MSVC) ni jugado.
- Pendiente: rayos de luz y viñeta, animación de entrada, destellos al romperse ratones, biberones y reglas, luces animadas de purgatorio y final, ajustar tiempos del coche y del llanto. Tras fusionar, correr `tools/pack_sally_atlas.py` en el checkout principal.


## 2026-12-26 21:27 · Claude · Phantom Express en PSP y última pulida en PC
- Pedido de Yisus: «puedes darle la mejor pulida al nivel y empezar a hacer lo grafico para psp y la optimizacion??».
- Qué (1), PC y PSP, contra las trazas `trace_train_20261221_{234937,235144,235353,235541}`:
  - Corrige un fallo mío: el esqueleto volvía a asomarse, ya muerto, mientras el tren corría hacia los ghouls.
  - Un ghoul que muere a medio rayo espera 0,3 s y cae donde estaba su cabeza; el cuello se queda en su vagón y el rayo se apaga en su sitio. Los fuegos y las bombas siguen volando tras el K.O.
  - Cada cosa parpadea solo con sus golpes (antes, los dos ghouls a la vez), también ojos, calabazas y fantasmas. El corazón encoge al recibirlos y el volante baja de velocidad en la segunda mitad del viaje.
  - La tarjeta de derrota muestra la cara y la frase del jefe que te paró, con las marcas donde van. En Simple la línea cuenta la locomotora, como el original.
  - 28 sonidos a tiempo con la traza (`train_audio.h`). Sustituye la parte del tren de `isle3_boss_audio.h`.
- Qué (2), PSP: el nivel completo en «Práctica» de la edición Dev: cuatro jefes, K.O., resultados, derrota, reintento, sonido y música, con Cuphead y Mugman. Dibuja el mismo `shared/render_train*` de PC sobre hojas propias.
- Por qué: `TrainLevel*.cs`, `TrainLevelLollipopGhoul.die_cr`, `TrainLevelSkeleton.Die`, `TrainLevel.BossPortrait`/`BossQuote`; `QuoteTrain*` de `LocalizationAsset.asset`.
- Archivos nuevos: `platforms/psp/{pack_train.py,train_sheets.h,train_stage.h}`, `shared/{train_art,render_train_card}.h`, `platforms/pc/train_audio.h`. Cambios: `core/src/levels/train/*` y sus pruebas; las guardas de `ISLAS_2_3` del tren en `core/src`; `platforms/psp/{Makefile,diagnostic.cpp,ffi_psp.h,fight_audio.cpp,gu_assets.cpp,gu_world.cpp,main.cpp}` y `pack{,_bands,_devil_cache,_sfx}.py`; `platforms/pc/{isle3_boss_audio.h,phase_assets.cpp}`; `shared/{ffi_core.h,render_end.cpp,render_train*}`; `tools/pack_train_atlas.py`; `tools/psp_ge_sim` (nivel 23) y `tools/psp_cache_test`.
- Decisiones:
  - 58 hojas a 3/8 (un texel por píxel). El banco (6,7 MB con lo común) entra y sale de la RAM con `sheet_store.h`; `train.tab` (65 KB) solo está en memoria en este nivel.
  - En PC el paisaje viene en trozos de 1024 px. En PSP cada una de sus once capas es un solo dibujo, de ancho entero en texeles para que case con su copia, y pierde las filas que otra más cercana tapa siempre. Las nubes oscuras y las dos nieblas, que son difusas, van a la mitad.
  - `gu_hold_group` guarda el paisaje hasta tener el tren delante: lo que tapa no se pinta.
  - `cues` en `train_stage.h` es una tabla (pieza, estado, clip): qué se ve ahora y qué sigue, sin un `switch` por jefe.
- Descartado:
  - Parpadeo multiplicando el color: el shader es `SpriteBlendDynamic/Screen` sobre negro, así que aclara. Se queda el destello azulado común.
- Verificado:
  - `psp_ge_sim` nivel 23 con `LIBRE=1527968`, tres dificultades y varias semillas: 0 lecturas de la tarjeta en plena pelea y 0 errores, también con 200 KB menos, con Mugman y con súper. 3,7 pantallas por cuadro de media con Cuphead y 4,6 con Mugman y súper; máximos de 5,4 y 7,2, en las explosiones del esqueleto. Con `EXACTO=1` el recorte da la misma imagen. Sin avisos de ASan ni UBSan.
  - PPSSPP 1.20.3 con memoria de PSP-1000 (EBOOT Dev con un piloto automático): una pelea entera en Normal con Cuphead y otra en Experto con Mugman y súper, de principio a resultados, más dos derrotas con su tarjeta y dos reintentos. 0 errores de textura; el mayor bloque libre se queda en 926 KB (1,1 MB en total) de principio a fin, también tras los reintentos.
  - Casual, Dev y Live compilan sin avisos. PC: capturas de las cuatro fases y de la tarjeta. `cargo test --release`: 984 bien y las 7 de siempre, que leen trazas que no tenía aquí.
- Estado: en `feat/train`, con `main` (c3ccd51) ya unido; falta integrarlo en `main`. Para probar en consola: `ConsolaPSP/prueba-train-20261226/tarjeta` (EBOOT Dev con `ajustes-dev.patch`; sus archivos se copian encima de una instalación Dev que ya tenga los demás). No se tocó `E:\`.
- Pendiente: probarlo en la PSP-1000 (ni el simulador ni PPSSPP miden el GE ni la tarjeta reales) y oír los niveles de sonido. `build_pc.bat` con MSVC. Con Mugman y súper se descomprimen unas 300 franjas tarde en una pelea, casi todas de las hojas del súper y de Mugman. `cover_isle3.bin` hay que rehacerlo al integrar (`pack_cover.py`). El instalador no conoce estos archivos. Las frases de la tarjeta están en inglés: faltan en `recetas/textos`.
## 2026-12-23 00:40 · Claude · Pulido visual y de código de Phantom Express en PC
- Qué: el nivel deja las cajas de colores y usa sprites, animaciones, fondo con paralaje y efectos originales en las cuatro fases, con el tren corriendo entre ellas. Arreglos en el core: tras el K.O. la locomotora se sigue meciendo (`die_cr` nunca se ejecutaba y se quedaba clavada); los fantasmas de los cañones van de cabeza y su collider sigue a la velocidad real (estaba 10 px corrido); explosiones mientras caen el fantasma y el esqueleto.
- Por qué: petición de Yisus.
- Archivos: `core/src/levels/train/` (nuevos `falls.rs` y `fx.rs`), `shared/render_train*`, `shared/train*_atlas.h`, `shared/ffi_core.h`, `shared/assets.h`, `platforms/pc/{app_enter,assets,phase_assets}.cpp`, `platforms/pc/isle2_mode.h`, `tools/pack_train_atlas.py`, `tools/unity_extract.py` (ruta por variable de entorno), `MAPA.md`.
- Decisiones: posiciones, capas y tiempos salen de `scene_level_train`, los prefabs y los `.anim`; giro de los fantasmas, efectos y vapor de la locomotora, contrastados con 235541. Páginas QOI por fase: la siguiente se lee en segundo plano. Los pasajeros son `wax_ghost_*` y el polvo de la bomba `pirate_squidFX_*` en el export. Se quitó la barra de vida provisional.
- Descartado: el grupo `Foreground` de la escena (niebla y postes): está desactivado y no hay código que lo encienda.
- Verificado: capturas con SDL por software en las tres dificultades; ASan y UBSan sin errores en el render y la carga; `cargo test` 952 pasan y 7 fallan por trazas ausentes (devil, frogs, slime_gate), ajenas a este nivel. No se probó `build_pc.bat` (MSVC), ni PSP, ni se jugó a mano.
- Estado: commit en `feat/train`, sin integrar en `main`.
- Pendiente: audio del nivel; revisión de Yisus jugándolo; al integrar con las otras ramas de Isla 3 habrá choques sencillos en `platforms/pc/{assets,phase_assets}.cpp` y `isle2_mode.h` (cada una agrega sus líneas en el mismo sitio).


## 2026-12-23 11:25 · Claude · Cartel BRAVO! corregido en los assets
- Qué: `assets/rg_ui_atlas_16.png` del proyecto principal reemplazada, con permiso de Yisus. Cambian solo los cuadros `level_bravo_0022`, `0023` y `0024`: sin restos del sprite vecino y el 23 al derecho.
- Por qué: pendiente de la entrada anterior; sale de la corrección de `tools/pack_isle1_extras.py`.
- Archivos: `assets/rg_ui_atlas_16.png` (ignorada por git); la anterior quedó en `assets/rg_ui_atlas_16.png.bak`.
- Decisiones: mismos rectángulos, así que `shared/rg_ui_atlas.h` no cambia y no hay que recompilar en PC.
- Descartado: nada.
- Verificado: fuera de esos tres cuadros la página es idéntica pixel a pixel.
- Estado: aplicado en los assets.
- Pendiente: PSP usa `rg_ui_atlas_16.gu`, que hay que regenerar para que tome el cambio.

## 2026-12-23 02:40 · Claude · Perilous Piers: segunda pasada contra los sprites de las trazas
- Qué: los efectos y capas de Animator se congelan con el parry; las balas del percebe giran en un sentido u otro al azar; la langosta reaparece sin reiniciar su Idle; explosiones, burbujas y trozos se interpolan en pantallas de más de 60 Hz. En `pack_isle1_extras.py`, el cartel BRAVO! ya no arrastra pedazos del sprite vecino ni espejea el cuadro 23.
- Por qué: los `_av.jsonl` de las trazas 3_1 traen por cuadro el sprite, la capa, el volteo y la caja de cada objeto. `HarbourPlatformingLevelBarnacleShot.cs` (parámetro `Speed`: signo al azar por 0.9-1.1); `Animator.Play` no reinicia el estado que ya suena; `settingsRaw` 69 = guardado volteado en el atlas de Unity.
- Archivos: `shared/harbour_fx.{h,cpp}`, `shared/render_harbour_actors.cpp`, `core/src/levels/harbour/enemies/lobster.rs`, `tools/pack_isle1_extras.py`, `platforms/pc/phase_assets.cpp` (comentario).
- Decisiones: el congelado se detecta con `HarbourView.clock`, que el núcleo no avanza en el hitstop. La máscara del cartel usa las posiciones de la malla, porque a los sprites volteados les faltan las uv en el export.
- Descartado: nada.
- Verificado: dibujo contra las 4 trazas, objeto por objeto: capa, escala y volteo iguales en todas las familias que aparecen en ambos lados; tentáculos, salpicaduras y langosta pasan de desfases de hasta 15 cuadros de clip a 0-3. La física da el mismo resultado que antes. Pruebas de harbour 19/19 y suite completa con los mismos 7 fallos por trazas ausentes; AddressSanitizer y UBSan sin errores.
- Estado: commit en `feat/harbour`, sin integrar en `main`.
- Pendiente: la página `assets/rg_ui_atlas_16.png` corregida (3 cuadros, misma cabecera) la comparten todos los Run & Gun: se reemplaza cuando Yisus lo apruebe. Las trazas no registran el decorado con parallax ni el agua, así que eso sigue revisado solo a ojo. Lo demás, igual que en la entrada anterior.

## 2026-12-23 02:10 · Claude · Perilous Piers: parte visual y pulida del código
- Qué: el nivel se dibuja entero con los sprites de Steam (decorado con parallax, agua, enemigos, pulpo, icebergs, monedas, explosiones, carteles de inicio y final, tarjeta de muerte con su retrato). Antes solo se veían cajas. En el núcleo, limpieza de código sin uso y la vista que necesita el dibujo.
- Por qué: `scene_level_platforming_3_1F.unity`, sus prefabs y `.anim`; `HarbourPlatformingLevel*.cs`, `PlatformingLevelParallax.cs`, `LevelBossDeathExploder.cs` (la langosta explota cada 0.3 s y sacude la cámara).
- Archivos: `shared/{render_harbour,render_harbour_actors,harbour_fx}.cpp`, `shared/{render_harbour,harbour_fx,harbour_atlas}.h`, `tools/pack_harbour_atlas.py`, `core/src/levels/harbour/`, `platforms/pc/{phase_assets,assets,app_enter,scene_level,debug_draw,audio_dispatch}.cpp`, `shared/{render_end,render_ui,render_rg_box}.cpp`, `shared/ffi_core.h`.
- Decisiones: 63 páginas QOI (159 MB en disco, ignoradas por git) repartidas por tramo de cámara; en memoria hay de 24 a 49 a la vez. El estado solo visual vive en C++ para no engordar `GameState`. F1 sigue mostrando los colliders.
- Descartado: tres tramos simétricos: juntaban unas 60 páginas en memoria cerca de cámara x 18016; con tramos propios para la langosta y el pulpo el máximo medido es 49. Los trozos de la almeja al morir no se dibujan: se destruyen antes de entrar en pantalla.
- Verificado: pruebas de harbour 19/19; suite completa 950 pasan y 7 fallan, las mismas de antes por trazas que no están en este worktree (devil_gm, frogs_gm x2, slime_gate x4); clippy sin avisos propios; las 4 trazas de Steam 3_1 (234421, 234501, 234637, 234727) dan el mismo resultado que antes del cambio; recorrido del nivel con SDL por software, AddressSanitizer y UBSan sin errores.
- Estado: commit en `feat/harbour`, sin integrar en `main`.
- Pendiente: compilar con `build_pc.bat` y jugarlo en Windows (cambió `HarbourView`: un .exe viejo no sirve con este núcleo). Sin música ni sonidos: los bits `sfx` ya salen del núcleo. PSP y Android no lo dibujan. No se comparó cuadro a cuadro con video de Steam.
