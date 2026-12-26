# Hoja de ruta · primera beta de Isla 1 (PSP-1000)

> [!NOTE]
> **Estado actualizado al 24 de diciembre de 2026:** Esta hoja de ruta sigue guiando el cierre de calidad y estabilidad para la primera beta en **PSP-1000**. En paralelo, el núcleo en Rust (`960/960` pruebas) y la versión de PC ya avanzaron con los niveles de Islas 2 y 3 y `LevelKit`/`.chlvl` (`ISLAS_2_3` permanece desactivado en PSP salvo Beppi, `LEVEL_CLOWN`, para proteger la RAM). Consulta [PROJECT_STATE.md](PROJECT_STATE.md) y [BITACORA_IA.md](BITACORA_IA.md).

El alcance de la primera beta pública en consola se centra en Isla 1 (con El Diablo y Beppi en pruebas). Priorizar estabilidad en PSP-1000. Las casillas representan trabajo verificable. Actualizarlas después de revisar los resultados.

## 1. Calidad gráfica en PSP

- [x] Identificar pérdidas de resolución en los ataques de bomba y espiral del Diablo.
- [x] Generar y verificar poses de mayor resolución e integrarlas: el prototipo inicial de 88 poses (`hq_head_v1`) evolucionó a `head_v2`, `atk_v1`, `cry_v1`, `scene_v1`, `devil_hd_v1`, `dragon_v1`, `trans_v1`, `devil_bghq_v1`, `devil_far_v1` y `devil_props_v1`, unidos sin pérdida en `devil_hd.bnd` (`315` hojas).
- [ ] Comparar en consola el paquete completo `devil_hd.bnd` en ataques, retroceso, parpadeo de daño, muecas, llanto, dragón y transición al infierno. Comprobar tamaño, posición y contornos.
- [ ] Re-medir en PSP-1000 fallos de caché, lecturas, tiempo máximo y cuadros por encima de 16.67 y 50 ms por minuto con `.bnd`, `occlusion.h`, triple búfer y `devil_hd.bnd` activos.
- [ ] Revisar bordes transparentes y calidad de los efectos con capturas de la consola a resolución nativa.

## 2. Fidelidad y jugabilidad

- [ ] Validar destellos de las seis armas al correr, girar, disparar hacia abajo y saltar. Comparar el origen y la duración del efecto con las referencias locales.
- [ ] Resolver la divergencia de Spread al girar y el fallo de la prueba de mosquitos del árbol. No alterar el umbral para ocultar discrepancias.
- [ ] Comparar animaciones, impactos, sonidos y transiciones por jefe. Recorrer Forest Follies y Treetop Trouble completos, incluida una muerte y un reintento.
- [x] Incluir las páginas de resultados (`winscreen_atlas_0..3.gu` y `winscreen_bg.gu`) en los bancos `.lz4`/`.bnd` de los niveles (`pack_devil_cache.py` y desplegados en `CupheadRustDev`); falta confirmar en consola que desapareció la pausa de victoria en todos los niveles de Isla 1.

## 3. Opciones y ediciones del port en PSP

- [x] Separar en compilación las optimizaciones validadas (`CUPHEAD_PSP_OPT`) de los ganchos de laboratorio (`CUPHEAD_LIVE`) para que ambas ediciones instalables las incluyan.
- [x] Separar dos ediciones instalables: **Casual** (`builds/psp/EBOOT.PBP`, 60 FPS, 333 MHz, sin menú dev ni `SELECT` ni `255` monedas) y **Técnica / Dev** (`builds/psp-dev/EBOOT.PBP`, `CUPHEAD_PSP_DEV` con selector, menú `L + R + START` y CSV locales), manteniendo `CupheadLive.prx` (`CUPHEAD_LIVE`) para pruebas USB.
- [ ] Terminar de validar en PSP-1000 real ambas ediciones (`EBOOT.PBP` Casual y Dev) cargando desde `ms0:/` sin PC (`CupheadRustDev` ya se probó en consola con Isla 1 y Beppi; falta recorrido completo en Casual, resultados tras actualizar bancos y suspensión/reposo con el build del 24 dic).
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
