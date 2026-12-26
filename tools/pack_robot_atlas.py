"""Atlas de Dr. Kahl's Robot para PC (assets/robot_atlas_*.qoi por fase y assets/robot_bg_atlas_*.qoi).

Los clips salen de los .anim (tiempos y cuadros en blanco tal cual). Los sprites van en SpriteAtlas
(`m_RD.texture` vacio en el export), asi que las imagenes se leen con UnityPy de los bundles
`atlas_robotlevel*`, `atlas_explosion_boss_death`, `atlas_mugshots` y los del avion (`atlas_player*`).
Uso: CUPHEAD_UNITY_ROOT=<export>/ExportedProject PNG2QOI=<png2qoi> python3 tools/pack_robot_atlas.py [fondo]
"""
import os
import re
import sys
from pathlib import Path

import unity_extract

_root = os.environ.get('CUPHEAD_UNITY_ROOT')
if _root:
    unity_extract.UNITY_ASSETS = os.path.join(_root, 'Assets')
    unity_extract.SPRITE_DIR = os.path.join(_root, 'Assets', 'Sprite')
    unity_extract.TEX_DIR = os.path.join(_root, 'Assets', 'Texture2D')

import pack_isle2  # noqa: E402
import UnityPy  # noqa: E402
from PIL import Image  # noqa: E402

from pack_isle2 import BLANK, Atlas  # noqa: E402

BUNDLES = ('atlas_robotlevel', 'atlas_robotlevel_hq', 'atlas_explosion_boss_death', 'atlas_playerplane',
           'atlas_playerplanedust', 'atlas_playerfx', 'atlas_player', 'atlas_mugshots')
PREFIXES = (r'((top_|back_)?robot_|inventor_|(low|top)_hatch|(red|blue|pink)_gem|boss_explosion|junkyard_|'
            r'ch_schmup|ch_shmup|shmup_|schmup_puff|player_schmup|plane_hit|cuphead|weapon)')
# Sprites grandes y difusos (haz del laser, nieblas): a media resolucion, `clip_scale` los amplia.
HALF = r'robot_ph1_raygun_beam_\d+|robot_bg_far_fog|robot_fg_fog_[ab]|robot_fg_mauve_fog'


def bundle_sprites():
    folder = Path(unity_extract.UNITY_ASSETS) / 'StreamingAssets' / 'AssetBundles'
    env = UnityPy.load(*[str(folder / name) for name in BUNDLES])
    found = {}
    for obj in env.objects:
        if obj.type.name == 'Sprite':
            found.setdefault(obj.peek_name(), []).append(obj)
    return env, found


ENV, SPRITES = bundle_sprites()


def pick(name):
    """Hay nombres repetidos con otro pivote (`robot_walk_torso_*`): manda el `.asset` al que apunta el .anim."""
    found = [obj.read() for obj in SPRITES[name if name in SPRITES else re.sub(r'_\d$', '', name)]]
    if len(found) == 1:
        return found[0]
    asset = Path(unity_extract.SPRITE_DIR) / (name + '.asset')
    x, y = re.search(r'm_Pivot: \{x: ([-\d.e]+), y: ([-\d.e]+)\}', asset.read_text(encoding='utf8')).groups()
    return min(found, key=lambda s: abs(s.m_Pivot.x - float(x)) + abs(s.m_Pivot.y - float(y)))


