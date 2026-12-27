"""Convierte niveles custom entre .json (para editar a mano) y .chlvl (el binario que lee el juego).
Uso: python tools/chlvl.py init-template|pack|unpack|validate nivel.json|nivel.chlvl
Mismo formato que core/src/levels/custom/codec.rs: los campos de cada tabla van en ese orden y con ese nombre, salvo las
mascaras, que en el .json son listas ("phases": [0, 2] o "all"). Se puede omitir todo campo con valor por defecto, y las
claves que empiezan con "_" son comentarios (unpack no los recupera). Solo usa la biblioteca estandar.
"""
import argparse
import json
import math
import re
import struct
import sys
import zlib
from pathlib import Path

MAGIC, HEADER = b'CHLV', struct.Struct('<4sHHII')
OLDEST, VERSION = 2, 3  # la 3 agrega niveles de avion; un nivel que no usa nada nuevo se sigue escribiendo como 2
NO_ROUTE = 255
REQUIRED = object()
SFX = ('JUMP DASH SHOOT PARRY HIT POTATO_SPIT CARROT_BEAM KNOCKOUT EX_FIRE EX_HIT PARRY_FULL LAND PARRY_POWER '
       'DAMAGE_CRACK POTATO_GROUND POTATO_WORM ONION_RISE ONION_CRY ONION_DROP ONION_DIE ONION_BASHFUL RADISH_START '
       'RADISH_DIE CARROT_RISE CARROT_MIND CARROT_DIE BOSS_EXPLO WORM_EXPLODE CARROT_BOMB RADISH_END RADISH_VOICE_DIE '
       'PLAYER_DEATH').split()  # el bit de cada SFX_* de core/src/types/sfx.rs


class LevelError(ValueError):
    """El nivel o el archivo no es valido; el mensaje dice donde."""


def fail(path, msg):
    raise LevelError(f'{path or "nivel"}: {msg}')


def floats(names, default=0.0):
    return [(n, F, default) for n in names.split()]


class Reader:
    def __init__(self, data):
        self.data, self.pos = data, 0

    def take(self, n, path):
        if self.pos + n > len(self.data):
            fail(path, 'faltan bytes')
        self.pos += n
        return self.data[self.pos - n:self.pos]


class Int:
    def __init__(self, fmt):
        self.st = struct.Struct('<' + fmt)
        self.top = 256 ** self.st.size - 1

    def pack(self, v, path):
        if type(v) is not int or not 0 <= v <= self.top:
            fail(path, f'{v!r} debe ser un entero de 0 a {self.top}')
        return self.st.pack(v)

    def unpack(self, r, path):
        return self.st.unpack(r.take(self.st.size, path))[0]


class F32:
    def pack(self, v, path):
        if type(v) not in (int, float):
            fail(path, f'{v!r} debe ser un numero')
        try:
            return struct.pack('<f', v if math.isfinite(v) else 1e99)
        except OverflowError:
            fail(path, f'{v!r} no es finito o no cabe en un f32')

    def unpack(self, r, path):
        v, = struct.unpack('<f', raw := r.take(4, path))
        if not math.isfinite(v):
            fail(path, 'NaN o infinito')
        # el decimal mas corto que vuelve a dar los mismos bytes
        near = (float(f'{v:.{p}g}') for p in range(1, 18))
        return next(d for d in near if abs(d) < 3.40282356e38 and struct.pack('<f', d) == raw)


class Bool:
    def pack(self, v, path):
        if type(v) is not bool:
            fail(path, f'{v!r} debe ser true o false')
        return bytes([v])

    def unpack(self, r, path):
        b = r.take(1, path)[0]
        return bool(b) if b < 2 else fail(path, f'{b} no es un bool')


class Bits:
    """Mascara como lista de bits ([0, 2]), de nombres, o "all" (todos encendidos)."""

    def __init__(self, fmt, names=None):
        self.int, self.names = Int(fmt), names

    def pack(self, v, path):
        if v == 'all':
            return self.int.pack(self.int.top, path)
        valid, kind = (self.names, str) if self.names else (range(8), int)
        if not isinstance(v, list) or any(type(b) is not kind or b not in valid for b in v):
            fail(path, f'{v!r} debe ser "all" o una lista de: {", ".join(map(str, valid))}')
        return self.int.pack(sum(1 << (self.names.index(b) if self.names else b) for b in set(v)), path)

    def unpack(self, r, path):
        m = self.int.unpack(r, path)
        if m == self.int.top:
            return 'all'
        return [self.names[b] if self.names else b for b in range(self.int.st.size * 8) if m >> b & 1]


