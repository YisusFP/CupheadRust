# Cuphead en PSP-1000 · Qué optimizamos y cómo lo medimos

**YisusFP · Port no oficial en desarrollo · Cuaderno técnico, diciembre de 2026**

> [!IMPORTANT]
> **Para trabajar hoy, lee [docs/GUIA_OPTIMIZACION_PSP.md](docs/GUIA_OPTIMIZACION_PSP.md).**
>
> **Documento histórico / desactualizado frente al build actual:** Las mediciones en consola de este cuaderno (y de `PSP_MEDICIONES.csv`, `PSP_60HZ.csv`, `PSP_AUDITORIA.csv` y `PSP_DEVGE.csv`) se tomaron entre el **16 y el 20 de diciembre de 2026** — más dos simulaciones del **23 de diciembre** en las secciones 10 y 11 — durante las pruebas para diseñar las mejoras que hoy ya están integradas. **No reflejan el rendimiento actual del juego**, ya que después se añadieron a `CUPHEAD_PSP_OPT` los bancos por franjas `.bnd`, el recorte de oclusión (`occlusion.h` + `cover.bin`), el triple búfer (`frame_pacer.h`), `devil_hd.bnd` (`315` hojas HD con `dragon_v1`/`trans_v1`), precarga asíncrona de audio, Beppi en PSP y la limpieza de `gu.idx` (`685/1024`). Queda pendiente repetir la batería en la PSP-1000 con el ejecutable actual; consulta [PROJECT_STATE.md](PROJECT_STATE.md) y [BITACORA_IA.md](BITACORA_IA.md).

Queríamos saber cuánto trabajo podía hacer una PSP-1000 en cada cuadro. Terminamos encontrando dos problemas muy distintos. En el bosque, el juego podía pasar medio recorrido por debajo de 60 FPS aunque las texturas ya estuvieran en memoria. En las ranas, un solo cuadro tardó 281 ms, con unos 267 ms dedicados a preparar y copiar texturas. Una misma solución difícilmente iba a arreglar ambos casos.

**Alcance.** Todas las pruebas de hardware de esta guía proceden de una sola PSP-1000 física y de un solo proyecto. En este juego 2D, gran parte del trabajo gráfico consiste en mostrar animaciones dibujadas cuadro a cuadro, cambiar de atlas y componer capas transparentes. La simulación también tiene costes importantes, sobre todo con muchos enemigos y proyectiles. Un motor 3D, un juego con geometría dinámica o uno que genere sus gráficos en tiempo real puede tener otros límites. No hemos medido la transferencia de estas mejoras a otros juegos, consolas ni modelos de PSP.

La parte más fácil de reutilizar es el método. Graba una ruta, mide qué bloquea el cuadro, cambia una cosa cuando puedas y repite la ruta. Conserva también el resultado cuando sale peor.

## 1. Cómo leer las pruebas

El núcleo en Rust avanza a 60 pasos por segundo. La capa de PSP en C++ usa la GU para dibujar. CupheadLive es la compilación de diagnóstico que ejecutamos desde el PC por PSPLink. Algunas opciones solo existen ahí. El juego normal instalado puede rendir distinto por las rutas de carga, la telemetría y la configuración.

- **FPS de renderizado** = cuadros producidos divididos por segundos medidos. En modo libre el motor puede dibujar varias veces entre pasos de lógica. 185 FPS en el registro no significan 185 imágenes distintas por segundo en la pantalla.
- **60 estables** exige entregar un cuadro aproximadamente cada 16,67 ms. Una media superior a 60 puede ocultar una pausa visible. Contamos aparte los cuadros de más de 50 ms, unas tres veces ese presupuesto.
- **Tiempo bajo 60** suma intervalos de muestreo de aproximadamente medio segundo cuya media quedó por debajo de 60. No mide la duración exacta de cada caída. Incluso cero segundos en esa columna puede coexistir con cuadros largos.
- **Repetición** significa guardar entradas, semilla y pasos de lógica. La firma final MATCH compara la trayectoria registrada. Por sí sola no demuestra igualdad de píxeles, sonido ni tiempos. Las partidas de esta guía se grabaron en Live. Excluimos la prueba asistida de Steam.
- **Frecuencia** identifica el perfil solicitado. Incluimos la lectura de CPU donde está disponible. El reloj del bus puede diferir del solicitado. Bajar la frecuencia sirve para exponer costes. No medimos vatios, autonomía ni temperaturas comparables.

Los resultados son observaciones de desarrollo. Las pruebas históricas tienen recorridos de distinta duración. Las tandas con repetición reducen esa variación, pero en general hay una pasada por condición. Un cambio pequeño puede ser ruido. Cuando varios ajustes llegaron juntos, el efecto pertenece al conjunto.

## 2. Primero decidimos qué conservar en memoria

Una página indexada T8 de 512 × 512 ocupa 256 KiB de índices más 1 KiB de paleta. Con dos búferes RGB565 de 512 × 272 se consumen 544 KiB de los 2 MiB de VRAM. Cinco páginas T8 grandes suman otros 1.280 KiB sin contar paletas. Por eso el tamaño comprimido en disco dice poco sobre cuántos cuadros de animación pueden estar listos para dibujar.

En la primera prueba con LZ4 reservamos 15 páginas de RAM normal para los datos comprimidos. El bosque pasó de 410 a 9.423 fallos de caché. Había menos sitio para las texturas ya preparadas. Acabábamos reconstruyendo páginas que acabábamos de descartar.

| Recorrido histórico | Duración | FPS medios | Peor cuadro | Cuadros >50 ms por minuto |
|---|---:|---:|---:|---:|
| Bosque inicial | 126,17 s | 179,64 | 286,7 ms | 166,9 |
| Bosque con LZ4 en RAM normal | 109,98 s | 99,25 | 243,8 ms | 285,9 |
| Bosque con LZ4 en RAM volátil | 86,43 s | 198,80 | 25,1 ms | 0 |
| Árbol inicial | 138,27 s | 181,77 | 334,1 ms | 30,4 |
| Árbol con LZ4 en RAM normal | 103,05 s | 145,33 | 166,0 ms | 85,0 |
| Árbol con LZ4 en RAM volátil | 56,83 s | 200,84 | 21,4 ms | 0 |

**Qué hicimos.** Pedimos al sistema hasta 4 MiB de memoria volátil con TryLock y alojamos allí datos comprimidos que se pueden volver a leer. Conservamos las páginas listas en la caché ordinaria. El mapa usa memoria normal. En estas muestras el peor cuadro bajó mucho, aunque las duraciones y rutas impiden asignar todo el cambio a la memoria volátil. Fuente histórica en [Optimizaciones y evidencia](OPTIMIZATIONS.md).

