# Consola de desarrollo de PSP

> [!NOTE]
> **Nota de vigencia:** El flujo de `CupheadLive.prx` por PSPLink sigue operativo para pruebas por USB, pero varias referencias de este documento (como la ruta antigua `ms0:/PSP/GAME/CupheadRustGU/` frente a `CupheadRustDev`, el selector de 8 niveles previo a Beppi o las notas anteriores a los bancos `.bnd`, `devil_hd.bnd` y el `gu.idx` reducido) reflejan el entorno de laboratorio del 18–20 de diciembre de 2026. Consulta [../PROJECT_STATE.md](../PROJECT_STATE.md) y [../HERRAMIENTAS.md](../HERRAMIENTAS.md).

En Ubuntu con PSPSDK y el core PSP compilado, ejecutar desde platforms/psp

    make -j4 LIVE=1 CupheadLive.prx

### Media Engine opcional en CupheadLive

Desde platforms/psp con las dependencias de tools/psp_me/README.md en LabME

    make -j4 LIVE=1 LIVE_ME=1 CupheadLive.prx

Para alternar compilaciones con y sin ME, borrar solo CupheadLive.elf y
CupheadLive.prx antes de recompilar, porque ambos perfiles comparten la salida.
Los objetos de la variante ME viven en obj/live-me. Requiere MIST y
me-core-mapper de mcidclan (MIT) y kuBridge.

En el menú abrir L + R + START y cambiar Media Engine / niveles con X.
Apagado de inicio. Se aplica en la siguiente entrada desde el mapa o selector.
Los dos Run & Gun requieren sus bancos por bloques en host. El bosque usa
su propia lista de anticipación por posición. En los seis jefes se usan los
bancos instalados y se envían al ME las predicciones de páginas en RAM que
caben en el búfer. Hilda y el Diablo siguen leyendo de la tarjeta las páginas
que quedan fuera de RAM. El mausoleo, la puerta y el tutorial de avión usan
caché adicional cuando hay espacio y mantienen su carga inicial completa.

Comparar dos entradas con la misma repetición, frecuencia y modo FREE.
Verificar TREE_ME active=1 en el árbol o STAGE_ME active=1 en otros niveles
con banco. STAGE_BANK indica el archivo y los bytes en RAM. Una activación
con sent=0 quiere decir que no se delegó ninguna página en ese intento. En el resumen sent cuenta envíos,
hits páginas copiadas completas, late demandas resueltas por CPU antes de
terminar el ME, dropped predicciones reemplazadas y submit_us el tiempo
acumulado de preparar y enviar. Los hits incluyen precargas aún sin dibujar.
La primera predicción activa pide 400 KiB al heap tras asignar las páginas.
Se exige un margen estimado de 1 MiB al reservar. Si falla se usa CPU.
Al salir se libera el bloque salvo fallo del ME, para evitar reutilizarlo sin confirmación. Evitar suspender
durante esta primera prueba. PageBench validó reposo con la cola vacía.

### Lanzador

El lanzador publica la compilación local en host/CupheadLive.prx al arrancar
y ejecuta host0:/CupheadLive.prx por USB. Mantener los recursos instalados
en ms0:/PSP/GAME/CupheadRustGU/. Para probar otra compilación cerrar el
juego y volver a abrir el monitor y PSPLink. No copiar el PRX a la tarjeta.
El juego normal no inicia el monitor. Las dos versiones comparten recursos,
configuración y guardados. Usar la misma revisión de los recursos.

Instalar PSPLink USB v3.2.1 como aplicación aparte desde
https://github.com/pspdev/psplinkusb/releases/tag/v3.2.1
En Windows seguir https://pspdev.github.io/psplink/windows.html para
PSP Type B (054C:01C9). Mantener la captura USB desactivada.
Extraer pspsh-windows.zip en la ruta del monitor, bajo pspsh-windows/.
El ejecutable debe quedar en pspsh-windows/psplinkusb-windows/usbhostfs_pc.exe.

    python -u tools/psp_live.py D:/CupheadProyecto/ConsolaPSP

Para generar el banco opcional del mapa desde los archivos .gu locales
de builds/psp y builds/psp-mug (misma revisión que la consola), con python-lz4
desde la raíz y el directorio host creado:

    python platforms/psp/pack_live_map.py D:/CupheadProyecto/ConsolaPSP/host/map_live.lz4

