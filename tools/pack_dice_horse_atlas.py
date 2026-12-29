"""Hojas de Phear Lap para PC: assets/dice_horse_atlas_*.qoi, assets/dice_horse_bg_atlas_*.qoi y shared/dice_horse_atlas.h.

Uso: python pack_dice_horse_atlas.py     (CUPHEAD_UNITY = Assets del export; PNG2QOI = conversor, por defecto el .exe)

Los sprites viven en SpriteAtlas (el export los trae sin textura): se leen de los bundles, sin reescalar. Los clips salen de
los .anim, con sus cuadros en blanco. La tabla `layers` (todo lo que corre al fondo y al frente) se lee de la escena.
"""
import os
import re
import shutil
import subprocess
import tempfile
from math import floor
from pathlib import Path

import unity_bundle
from atlas_packer import pack_items_multipage
from pack_slime_atlas import eval_pptr, parse_pptr_curves
from unity_extract import UNITY_ASSETS
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
UNITY = Path(UNITY_ASSETS)
SCENE = Path(os.environ.get('DICE_HORSE_SCENE', UNITY / '_CUPHEAD/Scenes/Levels/scene_level_dice_palace_flying_horse.unity'))
BUNDLES = ('diceflyinghorselevel', 'playerplane', 'playerplanedust', 'playerfx', 'player', 'mugshots')
SPRITES = r'kd_horse_|ch_schmup_bomb|ch_shmup_ex_magnet|shmup_|schmup_puff|player_schmup|weaponPshot|weapon'
FLY = 'anim_level_dice_palace_flying_horse_'
WIDE = 2040  # lo mas ancho que cabe en una pagina de 2048 con su margen: lo que pase va en dos mitades


def guids():
    """guid -> nombre de los sprites que usan los clips."""
    out = {}
    for f in os.listdir(UNITY / 'Sprite'):
        if f.endswith('.asset.meta') and re.match(SPRITES, f):
            with (UNITY / 'Sprite' / f).open('rb') as s:
                out[re.search(rb'guid: (\w+)', s.read(256))[1].decode()] = f[:-len('.asset.meta')]
    return out


