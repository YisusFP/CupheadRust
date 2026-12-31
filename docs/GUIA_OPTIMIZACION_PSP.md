# Guía de optimización y estabilidad en PSP

Para cualquier IA o persona que vaya a tocar un nivel, el mapa o los menús de CupheadRust en PSP-1000. Explica cómo funciona el port hoy, qué límites tiene, qué patrón copiar y cómo comprobar que un cambio no lo empeora.

- **Foto del código:** 28 de diciembre de 2026, commit `3b342bb`. Islas 1 y 2, mapa y menús se midieron ahí. La isla 3 es de `60580e6`, sin repetir. Forest Follies, Treetop Trouble y las tarjetas del mapa se volvieron a medir sobre `4215964`.
- **Es una guía viva.** Los niveles de la isla 2 no están pulidos del todo: van a cambiar hojas, tamaños y listas. Los métodos y las reglas duran; las cifras hay que volver a medirlas (sección 15).
- **Si la guía y el código no coinciden, manda el código.** Corrige la guía en el mismo cambio.

Cada dato importante dice de dónde sale:

| Marca | Significado |
|---|---|
| **[consola]** | Medido en la PSP-1000 real |
| **[sim]** | Medido con `tools/psp_ge_sim`: cuenta píxeles, fallos y lecturas; **no da FPS** |
| **[código]** | Constante o comportamiento leído del código |
| **[propuesta]** | Idea razonada, sin probar. No la trates como hecho |

## Índice

1. Lo mínimo que debes saber
2. Límites de la consola
3. Qué pasa en cada cuadro
4. Memoria
5. Hojas y bancos
6. Cómo vive un nivel en memoria: cuatro modelos
7. El patrón de un `*_stage.h`
8. Caché, predicción y franjas
9. Dibujo: pintar menos
10. Lógica en Rust
11. Audio
12. Tarjeta de memoria
13. Estabilidad
14. Estado de cada nivel
15. Cómo medir y cuándo aceptar un cambio
16. Pulir los gráficos de la isla 2 sin romper el rendimiento
17. Deudas conocidas, por prioridad
18. Portar un nivel nuevo
19. Ya se probó y no funcionó
20. Run and guns
21. Mapa y salas
22. Interfaces: tarjetas, menús y título
23. Mantener esta guía

---

## 1. Lo mínimo que debes saber

### Los tres objetivos del port

1. **Resolución nativa en todo.** Un texel por cada píxel de la pantalla de 480 × 272, en jefes, jugador, animaciones, fondos, run and guns, mapa, salas, tarjetas, menús y letras. Ni borroso ni con texeles de sobra (sección 5).
2. **60 FPS estables a 333 MHz**, que es la velocidad de la edición Casual. Es obligatorio.
3. **Jugable de forma estable a 100 MHz.** No es requisito para entregar, pero se busca siempre. Entre dos soluciones iguales, gana la que cuesta menos a 100 MHz (sección 2).

### Reglas

1. **Mientras el jugador ve la pantalla, no se lee la tarjeta de forma síncrona.** Vale para peleas, mapa y menús. Cada franja leída así costó unos 4 ms [consola]. Cuatro en un cuadro ya se comen el presupuesto.
2. **La RAM libre es rendimiento.** Cada KB que crece el EBOOT se lo quita a las hojas comprimidas de *todos* los niveles.
3. **Una hoja se guarda a un texel por píxel de pantalla.** Más detalle no se ve y roba memoria; menos se ve borroso.
4. **El GE sufre por píxeles pintados, no por número de sprites.** Mide «pantallas por cuadro».
5. **Lo que se verá pronto se prepara antes**, una hoja por cuadro y solo si sobra tiempo.
6. **La lógica va a 60 pasos por segundo exactos.** Nunca cambies `dt`, saltes pasos ni toques el núcleo para ganar FPS.
7. **PC y PSP comparten el dibujo** (`shared/render_*`). Lo específico de PSP va en `platforms/psp/` o dentro de `#ifdef __PSP__` / `CUPHEAD_PSP_OPT`.
8. **Un promedio alto no prueba nada.** Mira el peor cuadro, los cuadros de 25 ms o más y las lecturas.
9. **El simulador no sustituye a la consola.** Di siempre con qué mediste.
10. **Anota también lo que salió mal** en `BITACORA_IA.md`. La sección 19 existe por eso.

Antes de editar: `AGENTS.md`, «En curso» y las últimas entradas de `BITACORA_IA.md`, y `git status`. Varias IAs trabajan en la misma carpeta.

## 2. Límites de la consola

| Recurso | Valor | Nota |
|---|---|---|
| Pantalla | 480 × 272, RGB565 | El juego usa 1280 × 720: escala **0,375 en X** y 0,3778 en Y |
| Tiempo por cuadro | 16,68 ms (59,94 Hz) | Pasarse un poco cuesta otro refresco completo |
| RAM de usuario | 24.576 KB | Módulo, montón y pila salen de aquí |
| Memoria volátil | 4.096 KB | Prestada por el sistema; se pierde al suspender |
| VRAM | 2.048 KB | Reparto en la sección 4 |
| CPU | 333 MHz en Casual | Las pruebas exigentes se hacen a 100 MHz (lee 99/95) |
| Textura máxima | 512 × 512 | T8 con paleta de 256 colores: 256 KB + 1 KB |

### Costes de referencia

| Operación | Coste | Origen |
|---|---|---|
| Pintar una pantalla completa de sprites | ~1,6 a 1,7 ms a 99/95 MHz | [consola], estimado de registros |
| Descomprimir una franja (32 KB) | 0,73 a 1,5 ms a 99 MHz | [consola], `bands-gu.csv` |
| Descomprimir una hoja entera | 20 a 22 ms a 99 MHz; ~7 ms a 333 | [consola] |
| Leer una franja de la tarjeta | ~4 ms de media | [consola], Diablo: tres sesiones entre 3,6 y 4,0 ms |
| Abrir un archivo en `assets/` | ~110 ms | [consola] |
| Abrir un archivo en `assets/audio/` | ~190 ms | [consola] |
| Traer una hoja en segundo plano | ~40 ms | Comentario en `circus_stage.h` |
| Un paso de lógica, jefe de suelo | 0,4 a 0,6 ms a 99 MHz | [consola], Verduras y Diablo |
| Un paso de lógica, Forest Follies | ~2,9 ms a 99 MHz | [consola] |

### La meta de 100 MHz

La consola pone 99 MHz de CPU y 95 de bus. La CPU va a menos de un tercio y el bus a poco más de la mitad: descomprimir cuesta unas 3 veces más y leer la tarjeta, unas 2.

Lo medido a 99 MHz, con límite de 60 [consola], 23 de diciembre. **Es de antes de las hojas nativas**; hay que repetirlo.

| Nivel | FPS | Cuadros de más de 25 ms |
|---|---:|---:|
| Verduras | 60,1 | 0 de 4.062 |
| Goopy | 60,1 | 1 de 3.885 |
| Ranas | 60,1 | 2 de 6.595 |
| Cagney | 60,1 | 0 de 5.028 |
| Hilda | 59,4 | 60 de 5.072 |
| Treetop Trouble | 60,1 | 18 de 15.228 |
| Forest Follies | 50,1 → 60,0 | 1.196 de 6.024 → 9 de 4.628 |
| Diablo | 49,6 → 59,6 | 1.080 de 5.640 → 188 de 13.597 |
| Mapa de la isla 1 | 46 a 55 | 512 de 2.133 |

Es decir: la meta ya se cumplió en casi toda la isla 1. En los jefes de las islas 2 y 3 solo hay pruebas en PPSSPP con la CPU a 100 MHz, que no miden el GE ni la tarjeta.

Presupuesto de un cuadro a 100 MHz:

| Parte | Coste | Límite para llegar a 60 |
|---|---|---|
| GE | ~1,6 ms por pantalla pintada | Unas 5 pantallas, y que empiece pronto |
| Lógica | 0,4 a 0,6 ms en un jefe; ~2,9 en Forest; ~4,2 en el mapa | Un solo paso por cuadro |
| Franja en vivo | 0,7 a 1,5 ms | 2 o 3 |
| Franja o archivo de la tarjeta | 4 ms o más; ~140 a 190 ms por archivo suelto | 0 |

Reglas propias de esta meta:

- **Un paso de lógica tarde cuesta dos en el cuadro siguiente.** A 100 MHz eso puede dejar el juego clavado a 30. Primero quita picos; luego baja la media.
- Un fallo que a 333 MHz no se nota, a 100 se ve. Por eso se mide aquí.
- No bajes calidad ni quites efectos para llegar. Se llega con mejor empaquetado y mejor anticipación.
- La medición se hace con la edición Dev y se guarda junto a la de 333 MHz.

## 3. Qué pasa en cada cuadro

Orden real en `main.cpp` y `gu_world.cpp`:

1. Leer mandos.
2. **Lógica:** de cero a seis pasos de 1/60 s, según el tiempo mostrado (`gu_paced_elapsed`). Tras cada paso se despacha el sonido.
3. `music_refill`: avisa al hilo lector.
4. `gu_begin`: abre la lista del GE.
5. `gu_draw`:
   - `anticipate`: recoge lecturas terminadas y pide las siguientes.
   - `gu_world_begin` → `draw_<nivel>_world` → `gu_world_end`: el mundo, con recorte de lo tapado.
   - Marcador y tarjetas.
   - `<nivel>_stage.anticipate(...)`: prepara lo próximo.
   - `cache_idle`: descomprime franjas pendientes mientras el cuadro lleve menos de 11 ms.
6. `gu_present`: espera al GE y presenta.

**El GE pinta mientras la CPU prepara el resto.** Por eso `gu_kick()` manda lo que haya antes de un trabajo largo. Retener todo el cuadro para enviarlo al final anula esa ventaja (sección 19).

**Tercer búfer** (`frame_pacer.h`). Con dos búferes, un cuadro tarde obligaba a dos pasos de lógica en el siguiente, que también llegaba tarde: el nivel se quedaba clavado a 30 FPS. Al primer retraso se encola el cuadro y se dibuja en un tercer búfer; tras 30 cuadros holgados se vuelve a dos. Cuesta 256 KB de VRAM y un refresco más de retardo mientras dura.

## 4. Memoria

### Partición de usuario

```
libre estimado (KB) = 24576 − módulo (text+data+bss) − montón (8448) − pila (512)
```

`tools/release_check.py` calcula ese número. En `3b342bb`:

| Edición | Módulo | Libre estimado |
|---|---:|---:|
| Casual | 13.271 KB | 2.089 KB |
| Dev | 13.419 KB | 1.941 KB |

**El número útil es menor.** Lo que un nivel puede pedir es el mayor hueco contiguo. Comparando cinco EBOOT con sus `arranque.log` [consola, 23 y 24 dic]:

```
mayor hueco contiguo al cargar ≈ libre estimado − 528 KB
```

Hoy serían unos **1.561 KB en Casual y 1.413 KB en Dev**. La diferencia salió igual en los cinco (±1 KB), pero depende de los hilos y del arranque: confírmala en la línea `ready` de `arranque.log`.

### De dónde se reparte ese hueco

| Quién | Cuánto |
|---|---|
| `StageTable`: tablas `.tab` del nivel | 10 a 110 KB, solo durante el nivel |
| Hojas comprimidas del nivel | Todo lo que quede por encima de una reserva de **1.120 KB** |
| `cover*.bin` del nivel | ~1 KB por hoja; exige dejar 1 MB libre después |
| Sistema, hilos y diálogos | El resto |

La reserva de 1.120 KB es 1.024 + 96. Los 96 KB alcanzan para **95 máscaras**. Con más no se carga ninguna, así que `pack_cover.py` ya corta en 95 para los niveles con `SheetStore`.

### Lo que ocupa `.bss` (9,6 MB)

| Bloque | KB |
|---|---:|
| `pages`: 28 huecos de hoja descomprimida | 7.168 |
| `pending`, `transfer`, `commands`, `small` | ~256 cada uno |
| `DevilBank::block` | 144 |
| `textures` (1.024 descriptores) | 140 |
| `hud_trial`, `slots` | 128, 97 |

### VRAM (2.048 KB)

| Uso | KB |
|---|---:|
| Dos búferes de pantalla | 544 |
| Cuatro huecos de hoja | 1.024 |
| Tercer búfer | 272 |
| Hoja del marcador (bosque, árbol y ranas) | 32 |
| Grano de película: un trozo de grano y la hoja de motas | 48 |
| Franjas del polen de Cagney o tragamonedas de las ranas | 128 |