Se lee desde el PC al entrar al mapa y se descarta al salir al nivel.
CACHE map=1 confirma la precarga. Con map=0 siguen disponibles las páginas
normales en la tarjeta. El tiempo del mapa depende también del transporte USB.
La caché temporal consume heap durante la escena. Comparar el heap después
de Liberar y contrastar CACHE extra con los slots realmente utilizados.

Abrir PSPLink en la PSP con el cable conectado y sin activar almacenamiento.
El monitor arranca usbhostfs_pc en localhost (base 17300), cambia al directorio
del juego y solicita una sola carga del PRX. Usar solo con la consola propia.
Para otra sesión salir del juego, cerrar el monitor con Ctrl+C y volver a abrir ambos.
Los registros locales .log y .csv se crean en registros/ del monitor.

Cada ventana dura al menos medio segundo. El nivel indica la escena al cierre
(999 fuera de partida). Pico incluye las pausas de carga. Log, GE e IO son
promedios en ms por cuadro de lógica, espera de sincronización gráfica y E/S.
GE no mide la ocupación total de GPU. Los tiempos crudos del CSV son sumas
en microsegundos salvo max_us. RAM libre es memoria del sistema en KiB.
PSPLink y la salida USB consumen recursos. No comparar sin tenerlo en cuenta.
Los mensajes se guardan al recibirlos, un apagado puede perder la última ventana.

## CH2 y auditoría de estabilidad

El monitor sigue leyendo CH1. CH2 separa las ventanas al cambiar de escena,
fase registrada, nivel o sincronización. Los eventos sin cuadros miden operaciones
bloqueantes en microsegundos y no se incluyen en los FPS. Liberar se registra
después de cerrar los bancos y reiniciar la caché, antes de guardar y recrear el
mapa. Guardar mide perf::save. CambioEscena incluye entradas a menús. Fase
identifica el cuadro en que cambia enemy.phase o devil.boss_state, no determina
cuánto dura la animación. La identificación de fundido usa el reloj de victoria.

Comparar al menos cuatro salidas del mismo jefe con el mismo personaje, equipo
y ruta. El monitor señala crecimientos consecutivos o slots y memoria volátil
aún contabilizados al liberar. Una alerta no confirma una fuga. Los descriptores
de textura son una tabla de hasta 704 entradas, reutilizadas por ruta y personaje.
El contador de VRAM es el espacio reservado por el render. Los slots indican
páginas con dueño en los distintos tipos de memoria. El contador volátil refleja
los bytes registrados por la caché, no el resultado del desbloqueo del kernel.

heap_usado_b y heap_libre_arena_b son los bytes asignados y libres dentro de la
arena de newlib según mallinfo. huecos cuenta bloques libres. sistema_max_b
corresponde a la mayor asignación libre del sistema, fuera del heap. Los WAV
se cuentan aparte de los bancos binarios de armas y jefes. No sumar estas
columnas entre sí. Las instantáneas no miden picos entre muestras.

    python tools/psp_audit.py ruta/al/registro.csv
    python tools/test_psp_live.py
    python tools/test_psp_lifecycle.py

La última prueba requiere un Developer Command Prompt de MSVC. Usa el banco
real con un cargador WAV simulado y un reloj de prueba para las transiciones.
Al acabar el juego, CH_EXIT pide al monitor que envíe exit a PSPLink antes del
reinicio automático. Mantener el monitor conectado al salir.

## Comparar sesiones

    python tools/psp_compare.py antes.csv ahora.csv

Se emparejan solo combates del mismo nivel, MHz y modo de sincronización.
Las duraciones y recorridos pueden diferir. La columna de ventanas lentas
cuenta intervalos con al menos un cuadro mayor a 33.333 ms. No es un
porcentaje de cuadros. Los fallos de caché se normalizan por segundo.

La prueba de caché en LIVE reserva páginas después de cargar los bancos de
audio. El tope usa la reserva de 8704 KiB del juego menos 1792 KiB y 4 KiB
de margen. Si se cambia PSP_HEAP_SIZE_KB, actualizar live_cache.h. El valor
efectivo se reduce si hay menos espacio o falla la asignación alineada.

## Cuadros lentos de CupheadLive

