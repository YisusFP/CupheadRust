"""Donde esta cada cosa del nivel en el segundo `t` de la fase `ph`, con las reglas de core/src/levels.

Los eventos salen en el mismo cuadro que en el juego (o uno antes: asi lo que toca en `t` ya se ve en `t`).
Dos cosas dependen de como se juegue la pelea y aqui se suponen:
- una fase despues de la 0 empieza con el jefe donde lo deja el ultimo movimiento o recorrido de las anteriores;
- las plataformas empiezan su recorrido al empezar la fase (en el juego no se reinician al cambiar de fase).
Nadie dispara ni hace parry: los esbirros solo se van por `ttl`, y las cajas `gated` y las plataformas `manual` esperan.
"""
import math
import struct
from bisect import bisect_left, bisect_right
from collections import namedtuple
from functools import lru_cache
from itertools import accumulate, repeat

FPS, MAX_T = 60, 120
CULL_MARGIN, MAX_MINIONS = 400, 32  # custom.rs


def f32(v):
    return struct.unpack('<f', struct.pack('<f', v))[0]


# El reloj del juego suma 1/60 en f32: su redondeo decide si un evento sale en un cuadro o en el siguiente.
CLOCK = list(accumulate(repeat(f32(1 / FPS), MAX_T * FPS + 1), lambda a, b: f32(a + b), initial=0.0))

# move, ride: el movimiento o el recorrido que lo puso ahi (los dos None = sigue donde empezo la fase)
Boss = namedtuple('Boss', 'x y move ride', defaults=(None,))
Plat = namedtuple('Plat', 'i x y half_w')
Hit = namedtuple('Hit', 'i x y hw hh circle role gated on')
Beam = namedtuple('Beam', 'i x y angle length width on active progress')
Minion = namedtuple('Minion', 'i x y half_w half_h hp age vx vy', defaults=(0.0, 0.0, 0.0))
Switch = namedtuple('Switch', 'i x y radius ready', defaults=(True,))
Pose = namedtuple('Pose', 'boss plats hits beams minions switches')


def num(el, name, default=0.0):
    return el.get(name, default)


def in_phase(el, ph):
    phases = el.get('phases', 'all')
    return phases == 'all' or ph in phases


def variant(value):
    """(nombre, datos) de un campo con variantes, que en el .json puede ser solo el nombre."""
    return (value['type'], value) if isinstance(value, dict) else (value, {})


def ease(name, p):
    if name == 'in_out_sine':
        return (1 - math.cos(math.pi * p)) / 2
    return math.sin(p * math.pi / 2) if name == 'out_sine' else p


def mix(a, b, k):
    return a + (b - a) * k


def angle_of(dx, dy):
    return math.degrees(math.atan2(dy, dx))


def polar(x, y, angle, length):
    a = math.radians(angle)
    return x + math.cos(a) * length, y + math.sin(a) * length


def period(el):
    """Segundos entre repeticiones (0 = una sola vez), ya con los limites que pone `sanitized`."""
    rep = num(el, 'repeat_every')
    return max(rep, 1 / FPS, max(num(el, 'telegraph_secs'), 0) + max(num(el, 'active_secs'), 0)) if rep > 0 else 0


def frames(secs):
    """Cuadros que tarda en cumplirse un tiempo."""
    return bisect_left(CLOCK, f32(min(max(secs, 0), 1e9)))


@lru_cache(512)
def _calendar(at, rep):
    """Cuadros en los que le toca a algo, hasta MAX_T."""
    out, following = [], f32(at)
    while following <= MAX_T:
        out.append(max(frames(following) - 1, 0))
        if not rep:
            break
        following = f32(following + f32(rep))
    return out


def starts(el, t):
    """Cuadros, hasta el segundo `t`, en los que le toca a un elemento de la linea de tiempo."""
    days = _calendar(min(max(num(el, 'at_time'), 0), 1e9), min(period(el), 1e9))
    return days[:bisect_right(days, int(t * FPS + 1e-6))]


def boss_start(level, ph):
    """Donde esta el jefe al empezar la fase."""
    boss = level['boss']
    for before in range(ph - 1, -1, -1):
        last = [(max(num(m, 'at_time'), 0), table, i) for table in ('moves', 'rides')
                for i, m in enumerate(level.get(table, [])) if in_phase(m, before)]
        if last:
            _, table, i = max(last)
            m = level[table][i]
            if table == 'moves':
                return num(m, 'x'), num(m, 'y')
            route = flight.find(level, num(m, 'route', 0))
            if route:
                return flight.at(route, flight.secs_of(route) if flight.once(route) else 0, (boss['x'], boss['y']))
    return boss['x'], boss['y']


