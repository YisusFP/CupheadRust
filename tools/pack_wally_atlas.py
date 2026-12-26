"""Wally Warbles: una pista por cada SpriteRenderer de scene_level_flying_bird, y sus prefabs.

Los clips del cuco se llaman como `anim::Clip` del core mas la capa (`IdleHead`, `IdleHouse`...), para que
render_wally_boss.h los encuentre por el numero que da la vista.
"""
import numpy as np
from PIL import Image
from pack_isle2 import Atlas, load_sprite

a = Atlas('wally', r'bird|egg|flappy|stretcher|garbage|pink_|ch_schmup|shmup_|schmup_puff|blimp_enemy_bullet|'
          r'player_schmup|plane_hit|cuphead')
a.blanks = True

HOUSE = [('IntroLoop', 'intro_loop'), ('Intro', 'intro'), ('Idle', 'idle'), ('Blink', 'idle_blink'), ('Spit', 'spit'),
         ('Lasers', 'lasers_in'), ('Whistle', 'steamwhistle'), ('Pant', 'feathers_hesitate'),
         ('PantOut', 'feathers_hesitate_end')]
for key, clip in HOUSE:
    for layer in ('Feet', 'House', 'Head'):
        a.clip(key + layer, 'anim_level_flying_bird_bird_' + clip, layer)
a.clips('anim_level_flying_bird_bird_', [
    ('IntroLoopTop', 'intro_loop', 'Top'), ('SpitTop', 'spit', 'Top'),
    ('FeathersInHead', 'feathers_start', 'Head'), ('FeathersHead', 'feathers_loop', 'Head'),
    ('FeathersOutHead', 'feathers_end', 'Head'), ('Death', 'death', 'Death'),
    *[('Death' + part, 'death', 'Death/' + part) for part in ('Left', 'Bottom', 'Back', 'Top', 'Front', 'Right')],
])
a.clips('anim_level_flying_bird_stretcher_', [
    ('BedIdleHead', 'idle', 'Head'), ('BedNineHead', 'idle_nine', 'Head'), ('BedMiddleHead', 'idle_middle', 'Head'),
    ('BedEndHead', 'idle_end', 'Head'), ('DumpInHead', 'garbage_start', 'Head'), ('DumpHead', 'garbage', 'Head'),
    ('DumpTop', 'garbage', 'Top'), ('DumpPostHead', 'garbage_postshoot', 'Head'),
    ('DumpPostTop', 'garbage_postshoot', 'Top'), ('DumpOutHead', 'garbage_end', 'Head'),
    ('HeartInHead', 'regurgitate_start', 'Head'), ('HeartLoopHead', 'regurgitate_loop', 'Head'),
    ('HeartLoopTop', 'regurgitate_loop', 'Top'), ('HeartOutHead', 'regurgitate_end', 'Head'),
    ('BedDeathHead', 'death', 'Head'), ('Salt', 'death', 'Salt'), ('Pepper', 'death', 'Pepper'),
    ('NurseLThrow', 'nurse_a_attack'), ('NurseRThrow', 'nurse_b_attack'),
])
# Idle_1, Idle_2 e Idle_3 corren uno tras otro.
for key, letter in (('NurseL', 'a'), ('NurseR', 'b')):
    a.add(key, [f'bird_{letter}_idle_{i:04}' for i in range(1, 17)], 24)