class Seq:
    """Lista de `most` elementos justos (`fixed`) o de hasta `most`, con su cuenta delante."""

    def __init__(self, kind, most, fixed=False):
        self.kind, self.most, self.fixed = kind, most, fixed

    def pack(self, v, path):
        if not isinstance(v, list) or len(v) > self.most or self.fixed and len(v) != self.most:
            fail(path, f'debe ser una lista de {"" if self.fixed else "hasta "}{self.most}')
        items = b''.join(self.kind.pack(x, f'{path}[{i}]') for i, x in enumerate(v))
        return items if self.fixed else bytes([len(v)]) + items

    def unpack(self, r, path):
        n = self.most if self.fixed else r.take(1, path)[0]
        if n > self.most:
            fail(path, f'tiene {n} y caben {self.most}')
        return [self.kind.unpack(r, f'{path}[{i}]') for i in range(n)]


class Struct:
    """Campos en orden: (nombre, tipo, valor por defecto). `extra`: claves del .json que se tratan aparte."""

    def __init__(self, *fields, extra=()):
        self.fields, self.extra = fields, extra

    def pack(self, v, path, extra=()):
        if not isinstance(v, dict):
            fail(path, 'debe ser un objeto { }')
        names = [f[0] for f in self.fields]
        for k in v:
            if k not in names and k not in (*extra, *self.extra) and not k.startswith('_'):
                fail(path, f'campo desconocido "{k}" (validos: {", ".join(names)})')
        out = b''
        for name, kind, default in self.fields:
            if v.get(name, default) is REQUIRED:
                fail(path, f'falta "{name}"')
            out += kind.pack(v.get(name, default), f'{path}.{name}'.lstrip('.'))
        return out

    def unpack(self, r, path):
        out = {}
        for name, kind, default in self.fields:
            start, v = r.pos, kind.unpack(r, f'{path}.{name}'.lstrip('.'))
            if default is REQUIRED or r.data[start:r.pos] != kind.pack(default, name):
                out[name] = v  # lo que vale lo de siempre se omite
        return out


class Enum:
    """Variantes {nombre: (numero, Struct)}. Sin datos se escribe "nombre"; con datos, {"type": "nombre", ...}."""

    def __init__(self, **variants):
        self.variants = {k: v if isinstance(v, tuple) else (v, Struct()) for k, v in variants.items()}

    def pack(self, v, path):
        body = v if isinstance(v, dict) else {'type': v}
        name = body.get('type')
        if not isinstance(name, str) or name not in self.variants:
            fail(path, f'{name!r} debe ser uno de: {", ".join(self.variants)}')
        n, fields = self.variants[name]
        return bytes([n]) + fields.pack(body, path, extra=('type',))

    def unpack(self, r, path):
        b = r.take(1, path)[0]
        for name, (n, fields) in self.variants.items():
            if n == b:
                return {'type': name, **fields.unpack(r, path)} if fields.fields else name
        fail(path, f'{b} no es una variante conocida')


U8, U32, F, B = Int('B'), Int('I'), F32(), Bool()
PHASES, SOUND = ('phases', Bits('B'), 'all'), Bits('I', SFX)
EASE, FLOATS3 = Enum(linear=0, in_out_sine=1, out_sine=2), Seq(F, 3, fixed=True)
TIMES = floats('at_time repeat_every')
ARENA = Struct(*floats('min_x max_x ground_y ceiling_y', REQUIRED), ('hazard_floor', B, False))
BOSS = Struct(*floats('x y half_w half_h max_hp', REQUIRED), ('thresholds', FLOATS3, [0.0] * 3),
              ('transition_secs', FLOATS3, [0.0] * 3), ('n_phases', U8, 1), ('invuln_transitions', Bits('B'), []))
