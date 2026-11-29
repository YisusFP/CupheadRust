# Mapa del proyecto

## Escenas de prueba

| Opción de PC | Escena |
| --- | --- |
| Sin opción | Pantalla de título y menú de inicio |
| --house | Casa |
| --tutorial | Tutorial |
| --map o --worldmap | Inkwell Isle One |
| --level | The Root Pack |
| --devil | The Devil (Normal, cuatro fases) |
| --slime | Ruse of an Ooze (Goopy Le Grande, Normal) |
| --sandbox-map | Observatorio de prueba con acceso al primer nivel |

En Inkwell Isle One se camina con las flechas o WASD. Acércate al huerto (The Root Pack) o al árbol de Goopy (Ruse of an Ooze) y presiona Z o Enter para jugar. Al salir de un nivel vuelves a la posición de regreso del original y queda guardada en la ranura. En cualquier momento puedes presionar `F2` para saltar directo a The Devil (Normal), o usar `--devil` al ejecutar. En la casa y el tutorial, Z o Enter también confirma cuando aparece un aviso. M o Tab recorre las escenas de prueba fuera de una partida guardada.

En el observatorio, camina hasta el centro y pulsa Z o Enter cuando se ilumine. Elige volver al mapa desde la pausa o la pantalla de fin para regresar al observatorio.

En el menú, Z, Enter o Espacio confirma, las flechas o WASD cambian la selección y Esc vuelve. Durante el juego, Esc abre la pausa. Las ranuras y las opciones se guardan en `build/saves.dat`.

- [menu/](core/src/menu/mod.rs) navegación y estado del menú: `consts`, `structs`, `init`, `update` (despacho) y `screens_main` / `screens_options` (una función por pantalla).
- [title_menu.h](plataform_pc/title_menu.h) expone el estado y las acciones de menú a la capa SDL.
- [title_menu.cpp](plataform_pc/title_menu.cpp) dibuja el menú y gestiona sus recursos y sonidos.
- [menu_profile.h](plataform_pc/menu_profile.h) declara el progreso por ranura.
- [menu_profile.cpp](plataform_pc/menu_profile.cpp) guarda las ranuras, las preferencias y la mejor nota del primer nivel.
- [atlas_text.h](plataform_pc/atlas_text.h) declara las funciones compartidas de texto de atlas.
- [atlas_text.cpp](plataform_pc/atlas_text.cpp) mide y dibuja texto con las fuentes del atlas existente.
- [worldmap/mod.rs](core/src/worldmap/mod.rs) contiene el movimiento, las colisiones y la cámara del mapa, y las entradas a niveles (`map_entry_at`, posiciones de `MapLevelLoader` de Veggies y Slime, posición de regreso).
- [world1_colliders.rs](core/src/worldmap/world1_colliders.rs) contiene la geometría de colisión de la isla.
- [worldmap.cpp](plataform_pc/worldmap.cpp) dibuja el mapa y gestiona sus texturas y sonidos.
- [worldmap_depth.h](plataform_pc/worldmap_depth.h) define los recortes de la capa superior y la profundidad de dibujo de los puentes.
- [worldmap_entry.cpp](plataform_pc/worldmap_entry.cpp) muestra la entrada al primer nivel y la mejor nota guardada.
- [contact.rs](core/src/levels/devil/contact.rs) define qué formas hacen daño por contacto en el subsuelo de The Devil.
- [intro/](core/src/intro/mod.rs) simulación de la casa y el tutorial: `consts`, `structs`, `player_util`, `step_player`, `collision`, `house`, `tutorial`.
- [house_tutorial.cpp](plataform_pc/house_tutorial.cpp) dibuja las escenas de introducción y carga sus recursos.
- [overworld.rs](core/src/overworld.rs) y [overworld.cpp](plataform_pc/overworld.cpp) implementan la escena de prueba del observatorio.
- [greybox.h](plataform_pc/greybox.h) declara la configuración compartida de los modos greybox.
- [greybox.cpp](plataform_pc/greybox.cpp) actualiza los modos greybox a 60 Hz.
- [main.cpp](plataform_pc/main.cpp) coordina las transiciones y libera los recursos de cada escena.

## Ruse of an Ooze (Goopy Le Grande)