**Qué puede fallar.** El primer ensayo de suspensión acabó en un apagado al despertar. En la revisión posterior se abandona el intento y se regresa al mapa o al selector al reanudar. Es un coste visible para el jugador. En otro motor conviene prever el rechazo de la reserva, invalidar los datos al suspender y comprobar que el almacenamiento vuelve a estar disponible. Nunca guardar ahí el único ejemplar de una partida.

**Regla de caché.** La CPU puede preparar un cuadro mientras el procesador gráfico todavía consume el anterior. Una página pendiente de dibujo no se puede reutilizar libremente. La precarga se aplaza y la ruta obligatoria espera la sincronización cuando corresponde. Las páginas parcialmente descomprimidas también necesitan protección. Estas medidas buscan evitar corrupción visual y bloqueos. No tenemos una cifra aislada de FPS para ellas.

## 3. Bosque y árbol, dos límites distintos

### Bosque · costes por paso y por cuadro

| Cambio acumulado | FPS a 66 MHz | FPS a 50 MHz | Cuadros >50 ms a 66 / 50 |
|---|---:|---:|---:|
| Referencia de colisiones | 44,40 | 23,40 | 122 / 408 |
| Zonas de salto y filtro horizontal | 51,19 | 29,85 | 49 / 223 |
| Páginas independientes y ejes reutilizados | 73,03 | 55,32 | 5 / 12 |
| Banco ponderado y terreno separado | 73,49 | 56,26 | 1 / 7 |
| Descarte por cámara y sombra ligera | 78,84 | 62,16 | 1 / 7 |
| Segunda tanda del render, con ajustes del árbol | 79,66 | 62,74 | 1 / 6 |

Las tres primeras filas corresponden a pruebas tras cargar jefes. Las tres últimas parten de un arranque limpio. La tabla muestra la evolución de las revisiones. Comparar la primera con la última mezcla varios cambios.

1. **Reducir candidatos antes de la prueba exacta.** Agrupamos 21 zonas de salto en tramos de 256 unidades y filtramos por X antes de interpolar colisiones. El tiempo de lógica acumulado pasó de 33,64 a 30,30 s a 66 MHz y de 43,47 a 39,30 s a 50 MHz. El orden de los candidatos importa cuando dos colisiones empatan.
2. **Recuperar huecos de RAM.** Una reserva contigua perdía cinco páginas después de cargar seis jefes. Al asignar páginas alineadas por separado pasamos de 9 a 14 adicionales. También reutilizamos ejes de colisión del terreno, disparos y pendientes. Juntas, las medidas redujeron la lógica de 39,30 a 23,85 s a 50 MHz. No podemos atribuir ese ahorro exclusivamente a la caché.
3. **Evitar copias por paso.** Separar el terreno del estado de enemigos permitió modificar estos últimos sin copiarlos dos veces. También estrechamos el intervalo horizontal de cajas sin giro. Con el nuevo banco, el tiempo de lógica a 50 MHz pasó de 23,81 a 23,11 s entre sesiones.
4. **Evitar trabajo por cuadro.** Calculamos una vez los intervalos de cámara en que cada decorado fijo puede aparecer. Conservamos el cálculo exacto para los candidatos, plataformas móviles y paralaje casi solidario con la cámara. La sombra aérea dejó de copiar todo el estado. En PC se descartaron 14.801.936 de 17.368.033 combinaciones de posición sin exclusiones falsas en el barrido. Ese 85 % describe el filtro y no equivale a un 85 % más de FPS. En PSP, 56,26 a 62,16 FPS a 50 MHz supone un 10,5 % más de media.
5. **Saber parar.** Reutilizar otra vista de plataformas, buscar claves de animación en sentido inverso y omitir trigonometría para giros nulos dio 62,50 FPS frente a 62,74. Retiramos el conjunto. Durante 33,74 de los 35,03 s en ventanas lentas no hubo fallos de caché. La siguiente investigación debe separar preparación de dibujo, esperas del procesador gráfico y simulación.

### Árbol · el problema de necesitar varias páginas en el mismo cuadro

En la subida se combinan enemigos animados, poses del jugador, disparos y decorado que entra por arriba. Cada página puede llegar a tiempo por separado y aun así hacer que falte la siguiente. Aquí se ve el efecto de varias iteraciones sobre la grabación de 4.828 pasos.

| Prueba a 66 MHz | FPS antes → después | Cuadros >50 ms | Qué aprendimos |
|---|---:|---:|---|
| Límites por clip, descarte fuera de cámara, sombra ligera y precarga de ocho páginas | 58,17 → 77,03 | 44 → 33 | La mediana de dibujo del mundo en cuadros lentos pasó de 12,35 a 9,83 ms. |
| DLZ2 por bloques y reajuste de precarga | 77,03 → 78,44 y 78,63 | 33 → 34 en ambas | Bajaron los cuadros >30 ms de 204 a 185 y 192. Los tirones mayores persistieron. |
| Colisiones sin giro, vistas compartidas y caché de rotaciones | 78,63 → 88,91 | 34 → 24 | Conservar el resultado exacto de giros repetidos permitió evitar cálculos sin aproximar ángulos. |
| Protección temporal de poses en la subida, sesión 12:37 frente a 12:29 | 97,29 → 97,82 | 9 → 5 | El peor cuadro pasó de 107,32 a 75,77 ms. A 50 MHz bajó de 129,32 a 116,17 ms, pero los largos subieron de 46 a 48. |

Las filas son comparaciones locales. Hubo otras revisiones entre ellas. Un cambio de perfil, de ruta o de bancos invalida una suma directa de las ganancias.

**Qué hicimos con los disparos.** Con Spread, varios proyectiles pueden consultar los mismos sólidos durante un paso. Indexamos candidatos por ejes, reutilizamos rotaciones, filtramos por posición antes de interpolar y registramos el coste por arma. También se usaron máscaras de caducidad en lugar de copiar 64 disparos. El orden de contacto y los empates se conservaron. Una excepción de la FPU al comparar distancias motivó una corrección específica para magnitudes no negativas. No extrapolamos ese truco a valores arbitrarios. No hay una medición aislada de cada cambio.

## 4. Comprimir para que el juego espere menos

**DLZ1** almacena una página comprimida completa. **DLZ2** es el contenedor del proyecto para dividirla en bloques de 16 KiB con historial de los bloques anteriores. Con margen en el cuadro, se prepara una parte. Si el dibujo necesita la página antes de terminar, completa lo pendiente. Conservar el historial evita perder compresión, pero impone orden dentro de cada página. Los bloques no se pueden repartir libremente entre procesadores.