class RobotAtlas(Atlas):
    def __init__(self, boss):
        super().__init__(boss, PREFIXES)
        self.blanks = True
        self.half = HALF

    def sprite(self, name):
        """Como `Atlas.sprite`, pero la imagen y el pivote salen del bundle."""
        if name == BLANK or (name not in SPRITES and re.sub(r'_\d$', '', name) not in SPRITES):
            return super().sprite(name)  # los del avion: sprites sueltos del export
        if name not in self.images:
            sprite = pick(name)
            rect, pivot = sprite.m_Rect, sprite.m_Pivot
            data = sprite.m_RD
            if sprite.m_SpriteAtlas and sprite.m_SpriteAtlas.path_id:
                packed = sprite.m_SpriteAtlas.read().m_RenderDataMap
                data = next(value for key, value in packed if key == sprite.m_RenderDataKey)
            area, offset = data.textureRect, data.textureRectOffset
            # las caras de la tarjeta de derrota se dibujan a su tamano en pixeles
            scale = 1.0 if name.startswith('death_card_') else 1.0 / sprite.m_PixelsToUnits
            left = (offset.x - pivot.x * rect.width) * scale
            top = (offset.y + area.height - pivot.y * rect.height) * scale
            if re.fullmatch(self.half, name):
                scale, left, top = scale * 0.5, left * 0.5, top * 0.5
            img = sprite.image.convert('RGBA')
            if scale != 1.0:
                img = img.resize((max(1, round(img.width * scale)), max(1, round(img.height * scale))),
                                 Image.Resampling.LANCZOS)
            self.images[name] = dict(name=name, img=img, w=img.width, h=img.height,
                                     ox=round(left), oy=-round(top))
        return self.images[name]

    def emit_scaled(self, bg=False):
        scales = []
        for _, start, *_ in self.anims:
            scales.append(2.0 if re.fullmatch(HALF, self.items[start]['name']) else 1.0)
        self.extra.append('static constexpr float clip_scale[] = {' +
                          ', '.join(f'{s:.1f}f' for s in scales) + '};')
        self.emit(bg)

    def numbered(self, key, prefix, numbers, fps=24, loop=True):
        self.add(key, [f'{prefix}{n:04d}' for n in numbers], fps, loop)