MOTION = Enum(linear=0, gravity=(1, Struct(*floats('gravity restitution'), ('bounces', U8, 0))),
              homing=(2, Struct(*floats('turn_deg_s homing_secs'))), wave=(3, Struct(*floats('amplitude freq'))))
TRIGGER = Struct(*TIMES, *floats('speed angle spread spin radius spawn_dx spawn_dy'), ('motion', MOTION, 'linear'),
                 ('kind', Enum(aimed=0, fan=1, spiral=2, rain=3), 'aimed'), ('count', U8, 1), PHASES,
                 ('parryable', B, False), ('aim', B, False), ('manual', B, False))
PLATFORM = Struct(*floats('x0 y0 x1 y1 half_w secs sag_depth'), ('ease', EASE, 'linear'), PHASES, ('manual', B, False))
MOVE = Struct(*TIMES, *floats('x y secs'), ('ease', EASE, 'linear'), PHASES)
SHAPE = Enum(box=(0, Struct(*floats('hw hh'))), circle=(1, Struct(*floats('r'))))
HITBOX = Struct(*floats('ox oy'), ('shape', SHAPE, REQUIRED), *floats('length'),
                ('role', Enum(hurt=1, hazard=2, both=3), 'hurt'), PHASES, ('first_key', U8, 0), ('n_keys', U8, 0),
                ('looping', B, False), ('gated', B, False), extra=('keys',))
KEY = Struct(*floats('t ox oy hw_or_r hh'), ('enabled', B, False),
             ('interp', Enum(step=0, linear=1, in_out_sine=2, out_sine=3), 'step'))
BEAM = Struct(*TIMES, *floats('ox oy angle length width telegraph_secs active_secs'), PHASES,
              ('anchor', Enum(boss=0, arena=1), 'boss'), ('aim', B, False))
MINION_MOVE = Enum(patrol=(0, Struct(*floats('dx dy secs'))), chase=(1, Struct(*floats('speed'), ('fly', B, False))),
                   fall=(2, Struct(*floats('gravity vx'))))
MINION = Struct(*TIMES, *floats('x y half_w half_h'), ('hp', F, 1.0), *floats('ttl'),
                ('motion', MINION_MOVE, {'type': 'patrol'}), ('death_sfx', SOUND, []), PHASES, ('max_alive', U8, 0),
                ('from_boss', B, False), ('contact', B, True), ('parryable', B, False), ('shares_boss_hp', B, False))
ACTION = Enum(move_platform=(0, Struct(('plat_idx', U8, 0), ('dir', Enum(start=0, end=1), 'start'))),
              open_hurtbox=(1, Struct(('box_idx', U8, 0), *floats('secs'))))
SWITCH = Struct(*floats('x y radius cooldown'), ('action', ACTION, REQUIRED),
                ('anchor', Enum(arena=0, boss=1, plat=(2, Struct(('plat_idx', U8, 0)))), 'arena'), PHASES)
CUE = Struct(*TIMES, *floats('shake shake_secs'), ('sfx', SOUND, []), PHASES)
GROUP = Struct(*TIMES, ('members', Seq(U8, 6), []), ('mode', Enum(sequential=0, no_repeat=1, bag=2), 'bag'), PHASES)
FLIGHT = Struct(('start_x', F, -300.0), ('start_y', F, 0.0), ('on', B, False), ('bombs', B, True))
ROUTE = Struct(('points', Seq(Seq(F, 2, fixed=True), 12), []), ('secs', F, 3.0), *floats('start'),
               ('shape', Enum(line=0, curve=1, orbit=2, eight=3), 'curve'),
               ('mode', Enum(clamp=0, loop=1, ping_pong=2), 'clamp'), ('relative', B, False))
WAVE = Struct(*TIMES, *floats('gap dx dy'), ('minion', U8, 0), ('count', U8, 1), ('route', U8, NO_ROUTE), PHASES)
RIDE = Struct(*TIMES, *floats('enter_secs'), ('route', U8, 0), PHASES)
GUN = Struct(*TIMES, ('minion', U8, 0), ('trigger', U8, 0))
MODE = Struct(*floats('hp_scale speed_scale', 1.0), ('max_phase', U8, 3))  # una dificultad
# Tablas en el orden del archivo, con su maximo (los MAX_* de custom.rs).
TABLES_2 = (('triggers', TRIGGER, 32), ('platforms', PLATFORM, 6), ('moves', MOVE, 16), ('hitboxes', HITBOX, 16),
            ('keys', KEY, 160), ('beams', BEAM, 8), ('minions', MINION, 16), ('switches', SWITCH, 6), ('cues', CUE, 16),
            ('groups', GROUP, 8))
