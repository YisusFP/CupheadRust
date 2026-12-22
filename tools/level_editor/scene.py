"""Lo que se ve en la arena, como figuras en coordenadas del mundo, y que pasa al tocarlas y arrastrarlas."""
import math
from dataclasses import dataclass, replace

from . import poses, reach
from .poses import angle_of, in_phase, num, polar, variant
from .schema import get, tidy

PLAYER = ('jugador',)  # no es parte del nivel: a el apuntan los haces y lo persiguen los esbirros
PLAYER_HALF = 25, 52.5


@dataclass(frozen=True)
class Shape:
    kind: str  # box (x0 y0 x1 y1), circle (x y r), poly, line, arrow, dot (punto de agarre) o text (x y)
    pts: tuple
    style: str  # nombre en theme.STYLES
    ref: tuple = None  # que se selecciona al tocarla (None = adorno)
    part: str = 'pos'  # que se mueve al arrastrarla: pos, p0, p1, end, tip o size
    moves: tuple = None  # a quien mueve, si no es a `ref`
    at: tuple = None  # punto del mundo que se arrastra
    center: tuple = None  # desde donde se miden `tip` y `size`
    text: str = ''


def box(x, y, hw, hh, style, ref=None, **kw):
    return Shape('box', (x - hw, y - hh, x + hw, y + hh), style, ref, at=(x, y), **kw)


def dot(x, y, style, ref, part='pos', **kw):
    return Shape('dot', (x, y), style, ref, part, at=(x, y), **kw)


def text(x, y, words, style='label'):
    return Shape('text', (x, y), style, text=words)


def size_dot(x, y, hw, hh, ref, moves=None):
    return dot(x + hw, y + hh, 'size', ref, 'size', center=(x, y), moves=moves)


def _arena(a):
    x0, x1, y0, y1 = a['min_x'], a['max_x'], a['ground_y'], a['ceiling_y']
    pit = a.get('hazard_floor')
    yield Shape('box', (x0, y0, x1, y1), 'arena')
    yield Shape('line', (x0, y0, x1, y0), 'pit' if pit else 'ground')
    yield text(x0 + 6, y0 - 6, 'foso: tocarlo quita un golpe' if pit else 'suelo', 'note')


def _boss(level, ph, pose, sel):
    b, (x, y, move) = level['boss'], pose.boss
    drags = ('boss',) if move is None else ('moves', move)
    style = 'body_hurt' if poses.simple_body(level) else 'body'
    yield replace(box(x, y, b['half_w'], b['half_h'], style, ('boss',)), moves=drags)
    yield text(x - b['half_w'] + 5, y + b['half_h'] - 4, 'jefe')
    if sel == ('boss',):
        yield size_dot(x, y, b['half_w'], b['half_h'], ('boss',))


def _moves(level, ph):
    """El camino del jefe en la fase: una flecha por movimiento, en el orden en que salen la primera vez."""
    moves = level.get('moves', [])
    here = sorted((max(num(m, 'at_time'), 0), i) for i, m in enumerate(moves) if in_phase(m, ph))
    x, y = poses.boss_start(level, ph)
    if here:
        yield dot(x, y, 'start', ('boss',)) if (x, y) == (level['boss']['x'], level['boss']['y']) else \
            Shape('dot', (x, y), 'start')
    for _, i in here:
        m = moves[i]
        to = num(m, 'x'), num(m, 'y')
        yield Shape('arrow', (x, y, *to), 'move' if num(m, 'secs') > 0 else 'jump', ('moves', i), at=to)
        yield dot(*to, 'move', ('moves', i))
        yield text(to[0] + 9, to[1] + 4, f'mov {i}', 'note')
        x, y = to


def _plats(level, pose, sel):
    for p in pose.plats:
        spec, ref = level['platforms'][p.i], ('platforms', p.i)
        x0, y0, x1, y1 = (num(spec, n) for n in ('x0', 'y0', 'x1', 'y1'))
        if poses.travels(spec):
            yield Shape('line', (x0, y0, x1, y1), 'route', ref, at=(x0, y0))
            yield dot(x1, y1, 'plat', ref, 'p1')
            yield dot(x0, y0, 'plat', ref, 'p0')
        yield Shape('box', (p.x - p.half_w, p.y - 14, p.x + p.half_w, p.y), 'plat', ref, at=(p.x, p.y))
        yield text(p.x - p.half_w + 4, p.y - 1, f'plat {p.i}')
        if sel == ref:
            yield dot(p.x + p.half_w, p.y, 'size', ref, 'size', center=(p.x, p.y))