def actors():
    a = RobotAtlas('robot')

    def clip(key, name, track=0):
        a.clip(key, 'anim_level_robot_' + name, track)

    a.group('Always')  # humo, bombas y el avion
    clip('SmokeA', 'smoke_effect_a')
    clip('SmokeB', 'smoke_effect_b')

    # El avion: lo que no traen los atlas de Hilda (shared/render_plane.h).
    a.clips('anim_player_plane_', [
        ('PuffA', 'puff_a'), ('PuffB', 'puff_b'), ('PuffC', 'puff_c'), ('ShrinkFx', 'shrink_effect_a'),
        ('PlaneMagnet', 'weapon_bomb_ex_a', 'Cuphead'), ('MagnetZap', 'weapon_bomb_ex_a', 'Zap'),
        ('MagnetPop', 'weapon_bomb_ex_die_a', 'Cuphead'),
        *[('MagnetTrail' + x.upper(), 'weapon_bomb_ex_trail_' + x) for x in 'abcdef'],
    ])
    a.clips('anim_player_plane_weapon_peashot_', [
        ('ExSpark', 'ex_spark'), ('SmallDeathA', 'shrunk_death_a'), ('SmallDeathB', 'shrunk_death_b')])
    a.clips('anim_weapon_bomb_', [('PlaneBomb', 'cuphead'), ('Blast', 'explosion', ''), ('BlastDust', 'explosion', 'Bottom')])
    a.add('GrowFx', [f'player_schmup_morph_fx_grow_{i:04}' for i in range(1, 5)], 24)
    a.add('HitDust', [f'plane_hit_fx_{i:04}' for i in range(1, 12)], 24)
    a.add('HitSpark', [f'plane_hit_fx_b_{i:04}' for i in range(1, 10)], 24)
    a.add('ParrySpark', [f'cuphead_slap_spark_{i:04}' for i in range(1, 10)], 24)

    clip('Bomb', 'bomb_bot_idle')  # las bombas tambien salen en la fase 2
    clip('BombBlast', 'bomb_bot_explode')

    a.group('GiantSet')
    clip('BoilA', 'intro_boil_a')
    clip('BoilB', 'intro_boil_b')
    clip('Ignition', 'intro_ignition')
    clip('GumHold', 'intro_gum_hold')
    clip('IntroEnd', 'intro_end')
    clip('Gum', 'intro_gum', 'Gum')
    clip('ManBrow', 'intro_man_eyebrow_raise', 'Pilot')
    clip('ManHide', 'intro_man_hide', 'Pilot')
    clip('WalkWaist', 'walk_waist', 'Body/Waist')
    clip('WalkTorso', 'walk_torso', 'Body/Torso')
    clip('WalkTorsoTop', 'walk_torso', 'Body/Torso/Torso_Top')
    clip('WalkHose', 'walk_hose', 'Body/Hose')
    clip('WalkHead', 'walk_head', 'Body/Head')
    clip('WalkHeadTop', 'walk_head', 'Body/Head/HeadTop')
    for arm, path in (('Fr', 'Body/FrontArm'), ('Bk', 'Body/BackArm')):
        for kind in ('walk', 'trans', 'panic', 'extend', 'slow', 'fast'):
            name = f'walk_{arm.lower()}_arm' if kind == 'walk' else f'{kind}_arms_{arm.lower()}'
            clip(arm + kind.title(), name, path)
    clip('PortIdle', 'porthole_idle', 'Porthole')
    a.numbered('PortClose', 'robot_iris_closing_', range(1, 6), loop=False)
    a.numbered('PortOpen', 'robot_iris_opening_', range(1, 8), loop=False)
    clip('PortDamTop', 'porthole_idle', 'Porthole_Damaged_Layer_A')
    clip('PortDam', 'porthole_idle', 'Porthole_Damaged_Layer_B')
    a.numbered('HatchOpen', 'robot_hatch_open_', range(2, 9), loop=False)
    a.numbered('HatchClose', 'robot_hatch_close_', range(14, 21), loop=False)
    for letter in 'abc':
        clip('Hatch' + letter.upper(), f'hatch_open_{letter}_loop', 'Layer_' + letter.upper())
    clip('HatchDamTop', 'hatch_open_a_loop', 'Layer_A_Damaged')
    clip('HatchDam', 'hatch_open_b_loop', 'Layer_B_Damaged')
    clip('HeadAngry', 'head_angry', 'Body/Head')
    clip('HeadTrans', 'head_trans', 'Body/Head')
    clip('HeadIdle', 'head_cannon_idle', 'Body/Head')
    clip('HeadShoot', 'head_shoot', 'Body/Head')
    clip('HeadDeath', 'head_death')
    clip('CannonSmoke', 'headcannon_effect', 0)
    clip('CannonSmokeBack', 'headcannon_effect', 'Bottom')
    clip('BeamCharge', 'head_raygun_warning_chargeup')
    clip('BeamWarnStart', 'head_raygun_warning_start')
    clip('BeamWarn', 'head_raygun_warning_loop')
    clip('BeamStart', 'head_raygun_beam_start')
    clip('Beam', 'head_raygun_beam_loop', 0)
    clip('BeamFade', 'head_raygun_beam_loop', 'Fade')
    clip('HeartIntro', 'heart_intro')
    clip('Heart', 'heart_loop')
    clip('HeartBreak', 'heartbreak_loop')
    clip('DeathDance', 'death_dance')
    clip('DeathFall', 'death_fall')
    clip('HeliSmall', 'helihead_spin_small')  # la cabeza sale volando por detras mientras el robot se desploma
    a.add('HitTop', ['top_hatch_damage'])  # `damageEffect` del pecho y de la escotilla
    a.add('HitLow', ['low_hatch_damage'])
    clip('Magnet', 'magnet_arms')
    clip('MagnetLines', 'magnet_lines', 'Line_Effect')
    clip('TwistEnter', 'twist_arms_enter')
    clip('TwistExit', 'twist_arms_exit')
    clip('TwistShootA', 'twist_arms_shoot_a')
    clip('TwistShootB', 'twist_arms_shoot_b')
    a.numbered('TwistyShot', 'robot_twisty_arms_bullet_', range(1, 7))
    clip('Bolt', 'bolt_1')
    clip('Nut', 'nut_1')
    clip('Bot', 'rocket_move')
    clip('BotPoof', 'rocket_death_effect')
    for letter in 'abc':
        clip('BotPiece' + letter.upper(), 'rocket_death_piece_' + letter)
    clip('OrbBack', 'orb_idle', 'Bottom')
    clip('OrbTop', 'orb_idle', 'Top')
    clip('OrbPinkBack', 'orb_idle', 'Bottom/BottomPink')
    clip('OrbPinkTop', 'orb_idle', 'Top/TopPink')
    clip('SparkTopIn', 'orb_sparks_start', 'Top/TopSpark')
    clip('SparkBtmIn', 'orb_sparks_start', 'Bottom/BottomSpark')
    clip('SparkTop', 'orb_sparks', 'Top/TopSpark')
    clip('SparkBtm', 'orb_sparks', 'Bottom/BottomSpark')
    clip('OrbLaserIn', 'orb_laser_start', 'Lasers/Laser')
    clip('OrbLaser', 'orb_laser', 'Lasers/Laser')
    clip('OrbLaserB', 'orb_laser', 'Lasers/Laser (1)')
    clip('OrbLaserOut', 'orb_laser_end', 'Lasers/Laser')

    a.group('HeliSet')
    clip('Heli', 'helihead_spin')

    a.group('InventorSet')
    clip('InvIntro', 'inventor_intro_start')
    clip('InvEyeSpin', 'inventor_intro_eye_spin')
    clip('InvPause', 'inventor_intro_pause')
    clip('InvIntroEnd', 'inventor_intro_end')
    clip('InvIdle', 'inventor_idle')
    clip('InvAttack', 'inventor_gem_attack_loop')
    for color in ('red', 'blue'):
        c = color.title()
        clip(c + 'Start', f'inventor_gem_attack_{color}_start')
        clip(c + 'End', f'inventor_gem_attack_{color}_end')
        clip(c + 'Gem', f'inventor_{color}_gem_loop', 'Gem')
        clip(c + 'FxIntro', f'inventor_{color}_gem_fx_intro', 'GemFX')
        clip(c + 'FxLoop', f'inventor_{color}_gem_fx_loop', 'GemFX')
        clip(c + 'FxEnd', 'inventor_blue_gem_fx_death' if color == 'blue' else 'inventor_red_gem_death', 'GemFX')
    clip('ShotRed', 'gem_projectile_red')
    clip('ShotBlue', 'gem_projectile_blue')
    clip('ShotPink', 'gem_projectile_pink')
    clip('InvDeath', 'inventor_death', 0)
    clip('InvDeathGem', 'inventor_death', 'Gem')
    clip('InvDeathLoop', 'inventor_death_loop')
    clip('Wall', 'wall', 0)
    clip('WallFlame', 'wall', 'Flame')
    clip('WallZap', 'wall', 'Zap')
    a.emit_scaled()


