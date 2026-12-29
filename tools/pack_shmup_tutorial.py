"""Arte del tutorial de avion (scene_level_shmup_tutorial): el plano que se desenrolla, sus dibujos y el humo, el parry y
las mini-bombas del avion.

    python tools/pack_shmup_tutorial.py [--assets <Assets de Unity>]

- assets/shmup_tut_paper.jpgs: los cuadros distintos del plano (OpenShmupTutorial 1-37 y LoopShmupTutorial 38-46), que en
  PC se ven de uno en uno (platforms/pc/jpeg_loop.cpp).
- assets/shmup_tut_atlas_0.png: esferas, letrero, avisos de boton, piezas del avion (de las hojas de Wally) y el dibujo de lineas.
- assets/shmup_tut_atlas_1..2.png: el plano ya abierto con las lineas pintadas encima. Son las hojas de la PSP, que no
  desenrolla el plano, y la reserva de PC si falta el .jpgs.
- shared/shmup_tut_atlas.h

Necesita Pillow, numpy y assets/wally_atlas_*.png (tools/pack_wally_atlas.py).
"""
import argparse
import io
import re
import struct
import subprocess
from pathlib import Path

import numpy as np
from PIL import Image

import unity_bundle

ROOT = Path(__file__).resolve().parents[1]
OPEN, FRAMES = 37, 46
BANDS = 30          # el hueco del papel, en franjas de 24 px
PAGE, PAD = 2048, 2
# Clips de shared/wally_atlas.h, en el orden que piden plane_art::Clips y StutClip (los PuffA-C, MagnetTrailA-F y
# SmallDeathA-B van seguidos). En el tutorial nada golpea al avion ni recibe sus disparos: faltan esas chispas.
CLIPS = ['PuffA', 'PuffB', 'PuffC', 'ShrinkFx', 'GrowFx', 'ParrySpark', 'Bomb', 'Magnet', 'MagnetZap', 'MagnetPop',
         *(f'MagnetTrail{c}' for c in 'ABCDEF'), 'SmallDeathA', 'SmallDeathB']


def wally_clips():
    """{clip: (fps, bucle, [(imagen, ox, oy)])} de las hojas de Wally."""
    text = (ROOT / 'shared/wally_atlas.h').read_text(encoding='utf8')
    ids = [x.split('=')[0].strip() for x in re.search(r'enum[^{]*\{(.*?)\};', text, re.S)[1].split(',') if x.strip()]
    table = lambda kind: re.findall(r'\{([^{}]*)\}', re.search(rf'{kind} [^{{;]*=\s*\{{(.*?)\n\}};', text, re.S)[1])  # noqa: E731
    clips = [row.split(',') for row in table('SpriteAnimDef')]
    frames = [[int(v) for v in row.split(',')] for row in table('SpriteFrame')]
    pages, out = {}, {}
    for name in CLIPS:
        start, count, fps, loop = (v.strip() for v in clips[ids.index(name)])
        cells = []
        for page, x, y, w, h, ox, oy in frames[int(start):int(start) + int(count)]:
            if page not in pages:
                pages[page] = Image.open(ROOT / f'assets/wally_atlas_{page}.png').convert('RGBA')
            cells.append((pages[page].crop((x, y, x + w, y + h)), ox, oy))
        out[name] = (float(fps.rstrip('f')), loop, cells)
    return out


def trimmed(img, x, y):
    box = img.getbbox()
    return img.crop(box), round(x) + box[0], round(y) + box[1]


def hole(mask):
    """Borde izquierdo y derecho del papel en cada franja (la mascara es opaca fuera de el)."""
    out = []
    for band in np.split(np.array(mask)[..., 3] < 128, BANDS):
        xs = np.nonzero(band.sum(0) >= 4)[0]
        out.append((int(xs[0]), int(xs[-1]) + 1) if len(xs) > 8 else (0, 0))
    return out


