"""Hojas de Hopus Pocus, minijefe del Rey Dado, para PC.

    CUPHEAD_UNITY=<export de Unity>/Assets python tools/pack_dice_rabbit_atlas.py

Escribe assets/dice_rabbit_atlas_N.qoi, assets/dice_rabbit_bg_atlas_N.qoi y shared/dice_rabbit_atlas.h (`dice_rabbit_art` y
`dice_rabbit_bg`). Los clips salen de los .anim, con sus tiempos y sus cuadros en blanco. Los dibujos salen de los bundles
`atlas_*` (el export deja sus .asset sin textura), al tamano original: aqui un pixel es una unidad de la escena.
"""
import re
from math import floor

import unity_bundle
from pack_isle2 import BLANK, ROOT, UNITY, Atlas

BUNDLES = 'dicerabbitlevel', 'mugshots'
PREFIXES = r'(kd_bunny|kingdice_rabbit)'
CLIPS = 'anim_level_dice_palace_rabbit_'
PORTRAIT = 'death_card_mugshot_rabbit'


class RabbitAtlas(Atlas):
    drawings = {}

    def __init__(self):
        super().__init__('dice_rabbit', PREFIXES)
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
            # Unity recorta a menos de una decima de pixel de un entero: se va siempre al mismo lado para que el dibujo no
            # tiemble. Solo la tapa cae en el medio pixel (render_dice_rabbit.cpp le suma lo que falta).
            self.images[name] = dict(name=name, img=img, w=img.width, h=img.height, ox=floor(x + .25), oy=floor(y + .25))
        return self.images[name]

    def play(self, key, name, path=''):
        self.clip(key, CLIPS + name, path)


def actors():
    a = RabbitAtlas()
    a.group('Actors')
    # El conejo, en el orden de `dice_rabbit::boss`
    for key, name in [('Intro', 'intro'), ('IntroContinue', 'intro_continue'), ('IdleStart', 'idle_start'), ('Idle', 'idle'),
                      ('AttackStart', 'attack_start'), ('Attack', 'attack'), ('AttackEnd', 'attack_end'), ('Death', 'death')]:
        a.play(key, name)
    # La mano suelta de la presentacion (`Rabbit/HandSolo`) y la chistera por detras y por delante (`Bottom` y `Top`)
    a.play('HandContinue', 'intro_continue', 'HandSolo')
    a.play('HandIdle', 'idle_start', 'HandSolo')
    a.play('HatBack', 'intro_hat', 'Bottom')
    a.play('HatFront', 'intro_hat', 'Top')
    a.play('Platform', 'platform')
    a.play('OrbBlue', 'skull_orb_blue')
    a.play('OrbGold', 'skull_orb_gold')
    a.play('Dust', 'skull_dust')
    # Las cartas, en el orden de `SetSuit` y la rosa al final: temblando y volando
    for key, name in [('Spade', 'spades'), ('Clover', 'clover'), ('Diamond', 'diamond'), ('Heart', 'heart')]:
        a.play(key, 'bubbles_' + name)
        a.play(key + 'Fly', f'bubbles_{name}_attack')
    a.add('Portrait', [PORTRAIT])  # `_bossPortrait`
    a.emit()


def scenery():
    a = RabbitAtlas()
    a.group('Scenery')
    # De atras a delante. Capa Background
    for key, name in [('Back', 'bg'), ('Fog', 'bg_fog_loop'), ('Rose', 'bg_rose'), ('Cards', 'bg_cards'), ('Roses', 'bg_roses'),
                      ('Ground', 'bg_ground_a'), ('Banners', 'bg_banners'), ('Yellow', 'bg_yellow_spotlight'),
                      ('Blue', 'bg_blue_spotlight'),
                      # Capa Foreground
                      ('Skull', 'bg_ground_b'), ('Flowers', 'fg_flowers'), ('Mist', 'fg_fog')]:
        a.add(key, ['bunny_' + name])
    a.emit(bg=True)


def one_header():
    """`Atlas.emit` escribe una cabecera por juego de hojas; el palacio usa una sola por nivel."""
    art, bg = (ROOT / 'shared' / f'dice_rabbit{part}_atlas.h' for part in ('', '_bg'))
    body = bg.read_text(encoding='utf8').split('#include "atlas_types.h"\n', 1)[1]
    art.write_bytes((art.read_text(encoding='utf8') + body).encode())
    bg.unlink()


if __name__ == '__main__':
    actors()
    scenery()
    one_header()