# Capas fijas de la escena: (clave, sprite). El orden, posicion y velocidad los pone C++.
SCROLLERS = [
    ('Sky', 'robot_bg_sky_0001'), ('Clouds4', 'robot_bg_clouds_0004'), ('Clouds3', 'robot_bg_clouds_0003'),
    ('Clouds2', 'robot_bg_clouds_0002'), ('Clouds1', 'robot_bg_clouds_0001'), ('Hills', 'robot_bg_hills'),
    ('Fence', 'robot_bg_fence'), ('FarFog', 'robot_bg_far_fog'), ('CraneFront', 'robot_bg_crane_front'),
    ('MauveFog', 'robot_fg_mauve_fog'), ('MidPiles', 'junkyard_mid_piles'), ('FgCrane', 'junkyard_fg_crane_b'),
]
# Capas que `RobotLevelScrollingSprite` llena con un sprite al azar cada tanto.
SPAWNERS = [
    ('FarCity', ['robot_bg_far_city_' + c for c in 'abcd']),
    ('MidCity', ['robot_bg_mid_city_' + c for c in 'abcd']),
    ('CloseCity', ['robot_bg_close_city_' + c for c in 'abcd']),
    ('CraneBack', ['robot_bg_crane_back']),
    ('Junk', ['robot_bg_junk_' + c for c in 'abcdef']),
    ('FgFog', ['robot_fg_fog_a', 'robot_fg_fog_b']),
    ('FgMisc', ['robot_fg_barrels', 'robot_fg_car', 'robot_fg_fence_b', 'robot_fg_fence-crane',
                'robot_fg_mattress', 'robot_fg_fence_a', 'robot_fg_plant_a', 'robot_fg_plant_b']),
]
def scenery():
    # junk_e y close_city pasan de 2048 px de ancho: el fondo usa paginas de 4096.
    pack = pack_isle2.pack_items_multipage
    pack_isle2.pack_items_multipage = lambda items, _size: pack(items, 4096)
    a = RobotAtlas('robot')
    a.group('Scenery')
    for key, name in SCROLLERS:
        a.add(key, [name])
    for key, names in SPAWNERS:
        a.add(key, names)
    # Tarjeta de derrota: una cara por fase (`RobotLevel.BossPortrait`). 100 pixeles por unidad.
    a.add('Portrait', ['death_card_mugshot_' + n for n in ('robot1', 'robot2', 'robot3scientist')])
    a.emit_scaled(bg=True)


if __name__ == '__main__':
    if 'fondo' not in sys.argv:  # `fondo` como argumento: solo el escenario
        actors()
    scenery()
