"""Empaqueta el decorado de Forest Follies (scene_level_platforming_1_1F) en atlas PNG + forest_atlas.h.

Uso: python3 pack_forest_atlas.py <escena.unity> <guidmap.json> <found.json> <dir_sprites> <dir_assets> <salida_dir>
- found.json: guid de Sprite -> (carpeta, png, nombre del .asset) (sprites extraidos en CupheadSprites_Isla1).
- PlatformingLevelParallax: posicion = basePos + camara * speed (Resources/parallax/data.asset, tema Forest:
  fondo speed = 0.05 (layer+1), orden -100 (layer+1); frente speed = -0.05 (layer+1), orden 100 (layer+1)),
  orden + _sortingOrderOffset (+ PlatformingLevelParallaxChild), color = _color.
- Se omiten los sprites de enemigos, monedas, LightRay y los que tienen Animator (helices): se dibujan aparte.
- m_PixelsToUnits del .asset: varios fondos (los *-loop, arboles grandes) usan < 1 para crecer en el mundo (una textura
  de 2048 px mide 2048 / ppu unidades); la escala 1/ppu se multiplica en sx/sy de cada decorado.
"""
import json
import math
import os
import sys

from PIL import Image

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from uscene import Scene  # noqa: E402

PAGE = 2048
PAD = 2
SORT_LAYERS = {1476054201: 0, 0: 1, 1109567125: 2, 3711759135: 3, 3276924235: 4, 4059872839: 5,
               723413933: 6, 1332646295: 7, 2965105787: 8, 3553454945: 9}
PLAYER_LAYER = 3
SKIP_SCRIPTS = ('ForestPlatformingLevel', 'PlatformingLevelPathMovementEnemy', 'PlatformingLevelGroundMovementEnemySpawner',
                'PlatformingLevelFloatingSpawner', 'LevelCoin', 'TreePlatformingLevelButterflySpawner', 'LightRay',
                'PlatformingLevelEnemySpawner')
HALF_W = 360.0 / 0.811 * 1.7777778


def f(v):
    s = repr(round(float(v), 4))
    return s if ('.' in s or 'e' in s) else s + '.0'


def asset_pivot(path):
    px = py = 0.5
    for line in open(path, encoding='utf-8'):
        line = line.strip()
        if line.startswith('m_Pivot:'):
            inner = line[line.index('{') + 1:line.index('}')]
            d = dict(p.split(':') for p in inner.replace(' ', '').split(','))
            px, py = float(d['x']), float(d['y'])
            break
    return px, py


def asset_ppu(path):
    for line in open(path, encoding='utf-8'):
        line = line.strip()
        if line.startswith('m_PixelsToUnits:'):
            return float(line.split(':')[1])
    return 1.0


def ancestors(s, go):
    tr = s.go_tr.get(go)
    while tr:
        v = s.objs[tr][1]
        yield v['m_GameObject']['fileID']
        tr = v.get('m_Father', {}).get('fileID')


def mono(s, go, name):
    for c in s.comps(go):
        if c[1] == 'MonoBehaviour' and s.script_name(c[2]) == name:
            return c[2]
    return None


def scripts(s, go):
    return [s.script_name(c[2]) for c in s.comps(go) if c[1] == 'MonoBehaviour']


def pack(rects):
    """MaxRects (rectpack, `pip install rectpack`), sin rotar: rects = [(id, w, h)] -> id -> (page, x, y)."""
    import rectpack
    pk = rectpack.newPacker(mode=rectpack.PackingMode.Offline, pack_algo=rectpack.MaxRectsBssf,
                            sort_algo=rectpack.SORT_AREA, rotation=False)
    for rid, w, h in rects:
        pk.add_rect(min(w + PAD, PAGE), min(h + PAD, PAGE), rid)
    pk.add_bin(PAGE, PAGE, count=float('inf'))
    pk.pack()
    out = {}
    for b, x, y, w, h, rid in pk.rect_list():
        out[rid] = (b, x, y)
    return out, 1 + max(v[0] for v in out.values())


