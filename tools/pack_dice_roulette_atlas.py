"""Hojas de Pirouletta, minijefe del Rey Dado, para PC: assets/dice_roulette_{,bg_}atlas_N.qoi y shared/dice_roulette_atlas.h.

    CUPHEAD_UNITY=<export>/Assets  [PNG2QOI=<png2qoi>]  python tools/pack_dice_roulette_atlas.py

Los dibujos viven en el SpriteAtlas `DiceRouletteLevel`: el export los trae sin textura y se leen del bundle, a su tamano
original (un texel por unidad). Los clips y el vaiven de las manos del fondo salen de los .anim, sin redondear; un cuadro en
blanco se queda en blanco. `kd_roulette_balls_launch_intro_*` no va: su estado del Animator nunca llega a verse.
"""
import os
import re
import shutil
import subprocess
import tempfile
from math import floor
from pathlib import Path

from PIL import Image

import unity_anim
from atlas_packer import pack_items_multipage
from unity_bundle import atlas_drawings
from unity_extract import UNITY_ASSETS

ROOT = Path(__file__).resolve().parents[1]
UNITY = Path(UNITY_ASSETS)
SPRITES = r'(roulette_|kd_roulette_|pokerchip_platform_)'
WHEEL = 'anim_level_dice_palace_roulette_roulette_'
CHIP = 'anim_level_dice_palace_roulette_chip_'
MARBLE = 'anim_level_dicepalace_roulette_marble_'
SWAY = 'anim_level_dice_palace_roulette_'
PARENT = -22.241, -0.28955  # `Background` de la escena: los .anim del fondo mueven la posicion local


def names():
    """guid -> nombre de los sprites de la escena."""
    out = {}
    for f in os.listdir(UNITY / 'Sprite'):
        if f.endswith('.asset.meta') and re.match(SPRITES, f):
            with (UNITY / 'Sprite' / f).open('rb') as s:
                out[re.search(rb'guid: (\w+)', s.read(256))[1].decode()] = f[:-len('.asset.meta')]
    return out


def number(v):
    """1 -> 1.f, 0.25 -> 0.25f"""
    text = f'{round(float(v), 5):.7g}'
    return text + ('f' if '.' in text or 'e' in text else '.f')


class Sheet:
    """Un juego de hojas y su namespace en la cabecera."""
    drawings, guids = {}, {}

    def __init__(self, stem, space):
        self.stem, self.space = stem, space
        self.items, self.clips, self.images, self.extra = [], [], {}, []

    def sprite(self, name):
        if name not in self.images:
            if name is None:
                self.images[name] = dict(name='(vacio)', img=Image.new('RGBA', (1, 1)), w=1, h=1, ox=0, oy=0, half=None)
            else:
                img, x, y, _ = self.drawings[name]()
                box = img.getchannel('A').getbbox()
                img = img.crop(box)
                # El bundle trae centesimas de ruido: el sitio real cae en pixeles enteros o medios
                x, y = (round(v * 2) / 2 for v in (x, y))
                self.images[name] = dict(name=name, img=img, w=img.width, h=img.height, ox=floor(x) + box[0],
                                         oy=floor(y) + box[1], half=(x - floor(x), y - floor(y)))
        return self.images[name]

    def add(self, key, sprites, fps=24.0, loop=False):
        frames = [self.sprite(n) for n in sprites]
        half = {a['half'] for a in frames if a['half']}
        assert len(half) == 1, (key, half)  # medio pixel del pivote: el mismo en todo el clip
        self.clips.append((key, len(self.items), len(frames), fps, loop, half.pop()))
        self.items += frames

    def play(self, key, anim, path=''):
        clip = unity_anim.Clip(UNITY / 'AnimationClip' / (anim + '.anim'))
        curve = clip.find('sprite', path)
        guids = [unity_anim.value(curve, i / clip.fps)[0] for i in range(round(clip.stop * clip.fps))]
        self.add(key, [self.guids[g] if g else None for g in guids], clip.fps, clip.loop)

    def sway(self, key, anim):
        """Las curvas de Transform de un adorno, en claves de Hermite: x, y, giro y escala."""
        clip = unity_anim.Clip(UNITY / 'AnimationClip' / (anim + '.anim'))
        out = []
        for kind, axis, base in ('position', 0, PARENT[0]), ('position', 1, PARENT[1]), ('euler', 2, 0), ('scale', 0, 0):
            curve = clip.find(kind, '')
            keys = curve.keys if curve else [unity_anim.Key(0, (kind == 'scale',) * 3, (0,) * 3, (0,) * 3)]
            out.append((len(self.keys), len(keys)))
            self.keys += [(k.t, k.v[axis] + base, k.into[axis], k.out[axis]) for k in keys]
        self.sways.append((key, clip.stop, out))

    def save(self, folder):
        """Las paginas como PNG en `folder`; devuelve su trozo de la cabecera."""
        pages = pack_items_multipage(self.items, 2048)
        assert len(pages) <= 64, len(pages)
        for i, page in enumerate(pages):
            page.save(folder / f'{self.stem}_{i}.png', compress_level=1)
        where = {a['name']: a for a in self.items if 'page' in a}
        lines = ['', f'namespace {self.space}', '{', f'constexpr int pages = {len(pages)};',
                 'enum Clip { ' + ', '.join(c[0] for c in self.clips) + ' };', 'static constexpr SpriteAnimDef clips[] = {']
        lines += [f'    {{{first}, {count}, {fps:.5f}f, {str(loop).lower()}}}, // {key}'
                  for key, first, count, fps, loop, _ in self.clips]
        lines += ['};', '// Lo que le falta a `ox`, `oy` de cada clip: el pivote cae a medio pixel si el lienzo es impar.',
                  'static constexpr float half[][2] = {']
        lines += [f'    {{{x}f, {y}f}}, // {key}' for key, *_, (x, y) in self.clips]
        lines += ['};', 'static constexpr SpriteFrame frames[] = {']
        for a in self.items:
            at = where[a['name']]
            lines.append(f"    {{ {at['page']}, {at['ax']}, {at['ay']}, {a['w']}, {a['h']}, {a['ox']}, {a['oy']} }}, // {a['name']}")
        print(self.stem, len(where), 'sprites', len(pages), 'hojas')
        return lines + ['};', *self.extra, '}']


