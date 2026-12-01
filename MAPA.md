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
| --slime | Ruse of an Ooze (Goopy Le Grande; dificultad segun `game_set_difficulty`) |
| --blimp | Hilda Berg (FlyingBlimpLevel, Normal) |
| --blimp-taurus | Hilda Berg empezando en Taurus (debug: vida al 90%) |
| --blimp-moon | Hilda Berg empezando en la luna (debug: vida al 30%) |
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
- [worldmap/collide.rs](core/src/worldmap/collide.rs) empuje del jugador del mapa contra segmentos, circulos y cajas (`resolve_map_collisions`).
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
- [slime/diff.rs](core/src/levels/slime/diff.rs) tabla de dificultad de `LevelProperties.Slime.GetMode` (Simple/Regular/Experto): vida y umbrales del timeline (Simple: `Generic` 0.8, `BigSlime` 0.56, sin lapida), saltos, `Punch` y `Tombstone` por estado; `jump_state` = `CurrentPropertyState` capturado por `jump_cr`.
- [slime/debug.rs](core/src/levels/slime/debug.rs) `slime_debug_shapes` (FFI): colliders reales de Goopy para el overlay F1/H (circulos del cuerpo, caja raiz, ArmCollider, cuerpo aplastado, signos `?` y lapida al golpear), mismo contrato `[tipo, x, y, a, b, angulo]` que Blimp/Flower.
- [PENDIENTE_SLIME.md](PENDIENTE_SLIME.md) y [pendiente_slime_gate.patch](pendiente_slime_gate.patch) revision de Goopy (2026-11-30): defectos, evidencia y estado; el parche ya esta aplicado en el core (se conserva como registro).
- [slime_atlas.h](plataform_pc/slime_atlas.h) / [slime_bg_atlas.h](plataform_pc/slime_bg_atlas.h) tablas autogeneradas (66 animaciones, incluido el sprite fijo `TOMB_FALL` del estado `Fall` de la lapida, + fondo del bosque).
- [slime_rays.cpp](plataform_pc/slime_rays.cpp) reproduce el shader `LightRay` (dos texturas que se deslizan en sentidos opuestos, recortadas por la mascara del rayo, 24 pasos/s); muestreo por columna y tramos de mascara precalculados.
- [devil_assets.cpp](plataform_pc/devil_assets.cpp) memoria de The Devil: `devil_p1_atlas` y `devil_p3_atlas` estan agrupados por ataque/fase (tools/repack_devil_atlas.py, `DEVIL_P*_GROUP_*`). Cada cuadro carga de golpe lo que se dibuja, carga en segundo plano lo que avisa el core (`devil_upcoming`, [upcoming.rs](core/src/levels/devil/upcoming.rs)) y libera lo demas. Las paginas van en QOI ([qoi_codec.h](plataform_pc/qoi_codec.h), tools/png2qoi.cpp), sin perdida y rapido de decodificar. Los fondos tambien entran ahi: `devil_bg` (sala del trono, sin las capas viejas del infierno, tools/repack_devil_bg.py) vive hasta caer al infierno, y `devil_bg2` (tools/extract_devil_bg2.py, sprites originales de Cuphead_Data a resolucion completa) tiene la cueva de la transicion (grupo 1) y el infierno de Fases 2-4 (grupo 0), segun `devil_transition_view`.
- [render_devil_bg.cpp](plataform_pc/render_devil_bg.cpp) fondo del infierno (Phase2Background: ParallaxLayer Comparative + ScrollingSprite como en level37) y la cueva de Phase1Transition.
- [player_scared_atlas.h](plataform_pc/player_scared_atlas.h) Intro_Scared del jugador (tools/extract_player_scared.py); su pagina va en el hueco extra de `Assets::cuphead` y solo se carga en The Devil.
- [veggies_kf.h](plataform_pc/veggies_kf.h) tablas autogeneradas (desde los AnimationClip de Unity) con el sprite exacto por frame de 24 fps de los clips de Papa/Cebolla/lagrimas/Zanahoria/mini-zanahorias; las usa render_veggies.cpp.
- [carrot.rs](core/src/levels/veggies/carrot.rs) Zanahoria (`VeggiesLevelCarrot.cs`): tabla Simple/Regular/Experto, `rings_cr`/`carrot_cr` en paralelo, Attack_Start al final de la vuelta de Idle y zanahorias de fondo (tambien tras el KO).
- [carrot_minis.rs](core/src/levels/veggies/carrot_minis.rs) mini-zanahorias (`VeggiesLevelCarrotHomingProjectile.cs`): homing, `dying_cr`, explosion Dead_A/Dead_B, congelado por el KO y `OnLevelEnd`.
- [render_slime.cpp](plataform_pc/render_slime.cpp) dibuja el bosque por capa (`Background`/`Foreground`) y `m_SortingOrder`, con la rotacion de cada `Light_Ray_*`, la sombra, el slime, la lapida, el polvo y la explosion.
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
- [flames/pattern.rs](core/src/levels/devil/flames/pattern.rs) eleccion del siguiente patron de Fase 1 (`start_next_pattern`) y del tipo de trinche (`next_pitchfork_attack_type`).
- [phase_start.rs](core/src/levels/devil/phase_start.rs) arranque de Fases 3 y 4, knockout final y explosiones de victoria.
- [chips.rs](core/src/levels/devil/chips.rs) fichas, bombas, hachas, calaveras y lagrimas (peligros de Fases 3 y 4).
- [hands.rs](core/src/levels/devil/hands.rs) manos gigantes y swoopers.
- [ai.rs](core/src/levels/devil/ai.rs) `update_ai`: orquesta cada frame; delega en [ai_throne.rs](core/src/levels/devil/ai_throne.rs) (Fase 1, sala del trono) y [ai_underground.rs](core/src/levels/devil/ai_underground.rs) (Fases 2 a 4).
- [player_hits.rs](core/src/levels/devil/player_hits.rs) parry contra el jefe y dano de peligros al jugador.
- [contact.rs](core/src/levels/devil/contact.rs) formas que hacen dano por contacto en el subsuelo.
- [collision_tests.rs](core/src/levels/devil/collision_tests.rs) pruebas de colision del subsuelo.