def main(scene, guidmap, found_json, spr_dir, asset_dir, out_dir):
    s = Scene(scene, guidmap)
    found = json.load(open(found_json))
    movers = {}  # go del MovingPlatform -> indice (mismo orden que gen_forest_scene: PlatformSag con padre mover)
    for _, v, go in s.monos('PlatformingLevelPlatformSag'):
        if not s.active(go):
            continue
        tr = s.objs[s.go_tr[go]][1]['m_Father']['fileID']
        pgo = s.objs[tr][1]['m_GameObject']['fileID']
        if mono(s, pgo, 'PlatformingLevelMovingPlatform') is not None:
            movers[pgo] = len(movers)

    sprites = {}  # guid -> info
    decor = []
    for fid, (cls, v) in s.objs.items():
        if cls != 'SpriteRenderer' or not int(v.get('m_Enabled', 1)):
            continue
        go = v['m_GameObject']['fileID']
        g = v.get('m_Sprite', {}).get('guid')
        if not g or g not in found or not s.active(go):
            continue
        if any(c[1] == 'Animator' for c in s.comps(go)):
            continue  # sprites animados (helices de plataformas): van en pack_forest_enemies.py
        anc = list(ancestors(s, go))
        if any(any(n.startswith(p) for p in SKIP_SCRIPTS for n in scripts(s, a)) for a in anc):
            continue
        x, y, sx, sy, rot = s.go_world(go)
        if int(v.get('m_FlipX', 0)):
            sx = -sx
        if int(v.get('m_FlipY', 0)):
            sy = -sy
        col = v.get('m_Color', {'r': 1, 'g': 1, 'b': 1, 'a': 1})
        layer = SORT_LAYERS.get(int(v.get('m_SortingLayerID', 0)), 1)
        order = int(v.get('m_SortingOrder', 0))
        speed_x = speed_y = 0.0
        mover = -1
        for a in anc:
            if a in movers:
                mover = movers[a]
                mx, my, *_ = s.go_world(a)
                x, y = x - mx, y - my  # relativo al origen del mover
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
            # posicion = basePos + camara * speed (el hijo conserva su desplazamiento respecto a la raiz)
            x, y = float(bp['x']) + (x - rx), float(bp['y']) + (y - ry)
            layer = 0 if bg else 7
            order = (-100 * k if bg else 100 * k) + int(p['_sortingOrderOffset'])
            ch = mono(s, go, 'PlatformingLevelParallaxChild')
            if ch is not None:
                order += int(ch.get('_sortingOrderOffset', 0))
            col = p['_color']
            break
        if g not in sprites:
            d, png, cand = found[g]
            im = Image.open(os.path.join(spr_dir, d, png)).convert('RGBA')
            bbox = im.getchannel('A').getbbox() or (0, 0, 1, 1)
            px, py = asset_pivot(os.path.join(asset_dir, cand + '.asset'))
            ppu = asset_ppu(os.path.join(asset_dir, cand + '.asset'))
            sprites[g] = {'name': cand, 'img': im.crop(bbox), 'bbox': bbox, 'size': im.size, 'pivot': (px, py),
                          'minx': 1e9, 'unit': 1.0 / ppu}
        sp = sprites[g]
        sx, sy = sx * sp['unit'], sy * sp['unit']
        decor.append({'g': g, 'x': x, 'y': y, 'sx': sx, 'sy': sy, 'rot': rot, 'col': col, 'layer': layer,
                      'order': order, 'spx': speed_x, 'spy': speed_y, 'mover': mover, 'name': s.path(go)})
        # x de camara a partir de la cual se ve (para ordenar paginas por avance)
        w = sp['size'][0] * abs(sx)
        denom = 1.0 - speed_x
        camx = (x - w - HALF_W) / denom if abs(denom) > 1e-4 else -1e9
        sp['minx'] = min(sp['minx'], camx)

    order = sorted(sprites, key=lambda g: (sprites[g]['minx'], -sprites[g]['img'].size[1]))
    # dentro de cada pagina el shelf packer rinde mejor por altura: agrupa en tandas por avance
    rects = [(g, sprites[g]['img'].size[0], sprites[g]['img'].size[1]) for g in order]
    pos, npages = pack(rects)
    pages = [Image.new('RGBA', (PAGE, PAGE), (0, 0, 0, 0)) for _ in range(npages)]
    for g, (pg, x, y) in pos.items():
        pages[pg].paste(sprites[g]['img'], (x, y))
    for i, p in enumerate(pages):
        used = p.getbbox() or (0, 0, 1, 1)
        h = min(PAGE, 1 << max(0, math.ceil(math.log2(max(1, used[3])))))
        p.crop((0, 0, PAGE, h)).save(os.path.join(out_dir, 'forest_atlas_%d.png' % i), optimize=True)

    ids = {g: i for i, g in enumerate(order)}
    decor.sort(key=lambda d: (d['layer'], d['order']))
    page_cam = [[1e9, -1e9] for _ in range(npages)]

    o = []
    w = o.append
    w('#pragma once')
    w('#include "atlas_types.h"')
    w('// GENERADO por tools/pack_forest_atlas.py desde scene_level_platforming_1_1F.unity. No editar a mano.')
    w('// Decorado de Forest Follies: PlatformingLevelParallax (pos = base + camara * speed) y sprites fijos.')
    w('')
    w('const int FOREST_ATLAS_PAGES = %d;' % npages)
    w('')
    w('struct ForestSprite { uint8_t page; int16_t x, y, w, h; float ox, oy; }; // ox/oy: esquina sup-izq respecto al pivote (y hacia arriba)')
    w('struct ForestDecor { uint16_t spr; float x, y, spx, spy, sx, sy, rot; uint8_t r, g, b, a; int8_t mover; int16_t order; uint8_t layer; };')
    w('')
    w('/// Mismos rectangulos como SpriteFrame (AtlasSpec de assets.cpp recorta cada pagina a lo usado).')
    w('const SpriteFrame FOREST_FRAMES[%d] = {' % len(order))
    for g in order:
        pg, x, y = pos[g]
        bx0, by0, bx1, by1 = sprites[g]['bbox']
        w('    {%d, %d, %d, %d, %d, 0, 0},' % (pg, x, y, bx1 - bx0, by1 - by0))
    w('};')
    w('')
    w('const ForestSprite FOREST_SPRITES[%d] = {' % len(order))
    for g in order:
        sp = sprites[g]
        pg, x, y = pos[g]
        W, H = sp['size']
        bx0, by0, bx1, by1 = sp['bbox']
        px, py = sp['pivot']
        # pivote en pixeles desde la esquina inferior izquierda del rect; bbox en coordenadas de imagen (y hacia abajo)
        ox = bx0 - px * W
        oy = (H - by0) - py * H
        w('    {%d, %d, %d, %d, %d, %s, %s}, // %s' % (pg, x, y, bx1 - bx0, by1 - by0, f(ox), f(oy), sp['name']))
    w('};')
    w('')
    w('const int FOREST_DECOR_COUNT = %d;' % len(decor))
    w('/// Primer decorado que va delante del jugador (capa de orden >= Player).')
    first_front = next((i for i, d in enumerate(decor) if d['layer'] > PLAYER_LAYER), len(decor))
    w('const int FOREST_DECOR_FRONT = %d;' % first_front)
    w('const ForestDecor FOREST_DECOR[%d] = {' % len(decor))
    for d in decor:
        c = d['col']
        to8 = lambda v: max(0, min(255, int(round(float(v) * 255))))  # noqa: E731
        w('    {%d, %s, %s, %s, %s, %s, %s, %s, %d, %d, %d, %d, %d, %d, %d}, // %s' % (
            ids[d['g']], f(d['x']), f(d['y']), f(d['spx']), f(d['spy']), f(d['sx']), f(d['sy']), f(d['rot']),
            to8(c['r']), to8(c['g']), to8(c['b']), to8(c['a']), d['mover'], d['order'], d['layer'], d['name'][-60:]))
    w('};')
    open(os.path.join(out_dir, 'forest_atlas.h'), 'w').write('\n'.join(o) + '\n')
    print(len(order), 'sprites,', len(decor), 'decorados,', npages, 'paginas')


if __name__ == '__main__':
    main(*sys.argv[1:7])