class Sheet:
    """Un juego de hojas y su namespace en la cabecera."""
    drawings, names = {}, {}

    def __init__(self, stem, space):
        self.stem, self.space = stem, space
        self.items, self.clips, self.images, self.extra = [], [], {}, []

    def drawing(self, name):
        """(imagen, x, y, texeles por unidad); x, y: esquina superior izquierda desde el pivote, hacia abajo, en texeles."""
        return self.drawings[name if name in self.drawings else re.sub(r'_\d$', '', name)]()

    def sprite(self, name):
        if name not in self.images:
            if name is None:
                self.images[name] = dict(name='(vacio)', img=Image.new('RGBA', (1, 1)), w=1, h=1, ox=0, oy=0)
            else:
                img, x, y, _ = self.drawing(name)
                box = img.getchannel('A').getbbox()
                img = img.crop(box)
                # siempre hacia el mismo lado, para que el dibujo no tiemble de un cuadro a otro
                self.images[name] = dict(name=name, img=img, w=img.width, h=img.height, ox=floor(x + box[0] + .25),
                                         oy=floor(y + box[1] + .25))
        return self.images[name]

    def add(self, key, sprites, fps=24.0, loop=False):
        self.clips.append((key, len(self.items), len(sprites), fps, loop))
        self.items += [self.sprite(n) for n in sprites]

    def play(self, key, anim, path=''):
        src = (UNITY / 'AnimationClip' / (anim + '.anim')).read_text(encoding='utf8')
        curves = parse_pptr_curves(src.split('m_PPtrCurves:')[-1].split('  m_SampleRate')[0])
        fps, stop = (float(re.search(k + r': ([\d.]+)', src)[1]) for k in ('m_SampleRate', 'm_StopTime'))
        frames = (eval_pptr(curves[path], i / fps) for i in range(round(stop * fps)))
        self.add(key, [self.names[g] if f else None for f, g in frames], fps, 'm_LoopTime: 1' in src)

    def strip(self, key, name, wraps):
        """Una pieza del decorado, en una o dos mitades. Cada una lleva un texel de lo que sigue (`margin`) para que al
        ampliarla no se vea la union; si se repite, lo que sigue es su otro extremo. Devuelve (x, y, unidades por texel)."""
        img, x, y, ppu = self.drawing(name)
        parts = 2 if img.width > WIDE else 1
        cuts = [img.width * i // parts for i in range(parts + 1)]
        long = Image.new('RGBA', (img.width + 2, img.height))
        long.paste(img, (1, 0))
        if wraps:
            long.paste(img.crop((img.width - 1, 0, img.width, img.height)), (0, 0))
            long.paste(img.crop((0, 0, 1, img.height)), (img.width + 1, 0))
        names = []
        for i in range(parts):
            piece = long.crop((cuts[i], 0, cuts[i + 1] + 2, img.height))
            names.append(f'{name}/{i}')
            self.images[names[-1]] = dict(name=names[-1], img=piece, w=piece.width, h=piece.height, ox=0, oy=0, margin=1)
        self.add(key, names, 1.0)
        return x / ppu, -y / ppu, 1 / ppu

    def save(self, folder):
        """Las paginas como PNG en `folder`; devuelve su trozo de la cabecera."""
        pages = pack_items_multipage(self.items, 2048)
        assert len(pages) <= 64, len(pages)
        for i, page in enumerate(pages):
            page.save(folder / f'{self.stem}_{i}.png', compress_level=1)
        where = {a['name']: a for a in self.items if 'page' in a}
        lines = [f'namespace {self.space}', '{', f'constexpr int pages = {len(pages)};',
                 'enum Clip { ' + ', '.join(c[0] for c in self.clips) + ' };', 'static constexpr SpriteAnimDef clips[] = {']
        lines += [f'    {{{first}, {count}, {fps:.5f}f, {str(loop).lower()}}}, // {key}'
                  for key, first, count, fps, loop in self.clips]
        lines += ['};', 'static constexpr SpriteFrame frames[] = {']
        for a in self.items:
            at, m = where[a['name']], a.get('margin', 0)
            lines.append(f"    {{ {at['page']}, {at['ax'] + m}, {at['ay']}, {a['w'] - 2 * m}, {a['h']}, {a['ox']}, {a['oy']} }},"
                         f" // {a['name']}")
        print(self.stem, len(where), 'sprites', len(pages), 'hojas')
        return lines + ['};', *self.extra, '}']


def airplane(a):
    """Lo que `render_plane.h` pide para el avion y no esta en las hojas de Hilda."""
    for key, name, path in [
            ('PuffA', 'puff_a', ''), ('PuffB', 'puff_b', ''), ('PuffC', 'puff_c', ''), ('ShrinkFx', 'shrink_effect_a', ''),
            ('Magnet', 'weapon_bomb_ex_a', 'Cuphead'), ('MagnetZap', 'weapon_bomb_ex_a', 'Zap'),
            ('MagnetPop', 'weapon_bomb_ex_die_a', 'Cuphead'),
            *[('MagnetTrail' + x.upper(), 'weapon_bomb_ex_trail_' + x, '') for x in 'abcdef'],
            ('ExSpark', 'weapon_peashot_ex_spark', ''), ('SmallDeathA', 'weapon_peashot_shrunk_death_a', ''),
            ('SmallDeathB', 'weapon_peashot_shrunk_death_b', '')]:
        a.play(key, 'anim_player_plane_' + name, path)
    a.play('GrowFx', 'anim_plane_player_grow_effect_a')
    a.play('Bomb', 'anim_weapon_bomb_cuphead')
    a.play('BombBlast', 'anim_weapon_bomb_explosion')
    a.play('BombDust', 'anim_weapon_bomb_explosion', 'Bottom')
    a.add('HitDust', [f'plane_hit_fx_{i:04}' for i in range(1, 12)])
    a.add('HitSpark', [f'plane_hit_fx_b_{i:04}' for i in range(1, 10)])
    a.add('ParrySpark', [f'cuphead_slap_spark_{i:04}' for i in range(1, 10)])


def actors():
    a = Sheet('dice_horse_atlas', 'dice_horse_art')
    # El caballo. En la entrada el dibujo va en su hijo `Top`; el cuerpo solo trae tres cuadros y luego nada.
    for key, name, path in [('Hidden', 'intro_start', ''), ('Intro', 'intro', 'Top'), ('IntroBody', 'intro', ''),
                            ('Idle', 'idle', ''), ('Attack', 'attack', ''), ('Death', 'death', '')]:
        a.play(key, FLY + 'horse_' + name, path)
    a.play('Gift', FLY + 'present_idle')
    a.play('GiftBurst', FLY + 'present_death')
    for key, name in [('ShoeA', 'a'), ('ShoeB', 'b'), ('ShoePinkA', 'pink_a'), ('ShoePinkB', 'pink_b')]:
        a.play(key, FLY + 'horseshoe_' + name)
    for key, name in [('RunA', 'minihorse_a'), ('RunB', 'minihorse_b'), ('CaddyA', 'caddy_a'), ('CaddyB', 'caddy_b'),
                      ('CaddyC', 'caddy_c'), ('Cloaked', 'cloaked_run'), ('Crouch', 'cloaked_attack_start'),
                      ('Leap', 'cloaked_attack_end'), ('LeapLoop', 'cloaked_attack_loop')]:
        a.play(key, FLY + name)
    a.play('Spring', FLY + 'cloaked_attack_end', 'Spring')
    airplane(a)
    a.add('Portrait', ['death_card_mugshot_skeletonhorse'])
    return a


def scene_layers():
    """Los sprites de `Level/Background` y `Level/Foreground`: posicion, orden y `ScrollingSprite`."""
    text = SCENE.read_text(encoding='utf8')
    docs = {m[2]: (m[1], m[3]) for m in re.finditer(r'^--- !u!(\d+) &(\d+)\n(.*?)(?=^--- |\Z)', text, re.S | re.M)}

    def num(body, key):
        return float(re.search(rf'^  {key}: (\S+)', body, re.M)[1])

    def ref(body, key):
        return re.search(rf'{key}: \{{fileID: (\d+)', body)[1]
    names = {k: re.search(r'm_Name: (.*)', b)[1].strip() for k, (c, b) in docs.items() if c == '1'}
    place, move, look = {}, {}, {}
    for k, (cls, body) in docs.items():
        if cls == '4':
            pos = [float(v) for v in re.search(r'm_LocalPosition: \{x: (\S+), y: (\S+), z', body).groups()]
            scale = float(re.search(r'm_LocalScale: \{x: (\S+), y', body)[1])
            place[ref(body, 'm_GameObject')] = (k, ref(body, 'm_Father'), *pos, scale, num(body, 'm_RootOrder'))
        elif cls == '114' and re.search(r'^  negativeDirection:', body, re.M):
            move[ref(body, 'm_GameObject')] = {n: num(body, n) for n in ('negativeDirection', 'speed', 'offset', 'count')}
        elif cls == '212':
            look[ref(body, 'm_GameObject')] = num(body, 'm_SortingOrder')
    owner = {v[0]: g for g, v in place.items()}
    out = []
    for g, order in look.items():
        up = owner.get(place[g][1])
        root = up if names.get(up) in ('Background', 'Foreground') else owner.get(place.get(up, (0, ''))[1])
        if names.get(root) in ('Background', 'Foreground'):
            out.append(dict(name=re.sub(r' \(\d+\)$', '', names[g]), front=names[root] == 'Foreground', order=order,
                            place=place[g], root=place[root], move=move.get(g), up=None if up == root else up,
                            up_place=place.get(up), up_move=move.get(up), up_name=names.get(up, '')))
    return out


def scenery():
    a = Sheet('dice_horse_bg_atlas', 'dice_horse_bg')
    rows, made = [], {}
    # Las farolas del fondo no se ven nunca: `DicePalaceFlyingHorseLevelLights` lleva `size` en -3000 y en su segundo
    # cuadro las manda a x = -2360, donde se quedan. Su luz va con ellas.
    pieces = [p for p in scene_layers() if '_far_lamp' not in p['name']]
    # A igual orden Unity no fija cual va delante: primero lo lento (lejos) y luego lo rapido.
    for p in sorted(pieces, key=lambda p: (p['front'], p['order'], (p['move'] or p['up_move'] or dict(speed=9e9))['speed'],
                                           p['place'][5])):
        move = p['move'] or p['up_move'] or dict(speed=0, offset=0, negativeDirection=0)
        if p['name'] not in made:
            key = ''.join(w.capitalize() for w in re.split(r'[_-]', p['name'].replace('kd_horse_bg_', '')))
            made[p['name']] = key, a.strip(key, p['name'], p['move'] is not None and move['offset'] == 0)
        key, (left, top, unit) = made[p['name']]
        _, _, x, y, scale, _ = p['place']
        start, extra = (x, 0) if p['move'] or not p['up'] else (p['up_place'][2], x)
        if p['up']:
            y += p['up_place'][3]
        sprite = p['name'] if p['move'] else p['up_name'] if p['up'] else None
        size = 0
        if move['speed']:  # `sprite.bounds.size.x - offset` del que se mueve
            sprite = re.sub(r' \(\d+\)$', '', sprite)
            size = RECTS[sprite] / a.drawing(sprite)[3] - move['offset']
        way = 1 if move['negativeDirection'] else -1
        rows.append(f"    {{{key}, {str(p['front']).lower()}, {str(p['move'] is not None).lower()}, {start:.3f}f, "
                    f"{p['root'][2] + extra:.3f}f, {p['root'][3] + y:.3f}f, {left:.3f}f, {top:.3f}f, {unit:.6f}f, {scale:.5f}f, "
                    f"{size:.3f}f, {way * move['speed']:.0f}.f}}, // {p['order']:.0f}")
    a.extra = ['// `ScrollingSprite`: el objeto corre desde `start` y al recorrer `size` vuelve atras; `twice` = con una copia a cada',
               '// lado. `x`, `y`: su padre. `left`, `top`: esquina superior izquierda desde el pivote. `unit`: unidades por texel.',
               'struct Layer { uint8_t clip; bool front, twice; float start, x, y, left, top, unit, scale, size, speed; };',
               'static constexpr Layer layers[] = {', *rows, '};']
    return a


def rects(path):
    """Ancho de `m_Rect` de cada sprite de un bundle (el recorte del atlas puede quitarle los bordes vacios)."""
    data = next(v for k, v in unity_bundle.files(path).items() if not k.endswith('.resS'))
    return {v[0].decode(): unity_bundle._floats(v[1])[2] for v in
            (value() for _, cls, value in unity_bundle.objects(data) if cls == 213)}


if __name__ == '__main__':
    folder = UNITY / 'StreamingAssets/AssetBundles'
    for bundle in BUNDLES:
        for name, draw in unity_bundle.atlas_drawings(folder / f'atlas_{bundle}').items():
            Sheet.drawings.setdefault(name, draw)
    RECTS = rects(folder / f'atlas_{BUNDLES[0]}')
    Sheet.names.update(guids())
    with tempfile.TemporaryDirectory() as tmp:
        tmp = Path(tmp)
        header = ['#pragma once', '#include "atlas_types.h"', '// GENERADO por tools/pack_dice_horse_atlas.py']
        for sheet in (actors(), scenery()):
            header += sheet.save(tmp)
        pngs = sorted(map(str, tmp.glob('*.png')))
        subprocess.run([os.environ.get('PNG2QOI', str(ROOT / 'tools/png2qoi.exe')), *pngs], check=True,
                       stdout=subprocess.DEVNULL)
        for png in pngs:
            qoi = Path(png).with_suffix('.qoi')
            shutil.copyfile(qoi, ROOT / 'assets' / qoi.name)
    (ROOT / 'shared/dice_horse_atlas.h').write_text('\n'.join([*header, '']), encoding='utf8', newline='\n')