def _hit(h, ref, style, **kw):
    if h.circle:
        return Shape('circle', (h.x, h.y, h.hw), style, ref, at=(h.x, h.y), **kw)
    return box(h.x, h.y, h.hw, h.hh, style, ref, **kw)


def _hits(level, pose, sel):
    x, y = pose.boss[:2]
    for h in pose.hits:
        ref, spec = ('hitboxes', h.i), level['hitboxes'][h.i]
        mine = sel[:2] == ref
        if h.on or mine:
            style = h.role if h.on else 'off'
            yield _hit(h, ref, style + '_gated' * (h.gated and h.on))
            yield text(h.x - h.hw + 4, h.y + h.hh - 3, f'caja {h.i}' + (' (cerrada)' if h.gated else ''))
        keys = spec.get('keys', [])
        if mine and not keys:
            r = h.hw * math.sqrt(0.5)
            yield size_dot(h.x, h.y, r, r, ref) if h.circle else size_dot(h.x, h.y, h.hw, h.hh, ref)
        if mine and keys:  # el recorrido del clip, con una clave por punto
            spots = [(x + num(k, 'ox'), y + num(k, 'oy')) for k in keys]
            if len(spots) > 1:
                yield Shape('line', tuple(c for s in spots for c in s), 'route')
            for i, (kx, ky) in enumerate(spots):
                key = (*ref, 'keys', i)
                if sel == key:
                    k = keys[i]
                    kh = h._replace(x=kx, y=ky, hw=num(k, 'hw_or_r'), hh=num(k, 'hw_or_r' if h.circle else 'hh'))
                    yield _hit(kh, key, 'key_box')
                    c = math.sqrt(0.5) if h.circle else 1
                    yield size_dot(kx, ky, kh.hw * c, kh.hh * c, key)
                yield dot(kx, ky, 'key', key)


def _beams(pose, sel):
    for b in pose.beams:
        ref = ('beams', b.i)
        if not b.on and sel != ref:
            continue
        tip = polar(b.x, b.y, b.angle, b.length)
        dx, dy = polar(0, 0, b.angle + 90, b.width / 2)
        pts = (b.x + dx, b.y + dy, tip[0] + dx, tip[1] + dy, tip[0] - dx, tip[1] - dy, b.x - dx, b.y - dy)
        yield Shape('poly', pts, 'beam' if b.active else 'beam_warn' if b.on else 'off', ref, at=(b.x, b.y))
        yield text(b.x + 8, b.y - 8, f'haz {b.i}' + (' (aviso)' if b.on and not b.active else ''))
        yield dot(b.x, b.y, 'beam', ref)
        if sel == ref:
            yield dot(*tip, 'size', ref, 'tip', center=(b.x, b.y))


def _minions(level, ph, pose, sel):
    for i, m in enumerate(level.get('minions', [])):
        if not in_phase(m, ph):
            continue
        ref, (kind, d) = ('minions', i), variant(m.get('motion', 'patrol'))
        x, y = num(m, 'x'), num(m, 'y')
        if m.get('from_boss'):
            x, y = x + pose.boss.x, y + pose.boss.y
        if kind == 'patrol' and num(d, 'secs') > 0:
            end = x + num(d, 'dx'), y + num(d, 'dy')
            yield Shape('line', (x, y, *end), 'route', ref, at=(x, y))
            yield dot(*end, 'minion', ref, 'end')
        yield box(x, y, num(m, 'half_w'), num(m, 'half_h'), 'spawn', ref)
        if sel == ref:
            yield size_dot(x, y, num(m, 'half_w'), num(m, 'half_h'), ref)
    for m in pose.minions:
        pink = level['minions'][m.i].get('parryable')
        yield box(m.x, m.y, m.half_w, m.half_h, 'minion_pink' if pink else 'minion', ('minions', m.i))
        yield text(m.x - m.half_w + 3, m.y + m.half_h - 2, f'esb {m.i}')


def _switches(level, pose):
    for s in pose.switches:
        style = 'switch' if s.ready else 'switch_off'
        yield Shape('circle', (s.x, s.y, s.radius), style, ('switches', s.i), at=(s.x, s.y))
        act = level['switches'][s.i]['action']
        what = f'plat {num(act, "plat_idx", 0)}' if act['type'] == 'move_platform' else f'caja {num(act, "box_idx", 0)}'
        yield text(s.x + s.radius + 4, s.y + 8, f'int {s.i} → {what}', 'note')


def _trigger(level, pose, sel):
    """De donde sale el disparador seleccionado (la lluvia cae del techo y no sale de un punto)."""
    if sel[:1] == ('triggers',):
        t = level['triggers'][sel[1]]
        if t.get('kind') != 'rain':
            x, y = pose.boss.x + num(t, 'spawn_dx'), pose.boss.y + num(t, 'spawn_dy')
            yield Shape('circle', (x, y, num(t, 'radius')), 'shot', sel, at=(x, y))
            yield dot(x, y, 'shot', sel)


