"""Empaca el arte de un nivel custom: arte.json + sprites/*.png -> .charte, el binario que lee el juego.
Uso: python tools/charte.py pack|check|header arte.json [-o destino]

Un titere (`rigs`) son piezas que cuelgan unas de otras, y sus clips las mueven con curvas; el resto del archivo dice que
viste cada uno: el jefe, sus ataques, los esbirros, los proyectiles, los haces, el fondo... La guia para crear uno esta en
docs/NIVELES_CUSTOM.md. Mismo formato que core/src/rig/art.rs. Solo usa la biblioteca estandar.
"""
import argparse
import fnmatch
import json
import math
import re
import struct
import sys
import zlib
from pathlib import Path

try:
    from . import chlvl, pngs
except ImportError:  # corrido como programa
    import chlvl
    import pngs

LevelError, fail = chlvl.LevelError, chlvl.fail
VERSION, NO_SPRITE, ANY, MAX_PARTS, PAGE, BIGGEST = 1, 0xFFFF, 255, 96, 2048, 4096
PROPS = ('x', 'y', 'rot', 'sx', 'sy', 'alpha', 'sprite', 'z')
REST = dict(x=0.0, y=0.0, rot=0.0, sx=1.0, sy=1.0, alpha=1.0, sprite=NO_SPRITE, z=0)
CURVES = ('linear', 'smooth', 'in', 'out', 'auto', 'step')
ROLES = ('boss', 'boss_change', 'boss_dead', 'trigger', 'group', 'beam', 'move', 'ride', 'minions', 'shots', 'beam_warn',
         'beam_fire', 'platforms', 'switch_ready', 'switch_wait')
SOURCES = ('trigger', 'group', 'beam', 'move', 'ride')
FACES = ('fixed', 'flip', 'heading')
# Que tapa a que si no se dice otra cosa. El jugador va en 0.
DEPTH = dict(layers=-1000, platforms=-300, boss=-200, minions=-100, switches=-50, beams=50, shots=100)
INF = math.inf


def number(v, path, default=None):
    v = default if v is None else v
    if type(v) not in (int, float) or not math.isfinite(v):
        fail(path, f'{v!r} debe ser un numero')
    return float(v)


def known(d, names, path):
    if not isinstance(d, dict):
        fail(path, 'debe ser un objeto { }')
    for k in d:
        if k not in names and not k.startswith('_'):
            fail(path, f'campo desconocido "{k}" (validos: {", ".join(names)})')
    return d


def phase_mask(v, path):
    return chlvl.Bits('B').pack('all' if v is None else v, path)[0]


def natural(name):
    """Para ordenar cuadros: ala_2 antes que ala_10."""
    return [int(p) if p.isdigit() else p for p in re.split(r'(\d+)', name)]


def to_text(value, depth=0, room=118):
    """El .json con cada objeto o lista en una sola linea si cabe, como se escribe a mano."""
    line = json.dumps(value, ensure_ascii=False)
    if not isinstance(value, (dict, list)) or not value or depth and len(line) + 2 * depth <= room:
        return line
    pad, end = '  ' * (depth + 1), '  ' * depth
    if isinstance(value, dict):
        rows = [f'{json.dumps(k, ensure_ascii=False)}: {to_text(v, depth + 1, room - len(k) - 4)}'
                for k, v in value.items()]
        return '{\n' + ',\n'.join(pad + r for r in rows) + f'\n{end}}}'
    return '[\n' + ',\n'.join(pad + to_text(v, depth + 1, room) for v in value) + f'\n{end}]'


