"""Hojas del Rey Dado para PC, tablero y pelea final: assets/dice_rey_atlas_*.qoi, assets/dice_rey_bg_atlas_*.qoi y
shared/dice_rey_atlas.h.

Uso: python pack_dice_rey_atlas.py     (CUPHEAD_UNITY = Assets del export; PNG2QOI = conversor, por defecto el .exe)

Los sprites viven en el SpriteAtlas `DiceKingMainLevel`: el export los trae sin textura y se leen del bundle, a su tamano
original (un texel por unidad). Los clips salen de los .anim con sus tiempos; un cuadro en blanco se queda en blanco.
No van diamantes, picas ni los corazones de Chalice: el juego sin DLC no los usa.

Las hojas van por grupos (`Group`): platforms/pc/dice_rey_assets.cpp solo tiene cargados los que tocan.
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
SPRITES = r'kd_|kingdice_card_(club|heart)|(one|two|three)_kd_die'
KING = 'anim_dice_palace_main_king_dice_'
DIE = 'anim_dice_palace_main_level_dice_'
SPACES = ['01', '02', '03', '04', '05', '06', '07', '08', '09']
# Hay dos `kd_bg_table`. La de la escena trae pintados SAFE, START, LOW, HIGH y los premios fijos; la otra esta vacia.
TABLE = 'kd_bg_table@d9031af88f148e045beb2e19d6ac650f'


def names():
    """guid -> nombre de los sprites de la escena."""
    out = {}
    for f in os.listdir(UNITY / 'Sprite'):
        if f.endswith('.asset.meta') and re.match(SPRITES, f):
            with (UNITY / 'Sprite' / f).open('rb') as s:
                out[re.search(rb'guid: (\w+)', s.read(256))[1].decode()] = f[:-len('.asset.meta')]
    return out


class Sheet:
    """Un juego de hojas y su namespace en la cabecera."""
    drawings, guids = {}, {}

    def __init__(self, stem, space):
        self.stem, self.space = stem, space
        self.items, self.clips, self.images, self.groups = [], [], {}, []

    def group(self, name):
        """Lo que se agregue desde aqui va en hojas aparte."""
        self.groups.append((name, len(self.clips)))

    def sprite(self, name):
        if name not in self.images:
            if name is None:
                self.images[name] = dict(name='(vacio)', img=Image.new('RGBA', (1, 1)), w=1, h=1, ox=0, oy=0)
            else:
                img, x, y, unit = self.drawings[name]()
                box = img.getchannel('A').getbbox()
                img = img.crop(box)
                # El recorte de Unity cae siempre en el mismo medio pixel: se redondea hacia el mismo lado en todos los
                # cuadros para que el dibujo no tiemble.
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
        # a mitad de cada cuadro: en el borde, el redondeo de Unity puede repetir uno y perder otro
        frames = (eval_pptr(curves[path], (i + .5) / fps) for i in range(round(stop * fps)))
        self.add(key, [self.guids[g] if f else None for f, g in frames], fps, 'm_LoopTime: 1' in src)

    def save(self, folder):
        """Las paginas como PNG en `folder`; devuelve su trozo de la cabecera."""
        groups = self.groups or [('All', 0)]
        ends = [first for _, first in groups[1:]] + [len(self.clips)]
        pages, counts, where, of_clip = [], [], {}, []
        for g, ((_, first), end) in enumerate(zip(groups, ends)):
            of_clip += [g] * (end - first)
            mine = [a for _, at, n, *_ in self.clips[first:end] for a in self.items[at:at + n]]
            fresh = list({a['name']: a for a in mine if a['name'] not in where}.values())
            shared = {a['name'] for a in mine if where.get(a['name'], {}).get('group', 0)}
            assert not shared, shared  # solo el primer grupo, que siempre esta cargado, se comparte
            packed = pack_items_multipage(fresh, 2048)
            for a in fresh:
                where[a['name']] = dict(page=a['page'] + len(pages), ax=a['ax'], ay=a['ay'], group=g)
            pages += packed
            counts.append(len(packed))
        assert len(pages) <= 64, len(pages)
        for i, page in enumerate(pages):
            page.save(folder / f'{self.stem}_{i}.png', compress_level=1)
        lines = [f'namespace {self.space}', '{', f'constexpr int pages = {len(pages)};',
                 'enum Clip { ' + ', '.join(c[0] for c in self.clips) + ' };', 'static constexpr SpriteAnimDef clips[] = {']
        lines += [f'    {{{first}, {count}, {fps:.5f}f, {str(loop).lower()}}}, // {key}'
                  for key, first, count, fps, loop in self.clips]
        lines += ['};', 'static constexpr SpriteFrame frames[] = {']
        for a in self.items:
            at = where[a['name']]
            box = [at['page'], at['ax'], at['ay'], a['w'], a['h'], a['ox'], a['oy']]
            lines.append(f"    {{ {', '.join(map(str, box))} }}, // {a['name']}")
        lines.append('};')
        if self.groups:
            firsts = [sum(counts[:i]) for i in range(len(counts))]
            lines += ['enum Group { ' + ', '.join(g for g, _ in groups) + ', GROUPS };',
                      f'static constexpr int group_first[] = {{{", ".join(map(str, firsts))}}};',
                      f'static constexpr int group_count[] = {{{", ".join(map(str, counts))}}};',
                      f'static constexpr uint8_t clip_group[] = {{{", ".join(map(str, of_clip))}}};']
        print(self.stem, len(where), 'sprites', len(pages), 'hojas', dict(zip((g for g, _ in groups), counts)))
        return lines + ['}']


def actors():
    a = Sheet('dice_rey_atlas', 'dice_rey_art')

    def king(*clips, path=''):
        for key, name in clips:
            a.play(key, KING + name, path)
    # Los brazos y el cuerpo de `KingDice/Body` van aparte, detras; EatMouth es `KingDice/EatScreen`.
    a.group('Always')
    king(('Idle', 'idle'))
    a.play('Marker', 'anim_dice_palace_main_marker')
    a.play('MarkerMove', 'anim_dice_palace_main_marker_move')
    a.add('Portrait', ['death_card_mugshot_KingDice_justface'])
    a.add('Empty', [None])
    a.group('Entry')
    king(('Intro', 'intro'))
    a.group('Board')
    king(('Reveal', 'reveal'), ('Reveal2', 'reveal_2'), ('EagerStart', 'eager_start'), ('EagerLeft', 'eager_left'),
         ('ToRight', 'transLR'), ('EagerRight', 'eager_right'), ('ToLeft', 'transRL'), ('EagerToReveal', 'eager_to_reveal'))
    king(('EagerLeftBody', 'eager_left'), ('ToRightBody', 'transLR'), ('EagerRightBody', 'eager_right'),
         ('ToLeftBody', 'transRL'), ('EagerToRevealBody', 'eager_to_reveal'), path='Body')
    for key, name in [('Spin1', 'one'), ('Spin2', 'two'), ('Spin3', 'three'), ('Back1', 'one_reverse'),
                      ('Back2', 'two_reverse'), ('Back3', 'three_reverse'), ('Choice1', 'choice_one'),
                      ('Choice2', 'choice_two'), ('Choice3', 'choice_three'), ('DieGone', 'death')]:
        a.play(key, DIE + name)
    a.play('Heart', 'anim_dice_palace_main_heart')
    a.group('Swallow')
    king(('Eat', 'eat_screen'), ('EatEnd', 'eat_end'))
    king(('EatMouth', 'eat_screen'), path='EatScreen')
    a.group('Fight')
    king(('AttackLeft', 'attack_left'), ('LoopLeft', 'attack_left_loop'), ('EndLeft', 'attack_left_end'),
         ('AttackRight', 'attack_right'), ('LoopRight', 'attack_right_loop'), ('EndRight', 'attack_right_end'),
         ('Death', 'death'))
    king(('AttackLeftBody', 'attack_left'), ('LoopLeftBody', 'attack_left_loop'), ('AttackRightBody', 'attack_right'),
         ('LoopRightBody', 'attack_right_loop'), path='Body')
    for key, suit in [('Club', 'clubs'), ('Pink', 'hearts')]:
        a.play(key + 'In', 'anim_dice_palace_main_card_intro_' + suit)
        a.play(key + 'Walk', 'anim_dice_palace_main_card_walk_' + suit)
    return a


def scenery():
    a = Sheet('dice_rey_bg_atlas', 'dice_rey_bg')
    for key, name in [('Painting', 'kd_bg_painting'), ('Table', TABLE), ('ChipsLeft', 'kd_fg_chips_left'),
                      ('ChipsRight', 'kd_fg_chips_right'), ('Vignette', 'kd_vignette')]:
        a.add(key, [name])
    # Casillas: un clip por juego y un cuadro por casilla, en el orden de `Space_01`..`Space_09`, `Space_SO` y `Space_FIN`
    a.add('Space', ['kd_gb_space_' + n for n in SPACES] + ['kd_gb_space_start_over', 'kd_gb_space_fin'])
    a.add('Cleared', ['kd_gb_cleared_' + n for n in SPACES] + ['kd_gb_cleared_start_over', 'kd_gb_space_fin_complete'])
    a.add('Odds', ['kd_gb_main_odds_' + n for n in SPACES])
    a.add('SpaceHeart', ['kd_gb_heart_' + n for n in SPACES])
    return a


if __name__ == '__main__':
    bundles = UNITY / 'StreamingAssets/AssetBundles'
    for bundle in ('atlas_dicekingmainlevel', 'atlas_mugshots'):
        Sheet.drawings.update(unity_bundle.atlas_drawings(bundles / bundle))
    Sheet.guids.update(names())
    with tempfile.TemporaryDirectory() as tmp:
        tmp = Path(tmp)
        header = ['#pragma once', '#include "atlas_types.h"', '// GENERADO por tools/pack_dice_rey_atlas.py']
        for sheet in (actors(), scenery()):
            header += sheet.save(tmp)
        pngs = sorted(map(str, tmp.glob('*.png')))
        subprocess.run([os.environ.get('PNG2QOI', str(ROOT / 'tools/png2qoi.exe')), *pngs], check=True,
                       stdout=subprocess.DEVNULL)
        for png in pngs:
            qoi = Path(png).with_suffix('.qoi')
            shutil.copyfile(qoi, ROOT / 'assets' / qoi.name)
    (ROOT / 'shared/dice_rey_atlas.h').write_text('\n'.join([*header, '']), encoding='utf8', newline='\n')
