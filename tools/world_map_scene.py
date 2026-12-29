"""Lector de las escenas de mapa de Unity (`scene_map_world_N.unity`): jerarquia, dibujos, animaciones y colisiones.

Lo usa world_map_pack.py (islas 2 y 3, y el infierno). Todo sale en unidades de mapa (1 = 100 px).
"""
import json
import math
import os
import re
import struct
from pathlib import Path

import unity_anim


def field(body, key):
    m = re.search(rf'^  {key}: (.*)$', body, re.M)
    return m[1].strip() if m else ''


def numbers(text):
    return [float(x) for x in re.findall(r'[xyzw]: ([-\d.eE+]+)', text)]


def ref(text):
    m = re.search(r'fileID: (-?\d+)', text or '')
    return int(m[1]) if m else 0


def guid(text):
    m = re.search(r'guid: (\w{32})', text or '')
    return m[1] if m else None


class Names:
    """guid -> nombre del asset. Leer los .meta es lento: con `cache` se guarda lo ya visto."""
    FOLDERS = (('Scripts/Assembly-CSharp', ''), ('AnimatorController', ''), ('AnimationClip', ''),
               ('Sprite', r'(world|boss_flag|level_flag|w[123]_npc|zoo_)'))

    def __init__(self, assets, cache):
        self.assets, self.cache = Path(assets), Path(cache)
        self.table = json.loads(self.cache.read_text()) if self.cache.is_file() else {}
        self.scanned = set()

    def __getitem__(self, key):
        for folder, pattern in self.FOLDERS:
            if key in self.table:
                break
            path = self.assets / folder
            if folder in self.scanned or not path.is_dir():
                continue
            self.scanned.add(folder)
            for name in os.listdir(path):
                if name.endswith('.meta') and re.match(pattern, name, re.I):
                    with (path / name).open('rb') as f:
                        found = re.search(rb'guid: (\w{32})', f.read(256))
                    if found:
                        stem = re.sub(r'(\.(asset|cs|controller|anim))?\.meta$', '', name)
                        self.table.setdefault(found[1].decode(), stem)
            self.cache.write_text(json.dumps(self.table))
        return self.table[key]

    def get(self, key):
        try:
            return self[key]
        except KeyError:
            return '?' + key