## Hilda Berg (core/src/levels/blimp/)

- [blimp/mod.rs](core/src/levels/blimp/mod.rs) declara y reexporta el nivel; `props.rs` y los `anim_*_gen.rs` son generados.
- [blimp/props.rs](core/src/levels/blimp/props.rs) `LevelProperties.FlyingBlimp` (Normal) volcado por `tools/gen_properties.py` (HP 2600, linea de tiempo 0.95 Taurus / 0.77 Generic / 0.64 SagOrGem / 0.46 Generic / 0.34 Moon).
- [blimp/consts.rs](core/src/levels/blimp/consts.rs) posiciones de `scene_level_flying_blimp.unity` (BlimpLady (244,-71), pivot, ProjectileRoot, ArrowRoot, TransformationPoint, GeminiSpawnRadius, MoonLadySpawnPoint/MorphEndPoint, puntos del OVNI) y cajas de los prefabs `FlyingBlimp_*` (tools/dump_blimp_scene.py, dump_blimp_prefabs.py, dump_blimp_fields.py).
- [blimp/lady.rs](core/src/levels/blimp/lady.rs) `FlyingBlimpLevelBlimpLady`: intro, `PathMovement` (circulo de radio 80 con inversion), dash/summon (D0.5,1, hold, dash 2700 px/s a -1280, vuelta a 780) y `Appear` tras una constelacion. Avanza los 5 Animator (cuerpo y capas L1-L3 + constellation handler) y despacha sus eventos.
- [blimp/lady/dash.rs](core/src/levels/blimp/lady/dash.rs) `dash_cr` de Hilda: inhala, Dash_Start, hold, exhala, vuelo a -1280 y vuelta.
- [blimp/attacks.rs](core/src/levels/blimp/attacks.rs) Taurus (Taurus_Attack), Sagittarius (anticipacion 0.5 s, flechas), Gemini (Gemini_Attack + orbe), disparo "HA" y tornado.
- [blimp/attacks/basic.rs](core/src/levels/blimp/attacks/basic.rs) ataques base: disparo "HA" (`shoot_update`) y tornado (`tornado_update`).
- [blimp/enemies.rs](core/src/levels/blimp/enemies.rs) canoneros `FlyingBlimpLevelEnemy` y `spawnEnemy_cr` (spawnString/typeString con oleadas dobles `"50-250"`, parry de los A, FireSingle a 525 px/s en A y FireSpreadshot de 4 balas a 475 en 90 grados en B, un solo FlipEnemy al volver) y `split_row`/`TOKENS` compartidos con la luna.
- [blimp/objects.rs](core/src/levels/blimp/objects.rs) estructuras planas de los objetos (Enemy, Shot, Star, Arrow, Ufo, GeminiSphere, Tornado, Cloud y Spawner); [blimp/state.rs](core/src/levels/blimp/state.rs) guarda `Lady`, `Moon` y `BlimpGame`.
- [blimp/shots.rs](core/src/levels/blimp/shots.rs) balas de canon, "HA" (400->1600 px/s), balas del orbe de Geminis, flechas teledirigidas de Sagitario (HomingProjectile), estrellas de la luna, tornado y el orbe giratorio.
- [blimp/moon.rs](core/src/levels/blimp/moon.rs) `FlyingBlimpLevelMoonLady`: aparece en BlimpLady + (72, 109), morph (MoveTowards 300 px/s cada 0.1 s, crazyAHold/crazyBHold), lluvia de estrellas, OVNIs A/B con rayo (ataque de 10 s) y `SetBounds` tras Morph_End (limite derecho 390).
- [blimp/moon/ufo.rs](core/src/levels/blimp/moon/ufo.rs) OVNIs de la fase luna: aparicion, `move_towards` y rayo.
- [blimp/hits.rs](core/src/levels/blimp/hits.rs) colliders animados de la jefa y la luna (`boss_circle`, `boss_takes_damage`), hijo TaurusCollider (`taurus_box`), peashot contra jefe/esbirros/flechas (las estrellas no tienen DamageReceiver), caja del avion, peligros (offsets de los prefabs; balas y estrellas rosas tambien dañan, el orbe de Geminis no), `contact_deaths` (bala de canonero y flecha mueren al tocar al avion) y parry rosa.
- [blimp/sim.rs](core/src/levels/blimp/sim.rs) director: linea de tiempo, `nextPattern_cr` (su WaitForSeconds(1f) corre aunque la jefa no este Idle), corrutinas pendientes que esperan a que la jefa este Idle y K.O.
- [blimp/game.rs](core/src/levels/blimp/game.rs) union con `GameState`: init, cuadro, combate del avion, muerte y `step_plane` (movimiento/disparo del avion).
- [blimp/view.rs](core/src/levels/blimp/view.rs) `blimp_view()` (`BlimpView`, 1508 B; `tests/ffi.rs` comprueba que coincide con el `static_assert` de `ffi_core.h`) para el render. OVNIs: `flag` bit 2 = collider del rayo encendido, bit 4 = clip beam_end (0.333 s), `anim` = cuadros desde End. Canoneros: `flag` 1 tambien mientras explotan (`variant` 4). `lady_flags` 16/32 = HitFlash de la jefa/luna, `portrait` = retrato de la tarjeta de derrota, `pea_shrunk` = peashots encogidos.
- [plane/sfx.rs](core/src/plane/sfx.rs) sonidos del jugador en los niveles de avion (`PSFX_*`, bit i = fila i de `BLIMP_PLAYER_SFX`): impactos, EX, golpe + crack, parry, barra del HUD y explosion del K.O.; `blimp::begin_frame` / `end_frame` ([blimp/psfx.rs](core/src/levels/blimp/psfx.rs)) los juntan en `BlimpGame::psfx` -> `BlimpView.psfx`.
- [plane/player.rs](core/src/plane/player.rs) `PlanePlayer`: motor, estado (3 HP, invulnerabilidad 2 s), encogerse, parry y armas (`PlaneInput`); lo usan los niveles de avion.
- [plane/player_damage.rs](core/src/plane/player_damage.rs) parry, hurtbox y dano del avion (`parry_hit`, `hurtbox`, `hit`, `hit_ending`).
- [plane/weapons.rs](core/src/plane/weapons.rs) `PlanePlayerWeaponManager`: basico, EX (ex_cr, -10 de barra), super_cr (barra a 0, Inactive hasta ver Ending) y cambio peashot/bomba; pruebas en [plane/weapons_tests.rs](core/src/plane/weapons_tests.rs).
- [plane/super_bomb.rs](core/src/plane/super_bomb.rs) `PlaneSuperBomb` (AbstractPlaneSuper + PlaneSuperBomb + animator_super_bomb): intro en pausa, cuenta de 3 s / earlyExplosion, collider de la explosion (radio 120 -> 300), daño 38 cada 0.25 s, onda x1.15 y eventos del clip; temblor de bomb_cr. Pruebas en [plane/super_tests.rs](core/src/plane/super_tests.rs).
- [plane/player_super.rs](core/src/plane/player_super.rs) el avion alrededor del super: PauseAll/UnpauseAll, golpe sin perder vida (State == Super), super_cr del WeaponManager y orden motor/HandleShrunk tras Unpause.
- [plane/player_tests.rs](core/src/plane/player_tests.rs) pruebas de `PlanePlayer` (movidas desde player.rs).
- [plane/projectiles.rs](core/src/plane/projectiles.rs) EX del peashot, temporizadores por receptor (DamageDealer) y `Arsenal` (proyectiles vivos que guarda el nivel).
- [plane/bomb.rs](core/src/plane/bomb.rs) bomba (`PlaneWeaponBombProjectile`), explosion y bomba EX teledirigida.
- [blimp/pweapons.rs](core/src/levels/blimp/pweapons.rs) proyectiles del avion contra jefa, TaurusCollider, canoneros, flechas y OVNIs; los ids de estrellas quedan reservados sin collider (reemplaza update_player_bullets en este nivel) y explosion del super (`super_hits`).
- [blimp/bug_tests.rs](core/src/levels/blimp/bug_tests.rs) pruebas de la auditoria de jugabilidad (8 bugs): rosas por contacto, spreadshot del canonero B, oleadas dobles y listas largas, peashot que atraviesa estrellas, orbe de Geminis inofensivo, flecha que muere al tocar, punteria/director y cola visible del rayo del OVNI.
- [blimp/super_tests.rs](core/src/levels/blimp/super_tests.rs) el super dentro del nivel: la jefa se congela en la intro y la explosion le da 4 golpes de 38 sin barra. `game.rs` (`super_paused`, `step_super_paused`, fase Update del super tras las colisiones) y `update.rs` (cuadros con PauseManager en pausa) lo conectan.
- [blimp/colliders.rs](core/src/levels/blimp/colliders.rs) evalua las curvas de [blimp/colliders_gen.rs](core/src/levels/blimp/colliders_gen.rs) (CircleCollider2D animado de la jefa y `child_pos`: localPosition animada de TaurusCollider, m_PositionCurves de Taurus_Attack).
- [blimp/plane_intro.rs](core/src/levels/blimp/plane_intro.rs) entrada del avion en las tarjetas (LevelInit oculta el sprite, PlayIntro a 0.65 s, Intro -> Idle); prueba con Retry.
- [blimp/flash.rs](core/src/levels/blimp/flash.rs) `HitFlash.cs` de BlimpLady y MoonLady (0.1 s; 3 cuadros teñidos y 5 normales por vuelta a 60 Hz).
- [render_blimp.cpp](plataform_pc/render_blimp.cpp) dibuja cielo/dia-noche, jefa con constelaciones y HitFlash, luna, avion (peashot normal o encogido, EX, super) y atenuacion; [render_blimp_draw.h](plataform_pc/render_blimp_draw.h) dibujo comun de los dos atlas (`BlimpAtlas`).
- [render_blimp_objects.cpp](plataform_pc/render_blimp_objects.cpp) canoneros A/B (con explosion), balas, "HA" (HA_Start + HA), orbe, flecha grande, estrellas (volteadas al azar), estrellas teledirigidas de Sagitario (sagg_star), tornado y OVNIs (aviso, rayo y beam_end).
- [blimp_extra_atlas.h](plataform_pc/blimp_extra_atlas.h) atlas complementario (`assets/blimp_extra_atlas_N.png`): canonero B (a_blimp_enemy_*, enemy_explode_2), peashot encogido (weaponPshotA/B) y retratos de derrota; lo genera [tools/pack_blimp_extra_atlas.py](../tools/pack_blimp_extra_atlas.py) sin tocar las 36 paginas del atlas principal.
- [render_end_blimp.cpp](plataform_pc/render_end_blimp.cpp) retrato y frase de Hilda Berg en la tarjeta de derrota (Main / constelaciones / luna, `FlyingBlimpLevel.BossPortrait/BossQuote`).
- [render_blimp_bg.cpp](plataform_pc/render_blimp_bg.cpp) fondo (ScrollingSprite/FadeBackground: cielo, nubes, niebla, colinas, estrellas con el cambio a noche) y primer plano (spawners de bosques, suelo y objetos delante del avion, con FlyingBlimpLevelDarken).
- [tools/build_sprite_index.py](../tools/build_sprite_index.py) indice completo guid -> sprite del export (tools/cache/sprite_guid.json) para todos los empaquetadores.
- [tools/pack_blimp_atlas.py](../tools/pack_blimp_atlas.py) empaqueta los sprites desde los `.anim` originales con `gen_animator.py`; [blimp_guid_cache.py](../tools/blimp_guid_cache.py) indexa los guid de sprite.
- [tools/dump_blimp_scene.py](../tools/dump_blimp_scene.py), [dump_blimp_fields.py](../tools/dump_blimp_fields.py), [dump_blimp_prefabs.py](../tools/dump_blimp_prefabs.py), [scene_chain.py](../tools/scene_chain.py) y [anim_sprites.py](../tools/anim_sprites.py) documentan de donde salen posiciones, cajas y sprites.
- Audio del jugador: `BLIMP_PLAYER_SFX` (misma tabla generada, keys de Plane_Audio.prefab, `blp_<nombre>_NN.wav`) y `SoundBank::sfx_blimp_player`; `main.cpp` toca `BlimpView.psfx` y lleva el bucle de disparo con `BlimpView.ploops`.
- Audio: [blimp_sfx_table.h](plataform_pc/blimp_sfx_table.h) lo genera [tools/pack_blimp_audio.py](../tools/pack_blimp_audio.py) (resuelve cada clip por el nombre del AudioSource y cachea `tools/cache/audio_guid.json`); `BLIMP_PLANE_SFX` trae super_beam_start, el tic-tac del super y su explosion. `main.cpp` reinicia los bucles (pedaleo, rueda, motor, disparo, tic-tac) despues de `audio_stop_sfx` (pausa, retry).
- Pendiente: entrada en el mapa, boton de cambio de arma en el FFI, piezas del canonero al morir (FlyingBlimp_Piece*) y reducir el atlas (36 paginas de 2048).