def boss_at(level, ph, t):
    x, y = boss_start(level, ph)
    events = sorted((s, table, i) for table in ('moves', 'rides') for i, m in enumerate(level.get(table, []))
                    if in_phase(m, ph) for s in starts(m, t))
    for n, (start, table, i) in enumerate(events):
        # uno nuevo corta al que va en curso
        m, end = level[table][i], events[n + 1][0] if n + 1 < len(events) else t * FPS
        if table == 'rides':
            x, y = flight.ride_at(level, m, x, y, (end - start) / FPS) or (x, y)
            continue
        secs = num(m, 'secs')
        k = ease(m.get('ease'), min((end - start) / FPS / secs, 1)) if secs > 0 else 1
        x, y = mix(x, num(m, 'x'), k), mix(y, num(m, 'y'), k)
    table, i = events[-1][1:] if events else ('', None)
    return Boss(x, y, i if table == 'moves' else None, i if table == 'rides' else None)


def travels(p):
    """La plataforma usa su segundo punto."""
    return num(p, 'secs') > 0 or p.get('manual', False)


def plat_at(p, t):
    x0, y0, secs = num(p, 'x0'), num(p, 'y0'), num(p, 'secs')
    if secs <= 0 or p.get('manual'):
        return x0, y0
    leg = max(frames(secs), 1) / FPS  # cada trayecto termina en un cuadro entero
    n = int(t / leg + 1e-6)
    ends = (x0, y0), (num(p, 'x1'), num(p, 'y1'))
    (ax, ay), (bx, by) = ends if n % 2 == 0 else ends[::-1]
    k = ease(p.get('ease'), min(max(t - n * leg, 0) / secs, 1))
    return mix(ax, bx, k), mix(ay, by, k)


def clip_time(box, t):
    """El reloj del clip de una caja en el segundo `t` de la fase."""
    keys = box.get('keys', [])
    length = num(box, 'length') if num(box, 'length') > 0 else num(keys[-1], 't') if keys else 0
    if not box.get('looping'):
        return min(t, length)
    return t % length if length > 0 else 0.0


def sample(box, t):
    """La clave que vale en `t`, ya interpolada (dict con los campos de una clave). Una caja fija da la suya."""
    keys, (kind, dims) = box.get('keys', []), variant(box['shape'])
    if not keys:
        w = num(dims, 'r') if kind == 'circle' else num(dims, 'hw')
        return dict(t=0.0, ox=num(box, 'ox'), oy=num(box, 'oy'), hw_or_r=w, hh=num(dims, 'hh'), enabled=True)
    t = clip_time(box, t)
    i = max((i for i, k in enumerate(keys) if num(k, 't') <= t), default=None)
    a = keys[i or 0]
    out = {n: num(a, n) for n in ('t', 'ox', 'oy', 'hw_or_r', 'hh')} | {'enabled': a.get('enabled', False)}
    if i is not None and i + 1 < len(keys) and a.get('interp', 'step') != 'step':
        b = keys[i + 1]
        k = ease(a['interp'], (t - out['t']) / (num(b, 't') - out['t']))
        out.update({n: mix(out[n], num(b, n), k) for n in ('ox', 'oy', 'hw_or_r', 'hh')})
    return out


def hit_at(i, box, x, y, t):
    """La caja `i` con el jefe en (`x`, `y`). `on` = su clip la tiene encendida."""
    k, circle = sample(box, t), variant(box['shape'])[0] == 'circle'
    w, h = max(k['hw_or_r'], 0), max(k['hw_or_r'] if circle else k['hh'], 0)
    role, gated = box.get('role', 'hurt'), box.get('gated', False)
    return Hit(i, x + k['ox'], y + k['oy'], w, h, circle, role, gated, k['enabled'])


def simple_body(level):
    """Sin ninguna caja que reciba balas, las recibe el cuerpo de `boss`."""
    return all(b.get('role', 'hurt') == 'hazard' for b in level.get('hitboxes', []))


def beam_at(level, i, ph, t, player):
    """El haz `i`: su aviso o disparo en curso o, si esta apagado (`on` False), como sale desde donde esta el jefe."""
    b = level['beams'][i]
    warn, live = max(num(b, 'telegraph_secs'), 0), max(num(b, 'active_secs'), 0)
    begun = starts(b, t)
    age = t * FPS - begun[-1] if begun else math.inf
    on = age < frames(warn + live)
    angle, moving = num(b, 'angle'), b.get('anchor', 'boss') == 'boss'

    def origin(at):
        boss = boss_at(level, ph, at) if moving else (0, 0)
        return boss[0] + num(b, 'ox'), boss[1] + num(b, 'oy')
    x, y = origin(t)
    if b.get('aim'):  # apunta una sola vez, al empezar el aviso
        ax, ay = origin(begun[-1] / FPS) if on else (x, y)
        angle += angle_of(player[0] - ax, player[1] - ay)
    active = on and age >= frames(warn)
    span = (age / FPS - warn) / live if active and live else age / FPS / warn if on and warn else 0
    return Beam(i, x, y, angle, num(b, 'length'), num(b, 'width'), on, active, span)


