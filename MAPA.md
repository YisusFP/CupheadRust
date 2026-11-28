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

En Inkwell Isle One se camina con las flechas o WASD. Acércate al camino junto al huerto y presiona Z o Enter para jugar The Root Pack. En cualquier momento puedes presionar `F2` para saltar directo a The Devil (Normal), o usar `--devil` al ejecutar. En la casa y el tutorial, Z o Enter también confirma cuando aparece un aviso. M o Tab recorre las escenas de prueba fuera de una partida guardada.

En el observatorio, camina hasta el centro y pulsa Z o Enter cuando se ilumine. Elige volver al mapa desde la pausa o la pantalla de fin para regresar al observatorio.

En el menú, Z, Enter o Espacio confirma, las flechas o WASD cambian la selección y Esc vuelve. Durante el juego, Esc abre la pausa. Las ranuras y las opciones se guardan en `build/saves.dat`.

- [menu/mod.rs](core/src/menu/mod.rs) actualiza la navegación y el estado del menú.
- [title_menu.h](plataform_pc/title_menu.h) expone el estado y las acciones de menú a la capa SDL.
- [title_menu.cpp](plataform_pc/title_menu.cpp) dibuja el menú y gestiona sus recursos y sonidos.
- [menu_profile.h](plataform_pc/menu_profile.h) declara el progreso por ranura.
- [menu_profile.cpp](plataform_pc/menu_profile.cpp) guarda las ranuras, las preferencias y la mejor nota del primer nivel.
- [atlas_text.h](plataform_pc/atlas_text.h) declara las funciones compartidas de texto de atlas.
- [atlas_text.cpp](plataform_pc/atlas_text.cpp) mide y dibuja texto con las fuentes del atlas existente.
- [worldmap/mod.rs](core/src/worldmap/mod.rs) contiene el movimiento, las colisiones y la cámara del mapa.
- [world1_colliders.rs](core/src/worldmap/world1_colliders.rs) contiene la geometría de colisión de la isla.
- [worldmap.cpp](plataform_pc/worldmap.cpp) dibuja el mapa y gestiona sus texturas y sonidos.
- [worldmap_depth.h](plataform_pc/worldmap_depth.h) define los recortes de la capa superior y la profundidad de dibujo de los puentes.
- [worldmap_entry.cpp](plataform_pc/worldmap_entry.cpp) muestra la entrada al primer nivel y la mejor nota guardada.
- [contact.rs](core/src/levels/devil/contact.rs) define qué formas hacen daño por contacto en el subsuelo de The Devil.
- [intro/mod.rs](core/src/intro/mod.rs) ejecuta la simulación de la casa y el tutorial.
- [house_tutorial.cpp](plataform_pc/house_tutorial.cpp) dibuja las escenas de introducción y carga sus recursos.
- [overworld.rs](core/src/overworld.rs) y [overworld.cpp](plataform_pc/overworld.cpp) implementan la escena de prueba del observatorio.
- [greybox.h](plataform_pc/greybox.h) declara la configuración compartida de los modos greybox.
- [greybox.cpp](plataform_pc/greybox.cpp) actualiza los modos greybox a 60 Hz.
- [main.cpp](plataform_pc/main.cpp) coordina las transiciones y libera los recursos de cada escena.

## Ruse of an Ooze (Goopy Le Grande)

- [slime/mod.rs](core/src/levels/slime/mod.rs) registra fases, umbrales del timeline Normal, ids de animacion, hurtboxes y dano por contacto.
- [slime/body.rs](core/src/levels/slime/body.rs) reproduce `SlimeLevelSlime.cs`: salto bajo/alto segun `patternString`, punetazo, morph de 7.5 s y muerte con espera de 3.5 s.
- [slime/tombstone.rs](core/src/levels/slime/tombstone.rs) reproduce `SlimeLevelTombstone.cs`: caida de 0.2 s desde y=550, barrido a 950 u/s, pase centrado en el jugador y golpe con ventana de dano de los eventos del clip.
- [slime_atlas.h](plataform_pc/slime_atlas.h) / [slime_bg_atlas.h](plataform_pc/slime_bg_atlas.h) tablas autogeneradas (61 animaciones + fondo del bosque).
- [render_slime.cpp](plataform_pc/render_slime.cpp) dibuja el bosque por `m_SortingOrder`, la sombra, el slime, la lapida, el polvo y la explosion.
- [pack_slime_atlas.py](../tools/pack_slime_atlas.py) muestrea los `.anim` originales a su `m_SampleRate` y empaqueta los atlas.
- [pack_slime_audio.py](../tools/pack_slime_audio.py) convierte musica y SFX del nivel a WAV 22050 Hz.
- [scene_dump.py](../tools/scene_dump.py), [dump_slime_anims.py](../tools/dump_slime_anims.py) y [dump_sprite_bounds.py](../tools/dump_sprite_bounds.py) documentan de donde salen posiciones, tiempos y cajas.
- [dump_animator.py](../tools/dump_animator.py) vuelca los estados y transiciones de los `AnimatorController` (Intro/Intro_Loop, Jump_Squish_End, Punch_Blink_Start, torns y Smash de la lapida).
- [find_sprite_guid.py](../tools/find_sprite_guid.py) localiza el nombre de un sprite a partir del guid de la escena (haces de luz).
- [audit_slime_area.py](../tools/audit_slime_area.py) mide el area de sprites por grupo para decidir escalas del atlas.