def actors():
    a = Sheet('dice_roulette_atlas', 'dice_roulette_art')
    # La ruleta. `AttackTop` es su hijo `Attack_Top`, que va delante del chorro de canicas
    a.add('Wait', ['roulette_intro_0001'])
    for key, name in [('Intro', 'intro'), ('Travel', 'travel'), ('AttackStart', 'attack_start'), ('AttackLoop', 'attack_loop'),
                      ('AttackEnd', 'attack_end'), ('Death', 'death')]:
        a.play(key, WHEEL + name)
    a.play('AttackTop', WHEEL + 'attack_loop', 'Attack_Top')
    # Fichas: las corridas (`isOffset`) usan `idle_1` y los clips `a`; las otras, `idle_2` y los `b`
    for key, idle, side in ('A', '1', 'a'), ('B', '2', 'b'):
        a.play('Idle' + key, CHIP + 'pink_idle_' + idle)
        a.play('Sheen' + key, CHIP + 'pink_idle_' + idle, 'Sheen')
        a.play('Turn' + key, CHIP + 'transition_' + side, 'NewColor')
        a.play('Open' + key, CHIP + side + '_boil')
    a.play('TurnPink', CHIP + 'transition_a')
    a.play('Sparkles', CHIP + 'pink_sparkle', 'Sparkles')
    # Canicas
    a.play('Launch', MARBLE + 'launch')
    a.play('Fall', MARBLE + 'fall', 'Sprite')
    for side in 'abc':
        a.play('Splash' + side.upper(), MARBLE + 'splash_' + side, 'Sprite')
    a.add('Portrait', ['death_card_mugshot_roulette'])
    return a


def scenery():
    a = Sheet('dice_roulette_bg_atlas', 'dice_roulette_bg')
    for key, name in [('Back', 'bg_background'), ('Ground', 'bg_main_ground'), ('Curtains', 'bg_curtains'),
                      ('Hand1', 'bg_hand_0001'), ('Hand2', 'bg_hand_0002'), ('Hand3', 'bg_hand_0003'),
                      ('Hand4', 'bg_hand_0004'), ('Hand5', 'bg_hand_0005'), ('Chips', 'fg_chips'),
                      ('StripA', 'fg_strip_a'), ('StripB', 'fg_strip_b')]:
        a.add(key, ['roulette_' + name])
    a.keys, a.sways = [], []
    a.sway('SwayBack', SWAY + 'background')
    for n in '12345':
        a.sway('SwayHand' + n, SWAY + 'hand_' + n)
    a.extra = ['// Vaiven de los adornos (mundo): claves de Hermite con segundo, valor y las dos tangentes.',
               'struct Key { float t, v, into, out; };', 'static constexpr Key keys[] = {']
    a.extra += ['    {' + ', '.join(map(number, k)) + '},' for k in a.keys]
    a.extra += ['};', '// Curvas de x, y, giro y escala: primera clave y cuantas.',
                'struct Sway { float len; uint8_t curve[4][2]; };', 'enum SwayId { ' + ', '.join(s[0] for s in a.sways) + ' };',
                'static constexpr Sway sways[] = {']
    a.extra += [f'    {{{number(stop)}, {{' + ', '.join(f'{{{i}, {n}}}' for i, n in curves) + f'}}}}, // {key}'
                for key, stop, curves in a.sways]
    a.extra += ['};']
    return a


if __name__ == '__main__':
    bundles = UNITY / 'StreamingAssets/AssetBundles'
    for bundle in ('atlas_diceroulettelevel', 'atlas_mugshots'):
        Sheet.drawings.update(atlas_drawings(bundles / bundle))
    Sheet.guids.update(names())
    with tempfile.TemporaryDirectory() as tmp:
        tmp = Path(tmp)
        header = ['#pragma once', '#include "atlas_types.h"', '// GENERADO por tools/pack_dice_roulette_atlas.py']
        for sheet in (actors(), scenery()):
            header += sheet.save(tmp)
        pngs = sorted(map(str, tmp.glob('*.png')))
        subprocess.run([os.environ.get('PNG2QOI', str(ROOT / 'tools/png2qoi.exe')), *pngs], check=True,
                       stdout=subprocess.DEVNULL)
        total = 0
        for png in pngs:
            qoi = Path(png).with_suffix('.qoi')
            total += shutil.copyfile(qoi, ROOT / 'assets' / qoi.name).stat().st_size
        for sheet in ('dice_roulette_atlas', 'dice_roulette_bg_atlas'):
            extra = ROOT / 'assets' / f'{sheet}_{len(list(tmp.glob(sheet + "_*.png")))}.qoi'
            if extra.exists():
                print('OJO: borra', extra.name, 'y las que sigan: son de una version anterior')
        print(f'{total / 1e6:.1f} MB en assets/')
    (ROOT / 'shared/dice_roulette_atlas.h').write_text('\n'.join([*header, '']), encoding='utf8', newline='\n')