Los `static_assert` de `gu_assets.cpp` vigilan que nada se pise. No los quites: ajusta el reparto. Con el grano no queda VRAM libre.

### Montón (8.448 KB)

Guarda el audio del nivel y hasta 16 huecos de hoja extra (`live_expand_level`). Se conceden mientras queden 1.664 KB para el resto (`live_cache.h`). **Menos audio en el montón son más huecos de textura.**

Con el Super Art II o el III equipado, su archivo entra aquí antes que los huecos (`super_bank.h`): 0,3 MB el II y 0,8 el III, más 70 y 140 KB de sonido. Son uno o dos huecos menos con el II y cuatro con el III, y ninguna lectura en la pelea. `00_LOGS/arranque.log` dice si cupo («en RAM»); si no, se leería de la tarjeta al salir.

Con el jugador a pie, `player_pose_{ch,mm}.bin` entra antes que los Super Arts (`pose_bank.h`): 96 KB Cuphead y 120 Mugman, comprimidos. Son las poses que `cuphead_atlas` no trae. Al salir una, se descomprimen sus franjas (dos o menos casi siempre) en un hueco normal: nada es fijo y nada se lee de la tarjeta. La hoja `player_hold` (72 KB) también vive en el montón desde el arranque; antes estaba en el módulo y se los quitaba al libre estimado. Las dos cosas juntas cuestan como mucho un hueco LIVE.

Goopy, Ranas e Hilda llevan además hasta 64 tomas de repuesto de sus sonidos (`extra_takes` de `pack_sfx.py`), con un tope de 272 KB por jefe: 249, 187 y 234 KB. Es un hueco LIVE menos en cada uno, y en el simulador ninguna lectura más. Van en una segunda tabla al final de `fightN.bin`: un EBOOT anterior la ignora, y si no cabe en el montón cada sonido se queda con su primera toma.

El grano de película (`film_grain.h`) deja aquí 19 KB de tablas desde el arranque. En el simulador ningún nivel pierde un hueco LIVE.

### Reglas

- Tabla grande y constante → fuera del EBOOT, en un `.tab` que se abre con `StageTable` (Wally y Funfair Fever son el modelo).
- Tabla en un `.h` incluido por varios `.cpp` → `CH_RODATA` o `inline constexpr`. Con `static const` se duplica en cada uno.
- No copies `GameState` en variables globales.
- Escenas, dibujadores, `main` y `fight_audio` van con `-Os`; `gu_backend`, `gu_assets` y `audio`, con `-O2`; el núcleo, con `opt-level="s"`.
- Niveles sin gráficos de PSP siguen detrás de `ISLAS_2_3`.
- No subas `PSP_HEAP_SIZE_KB` ni `baseSlots` «por si acaso»: sale del mismo sitio.
- **Tras cada cambio, compara el libre estimado antes y después.** Si baja, dilo en la bitácora.

## 5. Hojas y bancos

### Formato `.gu`

512 × 512, un byte por texel, paleta RGBA de 256 colores y *swizzle* de bloques de 16 × 8. Cabecera `GU01`.

### Escala correcta: resolución nativa

**Regla del proyecto: todo a resolución nativa de la pantalla.** Dentro y fuera de los jefes, y también las animaciones.

```
escala de la hoja = 3/8 × zoom de la cámara × escala con que se dibuja
```

- **De menos** (por debajo de 1 texel por píxel): se ve borroso. Es una deuda.
- **De más** (por encima de 1): no se ve mejor y ocupa memoria que otro necesita. También es una deuda.
- Las animaciones conservan todos sus cuadros. No quites cuadros ni bajes la escala de un clip para que quepa: reparte mejor las hojas o anticípalas.
- **Excepción:** lo que el arte original ya trae desenfocado y los degradados suaves pueden usar menos, si una captura con y sin el cambio se ve igual. Anótalo en el empaquetador.

| Caso | Escala | Motivo |
|---|---|---|
| Jefe, jugador, proyectiles, mapa, salas, tarjetas | **3/8** | Un texel por píxel |
| Run and gun con zoom 0,811 | **0,304** (o **5/16** si se corta en piezas exactas) | 0,811 × 3/8 |
| Más ancho que una hoja | **3/8, partido en piezas** | Ver «Cortar sin costuras». Beppi aún usa 1/3 en X en la carpa y la sombrilla: deuda |
| Desenfocado en el arte original, humo, resplandor | 1/4 o la mitad | Solo con la excepción de arriba |
| Fondos lejanos del Diablo | 0,42 a 0,60 texeles por píxel | `pack_far.py`. Bosque y árbol ya no lo usan |

A 3/8, los rectángulos deben ser **múltiplos de 8 unidades = 3 texeles**; si no, el dibujo tiembla o deja rayas. La cabecera solo guarda enteros (512 texeles son 1365,33 unidades). `gu_assets.cpp` ya fija la escala exacta de 0,375 en las hojas declaradas 1365 → 512, por cada eje. Con otro tamaño lógico (el mapa usa 1366 × 1152) hay que fijar `u_scale` y `v_scale` a mano.

### Cortar sin costuras

Patrón de `pack_isle1_bg_native.py` y `pack_isle1_rg_native.py`:

1. Reescala **la imagen entera** a 3/8. Nunca reescales cada trozo por separado: los bordes salen distintos.
2. Corta en tiras de hasta 504 texeles, en **múltiplos de 3 texeles** (8 unidades).
3. Repite 2 texeles de borde alrededor de cada pieza (*bleed*).
4. Guarda la posición de cada pieza en la tabla `.tab` y dibújalas juntas.

Sirve también para cortes de 2 × 2 y piezas espejadas. No lo uses en sprites que giran libres.

### Qué no está a resolución nativa

Texeles guardados por píxel de pantalla, dibujando a escala 1 [código]. Comprueba la escala real de dibujo antes de tocar nada.

| Arte | Hoy | Comentario |
|---|---:|---|
| **Cuphead** (`cuphead_atlas`), armas, explosiones, súper | 0,67 | El personaje principal se ve por debajo de la nitidez de los jefes. En el Diablo hay hojas nítidas (`actor_v1`) |
| **Mugman** (`assets/mug`) | ~1,2 | De más: 21 hojas a 0,46. A 0,375 ocuparía cerca de un tercio menos y aliviaría todos los niveles a pie |
| Contratos, resultados, letras `end_atlas` | 0,67 | Fondo de resultados: 0,86 |
| Menú de equipo, lista de jefes y aviso de Super Art | 1 | Resuelto: `pack_equip_native.py`, letras incluidas |
| Tarjetas, títulos y globos del mapa | 1 | Resuelto: 6 hojas de `pack_map_ui_native.py` |
| Letras `full_*` | 2,7 | Depende del tamaño con que se dibujan |
| Título, menús y pausa | 1 | Resuelto: `pack_menu_native.py` |
| Círculo negro de los niveles (`ui_atlas_3` y `_4`) | 0,27 | El del título ya es nativo (sección 22) |
| Letreros READY y RUN & GUN (`ui_detail`) | ≥ 1 | Bien |
| Explosión y polvo de la lápida de Goopy | 1 | Resuelto: `pack_slime_fx.py`. Estaban a 0,4 y 0,5 y además se dibujaban así de pequeños |
| Forest Follies y Treetop Trouble | ~1,03 | A 5/16, el múltiplo exacto más cercano a 0,304 |

Pasar Cuphead de 0,25 a 0,375 multiplica sus hojas por 2,25: de 5 a unas 11 o 12. Hazlo junto con el recorte de Mugman y midiendo los niveles a pie.

### Cómo empaquetar

1. **Agrupa por momento, no por tamaño.** Lo que sale a la vez va en la misma hoja. Es lo que más reduce fallos. `pack_grim.py` y `pack_wally.py` usan `A+B` para clips que avanzan juntos.
2. **Recorta** el papel vacío (alfa menor de 10).
3. **Parte en piezas** (`SpritePart`) los cuadros grandes con hueco en medio. No partas lo que gira: se ve el corte. Las salpicaduras y nubes sueltas son el mejor caso: la explosión de Goopy tiene 24,8 Mpx de caja y 2,5 de tinta (`tools/slime_fx.py`).
4. **Quita lo que otra capa tapa siempre** (`pack_baroness.py`) y lo que la cámara nunca alcanza (`pack_circus.py`).
5. **Repite el borde** (*bleed*) en piezas cortadas a ras; si no, el filtro bilineal deja una raya oscura.
6. **Mismo dibujo con otro color → repinta la paleta** (`palette_tone.h`, noche de Grim). No guardes otra hoja.
7. **Sombra o luz fija → color por vértice** (`gu_lamp_sprite`, columnas de Djimmi).
8. **Degradados suaves en hojas aparte.** Mezclados con el resto, 256 colores dejan manchas.
9. Paleta con k-means (`pack_clown.palette_of`) mejor que solo octree. Donde el banco va justo, no en todas: sus índices se comprimen peor. En la isla 1, k-means en todas las hojas engordaba los bancos entre 13 y 20 %, y Verduras, Ranas e Hilda dejaban de caber. `actor_palette` (`pack_isle1_native.py`) lo usa en los fondos y, en los personajes, solo si con octree quedan manchas: error medio de un bloque de 8 × 8 mayor de 4 en el percentil 95.

### Bancos

| Archivo | Qué es |
|---|---|
| `<nivel>.lz4` (`DLZ1`) | Hojas comprimidas enteras. Origen del `.bnd` |
| `<nivel>.bnd` (`DLZ3`) | Las mismas, en hasta 8 franjas de 64 filas independientes. **Es lo que se usa** |
| `djimmi.bnd` | `DLZ3` sin `.lz4` al lado |
| `devil_hd.bnd`, `djimmi_super.bnd` (`HDB1`) | Muchas hojas sueltas en un archivo que queda abierto |
| `menu_ui.bnd` (`HDB1`) | Título, menús y sus letras, abierto mientras dura el título |
| `super{2,3}_{ch,mm}.bin` (`SUP1`) | Super Arts II y III: tablas, manchas en triángulos y hojas por orden de uso. Solo se carga el equipado (`pack_supers.py`) |
| `cover*.bin` (`CVR1`) | Qué celdas de 8 × 8 están vacías u opacas |
| `gu.idx` (`GUI1`) | Cabeceras de las hojas sueltas |

El `.bnd` guarda tamaño y hash de su `.lz4`: si no coinciden, se ignora sin avisar y se vuelve al formato lento. **Regenera siempre con `pack.py`** y comprueba con `pack_bands.py --revisar`.

### Topes fijos

| Tope | Valor | Dónde |
|---|---:|---|
| Hojas por banco empaquetado | 184 | `pack_devil_cache.py`, `pack_bands.py`, `SheetStore::most` |
| Hojas por banco abierto | 184 | `DevilBank::most` |
| Hojas en una petición (`SheetList`) | 128; las que pasan se descartan sin avisar | `stage_sheets.h` |
| Hoja comprimida | 144 KB | `DevilBank::block` |
| Máscaras con `SheetStore` | 95 | `pack_cover.py` |
| Entradas de `gu.idx` | 1.024 (hoy 582) | `gu_assets.cpp` |
| Texturas registradas | 1.024 | `maxTextures` |
| `art.isle2` / `art.isle2_bg` | 184 / 64 | `shared/assets.h` |
| Banco de audio de jefe | 5 MB | `fight_audio.cpp` |
| Ruta de una hoja | 63 caracteres | `gu.idx` |

Al añadir un jefe, pon su prefijo en `BOSS_PACKED` (`pack.py`) o llenará `gu.idx`.

## 6. Cómo vive un nivel en memoria: cuatro modelos

| Modelo | Quién lo usa | Cómo funciona | Cuándo elegirlo |
|---|---|---|---|
| **A. Prefijo fijo** | Goopy | Los primeros 4 MB del banco van a la memoria volátil | Todo lo de la pelea cabe en 4 MB (los resultados pueden quedar fuera) |
| **B. Prefijo + cola** | Beppi | A, más `load_tail` en la RAM libre | **No lo elijas para nada nuevo**: depende de RAM que ya no sobra |
| **C. `SheetStore`** | Baronesa, Grim, Wally, Funfair Fever, isla 3; Ranas, Cagney e Hilda desde `60580e6`; Verduras desde `1cf24dd`; Forest Follies y Treetop Trouble desde `3b342bb` | Hojas que entran y salen por urgencia, leídas en segundo plano | **Opción por defecto** |
| **D. `PhaseBank`** | Djimmi | Partes fijas y dos turnos por fase | Fases que nunca se mezclan. Exige mucha RAM contigua |

