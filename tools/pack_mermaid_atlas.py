"""Atlas de Cala Maria para PC (assets/mermaid_atlas_*.qoi por fase y assets/mermaid_bg_atlas_*.qoi).

Los clips salen de los .anim (tiempos, pistas hijas y cuadros en blanco tal cual); el fondo, de los prefabs que
sueltan los `ScrollingSpriteSpawner` y de las piezas del `ScrollingCoral` de la escena. Uso:
`python tools/pack_mermaid_atlas.py` (CUPHEAD_UNITY cambia la carpeta Assets del export; PNG2QOI el conversor).
"""
import re

from PIL import Image

from mermaid_bg import background
from pack_isle2 import BLANK, Atlas
from unity_extract import load_sprite

PREFIXES = (r'(mermaid_|merdusa_|turtle_|tall_eel|seahorse_|pufferfish_|mm_back_water|mm_front_water|'
            r'ch_schmup_bomb|shmup_|weaponPshot|death_card_mugshot_|ch_shmup_ex_magnet|schmup_puff|player_|stoned_effects|plane_hit_fx|cuphead_slap)')
# Sprites que en pantalla miden mas que su textura: se guardan como vienen y `clip_scale` los amplia.
NATIVE = r'mermaid_bg_clouds_'
# El rayo petrificante es un resplandor enorme y difuso: a media resolucion.
HALF = r'merdusa_eyebeam_'
PAGE_LIMIT = 2040  # ancho que aun cabe en una pagina de 2048 con su margen


