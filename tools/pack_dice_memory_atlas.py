"""Hojas de Mr. Chimes, minijefe de avion del Rey Dado, para PC.

    CUPHEAD_UNITY=<export de Unity>/Assets python tools/pack_dice_memory_atlas.py

Escribe assets/dice_memory_atlas_N.qoi, assets/dice_memory_bg_atlas_N.qoi y shared/dice_memory_atlas.h (`dice_memory_art` y
`dice_memory_bg`). PNG2QOI cambia el conversor (por defecto, tools/png2qoi.exe).

Los clips salen de los .anim, con sus tiempos y sus cuadros en blanco. Los dibujos salen de los bundles `atlas_*` (el export
deja sus .asset sin textura), al tamano original: aqui un pixel es una unidad de la escena.
"""
import re

import unity_bundle
from pack_isle2 import BLANK, ROOT, UNITY, Atlas

BUNDLES = 'diceflyingmemorylevel', 'playerplane', 'playerfx', 'mugshots'
PREFIXES = r'(kd_monkey|kingdice_monkey|monkey_|placeholder_card|ch_schmup|ch_shmup|schmup_|shmup_|player_schmup|weaponPshot|plane_hit_fx)'
MONKEY = 'anim_level_dice_palace_flying_memory_monkey_'
NOTE = 'anim_level_dice_palace_flying_memory_music_note_'
# En el orden de `dice_memory::boss` (ffi_dice.h); los dos `Open_Attack_Anti` son el mismo .anim.
TOY = [('IntroLoop', 'intro_loop'), ('Intro', 'intro'), ('Closed', 'idle_closed'), ('Shake', 'shake'),
       ('AttackA', 'open_attack_a'), ('AttackB', 'open_attack_b'), ('BraceA', 'open_attack_anti'),
       ('BraceB', 'open_attack_anti'), ('Release', 'open_attack_end'), ('Opening', 'open_start'), ('Open', 'open_loop'),
       ('Closing', 'open_to_close'), ('Death', 'death')]
# `flippedUpCards` del prefab, en el orden de `DicePalaceFlyingMemoryLevelCard.Card`.
FACES = ['cuphead', 'kd_chips', 'kd_flowers', 'mdhr_shield', 'mdhr_spindle', 'mugman']


class MemoryAtlas(Atlas):
    drawings = {}

    def __init__(self):
        super().__init__('dice_memory', PREFIXES)
        self.blanks = True
        if not self.drawings:
            for name in BUNDLES:
                for key, cut in unity_bundle.atlas_drawings(UNITY / 'StreamingAssets/AssetBundles' / f'atlas_{name}').items():
                    self.drawings.setdefault(key, cut)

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

    def still(self, key, name):
        self.add(key, [name])


def airplane(a):
    """Lo que `render_plane.h` pide para el avion: humo, golpes, bombas y chispas. Los mismos clips que Cala Maria, menos el
    destello del parry: las cartas son `ParrySwitch` y su `parrySpark` viene vacio."""
    a.clips('anim_player_plane_', [
        ('PuffA', 'puff_a'), ('PuffB', 'puff_b'), ('PuffC', 'puff_c'), ('ShrinkFx', 'shrink_effect_a'),
        ('Magnet', 'weapon_bomb_ex_a', 'Cuphead'), ('MagnetZap', 'weapon_bomb_ex_a', 'Zap'),
        ('MagnetPop', 'weapon_bomb_ex_die_a', 'Cuphead'),
        *[('MagnetTrail' + x.upper(), 'weapon_bomb_ex_trail_' + x) for x in 'abcdef'],
    ])
    a.clips('anim_weapon_bomb_', [('Bomb', 'cuphead'), ('BombBlast', 'explosion', ''), ('BombDust', 'explosion', 'Bottom')])
    a.clips('anim_player_plane_weapon_peashot_', [
        ('ExSpark', 'ex_spark'), ('SmallDeathA', 'shrunk_death_a'), ('SmallDeathB', 'shrunk_death_b')])
    a.clip('GrowFx', 'anim_plane_player_grow_effect_a')
    a.add('HitDust', [f'plane_hit_fx_{i:04}' for i in range(1, 12)], 24)
    a.add('HitSpark', [f'plane_hit_fx_b_{i:04}' for i in range(1, 10)], 24)


def actors():
    a = MemoryAtlas()
    a.group('Actors')
    for key, name in TOY:
        a.clip(key, MONKEY + name, 'Sprite')
    # La garra: `intro_loop` e `intro` no la animan y se queda con el sprite que trae de la escena
    a.still('ClawIntroLoop', 'monkey_claw_idle_closed_0001')
    a.still('ClawIntro', 'monkey_claw_idle_closed_0001')
    for key, name in TOY[2:]:
        a.clip('Claw' + key, MONKEY + name, 'Sprite/hand')
    a.still('CardBack', 'kingdice_monkey_bg_card_0001')
    a.add('CardFace', ['kingdice_monkey_bg_card_front_' + name for name in FACES])
    a.still('PinkDot', 'placeholder_card_pink_dot')
    for key, name in [('NoteLoop', 'loop'), ('NoteDeath', 'death'), ('NoteBurst', 'explosion')]:
        a.clip(key, NOTE + name, 'Sprite')
    airplane(a)
    # Tarjeta de derrota (`_bossPortrait`), a 100 pixeles por unidad
    a.still('Portrait', 'death_card_mugshot_monkey')
    a.emit()


def scenery():
    a = MemoryAtlas()
    a.group('Scenery')
    for key, name in [('Far', 'far-bg'), ('Glass', 'glass'), ('Box', 'box'), ('Bars', 'bars'), ('CardFrame', 'card_frame'),
                      ('BackPlush', 'back_plush'), ('MidPlush', 'mid_plush'), ('FrontPlush', 'fg_plush')]:
        a.still(key, 'kingdice_monkey_bg_' + name)
    a.emit(bg=True)


def one_header():
    """`Atlas.emit` escribe una cabecera por juego de hojas; el palacio usa una sola por nivel."""
    art, bg = (ROOT / 'shared' / f'dice_memory{part}_atlas.h' for part in ('', '_bg'))
    body = bg.read_text(encoding='utf8').split('#include "atlas_types.h"\n', 1)[1]
    art.write_bytes((art.read_text(encoding='utf8') + body).encode())
    bg.unlink()


if __name__ == '__main__':
    actors()
    scenery()
    one_header()