TABLES_3 = (('routes', ROUTE, 12), ('waves', WAVE, 16), ('rides', RIDE, 8), ('guns', GUN, 16))
TABLES = TABLES_2 + TABLES_3
ROOM_2 = dict(triggers=16, platforms=6, moves=8, hitboxes=12, keys=64, beams=8, minions=8, switches=6, cues=8, groups=6)


def _tables(tables):
    return ((name, Seq(kind, most), []) for name, kind, most in tables)


BODY_2 = Struct(('arena', ARENA, REQUIRED), ('boss', BOSS, REQUIRED),
                ('difficulty', Struct(('simple', MODE, {}), ('expert', MODE, {})), {}), ('seed', U32, 1),
                *_tables(TABLES_2))
BODY_3 = Struct(('flight', FLIGHT, {}), *_tables(TABLES_3))
LEVEL = Struct(*BODY_2.fields, *BODY_3.fields)
PLAIN_3 = BODY_3.pack({}, '')  # la parte nueva de un nivel que no usa nada de ella


def pack(level):
    """Nivel (dict del .json) -> bytes del .chlvl."""
    if isinstance(level, dict) and isinstance(level.get('hitboxes', []), list):
        if 'keys' in level:
            fail('keys', 'van dentro de cada caja de "hitboxes"')
        boxes, keys = [], []  # en el archivo, las claves de todas las cajas van juntas en su propia tabla
        for i, box in enumerate(level.get('hitboxes', [])):
            clip = box.get('keys', []) if isinstance(box, dict) else None
            if not isinstance(clip, list):
                fail(f'hitboxes[{i}]', 'debe ser un objeto { } y "keys" una lista')
            boxes.append({**box, 'first_key': len(keys), 'n_keys': len(clip)})
            keys += clip
        level = {**level, 'hitboxes': boxes, 'keys': keys}
    out, version = LEVEL.pack(level, ''), VERSION
    extra = {name: level[name] for name, *_ in BODY_3.fields if name in level}
    if BODY_3.pack(extra, '') == PLAIN_3 and all(len(level.get(name, [])) <= most for name, most in ROOM_2.items()):
        out, version = out[:-len(PLAIN_3)], OLDEST
    return HEADER.pack(MAGIC, version, 0, len(out), zlib.crc32(out)) + out


def unpack(data):
    """Bytes del .chlvl -> nivel (dict del .json)."""
    head, body = data[:HEADER.size], data[HEADER.size:]
    if len(head) < HEADER.size or head[:4] != MAGIC:
        fail('cabecera', 'no es un archivo .chlvl, o esta truncado')
    _, version, flags, size, crc = HEADER.unpack(head)
    for bad, msg in ((not OLDEST <= version <= VERSION,
                      f'version {version}, y esta lee de la {OLDEST} a la {VERSION}: empaca de nuevo el .json'),
                     (flags, f'opciones desconocidas {flags:#x}'),
                     (len(body) != size, f'el contenido mide {len(body)} bytes y deberia medir {size}'),
                     (zlib.crc32(body) != crc, 'CRC incorrecto: el archivo esta danado')):
        if bad:
            fail('cabecera', msg)
    level = (LEVEL if version > OLDEST else BODY_2).unpack(r := Reader(body), '')
    keys = level.pop('keys', [])
    if r.pos != len(body):
        fail('contenido', 'sobran bytes')
    for i, box in enumerate(level.get('hitboxes', [])):
        first, n = box.pop('first_key', 0), box.pop('n_keys', 0)
        if n and first + n > len(keys):
            fail(f'hitboxes[{i}]', 'usa claves que no estan en la tabla')
        box.update({'keys': keys[first:first + n]} if n else {})
    return level