- [slime/mod.rs](core/src/levels/slime/mod.rs) reexporta: `consts` (fases, ids de animacion), `rand`, `logic` (init/update/knockout) y `hitboxes` (hurtboxes, signos de interrogacion, contacto).
- [slime/body/](core/src/levels/slime/body/mod.rs) (`consts`, `helpers`, `jump`, `punch`, `morph`) reproduce `SlimeLevelSlime.cs`: salto bajo/alto segun `patternString`, punetazo, morph de 7.5 s y muerte con espera de 3.5 s.
- [slime/tombstone.rs](core/src/levels/slime/tombstone.rs) reproduce `SlimeLevelTombstone.cs`: caida de 0.2 s desde y=550, barrido a 950 u/s, pase centrado en el jugador y golpe con ventana de dano de los eventos del clip.
- [slime_atlas.h](plataform_pc/slime_atlas.h) / [slime_bg_atlas.h](plataform_pc/slime_bg_atlas.h) tablas autogeneradas (61 animaciones + fondo del bosque).
- [slime_rays.cpp](plataform_pc/slime_rays.cpp) reproduce el shader `LightRay` (dos texturas que se deslizan en sentidos opuestos, recortadas por la mascara del rayo, 24 pasos/s).
- [devil_assets.cpp](plataform_pc/devil_assets.cpp) memoria de The Devil: `devil_p1_atlas` y `devil_p3_atlas` estan agrupados por ataque/fase (tools/repack_devil_atlas.py, `DEVIL_P*_GROUP_*`). Cada cuadro carga de golpe lo que se dibuja, carga en segundo plano lo que avisa el core (`devil_upcoming`, [upcoming.rs](core/src/levels/devil/upcoming.rs)) y libera lo demas. Las paginas van en QOI ([qoi_codec.h](plataform_pc/qoi_codec.h), tools/png2qoi.cpp), sin perdida y rapido de decodificar. Los fondos tambien entran ahi: `devil_bg` (sala del trono, sin las capas viejas del infierno, tools/repack_devil_bg.py) vive hasta caer al infierno, y `devil_bg2` (tools/extract_devil_bg2.py, sprites originales de Cuphead_Data a resolucion completa) tiene la cueva de la transicion (grupo 1) y el infierno de Fases 2-4 (grupo 0), segun `devil_transition_view`.
- [render_devil_bg.cpp](plataform_pc/render_devil_bg.cpp) fondo del infierno (Phase2Background: ParallaxLayer Comparative + ScrollingSprite como en level37) y la cueva de Phase1Transition.
- [player_scared_atlas.h](plataform_pc/player_scared_atlas.h) Intro_Scared del jugador (tools/extract_player_scared.py); su pagina va en el hueco extra de `Assets::cuphead` y solo se carga en The Devil.
- [render_slime.cpp](plataform_pc/render_slime.cpp) dibuja el bosque por `m_SortingOrder`, la sombra, el slime, la lapida, el polvo y la explosion.
- [pack_slime_atlas.py](../tools/pack_slime_atlas.py) muestrea los `.anim` originales a su `m_SampleRate` y empaqueta los atlas.
- [pack_slime_audio.py](../tools/pack_slime_audio.py) convierte musica y SFX del nivel a WAV 22050 Hz.
- [scene_dump.py](../tools/scene_dump.py), [dump_slime_anims.py](../tools/dump_slime_anims.py) y [dump_sprite_bounds.py](../tools/dump_sprite_bounds.py) documentan de donde salen posiciones, tiempos y cajas.
- [dump_animator.py](../tools/dump_animator.py) vuelca los estados y transiciones de los `AnimatorController` (Intro/Intro_Loop, Jump_Squish_End, Punch_Blink_Start, torns y Smash de la lapida).
- [find_sprite_guid.py](../tools/find_sprite_guid.py) localiza el nombre de un sprite a partir del guid de la escena (haces de luz).
- [audit_slime_area.py](../tools/audit_slime_area.py) mide el area de sprites por grupo para decidir escalas del atlas.

## The Devil (core/src/levels/devil/)

Cada archivo guarda una parte de `DevilState`; la logica es la misma que tenia el antiguo `mod.rs` de 2840 lineas. `mod.rs` solo declara los modulos y reexporta su API.