El Diablo es un caso aparte: prefijo reordenado, 16 hojas calientes (`warm_attacks`), `devil_hd.bnd` y `PoseHold`.

### Presupuesto del modelo C

```
sitio = 4096 KB + max(0, mayor hueco − tabla del nivel − 1120 KB)
útil  = sitio × 23/24
```

| | Casual | Dev |
|---|---:|---:|
| Útil (sin contar tabla) | ~4.350 KB | ~4.205 KB |
| Menos lo común de un nivel **a pie** (1.196 KB) | ~3.150 KB | ~3.010 KB |
| Menos lo común de un nivel **en avión** (218 KB) | ~4.130 KB | ~3.990 KB |

Una hoja comprimida ocupa de 50 a 90 KB. A pie caben a la vez unas **40 hojas del jefe**; en avión, unas 55.

Lo común (Cuphead, armas, súper, HUD, explosiones) entra siempre primero: `gu_want_sheets` lo pone delante. Quedan fuera los resultados (`winscreen`) y los letreros de run and gun, que se piden aparte, y las cuatro hojas del rayo (`super_fx_atlas_0` a `3`, 119 KB) si no se lleva el Super Art I.

## 7. El patrón de un `*_stage.h`

Referencias: `wally_stage.h` (el más limpio), `baroness_stage.h` (jefe con orden variable), `circus_stage.h` (run and gun).

```cpp
struct MiStage {
    void load();                         // tabla .tab → open_stage_bank → group(...) → escalas
    void opening(const GameState*);      // store(..., wait=true) y warm_page de lo que se ve al abrir
    void store(vista, perdio, espera);   // QUÉ hojas comprimidas tener en RAM, por urgencia
    void anticipate(estado, sobra);      // cada cuadro, después de dibujar
    void plan(vista);                    // QUÉ hojas descomprimir pronto
    void close();                        // libera la tabla
};
```

**Son dos listas distintas y hacen falta las dos:**

- `store` decide qué está **comprimido en RAM**. Si falla, se lee la tarjeta: tirón grande.
- `plan` decide qué está **descomprimido en caché**. Si falla, se descomprime en vivo: tirón pequeño.

### Reglas de `store`

1. Orden: lo visible → lo que sigue → lo que viene después → derrota y resultados.
2. **`plan()` de `SheetStore` se detiene en la primera hoja que no cabe.** Lo de detrás no entra aunque sea pequeño.
3. Llámalo solo al cambiar de momento. Compara una clave (`if(now==moment)return;`).
4. `gu_fetch_sheets(false)` va **en todos los cuadros**. `true` solo detrás de una pantalla de carga.
5. Anticipa el cambio de fase por vida, con margen. Ejemplos: Grim pide la caída al 42 %; Wally tiene `nearly()`.
6. Mete la derrota: al perder se ve la cara del jefe y se puede reintentar.
7. Una transición que no cabe entera va por tramos (Grim: `grown`; Baronesa: `change_end`, `wake`, `lunge`).
8. Lo largo y periódico se pide por ventana (la torre de Grim: solo los próximos segundos).
9. La súper del avión se pide al llegar a **40 de barra**, no al lanzarla.

### Reglas de `anticipate`

1. Orden fijo: `store` → `gu_fetch_sheets(false)` → si no sobra tiempo, salir → una sola `queue_page`.
2. Comprueba `gu_sheet_ready(tex)` antes de `queue_page`. Si no está en RAM, no la busques en la tarjeta.
3. **Una hoja por cuadro** (`return` tras la primera).
4. Cada 8 cuadros, `live_touch` a lo ya preparado, para que no lo desalojen antes de usarse.
5. No hagas nada si el jugador perdió, salvo `store` y `gu_fetch_sheets`.

### Run and gun

Mismo patrón, pero por zonas del recorrido. Está en la sección 20.

## 8. Caché, predicción y franjas

- **Huecos:** 4 en VRAM + 28 en RAM + los del montón (0 a 16). `cache_expand` podría sumar 8, pero hoy no concede ninguno: exige 2.304 KB contiguos.
- **Franjas:** al dibujar solo se descomprimen las filas que toca el sprite. El resto se completa al final del cuadro si sobra tiempo.
- **Desalojo:** gana el hueco más antiguo. Un hueco `inFlight` (el GE aún lo lee) obliga a esperar al GE: caro, pero necesario.
- **Predicción** (`spend_prediction`): solo si el cuadro lleva menos de 9 ms y no leyó la tarjeta.
- **`forecast_pose`:** avisa de la siguiente pose de un clip. Lo usan los jefes de la isla 1.
- **`bonus`:** gracia temporal para poses recurrentes. Es un parche por nombre de archivo; mejor una buena lista en `plan`.

Nunca:

- uses un `slot` sin pasar por `cache_bind`;
- marques una hoja como fija para todo el nivel;
- cuentes con que una hoja «ya estaba»: al reintentar la caché tiene otra cosa.

## 9. Dibujo: pintar menos

El límite en los niveles con muchas capas es el GE. Forest Follies pintaba 7 a 8 pantallas por cuadro y solo se ven 1,3.

**La cámara inclinada (Chips Bettigan) no usa lienzo.** `gu_tilt(r, grados)` gira cada vértice alrededor del centro de la pantalla: no cuesta VRAM ni otra pasada, y la imagen se filtra una sola vez. Tres cosas hacen falta:

- Los trozos de un sprite se pisan 1 unidad (`isle2::Art::lap`); sin eso, el redondeo de los bordes girados puede dejar píxeles sin pintar. Con mezcla Screen no: aclararía dos veces.
- Lo girado y ancho también va en tiras de 64 px (`occlusion.h`).
- Un relleno liso de pantalla completa no gira; líneas, triángulos y sprites, sí.

**`occlusion.h`** recorre los sprites del último al primero en una rejilla de 16 × 16 y omite las celdas vacías o tapadas por algo opaco.

| Modo | Para qué | Funciones |
|---|---|---|
| Grupos | Jefes. Los sprites grandes seguidos esperan juntos | Automático desde `gu_world_begin(false)` |
| Grupo retenido | Fondo de muchos trozos pequeños | `gu_group_hold(true/false)` o `gu_hold_group` |
| Capas | Decorado fijo de un run and gun | `gu_layers_begin / mark / solve / draw` |
| Horneado | Piezas fijas giradas | `gu_bake_*`, al cargar |

Límites: 128 elementos por grupo, 4.096 píxeles para que un sprite merezca esperar, y hasta 4 pequeños intercalados sin romperlo.

Para que funcione:

- La hoja necesita su registro en `cover*.bin`. Sin él se pinta entera y no tapa a nadie. **Djimmi no tiene ninguno.**
- Solo tapa lo opaco: alfa ≥ 252, color sin transparencia y mezcla normal.
- **Si cambias una hoja y no rehaces `cover*.bin`, pierdes el recorte sin ningún error.** El hash de la paleta no coincide y la hoja se pinta entera. Pasó el 28 de diciembre: durante unos minutos `builds/psp/assets` tuvo un `cover.bin` anterior a los fondos nativos y los cinco jefes de la isla 1 pintaban entre 32 y 42 % más [sim]. Ya se regeneró.
- Compruébalo siempre con `python platforms/psp/pack_cover.py --revisar`. Debe decir `igual` en los cinco archivos.

Otras reglas:

- **Descarta antes de enlazar.** Un sprite fuera de pantalla no debe pedir su hoja. En decorado fijo, calcula una vez el rango de cámara en que se ve (`prepare_decor_ranges`).
- Los sprites anchos van en **tiras de 64 px**. Medido: 64 y 128 empatan, 32 y 16 empeoran, 512 hunde el rendimiento (60 FPS frente a 200) [consola].
- Fondo opaco → `SDL_BLENDMODE_NONE`.
- Evita capas transparentes a pantalla completa. Cada una es una pantalla más. La única fija es el grano de película.
- **El grano de película: 127 imágenes en una sola pasada** (`film_grain.h`, `pack_film_grain.py`). Tal cual serían dos pasadas, multiplicar y sumar, y 33 MB de hojas. Se separó por lo que es cada parte:
  - La viñeta es suave: va en el alfa de una rejilla de 9×9 vértices, con dos formas y dos pesos por cuadro.
  - El grano es ruido sin relación entre cuadros: basta un trozo de 256×128 en T4 (16 KB), leído desde otro sitio y en otro sentido en cada una de las 16 piezas de la pantalla. Cada pieza ocupa 4 KB, así que cabe en la caché de textura.
  - Motas, pelos y rayones sí se reconocen: 22 recortes por cuadro de media (54 como mucho), de 16×16 o menos, en otra hoja T4 de 32 KB.
  - Las dos primeras se pintan juntas: `pantalla × alfa del vértice + textura`.
  - Va antes de `cache_idle` (`gu_draw(estado, true)`), para que el GE lo pinte mientras la CPU descomprime. Con pausa, resultados o el polen de Cagney, al final.
- **En 5-6-5, multiplicar toda la pantalla ensucia los colores.** El GE trunca al guardar: una viñeta sola tiñe los degradados y los deja en bandas. Dos cosas lo arreglan: el grano ya trae el tramado sumado, y la pantalla se multiplica como mucho por 248/255, con lo que rojo y azul caen justo en un paso de 5 bits. El error medio queda en 0,3 de 255 en rojo y 0,1 en verde. Se ve en el simulador con `PANTALLA565=1`.
- Un efecto que en PC es otra pasada puede ser color por vértice o paleta en PSP. Dos ejemplos de la isla 1: el destello de golpe (mezcla Screen) repinta la paleta (`hit_screen.h`), y los rayos de luz de Goopy son la máscara con los colores de una rejilla (`light_rays.h`).
- **Una silueta en diagonal deja vacía casi toda su caja, y el GE la cobra igual.** Pintar solo las celdas con algo bajó los cinco rayos de Goopy de 2,3 a 1,4 pantallas.
- **Una mancha de un solo color no necesita hoja.** Las líneas de velocidad y los destellos blancos de los súpers ocupan hasta tres pantallas: como textura eran ocho hojas; en triángulos (`pack_shapes.py`, `super_shapes.h`) son 80 KB, con el borde suave en el color de los vértices.
- El destello de golpe dibuja el sprite dos veces: cuidado en sprites enormes.
- Los ángulos repetidos se guardan (32 últimos, valor exacto). No aproximes ángulos para «ahorrar».
- Vídeo a pantalla completa: `film.h` (T8) o `dune_film.h` (DXT, 1,4 MB/s de tarjeta).

## 10. Lógica en Rust

El núcleo es el mismo en todas las plataformas y lo vigilan las trazas de Steam. **Un cambio de rendimiento aquí debe dar el mismo resultado bit a bit.**

- Solo `f32`. La FPU de la PSP no hace `f64` por hardware.
- Sin memoria dinámica: arreglos de tamaño fijo por tipo de objeto.
- **Filtra antes de calcular.** En el bosque, agrupar las zonas por tramos de 256 unidades y filtrar por X antes de interpolar bajó la lógica de 33,6 a 30,3 s en la misma toma a 66 MHz [consola].
- **Conserva el orden de los candidatos.** Cuando dos colisiones empatan, el orden decide.
- No copies el estado del nivel en cada paso; separa lo que cambia de lo que no.
- Reutiliza dentro del paso lo que consultan varias balas (Spread).
- Las vistas (`*_view`) se piden una vez por cuadro. Guarda la dibujada y léela con `*_drawn()`, como `wally_drawn()`.
- Verifica con `cargo test --release` en `core/`, incluido `golden_master`.

## 11. Audio

- Mezcla a 22.050 Hz en su propio hilo, 12 voces. La música se lee del WAV en otro hilo: 88 KB/s.
- El banco del jefe (`fight<N>.bin`) va entero al montón.
- **Usa IMA ADPCM** (`build_ima`, `build_plane_boss`, `build_run_gun` en `pack_sfx.py`): un cuarto de la memoria. Beppi, la Baronesa y Grim siguen en PCM (sección 17).
- Recorta el silencio final y usa una sola toma por sonido si falta sitio.
- Un evento suena **una vez**. Si un aviso se queda encendido varios cuadros, el sonido se repite: la abeja disparó el mismo 576 veces en una pelea.
- `music_ramp_pitch` cambia el tono de la música poco a poco (los súpers II y III). Remuestrea en el mezclador, como el polen de Cagney, y lee la tarjeta hasta 1,8 veces más rápido.
- Los bucles se cortan al pausar, perder y salir (`silence_fight_loops`).
- Lo de resultados se precarga durante el K.O. (`audio_preload.h`). Abrir esos 11 archivos al entrar congelaba 2,1 s.