def minion_at(level, m, i, born, ph, t, player, route=None, shift=(0, 0)):
    """Un esbirro que aparecio en el cuadro `born`, o None si ya se fue. `route` y `shift` son los de su oleada."""
    age, arena, ttl = t - born / FPS, level['arena'], num(m, 'ttl')
    if ttl > 0 and t * FPS - born >= frames(ttl) - 1e-6:
        return None
    x, y = num(m, 'x') + shift[0], num(m, 'y') + shift[1]
    if m.get('from_boss'):
        boss = boss_at(level, ph, born / FPS)
        x, y = x + boss.x, y + boss.y
    kind, d = variant(m.get('motion', 'patrol'))
    if route is not None:
        if flight.done(route, age):
            return None
        x, y = flight.at(route, age, (x, y))
    elif kind == 'patrol' and num(d, 'secs') > 0:
        u = age / d['secs'] % 2
        k = ease('in_out_sine', u if u <= 1 else 2 - u)
        x, y = x + num(d, 'dx') * k, y + num(d, 'dy') * k
    elif kind == 'chase':
        dx, dy = player[0] - x, player[1] - y if d.get('fly') else 0
        far = math.hypot(dx, dy)
        k = min(num(d, 'speed') * age / far, 1) if far > 0 else 0
        x, y = x + dx * k, y + dy * k
    elif kind == 'fall':
        x, y = x + num(d, 'vx') * age, y - num(d, 'gravity') * age * age / 2
        if not arena.get('hazard_floor') and age > 0:
            y = max(y, arena['ground_y'] + num(m, 'half_h'))
    if not (arena['min_x'] - CULL_MARGIN <= x <= arena['max_x'] + CULL_MARGIN
            and arena['ground_y'] - CULL_MARGIN <= y <= arena['ceiling_y'] + CULL_MARGIN):
        return None
    return Minion(i, x, y, num(m, 'half_w'), num(m, 'half_h'), num(m, 'hp', 1.0))


def minions_at(level, ph, t, player):
    alive, specs = [], level.get('minions', [])  # (nacimiento, ficha, ruta, corrimiento) de los que siguen vivos
    births = [(s, i, None, (0, 0)) for i, m in enumerate(specs) if in_phase(m, ph) for s in starts(m, t)]
    births += [b for b in flight.births(level, ph, t) if b[1] < len(specs)]

    def at(one, when):
        born, i, route, shift = one
        return minion_at(level, specs[i], i, born, ph, when, player, route, shift)
    for new in sorted(births, key=lambda b: b[0]):
        most = num(specs[new[1]], 'max_alive', 0)
        if most or len(alive) >= MAX_MINIONS:  # solo entonces importa cuantos quedan
            alive = [a for a in alive if at(a, new[0] / FPS)]
        if len(alive) < MAX_MINIONS and not (most and sum(a[1] == new[1] for a in alive) >= most):
            alive.append(new)
    found = []
    for a in alive:
        if m := at(a, t):
            was, age = at(a, t - 1 / FPS), t - a[0] / FPS
            vx, vy = ((m.x - was.x) * FPS, (m.y - was.y) * FPS) if was and age > 1 / FPS else (0.0, 0.0)
            found.append(m._replace(age=age, vx=vx, vy=vy))
    return found


def switch_at(level, i, ph, t, boss):
    """El interruptor `i`, o None si va en una plataforma que no existe en esta fase."""
    s, plats = level['switches'][i], level.get('platforms', [])
    where, data = variant(s.get('anchor', 'arena'))
    x, y = (0, 0) if where == 'arena' else boss[:2]
    if where == 'plat':
        p = num(data, 'plat_idx', 0)
        if p >= len(plats) or not in_phase(plats[p], ph):
            return None
        x, y = plat_at(plats[p], t)
    return Switch(i, x + num(s, 'x'), y + num(s, 'y'), num(s, 'radius'))


def flying(level):
    """El jugador va en avion."""
    return level.get('flight', {}).get('on', False)


def default_player(level):
    """Centro de un jugador donde empieza: el avion, el suelo o, si es un foso, la primera plataforma."""
    a, plats = level['arena'], level.get('platforms', [])
    if flying(level):
        return num(level['flight'], 'start_x', -300.0) - 10, num(level['flight'], 'start_y') + 20  # centro de su caja
    if a.get('hazard_floor') and plats:
        return num(plats[0], 'x0'), num(plats[0], 'y0') + 62
    return mix(a['min_x'], a['max_x'], 0.2), a['ground_y'] + 62


def pose(level, ph, t, player=None):
    """Todo lo que existe en la fase `ph` en el segundo `t`. Los haces y cajas apagados van con `on` en False."""
    player = player or default_player(level)
    here = {n: [(i, e) for i, e in enumerate(level.get(n, [])) if in_phase(e, ph)]
            for n in ('platforms', 'hitboxes', 'beams', 'switches')}
    boss = boss_at(level, ph, t)
    switches = (switch_at(level, i, ph, t, boss) for i, _ in here['switches'])
    return Pose(boss, [Plat(i, *plat_at(p, t), num(p, 'half_w')) for i, p in here['platforms']],
                [hit_at(i, b, boss.x, boss.y, t) for i, b in here['hitboxes']],
                [beam_at(level, i, ph, t, player) for i, _ in here['beams']],
                minions_at(level, ph, t, player), [s for s in switches if s])


from . import flight  # noqa: E402  (usa las cuentas de arriba)