El monitor guarda las filas slow de perf-gu.csv en registros/detalle/ con el mismo nombre de sesión que el CSV CH2. El archivo aparece al recibir la primera fila CHS. El resumen CH2 sigue separado. Cada cuadro lento genera una línea completa con una sola llamada a fwrite, sin acumular medio segundo de registros. Un corte USB puede perder la última línea. El envío por stdout puede afectar el tiempo del siguiente cuadro.

En consola se imprimen los cuadros de 25 ms o más y los que tienen errores o falta de audio. El CSV conserva el umbral de la tarjeta (más de 16666 us, jugador vivo, sin victoria ni carga). Incluye la introducción y puede incluir la espera de sincronización. Los tiempos se solapan. La textura indicada es una referencia, no la lista completa de texturas preparadas. Reinicia el monitor y la aplicación LIVE para usar el protocolo nuevo.

## Botones remotos de CupheadLive

Con el monitor abierto, usa otra terminal desde la raíz del repositorio.

```powershell
$pc = 'D:/CupheadProyecto/ConsolaPSP'
python tools/psp_pad.py $pc ping
python tools/psp_pad.py $pc down 80
python tools/psp_pad.py $pc right+x 150
python tools/psp_pad.py $pc release
```

Botones digitales disponibles: up, down, left, right, x, circle, square, triangle, l, r, start y select. Duración de 30 a 1000 ms (100 por defecto). La pulsación se suma al mando físico y reemplaza la orden remota anterior. El ping no cambia los botones. Las órdenes no se encolan. Espera la confirmación antes de enviar la siguiente. Si falta la respuesta comprueba la pantalla antes de repetir una acción.

El monitor usa el canal 2 de PSPLink en ambos sentidos, sin tocar la shell. La solicitud local pad.req caduca al segundo. El lector de la PSP recibe PAD1 seguido de identificador, máscara y duración (4 dígitos hexadecimales cada uno) y LF. CHPAD devuelve identificador, estado, máscara solicitada, milisegundos en decimal y botones combinados en hexadecimal. OK confirma la lectura en el bucle de entrada, no el efecto en un menú. La pausa y la carga pueden dejar caducar una orden. No se controla HOME, el sistema ni el stick.

## Bancos opcionales por bloques de los Run & Gun

Con Python y el paquete lz4, desde la raíz del proyecto, ejecuta
`python tools/psp_tree_chunks.py D:/CupheadProyecto/ConsolaPSP/host` antes de abrir Live.
Para el bosque usa `python tools/psp_tree_chunks.py D:/CupheadProyecto/ConsolaPSP/host forest`.
Las entradas son `builds/psp/assets/tree.lz4` y `builds/psp/assets/forest.lz4`.
Usa la misma versión de recursos que la consola.
La herramienta verifica cada bloque de 16 KiB al comprimir y publica el banco en el PC.
Para volver al banco de la tarjeta, retira `tree_chunks.lz4` o `forest_chunks.lz4` del directorio host con Live cerrado.

En el registro, `TREE_BANK chunks=1` confirma que se cargó el banco por USB en memoria volátil.
En `TREE_CACHE`, `slices` cuenta bloques anticipados antes del último de cada página.
`demand` cuenta páginas parciales que el dibujo tuvo que terminar en el cuadro actual.
Una página que se pide sin anticipación se decodifica de una vez. No se cuenta en demand.
Para comparar, vuelve al mapa entre intentos y usa la misma grabación, frecuencia y modo de pantalla.

## Práctica desde el título

Pulsa SELECT en el título o el menú principal. Hay seis combates, Forest Follies y Treetop Trouble.
Con X abre la configuración del nivel. Arriba y abajo recorren las filas, izquierda y derecha cambian
valores y X sobre Jugar inicia. Triángulo restablece el equipo y círculo vuelve. L + R + START abre
los ajustes de PSP. SELECT durante el combate regresa a la lista. La práctica no otorga progreso.

En Live prepara una toma con el panel antes de pulsar Jugar. Una repetición usa su propio equipo,
aunque el menú muestre tus ajustes manuales. Se comprueba la firma CLR1 del mapa o del antiguo
selector. Las tomas de avión conservan armas del avión y las de Run & Gun recuperan las monedas.

Para repetir una lista desde el PC, abre el selector y deja el cursor sobre The Root Pack.
Desde la raíz del repositorio, usando las rutas de tu PC, ejecuta por ejemplo