class Art:
    """El arte ya resuelto: listas con los mismos registros del archivo, y los nombres para el editor."""

    def __init__(self, data, folder, level=None):
        """`level`: el nivel al que viste, para nombrar sus elementos por su "_nombre" y no solo por su numero."""
        self.folder, self.data = Path(folder), data
        self.names = {table: {el['_nombre']: i for i, el in enumerate(level.get(table, [])) if '_nombre' in el}
                      for table in set(TABLE_OF.values())} if level else {}
        known(data, ('sprites', 'scale', 'rigs', 'layers', 'boss', 'boss_change', 'boss_dead', 'attacks', 'minions',
                     'shots', 'beams', 'platforms', 'switches'), 'arte')
        self.scale = number(data.get('scale'), 'scale', 1.0)
        self.files = {p.stem: p for p in sorted((self.folder / 'sprites').rglob('*.png'))}
        self.info = data.get('sprites', {})
        known(self.info, self.files, 'sprites')
        self.sprites, self.sprite_ids, self.tiles = [], {}, set()
        self.rigs, self.rig_ids, self.parts, self.clips, self.tracks, self.keys = [], {}, [], [], [], []
        self.clip_ids, self.part_ids = [], []
        self.binds, self.layers = [], []
        for name, rig in known(data.get('rigs', {}), data.get('rigs', {}), 'rigs').items():
            self._rig(name, rig)
        self._wardrobe()

    # ---- sprites

    def sprite(self, name, path):
        """El numero de un sprite; la primera vez que se nombra se agrega."""
        if name is None:
            return NO_SPRITE
        if name in self.sprite_ids:
            return self.sprite_ids[name]
        if name not in self.files:
            near = [n for n in self.files if str(name).lower() in n.lower()][:4]
            fail(path, f'no existe sprites/{name}.png' + (f'; hay {", ".join(near)}' if near else ''))
        w, h = pngs.size(self.files[name])
        info = known(self.info.get(name, {}), ('pivot', 'scale'), f'sprites.{name}')
        scale = number(info.get('scale'), f'sprites.{name}.scale', self.scale)
        self.sprite_ids[name] = len(self.sprites)
        self.sprites.append(dict(name=name, w=w, h=h, scale=scale,
                                 pivot=self._pivot(info.get('pivot', 'center'), w, h, f'sprites.{name}.pivot')))
        return self.sprite_ids[name]

    @staticmethod
    def _pivot(v, w, h, path):
        """En pixeles desde la esquina de arriba a la izquierda del .png."""
        places = dict(center=(w / 2, h / 2), top=(w / 2, 0), bottom=(w / 2, h), left=(0, h / 2), right=(w, h / 2))
        if isinstance(v, str) and v in places:
            return places[v]
        if not isinstance(v, list) or len(v) != 2:
            fail(path, f'{v!r} debe ser [x, y] en pixeles del dibujo, o: {", ".join(places)}')
        return number(v[0], path), number(v[1], path)

    def frames(self, v, path):
        """Una lista de sprites, o un patron ("ala_*") en orden natural."""
        if isinstance(v, str):
            found = sorted(fnmatch.filter(self.files, v), key=natural)
            if not found:
                fail(path, f'ningun sprite se llama como "{v}"')
            return found
        if not isinstance(v, list) or not v:
            fail(path, 'debe ser una lista de sprites o un patron como "ala_*"')
        return v

    # ---- titeres

    def _rig(self, name, rig):
        path = f'rigs.{name}'
        known(rig, ('parts', 'clips', 'sprite', 'frames', 'fps', 'loop', 'additive'), path)
        if 'parts' not in rig:  # un solo dibujo, quieto o cuadro por cuadro
            if ('sprite' in rig) == ('frames' in rig):
                fail(path, 'lleva "parts" (piezas), "sprite" (un dibujo) o "frames" (cuadro por cuadro)')
            clip = {'loop': rig.get('loop', True), 'tracks': {}}
            if 'frames' in rig:
                clip['tracks'] = {'dibujo.frames': {'names': rig['frames'], 'fps': rig.get('fps', 12)}}
            first = rig['sprite'] if 'sprite' in rig else self.frames(rig['frames'], f'{path}.frames')[0]
            rig = {'parts': [{'name': 'dibujo', 'sprite': first, 'additive': rig.get('additive', False)}],
                   'clips': {'quieto': clip}}
        first_part, first_clip = len(self.parts), len(self.clips)
        parts = self._parts(rig['parts'], f'{path}.parts')
        clips = rig.get('clips') or {'quieto': {}}
        ids = {}
        for clip_name, clip in clips.items():
            ids[clip_name] = len(self.clips) - first_clip
            self._clip(clip, parts, f'{path}.clips.{clip_name}')
        self.rig_ids[name] = len(self.rigs)
        self.rigs.append((first_part, len(parts), first_clip, len(ids)))
        self.clip_ids.append(ids)
        self.part_ids.append({p['name']: i for i, p in enumerate(parts)})

    def _parts(self, parts, path):
        """Las piezas con el padre siempre antes, que es como las necesita el juego. Se pueden escribir en desorden."""
        if not isinstance(parts, list) or not 0 < len(parts) <= MAX_PARTS:
            fail(path, f'debe ser una lista de 1 a {MAX_PARTS} piezas')
        named = {}
        for i, p in enumerate(parts):
            known(p, ('name', 'parent', 'additive', 'scale', *PROPS), f'{path}[{i}]')
            name = p.get('name', p.get('sprite'))
            if not isinstance(name, str) or name in named:
                fail(f'{path}[{i}]', f'necesita un "name" propio (tiene {name!r})')
            named[name] = {**p, 'name': name, 'path': f'{path}[{i}]'}
        order, state = [], {}

        def visit(name, child):
            if name not in named:
                fail(child['path'], f'cuelga de "{name}", que no existe')
            if state.get(name) == 'abierta':
                fail(child['path'], f'"{name}" termina colgando de si misma')
            if name not in state:
                state[name] = 'abierta'
                if named[name].get('parent') is not None:
                    visit(named[name]['parent'], named[name])
                state[name] = 'lista'
                order.append(named[name])
        for name, p in named.items():
            visit(name, p)
        at = {p['name']: i for i, p in enumerate(order)}
        for i, p in enumerate(order):
            scale = number(p.get('scale'), f'{p["path"]}.scale', 1.0)
            rest = {n: number(p.get(n), f'{p["path"]}.{n}', REST[n]) for n in PROPS if n != 'sprite'}
            rest['sx'], rest['sy'] = rest['sx'] * scale, rest['sy'] * scale
            rest['sprite'] = self.sprite(p.get('sprite'), p['path'])
            p['rest'] = rest
            parent = at[p['parent']] if p.get('parent') is not None else 0xFFFF
            self.parts.append((parent, bool(p.get('additive')), tuple(rest[n] for n in PROPS)))
        return order

    def _clip(self, clip, parts, path):
        known(clip, ('secs', 'loop', 'tracks', 'absolute'), path)
        loop, first, end, made = bool(clip.get('loop', True)), len(self.tracks), 0.0, []
        at = {p['name']: i for i, p in enumerate(parts)}
        for name, track in clip.get('tracks', {}).items():
            where = f'{path}.tracks.{name}'
            piece, _, prop = name.rpartition('.')
            if piece not in at:
                fail(where, f'no hay ninguna pieza "{piece}" (hay {", ".join(at)})')
            if prop == 'frames':
                keys, secs = self._flipbook(track, where)
                prop = 'sprite'
                end = max(end, secs)
            else:
                keys = self._keys(track, prop, loop, where)
            end = max(end, keys[-1][0])
            rest, plain = parts[at[piece]]['rest'], clip.get('absolute')
            for p in ('sx', 'sy') if prop == 'scale' else (prop,):
                if p not in PROPS:
                    fail(where, f'no se puede mover "{prop}" (validos: {", ".join(PROPS)}, scale y frames)')
                if any(t[:2] == (at[piece], p) for t in made):
                    fail(where, f'"{piece}" ya tiene una pista de {p}')
                k = 1.0 if plain or p not in ('sx', 'sy', 'alpha') else rest[p]
                add = 0.0 if plain or p not in ('x', 'y', 'rot') else rest[p]
                made.append((at[piece], p, [(t, v * k + add, i * k if math.isfinite(i) else INF,
                                             o * k if math.isfinite(o) else INF) for t, v, i, o in keys]))
        for part, prop, keys in made:
            self.tracks.append((part, len(keys), PROPS.index(prop), len(self.keys)))
            self.keys += keys
        secs = number(clip.get('secs'), f'{path}.secs', end)
        if secs < 0:
            fail(f'{path}.secs', 'no puede ser negativo')
        self.clips.append((first, len(self.tracks) - first, secs, loop))

    def _flipbook(self, v, path):
        known(v, ('names', 'fps', 'at'), path)
        names, fps = self.frames(v.get('names'), f'{path}.names'), number(v.get('fps'), f'{path}.fps', 12)
        if fps <= 0:
            fail(f'{path}.fps', 'debe ser mayor que 0')
        start = number(v.get('at'), f'{path}.at', 0)
        return ([(start + i / fps, float(self.sprite(n, path)), INF, INF) for i, n in enumerate(names)],
                start + len(names) / fps)

    def _keys(self, track, prop, loop, path):
        """[(t, valor, tangente de llegada, tangente de salida)]. Cada clave es [t, valor] o [t, valor, curva]; la curva
        dice como se va a la siguiente. {"t", "v", "in", "out"} da las tangentes de Unity tal cual."""
        if not isinstance(track, list) or not track:
            fail(path, 'debe ser una lista de claves [tiempo, valor, "curva"]')
        times, values, modes, raw = [], [], [], {}
        for i, k in enumerate(track):
            where = f'{path}[{i}]'
            if isinstance(k, dict):
                known(k, ('t', 'v', 'in', 'out'), where)
                t, v, mode = k.get('t'), k.get('v'), 'raw'
                raw[i] = [INF if s in ('step', None) else number(s, where) for s in (k.get('in', 0), k.get('out', 0))]
            else:
                if not isinstance(k, list) or len(k) not in (2, 3):
                    fail(where, 'debe ser [tiempo, valor] o [tiempo, valor, "curva"]')
                t, v, mode = (*k, 'linear')[:3]
                if mode not in CURVES:
                    fail(where, f'{mode!r} debe ser una de: {", ".join(CURVES)}')
            times.append(number(t, where))
            values.append(float(self.sprite(v, where)) if prop == 'sprite' else number(v, where))
            modes.append('step' if prop in ('sprite', 'z') else mode)
            if i and times[i] < times[i - 1]:
                fail(where, 'las claves van en orden de tiempo')
        n, into, out = len(times), [0.0] * len(times), [0.0] * len(times)

        def through(i):
            """Tangente que pasa por la clave sin quiebre; en un bucle cerrado, tambien de la ultima a la primera."""
            closed = loop and n > 2 and values[0] == values[-1]
            if 0 < i < n - 1:
                a, b, span = i - 1, i + 1, times[i + 1] - times[i - 1]
            elif closed:
                a, b, span = n - 2, 1, times[-1] - times[-2] + times[1] - times[0]
            else:
                return 0.0
            return (values[b] - values[a]) / span if span > 0 else 0.0
        for i in range(n - 1):
            d = times[i + 1] - times[i]
            slope, mode = (values[i + 1] - values[i]) / d if d > 0 else 0.0, modes[i]
            if mode == 'raw':
                out[i], into[i + 1] = raw[i][1], raw[i + 1][0] if i + 1 in raw else 0.0
                continue
            out[i], into[i + 1] = {'linear': (slope, slope), 'smooth': (0.0, 0.0), 'in': (0.0, 2 * slope),
                                   'out': (2 * slope, 0.0), 'step': (INF, INF),
                                   'auto': (through(i), through(i + 1))}[mode]
        return list(zip(times, values, into, out))

    # ---- que viste cada titere

    def _worn(self, b, path, extra=(), rig=None):
        """(titere, clip, z, escala) de un traje."""
        known(b, ('rig', 'clip', 'phases', 'z', 'scale', *extra), path)
        name = b.get('rig', rig)
        if name not in self.rig_ids:
            fail(f'{path}.rig', f'no existe el titere {name!r} (hay {", ".join(self.rig_ids) or "ninguno"})')
        r = self.rig_ids[name]
        clip = b.get('clip', next(iter(self.clip_ids[r])))
        if clip not in self.clip_ids[r]:
            fail(f'{path}.clip', f'"{name}" no tiene el clip {clip!r} (tiene {", ".join(self.clip_ids[r])})')
        return r, self.clip_ids[r][clip]

    def natural_size(self, rig):
        """Lo que mide sin estirar un titere: el .png completo de su primera pieza con dibujo."""
        first, n, *_ = self.rigs[rig]
        for _, _, rest in self.parts[first:first + n]:
            if rest[6] != NO_SPRITE:
                s = self.sprites[int(rest[6])]
                return s['w'] * s['scale'], s['h'] * s['scale']
        return 0.0, 0.0

    def _bind(self, role, index, b, path, depth, rig=None, attack=False, fit=False):
        extra = ('lead', 'blend') if attack else ('fit', 'size', 'face', 'spin')
        extra += SOURCES if role in SOURCES else ()
        extra += ('phase',) if role == 'boss_change' else ()
        r, clip = self._worn(b, path, extra, rig)
        size, fit = b.get('size'), b.get('fit', fit)
        w, h = (0.0, 0.0)
        if size is not None:
            if not isinstance(size, list) or len(size) != 2:
                fail(f'{path}.size', 'debe ser [ancho, alto]')
            w, h = number(size[0], f'{path}.size'), number(size[1], f'{path}.size')
        elif fit:
            w, h = self.natural_size(r)
        face = b.get('face', 'fixed')
        if face not in FACES:
            fail(f'{path}.face', f'{face!r} debe ser: {", ".join(FACES)}')
        blend = number(b.get('blend'), f'{path}.blend', 0.12) if attack else number(b.get('spin'), f'{path}.spin', 0)
        z = int(number(b.get('z'), f'{path}.z', 0)) + depth
        if not -32768 <= z <= 32767:
            fail(f'{path}.z', 'se sale de rango')
        self.binds.append((ROLES.index(role), index, phase_mask(b.get('phases'), f'{path}.phases'), FACES.index(face),
                           r, clip, z, w, h, number(b.get('scale'), f'{path}.scale', 1.0),
                           number(b.get('lead'), f'{path}.lead', 0), blend))

    def _index(self, key, path, table=''):
        """El numero de un elemento del nivel: escrito tal cual, por su "_nombre", o ANY ("all")."""
        if key == 'all':
            return ANY
        named = self.names.get(table, {})
        if key in named:
            return named[key]
        if isinstance(key, str) and not key.isdigit():
            fail(path, f'en {table or "el nivel"} no hay ningun elemento con "_nombre": "{key}"'
                 + (f' (hay {", ".join(named)})' if named else ''))
        if not str(key).isdigit() or int(key) >= ANY:
            fail(path, f'"{key}" debe ser el numero o el "_nombre" del elemento en el nivel, o "all"')
        return int(key)

    def _wardrobe(self):
        d = self.data
        listed = lambda v: v if isinstance(v, list) else [v]  # noqa: E731
        bosses = listed(d.get('boss', []))
        main = next((b.get('rig') for b in bosses if isinstance(b, dict)), None)
        for i, b in enumerate(bosses):
            self._bind('boss', ANY, b, f'boss[{i}]', DEPTH['boss'])
        for i, b in enumerate(listed(d.get('boss_change', []))):
            self._bind('boss_change', self._index(b.get('phase', 'all'), f'boss_change[{i}].phase'), b,
                       f'boss_change[{i}]', DEPTH['boss'], main, attack=True)
        for i, b in enumerate(listed(d.get('boss_dead', []))):
            self._bind('boss_dead', ANY, b, f'boss_dead[{i}]', DEPTH['boss'], main)
        for i, b in enumerate(listed(d.get('attacks', []))):
            on = [s for s in SOURCES if isinstance(b, dict) and s in b]
            if len(on) != 1:
                fail(f'attacks[{i}]', f'necesita uno (y solo uno) de: {", ".join(SOURCES)}')
            index = self._index(b[on[0]], f'attacks[{i}].{on[0]}', TABLE_OF[on[0]])
            if index == ANY:
                fail(f'attacks[{i}].{on[0]}', 'un ataque necesita su numero')
            self._bind(on[0], index, b, f'attacks[{i}]', DEPTH['boss'], main,
                       attack=True)
        for table in ('minions', 'shots', 'platforms'):
            for key, b in known(d.get(table, {}), d.get(table, {}), table).items():
                if not key.startswith('_'):
                    self._bind(table, self._index(key, table, TABLE_OF[table]), b, f'{table}.{key}', DEPTH[table],
                               fit=table == 'platforms')
        for table, (a, b) in (('beams', ('warn', 'fire')), ('switches', ('ready', 'wait'))):
            for key, both in d.get(table, {}).items():
                if key.startswith('_'):
                    continue
                known(both, (a, b), f'{table}.{key}')
                for state, worn in both.items():
                    role = ('beam_' if table == 'beams' else 'switch_') + state
                    self._bind(role, self._index(key, table, table), worn, f'{table}.{key}.{state}', DEPTH[table],
                               fit=table == 'beams')
        for i, layer in enumerate(d.get('layers', [])):
            self._layer(layer, f'layers[{i}]')

    def _layer(self, b, path):
        extra = ('x', 'y', 'speed_x', 'speed_y', 'repeat', 'parallax')
        if 'sprite' in b:  # un dibujo suelto no necesita titere
            name = f'capa:{b["sprite"]}'
            if name not in self.rig_ids:
                self._rig(name, {'sprite': b['sprite']})
            b = {**{k: v for k, v in b.items() if k != 'sprite'}, 'rig': name}
        r, clip = self._worn(b, path, extra)
        repeat, every = b.get('repeat', False), 0.0
        if repeat is True:
            every = self.natural_size(r)[0]
            first, n, *_ = self.rigs[r]
            self.tiles |= {int(rest[6]) for *_, rest in self.parts[first:first + n] if rest[6] != NO_SPRITE}
        elif repeat is not False:
            every = number(repeat, f'{path}.repeat')
        scale = number(b.get('scale'), f'{path}.scale', 1.0)
        if scale != 1.0:
            fail(f'{path}.scale', 'una capa se escala en "sprites" o en la pieza de su titere')
        z = int(number(b.get('z'), f'{path}.z', DEPTH['layers'] + 10 * len(self.layers)))
        self.layers.append((r, clip, z, phase_mask(b.get('phases'), f'{path}.phases'),
                            *(number(b.get(n), f'{path}.{n}', 0) for n in ('x', 'y', 'speed_x', 'speed_y')), every,
                            number(b.get('parallax'), f'{path}.parallax', 1.0)))

    # ---- binario

    def pages(self):
        """(paginas `pngs.Image`, [(pagina, x, y, w, h, left, top)] de cada sprite). Una pagina no pasa de 2048 px,
        salvo un dibujo mas grande, que va solo en la suya."""
        if hasattr(self, '_pages'):
            return self._pages
        cut = []
        for i, s in enumerate(self.sprites):
            img = pngs.load(self.files[s['name']])
            if i in self.tiles:  # se repite: su borde sigue con el lado contrario y no deja raya
                x, y, w, h, img = 0, 0, img.w, img.h, img.wrapped()
            else:
                x, y, w, h = img.bounds()
                img = img.crop(x - 1, y - 1, w + 2, h + 2).bled()
                x, y, w, h = x - 1, y - 1, w + 2, h + 2
            if max(img.w, img.h) > BIGGEST:
                fail(f'sprites.{s["name"]}', f'mide {img.w}x{img.h} y el maximo es {BIGGEST}')
            cut.append((x, y, w, h, img))
        places, sizes = pngs.shelves([(c[4].w, c[4].h) for c in cut], PAGE)
        pages = [pngs.Image(w, h) for w, h in sizes]
        cells = []
        for i, ((x, y, w, h, img), (page, px, py)) in enumerate(zip(cut, places)):
            s, edge = self.sprites[i], i in self.tiles
            pages[page].paste(img, px, py)
            # una pieza que se repite pisa un pixel de la copia vecina, que ahi es igual: asi no queda una raya entre las dos
            cells.append((page, px + edge, py + edge, w + edge, h, (x - s['pivot'][0]) * s['scale'],
                          (s['pivot'][1] - y) * s['scale']))
        self._pages = pages, cells
        return self._pages

    def pack(self):
        pages, cells = self.pages()
        sprites = b''.join(struct.pack('<HHHHHHfff', page, x, y, w, h, 0, left, top, s['scale'])
                           for (page, x, y, w, h, left, top), s in zip(cells, self.sprites))
        track = lambda t: struct.pack('<HHI', t[0], t[1], t[2] << 24 | t[3])  # noqa: E731
        sections = [
            b'\0' * 12 * len(pages), sprites, b''.join(struct.pack('<4H', *r) for r in self.rigs),
            b''.join(struct.pack('<HBxxxxx8f', p, a, *map(float, rest)) for p, a, rest in self.parts),
            b''.join(struct.pack('<HHfBxxx', *c) for c in self.clips), b''.join(map(track, self.tracks)),
            b''.join(struct.pack('<4f', *k) for k in self.keys),
            b''.join(struct.pack('<BBBBHHhxx5f', *b) for b in self.binds),
            b''.join(struct.pack('<HHhBx6f', *l) for l in self.layers)]
        counts = [len(x) for x in (pages, self.sprites, self.rigs, self.parts, self.clips, self.tracks, self.keys,
                                   self.binds, self.layers)]
        for name, n, most in zip(('paginas', 'sprites', 'titeres', 'piezas', 'clips', 'pistas', 'claves'), counts,
                                 (65535,) * 6 + (0xFFFFFF,)):
            if n > most:
                fail('arte', f'son demasiadas {name}: {n}')
        at, directory = 16 + 8 * len(sections), b''
        for data, n in zip(sections, counts):
            directory += struct.pack('<II', at, n)
            at += len(data)
        images = [p.png() for p in pages]
        table = b''
        for page, img in zip(pages, images):
            table += struct.pack('<IIHH', at, len(img), page.w, page.h)
            at += len(img)
        sections[0] = table
        body = directory + b''.join(sections) + b''.join(images)
        return struct.pack('<4sHHII', b'CHAR', VERSION, len(sections), 16 + len(body), zlib.crc32(body)) + body

    def header(self, space):
        """Nombres de titeres y clips para un jefe escrito en C++ (`shared/rig_art.h`)."""
        ident = lambda s: re.sub(r'\W', '_', s)  # noqa: E731
        lines = ['#pragma once', '// Generado por tools/charte.py header: no editar.', '#include <cstdint>',
                 f'namespace {space}', '{']
        lines.append('enum Rig : uint16_t { ' + ', '.join(f'{ident(n)} = {i}' for n, i in self.rig_ids.items()) + ' };')
        for name, i in self.rig_ids.items():
            clips = ', '.join(f'{ident(n)} = {k}' for n, k in self.clip_ids[i].items())
            lines.append(f'namespace {ident(name)}_clip {{ enum Clip : uint16_t {{ {clips} }}; }}')
        return '\n'.join([*lines, '}', ''])