La herramienta de PC también puede sustituir coincidencias cortas de LZ4 por bytes literales. El archivo crece y el decodificador ejecuta menos operaciones de búsqueda y copia. Elegimos los cambios por bytes adicionales por coincidencia eliminada. Ambos contenedores deben caber en 4 MiB por separado, con 8 KiB de reserva en el experimento. Validamos la reconstrucción de las 156 páginas, incluidos nombres, cabeceras, paletas e índices.

| Banco | Bytes iniciales | Bytes tras ajuste uniforme | Coincidencias antes → después |
|---|---:|---:|---:|
| Bosque | 4.004.321 | 4.186.111 | 793.825 → 629.239 |
| Árbol | 3.893.800 | 4.186.111 | 745.981 → 534.158 |

| Ajuste uniforme en la misma sesión | FPS antes → después | Cuadros >50 ms | Peor cuadro antes → después |
|---|---:|---:|---:|
| Bosque 66 | 73,28 → 73,20 | 6 → 3 | 56,97 → 54,14 ms |
| Bosque 50 | 55,18 → 55,69 | 11 → 10 | 103,86 → 84,28 ms |
| Árbol 66 | 95,46 → 97,54 | 28 → 14 | 91,82 → 70,61 ms |
| Árbol 50 | 77,21 → 76,36 | 90 → 59 | 127,86 → 106,02 ms |

**Ponderación por traza.** Otra variante da hasta cuatro veces más prioridad a la primera textura citada en cuadros lentos con al menos 3 ms de preparación y copia. Esa primera página no explica por sí sola el tiempo total. Con los cambios de terreno y un arranque limpio, el árbol registró 9 y 49 cuadros largos a 66 y 50 MHz, pero picos de 104 y 116 ms. Por eso esta versión del banco sigue siendo opcional.

**Precarga por eventos.** El motor puede anticipar recursos por posición, altura y fase. Solo interesa hacerlo si hay tiempo para terminar la preparación y espacio para mantener el resultado hasta su uso. En una prueba con Media Engine, anticipar las hojas de dos tramos de subida redujo sus picos de 99,68 y 92,17 ms a 45,02 y 57,57 ms a 66 MHz. A 50 MHz pasaron de 88,24 y 115,11 a 66,15 y 113,15 ms. La segunda zona apenas mejoró.

**Un descarte concreto.** En la sesión 13:04, el registro de reemplazos mostró que la pose 3 de Mugman desplazó la página 2 de enemigos cerca de X 10.450 en ambas frecuencias. Al volver a necesitar la página 2 salió la 16 a 66 MHz y la 4 a 50 MHz. Dar más prioridad a la 2 al cargarla redujo el pico a 50 MHz de 116,17 a 104,67 ms, pero subió el recuento de cuadros largos de 48 a 52 y a 66 MHz de 5 a 8. Retiramos el cambio. En otro proyecto conviene medir cuándo se expulsa cada recurso y cuántos cuadros faltan para necesitarlo de nuevo.

## 5. Media Engine · una prueba rápida puede dar un juego igual de lento

Probamos el segundo procesador con MIST y dos búferes de trabajo. La CPU principal conserva la responsabilidad de publicar las texturas listas para dibujar. Evitamos que el Media Engine escribiera directamente sobre páginas en uso por el procesador gráfico o en el banco volátil.

En laboratorio, las 390 páginas producidas por el Media Engine coincidieron byte por byte con la referencia. En la prueba por pares, el tiempo se redujo un 38,97 %, 39,72 %, 44,28 %, 47,25 % y 47,48 % a 333, 222, 133, 66 y 50 MHz nominales. En otra prueba se completaron 390 páginas, 395 dibujos y 711 entregas de audio sin huecos registrados. También se validó una reanudación del laboratorio. Estas cifras describen ese trabajo controlado.

| Árbol, 41 espacios y misma repetición | Sin ME | Con ME | Cuadros >50 ms sin / con |
|---|---:|---:|---:|
| 66 MHz | 91,15 FPS | 90,43 FPS | 17 / 28 |
| 50 MHz | 72,92 FPS | 72,72 FPS | 62 / 63 |

El tiempo ahorrado fuera del hilo principal solo se aprovecha cuando el trabajo termina antes de que el dibujo espere por él. Hay además transferencias, sincronización y memoria temporal. La prueba completa no aisló el coste individual de cada factor. Dejamos el ME como opción experimental y lo desactivamos para la serie de frecuencias bajas.

## 6. Hasta dónde bajamos el reloj de la CPU

La pregunta de esta prueba era qué trabajo se vuelve visible cuando escasea el tiempo de CPU. Los tres jefes usaron el mismo ejecutable, la misma PSP-1000, renderizado libre, panel apagado, filtro bilineal, Media Engine apagado y las mismas grabaciones en los tres perfiles. La consola estaba conectada al PC por USB. No se grabó vídeo en paralelo.

| Jefe | Perfil / CPU leída (MHz) | FPS | Segundos bajo 60 | Cuadros >50 ms | Peor cuadro |
|---|---:|---:|---:|---:|---:|
| Verduras | 30 / 29 | 165,27 | 0,53 | 18 | 117,62 ms |
| Goopy | 30 / 29 | 121,38 | 0,51 | 35 | 102,59 ms |
| Ranas | 30 / 29 | 100,89 | 17,99 | 216 | 280,82 ms |
| Verduras | 25 / 24 | 155,27 | 1,06 | 18 | 148,10 ms |
| Goopy | 25 / 24 | 114,70 | 1,13 | 40 | 124,85 ms |
| Ranas | 25 / 24 | 84,00 | 29,33 | 226 | 276,79 ms |
| Verduras | 20 / 19 | 138,23 | 1,76 | 19 | 262,69 ms |
| Goopy | 20 / 19 | 97,78 | 5,39 | 41 | 165,06 ms |
| Ranas | 20 / 19 | 60,63 | 48,51 | 223 | 304,41 ms |

Los tiempos corresponden a las ventanas de combate, excluyendo cargas iniciales, tarjetas y resultados identificados como escenas separadas. Las distintas duraciones de las grabaciones hacen que los recuentos brutos de tirones se comparen mejor dentro de cada jefe que entre jefes. El [CSV de las nueve pruebas](PSP_MEDICIONES.csv) incluye duración y tasa por minuto.