~~~powershell
python tools/psp_practice.py D:/CupheadProyecto/ConsolaPSP toma1.bin toma2.bin
~~~

Usa archivos archivados en registros/tomas. Si el cursor empieza en otra fila, añade --cursor N
(0 verduras, 1 Goopy, 2 ranas, 3 flor, 4 avión, 5 Diablo, 6 bosque, 7 árbol). Deja los controles
libres. El script valida cada toma, carga una copia en host/live_take.bin y restaura el archivo
previo al terminar. MATCH compara la trayectoria de posición y vida del jugador. DIVERGED indica
diferencias e INTERRUPTED una salida anticipada. No se comparan píxeles ni estados completos del jefe.

## Repetir una partida a 60 ticks por segundo

Desde la raíz del proyecto, con CupheadLive conectado y en el mapa o selector, ejecuta `python tools/psp_pad.py D:/CupheadProyecto/ConsolaPSP record`. Espera CHT,ARM_RECORD antes de iniciar el nivel. Al morir, ganar, salir del nivel o alcanzar 10800 ticks, el monitor guarda una copia en registros/tomas y publica la más reciente en host/live_take.bin. Espera «Toma guardada» antes de reproducirla.

Ejecuta el mismo comando con `play` antes de reintentar o entrar de nuevo. Conserva el mismo personaje, dificultad, equipo y monedas recogidas del nivel. La orden solo afecta al siguiente intento. `stop` desarma la orden o termina la toma actual. Si se interrumpe la reproducción, el control vuelve al jugador. Una reproducción puede ganar el nivel y guardar progreso como una partida normal.

Cada tick usa dos bytes con movimiento, acciones y cambio de arma. Se graban las entradas lógicas después del mapeo. Pausas, acciones de menú y efectos audiovisuales no se reproducen. CHPAD confirma el comando, CHT informa del estado de la toma. MATCH compara un resumen acumulado de las coordenadas y vida del jugador durante todos los ticks. No verifica los demás estados del juego. DIVERGED indica diferencias e INTERRUPTED un final anticipado. Los comandos de toma usan PAD1 con máscara cero y códigos 2, 3 y 4.

## Captura bajo demanda

Con el monitor activo ejecuta `python tools/psp_pad.py D:/CupheadProyecto/ConsolaPSP shot`. Requiere Pillow en el PC. CHPAD confirma la recepción de la orden (máscara cero, código 5). Espera «Captura» antes de solicitar otra. CHSHOT informa del resultado y del tiempo en microsegundos. La imagen se toma tras terminar el GE y antes del intercambio, con el panel si está visible. Solo se capturan cuadros presentados por gu_present dentro de CupheadLive.

Los PNG de 480×272 y su índice CSV quedan en registros/capturas. En la PSP se reutiliza la memoria de la lista GU, sin escritura en la tarjeta. La transferencia al PC es síncrona y puede provocar una pausa. Separa las sesiones de capturas de las pruebas de rendimiento. Los cuadros afectados siguen dentro de las métricas CH2.

## Capturas por tick y comparación

Con una toma válida en host/live_take.bin, ejecuta desde la raíz del proyecto antes de entrar o reintentar:

```powershell
$pc = 'D:/CupheadProyecto/ConsolaPSP'
python tools/psp_pad.py $pc shots 120,240,290,400,562,575,700,830,905,1150,1450,1605
```

El código 6 activa una sola reproducción con 1 a 32 ticks ascendentes, sin duplicados. El tick 1 es el estado posterior al primer paso del motor, incluida la introducción. El plan se valida contra la suma de comprobación de la toma. Si toca una captura se presenta el cuadro antes de procesar pasos pendientes. CHTICK incluye intento, tick y suma. Espera MATCH y comprueba que llegaron todos los PNG en registros/capturas/ticks antes de repetir la orden. Usa los mismos ajustes de imagen y oculta las métricas en pantalla para comparar.

Con Pillow y NumPy instalados, sustituye A y B por los directorios de los intentos:

```powershell
python tools/psp_pixels.py A B salida --ticks 120,240,290,400,562,575,700,830,905,1150,1450,1605
```

Lee comparison.csv. Cuenta cambios RGB exactos, porcentaje, error absoluto medio por canal, máximo, píxeles con diferencia mayor que 8 en algún canal y rectángulo inclusivo de cambios. Los PNG diff muestran diferencias absolutas amplificadas cuatro veces. El código de salida 2 indica imágenes ausentes. Comparar dos ejecuciones mide repetibilidad, no fidelidad a una referencia externa.

