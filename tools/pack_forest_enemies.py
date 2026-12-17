"""Empaqueta los sprites animados de los enemigos de Forest Follies en atlas PNG + forest_enemy_atlas.h.

Uso: python3 pack_forest_enemies.py <ExportedProject/Assets> <sprite_guid.json> <dir_sprites> <dir_assets> <salida.h>
- sprite_guid.json: cache de tools/cache (build_sprite_index.py), guid del Sprite -> nombre.
- dir_sprites: volcado CupheadSprites_Isla1 (un PNG por sprite con el tamano de su rect; el export de AssetRipper deja
  estos sprites sin textura), mas otras carpetas separadas por os.pathsep (las monedas de extract_level_coin.py). El
  pivote sale de m_Pivot de Assets/Sprite/<nombre>.asset, como en pack_forest_atlas.py.
- Cada clip (.anim de AnimationClip) se lee de sus curvas m_Sprite (PPtr) y m_LocalPosition por ruta: cada pista es un
  SpriteRenderer (ruta respecto al Animator) con su desplazamiento local, capa de orden y orden de la escena o del prefab
  (scene_level_platforming_1_1F.unity, GameObject/*.prefab). Las curvas de posicion se evaluan (Hermite de Unity) en
  cada llave de sprite y de posicion; el desplazamiento del hijo queda en la llave.
- Capas (SortingLayer -> indice de pack_forest_atlas.py): 0 = Default (1), Enemies 1109567125 (2),
  4059872839 (5), 723413933 (6).
- La sombra del FlowerGrunt no se empaqueta: su clip apunta a la ruta "Sprite", que no existe bajo Shadow (en Unity no
  se ve).
"""
import json
import math
import os
import re
import sys

import yaml
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from pack_forest_atlas import asset_pivot, asset_ppu  # noqa: E402
from uscene import _L  # noqa: E402

PAGE = 2048
PAD = 2
L_BG, L_DEF, L_EN, L_5, L_FX = 0, 1, 2, 5, 6

# (nombre, clip, [(ruta, (dx, dy), capa, orden)])
def T(path='', off=(0.0, 0.0), layer=L_EN, order=0):
    return (path, off, layer, order)