**El caso de las ranas.** A 20 MHz las ranas promediaron 60,63 FPS, pero durante 48,51 de 88,66 s la media de las ventanas fue inferior a 60. El peor cuadro tardó 304,41 ms. La misma grabación duró más en tiempo real al bajar el reloj. La firma final coincidió pese a esa diferencia. A 30 MHz, en un cuadro de 280,57 ms, el registro detallado atribuyó 266,67 ms a preparación y copia de texturas y 4,81 ms a lógica. La primera textura registrada era frogs_atlas_16. El tiempo agregado puede incluir más páginas. Conclusión práctica para este jefe: empezar por el conjunto de páginas que se solicitan juntas y medir las expulsiones antes de tocar las colisiones.

Los nueve intentos coincidieron en firma y no registraron errores ni sobrescrituras en los cuadros lentos analizados. Son tres rutas concretas, sin una prueba sistemática de todas las fases y combinaciones de armas. La prueba a 20 MHz no implica una recomendación para jugar a ese reloj.

**Referencia anterior.** Con la misma entrada y otro ejecutable, a 40 MHz nominales (39 leídos), las verduras rindieron 185,20 FPS con diez cuadros largos y Goopy 133,94 con quince. En una revisión anterior de las verduras se midieron 205,29, 243,93 y 378,51 FPS con lecturas de 132, 222 y 333 MHz. Cambiaron el código y la instrumentación entre tandas. No constituyen una curva de escalado controlada.

