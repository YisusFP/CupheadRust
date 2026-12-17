"""Empaqueta el decorado de Treetop Trouble (scene_level_platforming_1_2F) en atlas PNG + tree_atlas.h.

Uso: python3 pack_tree_atlas.py <escena.unity> <guidmap.json> <sprite_guid.json> <dir_sprites> <dir_assets> <salida_dir>
- sprite_guid.json: cache de tools/cache (guid del Sprite -> nombre); el PNG sale de dir_sprites (CupheadSprites_Isla1)
  y el pivote/escala de Assets/Sprite/<nombre>.asset, como en pack_forest_atlas.py (de ahi vienen los ayudantes).
- PlatformingLevelParallax: posicion = basePos + camara * speed (Resources/parallax/data.asset, tema 0: fondo speed
  0.05 (layer+1), orden -100 (layer+1); frente -0.05 (layer+1), orden 100 (layer+1)), + _sortingOrderOffset y color.
- ParallaxLayer (Comparative): posicion = (inicio - camara al empezar) + camara * percentage; la camara empieza en
  path.Lerp(0) (CupheadLevelCamera.Init en modo Path).
- Hijos de la LevelCamera (lv1-2_bg_sky): siguen a la camara (speed 1).
- ScrollingSprite (eje X): el sprite se corre `speed` px/s a la izquierda dentro de un periodo `size` (ancho del sprite
  - offset) con `count` copias a cada lado (ScrollingSprite.Start).
- Plataformas moviles: decorado relativo al origen de su PlatformingLevelMovingPlatform (orden de gen_forest_scene).
- Se omiten los enemigos (TreePlatformingLevel*), monedas, LightRay y lo que tiene Animator (helices, mosquitos...):
  van en pack_tree_enemies.py.
"""
import json
import math
import os
import re
import sys

from PIL import Image

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from pack_forest_atlas import PAGE, SORT_LAYERS, PLAYER_LAYER, f, asset_pivot, asset_ppu, ancestors, mono, scripts, pack  # noqa: E402
from uscene import Scene  # noqa: E402

SKIP_SCRIPTS = ('TreePlatformingLevel', 'LevelCoin', 'LightRay', 'PlatformingLevelEnemySpawner')
MAT_ALPHA_MASK = 'f2f7e1859dbf07346a8edb5920a983e4'
MAT_ALPHA_MASKED = '4281f63eb33cd4840a219114ae4cb432'
HALF_W = 360.0 / 0.811 * 1.7777778


def png_for(name, pngs):
    return pngs.get(name) or pngs.get(re.sub(r'_\d$', '', name))


