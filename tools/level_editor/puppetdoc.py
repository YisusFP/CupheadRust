"""El arte.json abierto en la ventana de titeres: mover, girar y colgar piezas, claves, pivotes, y deshacer. Sin ventana.

Todo cambio se prueba con `charte.Art` antes de aceptarlo: si no sirve, el archivo queda como estaba (LevelError).
"""
import copy
import math
from pathlib import Path

from .. import charte
from . import puppets
from .model import write
from .schema import LevelError, tidy

MAX_UNDO, SAME = 200, 0.012  # dos claves a menos de eso (s) son la misma
RELATIVE = {'x': 0.0, 'y': 0.0, 'rot': 0.0, 'sx': 1.0, 'sy': 1.0, 'alpha': 1.0}  # lo que no cambia la pose de reposo
MOVABLE = 'x', 'y', 'rot', 'sx', 'sy', 'alpha'


class PuppetDoc:
    def __init__(self, path, level=None):
        self.path, self.level = Path(path), level
        self._undo, self._redo = [], []
        self.reload()

    def reload(self):
        """Lee el archivo de nuevo. LevelError si no sirve."""
        art = charte.load(self.path, self.level)
        self.data, self.art, self._saved = art.data, art, copy.deepcopy(art.data)
        self._undo, self._redo = [], []

    @property
    def dirty(self):
        return self.data != self._saved

    def save(self):
        write(self.path, (charte.to_text(self.data) + '\n').encode('utf-8'))
        self._saved = copy.deepcopy(self.data)

    def look(self):
        """Vuelve a mirar que dibujos hay en sprites/."""
        self.art = charte.Art(self.data, self.path.parent, self.level or charte.level_beside(self.path.parent))

    # ---- cambios

    def change(self, action, merge=None):
        """Aplica `action(datos)`. `merge`: los cambios seguidos con el mismo valor (un arrastre) se deshacen juntos."""
        data = copy.deepcopy(self.data)
        action(data)
        art = charte.Art(data, self.path.parent, self.level or charte.level_beside(self.path.parent))
        if data == self.data:
            return False
        if not (merge and self._undo and self._undo[-1][0] == merge):
            self._undo = (self._undo + [(merge, self.data)])[-MAX_UNDO:]
        self._redo, self.data, self.art = [], data, art
        return True

    def settle(self):
        """Termina un arrastre: el que sigue se deshace aparte."""
        if self._undo:
            self._undo[-1] = None, self._undo[-1][1]

    def _step(self, back, forth):
        if back:
            _, data = back.pop()
            forth.append((None, self.data))
            self.data, self.art = data, charte.Art(data, self.path.parent, self.level or charte.level_beside(self.path.parent))

    def undo(self):
        self._step(self._undo, self._redo)

    def redo(self):
        self._step(self._redo, self._undo)

    # ---- lectura

    def rig(self, name):
        return self.data['rigs'][name]

    def editable(self, name):
        """Un titere de un solo dibujo (`sprite` o `frames`) no tiene piezas que mover."""
        return 'parts' in self.rig(name)

    def clips(self, name):
        return list(self.art.clip_ids[self.art.rig_ids[name]])

    def parts(self, name):
        """[(nombre, padre o None)] con el padre siempre antes."""
        r = self.art.rig_ids[name]
        first, names = self.art.rigs[r][0], list(self.art.part_ids[r])
        ups = [self.art.parts[first + i][0] for i in range(len(names))]
        return [(n, names[u] if u < len(names) else None) for n, u in zip(names, ups)]

    def secs(self, name, clip):
        r = self.art.rig_ids[name]
        return puppets.clip_of(self.art, r, self.art.clip_ids[r][clip])[2]

    def pose(self, name, clip, t):
        """Los valores de cada pieza en ese instante (sin `clip`, los de reposo)."""
        r = self.art.rig_ids[name]
        if clip:
            return puppets.locals_of(self.art, r, self.art.clip_ids[r][clip], t)
        first, n, *_ = self.art.rigs[r]
        return [list(rest) for *_, rest in self.art.parts[first:first + n]]

    def times(self, name, clip, part=None):
        """Los instantes con claves de una pieza, o de todas."""
        tracks = self.rig(name).get('clips', {}).get(clip, {}).get('tracks', {}) if clip and self.editable(name) else {}
        out = set()
        for track, keys in tracks.items():
            if isinstance(keys, list) and (part is None or track.rpartition('.')[0] == part):
                out |= {k['t'] if isinstance(k, dict) else k[0] for k in keys}
        return sorted(out)

    def _part(self, data, name, part):
        for p in data['rigs'][name].get('parts', []):
            if p.get('name', p.get('sprite')) == part:
                return p
        raise LevelError('Este títere es un solo dibujo: no tiene piezas que mover')

    # ---- piezas

    def put(self, name, part, values, clip=None, t=0.0, merge=None):
        """Deja la pieza con esos valores (`{'x': ..., 'rot': ...}`, tal como se ven): en su pose de reposo o, con `clip`,
        en una clave en el instante `t`."""
        rest = dict(zip(charte.PROPS, self.pose(name, None, 0)[[n for n, _ in self.parts(name)].index(part)]))

        def action(data):
            spec = self._part(data, name, part)
            for prop, v in values.items():
                if not clip:
                    k = spec.get('scale', 1) or 1 if prop in ('sx', 'sy') else 1  # `scale` multiplica a los dos
                    spec[prop] = tidy(v / k, 3)
                    continue
                body = data['rigs'][name]['clips'][clip]
                if not body.get('absolute'):
                    plain = rest[prop]
                    v = v / plain if prop in ('sx', 'sy', 'alpha') and plain else v - plain if prop in 'x y rot' else v
                self._key(body, f'{part}.{prop}', tidy(v, 3), t, self.secs(name, clip),
                          rest[prop] if body.get('absolute') else RELATIVE[prop])
        return self.change(action, merge)

    @staticmethod
    def _key(clip, track, v, t, secs, plain):
        """Pone una clave. Una pista nueva sale de la pose de reposo y, si el clip va en bucle, vuelve a ella."""
        tracks, (part, _, prop) = clip.setdefault('tracks', {}), track.rpartition('.')
        both = tracks.pop(f'{part}.scale', None) if prop in ('sx', 'sy') else None
        if both:  # se movian juntos: ahora cada uno por su lado
            tracks[f'{part}.sx'], tracks[f'{part}.sy'] = both, copy.deepcopy(both)
        if track not in tracks:
            tracks[track] = [[0, plain, 'smooth']] if t > SAME else []
            if clip.get('loop', True) and SAME < t < secs - SAME:
                tracks[track].append([tidy(secs, 3), plain])
        keys, at = tracks[track], tidy(t, 3)
        time = lambda k: k['t'] if isinstance(k, dict) else k[0]  # noqa: E731
        for i, k in enumerate(keys):
            if abs(time(k) - t) < SAME:
                if isinstance(k, dict):
                    k['v'] = v
                else:
                    keys[i] = [k[0], v, *k[2:]]
                break
        else:
            i = sum(time(k) < t for k in keys)
            if i and isinstance(keys[i - 1], list) and len(keys[i - 1]) == 2:
                keys[i - 1] = [*keys[i - 1], 'smooth']
            keys.insert(i, [at, v, 'smooth'])
        ends = [k for k in keys if time(k) in (0, tidy(secs, 3))]
        if clip.get('loop', True) and secs > 0 and len(ends) == 2 and time(keys[i]) in (0, tidy(secs, 3)):
            for k in ends:  # en un bucle el primero y el ultimo son la misma pose
                if isinstance(k, list):
                    k[1] = v

    def drop_keys(self, name, clip, part, t):
        """Borra las claves de la pieza en ese instante."""
        def action(data):
            tracks = data['rigs'][name]['clips'][clip].get('tracks', {})
            for track in [n for n in tracks if n.rpartition('.')[0] == part and isinstance(tracks[n], list)]:
                tracks[track] = [k for k in tracks[track] if abs((k['t'] if isinstance(k, dict) else k[0]) - t) >= SAME]
                if not tracks[track]:
                    del tracks[track]
        return self.change(action)

    def pivot(self, name, part, at_pose, u, v, merge=None):
        """Lleva el pivote del dibujo al pixel (`u`, `v`) sin que la pieza se mueva de su lugar en la pose de reposo."""
        i = [n for n, _ in self.parts(name)].index(part)
        sprite = self.art.sprites[int(at_pose[i][puppets.SPRITE])]
        du, dv = (u - sprite['pivot'][0]) * sprite['scale'], -(v - sprite['pivot'][1]) * sprite['scale']

        def action(data):
            data.setdefault('sprites', {}).setdefault(sprite['name'], {})['pivot'] = [tidy(u, 1), tidy(v, 1)]
            if self.editable(name):
                spec, rest = self._part(data, name, part), self.pose(name, None, 0)[i]
                x, y = puppets.apply(puppets.trs(rest[0], rest[1], *rest[2:5]), du, dv)
                spec['x'], spec['y'] = tidy(x), tidy(y)
        return self.change(action, merge)

    def add_part(self, name, sprite, parent=None):
        """Cuelga un dibujo nuevo. Devuelve el nombre de la pieza."""
        taken = {n for n, _ in self.parts(name)}
        new = next(n for n in (sprite, *(f'{sprite}_{i}' for i in range(2, 200))) if n not in taken)
        top = max((p[puppets.Z] for p in self.pose(name, None, 0)), default=0)

        def action(data):
            if 'parts' not in data['rigs'][name]:
                raise LevelError('Este títere es un solo dibujo. Crea uno nuevo para armarlo con piezas')
            piece = {'name': new, 'parent': parent, 'sprite': sprite, 'x': 0, 'y': 0, 'z': int(top) + 1}
            data['rigs'][name]['parts'].append({k: v for k, v in piece.items() if v is not None})
        self.change(action)
        return new

    def _rehang(self, data, name, part, parent):
        """Cuelga `part` de `parent` con los valores que la dejan donde esta en la pose de reposo."""
        names, pose = [n for n, _ in self.parts(name)], self.pose(name, None, 0)
        world = [m for m, _ in puppets.place(self.art, self.art.rig_ids[name], pose)]
        back = puppets.invert(world[names.index(parent)]) if parent else puppets.IDENTITY
        if back is None:
            raise LevelError(f'«{parent}» está aplastada: no se puede colgar nada de ella')
        i = names.index(part)
        a, b, c, d, x, y = puppets.inside(back, world[i])
        sx = math.copysign(math.hypot(a, b), pose[i][puppets.SX]) or 1e-3
        turn = math.degrees(math.atan2(math.copysign(1, sx) * b, math.copysign(1, sx) * a))
        spec = self._part(data, name, part)
        k = spec.get('scale', 1) or 1
        spec.pop('parent', None)
        if parent:
            spec['parent'] = parent
        for prop, v, plain in (('x', x, 0), ('y', y, 0), ('rot', turn, 0), ('sx', sx / k, 1),
                               ('sy', (a * d - b * c) / sx / k, 1)):
            if prop in spec or abs(v - plain) > 5e-4:
                spec[prop] = tidy(v, 3)

    def delete_part(self, name, part):
        """Quita una pieza; las que colgaban de ella pasan a colgar de su padre, donde estaban."""
        up = dict(self.parts(name))[part]

        def action(data):
            rig, gone = data['rigs'][name], self._part(data, name, part)
            if len(rig['parts']) == 1:
                raise LevelError('Un títere necesita una pieza por lo menos')
            for child in [n for n, p in self.parts(name) if p == part]:
                self._rehang(data, name, child, up)
            rig['parts'].remove(gone)
            for clip in rig.get('clips', {}).values():
                for track in [t for t in clip.get('tracks', {}) if t.rpartition('.')[0] == part]:
                    del clip['tracks'][track]
        self.change(action)

    def hang(self, name, part, parent):
        """Cambia de quien cuelga, sin que se mueva de donde esta en la pose de reposo."""
        up = dict(self.parts(name))
        above = parent
        while above:
            if above == part:
                raise LevelError(f'«{part}» no puede colgar de sí misma ni de algo que cuelga de ella')
            above = up[above]
        return self.change(lambda data: self._rehang(data, name, part, parent))

    # ---- titeres y clips

    def _new_name(self, name, taken):
        name = name.strip()
        if not name or name in taken:
            raise LevelError(f'Ya existe «{name}»' if name else 'Le falta un nombre')
        return name

    def add_rig(self, name, sprite):
        name = self._new_name(name, self.data.get('rigs', {}))
        self.change(lambda d: d.setdefault('rigs', {}).update({name: {
            'parts': [{'name': sprite, 'sprite': sprite}], 'clips': {'quieto': {'secs': 1, 'tracks': {}}}}}))
        return name

    def add_clip(self, name, clip, secs=1.0, loop=True, like=None):
        """Un clip nuevo, vacio o copia de `like`."""
        clip = self._new_name(clip, self.clips(name))
        if not self.editable(name):
            raise LevelError('Este títere es un solo dibujo: su clip son sus cuadros')

        def action(data):
            clips = data['rigs'][name].setdefault('clips', {})
            body = copy.deepcopy(clips[like]) if like else {'secs': secs, 'tracks': {}}
            clips[clip] = body if loop else {**body, 'loop': False}
        self.change(action)
        return clip

    def set_clip(self, name, clip, **values):
        """Duracion (`secs`) y bucle (`loop`) de un clip."""
        self.change(lambda d: d['rigs'][name].setdefault('clips', {}).setdefault(clip, {}).update(values))
