# CupheadRust · estado del proyecto

Actualizado el 16 de diciembre de 2026. Documento corto para retomar una sesión con cualquier asistente.

## Punto de partida

La raíz de trabajo es `D:\CupheadProyecto\Unificado\CupheadRustByYisusFP`. La antigua carpeta de C quedó fuera del flujo de compilación. Hay cambios locales y archivos sin seguimiento. Revisar el estado antes de editar y conservar el trabajo existente.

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
- La PSP tiene la prueba gráfica del Diablo con destellos incluidos. La actualización está en `builds/psp-devil-test/`. La versión anterior sigue en `builds/psp/`. Falta comprobar la calidad en consola. Android se probó antes en un Huawei P40 lite. No asumir que las últimas modificaciones de PSP están validadas allí.
- El último ensayo de Rust en release dio 354/355 en una ejecución durante el ajuste de destellos. En Spread se igualaron 15,493 de 16,054 posiciones con la referencia de verduras. La dirección anterior al ajuste de giros alcanzaba 16,052. Conservar el cambio probado mientras se investiga. En debug también se observó un desbordamiento en `core/src/tests/golden_tree_mosq.rs` al calcular el cuadro anterior a cero.
- No presentar esta rama como lista para distribución. Faltan pruebas prolongadas, revisión de guardado y FFI y validación en más consolas.

## Próxima sesión

Leer [el plan](ROADMAP.md) y [los experimentos](OPTIMIZATIONS.md). La primera prueba gráfica se centra en la cabeza durante bomba y espiral en el infierno. Los nombres internos `devil_p3` incluyen ataques de la segunda fase jugable. Comparar con y sin las páginas opcionales, midiendo calidad a tamaño nativo y tiempos de cuadro. No mezclar esa prueba con cambios de lógica.

## Compilación y diagnóstico

- Desde `core`, ejecutar `cargo test --offline --lib shot_origins` y `cargo test --offline --release --lib` según el alcance. Registrar fallos sin rebajar los umbrales.
- Para PSP, `build_psp.bat` compila Rust nightly, enlaza con PSPSDK mediante WSL Ubuntu-24.04 y empaqueta. Verificar el entorno de WSL y el contenido antes de desplegar. PC usa `build_pc.bat` y Android tiene `platforms/android/build.ps1`.
- La carpeta de la consola es `PSP/GAME/CupheadRustGU`. La letra de unidad puede cambiar. Con autorización, respaldar antes de instalar y verificar los archivos por SHA-256. Conservar partidas, controles y plugins.
- Al acabar una prueba, salir con HOME y activar Conexión USB. Copiar `arranque.log`, `perf-resumen.csv`, `perf-gu.csv`, `perf-mapa.csv`, `fps-gu.csv` y `perf-diablo.csv` antes de reiniciar. Verificar fechas porque algunos registros pueden pertenecer a otra sesión.
