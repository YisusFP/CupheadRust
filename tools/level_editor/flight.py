"""Rutas, oleadas y recorridos del jefe en el editor, con las reglas de levels/custom/routes.rs y waves.rs."""
import math

from .. import chlvl
from .poses import ease, frames, in_phase, mix, num, starts

FPS = 60
CLOSED = 'orbit', 'eight'  # no van por sus puntos: son un centro y los semiejes


def points(route):
    return route.get('points', [])


def closed(route):
    return route.get('shape', 'curve') in CLOSED


def once(route):
    """Tiene final: quien la recorre se va (un esbirro) o se queda ahi (el jefe)."""
    return not closed(route) and route.get('mode', 'clamp') == 'clamp'


def secs_of(route):
    return num(route, 'secs', 3.0)


def done(route, t):
    return once(route) and t >= max(secs_of(route), 0)


def hermite(u, a, ma, b, mb):
    u2, u3 = u * u, u * u * u
    return (2 * u3 - 3 * u2 + 1) * a + (u3 - 2 * u2 + u) * ma + (3 * u2 - 2 * u3) * b + (u3 - u2) * mb


def at(route, t, origin=(0, 0)):
    """Donde esta quien la empezo hace `t` segundos desde `origin`."""
    p, shape, secs = points(route), route.get('shape', 'curve'), secs_of(route)
    ox, oy = origin if route.get('relative') else (0, 0)
    if not p:
        return origin
    if shape in CLOSED and len(p) > 1:
        (cx, cy), (rx, ry) = p[:2]
        a = math.radians(num(route, 'start') + (360 * t / secs if secs else 0))
        if shape == 'orbit':
            return ox + cx + rx * math.cos(a), oy + cy + ry * math.sin(a)
        return ox + cx + rx * math.sin(a), oy + cy + ry * math.sin(2 * a)
    x, y = p[0] if len(p) == 1 else _along(route, p, t, max(secs, 0))
    return ox + x, oy + y


def _along(route, p, t, secs):
    n, mode = len(p), route.get('mode', 'clamp')
    loop = mode == 'loop'
    legs = n if loop else n - 1
    leg = [math.dist(p[i % n], p[(i + 1) % n]) for i in range(legs)]
    whole = sum(leg)
    if whole <= 0 or secs <= 0:
        return p[0] if loop else p[-1]
    u = t / secs
    if mode == 'clamp':
        u = min(max(u, 0), 1)
    elif loop:
        u -= math.floor(u)
    else:
        u -= 2 * math.floor(u / 2)
        u = 2 - u if u > 1 else u
    left, i = u * whole, 0
    while i + 1 < legs and left > leg[i]:
        left, i = left - leg[i], i + 1
    d = leg[i]
    k, a, b = min(left / d, 1) if d > 0 else 1, p[i], p[(i + 1) % n]
    if route.get('shape', 'curve') == 'line':
        return mix(a[0], b[0], k), mix(a[1], b[1], k)

    def slope(j):
        q, r = ((j - 1) % n, (j + 1) % n) if loop else (max(j - 1, 0), min(j + 1, n - 1))
        length = math.dist(p[q], p[j % n]) + math.dist(p[j % n], p[r])
        return [(p[r][c] - p[q][c]) / length if length > 0 else 0 for c in (0, 1)]
    ma, mb = slope(i), slope(i + 1)
    return tuple(hermite(k, a[c], ma[c] * d, b[c], mb[c] * d) for c in (0, 1))


def outline(route, origin=(0, 0)):
    """La ruta como linea quebrada, para dibujarla: [(x, y)]."""
    p = points(route)
    if len(p) < 2 or not closed(route) and route.get('shape') == 'line':
        base = origin if route.get('relative') else (0, 0)
        ends = p + p[:1] if route.get('mode') == 'loop' and len(p) > 2 else p
        return [(base[0] + x, base[1] + y) for x, y in ends]
    whole = {**route, 'secs': 1.0, **({'mode': 'clamp'} if route.get('mode') == 'ping_pong' else {})}
    n = 60 if closed(route) else 14 * len(p)
    return [at(whole, i / n * (1 if closed(route) else 0.99999), origin) for i in range(n + 1)]


def find(level, i):
    """La ruta numero `i`, o None si no existe o no lleva ninguna."""
    routes = level.get('routes', [])
    return routes[i] if 0 <= i < len(routes) else None


# ---- oleadas

def wave_period(w):
    """Una oleada no se repite antes de haber salido entera."""
    rep = num(w, 'repeat_every')
    return max(rep, 1 / FPS, span(w) + 1 / FPS) if rep > 0 else 0


def span(w):
    return max(num(w, 'gap'), 0) * (max(num(w, 'count', 1), 1) - 1)


def births(level, ph, t):
    """[(cuadro en que nace, ficha, ruta o None, corrimiento)] de los que salen en oleadas hasta el segundo `t`."""
    out = []
    for w in level.get('waves', []):
        if in_phase(w, ph):
            route = find(level, num(w, 'route', chlvl.NO_ROUTE))
            for begun in starts({**w, 'repeat_every': wave_period(w)}, t):
                for k in range(max(num(w, 'count', 1), 1)):
                    born = begun + frames(max(num(w, 'gap'), 0) * k)
                    if born <= t * FPS + 1e-6:
                        out.append((born, num(w, 'minion', 0), route, (num(w, 'dx') * k, num(w, 'dy') * k)))
    return out


# ---- el jefe

def ride_at(level, ride, x, y, t):
    """Donde esta el jefe `t` segundos despues de empezar un recorrido desde (`x`, `y`), o None sin ruta."""
    route = find(level, num(ride, 'route', 0))
    if route is None:
        return None
    to, enter = at(route, t, (x, y)), num(ride, 'enter_secs')
    k = ease('in_out_sine', t / enter) if t < enter else 1
    return mix(x, to[0], k), mix(y, to[1], k)


def spawn_of(level, i, boss):
    """Desde donde se mide la ruta `i` si es relativa: donde aparece el primero que la usa."""
    for w in level.get('waves', []):
        minions = level.get('minions', [])
        if num(w, 'route', chlvl.NO_ROUTE) == i and num(w, 'minion', 0) < len(minions):
            m = minions[num(w, 'minion', 0)]
            base = boss if m.get('from_boss') else (0, 0)
            return base[0] + num(m, 'x'), base[1] + num(m, 'y')
    return boss
