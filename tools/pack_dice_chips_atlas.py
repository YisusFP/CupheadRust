"""Atlas de Chips Bettigan, minijefe del Rey Dado, para PC: assets/dice_chips_{,bg_}atlas_N.qoi y shared/dice_chips_atlas.h.

    CUPHEAD_UNITY=<export>/Assets  [PNG2QOI=<png2qoi>]  python tools/pack_dice_chips_atlas.py

Los clips salen de los .anim (tiempos y cuadros en blanco tal cual) y los dibujos, de los SpriteAtlas del juego: el export los
deja sin textura. Todo va a su resolucion original. El humo usa el shader Screen: se guarda ya multiplicado por su alfa y sin
las filas que quedan en negro, que en Screen no pintan nada.
"""
import json
import os
import shutil
import tempfile
from math import floor
from pathlib import Path

import numpy as np
from PIL import Image

import pack_isle2
from atlas_packer import pack_items_multipage
from pack_isle2 import BLANK, UNITY, Atlas
from unity_bundle import atlas_drawings

ROOT = Path(__file__).resolve().parents[1]
BUNDLES = 'dicechipslevel', 'bg_smoke', 'dicecigarlevelsmoke', 'mugshots'
PREFIXES = r'(chipstack_intro|kingdice_chips|kd_chipstack|kd_cigar_bg_top)'
SMOKE = 'kd_chipstack_bg_cig_smoke', 'kd_cigar_bg_top_smoke'
PAD, PAGE = 2, 2048


class ChipsAtlas(Atlas):
    drawings = {}

    def __init__(self):
        super().__init__('dice_chips', PREFIXES)
        self.blanks = True
        cache = ROOT / 'tools/cache/sprite_guid.json'
        if cache.is_file():
            self.names.update(json.loads(cache.read_text()))
        if not self.drawings:
            for name in BUNDLES:
                self.drawings.update(atlas_drawings(UNITY / 'StreamingAssets/AssetBundles' / f'atlas_{name}'))

    def sprite(self, name):
        if name == BLANK:
            return super().sprite(name)
        if name not in self.images:
            img, x, y, _ = self.drawings[name]()
            if name.startswith(SMOKE):
                px = np.asarray(img).astype(np.float32)
                rgb = np.rint(px[..., :3] * px[..., 3:] / 255).astype(np.uint8)
                img = Image.fromarray(np.dstack([rgb, np.full(rgb.shape[:2], 255, np.uint8)]), 'RGBA')
                box = Image.fromarray(rgb.max(2)).getbbox()
            else:
                box = img.getbbox()
            img = img.crop(box)
            # el recorte del bundle trae centesimas de ruido: el sitio real cae en pixeles enteros o medios
            x, y = (round(v * 2 + .01) / 2 for v in (x, y))
            self.images[name] = dict(name=name, img=img, w=img.width, h=img.height,
                                     ox=floor(x + .5) + box[0], oy=floor(y + .5) + box[1])
        return self.images[name]

    def play(self, key, name, path=0):
        self.clip(key, 'anim_level_dice_palace_' + name, path)

    def pack_groups(self):
        """Paginas por grupo. Las de `Strips` son columnas a la medida: a 2048 de ancho el humo desperdiciaria la mitad."""
        ends = [first for _, first in self.groups[1:]] + [len(self.anims)]
        pages, counts, done = [], [], {}
        for (group, first), end in zip(self.groups, ends):
            mine = {}
            for _, start, count, *_ in self.anims[first:end]:
                for a in self.items[start:start + count]:
                    if a['name'] not in done:
                        mine[a['name']] = a
            made = (strips if group == 'Strips' else pack_items_multipage)(list(mine.values()), PAGE) if mine else []
            for a in mine.values():
                a['page'] += len(pages)
            done.update(mine)
            pages += made
            counts.append(len(made))
            print('grupo', group, len(mine), 'sprites', len(made), 'paginas')
        for a in self.items:
            a.update({k: done[a['name']][k] for k in ('page', 'ax', 'ay')})
        return pages, counts


