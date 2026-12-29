"""Mausoleos II y III (scene_level_mausoleum.unity con Background_WORLD2 y 3) para PC, y adornos que comparten los tres.

    python tools/pack_mausoleum2.py [--assets <export de Unity>/Assets]

Escribe assets/mausoleum2_atlas_N.png y assets/mausoleum3_atlas_N.png (decorado, urna, fantasma circular, el grande en el III
y retrato de la derrota), con shared/mausoleum2_atlas.h y shared/mausoleum3_atlas.h. Para todos valen assets/mausoleum_extra.png
(sombrero del ondulado y destello del caliz), assets/mausoleum_rays.png (la luz de la ventana) y lo que dice el caliz la segunda
y la tercera vez, que van en el primer .h. El resto de dibujos son los de pack_isle1_extras.py (mausoleum_atlas).
"""
import argparse
import json
import re
import subprocess
from pathlib import Path

from PIL import Image

import unity_bundle
from pack_dice_gate2 import lines

ROOT = Path(__file__).resolve().parents[1]
PAGE, PAD = 2048, 2
RAYS, RAY_SCALE = 120, 5  # luz difusa: reducida asi, el peor pixel cambia 11 de 255 y la media, 0,4
# (id, sprite, cuadros): cuadros 0 es un dibujo suelto; los demas acaban en 0001..


def art(isle):
    urn = f'mausoleum_mg_w{isle}_urn'
    own = [('TORCH_BACK', 'mausoleum_mg_w3_torch_sconces_back', 0), ('TORCH_FRONT', 'mausoleum_mg_w3_torch_sconces_front', 0),
           ('BIG', 'mausoleum_ghost_a_', 25)]
    return [('BG', f'mausoleum_bg_w{isle}', 0), ('FG', f'mausoleum_fg_w{isle}', 0),
            ('URN', urn, 0), ('URN_BACK', urn + '_back', 0), ('URN_LID', urn + '_lid', 0),
            ('URN_NO_GLOW', urn + '_no_glow', 0), ('URN_BACK_NO_GLOW', urn + '_back_no_glow', 0),
            ('URN_LID_NO_GLOW', urn + '_lid_no_glow', 0),
            ('URN_SHAKE', urn + '_shake', 22), ('URN_SMALL', urn + '_vibrateSMALL', 12), ('URN_BIG', urn + '_vibrateBIG', 23),
            ('CIRCLE', 'mausoleum_ghost_b_', 24),
            ('MUGSHOT', f'death_card_mugshot_mausoleum_ghosts{isle}', 0)] + (own if isle == 3 else [])


EXTRA = [('HAT_A', 'mausoleum_ghost_e_hat_one_', 8), ('HAT_B', 'mausoleum_ghost_e_hat_two_', 16),
         ('SPARKLE', 'lv2-1_magician_sparkle_fx_', 17)]


def scene_name(assets, drawings, name):
    """Hay dos dibujos con el nombre de la urna, con distinto pivote: el de la escena es el del .asset sin sufijo."""
    if name in drawings:
        return name
    text = (assets / 'Sprite' / f'{name}.asset').read_text(encoding='utf8')
    return f"{name}@{re.search(r'm_RenderDataKey:\s+(\w+)', text)[1]}"


def trimmed(drawing):
    img, x, y, _unit = drawing()
    box = img.getbbox()
    return img.crop(box), round(x) + box[0], round(y) + box[1]


def pack(items):
    """Estantes por altura: [(pagina, x, y, w, h, ox, oy)] en el orden de entrada, y las paginas."""
    pages, place = [], [None] * len(items)
    x = y = shelf = PAGE
    for i in sorted(range(len(items)), key=lambda i: -items[i][0].height):
        img, ox, oy = items[i]
        if x + img.width + PAD > PAGE:
            x, y, shelf = PAD, y + shelf + PAD, img.height
        if y + img.height + PAD > PAGE:
            pages.append(Image.new('RGBA', (PAGE, PAGE)))
            x, y, shelf = PAD, PAD, img.height
        pages[-1].paste(img, (x, y))
        place[i] = (len(pages) - 1, x, y, img.width, img.height, ox, oy)
        x += img.width + PAD
    return place, [p.crop((0, 0, PAGE, p.getbbox()[3] + PAD)) for p in pages]


