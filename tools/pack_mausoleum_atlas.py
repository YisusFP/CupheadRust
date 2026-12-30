"""Arte de los tres mausoleos (scene_level_mausoleum.unity) para PC, en hojas por momento.

    python tools/pack_mausoleum_atlas.py [--assets <export de Unity>/Assets]

Escribe assets/mausoleum_atlas_N.qoi y shared/mausoleum_atlas.h. Las hojas van en grupos seguidos (MausGroup), para tener en
memoria solo lo que se ve (shared/mausoleum_assets.cpp): lo comun de la pelea, lo de cada isla y la escena del caliz.
Tambien assets/mausoleum_rays.png (la luz de la ventana) y lo que dice el caliz la segunda y la tercera vez, que va en el .h.
PNG2QOI cambia el conversor (por defecto, tools/png2qoi.exe). La PSP hace las suyas desde estas: platforms/psp/pack_mausoleum.py.
"""
import argparse
import json
import os
import re
import shutil
import subprocess
import tempfile
from pathlib import Path

from PIL import Image

import unity_bundle
from pack_dice_gate2 import lines

ROOT = Path(__file__).resolve().parents[1]
WIDE, PAD = 2048, 2
RAYS, RAY_SCALE = 120, 5  # luz difusa: reducida asi, el peor pixel cambia 11 de 255 y la media, 0,4
# (id, sprite, cuadros): cuadros 0 es un dibujo suelto; los demas acaban en 0001..
FIGHT = [('HELP', 'chalice_help_', 6), ('GHOST_C', 'mausoleum_ghost_c_', 20), ('GHOST_D', 'mausoleum_ghost_d_', 24),
         ('GHOST_E', 'mausoleum_ghost_e_', 22), ('HAT_A', 'mausoleum_ghost_e_hat_one_', 8), ('HAT_B', 'mausoleum_ghost_e_hat_two_', 16)]
FINALE = [('URN_SPARKLES', 'chalice_urn_sparkles_', 17), ('SPARK', 'chalice_spark_', 14), ('APPEAR', 'chalice_appear_', 10),
          ('IDLE', 'legendary_ghost_idle_', 24), ('TALK', 'legendary_ghost_talk_', 40), ('MAGIC', 'legendary_ghost_magic_', None),
          ('SPARKLE', 'lv2-1_magician_sparkle_fx_', 17)]


def isle_art(isle):
    """Las mismas piezas en el mismo orden en las tres islas: MausIslePiece vale para todas."""
    urn = f'mausoleum_mg_w{isle}_urn'
    later = [('CIRCLE', 'mausoleum_ghost_b_', 24), ('MUGSHOT', f'death_card_mugshot_mausoleum_ghosts{isle}', 0)]
    own = [('TORCH_BACK', 'mausoleum_mg_w3_torch_sconces_back', 0), ('TORCH_FRONT', 'mausoleum_mg_w3_torch_sconces_front', 0),
           ('BIG', 'mausoleum_ghost_a_', 25)]
    return [('BG', f'mausoleum_bg_w{isle}', 0), ('FG', f'mausoleum_fg_w{isle}', 0),
            ('URN', urn, 0), ('URN_BACK', urn + '_back', 0), ('URN_LID', urn + '_lid', 0),
            ('URN_NO_GLOW', urn + '_no_glow', 0), ('URN_BACK_NO_GLOW', urn + '_back_no_glow', 0),
            ('URN_LID_NO_GLOW', urn + '_lid_no_glow', 0),
            ('URN_SHAKE', urn + '_shake', 22), ('URN_SMALL', urn + '_vibrateSMALL', 12), ('URN_BIG', urn + '_vibrateBIG', 23)
            ] + (later if isle > 1 else []) + (own if isle == 3 else [])


# (nombre, dibujos, alto maximo de la hoja). La escena final se sube a la vez que se juega: hojas de la mitad.
GROUPS = [('FIGHT', FIGHT, 2048)] + [(f'ISLE{i}', isle_art(i), 2048) for i in (1, 2, 3)] + [('FINALE', FINALE, 1024)]


def scene_name(assets, drawings, name):
    """Hay dos dibujos con el nombre de la urna, con distinto pivote: aqui, el del .asset sin sufijo."""
    if name in drawings:
        return name
    text = (assets / 'Sprite' / f'{name}.asset').read_text(encoding='utf8')
    return f"{name}@{re.search(r'm_RenderDataKey:\s+(\w+)', text)[1]}"


