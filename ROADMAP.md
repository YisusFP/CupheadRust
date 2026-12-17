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

## 3. Opciones del port dentro del menú del juego

- [ ] Normal como opción inicial recomendada para la beta, 60 FPS y diagnóstico desactivado.
- [ ] Avanzado con ajustes de rendimiento, calidad, memoria y registro según plataforma. Incluir restauración de valores.
- [ ] Desarrollador con selector, pruebas de fases y herramientas visuales. Aislar el progreso experimental de las partidas normales.
- [ ] Retirar dinero máximo y accesos de prueba del perfil normal. Verificar persistencia y migración de controles.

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