def build(level, ph, t, player=None, sel=()):
    """Las figuras de un instante, de atras hacia adelante. `sel` agrega los puntos de agarre de lo seleccionado."""
    player, sel = player or poses.default_player(level), sel or ()
    return _level(level, ph, poses.pose(level, ph, t, player), sel) + [box(*player, *PLAYER_HALF, 'player', PLAYER)]


def _level(level, ph, pose, sel):
    parts = (_arena(level['arena']), _boss(level, ph, pose, sel), _hits(level, pose, sel), _beams(pose, sel),
             _plats(level, pose, sel), _minions(level, ph, pose, sel), _switches(level, pose), _moves(level, ph),
             _trigger(level, pose, sel))
    return [s for part in parts for s in part]


def replay(trace, k, sel=()):
    """Las figuras del cuadro `k` de una simulacion: lo mismo, mas los proyectiles, el jugador y sus balas. Tocar un
    proyectil elige el disparador que lo lanzo."""
    f = trace.frames[k]
    out = _level(trace.level, f['ph'], trace.pose(k), sel or ())
    out += [Shape('circle', (x, y, 5), 'bullet') for x, y in f.get('d', ())]
    x, y, w, h, hit = f['j']
    lately = any(g['j'][4] for g in trace.frames[max(k - 20, 0):k + 1])
    out.append(box(x, y, w, h, 'player_hit' if hit or lately else 'player_real'))
    out += [Shape('circle', (px, py, r), 'proj_pink' if kind == 2 else 'proj', ('triggers', int(i)))
            for i, px, py, r, kind in f.get('p', ())]
    if f['b'][5]:
        out.append(text(f['b'][0] - 40, f['b'][1], 'cambio de fase'))
    return out


def reach_guide(level, ph, t, player):
    """Hasta donde llega el jugador de referencia: los tres arcos a cada lado y, junto a cada plataforma, como se sube a
    ella caminando y saltando desde donde el esta parado."""
    a, (x, y) = level['arena'], player
    feet, out = y - reach.FEET, []
    room = 1 if x < (a['min_x'] + a['max_x']) / 2 else -1  # las medidas van en el arco que tiene mas lugar
    for name, steps in reach.arcs().items():
        for side in (-1, 1):
            # la subida es la del salto normal: los otros se dibujan desde el punto alto
            pts = [(x + side * dx, feet + dy) for dx, dy in reach.until(steps, a['ground_y'] - feet)]
            pts = [(min(max(px, a['min_x']), a['max_x']), py) for px, py in pts[0 if name == 'jump' else reach.peak():]]
            if len(pts) > 1:
                out.append(Shape('line', tuple(c for p in pts for c in p), f'reach_{name}'))
    tall, high, far = reach.height('jump'), reach.height('parry'), reach.width('dash')
    side_x = x + room * reach.arcs()['jump'][reach.peak()][0]
    limit = feet + reach.highest()
    out += [Shape('line', (side_x - 70, limit, side_x + 70, limit), 'reach_limit'),
            text(side_x - 40, limit + 20, f'salto: {tall:.0f} px de alto', 'reach_jump'),
            text(side_x + room * 100 - 40, feet + high + 20, f'salto + parry: {high:.0f} px de alto', 'reach_parry'),
            text(x + room * far - (room > 0) * 150, feet + 40, f'salto + dash: {far:.0f} px de largo', 'reach_dash')]
    plats = poses.pose(level, ph, t, player).plats
    here, source = reach.standing(a, plats, x, feet)
    for p in plats:
        if source and p.i != here:
            how = reach.reachable(source, reach.spot_of(a, p.x, p.y, p.half_w))
            words = {'jump': 'llega con salto', 'dash': 'llega con salto + dash', None: 'no llega'}[how]
            out.append(text(p.x - p.half_w + 4, p.y - 15, words, f'reach_{how or "none"}'))
    return out


# ---- mouse

def _near_line(pts, x, y):
    """Distancia de un punto a una linea quebrada."""
    best = math.inf
    for ax, ay, bx, by in zip(pts[0::2], pts[1::2], pts[2::2], pts[3::2]):
        dx, dy = bx - ax, by - ay
        k = min(max(((x - ax) * dx + (y - ay) * dy) / (dx * dx + dy * dy or 1), 0), 1)
        best = min(best, math.hypot(x - ax - dx * k, y - ay - dy * k))
    return best


