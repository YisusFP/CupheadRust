# Hoja de ruta · primera beta de Isla 1

El alcance acordado termina en Isla 1. Priorizar estabilidad en PSP-1000. Las casillas representan trabajo verificable. Actualizarlas después de revisar los resultados.

## 1. Calidad gráfica en PSP

- [x] Identificar pérdidas de resolución en los ataques de bomba y espiral del Diablo.
- [x] Generar y verificar 88 poses de mayor resolución e instalar la prueba con respaldo.
- [ ] Comparar el prototipo de mayor resolución con la versión instalada en los tres ataques, retroceso, parpadeo de daño y transición al infierno. Comprobar tamaño, posición y contornos.
- [ ] Medir fallos de caché, lecturas, tiempo máximo y cuadros por encima de 16.67 y 50 ms por minuto. Mantener la versión base disponible durante las pruebas.
- [ ] Si mantiene la fluidez, revisar las muecas y el llanto del Diablo, después el dragón, la araña y los jefes de Isla 1.
- [ ] Revisar bordes transparentes y calidad de los efectos con capturas de la consola a resolución nativa.

## 2. Fidelidad y jugabilidad

- [ ] Validar destellos de las seis armas al correr, girar, disparar hacia abajo y saltar. Comparar el origen y la duración del efecto con las referencias locales.
- [ ] Resolver la divergencia de Spread al girar y el fallo de la prueba de mosquitos del árbol. No alterar el umbral para ocultar discrepancias.
- [ ] Comparar animaciones, impactos, sonidos y transiciones por jefe. Recorrer Forest Follies y Treetop Trouble completos, incluida una muerte y un reintento.
- [ ] Revisar la espera de victoria y confirmar que las páginas de resultados estén en el banco instalado.

## 3. Opciones y ediciones del port en PSP

- [x] Separar en compilación las optimizaciones validadas (`CUPHEAD_PSP_OPT`) de los ganchos de laboratorio (`CUPHEAD_LIVE`) para que ambas ediciones instalables las incluyan.
- [x] Separar dos ediciones instalables: **Casual** (`builds/psp/EBOOT.PBP`, 60 FPS, 333 MHz, sin menú dev ni `SELECT` ni `255` monedas) y **Técnica / Dev** (`builds/psp-dev/EBOOT.PBP`, `CUPHEAD_PSP_DEV` con selector, menú `L + R + START` y CSV locales), manteniendo `CupheadLive.prx` (`CUPHEAD_LIVE`) para pruebas USB.
- [ ] Validar en PSP-1000 real ambas ediciones (`EBOOT.PBP` casual y dev) cargando desde `ms0:/` sin PC, incluyendo mapa, resultados y suspensión/reposo.
- [ ] Si se desea incluir `DLZ2` (`forest_chunks.lz4`/`tree_chunks.lz4`), `tree_bg_v1.gu` o `map_live.lz4` fuera de Live, empaquetarlos en `pack.py` y cargarlos desde `assets/` en vez de `host0:/`.
- [ ] Unificar ajustes seguros persistentes y migración de controles (y valorar si el menú Avanzado/Desarrollador pasa a ser opción interna o se mantiene como `EBOOT` separado).

## 4. Estabilidad antes de distribuir

- [ ] Auditar memoria, tamaños y alineación de FFI, rutas de escritura y recuperación de guardados.
- [ ] Probar varias sesiones largas, cambios de nivel, reintentos y suspensiones tanto en menú como en partida. Repetir con memoria volátil no disponible y con captura desactivada y activada.
- [ ] Comprobar compatibilidad en otros modelos de PSP y documentar firmware, resultados, batería y límites observados.
- [ ] Volver a probar PC y Android después de cambios compartidos. Mantener una matriz por versión y dispositivo.

## 5. Distribución y pausa del desarrollo

- [ ] Completar el instalador que convierte recursos de una copia compatible del usuario. Probar instalación limpia, actualización y recuperación.
- [ ] Preparar el paquete público sin recursos del juego original, instrucciones, limitaciones conocidas y nota transparente sobre el uso de IA.
- [ ] Grabar una demostración en hardware real. Publicar cuando el autor lo decida.
- [ ] Actualizar [estado](PROJECT_STATE.md) y [mediciones](OPTIMIZATIONS.md) antes de la pausa prevista. Posponer otras islas y plataformas.