BLOB = [T('Sprite', (0.0, 38.0))]
GRUNT = [T('Sprite', (0.0, 79.0), L_EN, 10)]
MUSH = (-32.0, 0.0)
CLIPS = [
    ('BLOB_RUN', 'anim_platforming_forest_blob_runner_run', BLOB),
    ('BLOB_TURN', 'anim_platforming_forest_blob_runner_turn', BLOB),
    ('BLOB_MELT', 'anim_platforming_forest_blob_runner_melt', BLOB),
    ('BLOB_MELT_LOOP', 'anim_platforming_forest_blob_runner_melt_loop', BLOB),
    ('BLOB_UNMELT_LOOP', 'anim_platforming_forest_blob_runner_unmelt_loop', BLOB),
    ('BLOB_UNMELT', 'anim_platforming_forest_blob_runner_unmelt', BLOB),
    ('GRUNT_RUN', 'anim_platforming_forest_flower_grunt_run', GRUNT),
    ('GRUNT_FLOAT', 'anim_platforming_forest_flower_grunt_float', GRUNT),
    ('GRUNT_LAND', 'anim_platforming_forest_flower_grunt_land', GRUNT),
    ('GRUNT_TURN', 'anim_platforming_forest_flower_grunt_turn', GRUNT),
    ('GRUNT_LAND_END', 'anim_platforming_forest_flower_grunt_land_end', GRUNT),
    ('GRUNT_JUMP', 'anim_platforming_forest_flower_grunt_jump', GRUNT),
    ('GRUNT_UP', 'anim_platforming_forest_flower_grunt_up', GRUNT),
    ('GRUNT_UP_LOOP', 'anim_platforming_forest_flower_grunt_up_loop', GRUNT),
    ('GRUNT_APEX', 'anim_platforming_forest_flower_grunt_apex', GRUNT),
    ('GRUNT_DOWN_LOOP', 'anim_platforming_forest_flower_grunt_down_loop', GRUNT),
    ('GRUNT_JUMP_LAND', 'anim_platforming_forest_flower_grunt_jump_land', GRUNT),
    ('GRUNT_JUMP_LAND_END', 'anim_platforming_forest_flower_grunt_jump_land_end', GRUNT),
    ('CHOMPER_UP', 'anim_platforming_forest_chomper_up', [T('', order=100)]),
    ('CHOMPER_BITE', 'anim_platforming_forest_chomper_bite', [T('', order=100)]),
    ('CHOMPER_DOWN', 'anim_platforming_forest_chomper_down', [T('', order=100)]),
    ('LOBBER_IDLE', 'anim_platformer_forest_lobber_idle', [T('', order=-1)]),
    ('LOBBER_SHOOT', 'anim_platformer_forest_lobber_shoot', [T('', order=-1)]),
    ('MUSH_HIDDEN', 'anim_platformer_forest_mushroom_hidden', [T('Sprite', MUSH, L_EN, -1)]),
    ('MUSH_SHOOT', 'anim_platformer_forest_mushroom_shoot',
     [T('Dirt', MUSH, L_DEF, 0), T('Sprite', MUSH, L_EN, -1), T('Flash', MUSH, L_5, 0), T('Puffs', MUSH, L_FX, 0)]),
    ('ACORN_IDLE', 'anim_platforming_forest_acorn_idle', [T('', order=15)]),
    ('ACORN_DROP', 'anim_platforming_forest_acorn_drop', [T('', order=15)]),
    ('ACORN_DROP_LOOP', 'anim_platforming_forest_acorn_drop_loop', [T('', order=15)]),
    ('PROPELLER', 'anim_platforming_forest_acorn_propeller', [T('', order=14)]),
    ('MAKER_IDLE', 'anim_platforming_acorn_maker_idle', [T('Bottom'), T('', order=1), T('Top', order=16)]),
    ('MAKER_DEATH', 'anim_platforming_acorn_maker_death', [T('', order=1)]),
    ('MAKER_GRUNT', 'anim_platforming_acorn_maker_grunt', [T('Grunt', (-4.0, -5.9016113))]),
    ('SPIKER', 'anim_platforming_forest_spiker', [T('', layer=L_DEF)]),
    ('LOBBER_SEED', 'anim_platformer_forest_lobber_projectile', [T('', order=-100)]),
    ('LOBBER_EXPLOSION', 'anim_platformer_forest_lobber_projectile_explosion', [T('Sprite', (0.0, 171.0), L_FX)]),
    ('LOBBER_FX_A', 'anim_platformer_forest_lobber_shoot_effect_A', [T('', layer=L_FX)]),
    ('LOBBER_FX_B', 'anim_platformer_forest_lobber_shoot_effect_B', [T('', layer=L_FX)]),
    ('MUSH_CLOUD', 'anim_platformer_forest_mushroom_poison_cloud_A_idle', [T('', layer=L_5)]),
    ('MUSH_CLOUD_PINK', 'anim_platformer_forest_mushroom_poison_cloud_B_idle', [T('', layer=L_5)]),
] + [('MUSH_TRAIL_%s' % c, 'anim_platformer_forest_mushroom_poison_cloud_trail_%s' % c, [T('', layer=L_FX)])
     for c in 'ABCD'] + [
    ('BIG_EXPLOSION_%s' % c, 'anim_platformer_big_explosion_%s' % c, [T('', layer=L_FX)]) for c in 'ABC'] + [
    ('SMALL_EXPLOSION_%s' % c, 'anim_platformer_small_explosion_%s' % c, [T('', layer=L_FX)]) for c in 'ABC'] + [
    ('BIG_LIGHTNING', 'anim_platformer_big_explosion_lightning', [T('', layer=L_FX)]),
    ('SMALL_LIGHTNING', 'anim_platformer_small_explosion_lightning', [T('', layer=L_FX)]),
] + [('BIG_STARS_%s' % c, 'anim_platformer_big_explosion_stars_%s' % c, [T('', layer=L_FX)]) for c in 'AB'] + [
    ('SMALL_STARS_%s' % c, 'anim_platformer_small_explosion_stars_%s' % c, [T('', layer=L_FX)]) for c in 'AB'] + [
    # TreePlatformingLevelButterfly: un clip por color visible (SelectColor activa un solo hijo; ordenes 10/20/30)
    ('BUTTERFLY_P%d_%s' % (p, col.upper()), 'anim_platforming_small_butterfly_p%d' % p, [T(col.capitalize(), order=o)])
    for p in range(1, 5) for col, o in (('yellow', 30), ('purple', 20), ('pink', 10))] + [
    # Propeller_Normal / Propeller_Small de Platform_Floating_00x/Platform (capa del fondo, orden 4)
    ('PLATFORM_PROPELLER', 'anim_platforming_level_propellor', [T('', layer=L_BG, order=4)]),
    # LevelCoin (capa Default, orden 0); de la muerte solo hay los cuadros 1-4 (extract_level_coin.py)
    ('COIN_IDLE', 'anim_level_coin_idle', [T('', layer=L_DEF)]),
    ('COIN_DEATH', 'anim_level_coin_death', [T('', layer=L_DEF)]),
]
# Clips cuyos sprites que falten se dejan vacios (-1) en vez de abortar.
ALLOW_MISSING = {'COIN_DEATH'}


