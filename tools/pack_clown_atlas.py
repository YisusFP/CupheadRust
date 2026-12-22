"""scene_level_clown, sorting layers Background, Middle and Foreground."""
from pack_isle2 import Atlas

a = Atlas('clown', r'([gy]_)?clown|umbrella|swing|lightbulb|coaster|balloon|duck|pink_|p_duck|penguin|horseshoe')
a.clips('anim_level_clown_', [
    ('Intro', 'clown_intro_start'), ('Smile','clown_intro_continue'), ('Sheen','clown_intro_continue',1),
    ('Ready','clown_intro_end'), ('Launch','clown_dash_continue'), ('Dust','clown_dash_end',1),
    ('Wreck','clown_bumper_death_fall'), ('Deflated','clown_helium_intro'),
    ('Inflate','clown_helium_intro_continue'), ('Rise','clown_helium_intro_end'),
    ('TankL','clown_helium_tanks'), ('TankR','clown_helium_tanks',1),
    ('Pipes','clown_helium_pipes'), ('Extend','clown_helium_extend_pipes'),
    ('LoseHorse','clown_horse_death'), ('LoseGreen','clown_horse_death_green'),
    ('FrontCar','coaster_front'), ('FrontWheel','coaster_front',1),
    ('RearCar','coaster_back',1), ('RearWheel','coaster_back'),
    ('BackDummy','coaster_riders_dummies_front'), ('ChairBack','coaster_riders_seats',1),
    ('Drive', 'clown_bumper_move_a'), ('Reverse', 'clown_bumper_move_b'),
    ('Wind', 'clown_dash_start'), ('Rush', 'clown_dash_loop'), ('Brake', 'clown_dash_end'),
    ('Crash', 'clown_bumper_death'), ('Body', 'clown_helium'), ('Bottom', 'clown_helium', 1),
    ('Head', 'clown_helium_head'), ('Pop', 'clown_helium_head_dead'),
    ('Horse', 'clown_horse_body'), ('Green', 'clown_horse_body_green'),
    ('Muzzle', 'clown_horse_head_idle'), ('GreenMuzzle', 'clown_horse_head_idle_green'),
    ('Spit', 'clown_horse_head_spit'), ('GreenSpit', 'clown_horse_head_spit_green'),
    ('Rider', 'clown_horse_clown'), ('Leg', 'clown_horse_clown', 1),
    ('Lower','clown_horse_clown_death',1), ('Tears','clown_horse_clown_death',2),
    ('Drop','clown_horse_clown_death_fall'), ('DropLower','clown_horse_clown_death_fall',1),
    ('DropHorse','clown_horse_death_yellow_fall'), ('DropGreen','clown_horse_death_green_fall'),
    ('Fall', 'clown_horse_clown_death'), ('Dog', 'dog_balloon_regular_chomp'),
    ('PinkDog', 'dog_balloon_pink_chomp'), ('Engine', 'coaster_main'),
    ('Nose', 'coaster_main_nose'), ('Cart', 'coaster_red'), ('Blue', 'coaster_blue'),
    ('Wheels', 'coaster_red', 1), ('Dummy', 'coaster_riders_dummies_front', 1),
    ('Chair', 'coaster_riders_seats'),
])
a.clips('anim_clown_level_', [
    ('Clap','penguin_clap'), ('Spark','penguin_clap',1), ('Open','clown_swing_open'),
    ('Rising','clown_swing_rising'), ('OpenBack','clown_swing_open',1),
    ('AttackBrow','clown_swing_face_attack',1),
    ('Duck', 'regular_duck_body'), ('Bill', 'regular_duck_move'), ('Spin', 'regular_duck_spin'),
    ('PinkDuck', 'pink_duck_body'), ('PinkBill', 'pink_duck_move'), ('PinkSpin', 'pink_duck_spin'),
    ('Bulb', 'bomb_spin'), ('Penguin', 'penguin_idle'), ('Roll', 'penguin_roll'),
    ('Ball', 'penguin_baseball_main'), ('Seat', 'clown_swing_swing'), ('Rod', 'clown_swing_swing', 1),
    ('Face', 'clown_swing_face_idle'), ('Brow', 'clown_swing_face_idle', 1),
    ('Attack', 'clown_swing_face_attack'), ('Tongue', 'clown_swing_face_attack', 2),
    ('Top', 'clown_swing_pillar_idle'), ('Base', 'clown_swing_pillar_idle', 1),
    ('Canopy', 'clown_swing_main_idle'), ('Back', 'clown_swing_main_idle_bottom'),
    ('Death', 'clown_swing_death'),
])
a.clips('anim_clown_horseshoe_', [('Emerald','green'), ('Gold','yellow_flying'), ('Pink','pink')])
a.add('TankBase',['clown_helium_platform_bot_0001'])
a.add('TankTop',['clown_helium_platform_top_0001'])
a.emit()

def bg(entries):
    return [('clown_bg_' + name, x, y) for name, x, y in entries]

a.layer('Fair', bg([
    ('sky', -5,-31), ('top_clouds',-1,-64), ('low_cloud',14,-21), ('main',-2,-39),
    ('moon',-141,205), ('cloud_0002',-131,304), ('cloud_0001',-80,150), ('cloud_0003',-464,295),
    ('main_gazeebo_head',-2,-54), ('main_gazeebo_top',-2,-39), ('ferris_0003',321,140)]))
a.layer('Rails', bg([
    ('ferris_0001',321,140), ('balloon',73,258), ('back_coaster',600,82),
    ('left_slide',-635,-1), ('mid_coaster',-11,-44), ('bulb_row',-620,-116),
    ('mid_coaster_top',100,-10), ('close_coaster',648,-18), ('track 1',-14,-36)]))
a.layer('Signs', [('clown_bg_track_top',0,-36), ('clown_fg_right_sign',494,-244),
                  ('clown_fg_left_sign',-538,-277), ('clown_fg_left_arrow',-531,-292),
                  ('clown_fg_right_flag',497,-235)])
for key, name in [('Wheel','ferris_0004'), ('Rim','ferris_0002'), ('Red','cart_red'),
                  ('Blue','cart_blue'), ('Yellow','cart_yellow'), ('Stop','light_red'),
                  ('Go','light_green'), ('Off','light_off')]:
    a.add(key, ['clown_bg_' + name])
a.layer('Lights', bg([('main_'+part+'_light',-2,-39)
                      for part in ('house','fence','booth','tent','gazeebo','pond')]))
a.layer('Bulbs', bg([('balloon_light',73,258), ('bulb_row_light',-620,-116)]))
a.layer('SignLights',[('clown_fg_left_arrow_light',-531,-292),('clown_fg_right_sign_light',494,-244)])
a.add('WheelLight',['clown_bg_ferris_light_0002'])
a.emit(True)

