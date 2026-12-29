"""Escenas de la primera llegada a las islas 2 y 3 (scene_cutscene_world2.unity y scene_cutscene_world3.unity).

    python tools/pack_isle_cutscenes.py [--assets <export de Unity>/Assets] [--vista carpeta] [--isla 2|3]

Escribe assets/isle_cut_w{2,3}_atlas_N.png y assets/isle_cut_w{2,3}.bin (formato en shared/isle_cutscene.h). `--vista` guarda
ademas el primer cuadro y el ultimo de cada plano, compuestos aqui, para compararlos con lo que dibuja el juego.

Cada plano es un `Screen N` de la escena. Sus Animator se recorren a 24 cuadros por segundo: primero lo que pasa una vez y luego
el bucle en el que se queda hasta que el jugador pulsa. Lo que no se mueve por debajo de lo animado va horneado en el fondo.

Los recortes caen en una rejilla de 8 unidades, en la hoja y en la pantalla: 8 unidades son 3 pixeles de PSP, asi que una hoja de
1365 reducida a 512 queda a un texel por pixel (docs/GUIA_OPTIMIZACION_PSP.md, seccion 5).
"""
import argparse
import json
import math
import re
import struct
import subprocess
from pathlib import Path

import numpy as np
from PIL import Image

import unity_anim
import unity_bundle
from atlas_packer import _place_in_page
from pack_house_scene import Unity
from world_map_scene import Names, Scene, field, guid, ref

ROOT = Path(__file__).resolve().parents[1]
FPS, PAGE, GRID, NONE = 24, 1365, 8, 0xFFFF
W, H = 1280, 720
SCREEN = '539db80aebfc5fe46aca6fd4134d4aad'
LANGS = {'es_la': 5, 'es_eu': 4}  # lugar de cada idioma en LocalizationAsset; el orden es el de MenuState.language


class Assets(Unity):
    """Los dibujos, por nombre. Los de las escenas viven en su SpriteAtlas (el export los deja sin textura); el resto, sueltos.

    El guid -> nombre sale de tools/cache (build_sprite_index.py): leer 346 000 .meta tarda horas.
    """
    BUNDLES = 'world_2_cutscene', 'world_3_cutscene', 'bg_smoke'

    def __init__(self, assets):
        self.assets, self.cache, self.done, self.drawings = assets, None, {}, {}
        cache = ROOT / 'tools/cache'
        self.names = json.loads((cache / 'sprite_guid.json').read_text())
        self.tex = {k: assets / 'Texture2D' / re.split(r'[\\/]', v)[-1]
                    for k, v in json.loads((cache / 'texture_guid.json').read_text()).items()}
        for name in self.BUNDLES:
            path = assets / 'StreamingAssets/AssetBundles' / f'atlas_{name}'
            if path.is_file():
                self.drawings.update(unity_bundle.atlas_drawings(path))

    def sprite(self, name):
        if name not in self.done:
            if name in self.drawings:
                img, x, y, unit = self.drawings[name]()
                assert unit == 1, name
                self.done[name] = img, x, y
            else:
                self.done[name] = super().sprite(name)
        return self.done[name]


def controller(assets, names, key):
    """Las capas de un AnimatorController: por capa, la cadena de (clip, cuadros, se repite) desde el estado inicial."""
    text = (assets / 'AnimatorController' / (names[key] + '.controller')).read_text(encoding='utf8')
    blocks = {int(m[1]): m[2] for m in re.finditer(r'--- !u!\d+ &(-?\d+)[^\n]*\n(.*?)(?=\n--- !u!|\Z)', text, re.S)}
    out = []
    for machine in re.findall(r'm_StateMachine: \{fileID: (-?\d+)', text):
        state, chain = ref(field(blocks[int(machine)], 'm_DefaultState')), []
        while state:
            body = blocks[state]
            clip = unity_anim.Clip(assets / 'AnimationClip' / (names[guid(field(body, 'm_Motion'))] + '.anim'))
            source = (assets / 'AnimationClip' / (names[guid(field(body, 'm_Motion'))] + '.anim')).read_text(encoding='utf8')
            clip.show = [round(float(t) * FPS) for t in re.findall(r'- time: (\S+)\s+functionName: ShowText', source)]
            rows = re.search(r'm_Transitions:\n((?:  - .*\n?)*)', body)
            state = 0
            if rows:  # todas son iguales: tiempo de salida 1 y sin mezcla
                move = blocks[int(re.search(r'fileID: (-?\d+)', rows[1])[1])]
                assert (field(move, 'm_ExitTime'), field(move, 'm_TransitionDuration')) == ('1', '0'), names[key]
                state = ref(field(move, 'm_DstState'))
            chain.append((clip, round(clip.stop * FPS), state == 0))
        out.append(chain)
    return out