def rays(drawings):
    """Los 120 cuadros sobre una misma rejilla, para que al reducirlos la luz no tiemble."""
    cuts = [trimmed(drawings[f'mausoleum_window_light_rays_{i + 1:04d}']) for i in range(RAYS)]
    left, top = min(c[1] for c in cuts), min(c[2] for c in cuts)
    w = -(-max(c[1] + c[0].width - left for c in cuts) // RAY_SCALE)
    h = -(-max(c[2] + c[0].height - top for c in cuts) // RAY_SCALE)
    columns = PAGE // (w + PAD)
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

    def atlas(art):
        items, starts, names = [], [], []
        for key, name, count in art:
            starts.append((key, len(items), count))
            for sprite in [f'{name}{i + 1:04d}' for i in range(count)] or [scene_name(args.assets, drawings, name)]:
                items.append(trimmed(drawings[sprite]))
                names.append(sprite.split('@')[0])
        place, pages = pack(items)
        return starts, place, names, pages

    def table(prefix, enum, starts, place, names):
        rows = ['', f'enum {enum}', '{']
        rows += [f'    {prefix}_{key} = {at},' + (f' // {count} cuadros' if count else '') for key, at, count in starts]
        rows += ['};', '', f'static const SpriteFrame {prefix}_FRAMES[{len(place)}] = {{']
        rows += [f'    {{{p}, {x}, {y}, {fw}, {fh}, {ox}, {oy}}}, // {n}' for (p, x, y, fw, fh, ox, oy), n in zip(place, names)]
        return rows + ['};']

    def isle_sheets(isle):
        starts, place, names, pages = atlas(art(isle))
        for i, page in enumerate(pages):
            page.save(ROOT / f'assets/mausoleum{isle}_atlas_{i}.png', optimize=True)
        print('isla', isle, [p.size for p in pages])
        return [f'const int MAUS{isle}_PAGES = {len(pages)}; // assets/mausoleum{isle}_atlas_N.png'] + table(
            f'MAUS{isle}', f'Maus{isle}SpriteId', starts, place, names)

    extra, (extra_page,) = (r := atlas(EXTRA))[:3], r[3]
    extra_page.save(ROOT / 'assets/mausoleum_extra.png', optimize=True)
    sheet, columns, w, h, left, top = rays(drawings)
    sheet.save(ROOT / 'assets/mausoleum_rays.png', optimize=True)

    out = ['#pragma once', '#include "atlas_types.h"',
           '// Generado por tools/pack_mausoleum2.py desde atlas_mausoleumlevel y LocalizationAsset.asset. No editar a mano.', '']
    out += isle_sheets(2) + ['', '// assets/mausoleum_extra.png'] + table('MAUSX', 'MausExtraId', *extra)
    out += ['', f'// assets/mausoleum_rays.png: {RAYS} cuadros a 1/{RAY_SCALE}, {columns} por fila. `X`, `Y`: su esquina desde el pivote.',
            f'const int MAUS_RAYS = {RAYS}, MAUS_RAY_COLUMNS = {columns}, MAUS_RAY_W = {w}, MAUS_RAY_H = {h}, MAUS_RAY_STEP_X = {w + PAD},',
            f'          MAUS_RAY_STEP_Y = {h + PAD}, MAUS_RAY_X = {left}, MAUS_RAY_Y = {top}, MAUS_RAY_SCALE = {RAY_SCALE};']
    text = (args.assets / 'Resources/LocalizationAsset.asset').read_text(encoding='utf8')
    for name, prefix in (('CHALICE_R2', 'Chalice_WAny_S2_SecondTime'), ('CHALICE_R3', 'Chalice_W3_S1_Standard')):
        rows = lines(text, prefix)
        assert len(rows) == 4, (prefix, len(rows))  # CHALICE_TALKS (core/src/levels/mausoleum/consts.rs)
        out += ['', f'static const char *const {name}[{len(rows)}] = {{']
        out += ['    ' + json.dumps(row, ensure_ascii=False) + ',' for row in rows] + ['};']
    (ROOT / 'shared/mausoleum2_atlas.h').write_text('\n'.join(out) + '\n', encoding='utf8', newline='\n')
    out = ['#pragma once', '#include "atlas_types.h"', '// Generado por tools/pack_mausoleum2.py. No editar a mano.', ''] + isle_sheets(3)
    (ROOT / 'shared/mausoleum3_atlas.h').write_text('\n'.join(out) + '\n', encoding='utf8', newline='\n')
    print('comunes', extra_page.size, 'luz', sheet.size)


if __name__ == '__main__':
    main()
