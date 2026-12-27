# Haz tu propio nivel

Para quien quiere hacer un jefe sin saber Rust, C++ ni cómo está hecho el juego. Un nivel es una carpeta:

```
mi_nivel/
  nivel.json      qué pasa: vida, fases, ataques, rutas
  arte.json       cómo se ve: qué dibujo lleva cada cosa y cómo se mueve
  sprites/*.png   tus dibujos
```

`arte.json` es opcional: sin él, el nivel se juega con formas de colores. Puedes armar la pelea primero y dibujar después.

## 1. Empieza en cinco minutos

Necesitas Python 3.10 o superior y el juego de PC compilado (`build_pc.bat`). Para ver los dibujos en el editor instala Pillow: `python -m pip install pillow`.

1. En la carpeta del proyecto: `python -m tools.level_editor`
2. **Nuevo → Nivel de avión con sprites… (plantilla)** y elige una carpeta vacía. Es una pelea completa de tres fases que puedes jugar tal cual.
3. **▶ Jugar** (`F5`) abre el juego con el nivel como está en ese momento, guardado o no.
4. Cambia algo, vuelve a jugar, repite. `Ctrl+Z` deshace.
5. **Exportar .chlvl…** crea `nivel.chlvl` y, si hay arte, `nivel.charte` al lado. Esos dos archivos son lo que se comparte. Van juntos y con el mismo nombre.

Para jugar un nivel que te pasaron: `cuphead_demake.exe --custom nivel.chlvl`.

## 2. Un nivel de avión

En la lista de la derecha, **Avión → El jugador va en avión**. La arena pasa a ser el marco del que no se sale el avión. La pantalla mide 1280 × 720, así que la arena normal va de -640 a 640 y de -360 a 360. El centro es (0, 0) y `y` crece hacia arriba. Las plataformas y el foso no cuentan en avión.

Lo demás funciona igual que en tierra: disparadores, haces, grupos, fases, tiros rosas.

| Quiero… | Añadir |
|---|---|
| Un camino por el aire | **Ruta**. Doble clic en la arena agrega un punto o quita el que tocas; los puntos y la línea se arrastran |
| Una fila de enemigos que sigue el camino | **Esbirro** sin ninguna fase marcada + **Oleada** con esa ruta |
| Una columna o diagonal que entra junta | Oleada con «Entre uno y otro» en 0 y «Cada uno corrido x/y» |
| Que los enemigos disparen | **Disparador** «Manual» + **Arma de esbirro** |
| Que el jefe vuele por una ruta | **Recorrido del jefe** |
| Que el jefe elija entre varios ataques | Disparadores «Manual» + **Grupo** |

Las formas de ruta son *recta entre puntos*, *curva suave*, *vuelta* y *ocho*. Las dos últimas llevan solo dos puntos: el centro y los radios. Al terminar, quien va por la ruta puede irse, volver a empezar o regresar. Una ruta «medida desde quien la recorre» sirve para varios enemigos que aparecen en lugares distintos.

**Ponles nombre a las cosas** (campo *Nombre*). Así las eliges por nombre en las listas y desde `arte.json`, y si borras o agregas elementos el arte no se confunde.

**Simular (motor Rust)** juega la pelea con un jugador automático y dice cuánto dura, cuántos parrys hay y si algún tiro no cupo.

## 3. Los dibujos: títeres

Un **títere** es un dibujo hecho de piezas que **cuelgan** unas de otras. Si el cuerpo sube, la cabeza y los brazos suben con él; si gira el brazo, la mano va detrás. Es lo mismo que la jerarquía de objetos de Unity.

- Cada pieza tiene un **pivote**: el punto del dibujo por donde cuelga y gira. En un brazo es el hombro.
- `x`, `y` y `rot` se miden **desde el pivote de la pieza de la que cuelga**, no desde la pantalla.
- `z` dice qué tapa a qué: mayor, más adelante.

Con el botón **Títeres…** los armas con el mouse:

- **Mover** y **Girar** cambian la pieza elegida; lo que cuelga de ella la sigue. **Pivote** cambia el punto de giro sin mover el dibujo.
- En «(pose de reposo)» armas el títere. Con un **clip** elegido, cada cambio pone una **clave** en el instante del cursor amarillo, y el juego dibuja lo que va en medio.
- **+ Pieza**, **+ Clip** y **+ Títere** agregan. Un .png nuevo en `sprites/` aparece solo.
- **Guardar** escribe `arte.json`, y la arena se actualiza.

También puedes editar `arte.json` a mano: el editor lo vuelve a leer cuando cambia y, si algo está mal, dice qué y dónde.

### Un títere escrito a mano

```json
"rigs": {
  "polilla": {
    "parts": [
      {"name": "cuerpo", "sprite": "polilla_cuerpo", "z": 1},
      {"name": "ala", "parent": "cuerpo", "sprite": "polilla_ala", "x": 1, "y": 2, "z": 2}
    ],
    "clips": {
      "aletear": {"secs": 0.28, "tracks": {
        "ala.sy":   [[0, 1, "smooth"], [0.14, -0.7, "smooth"], [0.28, 1]],
        "cuerpo.y": [[0, -3, "smooth"], [0.14, 4, "smooth"], [0.28, -3]]
      }}
    }
  },
  "campana": {"frames": "campana_*", "fps": 8},
  "engrane": {"sprite": "engrane"}
}
```

Un dibujo suelto usa `sprite`, y uno cuadro por cuadro usa `frames` (un patrón o una lista). Se pueden mezclar: una pieza de un títere también puede ir cuadro por cuadro con la pista `"ojo.frames": {"names": "ojo_*", "fps": 12}`.

Se pueden mover `x`, `y`, `rot`, `sx`, `sy`, `scale` (los dos a la vez), `alpha`, `sprite` y `z`. Las claves son **cambios sobre la pose de reposo**: `0` en `x` o `rot` es «como en reposo», y `1` en una escala o en `alpha` también.

Cada clave es `[segundo, valor, "curva"]`, y la curva dice cómo se llega a la siguiente:

| Curva | Se siente como |
|---|---|
| `linear` (la normal) | máquina: misma rapidez todo el tramo |
| `smooth` | arranca y frena suave; casi siempre es la que quieres |
| `in` / `out` | arranca despacio y golpea / sale rápido y se asienta |
| `auto` | pasa por la clave sin detenerse, para movimientos de tres claves o más |
| `step` | salta de golpe |

Un clip va en bucle si no dice `"loop": false`. Para que el bucle no brinque, la primera y la última clave llevan el mismo valor; la ventana de títeres lo hace sola.

### Qué viste cada títere

```json
"scale": 0.5,
"sprites": {"polilla_ala": {"pivot": [14, 68]}, "tejados": {"pivot": "bottom"}},
"boss": {"rig": "lechuza", "clip": "volar"},
"attacks": [{"group": "tira algo", "clip": "lanzar", "lead": 0.45}],
"boss_change": {"clip": "enojo"},
"boss_dead": {"clip": "caer"},
"minions": {"polilla": {"rig": "polilla", "face": "flip"}},
"shots": {"engrane": {"rig": "engrane", "spin": 260}, "all": {"rig": "chispa"}},
"beams": {"vapor": {"warn": {"rig": "aviso"}, "fire": {"rig": "vapor"}}},
"layers": [{"sprite": "nubes", "repeat": true, "y": 120, "speed_x": -45}]
```