class Track:
    """Lo que un Animator le hace a un objeto, cuadro a cuadro."""

    def __init__(self, chains, path):
        self.path = path
        self.chains = [c for c in chains if any(q.path == path for clip, _, _ in c for q in clip.curves)]
        self.lead = max((sum(n for _, n, last in c if not last) for c in self.chains), default=0)
        self.loop = math.lcm(*[c[-1][1] if c[-1][0].loop else 1 for c in self.chains]) if self.chains else 1
        for c in self.chains:  # un clip final que no se repite se queda en su ultimo cuadro
            if not c[-1][0].loop:
                self.lead = max(self.lead, sum(n for _, n, _ in c) - 1)

    def at(self, tick, kind, attribute=None):
        """El valor de la ultima capa que mueve esa propiedad en ese cuadro, o None (Write Defaults: queda el de la escena)."""
        out = None
        for chain in self.chains:
            t = tick
            for clip, n, last in chain:
                if last or t < n:
                    break
                t -= n
            t = t % n if clip.loop else min(t, n - 1)
            curve = clip.find(kind, self.path, attribute)
            if curve and curve.keys:
                out = unity_anim.value(curve, t / FPS + 1e-4)
        return out


def lines(text, first, count):
    """Los textos de `worldN_end_cinematic_000i` por idioma."""
    out = []
    for i in range(count):
        at = text.index(f'    key: {first}_{i + 1:04d}\n')
        rows = re.findall(r"\n      text: (.*(?:\n        +\S.*)*)\n      fonts:", text[at:text.index('    translationsCuphead:', at)])
        row = []
        for place in LANGS.values():
            s = re.sub(r'\n\s+', ' ', rows[place]).strip()
            s = s[1:-1].replace("''", "'") if s[0] == "'" else json.loads(s) if s[0] == '"' else s
            row.append(re.sub(r'\s+', ' ', re.sub(r'<[^>]*>', '', s)).strip().replace('…', '...'))  # la letra no trae ese signo
        out.append(row)
    return out