## 12. Tarjeta de memoria

- **El coste está en abrir**, no solo en leer: la FAT recorre la carpeta. `assets/` ya pasa de 2.000 entradas.
- Muchos archivos pequeños → uno solo que queda abierto.
- Una lectura asíncrona a la vez por descriptor. `SheetStore` abre el suyo; el banco conserva otro.
- Dos flujos continuos a la vez compiten: el desierto de Djimmi ya usa 1,4 MB/s.
- En combate, nada de `fopen`, `load_sprite` de algo nuevo ni escribir registros. Los CSV se escriben al salir.
- Cuida las pantallas de carga: ahí sí se puede esperar (`wait=true`).
- **Un archivo de 3 KB cuesta casi lo mismo que uno de 257 KB.** Con los datos de la consola: a 333 MHz, unos 70 ms por abrir más unos 20 por leer 257 KB; a 99 MHz, unos 140 más 45. Junta lo pequeño.

### Archivos viejos en la tarjeta

- `tools/deploy_psp.py` copia lo nuevo con `robocopy /E`, sin borrar nada en el destino [código]. Las hojas que ya no existen en `builds/psp/assets` se quedan en la PSP, llenan la carpeta y encarecen cada apertura. En una revisión de Gemini del 28 de diciembre se contaron 283.
- Un archivo opcional viejo también puede cambiar lo que se dibuja (por ejemplo `isle_detail_*.bin`).
- **[propuesta]** Que `deploy_psp.py` compare contra `builds/psp/assets`, muestre la lista de sobrantes y los borre solo con confirmación y solo dentro de `assets/`. Nunca `isla1.*`, `buttons.*`, `00_LOGS/`, `*.csv` ni los `EBOOT-pre-*.bak`.
- Mientras tanto, para una medición limpia, instala en una carpeta nueva.

## 13. Estabilidad

### Suspensión

La memoria volátil se pierde. `stale_bank()` lo detecta por época y ninguna franja se da por buena si cambió a media copia. Al despertar en una pelea **se abandona el nivel y se vuelve al mapa**; no se intenta reconstruir.

- Nunca guardes ahí algo que no se pueda volver a leer.
- Si `sceKernelVolatileMemTryLock` falla, el nivel debe seguir (más lento), no romperse.
- Tras despertar, reabre archivos y reintenta (`game_io_retry_epoch`).
- La VRAM también se pierde. Lo que viva ahí fijo hay que volver a cargarlo (`gu_wake_film_grain`) y no pintarlo hasta entonces.

### Frontera Rust ↔ C++

- Rust usa O32 y C++ usa EABI: **los `float` como argumento van en registros distintos**. Pasa estructuras por puntero. Si no hay remedio, añade un puente en `psp_core_bridge.S` o `island_ffi.S`.
- Máximo **4 argumentos** por función.
- Si cambia una estructura, recompila núcleo y C++ juntos y actualiza `shared/ffi_core.h`.
- No quites los `--redefine-sym` del `Makefile`: evitan mezclar las dos bibliotecas matemáticas.

### Excepciones de la FPU

En la consola una operación inválida de `float` (comparar con un NaN) detiene el juego: pasó en Treetop Trouble el 18 de diciembre [consola]. El desborde y la división entre cero hay que tratarlos igual. PC y las pruebas no avisan.

- No uses `f32::MAX` ni infinito como «no hay» en algo que otro código multiplica o convierte. Usa un valor finito y chico.
- No guardes el mejor valor como `Option<(f32, _)>` con `is_none_or(|b| d < b)`: el compilador compara con el hueco vacío antes de mirar si hay valor. Empieza en `f32::MAX` y lleva aparte el índice.

### Vida del nivel

- Todo lo que abre `load` lo cierra `close`, y `close` está en `close_loop_film()`. Olvidarlo deja memoria tomada para el siguiente nivel.
- Prueba **entrar, perder, reintentar, ganar y entrar a otro nivel**. Muchos fallos solo salen en el segundo.
- `forget_sheets` libera los descriptores de `art.isle2` y `art.isle2_bg`. Si guardas hojas de jefe en otro sitio, no se liberan.
- Llama a `cache_lazy(false)` antes de preparar hojas enteras en una pantalla de carga.

### Fallar bien

- Falta un archivo opcional → se dibuja peor o más lento, nunca se cierra.
- Falta uno obligatorio → `io_report(...)` y `++cache_errors`. Si no hay tabla, no se dibuja el nivel (`if(wally_art::frames)`).
- Los registros van a `00_LOGS/`: `arranque.log` (memoria y bancos), `ultimo.log` (errores) y `estado.txt`.

### Compilación

- `Makefile`, `pack.py`, `run.sh` y `stage_isle.py` con finales **LF**.
- Limpia `RUSTFLAGS` al pasar de PSP a PC.
- `python tools/release_check.py --test` antes de entregar. **Su mínimo de 1.800 KB no basta para todos los niveles** (sección 14).

## 14. Estado de cada nivel

**[sim]**, commits indicados al principio de la guía, dificultad Normal, hasta 9.000 cuadros con piloto automático. Se fijó el mayor hueco según la sección 4: Casual 1.561 KB, Dev 1.413 KB (la isla 3, con 1.527 y 1.378).

- **Pantallas:** pantallas completas pintadas por cuadro, media y máximo.
- **En vivo:** franjas que no estaban listas al dibujar, en toda la pelea.
- **De tarjeta:** de esas, las que hubo que leer de forma síncrona. **Debe ser 0.**

### Isla 2

| Nivel | Modelo | Hojas propias | Pantallas | En vivo Cuphead / Mugman | De tarjeta Casual / Dev | Libre estimado para llegar a 0 |
|---|---|---:|---:|---:|---:|---:|
| Beppi | B | 64 (3,7 MB) | 5,03 / 6,58 | 48 / 162 | **21 / 27** | ~2.600 KB |
| Baronesa | C | 84 (6,5 MB) | 3,82 / 4,75 | 53 / 381 | 0 / 0 | cumple |
| Djimmi | D | 157 (8,0 MB) | 2,29 / 3,85 | **551** / 551 | **546 / 546** | ~2.420 KB |
| Wally | C | 60 (4,9 MB) | 2,51 / 3,69 | 0 / 0 | 0 / 0 | cumple |
| Grim | C | 84 (7,5 MB) | 4,04 / 6,62 | 81 / 364 | **13 / 55** | ~2.300 KB |
| Funfair Fever | C | 59 (4,2 MB) | 2,52 / 3,50 | 24 / 387 | 0 / 0 | cumple |
| Funhouse Frazzle (29 dic, con trazas de Steam) | C | 58 (4,8 MB) | 3,45 / 5,46 | 169 / 204 | 0 / 0 | cumple; con ~1.270 KB de hueco ya lee |

Con Mugman, la Baronesa lee además 12 franjas de la tarjeta en Casual.

**Consola:** de la isla 2 solo hay registro de Beppi, del 24 de diciembre: 65,58 FPS libres en 22.625 cuadros, ninguno de más de 50 ms y 0 bytes leídos en combate. Aquel EBOOT dejaba 2.627 KB libres estimados. **El actual deja 2.089 KB, y por eso el simulador ya ve lecturas que entonces no existían.** Para los demás, la bitácora solo recoge pruebas en PPSSPP y en el simulador.

### Islas 1 y 3

| Nivel | Pantallas | En vivo Cuphead / Mugman | De tarjeta Casual / Dev |
|---|---:|---:|---:|
| Verduras | 3,91 / 4,68 | 111 / 170 | 0 / 0 |
| Goopy | 4,09 / 4,88 | 23 / 31 | 0 / 0 |
| Ranas | 3,09 / 3,92 | 1.403 / 3.081 | **770 / 947** |
| Cagney | 3,21 / 4,12 | 2.438 / 4.155 | **433 / 560** |
| Hilda | 3,82 / 7,04 | 3.742 / 3.968 | **2.201 / 2.935** |
| Forest Follies | 3,57 / 4,46 | 219 / 347 | **67 / 61** |
| Treetop Trouble | 2,71 / 5,57 | 145 / **20.345** | 0 / 0 |
| Rumor Honeybottoms | 4,36 / 5,59 | 1.812 / 4.021 | **727 / 964** |
| Captain Brineybeard | 3,37 / 4,74 | 676 / 2.196 | 8 / 53 |
| Werner Werman | 2,59 / 3,48 | 21 / 208 | 0 / 0 |
| Dr. Kahl | 4,62 / 5,84 | 69 / 61 | 0 / 0 |
| Sally Stageplay | 2,77 / 4,62 | 11 / 32 | 0 / 0 |
| Cala Maria | 3,96 / 6,13 | 45 / 43 | 12 / 12 |
| Phantom Express | 3,67 / 5,42 | 5 / 153 | 0 / 0 |
| Rugged Ridge | 3,98 / 4,92 | 24 / 37 | 0 / 0 |
| Rey Dado, tablero (30 dic) | 3,65 / 4,99 | 43 / 81 | 0 / 0 |
| Rey Dado, pelea final (30 dic) | 3,94 / 5,11 | 33 / 40 | 0 / 0 |
| Tipsy Troop (30 dic) | 4,65 / 6,85 | 19 / 29 | 0 / 0 |
| Chips Bettigan (30 dic) | 3,10 / 4,01 | 7 / 7 | 0 / 0 |
| Mr. Wheezy (31 dic) | 4,15 / 5,59 | 17 / 26 | 0 / 0 |
| Pip and Dot (31 dic) | 4,54 / 6,00 | 11 / 11 | 0 / 0 |
| Hopus Pocus (31 dic) | 3,64 / 4,71 | 11 / 12 | 0 / 0 |
| Phear Lap (31 dic) | 4,42 / 5,60 | 4 / 4 | 0 / 0 |
| Pirouletta (31 dic) | 2,53 / 3,47 | 11 / 11 | 0 / 0 |
| Mangosteen (31 dic) | 2,21 / 3,28 | 11 / 15 | 0 / 0 |
| Mr. Chimes (31 dic) | 2,83 / 4,09 | 0 / 0 | 0 / 0 |

Rey Dado: modelo C, 83 hojas (5,6 MB comprimidas). `store` se guía por la casilla que viene (`look`): el tablero lleva la boca **o** la pelea, nunca las dos. El fondo está fijo, así que su rejilla va en el pivote y la cámara se redondea al píxel. El negro de la boca se pinta sin textura.

Tipsy Troop: 22 hojas (3,5 MB comprimidas), todas residentes. Al pasar del tablero a un minijefe solo se recargan las hojas y el sonido del nivel.

Chips Bettigan: 20 hojas (1,5 MB comprimidas), todas residentes. Ocho son de humo, a la mitad del tamaño nativo y en pasos de 4 por color: a tamaño nativo serían unas 27 hojas y no caben en la caché. Los dos jugadores del fondo van en hojas distintas: en una sola faltaban colores y los trajes salían grises.

Mr. Wheezy: 29 hojas (2,3 MB comprimidas), todas residentes en RAM; `plan` elige las que van a la caché. Los tres fuegos comparten reloj y sitio, así que cada cuadro se guarda sin lo que tapan el fuego de delante y los ceniceros: de 10 hojas a 7. Sirve para cualquier capa animada que siempre se vea detrás de los mismos cuadros.

Pip and Dot: 21 hojas (1,6 MB comprimidas), todas residentes. Cinco capas corren y se repiten, y su largo no da texeles enteros (1.260 unidades son 472,5): cada una se guarda con el principio de la copia siguiente al final y cada copia cae en su píxel. Así se pisan un píxel, siempre con el mismo dibujo, y no hay raya ni borrón. El dibujo usa el largo real, no el de la hoja.

Hopus Pocus: 20 hojas (1,5 MB comprimidas), todas residentes. Las capas con `ParallaxLayer` se mueven con la cámara **más** su proporción: al recortar lo que nunca se ve hay que dejar ese margen o asoma el fondo en la orilla.

Pirouletta: 16 hojas (1,6 MB comprimidas), todas residentes. **Lo que casi siempre se ve a otra escala se guarda ya a esa escala** (sus fichas esperan a 0,83): se dibuja a 1, cae en la rejilla y no se emborrona. Las manos del fondo se mecen a unos 6 píxeles por segundo: esas no se ajustan al píxel, porque irían a saltos.

