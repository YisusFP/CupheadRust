"""Clip tracks and scene layers for grim."""
from pack_isle2 import Atlas

a = Atlas('grim', r'([abc]_)?dragon|meteor|fire|cloud|dark_dragon|.*marcher')
a.clips('anim_level_dragon_', [
    ('Intro','dragon_intro',0,2),
    ('Fly','dragon_dash'),
    ('LeftIntro','left_dragon_intro_loop'),
    ('LeftOpen','left_dragon_intro'),
    ('LeftLip','left_dragon_intro',1),
    ('Extend','left_dragon_tongue_intro'),
    ('Transform','three_dragon_intro',0,2),
    ('Idle', 'dragon_idle'),
    ('Eyes', 'dragon_peashot_idle'),
    ('Attack', 'dragon_meteor_attack'),
    ('Tail', 'tail_idle'),
    ('Meteor', 'meteor_a'),
    ('Ring', 'peashot_orange'),
    ('Pink', 'peashot_pink'),
    ('Cloud', 'cloud_platform_a_idle_up'),
    ('CloudB', 'cloud_platform_b_idle_up'),
    ('CloudC', 'cloud_platform_c_idle_up'),
    ('Left', 'left_dragon_main'),
    ('Lip', 'left_dragon_main', 1),
    ('Tongue', 'left_dragon_tongue_main'),
    ('Fire', 'left_dragon_fire_loop'),
    ('Walk', 'fire_marcher_B_idle'),
    ('Prep', 'fire_marcher_B_crouch_start', 1),
    ('Crouch', 'fire_marcher_B_crouch_loop', 1),
    ('Jump', 'fire_marcher_B_jump_loop', 1),
    ('Body', 'three_dragon_idle'),
    ('HeadB', 'three_dragon_heads_idle'),
    ('HeadA', 'three_dragon_heads_idle', 1),
    ('HeadC', 'three_dragon_heads_idle', 2),
    ('Dead', 'three_dragon_death'),
    ('Ball', 'fireorb_loop'),
    ('Spit', 'fireorb_spittle'),
    ('Torch', 'torch_loop'),
    ('Warn', 'three_dragon_head_b_torch_warning_2'),
])
a.clip('Blow','anim_level_dragon_three_dragon_head_b_torch_attack_one')
a.emit()
a.layer('Day',[('dragon_background_sky_0001',0,0)] +
        [('dragon_background_clouds_'+str(i),0,0) for i in (5,4,3,2,1)])
a.layer('Night',[('dragon_background_sky_night',0,0),('dragon_background_clouds_2_night',0,152),
                 ('dragon_background_clouds_1_night',0,0)])
a.clip('Spire','anim_level_dragon_spire_idle',stride=6)
a.clip('Dark','anim_level_dragon_spire_idle',1,stride=6)
a.clip('Rain','anim_dragon_level_rain_background')
a.emit(True)
