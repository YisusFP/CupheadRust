# CupheadRust Â· estado del proyecto

Actualizado el 17 de diciembre de 2026. Documento corto para retomar una sesiÃ³n con cualquier asistente.

## Punto de partida

La raÃ­z de trabajo se obtiene con `git rev-parse --show-toplevel`. Revisar `git status` antes de editar y conservar el trabajo existente.

El objetivo inmediato es pulir la Isla 1 en PSP antes de publicar una beta. El Diablo sirve ademÃ¡s para probar transiciones y calidad visual. Las demÃ¡s islas y la Xbox clÃ¡sica quedan para despuÃ©s. El proyecto es de un fan y el desarrollo ha contado con asistencia de IA.

## DÃ³nde estÃ¡ cada cosa

| Ruta | Responsabilidad |
|---|---|
| `core/src/` | SimulaciÃ³n Rust a 60 Hz en coordenadas 1280 Ã— 720. Armas, estados, niveles y progreso. |
| `shared/` | Renderizado comÃºn, escenas y contrato de FFI en `ffi_core.h`. Revisar repercusiones en los demÃ¡s destinos. |
| `platforms/psp/` | Backend GU, cachÃ© T8, controles, sonidos, carga y mÃ©tricas. `main.cpp` controla el bucle. |
| `platforms/pc/` y `platforms/android/` | Adaptadores de PC y Android ARM64. El Android tiene cÃ³digo propio ademÃ¡s de lo compartido. |
| `assets/`, `tools/`, `builds/` | Recursos fuente, utilidades y resultados de compilaciÃ³n, respectivamente. |
| `installer/` | Instalador Windows para PSP con recursos previamente convertidos. Falta el flujo de extracciÃ³n desde el juego del usuario. |

## Estado comprobado y lÃ­mites

- Equipo principal de prueba PSP-1000 con ARK y pantalla de 480 Ã— 272. El port incluye inicio, partidas, mapa, tienda, jefes, dos Run & Gun y controles configurables.
- L + R + START cambia entre compacto, rendimiento, diagnÃ³stico y apagado. En pausa se puede usar TriÃ¡ngulo. FREE mide renderizado sin lÃ­mite. SIM mide pasos lÃ³gicos. La pantalla no presenta 200 imÃ¡genes distintas por segundo.
- Si se suspende un combate se abandona el intento al despertar. Se vuelve al mapa o al selector. La Ãºltima prueba de mapa recuperÃ³ las 35 pÃ¡ginas y rondÃ³ los 60 FPS. El mapa no usa RAM volÃ¡til por decisiÃ³n del usuario.
- La versiÃ³n instalada verificada es `psp-r20261217-01`. La compilaciÃ³n local posterior con diagnÃ³stico de salidas de cÃ¡mara todavÃ­a no se ha instalado. Android se probÃ³ en un Huawei P40 lite.
- Rust pasÃ³ 367/367 en release. El lector de mosquitos protege el cuadro cero. Spread bÃ¡sico registra 16.054/16.054 posiciones Ãºnicas en la traza de verduras 180133 y 21.294/21.340 en 180243. Investigar el aterrizaje del cuadro 928 en esta Ãºltima. La baterÃ­a de replay incluye 53 coincidencias y 3 trazas sin simulaciÃ³n. Las trazas disponibles no validan `check_boss=1`.
- No presentar esta rama como lista para distribuciÃ³n. Faltan pruebas prolongadas, revisiÃ³n de guardado y FFI y validaciÃ³n en mÃ¡s consolas.

## PrÃ³xima sesiÃ³n

Leer [el plan](ROADMAP.md) y [los experimentos](OPTIMIZATIONS.md). Revisar el pico inicial de las ranas y la transiciÃ³n a resultados por separado.

## CompilaciÃ³n y diagnÃ³stico

- Desde `core`, ejecutar `cargo test --offline --lib shot_origins` y `cargo test --offline --release --lib` segÃºn el alcance. Registrar fallos sin rebajar los umbrales.
- Para PSP, `build_psp.bat` compila Rust nightly, enlaza con PSPSDK mediante WSL Ubuntu-24.04 y empaqueta. Verificar el entorno de WSL y el contenido antes de desplegar. PC usa `build_pc.bat` y Android tiene `platforms/android/build.ps1`.
- La carpeta de la consola es `PSP/GAME/CupheadRustGU`. La letra de unidad puede cambiar. Con autorizaciÃ³n, respaldar antes de instalar y verificar los archivos por SHA-256. Conservar partidas, controles y plugins.
- Al acabar una prueba, salir con HOME y activar ConexiÃ³n USB. Copiar `arranque.log`, `perf-resumen.csv`, `perf-gu.csv`, `perf-mapa.csv`, `fps-gu.csv` y `perf-diablo.csv` antes de reiniciar. Verificar fechas porque algunos registros pueden pertenecer a otra sesiÃ³n.

## Auditoría de jefes y proyectiles del 17 de diciembre

[Resultados locales](../sesiones/2026-12-17/auditoria-isla/) y [procedimiento](MAPA.md#auditoría-de-la-isla-1). Se compararon 21 trazas de jefes y 44 grupos de proyectiles. Los umbrales iniciales conservan diferencias conocidas. Las trazas cortas de Goopy tienen tan solo una y tres muestras en dos casos.

### Revisión de Goopy y verduras · psp-r20261217-03

[Auditoría verificada](../sesiones/2026-12-17/goopy-verduras-verificado/jefes.csv) y [367 pruebas en release](../sesiones/2026-12-17/isla-goopy-verduras-final.log). Ningún mínimo se redujo. La versión nueva interpreta la pose desde el atlas y distingue la tierra en la salida de la cebolla, por lo que las mejoras incluyen cambios de medición.

- Goopy pasa de 458 a 852 coincidencias de 2592 muestras. `SlimeLevel.OnLevelStart` y `SlimeLevelTombstone.StartIntro/move_cr` justifican adelantar las tarjetas en el replay y posponer los sorteos de la lápida en el juego. En 155128 coinciden f12 y f42. El parry extra de f1628 desapareció sin suprimir contactos. GoldenMasterPlugin guarda 0x12345678 en las seis capturas. Sigue pendiente registrar las decisiones aleatorias originales para distinguir errores de trayectoria de saltos diferentes.
- Verduras pasa de 29788 a 30898 coincidencias de 34848 muestras de clips y de 1694 a 1707 de 1730 muestras de sprites. Se corrigieron la reanudación de potato_cr entre series y la caja móvil de Charge completo contra cebolla y zanahoria según anim_charge_full_intro y anim_charge_full_loop. En 180552 coinciden el impacto f3771, la derrota de la cebolla f3873 y la entrada de la zanahoria f4080. La vida del jefe aún se sincroniza en replay asistido. No extender los resultados a otros blancos ni a Charge sin cargar.
