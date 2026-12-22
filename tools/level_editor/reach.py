"""Hasta donde llega el jugador: salto, salto + dash y salto + parry, con las cuentas de core/src/player.

Sigue el motor cuadro a cuadro (`update_player`, `start_dash`, `step_dash`, `do_parry`) en vez de usar una parabola: el
salto empuja mientras se mantiene el boton, el dash congela la altura y su primer cuadro no avanza. Las constantes son
copias de las del core, y las pruebas comprueban que sigan iguales. Todo se mide desde los pies, en px, y con el jugador
normal: sin charms ni golpes.
"""
from bisect import bisect_left
from collections import namedtuple
from functools import lru_cache

FPS = 60
DT = 1 / FPS
# core/src/types/consts.rs
MOVE_SPEED = 490.0
MAX_SPEED_Y = 1620.0
GRAVITY_RATE = 1620.0 / (7.3 * 60.0)
JUMP_POWER = -0.755
JUMP_HOLD_MAX = 0.16
DASH_SPEED = 1100.0
DASH_TIME = 0.3
PARRY_POWER = -1.0
# core/src/levels/platform.rs
LAND_REACH = 25.01  # cuanto puede asomarse de la orilla
LAND_TOLERANCE = 20.0  # la tapa cuenta hasta 20 px por encima de los pies

FEET = 62  # del centro del jugador de pie a sus pies (player_hurtbox)
DEEPEST = -2000  # hasta donde se sigue una caida

Step = namedtuple('Step', 'x y lands')  # lands: en ese cuadro puede quedarse en una plataforma
Spot = namedtuple('Spot', 'lo hi y')  # donde se puede estar parado: de `lo` a `hi`, a la altura `y`


def path(dash=0, parry=0, deepest=DEEPEST):
    """Un salto completo hacia la derecha, un `Step` por cuadro. `dash` y `parry` son el cuadro en el que se hacen (0 =
    nunca); el parry es de un objeto rosa que este justo ahi."""
    x = y = 0.0
    speed, held, left = JUMP_POWER, DT, 0.0  # velocidad normalizada (negativa = sube), boton y lo que queda de dash
    out = [Step(x, y, False)]
    while y > deepest:
        n = len(out)
        if n == dash:  # State.Start: aun aplica la velocidad vertical que traia
            y -= speed * MAX_SPEED_Y * DT
            speed, held, left = 0.0, None, DASH_TIME
            out.append(Step(x, y, True))
            continue
        if left > 0:
            left -= DT
            if left > 1e-5:
                x += DASH_SPEED * DT
            else:  # DashComplete: se detiene y empieza a caer
                left, speed = 0.0, GRAVITY_RATE * DT
                y -= speed * MAX_SPEED_Y * DT
            out.append(Step(x, y, True))
            continue
        x += MOVE_SPEED * DT
        if held is not None:
            speed = JUMP_POWER
            held = None if held >= JUMP_HOLD_MAX else held + DT
        speed = min(speed + GRAVITY_RATE * DT, 1.0)
        y -= max(speed, -1.0) * MAX_SPEED_Y * DT
        out.append(Step(x, y, speed > 0))
        if n == parry:
            speed, held = PARRY_POWER, None
    return out


@lru_cache(None)
def peak():
    """El cuadro del punto mas alto de un salto normal."""
    steps = path()
    return max(range(len(steps)), key=lambda n: steps[n].y)


@lru_cache(None)
def arcs():
    """{'jump' | 'dash' | 'parry': [(x, y)]} hacia la derecha; dash y parry se hacen en el punto alto."""
    top = peak()
    return {name: [s[:2] for s in steps] for name, steps in
            (('jump', path()), ('dash', path(dash=top + 1)), ('parry', path(parry=top)))}


def height(name):
    """Cuanto suben los pies."""
    return max(y for _, y in arcs()[name])


def width(name):
    """Cuanto avanza hasta volver a la altura de la que salto."""
    return until(arcs()[name], 0)[-1][0]


def until(steps, floor):
    """El recorrido cortado donde cae a la altura `floor`, con el punto exacto."""
    top = max(range(len(steps)), key=lambda n: steps[n][1])
    for n in range(top + 1, len(steps)):
        (ax, ay), (bx, by) = steps[n - 1], steps[n]
        if by < floor:
            k = (ay - floor) / (ay - by)
            return steps[:n] + [(ax + (bx - ax) * k, floor)] if ay >= floor else []
    return steps


@lru_cache(None)
def _landings(dash):
    """[(y, x)] de cada cuadro en el que se puede aterrizar, por altura; con dash, probandolo en cada momento."""
    starts = range(1, len(path())) if dash else (0,)
    return sorted({(s.y, s.x) for start in starts for s in path(dash=start) if s.lands})


@lru_cache(4096)
def farthest(rise, dash=False):
    """Lo mas lejos que se llega a una tapa que esta `rise` px arriba de los pies al saltar (negativo = abajo), o None
    si queda demasiado alta o demasiado abajo."""
    all_ = _landings(dash)
    window = all_[bisect_left(all_, (rise - LAND_TOLERANCE,)):bisect_left(all_, (rise + LAND_TOLERANCE,))]
    return max((x for _, x in window), default=None)


def highest():
    """Lo mas alta que puede estar una tapa para subir con un salto. Es un poco menos que el pico mas la tolerancia: solo
    se aterriza ya cayendo."""
    return _landings(False)[-1][0] + LAND_TOLERANCE


def spot_of(arena, x, y, half_w):
    """Donde se puede estar parado sobre una plataforma, o None si toda queda fuera de los limites del jugador."""
    lo, hi = max(x - half_w - LAND_REACH, arena['min_x']), min(x + half_w + LAND_REACH, arena['max_x'])
    return Spot(lo, hi, y) if lo <= hi else None


def ground(arena):
    """El suelo como lugar de donde saltar, o None si es un foso."""
    return None if arena.get('hazard_floor') else Spot(arena['min_x'], arena['max_x'], arena['ground_y'])


def reachable(source, target):
    """Como se llega de un `Spot` a otro: 'jump', 'dash' (hace falta salto + dash) o None.

    Supone el mejor intento: desde la orilla mas cercana y con el boton de salto hasta el tope. Las plataformas cuentan
    donde estan en ese instante, y no se revisa si otra estorba en el camino."""
    if source is None or target is None:
        return None
    gap = max(target.lo - source.hi, source.lo - target.hi, 0)
    for name in ('jump', 'dash'):
        far = farthest(target.y - source.y, name == 'dash')
        if far is not None and far >= gap:
            return name
    return None


def standing(arena, plats, x, feet):
    """Donde quedaria parado quien esta en `x` con los pies en `feet`: (indice de la plataforma o None, `Spot`). `plats`
    son `poses.Plat`. Sobre un foso y sin plataforma debajo el `Spot` es None."""
    under = [p for p in plats if abs(x - p.x) <= p.half_w + LAND_REACH and p.y <= feet + LAND_TOLERANCE]
    if under:
        best = max(under, key=lambda p: p.y)
        return best.i, spot_of(arena, best.x, best.y, best.half_w)
    return None, ground(arena)
