"""Clip tracks and scene layers for baroness."""
from pack_isle2 import Atlas

a = Atlas('baroness', r'baroness|top_baroness|castle|cupcake|gumball|waffle|candy|.*(jellybean|jawbreak|peppermint)')
a.clips('anim_level_baroness_', [
    ('Intro','baroness_intro'), ('Start','baroness_intro_start'),
    ('Angry','baroness_mad_start'), ('AngryLoop','baroness_mad_loop'), ('Calm','baroness_mad_end'),
    ('PopUp','baroness_pop_up'), ('Leave','baroness_leave'),
    ('Opening','castle_open'), ('OpeningBlack','castle_open',1),
    ('Close','castle_close'), ('CloseBlack','castle_close',1),
    ('Curl','cupcake_slam_curl'), ('Drop','cupcake_slam_fall'),
    ('Hold','cupcake_slam_hold'), ('Spring','cupcake_slam_start'),
    ('WaffleCore','waffle_explode_mouth'),
    ('EyeL','waffle_explode_eyes'), ('EyeR','waffle_explode_eyes',1),
    ('PartL','waffle_explode_pieces',1), ('PartR','waffle_explode_pieces',2),
    ('PartUp','waffle_explode_pieces',3), ('PartLeft','waffle_explode_pieces',4),
    ('PartRight','waffle_explode_pieces',5), ('PartDown','waffle_explode_pieces',6),
    ('HuskGum','gumball_death_head'), ('HuskCake','cupcake_death'),
    ('HuskJaw','large_jawbreaker_death1'), ('HuskCorn','large_candycorn_death'),
    ('Castle', 'castle_idle'),
    ('Wall', 'castle_idle', 2),
    ('Black', 'castle_idle', 1),
    ('Top', 'castle_idle', 3),
    ('Open', 'castle_open_loop'),
    ('Door', 'castle_open_loop', 1),
    ('Roof', 'castle_open_loop', 2),
    ('Gate', 'castle_open_loop', 3),
    ('Queen', 'baroness_idle'),
    ('Shoot', 'baroness_shoot'),
    ('ChaseTop', 'castle_chase'),
    ('Chase', 'castle_chase', 1),
    ('ChaseBottom', 'castle_chase', 2),
    ('Mouth', 'castle_chase', 3),
    ('Teeth', 'castle_chase', 5),
    ('Lady', 'castle_chase', 6),
    ('Hat', 'castle_chase', 7),
    ('Arms', 'castle_phase_2_arms'),
    ('Front', 'castle_phase_2_arms', 1),
    ('Dead', 'baroness_death'),
    ('Head', 'head'),
    ('Mint', 'peppermint'),
    ('Platform', 'platform_base'),
    ('Wing', 'platform_slow'),
    ('Right', 'platform_slow', 1),
    ('Gum', 'gumball_run_body'),
    ('Lid', 'gumball_run_open', 1),
    ('Legs', 'gumball_run_legs'),
    ('Corn', 'large_candycorn_turn_a'),
    ('Between', 'large_candycorn_turn_between'),
    ('TurnB', 'large_candycorn_turn_b'),
    ('TurnEnd', 'large_candycorn_turn_end'),
    ('Cake', 'cupcake_slam_up'),
    ('Flat', 'cupcake_slam_flat'),
    ('Jaw', 'large_jawbreaker_loop'),
    ('Mini', 'blue_jawbreaker_loop'),
    ('Tiny', 'mini_candycorn_chomp'),
    ('Bean', 'green_jellybean_run'),
    ('Pink', 'pink_jellybean_run'),
    ('Pop', 'popcorn'),
    ('PinkPop', 'popcorn', 1),
    ('BluePop', 'popcorn', 2),
    ('RedMini', 'red_jawbreaker_loop'),
    ('Splash', 'cupcake_splash_a'),
])
# Flap is a one-frame hold between flap_start and flap_end.
a.add('Waffle', [f'waffle_flap_{i:04}' for i in range(1,10)], 24)
for color in 'abcdefg':
    a.clip('Ball'+color.upper(), 'anim_level_baroness_gumball_gumball_'+color)
a.emit()
for name, src in [('Sky','sky_loop'), ('Far','far_hills_loop'), ('Near','near_hills_loop'),
                  ('Fence','fence_loop'), ('Floor','ground_loop')]:
    a.add(name, ['baroness_' + src])
a.split('Hills','baroness_main_bg_loop')
a.layer('Clouds', [('baroness_cloud_1',614,297), ('baroness_cloud_4',-272,265),
                   ('baroness_cloud_5',175,273), ('baroness_low_cloud',-446,79)])
a.layer('Front', [('baroness_fg_2',395,-388), ('baroness_fg_1',-586,-386),
                  ('baroness_fg_lantern',-580,-395)])
a.emit(True)