def _touches(s, x, y, px):
    p = s.pts
    if s.kind == 'box':
        return p[0] - px <= x <= p[2] + px and p[1] - px <= y <= p[3] + px
    if s.kind == 'circle':
        return math.hypot(x - p[0], y - p[1]) <= p[2] + px
    if s.kind == 'dot':
        return math.hypot(x - p[0], y - p[1]) <= 8 * px
    if s.kind == 'poly':
        inside = sum((ay > y) != (by > y) and x < (bx - ax) * (y - ay) / (by - ay) + ax
                     for ax, ay, bx, by in zip(p[0::2], p[1::2], p[2::2] + p[:1], p[3::2] + p[1:2]))
        return inside % 2 == 1 or _near_line(p + p[:2], x, y) <= 3 * px
    return s.kind in ('line', 'arrow') and _near_line(p, x, y) <= 5 * px


def under(shapes, x, y, px=1.0):
    """Figuras bajo el punto, la mejor primero: puntos de agarre y luego de adelante hacia atras. `px`: un pixel."""
    hits = [s for s in reversed(shapes) if s.ref and _touches(s, x, y, px)]
    return sorted(hits, key=lambda s: s.kind != 'dot')


def pick(shapes, x, y, px=1.0, sel=None, deeper=False):
    """La figura que se toca. Lo seleccionado gana, para poder arrastrarlo aunque algo lo tape; `deeper` pasa a la que
    sigue debajo."""
    hits = under(shapes, x, y, px)
    mine = [s for s in hits if s.ref == sel]
    if deeper:
        refs = list(dict.fromkeys(s.ref for s in hits))
        after = refs[(refs.index(sel) + 1) % len(refs)] if sel in refs else refs[0] if refs else None
        return next((s for s in hits if s.ref == after), None)
    return (mine or hits or [None])[0]


def snapped(shape, dx, dy, grid):
    """El arrastre corregido para que el punto arrastrado caiga en la cuadricula (0 = sin cuadricula)."""
    if grid:
        x, y = shape.at
        dx, dy = round((x + dx) / grid) * grid - x, round((y + dy) / grid) * grid - y
    return dx, dy


def _shift(el, dx, dy, *pairs):
    for nx, ny in pairs:
        el[nx], el[ny] = tidy(num(el, nx) + dx), tidy(num(el, ny) + dy)


def drag(level, shape, dx, dy):
    """Aplica al nivel el arrastre de una figura, medido desde donde empezo."""
    ref = shape.moves or shape.ref
    el, table = get(level, ref), ref[2] if len(ref) == 4 else ref[0]
    if shape.part == 'size':
        w = tidy(max(abs(shape.at[0] + dx - shape.center[0]), 1), 1)
        h = tidy(max(abs(shape.at[1] + dy - shape.center[1]), 1), 1)
        circle = 'hitboxes' in ref and variant(level['hitboxes'][ref[1]]['shape'])[0] == 'circle'
        _resize(el, table, w, h, tidy(math.hypot(w, h), 1) if circle else None)
    elif shape.part == 'tip':
        x, y = shape.at[0] - shape.center[0], shape.at[1] - shape.center[1]
        turn = angle_of(x + dx, y + dy) - angle_of(x, y) if x or y else 0
        el['angle'] = tidy((num(el, 'angle') + turn + 180) % 360 - 180, 1)
        el['length'] = tidy(math.hypot(x + dx, y + dy), 1)
    elif shape.part == 'end':
        _shift(el['motion'], dx, dy, ('dx', 'dy'))
    elif table == 'platforms':
        ends = {'p0': [('x0', 'y0')], 'p1': [('x1', 'y1')]}.get(shape.part, [('x0', 'y0'), ('x1', 'y1')])
        _shift(el, dx, dy, *ends[:2 if poses.travels(el) else 1])
    elif table == 'hitboxes' and el.get('keys'):  # sin elegir una clave se mueve el clip entero
        for k in el['keys']:
            _shift(k, dx, dy, ('ox', 'oy'))
    else:
        names = {'hitboxes': ('ox', 'oy'), 'keys': ('ox', 'oy'), 'beams': ('ox', 'oy'),
                 'triggers': ('spawn_dx', 'spawn_dy')}
        _shift(el, dx, dy, names.get(table, ('x', 'y')))


def _resize(el, table, w, h, radius):
    """`radius` solo en los circulos; su punto de agarre esta a 45 grados."""
    if table == 'platforms':
        el['half_w'] = w
    elif table == 'keys':
        el.update({'hw_or_r': radius} if radius else {'hw_or_r': w, 'hh': h})
    elif table == 'hitboxes':
        el['shape'] = {'type': 'circle', 'r': radius} if radius else {'type': 'box', 'hw': w, 'hh': h}
    else:
        el['half_w'], el['half_h'] = w, h