## Pruebas del core (core/src/tests/)

Se ejecutan con `cargo test --release` dentro de `core/`. Hacen falta `plataform_pc/ffi_core.h` y los archivos del core.

- [mod.rs](core/src/tests/mod.rs) ayudantes compartidos (`fresh_state`, `empty_input`).
- [player.rs](core/src/tests/player.rs) salto, dash, parry, Super EX, camara y VFX.
- [player_combat.rs](core/src/tests/player_combat.rs) dano, Super, EX, VFX y enfriamiento del dash del jugador.
- [veggies.rs](core/src/tests/veggies.rs) The Root Pack: Papa, Cebolla, Rabano, Zanahoria, intro y puntuacion.
- [veggies_diff.rs](core/src/tests/veggies_diff.rs) Simple/Experto de Papa, Cebolla y Rabano, golpe en el intro de la Cebolla, In_Idle/llanto contra Steam y death_progress por dificultad.
- [veggies_carrot_minis.rs](core/src/tests/veggies_carrot_minis.rs) mini-zanahorias: `dying_cr`, contacto con el jugador y `OnLevelEnd` tras el KO.
- [veggies_onion.rs](core/src/tests/veggies_onion.rs), [veggies_carrot.rs](core/src/tests/veggies_carrot.rs) y [veggies_boss.rs](core/src/tests/veggies_boss.rs) pruebas de la cebolla, la zanahoria (incluye Simple/Experto, Idle -> Attack_Start y AttackEnd en paralelo contra Steam) y de intro/muerte/puntuacion de The Root Pack.
- [ffi.rs](core/src/tests/ffi.rs) constantes `SFX_*`/`VFX_*` iguales en Rust y en `ffi_core.h`.
- [scenes.rs](core/src/tests/scenes.rs) mapa, casa, tutorial y menu.
- [scenes_menu.rs](core/src/tests/scenes_menu.rs) menu de inicio, ranuras, seleccion de jugador y opciones.
- [devil.rs](core/src/tests/devil.rs) y [slime.rs](core/src/tests/slime.rs) los dos jefes de los niveles nuevos.
- [devil_rules.rs](core/src/tests/devil_rules.rs) The Devil: cola de fases, esbirros, plataformas y contacto.
- [slime_debug.rs](core/src/tests/slime_debug.rs) `slime_debug_shapes` refleja `body_off`, caja raiz, ArmCollider (solo hurtbox), signos `?` activos y el golpe de la lapida.
- [slime_diff.rs](core/src/tests/slime_diff.rs) dificultades de Goopy: Regular identico a `init`, Simple (1000 HP, estado `Generic`, `BigSlime` 0.56, K.O. del grande sin lapida) y Experto (1400 HP, `groundDelay` 0.001/0.05, lapida en 0.36 a 1050 u/s con 11 offsets).
- [slime_gate.rs](core/src/tests/slime_gate.rs) casos de Goopy contra las trazas de Steam (b_box de los CSV): punetazo con giro (122534 498-521), fases del punetazo, tiempo en el suelo, apertura, Goopy grande muriendo/giro con parpadeo/cuerpo hasta Explode, lapida (ventanas, esperas del Animator, sin teletransporte) y K.O.
- [slime_gate_tomb.rs](core/src/tests/slime_gate_tomb.rs) casos de la lapida de Goopy (receptor, ventana de dano, esperas del Animator, K.O.).
- [traces/legacy/](core/src/tests/traces/README.md) trazas viejas de Goopy sin `_ev.csv` (002618, 002757, 122534, 122645): fuera del replay, siguen como evidencia `b_box` para `slime_gate*`.
- [golden_master.rs](core/src/tests/golden_master.rs) y [traces/README.md](core/src/tests/traces/README.md) arnes Golden Master para reproducir trazas CSV frame a frame grabadas con `tools/GoldenMasterMod` (`GoldenMasterPlugin.cs` filas del motor, `AvCapture.cs` sprites/colliders/sonido, `EvCapture.cs` eventos del EX y ticks en `<traza>_ev.csv`): bucle de reproduccion y pruebas del arnes. `CLOSED_LEVELS` (hoy `blimp` y `slime`) decide que niveles hacen fallar el test; las trazas de los demas solo se reportan como EN PROGRESO.
- [golden_parse.rs](core/src/tests/golden_parse.rs) metadatos y filas de las trazas, lectura del CSV y estado inicial de cada traza.
- [golden_check.rs](core/src/tests/golden_check.rs) comparacion de cada fila (x, y, hp, shrunk, p_box, b_box...) y mensaje de divergencia.
- [golden_super.rs](core/src/tests/golden_super.rs) Super en las trazas: pulsacion deducida de `super_meter` (o con fila propia si el motor corre antes que el WeaponManager), cuadros sin fila (intro y explosion), golpe durante la cuenta, temblor de bomb_cr tomado de `p_box`, auditoria de la explosion contra 110454 y del temblor contra 130144.
- [golden_ev.rs](core/src/tests/golden_ev.rs) replay asistido con `<traza>_ev.csv` (eventos reales `ex_start`/`ex_fire`/`ex_end` de `tools/GoldenMasterMod/EvCapture.cs`): el disparo del EX se toma del evento grabado y se contrastan inicio y fin; sin ese archivo el replay no cambia.
- [golden_movement.rs](core/src/tests/golden_movement.rs) cobertura de la captura de movimiento de Goopy (Regular, Peashooter, sin EX): dash en suelo y aire, golpe, aterrizaje tras golpe y parry; y prueba del gancho asistido del EX. Basta con que una captura este completa; las parciales solo se informan.
- [golden_blimp.rs](core/src/tests/golden_blimp.rs) ayudas del arnes para Hilda Berg (vida del jefe sincronizada, damageStun real de Steam, golpe durante el K.O., barra deducida sin `super_meter`) y auditoria del collider de la luna contra `b_box`.
- [golden_av.rs](core/src/tests/golden_av.rs) auditoria de hitboxes contra `trace_blimp_20261129_130144_av.jsonl` (snapshots `bx`/`sp` de Steam): TaurusCollider, colliders de los prefabs respecto al pivote del sprite y tamaños del rayo de los OVNIs.