def level_beside(folder):
    """El nivel de esa carpeta: nivel.json o, si es el unico, el .json que haya ademas de arte.json."""
    found = [p for p in sorted(Path(folder).glob('*.json')) if p.name != 'arte.json']
    path = next((p for p in found if p.name == 'nivel.json'), found[0] if len(found) == 1 else None)
    return chlvl.load(path)[0] if path else None


def load(path, level=None):
    """El `Art` de un arte.json (o de la carpeta que lo tiene). LevelError si algo no cuadra."""
    path = Path(path)
    path = path / 'arte.json' if path.is_dir() else path
    try:
        data = json.loads(path.read_text(encoding='utf-8-sig'))
    except json.JSONDecodeError as e:
        raise LevelError(f'{path.name} no es un .json valido: linea {e.lineno}, columna {e.colno}') from e
    return Art(data, path.parent, level or level_beside(path.parent))


def beside(level_path):
    """El arte.json que acompana a un nivel (en su misma carpeta), o None."""
    path = Path(level_path).parent / 'arte.json'
    return path if path.exists() else None


TABLE_OF = {'trigger': 'triggers', 'group': 'groups', 'beam': 'beams', 'move': 'moves', 'ride': 'rides',
            'minions': 'minions', 'shots': 'triggers', 'beam_warn': 'beams', 'beam_fire': 'beams',
            'platforms': 'platforms', 'switch_ready': 'switches', 'switch_wait': 'switches'}


