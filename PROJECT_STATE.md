# CupheadRust Â· estado del proyecto

Actualizado el 17 de diciembre de 2026. Documento corto para retomar una sesión con cualquier asistente.

## Punto de partida

La raíz de trabajo se obtiene con `git rev-parse --show-toplevel`. Revisar `git status` antes de editar y conservar el trabajo existente.

El objetivo inmediato es pulir la Isla 1 en PSP antes de publicar una beta. El Diablo sirve además para probar transiciones y calidad visual. Las demás islas y la Xbox clásica quedan para después. El proyecto es de un fan y el desarrollo ha contado con asistencia de IA.

## Dónde está cada cosa

| Ruta | Responsabilidad |
|---|---|
| `core/src/` | Simulación Rust a 60 Hz en coordenadas 1280 × 720. Armas, estados, niveles y progreso. |
| `shared/` | Renderizado común, escenas y contrato de FFI en `ffi_core.h`. Revisar repercusiones en los demás destinos. |
| `platforms/psp/` | Backend GU, caché T8, controles, sonidos, carga y métricas. `main.cpp` controla el bucle. |
| `platforms/pc/` y `platforms/android/` | Adaptadores de PC y Android ARM64. El Android tiene código propio además de lo compartido. |
| `assets/`, `tools/`, `builds/` | Recursos fuente, utilidades y resultados de compilación, respectivamente. |
| `installer/` | Instalador Windows para PSP con recursos previamente convertidos. Falta el flujo de extracción desde el juego del usuario. |

## Estado comprobado y límites

- Equipo principal de prueba PSP-1000 con ARK y pantalla de 480 × 272. El port incluye inicio, partidas, mapa, tienda, jefes, dos Run & Gun y controles configurables.
- L + R + START cambia entre compacto, rendimiento, diagnóstico y apagado. En pausa se puede usar Triángulo. FREE mide renderizado sin límite. SIM mide pasos lógicos. La pantalla no presenta 200 imágenes distintas por segundo.
- Si se suspende un combate se abandona el intento al despertar. Se vuelve al mapa o al selector. La última prueba de mapa recuperó las 35 páginas y rondó los 60 FPS. El mapa no usa RAM volátil por decisión del usuario.
- La versión instalada y verificada por SHA-256 es `psp-r20261217-03`. [Respaldo del ejecutable y los registros](../sesiones/2026-12-17/respaldos/PSP-antes-goopy-verduras/). Pendiente probar la revisión en hardware. Android se probó en un Huawei P40 lite.
- Rust pasó 367/367 en release. El lector de mosquitos protege el cuadro cero. Spread básico registra 16.054/16.054 posiciones únicas en la traza de verduras 180133 y 21.340/21.340 en 180243. La batería de replay incluye 53 coincidencias y 3 trazas sin simulación. Las trazas disponibles no validan `check_boss=1`.
- No presentar esta rama como lista para distribución. Faltan pruebas prolongadas, revisión de guardado y FFI y validación en más consolas.

## Próxima sesión

Leer [el plan](ROADMAP.md) y [los experimentos](OPTIMIZATIONS.md). Revisar el pico inicial de las ranas y la transición a resultados por separado.

## Compilación y diagnóstico

- Desde `core`, ejecutar `cargo test --offline --lib shot_origins` y `cargo test --offline --release --lib` según el alcance. Registrar fallos sin rebajar los umbrales.
- Para PSP, `build_psp.bat` compila Rust nightly, enlaza con PSPSDK mediante WSL Ubuntu-24.04 y empaqueta. Verificar el entorno de WSL y el contenido antes de desplegar. PC usa `build_pc.bat` y Android tiene `platforms/android/build.ps1`.
- La carpeta de la consola es `PSP/GAME/CupheadRustGU`. La letra de unidad puede cambiar. Con autorización, respaldar antes de instalar y verificar los archivos por SHA-256. Conservar partidas, controles y plugins.
- Al acabar una prueba, salir con HOME y activar Conexión USB. Copiar `arranque.log`, `perf-resumen.csv`, `perf-gu.csv`, `perf-mapa.csv`, `fps-gu.csv` y `perf-diablo.csv` antes de reiniciar. Verificar fechas porque algunos registros pueden pertenecer a otra sesión.

## Auditoría de jefes y proyectiles del 17 de diciembre

[Resultados locales](../sesiones/2026-12-17/auditoria-isla/) y [procedimiento](MAPA.md#auditoría-de-la-isla-1). Se compararon 21 trazas de jefes y 44 grupos de proyectiles. Los umbrales iniciales conservan diferencias conocidas. Las trazas cortas de Goopy tienen tan solo una y tres muestras en dos casos.

### Revisión de Goopy y verduras · psp-r20261217-03

[Auditoría verificada](../sesiones/2026-12-17/goopy-verduras-verificado/jefes.csv) y [367 pruebas en release](../sesiones/2026-12-17/isla-goopy-verduras-final.log). Ningún mínimo se redujo. La versión nueva interpreta la pose desde el atlas y distingue la tierra en la salida de la cebolla, por lo que las mejoras incluyen cambios de medición.

- Goopy pasa de 458 a 852 coincidencias de 2592 muestras. `SlimeLevel.OnLevelStart` y `SlimeLevelTombstone.StartIntro/move_cr` justifican adelantar las tarjetas en el replay y posponer los sorteos de la lápida en el juego. En 155128 coinciden f12 y f42. El parry extra de f1628 desapareció sin suprimir contactos. GoldenMasterPlugin guarda 0x12345678 en las seis capturas. Sigue pendiente registrar las decisiones aleatorias originales para distinguir errores de trayectoria de saltos diferentes.
- Verduras pasa de 29788 a 30898 coincidencias de 34848 muestras de clips y de 1694 a 1707 de 1730 muestras de sprites. Se corrigieron la reanudación de potato_cr entre series y la caja móvil de Charge completo contra cebolla y zanahoria según anim_charge_full_intro y anim_charge_full_loop. En 180552 coinciden el impacto f3771, la derrota de la cebolla f3873 y la entrada de la zanahoria f4080. La vida del jefe aún se sincroniza en replay asistido. No extender los resultados a otros blancos ni a Charge sin cargar.