## Modulos del nucleo reorganizados
- [types/](core/src/types/mod.rs) constantes, hurtboxes, sfx, structs por jefe (`structs_veggies`, `structs_devil`, `structs_slime`, `structs_game`) y `layout_checks` (asserts de layout FFI).
- [weapons/](core/src/weapons/mod.rs) `hits` (dano a jefes), `bullets`, `ex` (super arte) y `shoot` (disparo).
- [lib.rs](core/src/lib.rs) solo declara modulos; `init.rs` (game_init*) y `update.rs` (game_update).
- [player/](core/src/player.rs) motor de tierra: `player.rs` (orden del cuadro, `update_player`) con `hit` (muerte y damageStun), `ex` (temporizador, EX en curso y arranque), `dash` (arranque y dash en curso) y `anim` (clip final y polvo de carrera).
- [combat/hit.rs](core/src/combat/hit.rs) golpe al jugador (`apply_player_hit`), pre-paso de parry y pruebas de circulo/mini zanahoria.
- [animctl/tests.rs](core/src/animctl/tests.rs) pruebas del motor de AnimatorController.

- `plataform_pc/worldmap_entry.cpp`: burbuja original de entrada a nivel (bubble 9-slice + circulo con Z). `worldmap_card.cpp`: tarjeta original de dificultad (title_card_*, titulos de TitleCards_W1); assets en `assets/map_ui/`. La dificultad elegida aun no afecta al nivel.
- `plataform_pc/film_grain.cpp`: grano original (127 cuadros 1024x512 en `assets/film_grain/`, formula del shader: grano.rgb*(imagen+(1-grano.a))), dibujado una vez por cuadro tras la aberracion cromatica en `present_with_fx`. Los grano antiguos (title_menu, worldmap, house_tutorial, render) quedaron desactivados.
- [plane/](core/src/plane/mod.rs): avion de Cuphead (lo usa Hilda Berg). `motor.rs` reproduce `PlanePlayerMotor.cs`. Plan por etapas en `PLAN_AVION.md`.
- [core/src/plane/peashot.rs](core/src/plane/peashot.rs) disparo basico del avion (PlaneWeaponPeashot: cada 6 cuadros, 1800 px/s, daño 4, alterna y ±20, BulletRoot (54,13), version encogida).
- [core/src/plane/status.rs](core/src/plane/status.rs) vida (3), invulnerabilidad (2 s al golpe, 3 s al revivir), encogerse con cooldown 0.233 s y cajas de impacto 75x75 / 45x45.
- [core/src/levels/frogs/](core/src/levels/frogs/mod.rs) Ribby & Croaks: propiedades originales (Normal). Plan en PLAN_RANAS_FLOR.md.

