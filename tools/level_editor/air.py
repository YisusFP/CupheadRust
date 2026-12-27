"""Lo que un nivel de avion agrega a la arena: las rutas con sus puntos y el inicio del avion."""
import math

from .. import chlvl
from . import flight
from .poses import flying, in_phase, num
from .schema import tidy
from .shapes import Shape, dot, text


def used(level, ph):
    """{ruta: por quien va} en la fase."""
    out = {}
    for table, who, none in (('waves', 'oleada', chlvl.NO_ROUTE), ('rides', 'jefe', 0)):
        for i, el in enumerate(level.get(table, [])):
            if in_phase(el, ph):
                out.setdefault(num(el, 'route', none), []).append(f'{who} {i}')
    return out


def _chosen(level, sel):
    """La ruta de lo que esta seleccionado: ella misma, o la de esa oleada o recorrido."""
    if sel[:1] == ('routes',):
        return sel[1]
    if sel[:1] in (('waves',), ('rides',)):
        return num(level[sel[0]][sel[1]], 'route', chlvl.NO_ROUTE if sel[0] == 'waves' else 0)
    return None


def shapes(level, ph, pose, sel):
    here, mine = used(level, ph), _chosen(level, sel)
    for i, route in enumerate(level.get('routes', [])):
        if i not in here and i != mine:
            continue
        ref, origin = ('routes', i), flight.spawn_of(level, i, pose.boss[:2])
        line = flight.outline(route, origin)
        if not line:
            continue
        base = origin if route.get('relative') else (0, 0)
        pts = [(base[0] + x, base[1] + y) for x, y in flight.points(route)]
        style = 'path_on' if i == mine else 'path'
        if len(line) > 1:
            yield Shape('line', tuple(c for p in line for c in p), style, ref, at=pts[0])
            (ax, ay), (bx, by) = line[len(line) // 2 - 1], line[len(line) // 2]
            yield Shape('arrow', (ax, ay, ax + (bx - ax) * 0.9, ay + (by - ay) * 0.9), style, ref, at=pts[0])
        yield text(line[0][0] + 8, line[0][1] + 18, f'ruta {i}' + ''.join(f'  ·  {w}' for w in here.get(i, ())), 'note')
        if i != mine:
            continue
        if flight.closed(route) and len(pts) > 1:
            (cx, cy), (rx, ry) = pts[0], flight.points(route)[1]
            yield dot(cx, cy, 'path_on', ref, 'pt0')
            yield dot(cx + rx, cy + ry, 'size', ref, 'size', center=(cx, cy))
            continue
        for k, (x, y) in enumerate(pts):
            yield dot(x, y, 'path_on', ref, f'pt{k}')
            yield text(x + 8, y - 6, str(k), 'note')
    if flying(level):
        at = num(level['flight'], 'start_x', -300.0), num(level['flight'], 'start_y')
        yield dot(*at, 'start', ('flight',))
        yield text(at[0] + 9, at[1] + 6, 'inicio del avión', 'note')


def drag(el, shape, dx, dy):
    """Arrastra una ruta entera, uno de sus puntos, los radios de una cerrada o el inicio del avion."""
    if shape.ref == ('flight',):
        el.update(start_x=tidy(shape.at[0] + dx), start_y=tidy(shape.at[1] + dy))
        return
    pts = el['points']
    if shape.part == 'size':
        pts[1] = [tidy(max(abs(shape.at[n] + d - shape.center[n]), 1), 1) for n, d in enumerate((dx, dy))]
        return
    moved = [int(shape.part[2:])] if shape.part.startswith('pt') else range(1 if flight.closed(el) else len(pts))
    for k in moved:
        pts[k] = [tidy(pts[k][0] + dx), tidy(pts[k][1] + dy)]


def toggle_point(route, origin, x, y, near):
    """Doble clic: quita el punto que se toca (quedan dos al menos), o agrega uno ahi, entre los dos mas cercanos.
    False = no se puede."""
    pts, base = route.setdefault('points', []), origin if route.get('relative') else (0, 0)
    if flight.closed(route):
        return False
    x, y = x - base[0], y - base[1]
    hit = [k for k, p in enumerate(pts) if math.dist(p, (x, y)) <= near]
    if hit:
        if len(pts) <= 2:
            return False
        del pts[hit[0]]
        return True

    def detour(k):  # lo que alarga el camino ponerlo antes del punto `k`
        if k in (0, len(pts)):
            return math.dist(pts[min(k, len(pts) - 1)], (x, y))
        return math.dist(pts[k - 1], (x, y)) + math.dist((x, y), pts[k]) - math.dist(pts[k - 1], pts[k])
    at = min(range(len(pts) + 1), key=detour) if pts else 0
    pts.insert(at, [tidy(x, 0), tidy(y, 0)])
    return True
