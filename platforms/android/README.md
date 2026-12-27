# Android ARM64

> [!NOTE]
> **Estado actual (en pausa desde el 15 de diciembre de 2026):** Esta plataforma conserva una copia independiente de los `.cpp` de PC tomada al crear el adaptador y no se ha sincronizado todavía con los avances posteriores del proyecto (niveles de Islas 2 y 3, `LevelKit`/`.chlvl`, mejoras de Casa/Mausoleo I, selector de idioma y nuevo audio). Consulta [../../PROJECT_STATE.md](../../PROJECT_STATE.md).

La carpeta src contiene una copia independiente de los 32 archivos C++ de platforms/pc al crear la plataforma. Solo Android usa estos archivos. El crate core, las cabeceras FFI y el dibujo de shared siguen compartidos. Los cambios posteriores en PC no se importan automáticamente.

## Compilación local

Desde la carpeta del proyecto, en PowerShell, ejecuta `.\platforms\android\build.ps1`. Usa -RefreshResources si cambió assets y -PackageOnly si solo cambió Java o el manifiesto. Las herramientas de este equipo están en D:\CupheadProyecto\AndroidSDK. Se requieren JDK 21, Python, Rust con aarch64-linux-android, SDL 2.32.10, NDK r27c, API 35 y Build Tools 35. La firma local de pruebas usa local-debug.p12. Conserva esa clave para actualizar el APK sin borrar los datos. No la uses para publicar.

## Instalación local

Copia los dos archivos de builds/android a Descargas. Instala CupheadRust-arm64.apk y elige recursos.zip desde la aplicación sin extraerlo. Reserva unos 3,2 GB en el teléfono para tener el ZIP y la copia instalada. El APK comprueba los nombres, tamaños y SHA-256 de los 1404 recursos. El ZIP contiene los recursos del proyecto local y debe mantenerse privado. Tras la primera importación puedes quitar el ZIP de Descargas. No desinstales la aplicación para actualizarla, pues Android borra las partidas privadas al desinstalar.

## Controles

Usa el joystick de ocho direcciones para moverte o navegar. SALTO salta y confirma, TIRO dispara y también corresponde a X de PC en el menú de partidas. DASH, EX, FIJAR, ARMA y EQUIPO se asignan a Mayús izquierda, V, C, Q y E. El botón de pausa sirve también para volver. OCULTAR deja libre la pantalla para el mando físico. Toca MANDO para recuperar la capa táctil.

La versión inicial requiere Android 7 o superior con ABI arm64-v8a. El modo horizontal conserva 1280 × 720 lógicos. Se desactivó el historial de retroceso de fotos de PC para ahorrar memoria. El juego guarda en la carpeta privada de la aplicación. La compatibilidad con mandos y el rendimiento deben comprobarse en cada modelo.

## Rendimiento desde 0.1.3

Toca FPS arriba a la izquierda para alternar entre el contador, el panel con gráfica y el botón compacto. Una pulsación larga con el contador visible reinicia el pico y el recuento del panel. La gráfica y la media cubren hasta 120 intervalos de presentación. La línea horizontal indica 16,67 ms. El pico y el número de cuadros superiores a 25 ms se acumulan hasta reiniciar o reanudar la actividad.

Cada segundo en primer plano se escribe un CSV local, incluso al ocultar el contador. No se graba la pantalla. Hay rotación a los 2 MiB y se conservan hasta 12 archivos en Android/data/io.yisusfp.cupheadrust/files/performance. Android puede eliminarlos al desinstalar. Con USB y depuración autorizada ejecuta python platforms/android/metricas.py para copiar el último archivo a builds/android/metricas y ver el resumen. Usa --file para un registro anterior.

La marca Unix utiliza el reloj del teléfono. Los periodos usan reloj monotónico. CPU mide tiempo de proceso en todos los hilos, con 100 % equivalente a un núcleo. RAM es RSS en MiB. Presentar mide el tiempo dentro de SDL_RenderPresent, incluida la espera de sincronización. Los umbrales de 25, 50 y 100 ms se solapan. Cada pico se atribuye al periodo en que terminó el intervalo. Una muestra sin cuadros tiene FPS cero y sin_cuadro_ms indica cuánto hace desde la última presentación, o -1 si aún no hubo ninguna. Las ventanas que incluyen varias escenas se indican como mixta. El resumen no excluye cargas.

## Prueba de FPS libres en Android 0.1.4

La primera ejecución solicita intervalo de presentación cero y reutiliza la interpolación de alta frecuencia del port. La simulación sigue a 60 Hz. Para volver al modo sincronizado activa VSync en las opciones de vídeo y aplica los cambios. La pantalla y el controlador pueden seguir limitando la salida. El contador mide llamadas de presentación completadas, no imágenes distintas mostradas físicamente. La prueba sin límite puede elevar el consumo y la temperatura.

El CSV añade vsync_solicitado. En el bosque se comprueba la cámara cada 100 ms como máximo. bosque_max indica el mayor recuento observado durante el periodo, o -1 si no hubo medición. x_pico, flores_pico y spikers_pico pertenecen a la primera muestra que alcanzó ese máximo. Es una estimación por centros y tipos de la vista de dibujo, excluye proyectiles, adornos y la máquina. No equivale a medir cuántos enemigos aparecieron por segundo.