class Scene:
    def __init__(self, path, names):
        self.names, self.objects, self.nodes = names, {}, {}
        text = Path(path).read_text(encoding='utf8')
        self.blocks = {int(m[2]): (int(m[1]), m[3]) for m in
                       re.finditer(r'--- !u!(\d+) &(-?\d+)[^\n]*\n(.*?)(?=\n--- !u!|\Z)', text, re.S)}
        for i, (kind, b) in self.blocks.items():
            if kind == 1:
                self.objects[i] = dict(name=field(b, 'm_Name'), active=field(b, 'm_IsActive') == '1',
                                       parts=[int(x) for x in re.findall(r'component: \{fileID: (-?\d+)', b)])
            elif kind in (4, 224):
                kids = re.search(r'm_Children:\n((?:  - .*\n?)*)', b)
                self.nodes[i] = dict(go=ref(field(b, 'm_GameObject')), p=numbers(field(b, 'm_LocalPosition')),
                                     s=numbers(field(b, 'm_LocalScale')), r=numbers(field(b, 'm_LocalRotation')),
                                     father=ref(field(b, 'm_Father')), order=int(field(b, 'm_RootOrder') or 0),
                                     kids=[int(x) for x in re.findall(r'fileID: (-?\d+)', kids[1])] if kids else [])

    def roots(self):
        return sorted((t for t, n in self.nodes.items() if n['father'] not in self.nodes),
                      key=lambda t: self.nodes[t]['order'])

    def world(self, t):
        """Afin 2D (a, b, c, d, x, y) y z."""
        n = self.nodes[t]
        angle = 2 * math.atan2(n['r'][2], n['r'][3])
        cs, sn = math.cos(angle), math.sin(angle)
        m = (cs * n['s'][0], sn * n['s'][0], -sn * n['s'][1], cs * n['s'][1], *n['p'])
        if n['father'] not in self.nodes:
            return m
        p = self.world(n['father'])
        return (p[0] * m[0] + p[2] * m[1], p[1] * m[0] + p[3] * m[1], p[0] * m[2] + p[2] * m[3],
                p[1] * m[2] + p[3] * m[3], p[0] * m[4] + p[2] * m[5] + p[4], p[1] * m[4] + p[3] * m[5] + p[5],
                p[6] + m[6])

    def script(self, body):
        return self.names.get(guid(field(body, 'm_Script')))

    def walk(self):
        """Cada objeto con sus partes: (nodo, nombre, activo en la jerarquia, obstaculo, [(id, clase, texto, script)]).

        `obstaculo` es (nombre, 'ToEnable' | 'ToDisable' | None) si cuelga de un MapLevelDependentObstacle.
        """
        def visit(t, active, gate):
            go = self.objects[self.nodes[t]['go']]
            parts = [(c, *self.blocks[c]) for c in go['parts'] if c in self.blocks]
            parts = [(c, k, b, self.script(b) if k == 114 else '') for c, k, b in parts]
            if gate and go['name'] in ('ToEnable', 'ToDisable'):
                gate, active = (gate[0], go['name']), True
            else:
                active = active and go['active']
            if any(s in ('MapLevelDependentObstacle', 'SharedMapGate', 'MapLevelMausoleumEntity', 'BoatmanEnabler') for *_, s in parts):
                gate = (go['name'], None)
            yield t, go['name'], active, gate, parts
            for kid in self.nodes[t]['kids']:
                if kid in self.nodes:
                    yield from visit(kid, active, gate)
        for t in self.roots():
            yield from visit(t, True, None)

    def ancestors(self, t):
        while t in self.nodes:
            yield t
            t = self.nodes[t]['father']

    def drawings(self):
        """Los SpriteRenderer con el orden que tienen en marcha.

        MapSprite.Awake pasa a la capa Map y al orden 0 lo que cuelga de el, y MapSprite.Update pone z = y: dentro del
        orden 0 manda la altura del objeto (`depth`), no la del dibujo.
        """
        out = []
        for t, name, active, gate, parts in self.walk():
            body = next((b for _, k, b, _ in parts if k == 212 and field(b, 'm_Enabled') == '1'), None)
            if body is None:
                continue
            order, w = int(field(body, 'm_SortingOrder')), self.world(t)
            depth, sprite_root, clip, parallax = w[6], False, None, None
            for up in self.ancestors(t):
                own = [self.blocks[c] for c in self.objects[self.nodes[up]['go']]['parts'] if c in self.blocks]
                for kind, b in own:
                    if kind == 95 and clip is None:
                        clip = (guid(field(b, 'm_Controller')), up)
                    if kind == 114 and '_cameraStartPosition:' in b and not parallax:
                        parallax = float(field(b, 'percentage')), numbers(field(b, '_cameraStartPosition'))
                    if kind == 114 and 'zOffset:' in b and not sprite_root:
                        root = self.world(up)
                        depth = root[5] + float(field(b, 'zOffset')) + w[6] - root[6]
                        if field(b, 'playerCanWalkBehind') != '0':
                            sprite_root, order = True, 0
            key = guid(field(body, 'm_Sprite'))
            tint = [float(x) for x in re.findall(r': ([\d.]+)', field(body, 'm_Color'))]
            out.append(dict(name=name, node=t, active=active, gate=gate, order=order, depth=depth, matrix=w,
                            sprite=self.names.get(key) if key else None, sorted=sprite_root, tint=tint,
                            layer=int(field(body, 'm_SortingLayer') or 0), animator=clip, parallax=parallax))
        return out

    def drawings_cache(self):
        if not hasattr(self, '_drawings'):
            self._drawings = self.drawings()
        return self._drawings

    def layer_changers(self):
        """MapLayerChanger encendidos: (nombre, orden que le ponen al jugador, obstaculo, puntos), uno por linea."""
        order = {}
        for _, name, active, gate, parts in self.walk():
            body = next((b for *_, b, s in parts if s == 'MapLayerChanger'), None)
            if body and (active or gate):
                order[name] = int(field(body, 'sortingOrder'))
        return [(name, order[name], gate, data) for name, _, _, gate, kind, trigger, data in self.colliders()
                if name in order and trigger and kind == 'edge']

    def colliders(self):
        """(nombre, padre, activo, obstaculo, 'edge' | 'circle' | 'box', datos en unidades de mapa)."""
        for t, name, active, gate, parts in self.walk():
            w = self.world(t)
            up = self.nodes[t]['father']
            parent = self.objects[self.nodes[up]['go']]['name'] if up in self.nodes else ''
            put = lambda x, y: (w[0] * x + w[2] * y + w[4], w[1] * x + w[3] * y + w[5])  # noqa: E731
            for _, kind, b, _ in parts:
                if kind not in (58, 61, 68) or field(b, 'm_Enabled') == '0':
                    continue
                trigger = field(b, 'm_IsTrigger') == '1'
                off = numbers(field(b, 'm_Offset'))
                if kind == 58:
                    data = (*put(*off), float(field(b, 'm_Radius')) * math.hypot(w[0], w[1]))
                elif kind == 61:
                    size = numbers(field(b, 'm_Size'))
                    data = (*put(*off), size[0] * abs(w[0]) / 2, size[1] * abs(w[3]) / 2)
                else:
                    rows = re.search(r'm_Points:\n((?:  - .*\n?)*)', b)[1]
                    data = [put(p[0] + off[0], p[1] + off[1]) for p in map(numbers, rows.splitlines())]
                yield name, parent, active, gate, {58: 'circle', 61: 'box', 68: 'edge'}[kind], trigger, data


def levels_of(body):
    """El arreglo `_levels` (hexadecimal, enteros de 32 bits)."""
    text = re.search(r'_levels: (\w*)', body)
    raw = bytes.fromhex(text[1]) if text else b''
    return [v[0] for v in struct.iter_unpack('<i', raw)]


def default_clip(assets, names, key):
    """El clip con el que arranca un AnimatorController."""
    text = (Path(assets) / 'AnimatorController' / (names[key] + '.controller')).read_text(encoding='utf8')
    state = re.search(r'm_DefaultState: \{fileID: (-?\d+)', text)[1]
    body = re.search(rf'&{state}\n(.*?)(?=\n---|\Z)', text, re.S)[1]
    motion = guid(re.search(r'm_Motion: (.*)', body)[1])
    return motion and unity_anim.Clip(Path(assets) / 'AnimationClip' / (names[motion] + '.anim'))
