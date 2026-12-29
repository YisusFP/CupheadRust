# Modo speedrun

Base del modo speedrun: reglas, cronómetro, parciales y marcas. Las categorías y sus reglas se leyeron en [speedrun.com/cuphead](https://www.speedrun.com/cuphead) y [Category Extensions](https://www.speedrun.com/cuphead_category_extensions) el 28 de diciembre de 2026.

## Probarlo en PC

```
cuphead_demake.exe --speedrun list
cuphead_demake.exe --speedrun isle1 --difficulty regular
cuphead_demake.exe --slime --speedrun level --difficulty expert
```

El cronómetro sale en el título de la ventana y los parciales en la consola. Las marcas se guardan en `build/speedrun.dat`; `saves.dat` no cambia de formato. En las islas hay que elegir una partida vacía (Isle I) o una recién llegada a la isla (Isle II y III).

## Categorías

| Id | Categoría | Empieza | Termina | Pide |
|---|---|---|---|---|
| `any` | Any% | partida limpia | K.O. del Diablo | nada más |
| `allflags` | All Flags | partida limpia | K.O. del Diablo | 17 jefes, King Dice y los 6 run and gun |
| `low` | Low% | partida limpia | K.O. del Diablo | sin run and gun, mausoleos, monedas ni compras |
| `100`, `100full` | 100% | partida limpia | lo último que falte | todo en Regular o más, 3 mausoleos y 40 monedas. Full Clear suma la tienda completa y los 9 minijefes |
| `200`, `200full` | 200% | partida limpia | lo último que falte | lo mismo, con todos los jefes en Expert |
| `allsp` | All S+P Ranks | partida limpia | K.O. del último | S en los 19 jefes y P en los 6 run and gun |
| `simple`, `simplelow` | Simple% | partida limpia | puerta de King Dice | como Any% y Low% en Simple |
| `isle1` a `isle3` | Individual Isles | primer nivel de la isla | K.O. del último jefe | los jefes de la isla; los run and gun son opcionales |
| `level` | Nivel suelto, Any% | — | K.O. o meta | vale el tiempo de la tarjeta |
| `levelgrade` | Nivel suelto, Highest Grade | — | K.O. o meta | B+ en Simple, A+ en Regular, S en Expert; A+ en run and gun |

- **En Simple** no hay pelea contra el Diablo: Any%, All Flags y Low% terminan al elegir dificultad en «All Bets Are Off!».
- **NMG** (`--nmg`) existe para Any%, All Flags, 100% y 200%. Prohíbe congelar a Beppi y saltarse la fase 2 de Sally. Cada Luigi Swap suma 4 segundos.
- **Cambiar de dificultad** a media carrera no se permite. Si vences a alguien en otra, no cuenta y hay que repetirlo.
- **El reloj no se detiene en pausa.** Se llevan dos tiempos: con cargas y sin ellas. La marca usa el tiempo sin cargas.
- **No cuentan** las carreras donde se usó el modo foto, F1 o el atajo del Diablo.

Interpretado, porque la página no lo dice: las reglas de 200% y de All S+P Ranks (salen del porcentaje y del nombre), y que 100% y 200% terminan con lo último que falte.

Fuera: Legacy 1.0, todo lo de DLC, 300%, Co-op y New Game+. De Category Extensions solo están las islas.

## Qué falta para abrir cada una

La lista de lo que tiene el port está en `pc_content()` ([speedrun_pc.cpp](../platforms/pc/speedrun_pc.cpp)). Al agregar ahí un nivel, sus categorías se abren solas.

| Falta | Abre |
|---|---|
| King Dice desde el mapa | Any%, All Flags y Low% en Simple, y Simple% |
| El Diablo desde el mapa, además de lo anterior | Las mismas en Regular, y All S+P Ranks |
| Expert disponible en una partida nueva | Las mismas en Expert, e Isle I en Expert |
| Mausoleos II y III, y la moneda 40 | 100% y 200% |
| Los 9 minijefes | Full Clear |

## Cómo está hecho

- [core/src/speedrun/](../core/src/speedrun/mod.rs) tiene toda la lógica. Solo observa: nunca toca `GameState`, así que no afecta a las trazas.
- [ffi_speedrun.h](../shared/ffi_speedrun.h) es la frontera. La plataforma manda eventos (`speedrun_event`), lo que lleva la partida (`speedrun_inventory`) y el tiempo real (`speedrun_tick`).
- [speedrun_pc.cpp](../platforms/pc/speedrun_pc.cpp) mira `App` una vez por vuelta, desde una sola línea del bucle de `main.cpp`. Las escenas no saben que existe. Los niveles se reconocen por `state.level_id`, no por `AppMode`.
- El índice de `STAGES` y de `CATEGORIES` se guarda en las marcas: **no reordenar, solo agregar al final.**

## Pendiente

1. **Cronómetro en pantalla y menú para elegir categoría.** El dibujo va en `present_with_fx` (`app_present.cpp`), antes de `SDL_RenderPresent`.
2. **King Dice.** Mandar `EV_SELECT` al confirmar su tarjeta de dificultad: es el final de Simple. En su nivel suelto, el tiempo de la tarjeta es `Hub.time`, no `fight_time`.
3. **NMG.** Falta detectar las tres técnicas y mandar `EV_TECH`. Hoy una carrera NMG no las vigila.
4. **Fresh Expert.** `profile_expert_unlocked` pide los contratos de la isla 1.
5. **PSP.** El módulo no se compila ahí hasta activar `psp_speedrun` en `core/Cargo.toml`, así que hoy no ocupa RAM. Leer antes la guía de PSP: el reloj debe dibujarse a 480 × 272 y sin leer la tarjeta durante la pelea.