- [consts.rs](core/src/levels/devil/consts.rs) indices de animacion, estados del jefe, HP por fase, plataformas, tablas de patrones y helpers de easing/azar.
- [init.rs](core/src/levels/devil/init.rs) `init_devil_state`: estado inicial de la pelea.
- [hitboxes.rs](core/src/levels/devil/hitboxes.rs) hurtboxes de cabeza, arana y dragon, dano al jefe y colision de Peashot/EX contra esbirros.
- [tables.rs](core/src/levels/devil/tables.rs) lee los colliders animados (diablo sentado y cabeza gigante con CollisionChild) por (clip, tiempo); [colliders.rs](core/src/levels/devil/colliders.rs) lo genera `tools/gen_devil_colliders.py` desde los AnimationClip (60 muestras/s). Las 11 cajas del dragon son cajas giradas (`Obb`) que siguen al cuerpo fotograma a fotograma: [dragon_obb.rs](core/src/levels/devil/dragon_obb.rs), generado por `tools/gen_devil_dragon_obb.py` desde los sprites de DEVIL_P1_DRAGON_ATK. [hazard_cols.rs](core/src/levels/devil/hazard_cols.rs) (generado por tools/gen_devil_hazards.py) trae los colliders animados de la explosion de la bomba, las llamas (fire dancer) y la arana; el craneo usa el radio 40 del prefab. Ningun collider del Devil es fijo. El diablo sentado no hace dano al tocarlo (no tiene DamageDealer) y la bomba solo se parrea: dana su explosion.
- [skeleton.rs](core/src/levels/devil/skeleton.rs) esqueleto de la muerte de Fase 1 (DEVIL_P1_DEATH_JUMP): hace dano por contacto, no recibe.
- [underground.rs](core/src/levels/devil/underground.rs) intro, derrota de Fase 1 y plataformas de poker.
- [transition.rs](core/src/levels/devil/transition.rs) transicion de Fase 1 a 2 como `phase_1_end_trans` (camara, scroll de 3685 px de Phase1, ZoomOut, Intro_Scared sin control, la cabeza empieza a t=4.3) y `devil_transition_view` para el render.
- [imps.rs](core/src/levels/devil/imps.rs) esbirros (imps) y su ataque.
- [flames.rs](core/src/levels/devil/flames.rs) tridente (llamas), seleccion de patron de Fase 1 y `start_next_pattern`.
- [phase_start.rs](core/src/levels/devil/phase_start.rs) arranque de Fases 3 y 4, knockout final y explosiones de victoria.
- [chips.rs](core/src/levels/devil/chips.rs) fichas, bombas, hachas, calaveras y lagrimas (peligros de Fases 3 y 4).
- [hands.rs](core/src/levels/devil/hands.rs) manos gigantes y swoopers.
- [ai.rs](core/src/levels/devil/ai.rs) `update_ai`: orquesta cada frame; delega en [ai_throne.rs](core/src/levels/devil/ai_throne.rs) (Fase 1, sala del trono) y [ai_underground.rs](core/src/levels/devil/ai_underground.rs) (Fases 2 a 4).
- [player_hits.rs](core/src/levels/devil/player_hits.rs) parry contra el jefe y dano de peligros al jugador.
- [contact.rs](core/src/levels/devil/contact.rs) formas que hacen dano por contacto en el subsuelo.
- [collision_tests.rs](core/src/levels/devil/collision_tests.rs) pruebas de colision del subsuelo.

## Pruebas del core (core/src/tests/)

Se ejecutan con `cargo test --release` dentro de `core/`. Hacen falta `plataform_pc/ffi_core.h` y los archivos del core.

- [mod.rs](core/src/tests/mod.rs) ayudantes compartidos (`fresh_state`, `empty_input`).
- [player.rs](core/src/tests/player.rs) salto, dash, parry, Super EX, camara y VFX.
- [veggies.rs](core/src/tests/veggies.rs) The Root Pack: Papa, Cebolla, Rabano, Zanahoria, intro y puntuacion.
- [ffi.rs](core/src/tests/ffi.rs) constantes `SFX_*`/`VFX_*` iguales en Rust y en `ffi_core.h`.
- [scenes.rs](core/src/tests/scenes.rs) mapa, casa, tutorial y menu.
- [devil.rs](core/src/tests/devil.rs) y [slime.rs](core/src/tests/slime.rs) los dos jefes de los niveles nuevos.


## Modulos del nucleo reorganizados
- [types/](core/src/types/mod.rs) constantes, hurtboxes, sfx, structs por jefe (`structs_veggies`, `structs_devil`, `structs_slime`, `structs_game`) y `layout_checks` (asserts de layout FFI).
- [weapons/](core/src/weapons/mod.rs) `hits` (dano a jefes), `bullets`, `ex` (super arte) y `shoot` (disparo).
- [lib.rs](core/src/lib.rs) solo declara modulos; `init.rs` (game_init*) y `update.rs` (game_update).

