"""Clip tracks and scene layers for djimmi."""
from pack_isle2 import Atlas

a = Atlas('djimmi', r'genie|.*genie_|ch_schmup|shmup_bomb|ch_shmup_ex')
a.clips('anim_level_flying_genie_', [
    ('Start','genie_intro_start'),
    ('Intro','genie_intro'),
    ('Appear','genie_intro_end'),
    ('Casket','genie_casket_intro',1),
    ('Strings','genie_marionette_intro'),
    ('Enter','genie_giant_intro',0,2),
    ('Attack','genie_giant_attack',0,2),
    ('Warning','pyramid_open_warning'),
    ('Firing','pyramid_open_shoot_loop'),
    ('Genie', 'genie_idle'),
    ('Carpet', 'genie_idle_carpet'),
    ('Chest', 'chest_idle'),
    ('Lid', 'chest_idle', 1),
    ('Coffin', 'genie_casket_open_loop'),
    ('Goop', 'genie_goop_idle'),
    ('Eye', 'eye_projectile_top'),
    ('Puppet', 'genie_marionette_idle'),
    ('Tiny', 'genie_puppet_dance'),
    ('Giant', 'genie_giant_idle'),
    ('Hands', 'genie_giant_hands'),
    ('Fingers', 'genie_giant_hands', 1),
    ('Dead', 'genie_giant_death'),
    ('Sword', 'scimitar_attack'),
    ('PinkSword', 'scimitar_attack_pink'),
    ('Gem', 'treasure_gem_blue'),
    ('Green', 'treasure_gem_green'),
    ('Yellow', 'treasure_gem_yellow'),
    ('Rose', 'treasure_gem_pink'),
    ('Cat', 'sphinx_idle'),
    ('Half', 'sphinx_halves'),
    ('Scarab', 'scarab_idle'),
    ('ScarabPink', 'scarab_idle_pink'),
    ('Skull', 'skull_projectile'),
    ('Flames', 'skull_projectile', 1),
    ('Block', 'pillar_a'),
    ('Face', 'pillar_b'),
    ('Saw', 'bouncer'),
    ('Mummy', 'mummy_classic'),
    ('Hat', 'hat_idle'),
    ('Ghost', 'genie_marionette_blue_projectile'),
    ('PinkGhost', 'genie_marionette_pink_projectile'),
    ('Shot', 'puppet_bullet'),
    ('PinkShot', 'puppet_bullet_pink'),
    ('Pyramid', 'pyramid_idle_eyes_closed'),
    ('Laser', 'pyramid_laser_loop'),
    ('Ring', 'ring_loop'),
    ('PinkRing', 'ring_pink_loop'),
])
a.clip('Bomb','anim_weapon_bomb_cuphead')
a.clip('Boom','anim_weapon_bomb_explosion')
a.clip('Magnet','anim_player_plane_weapon_bomb_ex_a')
a.emit()
a.layer('Sky', [('genie_bg_sky_loop',x,186) for x in (-616,616)] +
        [('genie_bg_mountains_sunny',0,95), ('genie_bg_forest_sunny',0,69)])
a.clip('Dunes','anim_level_flying_genie_background',stride=4)
a.layer('Space', [('genie_space_bg_0001',0,0),('genie_space_bg_0002',0,0)])
a.emit(True)
