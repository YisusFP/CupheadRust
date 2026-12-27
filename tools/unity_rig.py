"""Trae un titere de un proyecto de Unity exportado como texto (AssetRipper) al arte.json de un nivel custom.

Uso: python tools/unity_rig.py GameObject/MiJefe.prefab carpeta_del_nivel [--name jefe] [--root Hijo/Nieto] [--clips a b]

Lee la jerarquia de Transform con sus SpriteRenderer y los AnimationClip de su Animator (o los de --clips), y agrega a
carpeta/arte.json un titere con las mismas piezas, pivotes y curvas; los dibujos van a carpeta/sprites. La carpeta Assets
del proyecto se dice con CUPHEAD_UNITY. Son dibujos de otro juego: se quedan en tu computadora, no se suben al repo.
"""
import argparse
import json
import math
import os
import re
import struct
import sys
import tempfile
import zlib
from collections import defaultdict
from pathlib import Path

try:
    from . import charte, pngs, unity_anim
except ImportError:  # corrido como programa
    import charte
    import pngs
    import unity_anim

LevelError = charte.LevelError
TRANSFORM, GAME_OBJECT, ANIMATOR, RENDERER = (4, 224), 1, 95, 212


def fail(msg):
    raise LevelError(msg)


def clean(v):
    """Corto y sin -0."""
    v = round(v, 4) + 0.0
    return int(v) if v == int(v) else v


def numbers(text):
    return {k: float(v) for k, v in re.findall(r'([xyzwrgba]): ([^,}]+)', text)}


class Scene:
    """Los objetos de un .prefab o un .unity: {id: (clase, texto)}."""

    def __init__(self, path):
        parts = re.split(r'^--- !u!(\d+) &(-?\d+).*\n', path.read_text(encoding='utf8'), flags=re.M)
        self.docs = {i: (int(cls), text) for cls, i, text in zip(parts[1::3], parts[2::3], parts[3::3])}
        self.on = defaultdict(dict)  # GameObject -> {clase: texto} de sus componentes
        self.transform_of = {}
        for i, (cls, text) in self.docs.items():
            owner = self.ref(text, 'm_GameObject')
            if owner:
                self.on[owner].setdefault(cls, text)
                if cls in TRANSFORM:
                    self.transform_of[owner] = i

    @staticmethod
    def field(text, name, default=''):
        m = re.search(rf'^  {name}: (.*)$', text, re.M)
        return m[1].strip() if m else default

    @classmethod
    def ref(cls, text, name):
        m = re.search(r'fileID: (-?\d+)', cls.field(text, name))
        return m[1] if m and m[1] != '0' else None

    def name(self, transform):
        return self.field(self.docs[self.ref(self.docs[transform][1], 'm_GameObject')][1], 'm_Name')

    def children(self, transform):
        block = re.search(r'^  m_Children:\n((?:  - .*\n)*)', self.docs[transform][1], re.M)
        return [i for i in re.findall(r'fileID: (-?\d+)', block[1] if block else '') if i in self.docs]

    def find(self, path):
        """El Transform de esa ruta ("Jefe/Cabeza"), o la raiz del archivo."""
        roots = [i for i, (cls, text) in self.docs.items() if cls in TRANSFORM and not self.ref(text, 'm_Father')]
        if not path:
            if len(roots) != 1:
                fail(f'Hay {len(roots)} objetos en la raíz; elige uno con --root: '
                     + ', '.join(sorted(map(self.name, roots))[:12]))
            return roots[0]
        here = [i for i, (cls, _) in self.docs.items() if cls in TRANSFORM]
        for step in path.split('/'):
            found = [i for i in here if self.name(i) == step]
            if not found:
                fail(f'No hay ningún objeto «{step}» en «{path}»')
            here = [c for i in found for c in self.children(i)] if step is not path.split('/')[-1] else found
        return here[0]


