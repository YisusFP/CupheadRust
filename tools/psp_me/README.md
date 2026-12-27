# PageBench para PSP-1000

> [!NOTE]
> **Experimento histórico (18 de diciembre de 2026):** `PageBench` y las tablas de abajo documentan la evaluación aislada del Media Engine (`MIST`). Aunque aceleró la prueba sintética, no mejoró los FPS reales en partida (ver [../../PSP_RENDIMIENTO.md](../../PSP_RENDIMIENTO.md#5-media-engine--una-prueba-rápida-puede-dar-un-juego-igual-de-lento)), por lo que `LIVE_ME=1` quedó como opción experimental solo en `CupheadLive` mientras las ediciones `Casual` y `Dev` adoptaron bancos por franjas `.bnd` en CPU.

Prueba independiente de LZ4. Usa PSPLink y host0 en el PC. No instala el juego.
Ejecutar desde la raiz del repositorio. Los comandos asumen D:/CupheadProyecto
con ConsolaPSP, LabME y Unificado como carpetas hermanas. Se requiere Python
con lz4, WSL Ubuntu, PSPSDK y liblz4 para PSP.

## Preparar

En WSL con PSPDEV en el entorno y desde la raiz del proyecto:

```sh
src="$PWD/tools/psp_me"
lab=/mnt/d/CupheadProyecto/LabME
mkdir -p "$lab"/{include,build,host}
cd "$lab"
git clone https://github.com/mcidclan/psp-media-engine-custom-core.git core
git -C core checkout 0668e9770146d66f914c38647758ed8d32f70838
git clone https://github.com/mcidclan/psp-media-engine-mist.git mist
git -C mist checkout 5c5743fcfbd237e43b40e783d314a1f8edbe1b60
ln -s ../core include/me-core-mapper
cd build
make -f "$src/Makefile" SRC="$src" ME=0 BenchCPU.prx
make -f "$src/Makefile" SRC="$src" ME=1 BenchME.prx
make -f "$src/Makefile" SRC="$src" ME=AV BenchAV.prx
make -f "$src/Makefile" SRC="$src" ME=Wake BenchWake.prx
```

Las bibliotecas de mcidclan son MIT. Conservar los avisos de core/LICENSE.md y
mist/LICENSE.md con cualquier copia de BenchME. No distribuir el banco de recursos.
Si solo se prueba CPU, omitir los clones, enlace y segundo make.

## Uso en Windows

Cierra CupheadLive y su monitor. Conecta el cable sin activar almacenamiento USB.
Con el banco de [Live](../psp_live.md) ya preparado:

```powershell
python tools/psp_me/run.py prepare
python -u tools/psp_me/run.py CPU
```

Abre PSPLink desde el menu. No desconectar ni suspender. Verifica BENCH OK y
los cinco perfiles antes de continuar. Para la segunda prueba ejecuta
`python -u tools/psp_me/run.py ME` y vuelve a abrir PSPLink. Esta variante
experimental usa MIST con kuBridge en firmware modificado. Puede bloquear
la consola. Usar solo en hardware de desarrollo. Ante un fallo detener las
pruebas, guardar el registro y reiniciar la PSP antes de volver al juego.

## Como leer la salida

- CPU mide las 78 paginas (1234 bloques) y la escritura de cache, sin lectura USB
  ni verificacion. Los valores de referencia FNV-1a detectan errores accidentales.
- DUAL compara dos paginas en serie frente a las mismas dos en paralelo.
  El ME hace una y Allegrex la otra. Se valida la salida del ME byte a byte.
  Dividir serial_us por parallel_us. Un valor mayor que 1 favorece al ME.
  wait_us incluye el retorno de la biblioteca y la espera del resultado.
- El reloj mostrado es el de Allegrex y el bus, no una medicion directa del ME.
  No extrapolar a FPS. La prueba no incluye audio, GE, memoria volatil ni reposo.
  La espera de MIST tiene un limite interno, pero no garantiza recuperacion si
  se bloquea el kernel. El programa exige comprobar la secuencia al volver.

## PSP-1000 con ARK-4 y PSPLink, 18 de diciembre de 2026

Una pasada por perfil. Tiempos acumulados de 78 pares en microsegundos.
La verificacion y la lectura del banco quedan fuera del cronometro.

| Perfil | CPU/bus leidos | Serie | Paralelo | Espera SC | Peor par paralelo |
|---|---|---:|---:|---:|---:|
| 333 | 333/166 | 977134 | 596355 | 82917 | 12520 |
| 222 | 222/111 | 1476741 | 890201 | 110271 | 18197 |
| 133 | 132/95 | 2198309 | 1224938 | 75657 | 27128 |
| 66 | 65/95 | 3841676 | 2026666 | 47844 | 47296 |
| 50 | 49/95 | 4888685 | 2567664 | 56568 | 60299 |

Ambos PRX terminaron con BENCH OK. El orden fijo (serie y luego paralelo)
puede favorecer el segundo recorrido por cache. El peor par incluye el
trabajo de Allegrex. No mide la latencia individual del ME.

## Pruebas de convivencia

Usa la misma carpeta host preparada arriba. Ejecuta un modo a la vez desde la
raiz del proyecto y abre PSPLink en la PSP cuando el monitor este esperando.

- `python -u tools/psp_me/run.py AV` prueba un descarte controlado, cinco
  frecuencias y 78 paginas por frecuencia. No suspender durante este modo.
  Se descarta un trabajo terminado sin publicarlo, se reutiliza la ranura
  y se verifica la siguiente pagina. No se fuerza un cuelgue del ME.
- El GE dibuja cuatro pasadas T8 con paleta de prueba sobre una region fuera
  de pantalla. Se cotejan los canales RGB de 256 x 128 pixeles tras sincronizar.
  El byte alto es stencil. VRAM ... got=00000000 LUT=ff000000 significa que
  ambos son negro. Una diferencia RGB detiene el ensayo con PIXEL FAIL.
  La CPU decodifica
  en paralelo los mismos datos para verificar la salida completa del ME.
  Los tiempos en microsegundos incluyen envio, dibujo, referencia CPU y espera,
  pero excluyen la comparacion y el hash. No son FPS del juego.
- El tono bajo de 172 Hz usa sceAudioSRC a 22050 Hz. Una entrega de 1024
  muestras dura unos 46 ms. gaps cuenta intervalos entre retornos mayores
  de 70 ms, no es un contador directo de underruns ni mide el sonido analogico.
- `python -u tools/psp_me/run.py Wake` prueba ocho paginas a 333 MHz antes de
  dormir. Esperar READY SLEEP y pulsar POWER brevemente. Tras 10 s, despertar.
  Circulo cancela antes de dormir. Sin tareas pendientes, el banco queda en
  RAM normal. La PSP comprueba el ME, descarte, audio y dibujo tras despertar.
  Leer el resultado en la pantalla de la consola y pulsar X para salir.
  Desde READY SLEEP se desactiva la salida al PC. Wake-175911.log muestra
  Resetting psplink sin indicar el momento exacto. El usuario confirmó
  BENCH OK en pantalla tras despertar la PSP-1000 y pulsó X para salir.
  El modo no valida suspender con una tarea a medias ni memoria volatil.

PSP-1000, 2026-12-18, AV-175754.log, BENCH OK

MHz solicitados / leidos | pico us | trabajos >16666 us de 78
333 / 333                | 12309   | 0
222 / 222                | 18799   | 4
133 / 132                | 27656   | 33
 66 /  65                | 47941   | 68
 50 /  49                | 60670   | 75

390 paginas verificadas, 395 dibujos RGB, 711 retornos de audio, sin gaps
ni errores de envio. El primer cierre SRC devolvio 80268002 en cada perfil.
Reintentar una sola vez tras 150 ms funciono en los cinco. Esta pausa ocurre
al terminar el ensayo, fuera de la medicion. Para medir ahorro en juego
habria que quitar la referencia CPU duplicada y medir contra CPU sola.