Los perfiles experimentales viven en CupheadLive. Se solicita una frecuencia, se espera al menos 150 ms, se lee el resultado y se intenta volver a 333 MHz si la comprobación falla. La PSP usada en estas pruebas puede devolver 95 MHz de bus con una solicitud distinta. En el menú de 30 MHz, por ejemplo, leímos 29/95. El CSV registra CPU y no certifica la frecuencia del bus. Véanse [la política de reloj](platforms/psp/clock_policy.h) y [la interfaz del SDK](https://github.com/pspdev/pspsdk/blob/master/src/power/psppower.h). Estos ensayos son para desarrollo y pueden causar bloqueos.

### Del estrés a baja frecuencia a la estabilidad con límite de 60 FPS

En la PSP-1000 repetimos las mismas tres grabaciones con Mugman en práctica, con el Media Engine y el panel apagados. Cada celda compara la referencia con el ajuste de caché de CupheadLive. Contamos cuadros de al menos 25 ms para detectar saltos entre los intervalos habituales de 16,7 y 33,4 ms. Este criterio deja fuera variaciones pequeñas. Un fallo de caché significa que hubo que preparar una textura ausente y puede resolverse dentro del presupuesto del cuadro.

| Jefe | MHz | Fallos de caché | Cuadros ≥25 ms | Máximo en ms | FPS medios |
|---|---:|---:|---:|---:|---:|
| Verduras | 333 | 12 → 9 | 0 → 0 | 17,18 → 17,41 | 59,940 → 59,940 |
| Goopy | 333 | 19 → 15 | 0 → 0 | 17,61 → 17,54 | 59,940 → 59,940 |
| Ranas | 333 | 155 → 137 | 1 → 1 | 33,37 → 33,35 | 59,928 → 59,928 |
| Verduras | 222 | 12 → 9 | 1 → 1 | 33,36 → 33,38 | 59,898 → 59,897 |
| Goopy | 222 | 19 → 15 | 2 → 1 | 33,36 → 33,35 | 59,909 → 59,925 |
| Ranas | 222 | 159 → 142 | 18 → 18 | 33,39 → 33,68 | 59,715 → 59,715 |

En Goopy y las verduras ampliamos la caché de cuatro a ocho páginas cuando hay memoria disponible y adelantamos tres hojas de Mugman. En Goopy desapareció el cuadro largo asociado al efecto del jugador a 222 MHz. En las verduras persistió la pausa del inicio con 21,8 ms de copia de texturas y 0 ms de lectura en ese cuadro.

En las ranas reutilizamos dos espacios de 64 KiB de VRAM para la máquina y su destello, dimos prioridad a efectos recurrentes y protegimos la predicción de ambas ranas. A 222 MHz, los cuadros largos pasaron a coincidir con otras hojas de animación y armas. La reducción de recargas por sí sola resultó insuficiente. Conviene medir el coste de las copias que coinciden en un mismo cuadro antes de reservar más memoria.

Una pasada por combinación y versión, con las doce firmas correctas. La diferencia de un cuadro en Goopy requiere repetición para confirmar que sea consistente. Registros locales 20261219-130406-140154 (intentos 10–15) y 20261219-132913-917927 (1–6). Firmas de las partidas en orden 4ABAB081, 8772C108 y 077A8D90.

## 7. Calidad, estabilidad y otras pruebas

Para estas técnicas la evidencia disponible es de memoria, calidad, funcionamiento o tiempos de carga. No hay una comparación aislada de FPS para cada una.

| Técnica | Resultado observado y límites |
|---|---|
| GU nativa, páginas de textura, paletas y disposición swizzled | Permiten controlar conversiones, subidas y distribución en VRAM. El historial no incluye una repetición equivalente SDL2 frente a GU. |
| Grupos pequeños para monedas y HUD, espacio temporal compartido | Se reduce la ocupación de páginas grandes. El bosque puede reservar 32 KiB para el HUD. Un búfer de lectura solo puede reutilizarse cuando la lectura terminó. |
| Panel de diagnóstico T4 | Generar los índices de cuatro bits directamente ahorró 16 KiB al eliminar un atlas intermedio. Se comprobaron 8.192 píxeles y su paleta. Este cambio solo afecta al panel. |
| Fondos del árbol | Se redujeron 14 decorados enmascarados y nueve laterales. Se revisaron los bordes de cuatro recortes tras deshacer la disposición de memoria. Hay una concesión de detalle en estos fondos. Es distinta de la recompresión sin pérdidas. |
| Detalle del Diablo | Diez páginas opcionales ocuparon 2.631.840 bytes en tarjeta. En 88 poses el ancho medio de la cabeza pasó de 83,05 a 164 texeles. La simulación RGB en PC redujo el error de bomba izquierda, derecha y espiral un 28,6 %, 28,7 % y 28,9 %. No mide FPS ni garantiza la presencia de la página en cada cuadro. |
| Mugman, HUD, menús y filtros | Se revisaron pivotes, resolución selectiva y filtrado. Hubo pruebas de 609 poses de Mugman, con cambios en 561. El criterio de aceptación fue visual y geométrico. |
| Predicción en otros jefes | Hilda anticipa la Luna al 36 % antes del evento al 34 %. Cagney anticipa poses y divide el polen en franjas de 32 píxeles. En el Diablo se reordenaron recursos para aprovechar el prefijo disponible y se probaron páginas de mayor detalle. Faltan comparaciones aisladas por jefe. |
| Armas y efectos | Se prepararon páginas al entrar y reintentar, y se adelantaron otras antes del cierre del árbol. La prioridad temporal evita fijarlas para todo el nivel. |
| VFPU | Las copias y rotaciones se evaluaron como opciones separadas. No hay evidencia comparable suficiente para asignarles una ganancia general. Estas tandas usaron las rutas normales. |
| Audio | Se probaron la entrega en segundo plano, bancos de efectos, liberación al salir y convivencia con el ME. El ensayo de audio de laboratorio no reproduce toda la mezcla de una pelea. |
| Mapa y carga desde el PC | Un banco de 85 páginas por USB y ajustes conjuntos redujeron el retorno medio de cinco niveles al mapa de 4,80 a 2,05 s. En rutas distintas a 132 MHz los picos bajaron de 171 a 38 ms en el bosque y de 77 a 58 ms en el árbol. En Hilda persistió un pico de 92 ms. |
| Vigilancia de fugas | Tras cuatro salidas de Cagney se repitieron 440.552 bytes de heap usado, 13 WAV, cero páginas activas y cero KiB volátiles. Cuatro retornos al mapa dieron 2.365.080 bytes y 35 WAV. La muestra no demuestra ausencia de fugas en sesiones largas. |
| Diagnóstico USB | Separar carga, combate, reintento, pausa y resultados evita contabilizar una pantalla de carga como un tirón del combate. Se agruparon los registros lentos para reducir presión sobre el canal. Un registro sobrescrito invalida un recuento exacto. |

## 8. Cómo repetir el experimento en otro port

1. Escoge una ruta exigente y otra sencilla. Registra la semilla, entradas por paso, dificultad, equipamiento y firma final. Comprueba por separado la presentación con imágenes tomadas en el mismo paso. Evita capturar pantallas mientras mides tiempos.
2. Fija la revisión, los bancos, el perfil, el límite, la ruta de carga y el orden de niveles. Haz una serie desde arranque limpio y otra después de varias partidas. La fragmentación puede cambiar la caché disponible sin tocar el código.
3. Separa la carga del combate. Guarda duración, cuadros, peor tiempo, número de cuadros por encima del presupuesto, fallos, bytes leídos, tiempo de lógica, espera gráfica y audio. Los tiempos de subsistemas pueden solaparse o estar anidados. Sumarlos sin revisar sus límites produce conclusiones falsas.
4. Si hay tirones, identifica la primera solicitud, la página expulsada y la siguiente que se necesita. Si el coste sigue alto sin fallos, mide geometría, transparencias, colisiones y cambios de estado. Evita añadir más caché por intuición.
5. Cambia una variable. Alterna el orden A/B y B/A, repite varias veces y publica la dispersión. Valida la salida descomprimida y los eventos de juego. Prueba reintentos, suspensión y salida. Esta guía identifica los casos donde todavía falta repetir.
6. Registra también lo que empeoró y conserva una forma de volver atrás. Si mejoras el promedio pero empeora el peor cuadro, decide de antemano qué necesita el jugador.

### Cómo reconstruir el CSV

El [exportador](tools/psp_export_replays.py) lee una sesión completa con un MATCH por intento. Coloca el archivo .log y el resumen .csv con el mismo nombre en una carpeta y el detalle del mismo nombre en su subcarpeta detalle. Ejecuta `python tools/psp_export_replays.py carpeta/sesion.log salida.csv` con un destino nuevo. Las filas se asocian por orden de intento y se comprobaron contra las tres firmas esperadas. No reutilizar esta asociación si hubo reintentos incompletos.

Se suman los cuadros y microsegundos de CH2 en escenas 10 y 23. Para contar tirones se seleccionan registros slow del mismo intento cuyo punto medio cae en el intervalo medido. El pico se obtiene del máximo de CH2. Son dos fuentes con límites de muestreo distintos. La columna choice es la fila del selector y level corresponde al identificador interno. El reloj está en MHz y los tiempos en segundos salvo peak_ms.

### Pistas para auditar esta guía

- [Configuración y lanzador](tools/psp_live.md), [repeticiones](tools/psp_practice.py) y [lector de telemetría](tools/psp_live.py).
- [Caché de PSP](platforms/psp/gu_assets.cpp), [predicción por posición](platforms/psp/gu_world.cpp), [bancos por bloques](tools/psp_tree_chunks.py), [selección de secuencias](tools/psp_lz4_tune.py) y [pruebas](tools/test_psp_lz4_tune.py).
- [Dibujo del bosque](shared/render_forest.cpp), [candidatos de colisión](core/src/levels/forest/motor/candidates.rs) y [laboratorio del Media Engine](tools/psp_me/README.md).
- [Bitácora del equipo](BITACORA_IA.md) y [evidencia histórica](OPTIMIZATIONS.md). Las sesiones locales y grabaciones completas no se incluyen. Los identificadores permiten localizar los ensayos en la bitácora.

| Fecha | Sesiones y revisiones | Uso |
|---|---|---|
| 16 dic | Inicial, LZ4 normal y volátil | Recorridos manuales y simulación gráfica separada |
| 18 dic | 115036, 161737, 164142, 165223 y 170143 | Verduras, descarte, bloques y lógica del árbol |
| 18 dic | 174600, 174720, 175754, 194239 y 224523 | Laboratorio, ME activado y apagado, precarga |
| 19 dic | 002214, 015009, 113119 · 68ee2d8, a3e73d4, 00f69e6 | Bosque y bancos uniformes |
| 19 dic | 120959, 122942, 123707 · 0657eae, 40d3f38, a09dc55 | Bancos ponderados, render y caché |
| 19 dic | 125321 · ejecutable 235A99ABACA8A691 | Prueba de 40 MHz y cambios posteriormente descartados |
| 19 dic | 130406-140154 · ejecutable BA71B4B1D7A99BBF | Nueve pruebas de jefes a 30, 25 y 20 MHz |

**Conclusión.** En esta PSP, liberar espacio para texturas ya preparadas y evitar cálculos fuera de cámara resultó especialmente útil. El segundo procesador aceleró un ensayo aislado sin mejorar el juego en la misma proporción. Para otro port, empezaría por la misma pregunta que aquí resultó más útil. ¿Qué estaba esperando exactamente el juego durante el peor cuadro?

## 9. Auditoría de regresiones · 20 de diciembre

### El Diablo y la referencia histórica

El 17 de diciembre la última revisión era `97f9007`. La reproducción de entradas llegó el 18 en `4e1242a` y el selector de ocho niveles en `06f624d`. En los tres registros de Live del 17 no encontramos combate de nivel interno 1. El número 5 identifica al Diablo en el **selector** y a Hilda en la columna **nivel**. La pasada del 19 a 333 MHz que dio 239,1 FPS acabó en INTERRUPTED con otra semilla (1783085895). Comparar esos FPS con una victoria completa puede confundir un cambio en la duración de las fases con una regresión.

Para la victoria `730B555C` se conservaron la semilla 431617035, 8.878 ticks y la firma `9C822D3D`. Todas las filas siguientes dieron MATCH, en modo libre, sin capturas durante el combate. Se incluyen escenas 10 y 23. Los recuentos de la bitácora que solo incluyen la escena 10 difieren por ese motivo.

| Sesión del 20 e intento | CPU leída | FPS de render | Pico CH2 (ms) | CHS >33,33 ms | CHS >50 ms |
|---|---:|---:|---:|---:|---:|
| 165731-180478 #7 · primera referencia con esta victoria | 333 | 200,36 | 104,35 | 7 | 0 |
| 181403-764181 #1 · orden anterior | 333 | 196,78 | 30,88 | 0 | 0 |
| 182950-720470 #2 · orden experimental de 68 páginas | 333 | 200,55 | 30,82 | 0 | 0 |
| 181403-764181 #2 · orden anterior | 99 | 95,51 | 95,22 | 83 | 25 |
| 182950-720470 #3 · orden experimental de 68 páginas | 99 | 97,96 | 104,70 | 68 | 15 |

A 333 MHz el promedio de la primera y última pasada apenas cambia. El pico de 104,35 ms del resumen CH2 carece de un evento CHS equivalente. No podemos atribuir ese pico a la tarjeta. A 100 MHz solicitados bajó el recuento de eventos largos, pero empeoró el máximo. En la última fase apareció una lectura de 73 ms de la página 27. Una pasada por condición no basta para establecer causalidad.

### Isla 1 · control de comparabilidad

Sesiones `20261219-002214-166105` y `20261220-002807-607416`, 66 MHz solicitados, 65 leídos, render libre. Son registros históricos previos al último cambio del banco del Diablo. Las dos parejas con MATCH y la misma firma permiten comparar el recorrido del jugador.

| Nivel e intentos | Firma | FPS antes → después | Pico (ms) | CHS >50 ms |
|---|---|---:|---:|---:|
| Bosque #15 → #8 | B4BDF181 | 44,38 → 79,19 | 128,98 → 57,77 | 122 → 3 |
| Árbol #16 → #9 | B0F2B4BF | 91,42 → 95,24 | 89,70 → 101,91 | 30 → 29 |

La mejora del bosque merece confirmación con la compilación actual. En el árbol el promedio oculta un pico peor. Para los demás niveles se excluyeron las siguientes parejas.

| Nivel | Intentos | Motivo |
|---|---|---|
| Verduras | 9 → 2 | Interrupción en 1.279 de 1.620 ticks |
| Goopy | 10 → 3 | Interrupción en 4.013 de 4.104 |
| Ranas | 11 → 4 | 5.033 ticks completos con firmas 077A8D90 y 07412CC4 |
| Cagney | 12 → 5 | Dos MATCH con semillas distintas, 457169863 y 375923507 |
| Hilda | 13 → 6 | Interrupción en 3.448 de 5.917 |

### Cómo revisar las sesiones

El [CSV de la auditoría](PSP_AUDITORIA.csv) conserva 40 intentos, incluidos los descartados. Ejecutar `python tools/psp_audit_replays.py anterior.log actual.log` desde la raíz. El [lector](tools/psp_audit_replays.py) vincula PLAY al intento que se observa en CH2 y conserva el último intervalo aunque se emita después de MATCH. Revisar semilla, archivo de entrada, configuración, frecuencia, sincronización, ticks y firma antes de emparejar filas. MATCH resume posición y vida del jugador. No certifica identidad de imágenes ni de la lógica completa del jefe. CHS solo contiene eventos lentos, por lo que calcular percentiles de todos los cuadros a partir de CHS sesgaría el resultado.

### Prueba física con los dos ejecutables · 333 MHz

El 20 se probaron primero el PRX actual (SHA-256 abreviado `7654AFDFA93EAF2D`, sesión 192154-796179) y luego el respaldo del 19 (`9AE4647A2D878955`, sesión 193617-670420). Misma PSP-1000, modo práctica libre, mismos ocho archivos y orden de la tabla. Se mantuvieron los recursos disponibles en la consola y PC. Se comparan ejecutables, sin reconstruir la tarjeta del 19. Live actual confirmó DEVORDER de 68 páginas y el respaldo cargó su prefijo de 4 MiB. Una pasada por combinación y una repetición adicional de Goopy actual. Los 17 intentos tienen cero errores de textura y cero registros perdidos reportados.

| Nivel | FPS 19 → actual | Pico en ms 19 → actual | Reproducción 19 → actual |
|---|---:|---:|---|
| Diablo | 237,49 → 200,55 | 39,18 → 32,66 | DIVERGED → MATCH, 8.878 ticks |
| Verduras | 368,87 → 366,85 | 273,95 → 15,60 | MATCH → INTERRUPTED 1.279/1.620 |
| Goopy | 267,78 → 267,62 | 13,00 → 280,61 | MATCH → INTERRUPTED 4.013/4.104 |
| Ranas | 349,67 → 354,90 | 16,15 → 16,49 | MATCH → DIVERGED, 5.033 ticks |
| Cagney | 344,19 → 346,02 | 25,69 → 24,81 | MATCH en ambos |
| Hilda | 319,84 → 387,68 | 24,90 → 22,73 | MATCH → INTERRUPTED 3.448/5.917 |
| Bosque | 208,67 → 212,13 | 15,68 → 14,91 | MATCH en ambos |
| Árbol | 251,48 → 253,93 | 21,57 → 21,67 | MATCH en ambos |

Solo Cagney, bosque y árbol tienen trayectorias verificadas en ambos. Sus promedios varían menos del 2 %. En las otras filas los valores describen el tramo observado. Por ejemplo, la aparente ganancia de Hilda excluye gran parte de la pelea. Verduras, Goopy, ranas e Hilda reprodujeron las mismas firmas finales anómalas que en 002807-607416 a 65 MHz. Localizar el primer tick distinto y contrastar con la referencia original antes de calificar los cambios de jugabilidad como errores.

**Diablo.** La misma entrada da firmas 426DDC42 y 9C822D3D. El promedio de render baja un 15,6 % en dos recorridos de 144,11 y 144,12 s. Al dividir los acumulados CH2 por los cuadros, el tiempo medio pasa de 4,211 a 4,986 ms y la espera del GE de 3,453 a 4,203 ms. El tiempo total de lectura baja de 394 a 203 ms pese a que los fallos pasan de 148 a 182. La espera en la sincronización gráfica es la principal diferencia medida. No es una medición directa del coste de cada sprite. Conviene alternar el detalle gráfico con un único núcleo y verificar la firma en cada pasada antes de reducir calidad.

**Picos aislados.** Goopy actual #9 volvió a terminar en 4.013 con la misma firma y registró 273,46 FPS y 12,96 ms de máximo. Tanto el pico de Goopy #3 como el de verduras #2 del respaldo mencionan `super_fx_atlas_5.gu`, con lectura de textura de 0 µs y unos 280 y 273 ms en prof_world_us. Revisar la inicialización del efecto y las esperas dentro del dibujo. La asociación por sí sola no identifica la causa.

### Coste de las capas HD y del ancho de dibujo

Sesión 20261220-203439-342361, PRX 4D3D0F81BD026DA6, PSP-1000 a 333 MHz libre. Los seis intentos con la toma 730B555C dieron MATCH en 8.878 ticks y la firma 9C822D3D. Se mantuvieron las animaciones de la partida y el mismo núcleo. El control 4 desactiva los tres bancos adicionales de DevilExtra, sin retirar otras mejoras independientes.

| Perfil | Capas y franjas | FPS de render | Espera GE por cuadro (ms) | Pico (ms) |
|---|---|---:|---:|---:|
| 0 | HD, 64 px | 205,02 | 4,060 | 32,61 |
| 1 | Fondo base, resto HD | 237,29 | 3,408 | 29,98 |
| 4 | Sin bancos extra | 245,60 | 3,321 | 26,83 |
| 2 | HD, 32 px | 193,79 | 4,272 | 33,97 |
| 3 | HD, 16 px | 156,77 | 5,359 | 33,45 |
| 0 | HD, 64 px, repetición | 202,80 | 4,069 | 30,42 |

Con el fondo base se recuperaron entre 32 y 35 FPS. La espera media del GE bajó unos 0,66 ms por cuadro. La prueba incluye cambios en la residencia de las páginas y en el trabajo de dibujo. No mide el coste aislado de un píxel ni justifica perder resolución. Los controles que reducen calidad solo se usan en el laboratorio.

El índice GUI1 de la PSP confirmó 942 entradas. En esa sesión, Goopy y las verduras alcanzaron máximos de 13,28 y 15,52 ms. Ambas tomas terminaron antes de tiempo en los mismos ticks que antes (4.013 y 1.279). El pico de Goopy tampoco aparecía en todas las pasadas previas. Queda por demostrar su causa.

Segunda tanda tras reiniciar, 20261220-205535-200363, PRX 58A4470EC5D2EDD7. GUI1 volvió a cargar 942 entradas. Al invertir el orden, verduras y Goopy alcanzaron 15,28 y 13,54 ms de máximo con los mismos finales anticipados. Los cuatro intentos siguientes del Diablo dieron MATCH con idéntica firma y HD activo.

| Perfil | Ancho | FPS de render | Espera GE por cuadro (ms) | Pico (ms) |
|---|---:|---:|---:|---:|
| 5 | 128 px | 205,28 | 4,086 | 32,69 |
| 6 | 256 px | 199,26 | 4,200 | 32,25 |
| 7 | 512 px | 60,59 | 15,036 | 46,50 |
| 0 | 64 px | 199,85 | 4,198 | 33,88 |

Se conserva 64 px. La diferencia de 128 frente al mejor control es de 0,26 FPS, inferior a la dispersión de los controles. Con 512 se procesa todo el ancho visible en una sola franja y sube mucho la espera. Este ensayo aplica a sprites sin rotación de más de 128 px. MATCH verifica trayectoria y vida, no igualdad de píxeles. Para repetir con [el lanzador](tools/psp_devil_ge.py), usar los modos 014230 y 5670. [CSV de las 14 pasadas](PSP_DEVGE.csv).

### Estabilidad sincronizada en la PSP-1000

Sesión 20261220-205535-200363, intentos 7–14, PRX 58A4470EC5D2EDD7, 333 MHz, límite de 60 FPS, filtro bilineal, perfil HD normal de 64 px. Práctica sin guardar, una pasada por nivel en la misma sesión tras el laboratorio. Ventanas de combate 10 y 23. No incluye las pantallas de carga ni los resultados. [Datos y firmas](PSP_60HZ.csv).

| Nivel | FPS | P99 ms | Máximo ms | Cuadros ≥25 ms | Saltos estimados/min | Toma |
|---|---:|---:|---:|---:|---:|---|
| Diablo | 59,73 | 17,500 | 34,34 | 30 | 12,49 | MATCH |
| Verduras | 59,94 | 16,952 | 17,10 | 0 | 0,00 | INTERRUPTED |
| Goopy | 59,94 | 16,951 | 17,41 | 0 | 0,00 | INTERRUPTED |
| Ranas | 59,93 | 16,965 | 33,37 | 1 | 0,75 | DIVERGED |
| Cagney | 59,88 | 16,948 | 33,37 | 3 | 3,62 | MATCH |
| Hilda | 59,92 | 17,014 | 33,37 | 1 | 1,12 | INTERRUPTED |
| Bosque | 59,94 | 16,960 | 17,76 | 0 | 0,00 | MATCH |
| Arbol | 59,86 | 16,950 | 33,37 | 6 | 4,54 | MATCH |

El [lector sincronizado](tools/psp_sync_report.py) toma el número total de cuadros de CH2 y ubica los registros CHS por punto medio. Para cada percentil usa el rango superior más cercano contado desde el final de **todos** los cuadros. Solo publica el valor cuando el rango está dentro de la cola registrada (>16.666 µs) sin pérdidas notificadas. La resolución de CHS permite estimar los percentiles altos en esta tanda, aunque no reconstruye la distribución completa. Para reproducir, ejecutar `python tools/psp_sync_report.py ruta/sesion.log`.

Se estiman refrescos omitidos redondeando la duración de cada cuadro a intervalos de 1/59,94 s y descontando uno. El déficit estimado por duración total y cuadros de CH2 coincide en los ocho intentos. No se midió la salida del LCD con una cámara. Los 41 intervalos largos de 33.025 cuadros coinciden con copias de texturas y solo 13 registran lectura. No hubo cuadros >50 ms ni errores de caché reportados. INTERRUPTED indica un tramo incompleto, DIVERGED una firma distinta al final de las ranas. Los cuatro resultados coinciden con los finales anteriores de esas tomas.

Prioridad para repetir con estos controles: Diablo (30 saltos, 17 en estados 8–10), árbol (seis, tres con páginas de enemigos y tres del jugador, 12,86–17,13 ms de copia) y Cagney (tres con páginas del jugador). No concluir que reducir lecturas bastaría para solucionar las copias.

### Revisión de caché a 333 y 222 MHz

Sesión 20261220-224851-238793, PRX Live FB98177D9D328273, intentos 1–8 y 9–16. El [CSV sincronizado](PSP_60HZ.csv) también contiene la referencia anterior. Se renovó la antigüedad de páginas ya cargadas por escena y zona sin fijar espacios ni saltarse la sincronización del GE. Para Cagney se permitió solicitar hasta 13 páginas adicionales en Live conservando la reserva del sistema. Misma calidad HD, primer plano y filtro.

| Nivel | ≥25 ms antes 333 | ≥25 ms nuevo 333 | ≥25 ms nuevo 222 | FPS nuevo 333 / 222 |
|---|---:|---:|---:|---:|
| Diablo | 30 | 26 | 498 | 59,75 / 56,46 |
| Verduras | 0 | 0 | 1 | 59,94 / 59,88 |
| Goopy | 0 | 0 | 1 | 59,94 / 59,92 |
| Ranas | 1 | 0 | 16 | 59,94 / 59,73 |
| Cagney | 3 | 1 | 3 | 59,92 / 59,88 |
| Hilda | 1 | 1 | 8 | 59,92 / 59,79 |
| Bosque | 0 | 0 | 13 | 59,94 / 59,74 |
| Arbol | 6 | 3 | 108 | 59,90 / 58,57 |

Una pasada por condición. Se repiten las firmas y duraciones en ticks, incluidos tres finales prematuros y la divergencia de ranas. No se notificaron pérdidas CHS ni errores de textura. A 333 MHz el total baja de 41 a 31 cuadros largos. Los estados 1–5 del Diablo bajan de 10 a 3, pero el estado 8 pasa de 7 a 9. Hay 26 cuadros largos del Diablo y un déficit agregado de 27 refrescos. Los dos estimadores pueden diferir. A 222 MHz hay 648 cuadros largos, 498 del Diablo y 108 del árbol. Mantener 333 para estabilidad. No se midió duración de batería.

## 10. Franjas independientes · 23 de diciembre

**El coste de un fallo.** Reunimos los 123.319 cuadros lentos de todas las sesiones y separamos los que tienen un solo fallo y ninguna lectura. La mediana de copia fue de 20 a 22 ms a 99 MHz, 28 a 65 MHz, 36 a 49 MHz y alrededor de 7 a 333 MHz. Por debajo de unos 130 MHz un único fallo ya no cabe en 16,67 ms, por muy ligera que sea la escena.

**Qué cambió.** Cada página se divide en ocho franjas de 64 filas comprimidas por separado. Al dibujar se descomprimen las que toca el sprite y las demás se completan al final de los cuadros con margen. Los índices y las paletas son los mismos.

| Nivel | Fallo a 99 MHz, antes → ahora (ms) | Peor 10 % ahora | A 333 MHz |
|---|---:|---:|---:|
| Verduras | 20,1 → 3,9 | 5,7 | 6,8 → 1,3 |
| Goopy | 22,0 → 3,6 | 6,0 | 7,4 → 1,2 |
| Ranas | 20,9 → 5,5 | 9,2 | 7,0 → 1,8 |
| Cagney | 22,0 → 3,5 | 5,8 | 7,4 → 1,1 |
| Hilda | 22,9 → 3,5 | 5,4 | 7,8 → 1,2 |
| Diablo | 22,6 → 3,9 | 6,3 | 7,6 → 1,3 |
| Bosque | 22,6 → 4,1 | 7,0 | 7,6 → 1,3 |
| Árbol | 21,8 → 3,9 | 6,4 | 7,3 → 1,3 |

**Cómo leer la tabla.** Es una simulación, todavía no una medición en consola. Se ejecutó el código MIPS compilado con un modelo de la caché de datos ajustado a los tiempos de CHS, sobre una muestra de rectángulos reales de los atlas de cada nivel. No incluye lecturas de la tarjeta ni el resto del cuadro. Falta repetir las ocho tomas en la PSP-1000.

**Tamaño del ejecutable.** El código también compite con las texturas. Los niveles de las islas 2 y 3 sumaban cerca de 0,8 MB al EBOOT de PSP sin poder jugarse ahí. Conviene mirar `psp-size` en cada versión.

## 11. Pintar solo lo que se ve · 23 de diciembre

En el bosque a 99 MHz los tramos a 30 FPS no tenían fallos de textura ni lecturas. Reproducir el nivel en PC con el código real y contar píxeles mostró la causa: esos tramos pintan 7 a 8 pantallas completas por cuadro, a ~1,6 ms cada una, y solo se ven 1,3. El 28 % son píxeles transparentes de los propios sprites. El infierno del Diablo llegaba a 11 pantallas.

`occlusion.h` recorre los sprites del último al primero con una rejilla de 30 x 17 celdas. Omite las celdas sin contenido y las que ya tapa otro sprite opaco. Los sprites girados se tratan igual, con la inversa completa de su giro: 480 x 272 no escala lo mismo en los dos ejes y suponer lados perpendiculares desplaza la textura.

| Nivel | Pantallas antes | Ahora |
| --- | ---: | ---: |
| Bosque | 6,8 | 3,6 |
| Árbol | 6,8 | 2,9 |
| Diablo, trono | 4,7 | 3,3 |
| Diablo, infierno | 10,8 | 4,3 |
| Goopy | 5,9 | 4,2 |

**Qué puede fallar.** El GE pinta mientras la CPU prepara el resto. Retener el cuadro entero para recortarlo mejor le quita ese tiempo en paralelo y anula la ganancia. Conviene resolver antes lo que se conoce (un decorado fijo) o agrupar solo el fondo, y soltar lo pendiente antes de descomprimir.

**Aperturas de archivo.** En la Memory Stick, abrir un archivo recorre su carpeta. Once clips al final de una carpeta de 160 congelaban 2,1 s aunque sumaran 1 MB. Un hilo de baja prioridad los carga durante la animación anterior.

Faltan las mediciones en consola de estos cambios.
