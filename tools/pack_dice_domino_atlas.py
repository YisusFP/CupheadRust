"""Hojas de Pip and Dot, minijefe del Rey Dado, para PC.

    CUPHEAD_UNITY=<export de Unity>/Assets python tools/pack_dice_domino_atlas.py

Escribe assets/dice_domino_atlas_N.qoi, assets/dice_domino_bg_atlas_N.qoi y shared/dice_domino_atlas.h (`dice_domino_art` y
`dice_domino_bg`). Los clips salen de los .anim, con sus tiempos y sus cuadros en blanco. Los dibujos salen de los bundles
`atlas_*` (el export deja sus .asset sin textura), al tamano original: aqui un pixel es una unidad de la escena.
"""
import re

from PIL import Image

import unity_anim
import unity_bundle
from pack_isle2 import BLANK, ROOT, UNITY, Atlas

BUNDLES = 'dicedominolevel', 'explosion_small', 'mugshots'
PREFIXES = r'(kd_domino|xs_explosion_light)'
CLIPS = 'anim_level_dice_palace_domino_'
# Objetos que se mueven solos (animators `MidGround` y `Foreground`): nombre, clip, ruta, propiedad y eje.
CURVES = [
    ('MidX', 'midground', '', 'position', 0), ('WallX', 'midground', 'Wall', 'position', 0),
    ('WallShadowX', 'midground', 'WallShadow', 'position', 0), ('HydraulicX', 'midground', 'Hydraulic', 'position', 0),
    ('Tube1X', 'midground', 'Hydraulic/HydraulicTube_1', 'position', 0),
    ('Back1X', 'midground', 'Hydraulic/HydraulicBack_1', 'position', 0),
    ('Top1X', 'midground', 'Hydraulic/HydraulicTop_1', 'position', 0),
    ('Tube2X', 'midground', 'Hydraulic/HydraluicTube_2', 'position', 0),
    ('Tile1X', 'foreground', 'Domino1', 'position', 0), ('Tile2Y', 'foreground', 'Domino2', 'position', 1),
    ('Tile3Y', 'foreground', 'Domino3', 'position', 1), ('Tile4X', 'foreground', 'Domino4', 'position', 0),
    ('Tile5Y', 'foreground', 'Domino5', 'position', 1),
    ('TurnLeft', 'foreground', 'GearBig', 'euler', 2), ('TurnRight', 'foreground', 'Wheel', 'euler', 2),
]
# Los demas engranes llevan una de esas dos curvas.
SAME_TURN = {'TurnLeft': ('GearMid', 'BackgroundGears/Gear3', 'BackgroundGears/Gear2_Casing'),
             'TurnRight': ('GearSmall', 'BackgroundGears/Gear4', 'BackgroundGears/Gear2', 'BackgroundGears/Gear1')}


class DominoAtlas(Atlas):
    drawings = {}

    def __init__(self):
        super().__init__('dice_domino', PREFIXES)
        self.blanks = True
        if not self.drawings:
            for name in BUNDLES:
                self.drawings.update(unity_bundle.atlas_drawings(UNITY / 'StreamingAssets/AssetBundles' / f'atlas_{name}'))

    def resolve(self, guid):
        name = super().resolve(guid)
        return name if name in self.drawings else re.sub(r'_\d$', '', name)  # el export repite algunos .asset con `_0`

    def sprite(self, name):
        if name == BLANK:
            return super().sprite(name)
        if name not in self.images:
            img, x, y, _ = self.drawings[name]()
            self.images[name] = dict(name=name, img=img, w=img.width, h=img.height, ox=round(x), oy=round(y))
        return self.images[name]

    def play(self, key, name, path='', loop=None):
        self.clip(key, name, path)
        key, start, count, rate, loops = self.anims.pop()
        self.anims.append((key, start, count, rate, loops if loop is None else loop))

    def still(self, key, name):
        self.add(key, [name])

    def tile(self, key, name, across, down):
        """Un dibujo que se repite: lleva alrededor un pixel de su vecino, para que no asome la junta al filtrar."""
        a = self.sprite(name)
        w, h = a['w'], a['h']
        img = Image.new('RGBA', (w + 2, h + 2))
        for i in (-1, 0, 1) if across else (0,):
            for j in (-1, 0, 1) if down else (0,):
                img.paste(a['img'], (1 + i * w, 1 + j * h))
        self.images[key] = dict(name=key, img=img, w=w + 2, h=h + 2, ox=a['ox'] - 1, oy=a['oy'] - 1, margin=1)
        self.add(key, [key])

    def tables(self):
        """Las curvas como claves de Hermite: segundo, valor y pendientes de entrada y de salida."""
        clips = {n: unity_anim.Clip(UNITY / 'AnimationClip' / f'{CLIPS}{n}.anim') for n in ('midground', 'foreground')}
        keys, first = [], []
        for name, clip, path, kind, axis in CURVES:
            mine = [(k.t, k.v[axis], k.into[axis], k.out[axis]) for k in clips[clip].find(kind, path).keys]
            for other in SAME_TURN.get(name, ()):
                same = clips[clip].find(kind, other).keys
                assert [(k.t, k.v[axis], k.into[axis], k.out[axis]) for k in same] == mine, other
            first.append((len(keys), len(mine)))
            keys += mine
        self.extra += ['struct Key { float t, v, in, out; };', 'struct Track { uint8_t first, count; };',
                       'enum Curve { ' + ', '.join(c[0] for c in CURVES) + ' };',
                       'static constexpr Key keys[] = {',
                       *('    {' + ', '.join(f'{v:.4f}f' for v in k) + '},' for k in keys), '};',
                       'static constexpr Track curves[] = {' + ', '.join(f'{{{a}, {n}}}' for a, n in first) + '};']