def place(items):
    """Estantes por altura en paginas de PAGE: [(pagina, x, y)] en el orden de `items`."""
    spots, x, y, row, page = [None] * len(items), PAD, PAD, 0, 0
    for i in sorted(range(len(items)), key=lambda i: -items[i].height):
        w, h = items[i].size
        if x + w + PAD > PAGE:
            x, y, row = PAD, y + row + PAD, 0
        if y + h + PAD > PAGE:
            x, y, row, page = PAD, PAD, 0, page + 1
        spots[i] = (page, x, y)
        x, row = x + w + PAD, max(row, h)
    return spots


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--assets', type=Path)
    args = ap.parse_args()
    if not args.assets:
        found = subprocess.run(['git', 'config', '--get', 'cuphead.unityRoot'], cwd=ROOT, capture_output=True, text=True)
        args.assets = Path(found.stdout.strip()) / 'Assets'
    bundles = args.assets / 'StreamingAssets/AssetBundles'
    art = unity_bundle.atlas_drawings(bundles / 'atlas_shmup_tutorial')
    sign = unity_bundle.atlas_drawings(bundles / 'atlas_shmup_tutorial_text')['shmup_tutorial_exit(english_only)']
    picture = lambda name: art['shmup_tutorial_' + name]()[0].convert('RGBA')  # noqa: E731

    # El plano: muchos cuadros se repiten (el bucle de 9 son 3 dibujos).
    unique, order = [], []
    for i in range(1, FRAMES + 1):
        img = picture(f'blueprint_bg_{i:04}').convert('RGB')
        now = np.array(img).astype(int)
        same = next((k for k, (_, old, _) in enumerate(unique) if np.abs(now - old).max() <= 6), None)
        if same is None:
            same = len(unique)
            unique.append((img, now, hole(picture(f'blueprint_mask_{i:04}'))))
        order.append(same)
    first_open = order[OPEN]
    assert all(k >= first_open for k in order[OPEN:]) and all(k < first_open for k in order[:OPEN]), order
    blobs = []
    for img, _, _ in unique:
        out = io.BytesIO()
        img.save(out, 'JPEG', quality=93, subsampling=0, optimize=True)
        blobs.append(out.getvalue())
    starts = np.cumsum([20 + 4 * (len(blobs) + 1)] + [len(b) for b in blobs]).tolist()
    film = ROOT / 'assets/shmup_tut_paper.jpgs'
    film.write_bytes(b'JPGS' + struct.pack(f'<4I{len(starts)}I', len(blobs), 1280, 720, 0, *starts) + b''.join(blobs))

    # Con el plano abierto, lo que las orillas enrolladas tapan de las lineas no cambia: se borra una vez.
    lines = np.array(picture('linework'))
    lines[..., 3] = lines[..., 3] * (255 - np.array(picture(f'blueprint_mask_{OPEN + 1:04}'))[..., 3].astype(int)) // 255
    lines = Image.fromarray(lines)

    names, cells, clips = [], [], []
    def add(name, img, ox, oy):
        names.append(name)
        cells.append((img, ox, oy))
    for name, (fps, loop, parts) in wally_clips().items():
        clips.append((name, len(cells), len(parts), fps, loop))
        for i, part in enumerate(parts):
            add(f'{name} {i}', *part)
    fixed = {}
    for i in (1, 2):
        img, x, y, _ = art[f'shmup_tutorial_pink_sphere_{i}']()
        # la Image de Unity mide 75 x 75 y el sprite 78 x 78
        img = img.convert('RGBA').resize((75, 75), Image.Resampling.LANCZOS)
        fixed.setdefault('SPHERE', len(cells))
        add(f'pink_sphere_{i}', *trimmed(img, -37.5, -37.5))
    fixed['EXIT'] = len(cells)
    img, x, y, _ = sign()
    add('exit', *trimmed(img.convert('RGBA'), x, y))
    # El circulo de las teclas y el aviso de aceptar, ya montado, con el arte de los demas avisos (assets/map_ui).
    key, box, tail = (Image.open(ROOT / f'assets/map_ui/glyph_{n}.png').convert('RGBA') for n in ('circle', 'box', 'tail'))
    fixed['KEY'] = len(cells)
    add('tecla', key, -32, -32)
    box.alpha_composite(tail)
    box.alpha_composite(key.resize((28, 28), Image.Resampling.LANCZOS), (7, 6))
    fixed['PROMPT'] = len(cells)
    add('aviso', box, -21, -20)
    fixed['OPEN'] = len(cells)
    for k in range(first_open, len(unique)):
        img = unique[k][0].convert('RGBA')
        img.alpha_composite(lines)
        add(f'blueprint abierto {k - first_open}', img, -640, -360)
    fixed['LINES'] = len(cells)
    add('linework', *trimmed(lines, -640, -360))

    # Pagina 0: lo que PC tiene cargado. Los planos abiertos, aparte.
    late = range(fixed['OPEN'], fixed['LINES'])
    early = [i for i in range(len(cells)) if i not in late]
    spots = [None] * len(cells)
    for i, spot in zip(early, place([cells[i][0] for i in early])):
        assert spot[0] == 0, 'la pagina 0 se lleno'
        spots[i] = spot
    for i, (page, x, y) in zip(late, place([cells[i][0] for i in late])):
        spots[i] = (page + 1, x, y)
    pages = max(s[0] for s in spots) + 1
    sheets = [Image.new('RGBA', (PAGE, PAGE)) for _ in range(pages)]
    for (img, _, _), (page, x, y) in zip(cells, spots):
        sheets[page].paste(img, (x, y))
    for i, sheet in enumerate(sheets):
        sheet.save(ROOT / f'assets/shmup_tut_atlas_{i}.png')
    for old in (ROOT / 'assets').glob('shmup_tut_atlas_*.png'):
        if int(old.stem.rsplit('_', 1)[1]) >= pages:
            old.unlink()

    out = ['#pragma once', '#include "atlas_types.h"',
           '// Generado por tools/pack_shmup_tutorial.py desde atlas_shmup_tutorial y las hojas de Wally. No editar a mano.', '',
           '#ifdef __PSP__', '#include "isle1_rooms_native_sheets.h"', 'const int STUT_ATLAS_PAGES = SHMUP_TUT_NAT_PAGES;',
           '#else', f'const int STUT_ATLAS_PAGES = {pages};', '#endif',
           f'const int STUT_FRAME_COUNT = {len(cells)};',
           f'const int STUT_NATIVE_FRAMES = {fixed["LINES"]}; // las de la PSP: todas menos el dibujo de lineas suelto', '',
           '// Clips del avion, en STUT_CLIPS.',
           'enum StutClip { ' + ', '.join(f'STUT_{re.sub("(?<=[a-z])(?=[A-Z])", "_", n).upper()}' for n, *_ in clips) + ' };', '',
           '// Cuadros sueltos de STUT_FRAMES. STUT_OPEN: los planos abiertos, con las lineas pintadas.',
           'enum StutFrame { ' + ', '.join(f'STUT_{k} = {v}' for k, v in fixed.items()) + ' };', '',
           f'CH_RODATA SpriteAnimDef STUT_CLIPS[{len(clips)}] = {{']
    out += [f'    {{{start}, {count}, {fps:.1f}f, {loop}}}, // {name}' for name, start, count, fps, loop in clips]
    out += ['};', '', f'// Dibujo de cada cuadro del plano (ShmupTutView::paper): del .jpgs, y desde STUT_FIRST_OPEN, abierto.',
            f'const int STUT_FIRST_OPEN = {first_open};',
            f'CH_RODATA uint8_t STUT_PAPER[{FRAMES}] = {{{", ".join(map(str, order))}}};', '',
            '#ifndef __PSP__', f'static const SpriteFrame STUT_FRAMES[{len(cells)}] = {{']
    out += [f'    {{{p}, {x}, {y}, {img.width}, {img.height}, {ox}, {oy}}}, // {name}'
            for name, (img, ox, oy), (p, x, y) in zip(names, cells, spots)]
    out += ['};', '', f'// Mientras se abre: orillas del papel en cada franja de {720 // BANDS} px. Fuera de ellas no se ve lo dibujado.',
            f'const int STUT_BANDS = {BANDS};', f'static const int16_t STUT_HOLE[{first_open}][{BANDS}][2] = {{']
    out += ['    {' + ', '.join(f'{{{a}, {b}}}' for a, b in unique[k][2]) + '},' for k in range(first_open)]
    out += ['};', '#endif', '']
    (ROOT / 'shared/shmup_tut_atlas.h').write_text('\n'.join(out), encoding='utf8', newline='\n')
    print(f'{film.name}: {len(blobs)} cuadros, {film.stat().st_size >> 10} KB; {pages} hojas, {len(cells)} dibujos')


if __name__ == '__main__':
    main()