a.clips('anim_level_flying_bird_', [
    ('NurseSpit', 'pill_spit_fx'), ('HeartSpit', 'spit_fx'),
    ('Heart', 'heart_idle'), ('Mouth', 'heart_mouth_idle'), ('MouthAttack', 'heart_mouth_attack'),
    ('Son', 'small_bird_idle'), ('SonTurn', 'small_bird_turn'), ('SonShoot', 'small_bird_shoot'),
    ('SonDie', 'small_bird_death'), ('SonDead', 'small_bird_death_loop'),
    ('OrbitEgg', 'small_bird_egg_a'), ('OrbitPop', 'small_bird_egg_death'), ('SonLaser', 'small_bird_projectile_a'),
    ('EggA', 'egg_a'), ('EggB', 'egg_b'), ('EggC', 'egg_c'), ('EggBreak', 'egg_death_a'),
    ('ShellA', 'egg_child_a'), ('ShellB', 'egg_child_b'), ('ShellC', 'egg_child_c'),
    ('CannonDust', 'laser_effect_a'), ('Feather', 'feather_a'),
    ('Bird', 'small_enemy_idle'), ('PinkBird', 'small_enemy_idle_pink'),
    ('BirdPop', 'small_enemy_die'), ('PinkPop', 'small_enemy_die_pink'),
    ('Pill', 'pill_whole_idle', 'NormalPill'), ('PinkPill', 'pill_whole_idle', 'ParryPill'),
    ('YellowHalf', 'pill_half_idle', 'YellowHalf'), ('BlueHalf', 'pill_half_idle', 'BlueHalf'),
    ('LightHalf', 'pill_half_idle', 'LightPinkHalf'), ('DarkHalf', 'pill_half_idle', 'DarkPinkHalf'),
    ('Apple', 'garbage_apple'), ('Boot', 'garbage_boot'), ('Fish', 'garbage_fish'), ('PinkBoot', 'garbage_pink_boot'),
])
a.clip('SmokeBack', 'animator_level_flying_bird_death_effect_back_a')
a.clip('SmokeFront', 'animator_level_flying_bird_death_effect_front_a')
a.clip('Cannon', 'anim_level_flyingbird_laser_a')
a.clips('anim_level_flying_blimp_enemy_', [
    ('HeartShot', 'bullet_1'), ('HeartSmoke', 'bullet_smoke_a'), ('HeartPuff', 'effect_1')])

# El avion: lo que no traen los atlas de Hilda (shared/render_plane.h).
a.clips('anim_player_plane_', [
    ('PuffA', 'puff_a'), ('PuffB', 'puff_b'), ('PuffC', 'puff_c'), ('ShrinkFx', 'shrink_effect_a'),
    ('Magnet', 'weapon_bomb_ex_a', 'Cuphead'), ('MagnetZap', 'weapon_bomb_ex_a', 'Zap'),
    ('MagnetPop', 'weapon_bomb_ex_die_a', 'Cuphead'),
    *[('MagnetTrail' + x.upper(), 'weapon_bomb_ex_trail_' + x) for x in 'abcdef'],
])
a.clips('anim_player_plane_weapon_peashot_', [
    ('ExSpark', 'ex_spark'), ('SmallDeathA', 'shrunk_death_a'), ('SmallDeathB', 'shrunk_death_b')])
a.clips('anim_weapon_bomb_', [('Bomb', 'cuphead'), ('Blast', 'explosion', ''), ('BlastDust', 'explosion', 'Bottom')])
a.add('GrowFx', [f'player_schmup_morph_fx_grow_{i:04}' for i in range(1, 5)], 24)
a.add('HitDust', [f'plane_hit_fx_{i:04}' for i in range(1, 12)], 24)
a.add('HitSpark', [f'plane_hit_fx_b_{i:04}' for i in range(1, 10)], 24)
a.add('ParrySpark', [f'cuphead_slap_spark_{i:04}' for i in range(1, 10)], 24)
a.emit()

# Fondo y primer plano: 8 capas de ScrollingSprite, partidas en dos porque pasan de 2048 px.
for i in range(8, 0, -1):
    a.split(f'L{i}', f'birdhouse_bg_{i:04}')
# El borde del dibujo llega suavizado contra la nada: en las capas que se repiten sin hueco se veria una raya al empalmar.
for key in ('L8', 'L6', 'L5'):
    for half, edge, inner in ((key + 'A', slice(0, 2), 2), (key + 'B', slice(-2, None), -3)):
        pixels = np.array(a.images[half]['img'])
        pixels[:, edge] = pixels[:, [inner]]
        a.images[half]['img'] = Image.fromarray(pixels)
# Tarjeta de derrota: una cara por fase (`FlyingBirdLevel.BossPortrait`). 100 pixeles por unidad.
faces = ['death_card_mugshot_bird_' + x for x in ('house', 'baby', 'stretcher')]
for name in faces:
    img, x, _, _, top = load_sprite(name, a.textures, a.sheets, 100)
    a.images[name] = dict(name=name, img=img, w=img.width, h=img.height, ox=round(x * 100), oy=-round(top * 100))
a.add('Portrait', faces)
a.emit(True)
