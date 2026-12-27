"""Que dibujos hay en la arena en un instante: viste una `Pose` con el arte.json, con las reglas de custom/scene.rs.

Al editar no se sabe que elige cada grupo ni cuando muere el jefe, asi que los ataques salen a la hora de su reloj y los
trajes de cambio de fase y de derrota no se ven (estan en la ventana de titeres).
"""
import math

from ..charte import ANY, FACES, ROLES
from . import poses, puppets
from .poses import FPS, _calendar, num, period, polar
from .puppets import trs

HALF_SCREEN = 640
SOURCE = {'trigger': 'triggers', 'group': 'groups', 'beam': 'beams', 'move': 'moves', 'ride': 'rides'}


class Dresser:
    def __init__(self, art, level, ph, t):
        self.art, self.level, self.ph, self.t, self.out = art, level, ph, t, []

    def find(self, role, index):
        role = ROLES.index(role)
        fits = [b for b in self.art.binds if b[0] == role and b[1] in (index, ANY) and b[2] >> self.ph & 1]
        return min(fits, key=lambda b: b[1] == ANY, default=None)

    def puppet(self, rig, clip, t, at, z, alpha=1.0):
        self.out += puppets.draw(self.art, rig, puppets.locals_of(self.art, rig, clip, t), at, z, alpha)

    def wear(self, role, index, x, y, size, t, v=(0, 0)):
        b = self.find(role, index)
        if not b:
            return
        _, _, _, face, rig, clip, z, w, h, scale, _, spin = b
        sx, sy = (size[0] / w if w > 0 else 1) * scale, (size[1] / h if h > 0 else 1) * scale
        deg = spin * t
        if FACES[face] == 'flip' and v[0] > 1:
            sx = -sx
        elif FACES[face] == 'heading' and v != (0, 0):
            deg += math.degrees(math.atan2(v[1], v[0])) - 180
        self.puppet(rig, clip, t, trs(x, y, deg, sx, sy), z)

    def layers(self):
        for rig, clip, z, mask, x, y, vx, vy, every, _ in self.art.layers:
            if not mask >> self.ph & 1:
                continue
            x, y, copies = x + vx * self.t, y + vy * self.t, 1
            if every > 1:
                reach = HALF_SCREEN + every
                x += (math.floor((-reach - x) / every) + 1) * every
                copies = int(2 * reach / every) + 1
            for i in range(copies):
                self.puppet(rig, clip, self.t, trs(x + i * every, y), z)

    def attack(self):
        """El ataque en curso: el que empezo mas tarde, y cuanto lleva."""
        best = None
        for b in self.art.binds:
            table = SOURCE.get(ROLES[b[0]])
            items = self.level.get(table, []) if table else []
            if b[1] >= len(items) or not b[2] >> self.ph & 1 or not poses.in_phase(items[b[1]], self.ph):
                continue
            el, lead = items[b[1]], b[10]
            if el.get('manual'):
                continue
            days = _calendar(max(num(el, 'at_time'), 0), period(el))
            frame = self.t * FPS + 1e-6
            since = max((frame - d for d in days if d <= frame), default=math.inf) / FPS
            until = min((d - frame for d in days if d > frame), default=math.inf) / FPS
            t = lead - until if until <= lead else since + lead
            if 0 <= t < puppets.clip_of(self.art, b[4], b[5])[2] and (not best or t < best[1]):
                best = b, t
        return best

    def boss(self, x, y):
        rest, special = self.find('boss', ANY), self.attack()
        if not (special or rest):
            return
        b, t = special or (rest, self.t)
        rig, clip, z, scale, fade = b[4], b[5], b[6], b[9], b[11]
        pose = puppets.locals_of(self.art, rig, clip, t)
        if special and rest and rest[4] == rig and fade > 0:
            secs = puppets.clip_of(self.art, rig, clip)[2]
            k = min(max(min(t, secs - t) / fade, 0), 1)
            if k < 1:
                other = puppets.locals_of(self.art, rig, rest[5], self.t)
                pose = puppets.blend(pose, other, 1 - k * k * (3 - 2 * k))
        self.out += puppets.draw(self.art, rig, pose, trs(x, y, 0, scale, scale), z)

    def beam(self, b):
        spec = self.level['beams'][b.i]
        worn = self.find('beam_fire' if b.active else 'beam_warn', b.i)
        if not b.on or not worn:
            return
        _, _, _, _, rig, clip, z, w, h, scale, *_ = worn
        t = b.progress * num(spec, 'active_secs' if b.active else 'telegraph_secs')
        at = trs(b.x, b.y, b.angle, (b.length / w if w > 0 else 1) * scale, (b.width / h if h > 0 else 1) * scale)
        self.puppet(rig, clip, t, at, z)


def dress(art, level, ph, t, pose, shots=()):
    """[puppets.Drawn] de atras hacia delante. `shots`: (disparador, x, y, r, edad, vx, vy) de una simulacion."""
    d = Dresser(art, level, ph, t)
    d.layers()
    for p in pose.plats:
        d.wear('platforms', p.i, p.x, p.y, (2 * p.half_w, (d.find('platforms', p.i) or [0] * 9)[8]), t)
    d.boss(pose.boss.x, pose.boss.y)
    for m in pose.minions:
        d.wear('minions', m.i, m.x, m.y, (2 * m.half_w, 2 * m.half_h), m.age, (m.vx, m.vy))
    for b in pose.beams:
        d.beam(b)
    for s in pose.switches:
        d.wear('switch_ready' if s.ready else 'switch_wait', s.i, s.x, s.y, (2 * s.radius,) * 2, t)
    for i, x, y, r, age, vx, vy in shots:
        d.wear('shots', i, x, y, (2 * r, 2 * r), age, (vx, vy))
    return sorted(d.out, key=lambda q: q.z)


def sample_shot(level, sel, pose):
    """El proyectil del disparador elegido, donde sale, para verlo vestido al editar."""
    if sel[:1] != ('triggers',):
        return ()
    t = level['triggers'][sel[1]]
    if t.get('kind') == 'rain':
        return ()
    x, y = pose.boss.x + num(t, 'spawn_dx'), pose.boss.y + num(t, 'spawn_dy')
    vx, vy = polar(0, 0, num(t, 'angle') + (180 if t.get('kind', 'aimed') == 'aimed' or t.get('aim') else 0), 1)
    return ((sel[1], x, y, num(t, 'radius'), 0.0, vx, vy),)