- `plataform_pc/worldmap_entry.cpp`: burbuja original de entrada a nivel (bubble 9-slice + circulo con Z). `worldmap_card.cpp`: tarjeta original de dificultad (title_card_*, titulos de TitleCards_W1); assets en `assets/map_ui/`. La dificultad elegida aun no afecta al nivel.
- `plataform_pc/film_grain.cpp`: grano original (127 cuadros 1024x512 en `assets/film_grain/`, formula del shader: grano.rgb*(imagen+(1-grano.a))), dibujado una vez por cuadro tras la aberracion cromatica en `present_with_fx`. Los grano antiguos (title_menu, worldmap, house_tutorial, render) quedaron desactivados.
- [plane/](core/src/plane/mod.rs): avion de Cuphead (en desarrollo, aun sin conectar al juego). `motor.rs` reproduce `PlanePlayerMotor.cs`. Plan por etapas en `PLAN_AVION.md`.
- [core/src/plane/peashot.rs](core/src/plane/peashot.rs) disparo basico del avion (PlaneWeaponPeashot: 0.07 s, 1800 px/s, daño 4, alterna y ±20, version encogida).
- [core/src/plane/status.rs](core/src/plane/status.rs) vida (3), invulnerabilidad (2 s al golpe, 3 s al revivir), encogerse con cooldown 0.233 s y cajas de impacto 75x75 / 45x45.
- [core/src/levels/frogs/](core/src/levels/frogs/mod.rs) Ribby & Croaks: propiedades originales (Normal). Plan en PLAN_RANAS_FLOR.md.

- `core/src/levels/frogs/` (Ribby & Croaks, Normal; fases Main, Roll y Morph completas): `rand.rs`, `sched.rs` (agenda de eventos que reemplaza las corrutinas), `short.rs`, `tall.rs`, `firefly.rs`, `ease.rs`, `morph.rs` (maquina tragamonedas, monedas, balas serpiente/tigre/bisonte/oni), `sim.rs` (director), `hits.rs` (colisiones, parry y plataformas de la tragamonedas donde se para el jugador), `anim.rs` (transiciones automaticas del Animator y caja de golpe del fotograma actual), `colliders.rs` (generado por tools/gen_frogs_colliders.py desde los clips), `game.rs` (estado dentro de GameState.frogs, sfx, K.O.), `view.rs` (`frogs_view` para C++). `sfx.rs` deriva los 23 eventos y 9 bucles de sonido (orden de plataform_pc/frogs_sfx_table.h; los .wav `frg_*` los genera tools/pack_frogs_audio.py).
- Ranas en C++: [render_frogs.cpp](plataform_pc/render_frogs.cpp) dibuja salon, ranas, proyectiles y maquina con rodillos; `assets.cpp` carga los atlas (la maquina se carga al transformarse y las ranas se liberan despues); `main.cpp` MODE_FROGS (`--frogs`); sonidos en `sfx_frogs_*.wav` (FROGS_SFX_NAMES en sound_bank.cpp). Falta: musica del nivel (bgm_frogs.wav), sprites del oni/DEMONTRIGGER, titulo en imagen.
- `core/src/levels/flower/` (Cagney Carnation, Normal; fases 1 y 2): `consts.rs`, `state.rs`, `plats.rs` (3 plataformas que suben/bajan), `sim.rs` (director y temporizadores), `body.rs` (ataques: laser, manos, gattling, vides, polen), `shots.rs` (bumeran, balas, nube, polen), `plants.rs` (semillas, venus, chomper, mini flor, manos), `hits.rs`, `game.rs`, `view.rs` (`flower_view` para C++, FlowerView = 868 B), `anim_*_gen.rs`/`props_gen.rs`/`colliders*.rs` (generados). Motor comun: `animctl.rs` (Animator), `coltab.rs`, `levels/hooks.rs` (registro de niveles: update, golpes, `x_bounds`, `camera_x`).
- Flor en C++: [render_flower.cpp](plataform_pc/render_flower.cpp) (paralaje, plataformas, plantas, proyectiles, manos); atlas `flower_atlas.h` generado por tools/pack_flower_atlas.py; sonidos `flw_*.wav` y `flower_sfx_table.h` por tools/pack_flower_audio.py; `main.cpp` MODE_FLOWER (`--flower`). Falta: entrada en el mapa, musica propia (usa bgm_frogs), sprites de la nube (CLOUD), reducir el atlas (23 paginas).

- [rustfmt.toml](core/rustfmt.toml) estilo de `cargo fmt` (120 columnas). Las tablas generadas (colliders, anim_*_gen, props_gen, hazard_cols, tear_roots, world1_colliders) llevan `#[rustfmt::skip]` en su `mod` para que no se inflen.