Mangosteen: 19 hojas (1,4 MB comprimidas), todas residentes. Es el minijefe que menos pinta. **Un destello de `mat_boss_screen_NN` no pide otra pasada:** si el jefe es opaco, basta dibujarlo una vez con la paleta de `hit_screen::TONES` puesta. **No hay recorte por rectángulo del GE:** para ver algo por un hueco, corta el trozo y su origen a la vez en unidades enteras (`peep` de `render_dice_eightball.cpp`). Lo oscuro y suave (primer plano) va en su hoja: junto a colores vivos, la paleta lo deja en bandas.

Phear Lap: 34 hojas suyas y del avión (2,7 MB comprimidas; con lo común, 3,5), todas residentes en RAM; `plan` elige las que van a la caché. Es de avión: no carga a Cuphead a pie ni sus armas. Tres cosas que sirven para Mr. Chimes:

- El avión sale de `pack_mermaid.plane(..., "dice_NAME")`. Sus tablas de clips son iguales a las de Cala Maria, así que la cabecera usa esas (`using mermaid_plane::main_clips`) y no repite unos 5 KB en el EBOOT.
- El sonido va con `build_plane_boss(..., palace_table)`: los avisos del minijefe y los del avión en un solo banco.
- **k-means deja lo opaco a 250 de 255** cuando lo mezcla con su orilla suave: la hoja se ve bien, pero no tapa a nadie (`occlusion.h` pide 252) y el negro sale gris. `firm` devuelve esas entradas a 255. Conviene mirarlo en cualquier hoja con siluetas desenfocadas (columna `op` de los `.txt` del simulador).

Mr. Chimes: 29 hojas suyas y del avión (2,3 MB comprimidas), todas residentes en RAM. Es de avión, como Phear Lap, y el único minijefe sin una franja en vivo, ni con un solo hueco LIVE: un cuadro usa 14 hojas como mucho y `plan` sigue al Animator del mono (de cada clip solo se puede pasar a uno o dos). **Un dibujo que PC centra (`Art::center`) no se puede centrar con las hojas de PSP:** vienen con papel de más a la izquierda y arriba para que el pivote caiga en un texel, y quedaría corrido. Se dibuja por su pivote (`at`). **Un bucle que se apaga a media pelea** (la grúa) hay que cortarlo a mano: `plane_fight.tick` solo recibe los que empiezan, así que los que acaban van en `stop`.

El Diablo no entró en esta tanda.

Goopy se volvió a medir el 28 de diciembre con los efectos de la lápida a tamaño real y nativos (`LIBRE=1998848`, 9.000 cuadros). Con las mismas opciones, antes: 4,08 / 4,85 pantallas y 35 / 40 franjas en vivo. Su banco pasa de 3,27 a 3,72 MB: quedan unos 460 KB de los 4 MB del modelo A.

Los cinco jefes de la isla 1 se volvieron a medir el 29 de diciembre, después de su auditoría de fidelidad (arte nuevo, paletas, tomas de sonido, rayos). Mismas opciones antes y después: 9.000 cuadros, `SEMILLA=1`, `LIBRE` de 2.054.144 (Casual) y 1.901.568 (Dev) y `MONTON` de 2.300.000 más el banco de sonido del jefe, que se parece más a hoy que el valor por defecto. No se comparan con la tabla de arriba, que usa otra RAM.

| Nivel (antes → después) | Pantallas, media / máximo | En vivo Cuphead / Mugman | De tarjeta Casual / Dev |
|---|---:|---:|---:|
| Verduras | 3,90 / 4,66 → 3,81 / 4,63 | 22 → 47 / 23 → 48 | 0 / 0 → 0 / 0 |
| Goopy | 4,11 / 5,14 → 4,29 / 5,43 | 12 → 12 / 13 → 13 | 0 / 0 → 0 / 0 |
| Ranas | 3,12 / 4,13 → 2,84 / 3,78 | 1.589 → 1.460 / 1.591 → 1.462 | **270 / 291** → 0 / 0 |
| Cagney | 3,17 / 4,12 → 2,97 / 4,00 | 645 → 644 / 649 → 648 | 0 / 0 → 0 / 0 |
| Hilda | 3,93 / 7,29 → 3,83 / 7,25 | 1.002 → 1.005 / 1.002 → 1.005 | **49 / 49** → 4 / 18 |

- **Ranas:** `store` soltaba las hojas de los puños y las luciérnagas al acercarse el cambio de fase, con puños todavía en pantalla, y las del ventilador en cuanto empezaba la fase 3, con el ventilador soplando. Ahora el acto cambia cuando sale la máquina, y lo que queda de la fase anterior (`left`) va por delante. Con otras semillas aún salen hasta 14 franjas de tarjeta en 7.000 cuadros; antes, hasta 485.
- **Hilda:** con poca vida se pedía la Luna antes que la constelación en curso, y Tauro no se pedía. Ahora la que está en pantalla va primero.

**Todas las tablas de esta sección son sin el grano de película: súmale una pantalla a cada cifra.** Medido el 29 de diciembre con las mismas opciones, sin y con grano (6.000 cuadros, `SEMILLA=3`, `LIBRE=2048000`) [sim]. Las franjas en vivo, las lecturas de tarjeta y los huecos LIVE no cambian en ninguno.

| Nivel | Pantallas sin grano, media / máximo | Con grano |
|---|---:|---:|
| Verduras | 3,78 / 4,64 | 4,78 / 5,64 |
| Goopy | 4,25 / 5,41 | 5,25 / 6,42 |
| Ranas | 2,85 / 3,81 | 3,86 / 4,82 |
| Cagney | 2,99 / 4,21 | 4,00 / 5,21 |
| Hilda | 3,81 / 7,61 | 4,81 / 8,61 |
| Grim | 4,01 / 7,08 | 5,01 / 8,08 |
| Perilous Piers | 2,63 / 3,47 | 3,64 / 4,48 |

A ~1,6 ms por pantalla, los picos de Hilda y Grim piden unos 13 a 14 ms de GE de los 16,7. Es lo primero que hay que mirar en consola: la edición Dev apaga el grano en los ajustes PSP para comparar.

Forest Follies y Treetop Trouble se midieron en `4215964`, ya agrupados por zona. La historia completa está en la sección 20.

**Qué cambió con los fondos nativos (`60580e6` → `1cf24dd`)** [sim, Casual, Cuphead]. Se pinta menos, pero se lee más de la tarjeta: las hojas nuevas compiten por la misma memoria.

| Nivel | Pantallas (media) | Franjas de tarjeta |
|---|---:|---:|
| Verduras | 4,60 → 3,91 | 0 → 0 |
| Goopy | 4,25 → 4,09 | 0 → 0 |
| Ranas | 4,03 → 3,09 | 330 → 770 |
| Cagney | 3,38 → 3,21 | 269 → 433 |
| Hilda | 3,82 → 3,82 | 1.349 → 2.447 |

Es el caso a recordar al pulir la isla 2: **más nitidez no cuesta GE, cuesta memoria**. Hay que ajustar `store` y `plan` en el mismo cambio.

### Qué enseña la tabla

- Wally, Sally y el Phantom Express muestran que el modelo C llega a casi cero cuando `store` y `plan` están bien hechos.
- Cagney e Hilda usan el modelo C **sin una lista `plan` completa**: solo predicen la pose siguiente. De ahí sus miles de franjas en vivo.
- Mugman empeora los niveles a pie: sus hojas van en un banco aparte y ocupan 4 huecos. **Prueba siempre con los dos.** Treetop Trouble pasa de 145 a 20.345 franjas en vivo.

## 15. Cómo medir y cuándo aceptar un cambio

### Escalera de pruebas

| Paso | Herramienta | Qué demuestra | Qué no |
|---|---|---|---|
| 1 | `cargo test --release` | Que la lógica no cambió | Nada de rendimiento |
| 2 | `tools/psp_cache_test/run.sh` | Que las filas descomprimidas son correctas | — |
| 3 | `tools/psp_ge_sim/run.sh` | Píxeles, fallos, lecturas, imagen con y sin recorte | FPS, tiempo real del GE |
| 4 | PPSSPP con memoria de PSP-1000 | Que el EBOOT arranca y completa el ciclo | GE y tarjeta reales |
| 5 | **PSP-1000 con la edición Dev** | FPS, tirones, memoria real | — |

### Simulador

```bash
# carpeta_psp contiene assets/ como en la tarjeta. Modo 1: recorre todas las fases.
LIBRE=1598464 bash tools/psp_ge_sim/run.sh carpeta_psp 16 9000 30 salida 1
```

- **`LIBRE` es obligatorio para creerle.** Son bytes de mayor hueco: `(libre estimado − 528) × 1024`. Por defecto usa 2.707.968, más de lo que hay hoy, y esconde las lecturas.
- `FALLOS=archivo`: hojas y franjas en vivo por cuadro. `TARDE=1`: qué hoja faltó y si vino de la tarjeta.
- `MEMO=1`: reservas de memoria. Si falta `gu_cover`, el recorte no se cargó.
- `COMPARA=1 EXACTO=1`: la imagen con y sin recorte debe ser la misma.
- `POSES=1`: el jugador pasa por el dash, agacharse, girar, apuntar a los ocho lados y el parry. Al acabar, el simulador dice cuántos huecos LIVE hubo.
- `MUGMAN=1`, `SUPER=1`, `BOMBAS=1`, `DIFICULTAD=0..2`, `SEMILLA=n`.
- `SINGRANO=1` quita el grano de película (`COMPARA=1` también). `PANTALLA565=1` redondea la pantalla a 5-6-5 como la consola; sin eso las fotos salen a 8 bits y no se ve el tramado.
- `RAPIDO=1` reutiliza la última compilación.
- `FRENTE=1` prueba título, mapa y menús (sección 22).

### Consola (edición Dev)

`L + R + START` abre los ajustes: límite de 60, CPU, recorte, tercer búfer, fondos lejanos. Al salir del nivel se escriben:

| Archivo | Mira |
|---|---|
| `perf-resumen.csv` | `max_us`, `over_25ms`, `tex_bytes` (0 en `combate`), `errors`, `free_min_kb` |
| `bands-gu.csv` | `need` (en vivo), `card` (de tarjeta), `cost_us`. **No está en `main`**: viene de `ajustes-dev.patch` |
| `perf-gu.csv` | Detalle de los cuadros lentos |
| `00_LOGS/arranque.log` | `ready free/largest`, `clown extra RAM=`, `djimmi need=… all=…` |

En `arranque.log`, para Djimmi **`all=1` es lo correcto**. Con `all=0` está leyendo la tarjeta en la pelea.

### Criterios de aceptación

| Medida | Objetivo |
|---|---|
| Franjas de tarjeta en combate | 0, con Cuphead y Mugman, en Casual y Dev |
| Errores de textura | 0 |
| Franjas en vivo en un cuadro | 4 o menos con Cuphead; 8 o menos con Mugman |
| Pantallas por cuadro | 5 o menos de media, 7 o menos de máximo |
| Hojas distintas en un cuadro | 20 o menos de media; nunca más que los huecos |
| Cuadros de 25 ms o más a 333 MHz, límite de 60 | 0 en consola |
| Lo mismo a 100 MHz | Menos del 1 %. Se busca, no bloquea |
| Resolución | 1 texel por píxel, o excepción anotada |
| Imagen con y sin recorte | Igual con `EXACTO=1` |
| `pack_cover.py --revisar` y `pack_bands.py --revisar` | Sin diferencias |
| Libre estimado | No baja; si baja, se justifica |
| Ciclo | Entrar, perder, reintentar, ganar, otro nivel, suspender |

Son objetivos internos, no leyes físicas. Si no se cumplen, escribe por qué.

### Comparar bien

Mismo recorrido, mismos bancos, misma frecuencia, un cambio a la vez. Guarda el antes y el después. Si el promedio mejora y el peor cuadro empeora, **no es una mejora**.

## 16. Pulir los gráficos de la isla 2 sin romper el rendimiento

A estos niveles les faltan detalles visuales. Antes de añadir uno, pregúntate:

0. ¿Está a resolución nativa, sin faltar ni sobrar? (sección 5)
1. ¿Se puede hacer con lo que ya hay? Color por vértice, paleta repintada, escala, espejo.
2. ¿Cuántas hojas nuevas son y **en qué momento** se ven? Van al grupo de ese momento.
3. ¿Caben en ese momento? Suma lo que `store` pide entonces y compáralo con el útil de la sección 6.
4. ¿Cuánta pantalla cubre? Si es transparente y grande, cuenta como pantalla extra.
5. ¿Hay que anticiparlo? Añádelo a `store` **y** a `plan`.
6. ¿Está en `cover*.bin`? Rehaz con `pack.py` y comprueba con `pack_cover.py --revisar`.

### Ficha por nivel