def actors():
    a = DominoAtlas()
    a.group('Actors')
    # La pareja, en el orden de `dice_domino::pair`
    for key, name in [('IntroStart', 'intro_start'), ('Intro', 'intro'), ('Idle', 'idle'), ('BirdAttack', 'bird_attack'),
                      ('BallAttack', 'projectile_attack'), ('DeathStart', 'death_start'), ('Death', 'death')]:
        a.play(key, CLIPS + name)
    # El pajaro, en el orden de `dice_domino::bird`
    for key, name in [('BirdLeft', 'left'), ('BirdDropStart', 'drop_start'), ('BirdDrop', 'drop'),
                      ('BirdDropEnd', 'drop_end'), ('BirdRight', 'right')]:
        a.play(key, 'anim_level_domino_boomerang_' + name)
    a.play('BirdDeath', 'anim_level_domino_boomerang_death', 'Death')
    # La bola, en el orden de `dice_domino::ball`, y sus rayas (las mismas en los tres colores)
    for key, letter in [('GemBlue', 'a'), ('GemOrange', 'b'), ('GemPink', 'c')]:
        a.play(key, 'anim_level_domino_gem_spin_' + letter, 'Sprite')
    a.play('GemLines', 'anim_level_domino_gem_spin_a', 'MotionLines')
    # Efectos, en el orden de `dice_domino::fx`
    for letter in 'abc':
        a.play('Hit' + letter.upper(), 'anim_level_domino_gem_hit_' + letter)
    a.play('Blast', 'anim_explosion_small_light', loop=False)
    a.play('Poof', 'anim_level_domino_boomerang_effect', loop=False)
    # Picos y fichas del piso (`RandomSpike.states` y `RandomTile.sprites`)
    for key, letter in [('Top', 'a'), ('Mid', 'b'), ('Btm', 'c')]:
        for n in '12':
            a.play(key + n, f'{CLIPS}spike_floor_{letter}_{n}')
    a.play('MeltStart', CLIPS + 'spike_floor_a_melt_start')
    a.play('Melt', CLIPS + 'spike_floor_a_melt_loop')
    a.add('Dots', [f'kd_domino_indented_dots_{i:04d}' for i in range(1, 7)])
    # Tarjeta de derrota (`_bossPortrait`), a 100 pixeles por unidad
    a.still('Portrait', 'death_card_mugshot_domino')
    a.emit()


def scenery():
    a = DominoAtlas()
    a.group('Scenery')
    # De atras a delante. Capa Background
    a.still('White', 'kd_domino_bg_white_background')
    a.tile('Far', 'kd_domino_bg_dominos_far_loop', False, True)
    a.tile('Mid', 'kd_domino_bg_dominos_mid_loop', True, False)
    a.tile('Close', 'kd_domino_bg_dominos_close_loop', False, True)
    for key, name in [('Cog4', 'gear_004'), ('Cog3', 'gear_003'), ('Casing', 'gear_002_casing'), ('Cog2', 'gear_002'),
                      ('Cog1', 'gear_001'), ('Under', 'floor_undercarriage')]:
        a.still(key, 'kd_domino_mg_' + name)
    a.tile('Teeth', 'kd_domino_mg_floor_teeth_loop', True, False)
    a.tile('Floor', 'kd_domino_mg_floor_loop', True, False)
    for key, name in [('WallShadow', 'floor_wall_shadow'), ('FloorShadow', 'floor_shadow'), ('Back1', 'hydraulic_1_back'),
                      ('Tube1', 'hydraulic_1_tube'), ('Top1', 'hydraulic_1_top'), ('Back2', 'hydraulic_2_back'),
                      ('Tube2', 'hydraulic_2_tube'), ('Top2', 'hydraulic_2_top'), ('Wall', 'wall')]:
        a.still(key, 'kd_domino_mg_' + name)
    a.play('BackWall', CLIPS + 'backwall')
    # Capa Foreground
    for i in (4, 5):
        a.still(f'Tile{i}', f'kd_domino_fg-domino-00{i}')
    for key, name in [('GearSmall', 'gear_small'), ('GearMid', 'gear_med'), ('GearBig', 'gear_big'), ('Wheel', 'wheel')]:
        a.still(key, 'kd_domino_fg_' + name)
    for i in (1, 2, 3):
        a.still(f'Tile{i}', f'kd_domino_fg-domino-00{i}')
    a.still('Vignette', 'kd_domino_vignette')
    a.tables()
    a.emit(bg=True)


def one_header():
    """`Atlas.emit` escribe una cabecera por juego de hojas; el palacio usa una sola por nivel."""
    art, bg = (ROOT / 'shared' / f'dice_domino{part}_atlas.h' for part in ('', '_bg'))
    body = bg.read_text(encoding='utf8').split('#include "atlas_types.h"\n', 1)[1]
    art.write_bytes((art.read_text(encoding='utf8') + body).encode())
    bg.unlink()


if __name__ == '__main__':
    actors()
    scenery()
    one_header()