class Sheets:
    """Recortes alineados a la rejilla. Un sprite que se repite en otro sitio usa el mismo recorte con un desplazamiento."""

    def __init__(self):
        self.pages, self.free, self.cells, self.found, self.wait = [], [], [], {}, []

    def add(self, name, img, x, y, clip=(0, H)):
        """(recorte, dx, dy) para dibujar `img` con la esquina en (x, y) de la pantalla. Fuera de `clip` lo tapa una franja."""
        if name in self.found:
            cell, x0, y0 = self.found[name]
            return cell, x - x0, y - y0
        left, top = max(0, x), max(clip[0], y)
        img = img.crop((left - x, top - y, min(W, x + img.width) - x, min(clip[1], y + img.height) - y))
        gx, gy = left // GRID * GRID, top // GRID * GRID
        w = -(-(left + img.width - gx) // GRID) * GRID
        h = -(-(top + img.height - gy) // GRID) * GRID
        self.wait.append((len(self.cells), name, img, left - gx, top - gy, w, h))
        self.cells.append((0, 0, 0, w, h, gx, gy))
        self.found[name] = len(self.cells) - 1, x, y
        return len(self.cells) - 1, 0, 0

    def close_shot(self, first):
        """Acomoda lo pendiente en hojas nuevas (desde `first`): lo mas alto antes y, a parecido alto, en el orden en que sale,
        para que la animacion pida las hojas de una en una. Cada plano lleva las suyas: su paleta de PSP no se mezcla con la
        de otro, y PC las carga y las suelta por plano."""
        for cell, name, img, dx, dy, w, h in sorted(self.wait, key=lambda c: (c[1][:5] != 'fondo', -(c[6] // 48))):
            for page in range(first, len(self.pages) + 1):
                if page == len(self.pages):
                    self.pages.append(Image.new('RGBA', (PAGE, PAGE)))
                    self.free.append([(GRID, GRID, PAGE // GRID * GRID - GRID, PAGE // GRID * GRID - GRID)])
                spot = _place_in_page(self.free[page], w + GRID, h + GRID)
                if spot:
                    break
            px, py = spot
            sheet = self.pages[page]
            sheet.paste(img, (px + dx, py + dy))
            if name.startswith('fondo'):  # llega al borde: se repite una columna para que el filtro no lo aclare
                sheet.paste(sheet.crop((px, py, px + 1, py + h)), (px - 1, py))
                sheet.paste(sheet.crop((px + w - 1, py, px + w, py + h)), (px + w, py))
            self.cells[cell] = (page, px, py, *self.cells[cell][3:])
        self.wait = []


def screens(scene, assets, names):
    """Por plano, sus capas de atras hacia delante: (nombre, orden, [(sprite | None, x, y, alfa)] por cuadro, vuelta) y cuando sale el texto."""
    owner = {}
    for t, name, _, _, parts in scene.walk():
        owner[t] = name, parts
    for number in range(1, 9):
        root = next((t for t, (name, _) in owner.items() if name == f'Screen {number}'), None)
        if root is None:
            return
        rows, show = [], 0
        for t, (name, parts) in owner.items():
            up = list(scene.ancestors(t))
            if root not in up:
                continue
            body = next((b for _, k, b, _ in parts if k == 212), None)
            if body is None:
                continue
            chain, path = None, []
            for a in up[:up.index(root)]:
                anim = next((b for _, k, b, _ in owner[a][1] if k == 95), None)
                if anim:
                    chain = controller(assets.assets, names, guid(field(anim, 'm_Controller')))
                    break
                path.insert(0, owner[a][0])
            track = Track(chain or [], '/'.join(path) if chain else '?')
            for c in chain or []:
                passed = 0
                for clip, n, _ in c:
                    show = max([show] + [passed + s for s in clip.show])
                    passed += n
            m, sprite = scene.world(t), guid(field(body, 'm_Sprite'))
            on = field(body, 'm_Enabled') == '1'
            active = scene.objects[scene.nodes[t]['go']]['active'] or t == root
            home = scene.nodes[t]['p']
            screen = SCREEN in body  # material mat_parry_top
            frames = []
            for tick in range(track.lead + track.loop):
                get = lambda kind, attribute=None: track.at(tick, kind, attribute)  # noqa: E731
                pick, enabled, live = get('sprite'), get('float', 'm_Enabled'), get('float', 'm_IsActive')
                alpha, move = get('float', 'm_Color.a'), get('position')
                shown = (enabled[0] > 0.5 if enabled else on) and (live[0] > 0.5 if live else active)
                key = pick[0] if pick else sprite
                dx, dy = (move[0] - home[0], move[1] - home[1]) if move else (0, 0)
                a = max(0.0, min(1.0, alpha[0])) if alpha else 1.0
                frames.append((assets.names[key], m[4] + dx, m[5] + dy, a, m[0], screen) if shown and key and a > 0.004 else None)
            order = int(field(body, 'm_SortingOrder'))
            rows.append((name, order, m[6], frames, track.lead))
        # A igual orden, delante lo que esta mas cerca de la camara. La franja de arriba va detras de todo y la de abajo tapa.
        rows.sort(key=lambda r: (r[1], -r[2], ('top' not in r[0].lower()) + ('bottom' in r[0].lower())))
        yield rows, show


def unscreen(img):
    """Un dibujo sobre negro para el shader Sprites/Blend Modes/Screen, pasado a transparencia normal.

    Screen da s + d(1 - s). Con alfa = max(s) y color = s / alfa sale s + d(1 - max(s)): en un humo gris es lo mismo.
    """
    rgba = np.asarray(img.convert('RGBA'), np.float32)
    ink = rgba[..., :3] * rgba[..., 3:] / 255
    alpha = ink.max(axis=2, keepdims=True)
    alpha[alpha < 6] = 0
    out = np.concatenate((np.where(alpha > 0, ink / np.maximum(alpha, 1) * 255, 0), alpha), axis=2)
    return Image.fromarray(np.uint8(np.clip(out + 0.5, 0, 255)), 'RGBA')


def place(assets, frame):
    """(imagen, x, y) en la pantalla de 1280x720."""
    name, px, py, _, scale, screen = frame
    img, ox, oy = assets.sprite(name)
    if screen:
        img = unscreen(img)
        box = img.getbbox() or (0, 0, 1, 1)
        img, ox, oy = img.crop(box), ox + box[0], oy + box[1]
    if scale != 1:
        img = img.resize((round(img.width * scale), round(img.height * scale)), Image.Resampling.LANCZOS)
        ox, oy = ox * scale, oy * scale
    return img, math.floor(W / 2 + px + ox + 0.5), math.floor(H / 2 - py + oy + 0.5)


def pack(world, assets, names, text, view):
    scene = Scene(assets.assets / f'_CUPHEAD/Scenes/Cutscenes/scene_cutscene_world{world}.unity', names)
    sheets, shots, layers, keys = Sheets(), [], [], []
    for number, (rows, show) in enumerate(screens(scene, assets, names), 1):
        page0 = len(sheets.pages)
        # Lo quieto que queda por debajo de lo primero que se mueve va en una sola imagen.
        still = 0
        while still < len(rows) and len(set(rows[still][3])) == 1 and rows[still][3][0] and 'Words' not in rows[still][0]:
            still += 1
        back = Image.new('RGBA', (W, H), (17, 17, 17, 255))
        for row in rows[:still]:
            img, x, y = place(assets, row[3][0])
            back.alpha_composite(img.crop((max(0, -x), max(0, -y), img.width, img.height)), (max(0, x), max(0, y)))
        # Las franjas negras de arriba y abajo se pintan con un color liso: del fondo solo se guarda lo que queda en medio.
        bars = Image.new('RGBA', (W, H))
        for row in rows:
            if 'bar' in row[0].lower():
                img, x, y = place(assets, row[3][0])
                bars.alpha_composite(img.crop((max(0, -x), max(0, -y), img.width, img.height)), (max(0, x), max(0, y)))
        free = bars.getchannel('A').point(lambda v: 255 * (v < 255)).getbbox()
        top, bottom, bar = free[1] // GRID * GRID, -(-free[3] // GRID) * GRID, bars.getpixel((W // 2, 0))
        assert bar[0] == bar[1] == bar[2] < 32 and bar[3] == 255, (world, number, bar)
        first = len(layers)
        cell, dx, dy = sheets.add(f'fondo{number}', back.crop((0, top, W, bottom)), 0, top)
        layers.append((len(keys), 1, 0, 1, 0))
        keys.append((0, cell, 255, 0, 0))
        for at, (name, _, _, frames, lead) in enumerate(rows[still:], still):
            above = ' '.join(r[0].lower() for r in rows[at + 1:])
            clip = top if 'top' in above and 'bar' in above else 0, bottom if 'bottom' in above else H
            if len(set(frames)) == 1:
                frames, lead = frames[:1], 0
            start, last = len(keys), None
            for tick, frame in enumerate(frames):
                key = (NONE, 0, 0, 0)
                if frame:
                    img, x, y = place(assets, frame)
                    if x < W and y < clip[1] and x + img.width > 0 and y + img.height > clip[0]:
                        cell, dx, dy = sheets.add(f'{frame[0]}@{frame[4]}', img, x, y, clip)
                        key = (cell, round(frame[3] * 255), dx, dy)
                if key != last or tick == lead:
                    keys.append((tick, *key))
                    last = key
            layers.append((start, len(keys) - start, lead, len(frames), 1 if 'Words' in name else 0))
        shots.append((first, len(layers) - first, show, bar[0]))
        if number == 1:  # la flecha; su sitio sale del RectTransform de la escena (ver isle_cutscene.cpp)
            with Image.open(assets.assets / 'Texture2D/white_arrow.png') as arrow:  # no esta en ningun atlas
                arrow = arrow.convert('RGBA').resize((40, 33), Image.Resampling.LANCZOS)
            arrow_cell = sheets.add('white_arrow', arrow, 0, 0)[0]
        sheets.close_shot(page0)
        if view:
            for tag, tick in (('a', 0), ('b', 40)):
                img = back.copy()
                for name, _, _, frames, lead in rows[still:]:
                    n = len(frames)
                    frame = frames[tick if tick < n else lead + (tick - lead) % (n - lead)]
                    if frame:
                        part, x, y = place(assets, frame)
                        part.putalpha(part.getchannel('A').point(lambda v, k=frame[3]: round(v * k)))
                        full = Image.new('RGBA', (W, H))
                        full.paste(part, (x, y))
                        img.alpha_composite(full)
                img.convert('RGB').save(view / f'w{world}_{number}{tag}.jpg', quality=88)
    said = lines(text, f'world{world - 1}_end_cinematic', len(shots))
    data = struct.pack('<4s6H', b'ICT1', len(sheets.pages), len(sheets.cells), len(shots), len(layers), len(keys), arrow_cell)
    data += b''.join(struct.pack('<8H', *c, 0) for c in sheets.cells)
    data += b''.join(struct.pack('<4H', *s) for s in shots)
    data += b''.join(struct.pack('<6H', *l, 0) for l in layers)
    data += b''.join(struct.pack('<2H2h2H', at, cell, dx, dy, a, 0) for at, cell, a, dx, dy in keys)
    data += b''.join(row[k].encode() + b'\0' for k in range(len(LANGS)) for row in said)
    (ROOT / f'assets/isle_cut_w{world}.bin').write_bytes(data)
    for old in (ROOT / 'assets').glob(f'isle_cut_w{world}_atlas_*.png'):
        if int(old.stem.rsplit('_', 1)[1]) >= len(sheets.pages):
            old.unlink()
    for i, page in enumerate(sheets.pages):
        page.save(ROOT / f'assets/isle_cut_w{world}_atlas_{i}.png')
    print(f'isla {world}: {len(shots)} planos, {len(sheets.pages)} hojas, {len(sheets.cells)} recortes, {len(keys)} claves, '
          f'{len(data)} bytes de tabla; texto en {[s[2] for s in shots]}')


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--assets', type=Path)
    ap.add_argument('--vista', type=Path)
    ap.add_argument('--isla', type=int, choices=(2, 3))
    args = ap.parse_args()
    if not args.assets:
        root = subprocess.run(['git', 'config', '--get', 'cuphead.unityRoot'], cwd=ROOT, capture_output=True, text=True).stdout
        args.assets = Path(root.strip()) / 'Assets'
    if args.vista:
        args.vista.mkdir(parents=True, exist_ok=True)
    Names.FOLDERS = (('Scripts/Assembly-CSharp', ''), ('AnimatorController', r'(anim|cutscene|speech)'),
                     ('AnimationClip', r'(anim_cutscene|anim_Defeat)'))
    names = Names(args.assets, ROOT / 'tools/cache/isle_cutscene_names.json')
    text = (args.assets / 'Resources/LocalizationAsset.asset').read_text(encoding='utf8')
    assets = Assets(args.assets)
    for world in (args.isla,) if args.isla else (2, 3):
        pack(world, assets, names, text, args.vista)


if __name__ == '__main__':
    main()