**Beppi.** Es el que más pinta de media (5,03): no hay margen para capas nuevas. Sus lecturas son hojas comunes que se quedan en la cola (letreros `ui_atlas`, armas 2 y 3). Primero pasarlo al modelo C; después, pulir.

**Baronesa.** Margen de dibujo de alrededor de una pantalla. La memoria está justa en la transformación (unas 40 hojas en 6 segundos): lo nuevo ahí debe ir por tramos. Con Mugman hubo un cuadro con 18 franjas.

**Djimmi.** Le sobra dibujo (2,29) y le falta memoria. Hoy el turno del sarcófago y del gigante no cabe, y lo fijo tampoco se carga. **No añadas hojas hasta resolver la deuda 1.** No tiene máscaras de recorte.

**Wally.** El mejor modelo a copiar: tabla fuera del EBOOT, `nearly()`, súper anticipada, cero franjas tarde. Tiene margen de dibujo y algo de memoria.

**Grim.** Justo en todo: 7,5 MB de hojas y picos de 6,62 pantallas al anochecer y en la tercera fase. Ahí, sustituye en vez de sumar. Reutiliza `palette_tone.h` para variantes de color.

**Funfair Fever.** Margen de dibujo amplio. Es el modelo a copiar para run and guns (sección 20). Lo nuevo debe declarar su zona real; marcarlo en todas ocupa RAM todo el nivel. Los degradados suaves, en hojas aparte.

**Funhouse Frazzle.** En el simulador cumple salvo unos pocos cuadros con más de 4 franjas en vivo; falta la consola. Lo justo está en la primera pared (zonas 10 a 14, hasta 40 hojas) y en el final (42 a 48, hasta 36): ahí sustituye, no sumes. Las bandas no son sprites: salen de `belt_quads`.

## 17. Deudas conocidas, por prioridad

Las causas están comprobadas en código, simulador o consola. Las soluciones son **[propuesta]**.

1. **Djimmi no carga sus fases en RAM.** Necesita ~2.420 KB libres estimados y hay 2.089. `phase_open` deja entonces `extra=0`, `all` queda en falso y ni lo fijo ni el segundo turno se cargan: 546 franjas de tarjeta por pelea y hasta 12 franjas tarde en un cuadro (a ~4 ms por lectura, un tirón de unos 50 ms). *Opciones:* pasarlo al modelo C; o que `phase_open` cargue al menos lo que cabe en los 4 MB.
2. **Beppi depende de una cola que ya no cabe.** *Opción:* añadir `clown` a `streamed_bank` y a `STREAMED` de `pack_bands.py`, y darle un `store`.
3. **Grim se queda corto** por unos 200 KB en Casual y 350 en Dev. Se alivia con los puntos 4 y 5.
4. **Tablas dentro del EBOOT.** Grim (77 KB), Baronesa (68), abeja (65) y Beppi (26) suman ~236 KB que pagan todos los niveles. *Opción:* `.tab` con `StageTable`, como Wally.
5. **Audio en PCM.** Beppi (2,4 MB), Baronesa (2,6) y Grim (2,4). En IMA serían ~0,6 MB cada uno. Libera montón, que da más huecos de caché; si además se baja el montón, da RAM contigua.
6. **`release_check.py` acepta 1.800 KB**, por debajo de lo que piden Beppi, Djimmi y Grim. Tampoco exige `cover_isle4.bin` ni detecta un `cover*.bin` viejo. *Opción:* mínimo por nivel y llamar a `pack_cover.py --revisar`.
7. **El simulador usa más RAM de la real** por defecto (sección 15).
8. **Hilda, Ranas, Cagney y la abeja** necesitan mejores listas `store` y `plan`. Hilda es la peor de los niveles medidos: hasta 14 franjas tarde en un cuadro con Cuphead y 21 con Mugman. En `60580e6`, Hilda y Ranas seguían leyendo la tarjeta aun con 3.800 KB libres: es un problema de lista, no solo de RAM. **El 29 de diciembre se rehicieron las `store` de las dos** y casi no leen (sección 14); siguen con más de mil franjas en vivo.
9. **~65 KB de código de depuración de C++** (*demangler* y *unwinder*) viajan en el EBOOT aunque se compila sin excepciones. *Opción:* un `__verbose_terminate_handler` propio. Hay que comprobar que enlaza. **Ya no aplica:** el EBOOT del 30 de diciembre no trae ninguno de los dos (sus símbolos, revisados el 31).
10. **Djimmi no tiene máscaras de recorte.** Con 2,29 pantallas de media no urge.
11. **Treetop Trouble con Mugman aún tira de la caché, y Forest Follies lee 67 franjas de la tarjeta** (sección 20). El resto se resolvió en `4215964`.
12. ~~La tarjeta de nivel, los personajes y los contratos congelan el mapa.~~ **Resuelto el 28 de diciembre** (sección 22). Falta medirlo en consola.
13. **Cuphead está por debajo de la resolución nativa y Mugman por encima** (sección 5).
14. **La tarjeta acumula hojas viejas** (sección 12).
15. ~~El título se traba y el libro sale borroso.~~ **Resuelto el 28 de diciembre** (sección 22). Falta medirlo en consola.

### Orden de ataque

Partió de una propuesta de Gemini; las cuentas se comprobaron en el simulador.

**Oleada 0: lo que se nota ya y es barato.** Deudas 11 y 12. Hecha, salvo lo que queda de la 11.

**Oleada 1: RAM para todos.** Deudas 4, 9 y 5.

| Paso | Libre estimado en Casual | Qué arregla |
|---|---:|---|
| Hoy | 2.089 | — |
| 4 y 9 hechas (~300 KB) | ~2.390 | Grim: 0 lecturas |
| Además, bajar `PSP_HEAP_SIZE_KB` 30 KB o más | ≥ 2.420 | Djimmi: 546 → 0 lecturas |

- Djimmi no mejora poco a poco: con 2.400 KB sigue en 546 lecturas y con 2.420 baja a 0.
- **El audio en IMA (deuda 5) por sí solo no da RAM contigua**: libera montón, y hay que bajar `PSP_HEAP_SIZE_KB` para convertirlo. Mide antes el pico del montón en el nivel que más usa.
- En Dev faltan otros ~150 KB. Un nivel también carga su propia tabla `.tab`, así que gana menos que los demás.

**Oleada 2: cero lecturas de tarjeta.** Deudas 2 y 8, y la 1 si la oleada 1 no bastó.

**Oleada 3: candados.** Deudas 6, 7 y 14, para que nada de esto vuelva.

La deuda 13 va aparte: cambia todos los niveles a pie y necesita la RAM de la oleada 1.

## 18. Portar un nivel nuevo

Condición previa (`AGENTS.md`): la lógica en Rust terminada y con sus trazas en verde, y el nivel dibujado en PC.

1. **Presupuesto.** Estima hojas por momento y elige modelo (sección 6). Reserva la RAM que crecerá el EBOOT.
2. **Núcleo.** Quita la guarda `ISLAS_2_3` solo de ese nivel (`levels/hooks.rs`, `levels/mod.rs`, `init/settings.rs`, `update.rs`, `weapons/loadout_step/mod.rs`).
3. **Hojas**, a resolución nativa. `pack_<nivel>.py` → `.gu`, `<nivel>_sheets.h` y `<nivel>.tab`.
4. **Bancos.** `pack.py` (`BOSS_PACKED`, `MUSIC`, llamada a `build`), `pack_devil_cache.py` (`BOSSES` y `pack(...)`), `pack_bands.py` (`LEVEL` y `STREAMED`). `pack_cover.py` usa esas mismas listas.
5. **Escenario.** `<nivel>_stage.h` con el patrón de la sección 7.
6. **Enganches en C++:**
   - `gu_world.cpp`: `#include`, `close_loop_film`, `warm_opening`, `gu_level`, `gu_draw` (dibujo y `anticipate`).
   - `gu_assets.cpp`: `streamed_bank` y `live_expand_level`.
   - `ffi_psp.h`: `isle2_boss` y, si toca, `run_and_gun` o `plane_boss`.
   - `main.cpp`: `fights`, `listed`, y `run_gun` o `in_plane`.
   - `Makefile`: `DRAW`.
   - `diagnostic.cpp`: `levels`, si el número de nivel supera el último.
7. **Audio.** `pack_sfx.py` en IMA y `fight_audio.cpp`.
8. **Pantallas.** Derrota con sus caras y frases, resultados, mapa.
9. **Herramientas.** `psp_ge_sim` (`run.sh` y `host.cpp`), `psp_cache_test` y `REQUIRED_PSP_ASSETS`.
10. **Pruebas** de la sección 15, con los dos personajes y las tres dificultades.
11. **Documentos.** `MAPA.md`, `BITACORA_IA.md` y la tabla de la sección 14.

## 19. Ya se probó y no funcionó

| Idea | Resultado |
|---|---|
| Guardar los bancos LZ4 en huecos de caché | El bosque pasó de 410 a 9.423 fallos [consola] |
| Media Engine para descomprimir | 39 a 47 % más rápido aislado; en el árbol, 91,15 → 90,43 FPS [consola] |
| Anotar todo el cuadro y mandarlo al final | Recorta igual, pero retrasa el GE ~4 ms |
| Recortar un cuadro sí y otro no | Deja huecos: las capas se mueven a distinta velocidad |
| Tiras de 512 px | 60 FPS frente a 200 [consola] |
| Franjas que dependen de la anterior | El prefijo medio era el 60 % de la hoja |
| Un solo paso de lógica por cuadro tras un retraso | El juego se ralentiza |
| Mover lógica del cuadro siguiente a la espera del GE | Añade retardo al control |
| Más prioridad a una sola hoja del árbol | Bajó un pico y subió el número de tirones [consola] |
| Preparar hojas solo cuando se piden (Beppi) | 86 franjas en vivo; con lista por fase, 17 [sim] |
| Preparar toda la transformación de una vez (Baronesa) | Las hojas se desalojaban entre ellas |
| Pedir la súper al lanzarla (Wally) | 3 a 6 lecturas de tarjeta en plena pelea [sim] |
| Súper lista solo con la barra llena (Cala Maria) | Sacaba de RAM hojas de la pelea |
| Precargar todas las goteras y la miel a 24 por segundo (abeja) | 494 lecturas [sim] |
| Anticipar dos hojas por clip (Diablo) | 219 fallos frente a 177 [sim] |
| Achacar el tirón del bosque nativo al bloqueo de `queue_page` con `forestCache` | Quitando el bloqueo da exactamente las mismas franjas [sim] |
| Copias y rotaciones con VFPU | Sin ganancia demostrada; siguen como opción de prueba |

Si quieres reintentar algo de aquí, explica qué cambió desde entonces.

## 20. Run and guns

Cuatro niveles jugables en PSP: Forest Follies, Treetop Trouble, Funfair Fever y Rugged Ridge. Perilous Piers ya tiene hojas y escenario, sin probar en simulador ni consola. Funhouse Frazzle ya tiene hojas y pasó el simulador con cuatro trazas de Steam; falta la consola.

### En qué se diferencian de un jefe

- La cámara recorre miles de unidades: **el arte cambia por lugar**, no por fase.
- El zoom es 0,811, así que la escala nativa es **0,304**, no 3/8.
- Hay mucho decorado fijo: conviene resolver el recorte por capas (`gu_layers_*`).
- La lógica pesa más: decenas de enemigos y plataformas.
- Se puede volver atrás y reintentar desde el principio.

### El patrón que funciona

Copia `circus_stage.h` y `pack_circus.py`.

1. **Zonas** de 512 a 576 unidades. Cada hoja lleva una máscara de 64 bits con las zonas donde se ve: **tope, 64 zonas**.
2. **El empaquetador agrupa por zona.** Dos piezas que se ven en sitios lejanos no comparten hoja.
3. `store`: zona actual → siguiente → letreros → +2 → −1 → las lejanas mientras quepan. Al perder, también las cuatro primeras.
4. `plan`: la zona a la que va el jugador, 900 unidades por delante o 700 por detrás.
5. Los degradados suaves, en hojas aparte.
6. Enemigos y efectos: agrupados por la zona donde salen, no en un bloque común.

### La medida clave: hojas distintas por cuadro

Si un cuadro usa más hojas de las que hay en la caché, se desalojan entre ellas y ninguna anticipación lo arregla.

| Nivel | Hojas del decorado por zona | Hojas distintas por cuadro, media / máximo | Huecos | Franjas en vivo Cuphead / Mugman |
|---|---:|---:|---:|---:|
| Funfair Fever | 11 a 34 | 12 / 15 | 35 | 24 / 387 |
| Rugged Ridge | 14 a 30 | 14 / 17 | 35 | 24 / 37 |
| Forest Follies | — | 23 / 36 | 48 | 219 / 347 |
| Treetop Trouble | — | **30 / 37** | 39 | 145 / 20.345 |

