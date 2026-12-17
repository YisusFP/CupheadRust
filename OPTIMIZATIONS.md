# Optimizaciones y evidencia · PSP-1000

## Cómo leer los números

Las sesiones se guardan en la carpeta superior a este repositorio. Para combate usar `perf-resumen.csv` filtrado por `mode=combate`. Separar entrada, resultados y reintento. `perf-gu.csv` guarda detalle limitado y puede perder muestras antiguas. Los tiempos están en microsegundos. La espera de GU ya forma parte del dibujo. No sumar ambos tiempos.

La lógica avanza a 60 Hz. El renderizado libre puede superar esa cifra. Un cuadro de 16.67 ms agota un intervalo de pantalla. Los promedios altos pueden ocultar tirones. Comparar sesiones de duración distinta mediante eventos por minuto y anotar qué fases se jugaron.

## Run & Gun

| Sesión | Nivel | Segundos | FPS de render | Peor cuadro | >50 ms/min |
|---|---|---:|---:|---:|---:|
| Inicial | Bosque | 126.17 | 179.64 | 286.7 ms | 166.9 |
| LZ4 en RAM normal | Bosque | 109.98 | 99.25 | 243.8 ms | 285.9 |
| LZ4 en RAM volátil | Bosque | 86.43 | 198.80 | 25.1 ms | 0 |
| Inicial | Árbol | 138.27 | 181.77 | 334.1 ms | 30.4 |
| LZ4 en RAM normal | Árbol | 103.05 | 145.33 | 166.0 ms | 85.0 |
| LZ4 en RAM volátil | Árbol | 56.83 | 200.84 | 21.4 ms | 0 |

Fuentes locales en orden temporal, `../isla-perf-20261216-082955`, `../perf-cache-20261216-084919` y `../perf-volatil-20261216-090216`. Son recorridos distintos. Cero eventos describe únicamente la muestra.

La primera prueba LZ4 reservó 15 páginas de caché normal para el banco comprimido. El bosque pasó de 410 a 9,423 fallos. Guardar el banco en memoria volátil recuperó esas páginas y redujo la presión de descompresión. Los paquetes han cambiado desde aquellas mediciones.

## Decisiones técnicas

- Cada textura T8 de 512 × 512 usa 256 KiB más paleta. Dos búferes RGB565 ocupan 544 KiB y cinco páginas grandes ocupan 1,280 KiB de VRAM. El bosque puede dedicar otros 32 KiB al HUD y aprovechar el búfer de lectura asíncrona para una página adicional. No reutilizarlo simultáneamente para lecturas.
- La caché de RAM dispone de 28 páginas base y hasta ocho adicionales si hay margen. Las monedas pequeñas usan un grupo separado. No reciclar memoria que la GU siga leyendo.
- `gu_assets.cpp` obtiene la memoria volátil con TryLock y la libera al salir. `devil_bank.h` permite un prefijo de hasta 4 MiB para los bancos grandes. Las páginas restantes se leen del archivo. Conservar alternativas si no se concede la reserva.
- El mapa utiliza memoria normal. Al volver del reposo se espera la disponibilidad de la tarjeta y se comprueban 16 páginas de agua, 16 monedas y 3 iconos. Se evita contar dos veces el mismo despertar. Antes hubo 28 fallos y 1.58 s de lecturas en 2.62 s. Después se observaron 59.95 FPS en 8.07 s, sin lecturas de texturas ni cuadros de más de 25 ms. Referencias en `../panel-reposo-20261216-092928` y `../PSP-antes-destellos-20261216-100515`.
- El modo libre y los registros son herramientas de desarrollo. Para estimar su coste comparar la misma ruta con el panel activado y apagado.

## Diablo · prueba gráfica

Los atlas de 4096 × 4096 se reducen a 512 × 512 al convertirlos para GU. Parte de la cabeza se representa con unos 85–95 texeles de ancho antes de ampliarse en pantalla. Priorizar las páginas 12, 14 y 16 de `devil_p3`. Conservar las poses que ya tienen más detalle y respetar pivotes, reflejos y duración. La nitidez y el coste en hardware siguen pendientes de medición.

Para cada nueva prueba anotar fecha, versión y hash, dispositivo, modo de FPS, panel, ruta jugada, duración, lecturas, memoria libre mínima, peores cuadros y decisión de conservar o revertir.

### Prueba instalada el 16 de diciembre

Las diez páginas opcionales `hq_head_v1_0.gu` a `hq_head_v1_9.gu` suman 2,631,840 bytes en tarjeta. Se solicitan de forma asíncrona después de los recursos obligatorios y comparten la caché normal. El banco LZ4 y el índice de la PSP siguen intactos. Se conserva la textura base cuando falta la alternativa.

Las 88 poses pasaron de 83.05 texeles de ancho medio a 164. Otras diez conservaron el detalle existente. Se verificaron la selección de las 98 poses, los pivotes, el tamaño de destino y el comportamiento sin páginas disponibles.

| Ataque | Poses | Error medio anterior | Error medio nuevo | Reducción |
|---|---:|---:|---:|---:|
| Bomba izquierda | 30 | 6.036 | 4.308 | 28.6 % |
| Bomba derecha | 30 | 6.017 | 4.293 | 28.7 % |
| Espiral | 28 | 6.184 | 4.395 | 28.9 % |

Simulación en PC del error absoluto medio RGB sobre gris de 128 a escala 480 × 272 con zoom 0.811. Referencia QOI y filtrado bilineal en ambas versiones GU. No mide la nitidez percibida, la pantalla física ni los FPS.

Desde la raíz ejecutar `python platforms/psp/pack_devil_detail.py` y `python platforms/psp/check_devil_detail.py`. Este paso es independiente de la compilación normal. Copiar el EBOOT compilado al directorio de prueba. El paquete contiene solo la actualización y requiere la instalación existente.

- Prueba en `builds/psp-devil-test/`. SHA-256 del EBOOT instalado `126D4F50E954D624B524D178D1611D7A3B143D344D31F11BEB817B261217E5BA`.
- Respaldo en `../PSP-antes-diablo-hq-20261216-110346/`. SHA-256 anterior `D2CF8742E8171D6C02AEDA203A0BAA5F73188A1B8F0EABEDAECC313EA21A3F0F`.
- Tras salir con HOME revisar la fecha de `perf-diablo.csv`. Para cada ataque dividir los cuadros de detalle entre la suma de detalle y alternativa. Solo cuenta dibujos de poses elegibles. Si no hay ninguno no se escribe el archivo. Cruzar los datos con `perf-resumen.csv` y `perf-gu.csv`.