def lint(level):
    """Avisos de un nivel (como lo da unpack): lo que en el juego no haria lo que parece."""
    plats, boxes, opened = level.get('platforms', []), level.get('hitboxes', []), set()
    for i, s in enumerate(level.get('switches', [])):
        act, plat, box = s['action'], s['action'].get('plat_idx', 0), s['action'].get('box_idx', 0)
        if act['type'] == 'move_platform' and plat >= len(plats):
            yield f'switches[{i}].action: no existe la plataforma {plat}'
        if act['type'] == 'open_hurtbox':
            opened.add(box)
            if box >= len(boxes) or not boxes[box].get('gated'):
                yield f'switches[{i}].action: la caja {box} no existe o no es "gated"'
    for i, b in enumerate(boxes):
        if (times := [k.get('t', 0) for k in b.get('keys', [])]) != sorted(times):
            yield f'hitboxes[{i}].keys: deben ir en orden de t'
        if b.get('gated') and i not in opened:
            yield f'hitboxes[{i}]: es "gated" y ningun interruptor la abre'
    manual = {i for i, t in enumerate(level.get('triggers', [])) if t.get('manual')}
    grouped = {m for g in level.get('groups', []) for m in g.get('members', [])}
    for i in sorted(grouped - manual):
        yield f'groups: el disparador {i} no existe o no es "manual"'
    armed = {g.get('trigger', 0) for g in level.get('guns', [])}
    for i in sorted(manual - grouped - armed):
        yield f'triggers[{i}]: es "manual" y ni un grupo ni un arma lo usan'
    yield from lint_flight(level, manual)


def lint_flight(level, manual):
    """Avisos de rutas, oleadas, recorridos, armas y del modo avion."""
    size = {name: len(level.get(name, [])) for name in ('routes', 'minions', 'triggers')}
    used, sent = set(), {w.get('minion', 0) for w in level.get('waves', [])}
    for i, w in enumerate(level.get('waves', [])):
        route, n = w.get('route', NO_ROUTE), w.get('count', 1)
        used.add(route)
        if w.get('minion', 0) >= size['minions']:
            yield f'waves[{i}].minion: no existe el esbirro {w.get("minion", 0)}'
        if route != NO_ROUTE and route >= size['routes']:
            yield f'waves[{i}].route: no existe la ruta {route}'
        if 0 < w.get('repeat_every', 0) <= w.get('gap', 0) * (n - 1):
            yield f'waves[{i}]: se repite antes de terminar de salir; el juego la espera'
    for i, r in enumerate(level.get('rides', [])):
        used.add(r.get('route', 0))
        if r.get('route', 0) >= size['routes']:
            yield f'rides[{i}].route: no existe la ruta {r.get("route", 0)}'
    for i, g in enumerate(level.get('guns', [])):
        minion, trigger = g.get('minion', 0), g.get('trigger', 0)
        if minion >= size['minions']:
            yield f'guns[{i}].minion: no existe el esbirro {minion}'
        if trigger >= size['triggers']:
            yield f'guns[{i}].trigger: no existe el disparador {trigger}'
        elif trigger not in manual:
            yield f'guns[{i}].trigger: el disparador {trigger} no es "manual": el jefe tambien lo dispara'
    for i, m in enumerate(level.get('minions', [])):
        if m.get('phases', 'all') == [] and i not in sent:
            yield f'minions[{i}]: no tiene fases ni oleada: nunca aparece'
    for i, r in enumerate(level.get('routes', [])):
        if len(r.get('points', [])) < 2:
            yield f'routes[{i}]: necesita dos puntos o mas'
        elif i not in used:
            yield f'routes[{i}]: nadie la usa'
    if level.get('flight', {}).get('on'):
        a = level['arena']
        if level.get('platforms') or a.get('hazard_floor'):
            yield 'flight: en avion no cuentan las plataformas ni el foso'
        if a['min_x'] < -640 or a['max_x'] > 640 or a['ground_y'] < -360 or a['ceiling_y'] > 360:
            yield 'arena: en avion la camara no se mueve; fuera de 1280 x 720 el jugador se sale de la pantalla'