def f(v):
    s = ('%.4f' % v).rstrip('0').rstrip('.')
    s = '0' if s in ('-0', '') else s
    return s if '.' in s else s + '.0'


def fl(v):
    if isinstance(v, str):
        v = v.strip()
        if v.lower() in ('infinity', 'inf'):
            return math.inf
        if v.lower() in ('-infinity', '-inf'):
            return -math.inf
    return float(v)


def load_clip(assets, name):
    txt = open(os.path.join(assets, 'AnimationClip', name + '.anim'), encoding='utf-8').read()
    body = txt[txt.index('AnimationClip:'):]
    d = yaml.load(body, Loader=_L)['AnimationClip']
    sprites = {}
    for c in d.get('m_PPtrCurves') or []:
        if c.get('attribute') != 'm_Sprite':
            continue
        sprites[c.get('path') or ''] = [(fl(k['time']), (k['value'] or {}).get('guid')) for k in c['curve']]
    pos = {}
    for c in d.get('m_PositionCurves') or []:
        pos[c.get('path') or ''] = c['curve']['m_Curve']
    st = d['m_AnimationClipSettings']
    ln = fl(st['m_StopTime'])
    # Effect.OnEffectComplete / LevelCoin.OnDeathAnimComplete destruyen el objeto: su evento marca el fin visible
    ends = ('OnEffectComplete', 'OnDeathAnimComplete')
    end = min([fl(e['time']) for e in d.get('m_Events') or [] if e.get('functionName') in ends] + [ln])
    return {'sr': fl(d['m_SampleRate']), 'len': ln, 'end': end, 'loop': int(st['m_LoopTime']),
            'sprites': sprites, 'pos': pos}