def lint(art, level):
    """Avisos: lo que el arte viste y el nivel no tiene, y lo que se quedaria con sus formas de colores."""
    worn = {}
    for b in art.binds:
        worn.setdefault(ROLES[b[0]], set()).add(b[1])
    for role, table in TABLE_OF.items():
        n = len(level.get(table, []))
        for i in sorted(worn.get(role, ())):
            if i != ANY and i >= n:
                yield f'arte: viste {table}[{i}], que el nivel no tiene'
    if 'boss' not in worn:
        yield 'arte: nada viste al jefe'
    for role, table in (('minions', 'minions'), ('shots', 'triggers'), ('beam_fire', 'beams')):
        have = worn.get(role, set())
        bare = [] if ANY in have else [i for i in range(len(level.get(table, []))) if i not in have]
        if bare:
            yield f'{table}{bare}: sin dibujo, saldran con su forma de color'
    used = {int(rest[6]) for *_, rest in art.parts} | {int(k[1]) for t in art.tracks if t[2] == 6
                                                       for k in art.keys[t[3]:t[3] + t[1]]}
    idle = sorted(set(art.files) - {art.sprites[i]['name'] for i in used if i != NO_SPRITE})
    if idle:
        yield f'sprites sin usar: {", ".join(idle[:8])}' + (f' y {len(idle) - 8} mas' if len(idle) > 8 else '')