[sim], Casual. Las hojas distintas se contaron con un añadido temporal en `resident()`; desde el 29 de diciembre `psp_ge_sim` las da en la columna `hojas` del CSV.

### Forest Follies y Treetop Trouble: qué pasó y cómo arreglarlo

En `3b342bb` pasaron a hojas nativas con `SheetStore`, y **un solo cuadro llegó a descomprimir 185 franjas con Cuphead y 209 con Mugman**. En `4215964` se arregló casi todo:

| Franjas en vivo, Cuphead / Mugman [sim] | `3b342bb` | `4215964` |
|---|---:|---:|
| Forest Follies | 4.703 / 32.961 | 219 / 347 |
| Treetop Trouble | 1.112 / 47.805 | 145 / 20.345 |

Las tres causas, para no repetirlas en otro nivel:

1. **La agrupación por zona se calculaba y no se usaba**: cada zona del bosque tocaba hasta 45 de sus 52 hojas.
2. **Sobraba resolución**: 3/8 sin multiplicar por el zoom.
3. **Los enemigos iban todos juntos**, sin zonas.

**Lo que falta.** Treetop Trouble sigue usando 30 hojas por cuadro con 39 huecos, y Mugman ocupa 4: por eso con él se desborda. Forest Follies lee 67 franjas de la tarjeta. La meta es la de Funfair Fever: 15 hojas por cuadro o menos.

### Ficha por nivel

- **Forest Follies.** Lógica de ~2,9 ms por paso a 99 MHz [consola]: filtra por X antes de calcular y no copies el estado. Antes del cambio iba a 60 FPS a 99 MHz [consola]; hay que volver a medirlo.
- **Treetop Trouble.** Además del patrón, carga primero las máscaras de las ventanas del tronco (`tree_window_load`). Pico de 5,57 pantallas. Con Mugman es el peor nivel medido en franjas.
- **Funfair Fever.** El modelo. Las zonas 35 a 41 suben a 30-34 hojas: es donde menos margen queda.
- **Rugged Ridge.** Igual, con zonas de 576. En el elevador no se avanza durante 25 segundos: no anticipes zonas ahí. Las zonas 19 y 20 llegan a 30 hojas.
- **Funhouse Frazzle.** Sale de `pack_funhouse.py` y `funhouse_stage.h`. Lo que en PC usa un lienzo se resuelve sin él: bandas con `gu_mapped_quads`, notas cortadas por filas (`bell_edge`) y Cuphead de cabeza con `SDL_Renderer::upside_down`.
- **Perilous Piers.** 57 hojas del nivel y 30 del mar; por zona de 512, de 10 a 29 sin contar el mar. Comprimido, la zona más cargada pide 2.913 KB con el mar incluido [medido al empaquetar, LZ4 de hoja entera]. Falta medir franjas, lecturas y FPS.
  - **El mar manda.** Son seis capas de 70 dibujos y todas van en el mismo cuadro a la vez. Empaquetado por cuadro y no por capa, cada cuadro toca una o dos hojas de cada grupo (el de lejos y el de los muelles) y la siguiente siempre se conoce: `HarbourStage::sea` la prepara 0,2 s antes.
  - El mar entero de la zona va en RAM (281 KB al principio, 1.079 desde la zona 14): da la vuelta en 2,9 s y no hay tiempo de traerlo por partes.
  - Pide unas diez hojas por segundo. A 100 MHz son unos 200 ms de CPU por segundo [propuesta, con los 20 ms por hoja de la sección 2]: es lo primero que hay que medir.

### Lista para dar por bueno un run and gun

- 20 hojas distintas o menos por cuadro, y 0 lecturas de tarjeta, con los dos personajes.
- Correr con dash de principio a fin, volver atrás, morir en medio y reintentar.
- Recorte igual con `EXACTO=1`.
- Lógica medida en consola a 333 y a 100 MHz.

## 21. Mapa y salas

### Cómo está hecho el mapa

| | Isla 1 | Islas 2 y 3 |
|---|---|---|
| Código | `worldmap.cpp`, `world1_native_sheets.h` | `worldmap2.cpp`, `isle_map.h` |
| Terreno | 6 hojas de base + 6 de capa superior | 4 y 9 hojas de base |
| Edificios, agua, puentes | 5 + 4 + 2 hojas | 8 y 9 hojas, con el agua dentro |
| Tablas | `w1_ent_nat.tab`, `w1_obs_nat.tab`, `w1_wat_nat.tab` | En `world2_map_atlas.h` y `world3_map_atlas.h` |

`pack_world1_native.py` es la referencia:

- **Cose el mapa entero, redúcelo a 1536 × 1024 y córtalo en 3 × 2 hojas.** Así no hay costuras de escala.
- **Cada hoja tiene su propia paleta**, y en un cielo o una pradera se vería el salto. La base opaca usa tramado Floyd-Steinberg para disimularlo. La capa superior, con transparencia, no lo lleva.
- El agua animada va en celdas de 224 × 224: 4 hojas en vez de 16.

### Inkwell Hell (30 dic)

`pack_world4_native.py`: 13 hojas con el terreno dentro (la isla 3 usa 18) y `w4_nat.tab` (18 KB, en RAM solo mientras se está ahí). Lo dibuja `draw_hell_step` en `worldmap2.cpp`.

- **Todo cae en un píxel entero.** La tabla va en píxeles de la consola, a 480/1280 por 272/720, desde el pivote redondeado de cada capa, y `snap_camera` pone la cámara en un píxel. Con la cámara alejada junto al casino (hasta 5,27 de 3,6 a pie) se dibuja con `SDL_Renderer::zoom` y ya no se redondea.
- **No se guarda lo que nunca se ve:** lo que tapa algo fijo de encima, la boca de la cueva, o queda fuera del alcance de la cámara. Se calcula con la orilla y el alejamiento de `world4_data.rs`. Si cambian, hay que volver a empaquetar.
- **Luces:** 48 y 39 cuadros de media pantalla. Son degradados: van a un texel cada 4 píxeles (error medio frente a nativo, 0,8 y 0,2 de 255). Los puntos del suelo van a tamaño nativo, recortados: el 96 % de su papel está vacío.
- **Paletas por material:** las rocas oscuras viraban a gris al compartir hoja con los edificios. Terreno, luces, edificios, rocas y banderas van aparte. Frente al arte de PC reducido, la diferencia media de la entrada es de 4 de 255 (la mayor de cada píxel).
- [sim] Caminando por todo el mapa: 3,4 pantallas de media y 4,2 de máximo sin grano (4,5 y 5,1 con él); isla 3, 1,8 y 1,9. **Es el mapa que más pinta**, por las luces: a 100 MHz conviene mirarlo. 0 lecturas con el mapa a la vista en 3.300 cuadros, con Cuphead y Mugman, `LENTA=2` y `LIBRE=1999872` y `1408000`. Falta la consola.
- Se mide con `FRENTE=1 INICIO=mapa4` (`PASO`, `PORTON=1`, `RUMBO`).

### Memoria del mapa

No usa la memoria volátil ni `SheetStore`: las hojas son archivos sueltos y viven en los 32 huecos de caché.

- `protect_map_page` fija el agua, los edificios y los obstáculos para que no se desalojen.
- En la isla 1, el terreno y lo que puede salir al pulsar un botón ocupan los 32 huecos. `live_expand_map` pide hasta 4 más al montón (30 dic); si no los hay, se pierde lo que menos urge. **No añadas otra hoja fija** contando con ellos.
- Sin esos huecos, con Mugman no caben todas. `map_load` carga primero lo que menos urge (el menú de equipo), que es lo que la caché suelta.
- `map_prefetch` trae de vuelta en segundo plano lo que falte, solo al llegar a una entrada o a un personaje y al cerrar un aviso.
- Precarga siempre la letra que se dibuja (`warm_title_font`), no la base: antes se leían dos hojas que nadie usaba.
- El mapa no pasa por el recorte de `occlusion.h`: cada capa cuenta entera.

### Velocidad

- **La lógica es lo caro:** ~4,2 ms por paso a 99 MHz [consola]. En los tramos lentos se dan unos tres pasos por cuadro (12,8 ms) y el mapa se queda a 30 FPS. *Primero mide qué parte de `map_step` cuesta*: colisiones, puntos de interés o sonido de pasos.
- Entrar al mapa tardó 6,2 s a 333 MHz y 13,3 s a 99 [consola], antes del mapa nativo. Casi todo es abrir archivos. Las piezas de `map_ui` ya van juntas: de 49 hojas sueltas a 33, alrededor de 1 s menos [sim]. *Siguiente paso* [propuesta]: un banco por isla que se abre una vez, como `HDB1`.

### Salas: casa, tutorial, tienda, mausoleo, casa del dado, tutorial de avión

- Las salas de la isla 1 y los tres mausoleos usan `RoomTabState` (`gu_assets.cpp`): **una sola tabla `.tab` en memoria, la de la sala actual**. Al pedir otra, libera la anterior.
- `room_tab_preload(sala)` la abre detrás de la pantalla de carga. Sin esa llamada se abriría en el primer dibujo, con la sala ya a la vista: no la olvides en una sala nueva.
- Las salas entran con `warm_room`: fondo, primer plano, personaje y globos.
- Los sonidos con variantes se cargan solo en la casa y el tutorial (`room_sounds`) y se liberan al salir.
- **Tutorial de avión:** 3 hojas propias (`shmup_tut_nat`, antes 9) y la letra, todo tras la carga, más las del avión de Hilda (`blimp_stage.load_tutorial`). El plano ya trae las líneas pintadas: de 2,00 a 1,11 pantallas por cuadro, con 2,76 en la explosión de la Súper [sim]. A cambio, los textos suben de 25 a 218 rectángulos por cuadro.
- Suena con el banco de Hilda (`fight5.bin`, 1,4 MB de montón); antes no abría ninguno. El plano empieza abierto: desenrollarlo pediría 30 cuadros de pantalla completa. Se mide con `tools/psp_ge_sim/run.sh carpeta_psp 9 900 15 salida` (`BOMBAS=1` lanza la Súper).

- **Tienda** (`pack_shop.py`, 30 dic). Estaba a 3/8, pero cada dibujo se reducía desde su esquina y se colocaba en unidades: caía a medio píxel y el filtro lo emborronaba. **Estar a 3/8 no basta: hay que caer en un píxel entero.** Ahora la rejilla va en el pivote, a 480/1280 por 272/720, y la tabla lleva texeles enteros. Nitidez frente al original reducido: de 0,78 a 0,82 veces, a 0,99 a 1,03.
  - 15 hojas (antes 16), con una paleta por tanda; el fondo lleva tramado y ya no hace manchas. Las letras de la pizarra van dibujadas a su tamaño (`g_bmf_glyph_hook`, en `bitmap_font.h`): la letra común encogida perdía los trazos finos, y además se leía de la tarjeta al abrirse la puerta.
  - Los 8 sonidos se leían en el primer cuadro, con la sala a la vista; ahora, en `shop_scene_open`, detrás de la carga.
  - Sin grano: de 2,56 / 2,72 a 2,14 / 2,29 pantallas por cuadro (media / máximo), y de 2 paradas de ~100 ms a 0 [sim]. Se mide con `FRENTE=1 INICIO=tienda MIDE=1` (`PULSA`, `MONEDAS`, `ARMAS`, `AMULETOS`). Falta la consola.
- **Mausoleos I, II y III** (`pack_mausoleum.py`, 29 dic). El nivel se ve con zoom 0,9, así que van a **0,3375**, no a 3/8. La rejilla de texeles se pone en el pivote de cada dibujo: la tabla lleva posiciones enteras en texeles y `maus::draw` (`shared/render_mausoleum2.h`) lo deja en su píxel entero, con la cámara redondeada aparte. Con el decorado en movimiento se ve un 20 % más nítido que con posiciones a medias.
  - 19 hojas para los tres (el I solo tenía 17, por tamaño), en grupos seguidos: pelea común (1), cada isla (3, 3 y 5), escena del cáliz (5) y luz de la ventana (2). En la pelea hay 6, 6 u 8 en memoria.
  - La luz de la ventana son 120 cuadros de un degradado suave a 0,08 texeles por unidad: en pantalla cambia 0,7 de 255 de media frente a la nativa.
  - `anticipate` refresca las de la pelea en cada cuadro y lee las del cáliz y su música durante la última ola (`MAUSOLEUM_LAST_WAVE`), no al ganar.