- `core/src/levels/frogs/` (Ribby & Croaks, Normal; fases Main, Roll y Morph completas): `rand.rs`, `sched.rs` (agenda de eventos que reemplaza las corrutinas), `short.rs`, `tall.rs`, `firefly.rs`, `ease.rs`, `morph.rs` (maquina tragamonedas; `morph/bullets.rs` monedas y balas serpiente/tigre/bisonte/oni, `morph/machine.rs` monedas, ataque y rodillos, `morph/tests.rs`), `sim.rs` (estado de las ranas; `sim/attacks.rs` arranques y pasos de cada rana, `sim/director.rs` fases, patrones, morph y rodada), `hits.rs` (colisiones, parry y plataformas de la tragamonedas donde se para el jugador), `anim.rs` (transiciones automaticas del Animator y caja de golpe del fotograma actual), `colliders.rs` (generado por tools/gen_frogs_colliders.py desde los clips), `game.rs` (estado dentro de GameState.frogs, sfx, K.O.), `view.rs` (`frogs_view` para C++). `sfx.rs` deriva los 23 eventos y 9 bucles de sonido (orden de plataform_pc/frogs_sfx_table.h; los .wav `frg_*` los genera tools/pack_frogs_audio.py).
- Ranas en C++: [render_frogs.cpp](plataform_pc/render_frogs.cpp) dibuja salon, ranas, proyectiles y maquina con rodillos; `assets.cpp` carga los atlas (la maquina se carga al transformarse y las ranas se liberan despues); `main.cpp` MODE_FROGS (`--frogs`); sonidos en `sfx_frogs_*.wav` (FROGS_SFX_NAMES en sound_bank.cpp). Falta: musica del nivel (bgm_frogs.wav), sprites del oni/DEMONTRIGGER, titulo en imagen.
- `core/src/levels/flower/` (Cagney Carnation, Normal; fases 1 y 2): `consts.rs`, `state.rs`, `plats.rs` (3 plataformas que suben/bajan), `sim.rs` (director y temporizadores), `body.rs` (ataques: laser, manos, gattling, vides, polen), `shots.rs` (bumeran, balas, nube, polen), `plants.rs` (semillas, venus, chomper, mini flor, manos), `hits.rs`, `game.rs`, `view.rs` (`flower_view` para C++, FlowerView = 868 B), `anim_*_gen.rs`/`props_gen.rs`/`colliders*.rs` (generados). Motor comun: `animctl.rs` (Animator), `coltab.rs`, `levels/hooks.rs` (registro de niveles: update, golpes, `x_bounds`, `camera_x`).
- Flor en C++: [render_flower.cpp](plataform_pc/render_flower.cpp) (paralaje, plataformas, plantas, proyectiles, manos); atlas `flower_atlas.h` generado por tools/pack_flower_atlas.py; sonidos `flw_*.wav` y `flower_sfx_table.h` por tools/pack_flower_audio.py; `main.cpp` MODE_FLOWER (`--flower`). Falta: entrada en el mapa, musica propia (usa bgm_frogs), sprites de la nube (CLOUD), reducir el atlas (23 paginas).