def main(argv=None):
    ap = argparse.ArgumentParser(description='Arte de niveles custom: arte.json + sprites/ -> .charte')
    ap.add_argument('cmd', choices=('pack', 'check', 'header'))
    ap.add_argument('file', type=Path)
    ap.add_argument('-o', '--out', type=Path, help='destino (por defecto, junto a arte.json)')
    a = ap.parse_args(argv)
    try:
        art = load(a.file)
        data = art.pack()
        folder = art.folder
        for level in sorted(folder.glob('*.json')):
            if level.name != 'arte.json':
                for w in lint(art, chlvl.load(level)[0]):
                    print(f'aviso ({level.name}): {w}', file=sys.stderr)
        print(f'{len(art.sprites)} sprites en {len(art.pages()[0])} paginas, {len(art.rigs)} titeres, '
              f'{len(art.keys)} claves: {len(data)} bytes')
        if a.cmd == 'check':
            return 0
        out = a.out or folder / ('arte.charte' if a.cmd == 'pack' else f'{folder.name}_rigs.h')
        out.write_bytes(data if a.cmd == 'pack' else art.header(re.sub(r'\W', '_', folder.name)).encode())
        print(out)
        return 0
    except (LevelError, OSError, UnicodeDecodeError) as e:
        print('error:', e, file=sys.stderr)
        return 1


if __name__ == '__main__':
    sys.exit(main())