def eval_pos(keys, t):
    """AnimationCurve (Hermite con pendientes de entrada/salida; pendiente infinita = escalon)."""
    if not keys:
        return None
    v = lambda k: (fl(k['value']['x']), fl(k['value']['y']))  # noqa: E731
    if t <= fl(keys[0]['time']):
        return v(keys[0])
    for a, b in zip(keys, keys[1:]):
        t0, t1 = fl(a['time']), fl(b['time'])
        if t0 <= t < t1:
            dt = t1 - t0
            s = (t - t0) / dt
            out = []
            for ax in 'xy':
                p0, p1 = fl(a['value'][ax]), fl(b['value'][ax])
                m0, m1 = fl(a['outSlope'][ax]), fl(b['inSlope'][ax])
                if math.isinf(m0) or math.isinf(m1):
                    out.append(p0)
                    continue
                h00, h10 = 2 * s ** 3 - 3 * s ** 2 + 1, s ** 3 - 2 * s ** 2 + s
                h01, h11 = -2 * s ** 3 + 3 * s ** 2, s ** 3 - s ** 2
                out.append(h00 * p0 + h10 * dt * m0 + h01 * p1 + h11 * dt * m1)
            return tuple(out)
    return v(keys[-1])


def main(assets, sprite_json, spr_dir, out_assets, out_h):
    spr_name = json.load(open(sprite_json))
    pngs = {}
    for d in spr_dir.split(os.pathsep):
        for root, _dirs, files in os.walk(d):
            for fn in files:
                if fn.endswith('.png'):
                    pngs.setdefault(fn[:-4], os.path.join(root, fn))
    sprites, order = {}, []

    def sprite(guid, allow_missing=False):
        if guid in sprites:
            return sprites[guid]['id']
        name = spr_name[guid]
        png = pngs.get(name) or pngs.get(re.sub(r'_\d$', '', name))
        if png is None and allow_missing:
            return -1
        if png is None:
            raise SystemExit('falta el PNG del sprite %s en %s' % (name, spr_dir))
        im = Image.open(png).convert('RGBA')
        W, H = im.size
        bx0, by0, bx1, by1 = im.getchannel('A').getbbox() or (0, 0, 1, 1)
        px, py = asset_pivot(os.path.join(assets, 'Sprite', name + '.asset'))
        if abs(asset_ppu(os.path.join(assets, 'Sprite', name + '.asset')) - 1.0) > 1e-4:
            raise SystemExit('%s tiene m_PixelsToUnits != 1 (ForestSprite no lleva escala)' % name)
        # esquina sup-izq del recorte respecto al pivote (y hacia arriba), igual que ForestSprite
        sprites[guid] = {'id': len(order), 'name': name, 'img': im.crop((bx0, by0, bx1, by1)),
                         'ox': bx0 - px * W, 'oy': (H - by0) - py * H}
        order.append(guid)
        return sprites[guid]['id']

    clips, tracks, keys = [], [], []
    for cname, cfile, trs in CLIPS:
        c = load_clip(assets, cfile)
        t0 = len(tracks)
        for path, base, layer, sort in trs:
            sk = c['sprites'].get(path, [])
            pk = c['pos'].get(path, [])
            times = sorted(set([t for t, _ in sk] + [fl(k['time']) for k in pk] + [0.0]))
            k0 = len(keys)
            last = None
            for t in times:
                g = None
                for kt, kg in sk:
                    if kt <= t + 1e-6:
                        g = kg
                sid = sprite(g, cname in ALLOW_MISSING) if g else -1
                p = eval_pos(pk, t) or base
                cur = (sid, round(p[0], 3), round(p[1], 3))
                if cur != last:
                    keys.append((t,) + cur)
                    last = cur
            tracks.append((k0, len(keys) - k0, sort, layer, path))
        clips.append((cname, cfile, c['len'], c['end'], c['loop'], t0, len(tracks) - t0))

    import rectpack
    pk = rectpack.newPacker(mode=rectpack.PackingMode.Offline, pack_algo=rectpack.MaxRectsBssf,
                            sort_algo=rectpack.SORT_AREA, rotation=False)
    for g in order:
        w, h = sprites[g]['img'].size
        pk.add_rect(w + PAD, h + PAD, g)
    pk.add_bin(PAGE, PAGE, count=float('inf'))
    pk.pack()
    pos = {rid: (b, x, y) for b, x, y, w, h, rid in pk.rect_list()}
    npages = 1 + max(v[0] for v in pos.values())
    pages = [Image.new('RGBA', (PAGE, PAGE), (0, 0, 0, 0)) for _ in range(npages)]
    for g, (pg, x, y) in pos.items():
        pages[pg].paste(sprites[g]['img'], (x, y))
    for i, p in enumerate(pages):
        used = p.getbbox() or (0, 0, 1, 1)
        h = min(PAGE, 1 << max(0, math.ceil(math.log2(max(1, used[3])))))
        p.crop((0, 0, PAGE, h)).save(os.path.join(out_assets, 'forest_en_atlas_%d.png' % i), optimize=True)

    o = ['#pragma once', '#include "atlas_types.h"', '#include "forest_atlas.h"',
         '// GENERADO por tools/pack_forest_enemies.py desde los AnimationClip de los enemigos del bosque. No editar a mano.',
         '// Clip -> pistas (un SpriteRenderer cada una: capa y orden de la escena/prefab) -> llaves (tiempo, sprite, desplazamiento',
         '// local del hijo). El sprite de una pista en el tiempo t es la ultima llave con time <= t (-1 = sin sprite).',
         '', 'const int FOREST_EN_ATLAS_PAGES = %d;' % npages, '',
         'struct ForestEnKey { float t; int16_t spr; float dx, dy; };',
         'struct ForestEnTrack { uint16_t key0, nkeys; int16_t order; uint8_t layer; };',
         '// end: evento OnEffectComplete / OnDeathAnimComplete (el objeto se destruye ahi) o la duracion del clip.',
         'struct ForestEnClip { float len, end; uint8_t loop, ntracks; uint16_t track0; };', '']
    o.append('enum ForestEnClipId : uint16_t')
    o.append('{')
    for i, cl in enumerate(clips):
        o.append('    FEN_%s = %d, // %s' % (cl[0], i, cl[1]))
    o.append('    FEN_CLIP_COUNT = %d' % len(clips))
    o.append('};')
    o.append('')
    o.append('const SpriteFrame FOREST_EN_FRAMES[%d] = {' % len(order))
    for g in order:
        pg, x, y = pos[g]
        w, h = sprites[g]['img'].size
        o.append('    {%d, %d, %d, %d, %d, 0, 0},' % (pg, x, y, w, h))
    o.append('};')
    o.append('const ForestSprite FOREST_EN_SPRITES[%d] = {' % len(order))
    for g in order:
        s = sprites[g]
        pg, x, y = pos[g]
        w, h = s['img'].size
        o.append('    {%d, %d, %d, %d, %d, %s, %s}, // %s' % (pg, x, y, w, h, f(s['ox']), f(s['oy']), s['name']))
    o.append('};')
    o.append('const ForestEnKey FOREST_EN_KEYS[%d] = {' % len(keys))
    for t, sid, dx, dy in keys:
        o.append('    {%s, %d, %s, %s},' % (f(t), sid, f(dx), f(dy)))
    o.append('};')
    o.append('const ForestEnTrack FOREST_EN_TRACKS[%d] = {' % len(tracks))
    for k0, n, sort, layer, path in tracks:
        o.append('    {%d, %d, %d, %d}, // %s' % (k0, n, sort, layer, path or '(raiz)'))
    o.append('};')
    o.append('const ForestEnClip FOREST_EN_CLIPS[%d] = {' % len(clips))
    for cname, _cf, ln, end, loop, t0, nt in clips:
        o.append('    {%s, %s, %d, %d, %d}, // %s' % (f(ln), f(end), loop, nt, t0, cname))
    o.append('};')
    open(out_h, 'w').write('\n'.join(o) + '\n')
    print(len(order), 'sprites,', len(clips), 'clips,', len(keys), 'llaves,', npages, 'paginas')


if __name__ == '__main__':
    main(*sys.argv[1:6])
