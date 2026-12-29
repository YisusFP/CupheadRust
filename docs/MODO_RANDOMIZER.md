# Modo Randomizer

Los 17 jefes de las tres islas cambian de lugar en el mapa. Antes de empezar se elige si las armas, el súper y el amuleto también son al azar. Todo sale de una semilla que se comparte como un código de diez símbolos.

## Probarlo en PC

```
cuphead_demake.exe --randomizer                 pantalla previa: opciones y semilla
cuphead_demake.exe --randomizer 27000-0GEBH     empieza el reto de ese código
cuphead_demake.exe --randomizer continue        sigue el último reto
```

El código, los jefes vencidos y las muertes salen en el título de la ventana. El reto se guarda solo en `build/randomizer.dat`; hay uno a la vez y empezar otro lo reemplaza. `saves.dat` no se toca.

En la fila **Semilla**, izquierda y derecha piden otra; aceptar permite escribir un código con el teclado, con la cruceta o pegado con Ctrl+V. Ctrl+C copia el actual.

Para ver el reparto completo de un código sin jugarlo (PowerShell, en `core/`):

```
$env:RANDO_CODE="27000-0GEBH"; cargo test --release randomizer::tests::spoiler -- --nocapture
```

## Reglas

- **Jefes.** Cada uno sale una sola vez, en cualquier isla. Los run and gun se quedan en su sitio. King Dice y el Diablo no entran.
- **Avance.** Cuenta el lugar, no el jefe: vencer a Goopy en el huerto abre la escalera del huerto. Por eso cualquier semilla se puede terminar. El reto acaba con los 17 lugares vencidos.
- **Equipo al azar.** Se sortea para cada nivel, también en los run and gun, y no cambia al reintentar. Las dos armas nunca son la misma. El amuleto es uno de los seis de la tienda.
- **Súper al azar.** El port solo tiene el Super Art I, así que hoy toca ese o ninguno.
- **Equipo no sorteado.** Se elige en la tarjeta del mapa, con todo desbloqueado. Las bombas del avión también vienen puestas.
- **No depende de la semilla:** la dificultad, que se elige en cada tarjeta, y los ataques de cada pelea, que siguen siendo al azar en cada intento.
- **La tarjeta del mapa** muestra el jefe original del lugar. El que toca se descubre al entrar.

## El código

Diez símbolos en base 32: 4 bits de versión, 6 de opciones, 32 de semilla y 8 de comprobación. Las opciones van dentro para que la otra persona juegue lo mismo. No usa I, L, O ni U, y acepta minúsculas. La comprobación detecta siempre un símbolo cambiado o dos intercambiados.

**Si un cambio hace que un código viejo dé otro reto, hay que subir `VERSION`** en `core/src/randomizer/mod.rs`. Pasa al tocar el orden de `PLACE_ENTRY`, las tablas de armas, súpers o amuletos, o `draw.rs`. Los códigos anteriores avisan entonces de que son de otra versión. La prueba `shared_codes_keep_giving_the_same_challenge` falla si se olvida.

## Cómo está hecho

- [core/src/randomizer/](../core/src/randomizer/mod.rs) tiene las reglas, el código, la partida de 16 bytes y la lógica de la pantalla previa. No toca `GameState`.
- [ffi_randomizer.h](../shared/ffi_randomizer.h) es la frontera con C++.
- [randomizer_pc.cpp](../platforms/pc/randomizer_pc.cpp) trabaja desde `main.cpp`; las escenas no saben que existe. Al salir del mapa cambia `trans.next_mode` por el jefe que toca, pone el equipo antes del primer paso de la pelea y apunta la victoria en el lugar. El avance vive en `App::no_progress`, con `active_save` en -1.
- [randomizer_setup.cpp](../platforms/pc/randomizer_setup.cpp) dibuja la pantalla previa y lee su teclado.

## Pendiente

1. **Entrar desde el menú de título**, con «Continuar» si hay un reto guardado.
2. **Mugman.** Sin partida abierta siempre se juega con Cuphead.
3. **Pantalla de final.** Hoy solo lo dicen el título de la ventana y la consola.
4. **Marcador en pantalla** con el código y el avance, en `present_with_fx`.
5. **Contratos.** No sale el aviso del contrato al volver al mapa.
6. **Súper Arts II y III.** Al portarlos, agregarlos a `SUPERS` y subir `VERSION`.
7. **PSP.** El módulo no se compila ahí hasta activar `psp_randomizer` en `core/Cargo.toml`. Los enganches serían `launch()` (`island_map.cpp`), donde se pone el equipo y `record_*` (`island_results.cpp`). La pantalla previa ya se maneja con la cruceta. Leer antes la guía de PSP.