## Reproducir la traza de Steam de las verduras

Desde la raíz, con CupheadLive en el mapa y el monitor conectado a PSPLink:

~~~powershell
$pc = 'D:/CupheadProyecto/ConsolaPSP'
$trace = 'core/src/tests/traces/trace_veggies_20261212_225815.csv'
python tools/steam_to_live.py $trace "$pc/host"
python tools/psp_pad.py $pc steam
~~~

Entra en Normal y suelta los botones. Espera CHT,STEAM_PLAY y después STEAM_DONE o STEAM_EARLY en el registro de esta sesión. Solo entonces compara el último intento, pues repetir una misma toma reutiliza el nombre y la cabecera.

~~~powershell
python tools/steam_to_live.py $trace "$pc/host" --compare "$pc/host/steam_actual.bin"
~~~

El comando 7 lee steam_take.bin una vez. El perfil 0x53540001 exige verduras, Normal, Spread, Lobber, humo, 3 HP y medidor vacío. No se equipa súper. Se omite el registro de victoria de campaña durante ese intento. El archivo live_take.bin y el comando play siguen independientes.

Se requieren el CSV de controles a 60 Hz y su compañero _shots.csv para los cambios W. Máximo 3072 ticks sin pausas. El frame 0 corresponde al primer paso tras READY. El conversor conserva el marcador de semilla del mod, sin restaurar el estado de Unity ni imponer posiciones o daños. No interpretar STEAM_DONE como coincidencia.

El volcado contiene la misma cabecera CLR1 y por tick x, y, HP y vida de la verdura activa en formato little endian <ffif. Para comparar con la vida total de Steam se suman las fases pendientes de Normal (400 y 475). Tolerancia 0.05, índices desde cero. Una derrota anticipada limita la comparación a los ticks consumidos.

Prueba en PC desde Developer Command Prompt con MSVC:

~~~bat
cargo build --release --manifest-path core/Cargo.toml
cl /std:c++17 /EHsc tools\test_steam_live.cpp core\target\release\cuphead_core.lib ws2_32.lib userenv.lib ntdll.lib bcrypt.lib synchronization.lib advapi32.lib /Fo"%TEMP%\steam_live.obj" /Fe"%TEMP%\steam_live.exe"
"%TEMP%\steam_live.exe" D:\CupheadProyecto\ConsolaPSP\host\steam_take.bin "%TEMP%\steam_pc.bin"
~~~

Usa --compare con la ruta de steam_pc.bin para revisar el resultado de PC.

### Reloj asistido de Steam para la toma 225815

Para reproducir la prueba de fidelidad con la configuración de arriba:

~~~powershell
python tools/steam_to_live.py $trace "$pc/host" --events --seed 1544721
python tools/psp_pad.py $pc steam
# Después de STEAM_EVENTS y STEAM_EARLY o STEAM_DONE en la sesión actual
python tools/steam_to_live.py $trace "$pc/host" --events --seed 1544721 --compare "$pc/host/steam_actual.bin"
~~~

El perfil 0x53540002 conserva los 12 bits originales. El bit 12 difiere el evento de disparo EX un paso según _ev.csv y el 13 marca la creación de cada uno de los 15 anillos según _shots.csv. El jefe apunta a la posición del jugador antes del paso. La semilla de Rust 1544721 se eligió por el patrón de lágrimas y las cinco posiciones iniciales de zanahorias (-500, 500, -300, 600, -400). Es aproximada y no equivale al estado interno de Unity. Este modo sirve para aislar diferencias. No mide la fidelidad autónoma del reloj de los ataques.

En PSP la toma termina al ganar o perder. STEAM_EARLY también aparece al ganar antes del final del CSV. Comprueba la última muestra. En PC el verificador sigue avanzando durante la animación de victoria hasta consumir la toma y comunica el primer tick de KO (base 1). Las filas de comparación usan base 0.

Para repetir el control solo con entradas, vuelve a convertir sin --events ni --seed. Usa el mismo perfil al comparar. La vida calculada a partir de las fases descarta el daño que supera la vida restante de cada verdura, mientras el contador agregado de Unity puede incluirlo.