| [sim] | Pantallas | Hojas por cuadro | Hojas propias tras la carga | Lecturas de ~90 ms en la pelea |
|---|---:|---:|---:|---:|
| I, antes | 2,16 / 3,11 | 8,9 | 15 | 6 |
| I | 1,74 / 2,69 | 6,9 | 6 | 0 |
| II | 1,69 / 2,65 | 6,9 | 6 | 0 |
| III | 1,80 / 2,74 | 7,0 | 8 | 0 |

  Casual y Dev, con Cuphead y Mugman, y con `LENTA=2`. Se mide con `tools/psp_ge_sim/run.sh carpeta_psp 8 6000 5 salida` (38 y 39, los otros dos; `PIERDE=1`) y la visita entera desde el mapa con `FRENTE=1 INICIO=mausoleo2`. Falta la consola.

### Escena de la primera llegada a las islas 2 y 3

- `Voyage` en `campaign.cpp`, con el dibujo común de `shared/isle_cutscene.cpp`. 25 y 33 hojas a 3/8 exactos (`isle_cut_w2` e `isle_cut_w3`), una paleta por plano.
- Los recortes salen ya alineados a 8 unidades en la hoja y en la pantalla, y `draw_cell` ajusta al píxel lo que se mueve. Las franjas negras no gastan hoja, y lo que tapan se recorta al empaquetar: el Diablo pasó de 36 hojas a 20.
- Detrás de la carga entran los dos primeros planos (11 u 8 hojas). `voyage_stream` pide el resto de una en una, en el orden en que salen, con tope de 26 para no desalojar lo que viene.
- Medido con `INICIO=viaje2` y `viaje3` [sim]: 0 lecturas con la escena a la vista, también pulsando X cada 5 cuadros, con `LENTA=2` y 900 KB libres. Falta la consola.
- La tabla va en `isle_cut_w*.bin` (20 y 25 KB de montón), no en el EBOOT. El módulo suma 3,8 KB de código.

## 22. Interfaces: tarjetas, menús y título

Aquí no importan los FPS medios. Importa que **ningún botón congele la pantalla**. Es lo primero que ve el jugador.

### Los trabones del mapa: causa y arreglo

Todos tenían la misma raíz: **el archivo se abría cuando el jugador ya había pulsado el botón**.

| Momento | Qué se leía de golpe | Antes | Ahora [sim] |
|---|---|---:|---:|
| **Abrir la tarjeta de un jefe** | 9 archivos | **717 ms** a 333 MHz y **1.618** a 99 [consola] | 0 |
| Tarjeta de un run and gun | 10 archivos + letra | ~850 ms [sim] | 0 |
| Tarjeta de tienda, casa, mausoleo | 5 archivos + letra | ~500 ms [sim] | 0 |
| Hablar con un personaje | 4 archivos | ~330 ms [sim] | 0 |
| Abrir el equipo | `equip_atlas_0` y la letra | 100 a 134 ms cada una [consola] | 0, también con Mugman (91 ms hasta el 30 dic) |
| Abrir la lista de jefes | `checklist_atlas_0`, que no existía en PSP | 233 ms y un error [sim] | 0 |
| Contrato tras vencer a un jefe | 4 hojas y la letra | 5 paradas de ~100 ms [sim] | 0; con Mugman, 2 |
| Primeros pasos en el mapa | la letra, y dos hojas con Mugman | 80 a 200 ms [consola] | 0 |

Las filas [sim] cobran 70 ms por abrir y 20 por leer 257 KB, ajustado con los registros de consola. **Falta confirmarlo en la PSP** con `perf-mapa.csv`.

### Cómo quedó

- `pack_map_ui_native.py` junta 67 piezas en 6 hojas a resolución nativa: `map_ui_common_nat` (tarjetas, monedas, globos), `map_ui_fader_nat` (rayos del fondo y rótulos) y una de títulos por isla.
- `load_sprite` devuelve cada pieza como una textura con `source` (la hoja) y `crop` (su sitio), así que el dibujo común no cambia. Para preparar o comprobar una pieza, mira su `source`.
- Todo se carga detrás del reloj de arena (`MapReady` en `isle_stream.h`). Los títulos traducidos, si se añaden, irían sueltos: habría que empaquetarlos por idioma.
- **Un texel por píxel no basta si la pieza cae a medio píxel**: el filtro mezcla dos y se ve borroso. `native_rect` (`worldmap_card.cpp`) la ajusta al píxel entero, y las piezas se completan a múltiplos de 8 unidades antes de reducir.
- «SIMPLE / REGULAR / EXPERT» se componen al empaquetar con la letra original. La hoja `end_atlas` guarda 0,67 texeles por píxel y agrandada se veía borrosa. La letra de mapa de bits es nítida, pero un 27 % más ancha: no sirve como sustituta.
- Paleta con k-means: con octree, el brillo de los títulos dejaba recuadros visibles.

### Menú de equipo y lista de jefes

- Dos hojas en memoria: `equip_card_nat_{ch,mm}` (frente, reverso y lista del personaje, con anillos, casillas y pestañas) y `equip_icons_nat` (iconos a cada tamaño, cursor y letras). `equip_atlas_0` ya no se empaqueta.
- Cada pieza se reduce con el desfase exacto de su sitio en pantalla, en X y en Y (0,3778, no 3/8), y `equip_native.cpp` la pone en un píxel entero.
- **Letra pequeña nítida:** `full_*.gu` tiene 2,7 texeles por píxel y el filtro bilineal se salta trazos. Aquí cada tamaño trae sus letras ya reducidas y dos dibujos por letra, en el píxel y a medio píxel, para no perder el espaciado. Sirve de modelo para las demás interfaces.
- Son seis tamaños y signos sin acentos. Un texto traducido que se encoge o lleva acentos usa la letra común. Al agregar el español, amplía `FACES`.
- Las tablas ocupan unos 9 KB del EBOOT [estimado].

### Confirmar el nivel

`launch()` guarda la partida cuando el círculo ya cerró. Antes lo hacía con la tarjeta a la vista. No lo muevas a otro hilo sin revisar la suspensión y los respaldos.

### Título y arranque

Orden: aviso (12 s, se puede saltar) → logo → título → menú.

**Causa de los trabones y del libro borroso (28 dic) [sim].** El logo y el libro de partida nueva son rollos de cuadros a 480 × 272 (`film.h`), pero exigían 1,5 MB seguidos. Si la build crecía un poco, el rollo no abría **sin avisar** y salían las hojas viejas: el libro a 0,71 texeles por píxel y con la mitad de los cuadros, y el logo leyendo 34 archivos. La edición Dev del 28 de madrugada tenía ~1.408 KB y caía ahí; la Casual pasaba por ~150 KB.

Con 1.408 KB libres y pulsando X sin parar, del aviso al libro [sim]:

| | Cuadros largos | Tiempo parado |
|---|---:|---:|
| Antes, sin sitio para el rollo | 183 | 38,7 s |
| Antes, con sitio (1.809 KB) | 3 (8 con tarjeta lenta) | 0,7 s (2,3 s) |
| Ahora, en los dos casos y también con tarjeta lenta | 0 | 0 |

Cómo quedó:

- **`film.h` deja libres 384 KB, no 1 MB.** El rollo abre desde ~900 KB seguidos. Si no puede, lo escribe en `arranque.log` (`film: sin memoria` o `film: falta el archivo`). Busca esa línea si el libro vuelve a verse borroso.
- **`menu_ui.bnd`** (`pack_menu_native.py`) guarda título, menús, círculo negro y las dos letras: 27 hojas, 1,3 MB, un solo archivo abierto durante toda la escena. Antes eran 31 hojas más dos de `ui_atlas`, cada una con su apertura.
- **Las 27 caben a la vez en los 32 huecos**, así que todo llega durante el logo y después no se lee nada. Si añades arte al título, no pases de 28.
- **Todo a 1 texel por píxel.** Los menús estaban a 0,65-0,91 texeles por unidad (hasta 2,4 veces más de lo que se ve): gastaban 12 hojas y se veían peor que con 6. `bind_menu_detail` pone cada recorte en su píxel entero.
- **El círculo negro** (`iris_tiles.h`) se dibuja en baldosas de 16 × 16: la hoja solo guarda el borde y lo liso se pinta sin textura. 16 cuadros de pantalla completa en una hoja. Antes salía de `ui_atlas` a un cuarto de tamaño y ensuciaba los bordes de la pantalla.
- Al volver al título desde una partida, las hojas entran tras la pantalla de carga (`menu_warm`).

Lo que queda:

- Medirlo en consola. El título no escribe registro de cuadros y el simulador no cuenta el hilo que adelanta la música ni la descompresión.
- El mismo círculo al empezar y acabar cada nivel (`draw_iris` en `render_ui.cpp`) sigue saliendo de `ui_atlas_3` y `_4`, borroso. `draw_iris_psp` ya sirve: falta llevar `iris_nat.gu` a los bancos de los niveles y quitar esas dos hojas [propuesta].
- Las hojas `m8ca045ad_0` a `_30` de `ui_detail` ya no se usan (8 MB). Las `_31` a `_45` sí: van en los bancos de los niveles.

### Reglas para cualquier interfaz

1. **Pulsar un botón nunca abre un archivo.** Lo que puede salir en la siguiente pantalla se pide en segundo plano desde la actual.
2. Todo a resolución nativa y en hojas compartidas. Nada de un archivo por icono.
3. Pantalla sin terminar de cargar: responde con sonido y con lo que ya haya, y completa después.
4. Precarga **la hoja que se dibuja de verdad**: `full_*` en letras y `ui_detail` en menús, no la base.
5. Los efectos de sonido de un menú se cargan con el menú, no al sonar.
6. Prueba en inglés y en español: la traducción usa otras letras y otros títulos.
7. Prueba pulsando X lo más rápido posible. Es el peor caso.
8. **Un plan B peor nunca va en silencio.** Si falta memoria o un archivo y se usa arte de reserva, escríbelo en `arranque.log` y exige el archivo en `release_check.py`.
9. Las tarjetas de derrota y los resultados siguen lo mismo: se preparan durante el K.O. o mientras la vida es baja.

### Cómo medirlas

- **Consola:** `perf-mapa.csv`. Mira `max_us`, `texture` y `tex_bytes`. Un `max_us` de más de 25.000 con `tex_bytes` es una lectura en pantalla.
- **Simulador:** `FRENTE=1 bash tools/psp_ge_sim/run.sh carpeta_psp cuadros cada salida [cuadros en que se pulsa X]`. Con `INICIO=mapa`, `mapa2`, `mapa3`, `mapa4`, `casa` o `tutorial` entra directo.
- `LIBRE=bytes` pone la RAM de una edición concreta (libre estimado − 528 KB) y `LENTA=2` una tarjeta como la de 99 MHz. Prueba siempre con la Dev, que es la más justa. `INICIO=titulo` entra como al salir de una partida y `ABAJO=f` baja en un menú.
- `LECTURAS=1` lista cada archivo que se lee de golpe. `ENTRADA=n` y `NPC=n` colocan al jugador en un nivel o un personaje; `TRI=f` y `CIR=f` pulsan triángulo y círculo en ese cuadro; `CONTRATO=n` muestra un contrato; `BANDERAS=n` y `MUERTES=n` ponen `npc_flags` y `death_count`.
- Usa una copia limpia de la carpeta en cada prueba: el juego guarda la partida ahí y la siguiente corrida empieza con esa isla y ese personaje.

**Meta:** ningún cuadro de más de 25 ms desde el aviso inicial hasta el telón del nivel, salvo con el reloj de arena o la pantalla en negro.

## 23. Mantener esta guía

Actualízala cuando:

- cambie el modelo de memoria de un nivel, un tope de la sección 5 o el reparto de VRAM;
- se resuelva o aparezca una deuda de la sección 17;
- haya una medición en consola: **sustituye a la del simulador**, con fecha y commit;
- se descarte un experimento.

Al repetir la tabla de la sección 14, anota commit, `LIBRE`, dificultad, personaje y cuadros. No mezcles filas de commits distintos sin decirlo.

### Dónde seguir leyendo

| Tema | Documento |
|---|---|
| Reglas del proyecto | `AGENTS.md` |
| Historial y decisiones | `BITACORA_IA.md` |
| Mediciones en consola del 15 al 23 de diciembre | `PSP_RENDIMIENTO.md` (histórico) |
| Herramientas | `HERRAMIENTAS.md` |
| Dónde está cada archivo | `MAPA.md` |