class MermaidAtlas(Atlas):
    def sprite(self, name):
        native = re.match(NATIVE, name)
        if name == BLANK or name in self.images or not (native or re.match(HALF, name)):
            return super().sprite(name)
        if len(self.sheets) > 12:
            self.sheets.clear()
        img, x0, x1, _, y1 = load_sprite(name, self.textures, self.sheets, 1.0, not native)
        if not native or img.width > PAGE_LIMIT:
            width = min(img.width // (1 if native else 2), PAGE_LIMIT)
            img = img.resize((width, round(img.height * width / img.width)), Image.Resampling.LANCZOS)
        ratio = img.width / (x1 - x0)
        self.images[name] = dict(name=name, img=img, w=img.width, h=img.height, ox=round(x0 * ratio),
                                 oy=-round(y1 * ratio), scale=1 / ratio)
        return self.images[name]

    def emit_scaled(self, bg=False):
        # el primer cuadro de un clip puede estar en blanco: manda el mas ampliado
        scales = [max(f.get('scale', 1.0) for f in self.items[start:start + count])
                  for _, start, count, *_ in self.anims]
        self.extra.append('static constexpr float clip_scale[] = {' +
                          ', '.join(f'{s:.5f}f' for s in scales) + '};')
        self.emit(bg)


def megasplash(a):
    '''Las dos salpicaduras grandes: capas de atras (Default) y de adelante (Effects) en el mismo reloj.'''
    for size, pieces in [('Large', 3), ('Medium', 2)]:
        for side in ('Bottom', 'Top'):
            for n in range(1, pieces + 1):
                a.clip(f'{size}{side}{n}', f'anim_level_flying_mermaid_megasplash_{size.lower()}', f'Megasplash{side}{n}')


def airplane(a):
    '''Lo que `render_plane.h` pide para el avion (humo, golpes y bombas) y la petrificacion.'''
    a.clips('anim_player_plane_', [
        ('PuffA', 'puff_a'), ('PuffB', 'puff_b'), ('PuffC', 'puff_c'), ('ShrinkFx', 'shrink_effect_a'),
        ('Magnet', 'weapon_bomb_ex_a', 'Cuphead'), ('MagnetZap', 'weapon_bomb_ex_a', 'Zap'),
        ('MagnetPop', 'weapon_bomb_ex_die_a', 'Cuphead'),
        *[('MagnetTrail' + x.upper(), 'weapon_bomb_ex_trail_' + x) for x in 'abcdef'],
    ])
    a.clips('anim_weapon_bomb_', [('Bomb', 'cuphead'), ('BombBlast', 'explosion', ''),
                                   ('BombDust', 'explosion', 'Bottom')])
    a.clips('anim_player_plane_weapon_peashot_', [
        ('ExSpark', 'ex_spark'), ('SmallDeathA', 'shrunk_death_a'), ('SmallDeathB', 'shrunk_death_b')])
    a.clip('GrowFx', 'anim_plane_player_grow_effect_a')
    a.add('HitDust', [f'plane_hit_fx_{i:04}' for i in range(1, 12)], 24)
    a.add('HitSpark', [f'plane_hit_fx_b_{i:04}' for i in range(1, 10)], 24)
    a.add('ParrySpark', [f'cuphead_slap_spark_{i:04}' for i in range(1, 10)], 24)
    for who in ('Cuphead', 'Mugman'):
        a.clip('Stone' + who, 'anim_player_plane_stone_idle', who)
        # `Shake` encadena A, B, C, B, B: un cuadro cada uno
        short = {'Cuphead': 'ch', 'Mugman': 'mm'}[who]
        a.add('Shake' + who, [f'player_{short}_stone_plane_shake_{i:04}' for i in (1, 2, 3, 2, 2)], 24, False)
        a.add('Crack' + who, [f'player_{short}_stone_plane_breakout_{i:04}' for i in (1, 2)], 24, False)
    a.clips('anim_effect_plane_player_', [
        ('StoneFlash', 'stone_flash'), ('StonePoofA', 'stone_poof_a'), ('StonePoofB', 'stone_poof_b'),
        ('StonePoofC', 'stone_poof_c'), ('StoneBreak', 'ch_stone_breakout', ''), ('StoneBreakTop', 'ch_stone_breakout', 'Top')])


def portraits(a):
    '''Tarjeta de derrota (`FlyingMermaidLevel.BossPortrait`: la sirena y la Medusacabeza), a 100 pixeles por unidad.'''
    faces = ['death_card_mugshot_mermaid1', 'death_card_mugshot_merdusa2']
    for name in faces:
        img, x, _, _, top = load_sprite(name, a.textures, a.sheets, 100)
        a.images[name] = dict(name=name, img=img, w=img.width, h=img.height, ox=round(x * 100), oy=-round(top * 100),
                              scale=1.0)
    a.add('Portrait', faces)


def actors():
    a = MermaidAtlas('mermaid', PREFIXES)
    a.blanks = True

    def clip(key, name, path=''):
        a.clip(key, 'anim_level_flying_mermaid_' + name, path)

    a.group('Always')
    for key, name in [('SplashSmallA', 'splash_small_a'), ('SplashSmallB', 'splash_small_b'),
                      ('SplashMediumA', 'splash_medium_a'), ('SplashMediumB', 'splash_medium_b'),
                      ('HipSplashL', 'hip_splash_left'), ('HipSplashR', 'hip_splash_right')]:
        clip(key, name)
    clip('Wake', 'merdusa_water', 'Mermaid_Water')
    megasplash(a)
    airplane(a)
    portraits(a)

    a.group('Queen')
    for key, name in [('Intro', 'intro'), ('Idle', 'idle'), ('YellStart', 'yell_start'),
                      ('AnticipationLoop', 'yell_anticipation_loop'), ('AnticipationEnd', 'yell_anticipation_end'),
                      ('YellAttack', 'yell_attack'), ('YellBack', 'yell_back'), ('YellEnd', 'yell_end'),
                      ('SummonStart', 'summon_start'), ('SummonLoop', 'summon_loop'), ('SummonEnd', 'summon_end'),
                      ('Tuckdown', 'tuckdown_start'), ('TuckdownLoop', 'tuckdown_loop'), ('Transform', 'transform')]:
        clip(key, 'mermaid_' + name)
    clip('YellTop', 'mermaid_yell_attack', 'Overlay')
    clip('Blink', 'mermaid_idle', 'BlinkOverlay')
    for side in ('Left', 'Right'):
        clip('Transform' + side, 'mermaid_transform', side + '_Eel')
        clip('Sink' + side, 'mermaid_eel_sink', side + '_Eel')
    # pez que sostiene: uno delante y, para algunos cuadros, otra capa por encima de las manos
    for fish, track in [('Spread', 'SpreadshotFish'), ('Homer', 'HomerFish')]:
        for key, name in [('Idle', 'fish_idle'), ('Start', 'fish_attack_start'), ('Attack', 'fish_attack'),
                          ('Repeat', 'fish_attack_repeat'), ('LaunchLoop', 'fish_launch_loop'),
                          ('Launch', 'fish_launch')]:
            clip(fish + key, 'mermaid_' + name, track)
        clip(fish + 'LoopTop', 'mermaid_fish_launch_loop', track + 'Overlay')
        clip(fish + 'LaunchTop', 'mermaid_fish_launch', track + 'Overlay')
    clip('FishBody', 'mermaid_fish_launch')
    clip('SpitFx', 'fish_spit_A', 'Sprite')

    clip('YellWave', 'yell_fx', 'Sprite')
    for letter in 'ABC':
        a.clip('Ghost' + letter, f'anim_mermaid_ghost_{letter}_attack', '')
        a.clip('GhostFly' + letter, f'anim_mermaid_ghost_{letter}_idle', '')
        a.clip('GhostTurn' + letter, f'anim_mermaid_ghost_{letter}_trans', '')
    a.clip('GhostTail', 'anim_mermaid_ghost_tail_idle', 'Tail')
    for letter in 'AB':
        clip('Spread' + letter, 'fish_spread_' + letter, 'Sprite')
        clip('SpreadPink' + letter, 'fish_spread_pink_' + letter, 'Sprite')
        clip('SpreadFx' + letter, 'fish_spread_fx_' + letter)
    clip('HomerSlow', 'fish_homer_slow', 'Sprite')
    clip('HomerTurn', 'fish_homer_transition', 'Sprite')
    clip('HomerFast', 'fish_homer_fast', 'Sprite')
    clip('HomerSpark', 'fish_homer_transition', 'Sparks')
    clip('JumpSpread', 'fish_a')
    clip('JumpHomer', 'fish_c')

    for key, name in [('SeaIntro', 'seahorse_intro'), ('SeaIntroLoop', 'seahorse_intro_loop'),
                      ('SeaSpitStart', 'seahorse_spit_start'), ('SeaSpit', 'seahorse_spit'),
                      ('SeaDeath', 'seahorse_death'), ('SeaDeathFx', 'seahorse_death_fx')]:
        clip(key, name)
    clip('SprayStart', 'seahorse_spit_start', 'FlyingMermaid_Seahorse_Spray')
    clip('Spray', 'seahorse_spit', 'FlyingMermaid_Seahorse_Spray')
    clip('SprayEnd', 'seahorse_spray_death', 'FlyingMermaid_Seahorse_Spray')
    for letter in 'abc':
        clip('SprayHit' + letter.upper(), 'seahorse_spray_fx_' + letter)

    for letter in 'abcd':
        clip('Puffer' + letter.upper(), 'pufferfish_' + letter)
    for letter in 'abcd':
        clip('PufferDie' + letter.upper(), f'pufferfish_{letter}_death')
    clip('PufferPoof', 'pufferfish_deathFX')

    for key, name in [('TurtleIntro', 'turtle_intro'), ('TurtleIntroLoop', 'turtle_intro_loop'),
                      ('TurtleIdle', 'turtle_idle'), ('TurtleShootA', 'turtle_shoot_a'),
                      ('TurtleShootB', 'turtle_shoot_b'), ('TurtleDeath', 'turtle_death'),
                      ('TurtleDeathLoop', 'turtle_death_loop'), ('Cannonball', 'turtle_canonball'),
                      ('CannonBoom', 'turtle_explode_fx')]:
        clip(key, name)
    clip('ShootFxFront', 'turtle_shoot_fx', 'Front')
    clip('ShootFxBack', 'turtle_shoot_fx', 'Back')
    clip('Spiral', 'turtle_spreashot', 'Sprite')
    clip('SpiralFlame', 'turtle_spreashot_flame', 'Flame')

    a.group('Merdusa')
    for key, name in [('MerdusaInit', 'merdusa_init'), ('MerdusaIntro', 'merdusa_intro'),
                      ('MerdusaIdle', 'merdusa_idle'), ('ZapStart', 'merdusa_zap_start'),
                      ('ZapLoop', 'merdusa_zap_loop'), ('ZapEnd', 'merdusa_zap_end'),
                      ('Beam', 'merdusa_lightning_start'), ('MerdusaEasyDeath', 'merdusa_death_loop')]:
        clip(key, name)
    clip('MerdusaBlink', 'merdusa_idle', 'BlinkOverlay')
    clip('BeamBottom', 'merdusa_lightning_start', 'Bottom')
    for key, name in [('EelIntro', 'eel_intro'), ('EelRise', 'eel_intro_loop'), ('EelIdle', 'eel_idle'),
                      ('EelAttack', 'eel_attack_start'), ('EelRecover', 'eel_attack_end'),
                      ('EelLeave', 'eel_leave'), ('EelSink', 'eel_leave_loop'),
                      ('EelSegmentA', 'eel_body_segment_A'), ('EelSegmentB', 'eel_body_segment_B'),
                      ('EelHead', 'eel_head_segment'), ('EelShot', 'eel_projectile'),
                      ('EelShotPink', 'eel_projectile_pink')]:
        clip(key, name)
    clip('EelSpark', 'eel_projectile', 'Spark')
    clip('EelSparkPink', 'eel_projectile_pink', 'Spark')

    a.group('Head')
    for key, name in [('HeadIdle', 'head_idle'), ('HeadSkull', 'head_snake_attack'),
                      ('HeadBlastAttack', 'head_eyewave_attack'), ('HeadBoth', 'head_snake_eyewave'),
                      ('HeadDeath', 'head_death'), ('HeadDeathLoop', 'head_death_loop'),
                      ('Body', 'body'), ('LeftArm', 'left_arm'), ('RightArm', 'right_arm')]:
        clip(key, 'merdusa_' + name)
    clip('Skull', 'bubble_skull')
    clip('SkullPop', 'bubble_skull_pop', 'Pop_Effect')
    clip('SkullDrop', 'bubble_skull_drop')
    for letter in 'abcd':
        clip('Bubble' + letter.upper(), 'bubble_small_' + letter)
    clip('BlastStart', 'head_blast_start')
    clip('Blast', 'head_blast')
    for key, name in [('PillarTopA', 'top_a'), ('PillarTopB', 'top_b'), ('PillarBottom', 'bottom'),
                      ('PillarPlain', 'plain'), ('PillarSingle', 'single')]:
        a.clip(key, 'anim_level_mermaid_pillar_' + name, '')

    a.emit_scaled()


if __name__ == '__main__':
    actors()
    background(MermaidAtlas('mermaid', PREFIXES))