def trimmed(drawing):
    img, x, y, _unit = drawing()
    box = img.getbbox()
    return img.crop(box), round(x) + box[0], round(y + .1) + box[1]  # con un alto impar el pivote cae en medio pixel: hacia abajo


def pack(items, tall):
    """Estantes por altura: [(pagina, x, y, w, h, ox, oy)] en el orden de entrada, y las paginas."""
    pages, shelves, place = [], [], [None] * len(items)  # estante: pagina, x libre, y, alto
    floor = tall
    for i in sorted(range(len(items)), key=lambda i: -items[i][0].height):
        img, ox, oy = items[i]
        shelf = next((s for s in shelves if s[1] + img.width + PAD <= WIDE and img.height <= s[3]), None)
        if not shelf:
            if floor + img.height + PAD > tall:
                pages.append(Image.new('RGBA', (WIDE, tall)))
                floor = PAD
            shelf = [len(pages) - 1, PAD, floor, img.height]
            shelves.append(shelf)
            floor += img.height + PAD
        page, x, y, _ = shelf
        pages[page].paste(img, (x, y))
        place[i] = (page, x, y, img.width, img.height, ox, oy)
        shelf[1] += img.width + PAD
    boxes = [p.getbbox() for p in pages]
    return place, [p.crop((0, 0, b[2] + PAD, b[3] + PAD)) for p, b in zip(pages, boxes)]