def strips(items, tall):
    """Un dibujo por fila, de mayor a menor, en paginas de su ancho."""
    rows = []
    for a in sorted(items, key=lambda a: -a['h']):
        page = next((p for p in rows if p[0] + a['h'] + PAD <= tall), None)
        if page is None:
            page = [PAD, []]
            rows.append(page)
        page[1].append((a, page[0]))
        page[0] += a['h'] + PAD
    pages = []
    for n, (height, placed) in enumerate(rows):
        sheet = Image.new('RGBA', (max(a['w'] for a, _ in placed) + 2 * PAD, height))
        for a, y in placed:
            sheet.paste(a['img'], (PAD, y))
            a.update(page=n, ax=PAD, ay=y)
        pages.append(sheet)
    return pages


def actors():
    a = ChipsAtlas()
    a.group('Fight')
    a.play('Idle', 'chips_idle', 'Chip_1/MainLayer')
    a.play('Bounce', 'chips_idle_2', 'Chip_1/MainLayer')
    for clip, name in [('Open', 'chips_spread_open'), ('Close', 'chips_spread_close')]:
        for i in range(1, 9):  # en orden: el C++ suma el numero de la ficha
            a.play(f'{clip}{i}', name, f'Chip_{i}')
    a.play('CloseBody', 'chips_spread_close', 'Chip_1/MainLayer')
    a.play('Fall', 'chips_death_start', 'Chip_1')
    a.play('Crash', 'chips_death_continue', 'Chip_1')
    a.play('Laid', 'chips_death', 'Chip_1')
    a.play('HatStart', 'chips_hat_float_start', '')
    a.play('HatFloat', 'chips_hat_float', '')
    a.play('HatLand', 'chips_hat_float_end', '')
    a.add('Portrait', ['death_card_mugshot_chipstack'])
    a.group('Entrance')
    a.play('Intro', 'chips_intro', '')
    a.emit()


def scenery():
    a = ChipsAtlas()
    a.group('Scenery')
    for key, name in [('Far', 'poker_bg_far'), ('Main', 'poker_bg_main'), ('Arm', 'poker_fg_arm'), ('Pile', 'poker_fg_chips'),
                      ('Hands', 'poker_fg_hands')]:
        a.add(key, [name])
    a.play('Cigar', 'chips_cigar_smoke', '')
    a.play('Cigar2', 'chips_cigar_smoke', 'CigSmoke2')
    a.group('Strips')
    a.play('Smoke', 'cigar_smoke', '')
    a.play('Smoke2', 'cigar_smoke', 'SmokeTop2')
    a.emit(bg=True)


def publish(tmp):
    """Las hojas, a assets/; las dos cabeceras, juntas en shared/dice_chips_atlas.h."""
    head = [(tmp / 'shared' / f'dice_chips{s}_atlas.h').read_text(encoding='utf8') for s in ('', '_bg')]
    second = head[1].split('// tools/pack_dice_chips_atlas.py\n')[1]
    (ROOT / 'shared/dice_chips_atlas.h').write_text(head[0].rstrip('\n') + '\n\n' + second, encoding='utf8', newline='\n')
    total = 0
    for stem in ('dice_chips_atlas', 'dice_chips_bg_atlas'):
        count = len(list((tmp / 'assets').glob(stem + '_*.qoi')))
        for n in range(count):
            total += shutil.copyfile(tmp / 'assets' / f'{stem}_{n}.qoi', ROOT / 'assets' / f'{stem}_{n}.qoi').stat().st_size
        extra = ROOT / 'assets' / f'{stem}_{count}.qoi'
        if extra.exists():
            print('OJO: borra', extra.name, 'y las que sigan: son de una version anterior')
    print(f'{total / 1e6:.1f} MB en assets/')


if __name__ == '__main__':
    os.environ.setdefault('PNG2QOI', str(ROOT / 'tools/png2qoi.exe'))
    with tempfile.TemporaryDirectory() as folder:
        pack_isle2.ROOT = Path(folder)
        for name in ('assets', 'shared'):
            (Path(folder) / name).mkdir()
        actors()
        scenery()
        publish(Path(folder))