TEMPLATE = {
    '_ayuda': 'Fases desde 0. Posiciones en px, tiempos en s, angulos en grados (0 = derecha). Lo omitido vale 0.',
    'seed': 1, 'arena': {'min_x': -615, 'max_x': 615, 'ground_y': -250, 'ceiling_y': 360},
    'boss': {'x': 330, 'y': -60, 'half_w': 110, 'half_h': 170, 'max_hp': 300, 'n_phases': 2,
             'thresholds': [0.5, 0, 0], 'transition_secs': [1.5, 0, 0], 'invuln_transitions': [0]},
    'difficulty': {'simple': {'hp_scale': 0.8, 'speed_scale': 0.85, 'max_phase': 0}, 'expert': {'speed_scale': 1.2}},
    'triggers': [{'kind': 'aimed', 'phases': [0], 'at_time': 1, 'repeat_every': 2, 'speed': 400, 'radius': 16},
                 {'kind': 'fan', 'phases': [1], 'manual': True, 'speed': 350, 'radius': 14, 'count': 5,
                  'spread': 60, 'aim': True, 'motion': {'type': 'wave', 'amplitude': 30, 'freq': 1}},
                 {'kind': 'rain', 'phases': [1], 'manual': True, 'speed': 380, 'radius': 16, 'count': 3}],
    'groups': [{'phases': [1], 'at_time': 1, 'repeat_every': 2.5, 'mode': 'no_repeat', 'members': [1, 2]}],
    'platforms': [{'x0': -380, 'y0': -130, 'x1': -180, 'y1': -130, 'half_w': 70, 'secs': 2.5, 'ease': 'in_out_sine'}],
    'moves': [{'phases': [1], 'at_time': 0.5, 'x': 200, 'y': 0, 'secs': 1.5, 'ease': 'out_sine'}],
    'minions': [{'phases': [1], 'at_time': 2, 'repeat_every': 5, 'max_alive': 1, 'x': 0, 'y': 200, 'half_w': 25,
                 'half_h': 25, 'hp': 12, 'parryable': True, 'motion': {'type': 'chase', 'speed': 110, 'fly': True}}],
    'cues': [{'phases': [1], 'at_time': 0.5, 'shake': 8, 'shake_secs': 0.4, 'sfx': ['BOSS_EXPLO']}]}


def to_json(level):
    text = json.dumps(level, indent=2, ensure_ascii=False)
    return re.sub(r'\[[^][{}]*\]', lambda m: json.dumps(json.loads(m[0])), text) + '\n'


def load(path):
    data = path.read_bytes()
    if path.suffix.lower() != '.json':
        return unpack(data), data
    level = json.loads(data.decode('utf-8-sig'))
    return level, pack(level)


def main(argv=None):
    ap = argparse.ArgumentParser(description='Niveles custom: .json <-> .chlvl')
    ap.add_argument('cmd', choices=('pack', 'unpack', 'validate', 'init-template'))
    ap.add_argument('file', type=Path)
    ap.add_argument('-o', '--out', type=Path, help='destino de pack y unpack (por defecto, el mismo nombre)')
    ap.add_argument('--force', action='store_true', help='reemplaza un .json que ya existe')
    a = ap.parse_args(argv)
    try:
        level, data = load(a.file) if a.cmd != 'init-template' else (TEMPLATE, pack(TEMPLATE))
        for w in lint(unpack(data)):
            print('aviso:', w, file=sys.stderr)
        if a.cmd == 'validate':
            print(f'{a.file}: correcto, {len(data)} bytes en .chlvl')
            return 0
        out = a.out or a.file.with_suffix('.chlvl' if a.cmd == 'pack' else '.json')
        if a.cmd != 'pack':
            if out.exists() and not a.force:
                fail(out, 'ya existe; usa --force para reemplazarlo')
            if pack(level) != data:
                print('aviso: no es canonico; al empaquetarlo de nuevo cambiaran sus bytes', file=sys.stderr)
            data = to_json(level).encode()
        out.write_bytes(data)
        print(f'{out}: {len(data)} bytes')
        return 0
    except (LevelError, OSError, UnicodeDecodeError, json.JSONDecodeError) as e:
        print('error:', e, file=sys.stderr)
        return 1


if __name__ == '__main__':
    sys.exit(main())