def rays(drawings):
    """Los 120 cuadros sobre una misma rejilla, para que al reducirlos la luz no tiemble."""
    cuts = [trimmed(drawings[f'mausoleum_window_light_rays_{i + 1:04d}']) for i in range(RAYS)]
    left, top = min(c[1] for c in cuts), min(c[2] for c in cuts)
    w = -(-max(c[1] + c[0].width - left for c in cuts) // RAY_SCALE)
    h = -(-max(c[2] + c[0].height - top for c in cuts) // RAY_SCALE)
    columns = WIDE // (w + PAD)
    sheet = Image.new('RGBA', (columns * (w + PAD), -(-RAYS // columns) * (h + PAD)))
    for i, (img, ox, oy) in enumerate(cuts):
        full = Image.new('RGBA', (w * RAY_SCALE, h * RAY_SCALE))
        full.paste(img, (ox - left, oy - top))
        small = full.convert('RGBa').resize((w, h), Image.Resampling.BOX).convert('RGBA')
        sheet.paste(small, (i % columns * (w + PAD), i // columns * (h + PAD)))
    return sheet, columns, w, h, left, top


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--assets', type=Path)
    args = ap.parse_args()
    if not args.assets:
        root = subprocess.run(['git', 'config', '--get', 'cuphead.unityRoot'], cwd=ROOT, capture_output=True, text=True).stdout
        args.assets = Path(root.strip()) / 'Assets'
    drawings = {}
    for name in ('mausoleumlevel', 'mugshots', 'magician_sparkles'):
        drawings.update(unity_bundle.atlas_drawings(args.assets / f'StreamingAssets/AssetBundles/atlas_{name}'))

    def frames(name, count):
        if count is None:  # la magia: faltan la 0001, la 0011 y la 0015
            return sorted(n for n in drawings if re.fullmatch(name + r'\d+', n))
        return [f'{name}{i + 1:04d}' for i in range(count)] or [scene_name(args.assets, drawings, name)]

    sheets, rows, ids, pieces, first, firsts, counts = [], [], [], {}, {}, [], []
    for group, art, tall in GROUPS:
        items, names = [], []
        first[group] = len(rows)
        for key, name, count in art:
            found = frames(name, count)
            note = f' // {len(found)} cuadros' if count != 0 else ''
            if group.startswith('ISLE'):
                assert pieces.setdefault(key, (len(items), note)) == (len(items), note), (group, key)
            else:
                ids.append((key, len(rows) + len(items), note))
            items += [trimmed(drawings[n]) for n in found]
            names += [n.split('@')[0] for n in found]
        place, pages = pack(items, tall)
        rows += [((p[0] + len(sheets), *p[1:]), n) for p, n in zip(place, names)]
        firsts.append(len(sheets))
        counts.append(len(pages))
        sheets += pages
        print(f'{group:7s} {len(items):3d} dibujos', [p.size for p in pages])

    with tempfile.TemporaryDirectory() as tmp:
        pngs = [str(Path(tmp) / f'mausoleum_atlas_{i}.png') for i in range(len(sheets))]
        for page, png in zip(sheets, pngs):
            page.save(png, compress_level=1)
        subprocess.run([os.environ.get('PNG2QOI', str(ROOT / 'tools/png2qoi.exe')), *pngs], check=True, stdout=subprocess.DEVNULL)
        for png in pngs:
            qoi = Path(png).with_suffix('.qoi')
            shutil.copyfile(qoi, ROOT / 'assets' / qoi.name)
    sheet, columns, w, h, left, top = rays(drawings)
    sheet.save(ROOT / 'assets/mausoleum_rays.png', optimize=True)
    print('luz', sheet.size)

    numbers = lambda values: '{' + ', '.join(map(str, values)) + '}'  # noqa: E731
    out = ['#pragma once', '#include "atlas_types.h"',
           '// GENERADO por tools/pack_mausoleum_atlas.py desde atlas_mausoleumlevel y LocalizationAsset.asset. No editar a mano.', '',
           '// Hojas de PC: assets/mausoleum_atlas_N.qoi, por grupos seguidos. Las de la PSP, en platforms/psp/mausoleum_native_sheets.h.',
           f'const int MAUS_PAGES = {len(sheets)}, MAUS_GROUPS = {len(GROUPS)};',
           'enum MausGroup { ' + ', '.join(f'MAUS_GROUP_{g}' for g, _, _ in GROUPS) + ' };',
           f'static const int MAUS_GROUP_FIRST[MAUS_GROUPS] = {numbers(firsts)};',
           f'static const int MAUS_GROUP_COUNT[MAUS_GROUPS] = {numbers(counts)};', '',
           'enum MausSpriteId', '{'] + [f'    MAUS_{key} = {at},{note}' for key, at, note in ids] + ['};', '',
           '// Lo de cada isla (1 a 3): MAUS_ISLE[isla - 1] + pieza. El fantasma circular y el retrato, desde la 2; antorchas y grande, en la 3.',
           f'static const int MAUS_ISLE[3] = {numbers(first[f"ISLE{i}"] for i in (1, 2, 3))};',
           'enum MausIslePiece', '{'] + [f'    MAUS_{key} = {at},{note}' for key, (at, note) in pieces.items()] + ['};', '',
           f'const int MAUS_FRAME_COUNT = {len(rows)};', 'static const SpriteFrame MAUS_FRAMES[MAUS_FRAME_COUNT] = {']
    out += [f'    {numbers(place)}, // {name}' for place, name in rows] + ['};']
    out += ['', f'// assets/mausoleum_rays.png: {RAYS} cuadros a 1/{RAY_SCALE}, {columns} por fila. `X`, `Y`: su esquina desde el pivote.',
            f'const int MAUS_RAYS = {RAYS}, MAUS_RAY_COLUMNS = {columns}, MAUS_RAY_W = {w}, MAUS_RAY_H = {h}, MAUS_RAY_STEP_X = {w + PAD},',
            f'          MAUS_RAY_STEP_Y = {h + PAD}, MAUS_RAY_X = {left}, MAUS_RAY_Y = {top}, MAUS_RAY_SCALE = {RAY_SCALE};']
    text = (args.assets / 'Resources/LocalizationAsset.asset').read_text(encoding='utf8')
    for name, prefix in (('CHALICE_R2', 'Chalice_WAny_S2_SecondTime'), ('CHALICE_R3', 'Chalice_W3_S1_Standard')):
        said = lines(text, prefix)
        assert len(said) == 4, (prefix, len(said))  # CHALICE_TALKS (core/src/levels/mausoleum/consts.rs)
        out += ['', f'static const char *const {name}[{len(said)}] = {{']
        out += ['    ' + json.dumps(row, ensure_ascii=False) + ',' for row in said] + ['};']
    (ROOT / 'shared/mausoleum_atlas.h').write_text('\n'.join(out) + '\n', encoding='utf8', newline='\n')


if __name__ == '__main__':
    main()