- [rustfmt.toml](core/rustfmt.toml) estilo de `cargo fmt` (120 columnas). Las tablas generadas (colliders, anim_*_gen, props_gen, hazard_cols, tear_roots, world1_colliders, dragon_obb) llevan `#[rustfmt::skip]` en su `mod` para que no se inflen.

## Verificador A/V de Hilda Berg (tools/avcheck)

- [core/src/avcheck/mod.rs](core/src/avcheck/mod.rs) FFI del verificador, solo con `cargo build --features avcheck` (nunca en el juego ni en `cargo test`): `av_replay_*` y `av_blimp_shapes_tagged`.
- `av_plane_rotation` (avcheck/mod.rs): angulo de `PlanePlayer::rotation` para auditarlo contra los bounds del sprite de Steam.
- [core/src/avcheck/replay.rs](core/src/avcheck/replay.rs) reproduce `<traza>.csv` con las ayudas de `tests/golden_*.rs` sin borrar balas ni parar en la primera divergencia, y acumula el sonido de cada `game_update`.
- [core/src/avcheck/steam_events.rs](core/src/avcheck/steam_events.rs) lee de `_av.jsonl` las decisiones al azar de Steam (patrones, SagOrGem, canoneros, estrellas, OVNIs, inicio de ataques).
- [core/src/avcheck/replay/steer.rs](core/src/avcheck/replay/steer.rs) y [steer_lady.rs](core/src/avcheck/replay/steer_lady.rs) sincronizan ese azar (indices de las cadenas, semilla, sentido del bucle y esperas de la jefa contra `b_box`).
- `levels/blimp/debug.rs`: `for_each_shape` + `debug::tag` (entidad de cada forma; `blimp_debug_shapes` da lo mismo que antes).
- `tools/avcheck/` (C++): `sdl_shim.cpp` (SDL falso que guarda cada copia), `av_port.cpp` (render real -> bounds de Unity, formas -> Collider2D), `av_steam.cpp`, `av_audio.cpp` (sonidos de `dispatch_tick_audio` con nombres de Steam), `av_compare*.cpp`, `av_report.cpp`, `av_main.cpp`; `gen_av_tables.py` genera `av_tables_gen.h` (incluye `AV_BLIMP_PLAYER_SFX`); [av_baseline.py](../tools/avcheck/av_baseline.py) compara/reescribe las lineas base para `build_avcheck.bat` (mismo calculo que el awk del `.sh`). `av_capture.cpp` (modelo de cache de AvCapture: objetos refrescados cada 16 cuadros). Compila con `build_avcheck.bat [run|baseline [jefe]]` (MSVC) o `build_avcheck.sh run|baseline [jefe]`; `run` recorre todas las `trace_<jefe>_*_av.jsonl` y falla si alguna categoria empeora contra `core/src/tests/traces/<traza>_avcheck_baseline.txt` (`baseline` la reescribe); reportes en `build/avcheck/<traza>_avcheck.txt`.
