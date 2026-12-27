"""Los titeres de un arte.json en un instante, con las cuentas de core/src/rig: piezas que cuelgan de piezas y curvas.

Trabaja sobre las listas de `charte.Art`, que son los registros que lee el juego. Una transformacion es (a, b, c, d, x, y):
el punto (u, v) va a (a u + c v + x, b u + d v + y).
"""
import math
from bisect import bisect_right
from collections import namedtuple

from ..charte import NO_SPRITE
from .flight import hermite

IDENTITY = 1.0, 0.0, 0.0, 1.0, 0.0, 0.0
X, Y, ROT, SX, SY, ALPHA, SPRITE, Z = range(8)
# Una pieza dibujada: su sprite, donde va, y de que titere y pieza es.
Drawn = namedtuple('Drawn', 'z sprite at alpha additive rig part')


def trs(x, y, deg=0.0, sx=1.0, sy=1.0):
    s, c = (math.sin(math.radians(deg)), math.cos(math.radians(deg))) if deg else (0.0, 1.0)
    return c * sx, s * sx, -s * sy, c * sy, x, y


def inside(m, n):
    """Primero `n` y despues `m`: la de una pieza dentro de la de su padre."""
    a, b, c, d, x, y = m
    e, f, g, h, u, v = n
    return a * e + c * f, b * e + d * f, a * g + c * h, b * g + d * h, a * u + c * v + x, b * u + d * v + y


def apply(m, u, v):
    return m[0] * u + m[2] * v + m[4], m[1] * u + m[3] * v + m[5]


def invert(m):
    """La transformacion inversa, o None si aplasta el dibujo."""
    a, b, c, d, x, y = m
    det = a * d - b * c
    if abs(det) < 1e-9:
        return None
    a, b, c, d = d / det, -b / det, -c / det, a / det
    return a, b, c, d, -(a * x + c * y), -(b * x + d * y)


def clip_of(art, rig, clip):
    return art.clips[art.rigs[rig][2] + clip]


def clip_time(clip, t):
    _, _, secs, loop = clip
    if secs <= 0:
        return 0.0
    return t - secs * math.floor(t / secs) if loop else min(max(t, 0.0), secs)


def sample(art, track, t):
    _, n, prop, first = track
    keys = art.keys[first:first + n]
    at = bisect_right([k[0] for k in keys], t)
    a = keys[max(at, 1) - 1]
    if at in (0, n) or prop >= SPRITE:
        return a[1]
    b = keys[at]
    if math.isinf(a[3]) or math.isinf(b[2]):
        return a[1]
    d = b[0] - a[0]
    return hermite((t - a[0]) / d, a[1], a[3] * d, b[1], b[2] * d)


def locals_of(art, rig, clip, t):
    """Los ocho valores de cada pieza respecto de su padre."""
    first, n, *_ = art.rigs[rig]
    out = [list(rest) for _, _, rest in art.parts[first:first + n]]
    c = clip_of(art, rig, clip)
    t = clip_time(c, t)
    for track in art.tracks[c[0]:c[0] + c[1]]:
        out[track[0]][track[2]] = sample(art, track, t)
    return out


def blend(pose, other, k):
    """La pose `k` del camino hacia `other`; el dibujo y el orden cambian a la mitad."""
    return [[p[i] + (o[i] - p[i]) * k for i in range(SPRITE)] + (o if k >= 0.5 else p)[SPRITE:]
            for p, o in zip(pose, other)]


def place(art, rig, pose, at=IDENTITY, z=0, alpha=1.0):
    """[(transformacion de cada pieza, opacidad)] en el mundo."""
    first, world = art.rigs[rig][0], []
    for i, v in enumerate(pose):
        parent = art.parts[first + i][0]
        up, seen = world[parent] if parent < i else (at, alpha)
        world.append((inside(up, trs(*v[:SPRITE - 1])), seen * v[ALPHA]))
    return world


def draw(art, rig, pose, at=IDENTITY, z=0, alpha=1.0):
    """Los sprites de un titere en esa pose, sin ordenar."""
    first, out = art.rigs[rig][0], []
    for i, ((m, seen), v) in enumerate(zip(place(art, rig, pose, at, z, alpha), pose)):
        if int(v[SPRITE]) != NO_SPRITE and seen > 0.002:
            out.append(Drawn(z + int(v[Z]), int(v[SPRITE]), m, min(seen, 1.0), art.parts[first + i][1], rig, i))
    return out


def corners(art, d):
    """Las cuatro esquinas en el mundo de un `Drawn`: arriba izquierda, arriba derecha, abajo derecha, abajo izquierda."""
    s = art.sprites[d.sprite]
    x, y, k = -s['pivot'][0] * s['scale'], s['pivot'][1] * s['scale'], s['scale']
    x1, y1 = x + s['w'] * k, y - s['h'] * k
    return [apply(d.at, *p) for p in ((x, y), (x1, y), (x1, y1), (x, y1))]