- **`scale`**: tamaño general. `0.5` si dibujaste al doble, que se ve mejor en pantallas grandes.
- **`pivot`**: en píxeles del .png desde arriba a la izquierda, o `center`, `top`, `bottom`, `left`, `right`.
- **`attacks`**: el clip que hace el jefe con un `trigger`, `group`, `beam`, `move` o `ride`. **`lead`** es cuántos segundos *antes* empieza: con `0.45`, el brazo se levanta y el tiro sale justo cuando baja. `blend` son los segundos que tarda en pasar de su pose normal a la del ataque.
- **`minions`, `shots`, `beams`, `platforms`, `switches`**: por el `_nombre` del elemento en `nivel.json`, por su número, o `"all"` para los que no tengan el suyo.
- **`face`**: `flip` voltea el dibujo al ir a la derecha (dibújalo mirando a la izquierda); `heading` lo gira hacia donde vuela. **`spin`** lo hace girar, en grados por segundo.
- **`size`** (`[ancho, alto]`) dice qué parte del dibujo mide lo que mide el elemento, y lo estira para que coincida.
- **`layers`**: fondo y frente. `repeat` lo repite sin fin y `speed_x` lo mueve. Van de atrás hacia delante; con `"z": 1000` una capa queda delante de todo.
- **`phases`**: casi todo acepta `"phases": [0, 1]` para cambiar de dibujo por fase. El fondo se funde solo al cambiar.

Orden normal, de atrás hacia delante: capas (-1000), plataformas (-300), jefe (-200), esbirros (-100), interruptores (-50), **jugador (0)**, haces (50), proyectiles (100). El `z` que escribas se suma, menos en las capas, donde es el valor final.

## 4. Traer un títere de Unity

Si tienes un proyecto de Unity exportado como texto (AssetRipper), con `CUPHEAD_UNITY` apuntando a su carpeta `Assets`:

```
python tools/unity_rig.py GameObject/MiJefe.prefab mi_nivel --name jefe
```

Agrega a `arte.json` las piezas, los pivotes y las curvas con sus tangentes exactas. Con `--root Jefe/Cabeza` trae solo una parte y con `--clips a b` eliges los clips. Si el export no trae una imagen, deja una caja amarilla con su nombre para que la reemplaces.

Usa dibujos tuyos o que tengas permiso de compartir. Los del juego original no se suben al repositorio ni se comparten.

## 5. Cuando algo no sale

| Qué ves | Qué revisar |
|---|---|
| El editor dice «No se puede exportar» | Haz clic ahí: cada línea lleva al elemento con el problema |
| Un enemigo se ve como caja de color | No está vestido en `arte.json`. **Validar** lista los que faltan |
| Una pieza gira por un lugar raro | Su pivote. Títeres → Pivote y haz clic en la articulación |
| Una pieza se despega al animar | Cuelga de la equivocada: cambia «Cuelga de» |
| El ataque se ve tarde | Sube su `lead` |
| El clip brinca al repetirse | La primera y la última clave no son iguales |
| Un esbirro nunca aparece | No tiene fases ni oleada, o llegó a su «Vivos a la vez» |
| Los golpes no coinciden con el dibujo | `F1` en el juego muestra las cajas. Se mueven con las **Cajas de golpe**, no con el arte |
| El nivel abre el de muestra | El juego es más viejo que el nivel: corre `build_pc.bat` |

## 6. Cuánto cabe

Por nivel: 4 fases, 32 disparadores, 16 fichas de esbirro, 16 oleadas, 12 rutas de 12 puntos, 16 armas, 8 recorridos, 16 movimientos, 8 haces, 8 grupos, 16 cajas de golpe con 160 claves en total. En pantalla a la vez: 128 proyectiles y 32 esbirros. Un títere llega a 96 piezas; de títeres, clips y sprites, los que quieras. Cada .png, hasta 4096 px.

Los niveles custom son de PC. En PSP no se cargan.

## 7. Por dentro

- Formatos: `core/src/levels/custom/codec.rs` (`.chlvl`) y `core/src/rig/art.rs` (`.charte`). Los escriben `tools/chlvl.py` y `tools/charte.py`, y los mismos bytes se comprueban en Rust y en Python.
- Sin editor: `python tools/chlvl.py pack nivel.json` y `python tools/charte.py pack mi_nivel`.
- Un jefe del juego escrito en C++ también puede usar títeres: `rig_art::Puppets` en `shared/rig_art.h`, con los nombres que da `python tools/charte.py header carpeta`.
