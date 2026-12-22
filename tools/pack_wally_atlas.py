"""Clip tracks and scene layers for wally."""
from pack_isle2 import Atlas

a = Atlas('wally', r'bird|egg|flappy|stretcher|garbage|pink_|ch_schmup|shmup_bomb|ch_shmup_ex')
a.clips('anim_level_flying_bird_', [
    ('Clock','bird_intro_loop'), ('Pendulum','bird_intro_loop',2),
    ('Intro','bird_intro'), ('IntroFeet','bird_intro',2),
    ('Back','bird_death',5), ('Bottom','bird_death',6), ('Front','bird_death',7),
    ('Left','bird_death',8), ('Right','bird_death',9), ('Roof','bird_death',10),
    ('JunkTop','stretcher_garbage',1), ('VomitTop','stretcher_regurgitate_loop',1),
    ('StartJunk','stretcher_garbage_start'), ('StartVomit','stretcher_regurgitate_start'),
    ('Flap','bird_feathers_start',1), ('Pant','bird_feathers_hesitate'),
    ('Head', 'bird_idle'),
    ('House', 'bird_idle', 1),
    ('Feet', 'bird_idle', 2),
    ('Spit', 'bird_spit'),
    ('Barf', 'bird_spit', 1),
    ('Gun', 'bird_lasers_in'),
    ('Mad', 'bird_feathers_loop', 2),
    ('Steam', 'bird_steamwhistle'),
    ('Crash', 'bird_death', 4),
    ('Egg', 'egg_a'),
    ('Shell', 'egg_child_a'),
    ('ShellB', 'egg_child_b'),
    ('ShellC', 'egg_child_c'),
    ('Feather', 'feather_a'),
    ('Rose', 'feather_a_parry'),
    ('Son', 'small_bird_idle'),
    ('Shoot', 'small_bird_shoot'),
    ('Orbit', 'small_bird_egg_a'),
    ('Laser', 'small_bird_projectile_a'),
    ('Bird', 'small_enemy_idle'),
    ('Pink', 'small_enemy_idle_pink'),
    ('Bed', 'stretcher_idle'),
    ('Junk', 'stretcher_garbage'),
    ('Vomit', 'stretcher_regurgitate_loop'),
    ('Dead', 'stretcher_death'),
    ('Salt', 'stretcher_death', 4),
    ('Pepper', 'stretcher_death', 3),
    ('NurseA', 'stretcher_nurse_a_idle_1'),
    ('NurseB', 'stretcher_nurse_b_idle_1'),
    ('ThrowA', 'stretcher_nurse_a_attack'),
    ('ThrowB', 'stretcher_nurse_b_attack'),
    ('Heart', 'heart_idle'),
    ('Mouth', 'heart_mouth_idle'),
    ('Pill', 'pill_whole_idle'),
    ('PinkPill', 'pill_whole_idle', 1),
    ('Half', 'pill_half_idle'),
    ('PinkHalf', 'pill_half_idle', 2),
    ('Apple', 'garbage_apple'),
    ('Boot', 'garbage_boot'),
    ('Fish', 'garbage_fish'),
    ('PinkBoot', 'garbage_pink_boot'),
])
a.clip('Bomb','anim_weapon_bomb_cuphead')
a.clip('Boom','anim_weapon_bomb_explosion')
a.clip('Magnet','anim_player_plane_weapon_bomb_ex_a')
a.add('BulletArt',[f'bird_bullet_{i:04}' for i in range(1,9)])
a.emit()
for i in range(8,0,-1):
    name = f'birdhouse_bg_{i:04}'
    item = a.sprite(name)
    print(name,item['w'],item['h'])
    a.split(f'L{i}',name)
a.emit(True)