def flat(q):
    """La parte plana de un giro: (grados, espejo). Unity voltea un dibujo girandolo 180 sobre el eje y."""
    x, y, z, w = (q.get(k, 0) for k in 'xyzw')
    a, b = 1 - 2 * (y * y + z * z), 2 * (x * y + w * z)
    flip = -1 if 1 - 2 * (x * x + y * y) < 0 and abs(y) > abs(x) else 1
    return math.degrees(math.atan2(b * flip, a * flip)), flip


class Importer:
    def __init__(self, assets, scene, root, folder, name):
        self.assets, self.scene, self.folder, self.name = Path(assets), scene, folder, name
        self.said, self.parts, self.by_path, self.sprites = [], [], {}, {}
        self.boxes, self._sheets, self._guids = [], None, {}
        self._walk(root, '', None, True)

    # ---- jerarquia

    def _walk(self, at, path, parent, whole):
        doc = self.scene.docs[at][1]
        owner = self.scene.ref(doc, 'm_GameObject')
        renderer = self.scene.on[owner].get(RENDERER)
        pos, scale = numbers(self.scene.field(doc, 'm_LocalPosition')), numbers(self.scene.field(doc, 'm_LocalScale'))
        deg, flip = flat(numbers(self.scene.field(doc, 'm_LocalRotation')))
        me = dict(path=path, parent=parent, mirror=flip, x=pos['x'], y=pos['y'],
                  depth=pos.get('z', 0) + (parent['depth'] if parent else 0),
                  rot=deg, sx=scale['x'] * flip, sy=scale['y'], sprite=None, order=0, alpha=1.0, drawn=False,
                  off=self.scene.field(self.scene.docs[owner][1], 'm_IsActive', '1') == '0' and not whole)
        if whole:  # la raiz es el origen del titere: donde estaba en la escena no importa
            me.update(x=0.0, y=0.0, depth=0.0)
        if renderer:
            me.update(drawn=True, order=int(self.scene.field(renderer, 'm_SortingOrder', '0')),
                      enabled=self.scene.field(renderer, 'm_Enabled', '1') == '1',
                      flips=[-1 if self.scene.field(renderer, f'm_Flip{a}', '0') == '1' else 1 for a in 'XY'],
                      alpha=numbers(self.scene.field(renderer, 'm_Color', '{a: 1}')).get('a', 1.0),
                      guid=(re.search(r'guid: (\w+)', self.scene.field(renderer, 'm_Sprite')) or [0, None])[1])
        self.parts.append(me)
        self.by_path[path] = me
        for child in self.scene.children(at):
            name = self.scene.name(child)
            self._walk(child, f'{path}/{name}' if path else name, me, False)

    # ---- archivos de Unity

    def guid(self, kind, guid):
        """La ruta del recurso con ese guid en Assets/<kind>. La primera vez se leen todos los .meta (son muchos: puede
        tardar unos minutos) y queda anotado en la carpeta temporal."""
        if kind not in self._guids:
            here = str((self.assets / kind).resolve())
            index = Path(tempfile.gettempdir(), f'unity_guids_{zlib.crc32(here.encode()):08x}.json')
            count = len(list((self.assets / kind).glob('*.meta')))
            known = json.loads(index.read_text(encoding='utf8')) if index.exists() else {}
            if len(known) != count:
                known = {}
                for meta in (self.assets / kind).glob('*.meta'):
                    with open(meta, encoding='utf8', errors='ignore') as f:
                        m = re.search(r'guid: (\w+)', f.read(200))
                    known[m[1] if m else meta.name] = meta.name[:-5]
                index.write_text(json.dumps(known), encoding='utf8')
            self._guids[kind] = known
        name = self._guids[kind].get(guid)
        return self.assets / kind / name if name else None

    def sprite(self, guid):
        """Saca el dibujo a sprites/ y devuelve su nombre, o None."""
        path = guid and self.guid('Sprite', guid)
        if not path:
            return None
        name = re.sub(r'[^\w.() -]', '_', path.stem)
        if name not in self.sprites:
            out, text = self.folder / 'sprites' / f'{name}.png', path.read_text(encoding='utf8', errors='ignore')
            if re.search(r'm_RD:.*?\n    texture: \{[^}]*guid:', text, re.S):
                x0, x1, y0, y1, w, h = self._cut(path.stem, out)
            else:  # el export no trae su textura: se usa el dibujo que haya con ese nombre, o una caja para reemplazar
                x0, x1, y0, y1 = self._outline(text)
                if not out.exists():
                    w, h = max(round(x1 - x0), 1), max(round(y1 - y0), 1)
                    edge = [bytearray([255, 207, 92, 255] * w)]
                    row = lambda: bytearray([255, 207, 92, 255] + [255, 207, 92, 70] * (w - 2)  # noqa: E731
                                            + [255, 207, 92, 255] * (w > 1))
                    out.write_bytes(pngs.Image(w, h, (edge + [row() for _ in range(h - 2)] + edge)[:h]).png())
                    self.boxes.append(name)
                w, h = pngs.size(out)
            kx, ky = (x1 - x0) / w, (y1 - y0) / h
            self.sprites[name] = {'pivot': [clean(-x0 / kx), clean(y1 / ky)], 'scale': clean(kx)}
        return name

    def _cut(self, name, out):
        import unity_extract as ux
        ux.SPRITE_DIR, ux.TEX_DIR = str(self.assets / 'Sprite'), str(self.assets / 'Texture2D')
        if self._sheets is None:
            self._sheets = ux.build_guid_map(), {}
        img, *corners = ux.load_sprite(name, *self._sheets, use_world_scale=False)
        img.save(out)
        return *corners, *img.size

    @staticmethod
    def _outline(text):
        """Lo que ocupa el dibujo desde su pivote (izquierda, derecha, abajo, arriba), segun su malla."""
        n = int(re.search(r'm_VertexCount: (\d+)', text)[1])
        data = bytes.fromhex(re.search(r'_typelessdata: ([0-9a-f]+)', text)[1])
        points = [struct.unpack_from('<2f', data, len(data) // n * i) for i in range(n)]
        xs, ys = zip(*points)
        return min(xs), max(xs), min(ys), max(ys)

    def controller_clips(self):
        """Los clips del Animator de la raiz."""
        for text in (t for on in self.scene.on.values() for cls, t in on.items() if cls == ANIMATOR):
            m = re.search(r'guid: (\w+)', self.scene.field(text, 'm_Controller'))
            path = m and self.guid('AnimatorController', m[1])
            if path:
                found = re.findall(r'm_Motion: \{fileID: 7400000, guid: (\w+)', path.read_text(encoding='utf8'))
                return [p for g in dict.fromkeys(found) if (p := self.guid('AnimationClip', g))]
        return []

    # ---- clips

    def clip(self, path):
        src, tracks, lost = unity_anim.Clip(path), {}, set()
        shown = {}  # pieza -> las claves de "se ve" de su SpriteRenderer
        for c in src.curves:
            part = self.by_path.get(c.path)
            if not part or not c.keys:
                lost.add(c.path or 'la raíz')
                continue
            if c.kind == 'sprite':
                part['drawn'] = True
                tracks[c.path, 'sprite'] = [[clean(k.t), self.sprite(k.v[0])] for k in c.keys]
            elif c.kind == 'position' and c.path:
                self._pair(tracks, c, ('x', 'y'))
            elif c.kind == 'scale':
                fx, fy = part.get('flips', (1, 1))
                self._pair(tracks, c, ('sx', 'sy'), (part['mirror'] * fx, fy))
            elif c.kind in ('euler', 'rotation'):
                self._turn(tracks, c)
            elif c.attribute == 'm_Color.a':
                tracks[c.path, 'alpha'] = self._keys(c.keys, 0)
            elif c.attribute == 'm_IsActive':  # apaga tambien a sus hijos, como la opacidad
                tracks.setdefault((c.path, 'alpha'), [[clean(k.t), int(k.v[0] > 0.5), 'step'] for k in c.keys])
            elif c.attribute == 'm_Enabled' and part.get('guid') is not None:
                shown[c.path] = [(k.t, k.v[0] > 0.5) for k in c.keys]
        for where, keys in shown.items():
            self._hide(tracks, where, keys)
        if lost:
            self.said.append(f'{path.stem}: mueve cosas que no están en el títere ({", ".join(sorted(lost)[:3])})')
        return {'absolute': True, 'loop': src.loop, 'secs': clean(src.stop), 'tracks': tracks}

    @staticmethod
    def _keys(keys, i, k=1.0):
        """Las claves de una componente con las tangentes de Unity; si todas son escalones, en la forma corta."""
        if all(math.isinf(q.out[i]) for q in keys[:-1]):
            return [[clean(q.t), clean(q.v[i] * k), 'step'] for q in keys]
        slope = lambda v: 'step' if math.isinf(v) else clean(v * k)  # noqa: E731
        return [{'t': clean(q.t), 'v': clean(q.v[i] * k), 'in': slope(q.into[i]), 'out': slope(q.out[i])} for q in keys]

    def _pair(self, tracks, c, props, k=(1, 1)):
        for i, prop in enumerate(props):
            still = len({q.v[i] for q in c.keys}) == 1 and not any(q.out[i] for q in c.keys if math.isfinite(q.out[i]))
            tracks[c.path, prop] = [[0, clean(c.keys[0].v[i] * k[i])]] if still else self._keys(c.keys, i, k[i])

    def _turn(self, tracks, c):
        """El giro en el plano. De un cuaternion sale el angulo, y su pendiente por la regla de la cadena."""
        if c.kind == 'euler':
            tracks[c.path, 'rot'] = self._keys(c.keys, 2)
            return
        out, before = [], None
        for k in c.keys:
            z, w = k.v[2], k.v[3]
            n = z * z + w * w or 1
            deg = math.degrees(2 * math.atan2(z, w))
            deg += 360 * round((before - deg) / 360) if before is not None else 0
            speed = lambda s: 'step' if math.isinf(s[2]) or math.isinf(s[3]) else clean(  # noqa: E731
                math.degrees(2 * (s[2] * w - z * s[3]) / n))  # noqa: B023
            out.append({'t': clean(k.t), 'v': clean(deg), 'in': speed(k.into), 'out': speed(k.out)})
            before = deg
        tracks[c.path, 'rot'] = out

    def _hide(self, tracks, where, shown):
        """Un SpriteRenderer apagado no dibuja, pero sus hijos si: la pieza se queda sin dibujo ese rato."""
        part = self.by_path[where]
        frames = tracks.get((where, 'sprite')) or [[0, self.sprite(part['guid'])]]
        at = lambda keys, t: next((k[1] for k in reversed(keys) if k[0] <= t + 1e-4), keys[0][1])  # noqa: E731
        times = sorted({clean(t) for t, _ in shown} | {k[0] for k in frames})
        tracks[where, 'sprite'] = [[t, at(frames, t) if at(shown, t) else None] for t in times]

    # ---- resultado

    def rig(self, clips):
        """El titere para arte.json. Las ramas que nunca dibujan nada (colisiones, puntos de disparo) no se traen."""
        (self.folder / 'sprites').mkdir(parents=True, exist_ok=True)
        short = short_names([p.stem for p in clips])
        made = {short[p.stem]: self.clip(p) for p in clips}
        keep = set()
        for p in (p for p in self.parts if p['drawn']):
            while p:
                keep.add(p['path'])
                p = p['parent']
        if not keep:
            fail('No encontré ningún SpriteRenderer en ese objeto')
        used, order = [p for p in self.parts if p['path'] in keep], {}
        # el mismo orden de dibujo: sortingOrder y, si empatan, el que esta mas cerca de la camara
        ranks = sorted({(p['order'], -p['depth']) for p in used if p['drawn']})
        for p in used:
            leaf = p['path'].rpartition('/')[2] or 'raiz'
            order[p['path']] = leaf if leaf not in order.values() else p['path']
        parts = []
        for p in used:
            fx, fy = p.get('flips', (1, 1))
            if (fx, fy) != (1, 1):
                self.said.append(f'{order[p["path"]]}: usa Flip X o Y; revisa lo que cuelga de ella')
            row = dict(name=order[p['path']], parent=p['parent'] and order[p['parent']['path']],
                       sprite=self.sprite(p.get('guid')) if p.get('enabled') else None,
                       x=clean(p['x']), y=clean(p['y']), rot=clean(p['rot']), sx=clean(p['sx'] * fx),
                       sy=clean(p['sy'] * fy), alpha=0 if p['off'] else clean(p['alpha']),
                       z=ranks.index((p['order'], -p['depth'])) if p['drawn'] else 0)
            plain = {**charte.REST, 'sprite': None, 'parent': None}
            parts.append({k: v for k, v in row.items() if k == 'name' or v != plain[k]})
        for c in made.values():
            c['tracks'] = {f'{order[path]}.{prop}': keys for (path, prop), keys in c['tracks'].items() if path in order}
        return {'parts': parts, 'clips': made} if made else {'parts': parts}


def short_names(names):
    """{nombre: el mismo sin lo que todos tienen delante}: anim_level_jefe_volar -> volar."""
    head = os.path.commonprefix(names).rpartition('_')[0] if len(names) > 1 else ''
    return {n: n[len(head):].lstrip('_') or n for n in names}


def merge(folder, name, rig, sprites):
    """Agrega el titere al arte.json de la carpeta, o crea uno."""
    path = folder / 'arte.json'
    data = json.loads(path.read_text(encoding='utf-8-sig')) if path.exists() else {}
    data.setdefault('sprites', {}).update(sprites)
    data.setdefault('rigs', {})[name] = rig
    charte.Art(data, folder, charte.level_beside(folder) if folder.exists() else None)  # LevelError si algo no cuadra
    path.write_text(charte.to_text(data) + '\n', encoding='utf-8')
    return path


def main(argv=None):
    from unity_extract import UNITY_ASSETS
    ap = argparse.ArgumentParser(description='Titere de Unity -> arte.json')
    ap.add_argument('source', type=Path, help='.prefab o .unity (desde Assets, o su ruta)')
    ap.add_argument('folder', type=Path, help='carpeta del nivel')
    ap.add_argument('--name', help='nombre del titere (por defecto, el del archivo)')
    ap.add_argument('--root', default='', help='objeto que se trae, si no es la raiz: Jefe/Cabeza')
    ap.add_argument('--clips', nargs='*', help='AnimationClip por nombre (por defecto, los de su Animator)')
    a = ap.parse_args(argv)
    try:
        assets = Path(UNITY_ASSETS)
        source = a.source if a.source.exists() else assets / a.source
        scene = Scene(source)
        name = a.name or re.sub(r'\W+', '_', source.stem).lower()
        imp = Importer(assets, scene, scene.find(a.root), a.folder, name)
        clips = [assets / 'AnimationClip' / f'{c}.anim' for c in a.clips] if a.clips else imp.controller_clips()
        rig = imp.rig(clips)
        path = merge(a.folder, name, rig, imp.sprites)
        if imp.boxes:
            imp.said.append(f'{len(imp.boxes)} dibujos no vienen en el export y son cajas amarillas: pon los tuyos en sprites/ '
                            f'con el mismo nombre y tamaño ({", ".join(imp.boxes[:4])}...)')
        for w in imp.said:
            print('aviso:', w, file=sys.stderr)
        print(f'{path}: títere «{name}» con {len(rig["parts"])} piezas, {len(rig.get("clips", {}))} clips y '
              f'{len(imp.sprites)} dibujos')
        return 0
    except (LevelError, OSError) as e:
        print('error:', e, file=sys.stderr)
        return 1


if __name__ == '__main__':
    sys.exit(main())