def main(scene, guidmap, sprite_json, spr_dir, asset_dir, out_dir):
    s = Scene(scene, guidmap)
    spr_name = json.load(open(sprite_json))
    pngs = {}
    for root, _dirs, files in os.walk(spr_dir):
        for fn in files:
            if fn.endswith('.png'):
                pngs.setdefault(fn[:-4], os.path.join(root, fn))
    movers = {}
    for _, v, go in s.monos('PlatformingLevelPlatformSag'):
        if not s.active(go):
            continue
        tr = s.objs[s.go_tr[go]][1]['m_Father']['fileID']
        pgo = s.objs[tr][1]['m_GameObject']['fileID']
        if mono(s, pgo, 'PlatformingLevelMovingPlatform') is not None:
            movers[pgo] = len(movers)
    cam_go = s.monos('CupheadLevelCamera')[0][2]
    camx, camy, *_ = s.go_world(cam_go)
    # CupheadLevelCamera.Init (modo Path): la camara arranca en path.Lerp(0)
    lv = s.monos('PlatformingLevel')[0][1]
    path = lv['camera']['path']
    p0 = path['_points'][0]
    po = path.get('_offset', {'x': 0, 'y': 0})
    cam0 = (float(p0['x']) + float(po.get('x', 0)), float(p0['y']) + float(po.get('y', 0)))

    sprites = {}
    decor = []
    for fid, (cls, v) in s.objs.items():
        if cls != 'SpriteRenderer' or not int(v.get('m_Enabled', 1)):
            continue
        go = v['m_GameObject']['fileID']
        g = v.get('m_Sprite', {}).get('guid')
        if not g or g not in spr_name or not s.active(go):
            continue
        name = spr_name[g]
        if png_for(name, pngs) is None:
            continue
        if any(c[1] == 'Animator' for c in s.comps(go)):
            continue
        anc = list(ancestors(s, go))
        if any(any(n.startswith(p) for p in SKIP_SCRIPTS for n in scripts(s, a)) for a in anc):
            continue
        x, y, sx, sy, rot = s.go_world(go)
        if int(v.get('m_FlipX', 0)):
            sx = -sx
        if int(v.get('m_FlipY', 0)):
            sy = -sy
        col = v.get('m_Color', {'r': 1, 'g': 1, 'b': 1, 'a': 1})
        mats = [m.get('guid') for m in v.get('m_Materials', [])]
        mat = 1 if MAT_ALPHA_MASK in mats else (2 if MAT_ALPHA_MASKED in mats else 0)
        layer = SORT_LAYERS.get(int(v.get('m_SortingLayerID', 0)), 1)
        order = int(v.get('m_SortingOrder', 0))
        speed_x = speed_y = 0.0
        mover = -1
        scroll = wrap = 0.0
        copies = 0
        if cam_go in anc:
            # hijo de la LevelCamera: va con ella
            x, y = x - camx, y - camy
            speed_x = speed_y = 1.0
        for a in anc:
            if a in movers:
                mover = movers[a]
                mx, my, *_ = s.go_world(a)
                x, y = x - mx, y - my
                break
        for a in anc:
            p = mono(s, a, 'ParallaxLayer')
            if p is None:
                continue
            if int(p['type']) != 1:
                raise SystemExit('ParallaxLayer tipo %s sin soportar en %s' % (p['type'], s.path(a)))
            pct = float(p['percentage'])
            x, y = x - cam0[0], y - cam0[1]
            speed_x = speed_y = pct
            break
        for a in anc:
            p = mono(s, a, 'PlatformingLevelParallax')
            if p is None:
                continue
            k = int(p['_layer']) + 1
            bg = int(p['_side']) == 0
            speed_x = 0.05 * k if bg else -0.05 * k
            speed_y = float(p['overrideYSpeed']) if int(p['overrideLayerYSpeed']) else speed_x
            rx, ry, *_ = s.go_world(a)
            bp = p['basePos']
            x, y = float(bp['x']) + (x - rx), float(bp['y']) + (y - ry)
            layer = 0 if bg else 7
            order = (-100 * k if bg else 100 * k) + int(p['_sortingOrderOffset'])
            ch = mono(s, go, 'PlatformingLevelParallaxChild')
            if ch is not None:
                order += int(ch.get('_sortingOrderOffset', 0))
            col = p['_color']
            break
        if g not in sprites:
            im = Image.open(png_for(name, pngs)).convert('RGBA')
            bbox = im.getchannel('A').getbbox() or (0, 0, 1, 1)
            px, py = asset_pivot(os.path.join(asset_dir, name + '.asset'))
            ppu = asset_ppu(os.path.join(asset_dir, name + '.asset'))
            sprites[g] = {'name': name, 'img': im.crop(bbox), 'bbox': bbox, 'size': im.size, 'pivot': (px, py),
                          'minx': 1e9, 'unit': 1.0 / ppu}
        sp = sprites[g]
        sc = mono(s, go, 'ScrollingSprite')
        if sc is not None:
            if int(sc['axis']) != 0 or int(sc['isRotated']):
                raise SystemExit('ScrollingSprite sin soportar en %s' % s.path(go))
            scroll = float(sc['speed']) * (-1.0 if int(sc['negativeDirection']) else 1.0)
            wrap = sp['size'][0] * sp['unit'] - float(sc['offset'])
            copies = int(sc['count'])
        sx, sy = sx * sp['unit'], sy * sp['unit']
        decor.append({'g': g, 'x': x, 'y': y, 'sx': sx, 'sy': sy, 'rot': rot, 'col': col, 'mat': mat, 'layer': layer,
                      'order': order, 'spx': speed_x, 'spy': speed_y, 'mover': mover, 'scroll': scroll,
                      'wrap': wrap, 'copies': copies, 'name': s.path(go)})
        w = sp['size'][0] * abs(sx)
        denom = 1.0 - speed_x
        camx_vis = (x - w - HALF_W) / denom if abs(denom) > 1e-4 else -1e9
        sp['minx'] = min(sp['minx'], camx_vis)

    order = sorted(sprites, key=lambda g: (sprites[g]['minx'], -sprites[g]['img'].size[1]))
    rects = [(g, sprites[g]['img'].size[0], sprites[g]['img'].size[1]) for g in order]
    pos, npages = pack(rects)
    pages = [Image.new('RGBA', (PAGE, PAGE), (0, 0, 0, 0)) for _ in range(npages)]
    for g, (pg, x, y) in pos.items():
        pages[pg].paste(sprites[g]['img'], (x, y))
    for i, p in enumerate(pages):
        used = p.getbbox() or (0, 0, 1, 1)
        h = min(PAGE, 1 << max(0, math.ceil(math.log2(max(1, used[3])))))
        p.crop((0, 0, PAGE, h)).save(os.path.join(out_dir, 'tree_atlas_%d.png' % i))

    ids = {g: i for i, g in enumerate(order)}
    decor.sort(key=lambda d: (d['layer'], d['order']))
    o = []
    w = o.append
    w('#pragma once')
    w('#include "atlas_types.h"')
    w('#include "forest_atlas.h"')
    w('// GENERADO por tools/pack_tree_atlas.py desde scene_level_platforming_1_2F.unity. No editar a mano.')
    w('// Decorado de Treetop Trouble: PlatformingLevelParallax / ParallaxLayer (pos = base + camara * speed),')
    w('// ScrollingSprite (scroll px/s dentro de wrap, copies copias a cada lado) y sprites fijos o de plataformas moviles.')
    w('')
    w('const int TREE_ATLAS_PAGES = %d;' % npages)
    w('')
    w('struct TreeDecor { uint16_t spr; float x, y, spx, spy, sx, sy, rot; uint8_t r, g, b, a; int8_t mover; int16_t order; uint8_t layer, mat; float scroll, wrap; uint8_t copies; };')
    w('')
    w('const SpriteFrame TREE_FRAMES[%d] = {' % len(order))
    for g in order:
        pg, x, y = pos[g]
        bx0, by0, bx1, by1 = sprites[g]['bbox']
        w('    {%d, %d, %d, %d, %d, 0, 0},' % (pg, x, y, bx1 - bx0, by1 - by0))
    w('};')
    w('')
    w('const ForestSprite TREE_SPRITES[%d] = {' % len(order))
    for g in order:
        sp = sprites[g]
        pg, x, y = pos[g]
        W, H = sp['size']
        bx0, by0, bx1, by1 = sp['bbox']
        px, py = sp['pivot']
        ox = bx0 - px * W
        oy = (H - by0) - py * H
        w('    {%d, %d, %d, %d, %d, %s, %s}, // %s' % (pg, x, y, bx1 - bx0, by1 - by0, f(ox), f(oy), sp['name']))
    w('};')
    w('')
    w('const int TREE_DECOR_COUNT = %d;' % len(decor))
    w('/// Primer decorado que va delante del jugador (capa de orden > Player).')
    first_front = next((i for i, d in enumerate(decor) if d['layer'] > PLAYER_LAYER), len(decor))
    w('const int TREE_DECOR_FRONT = %d;' % first_front)
    w('const TreeDecor TREE_DECOR[%d] = {' % len(decor))
    for d in decor:
        c = d['col']
        to8 = lambda v: max(0, min(255, int(round(float(v) * 255))))  # noqa: E731
        w('    {%d, %s, %s, %s, %s, %s, %s, %s, %d, %d, %d, %d, %d, %d, %d, %d, %s, %s, %d}, // %s' % (
            ids[d['g']], f(d['x']), f(d['y']), f(d['spx']), f(d['spy']), f(d['sx']), f(d['sy']), f(d['rot']),
            to8(c['r']), to8(c['g']), to8(c['b']), to8(c['a']), d['mover'], d['order'], d['layer'], d['mat'], f(d['scroll']),
            f(d['wrap']), d['copies'], d['name'][-60:]))
    w('};')
    open(os.path.join(out_dir, 'tree_atlas.h'), 'w').write('\n'.join(o) + '\n')
    print(len(order), 'sprites,', len(decor), 'decorados,', npages, 'paginas')


if __name__ == '__main__':
    main(*sys.argv[1:7])
