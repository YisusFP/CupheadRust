"""scene_level_clown, sorting layers Background, Middle and Foreground."""
import re
from pack_isle2 import Atlas, ROOT, UNITY

a = Atlas('clown', r'([gy]_)?clown|umbrella|swing|lightbulb|coaster|balloon|duck|pink_|p_duck|penguin|horseshoe')
a.clips('anim_level_clown_', [
    ('Hold','clown_dash_hold'), ('FinalHold','clown_dash_hold_final'),
    ('DogIntro','dog_balloon_regular_intro'), ('PinkIntro','dog_balloon_pink_intro'),
    ('DogPop','dog_balloon_regular_death'), ('PinkPop','dog_balloon_pink_death'),
    ('SpitLoop','clown_horse_head_spit_loop'), ('GreenLoop','clown_horse_head_spit_loop_green'),
    ('SprayA','horse_spit_fx_A'), ('SprayB','horse_spit_fx_B'),
    ('DummyRear','coaster_riders_dummies_back',1), ('BackRear','coaster_riders_dummies_back'),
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
    ('FlashDuck','duck_spark'), ('BulbBurst','bulb_explosion'), ('Smoke','bulb_death'),
    ('RollStart','penguin_roll_start'), ('RollGround','penguin_roll_ground'),
    ('RollEnd','penguin_roll_end'), ('PenguinPop','penguin_death'),
    ('BallShoot','penguin_baseball_shoot'), ('BallFx','penguin_baseball_FX'),
    ('FaceStart','clown_swing_face_attack_intro',1), ('BrowStart','clown_swing_face_attack_intro'),
    ('FaceEnd','clown_swing_face_attack_outro'), ('BrowEnd','clown_swing_face_attack_outro',1),
    ('RearSeat','clown_swing_swing_back'), ('RearRod','clown_swing_swing_back',1),
    ('CanopyDead','clown_swing_main_death'), ('BackDead','clown_swing_main_death_back'),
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
a.clips('anim_clown_horseshoe_', [('GoldTop','yellow_ontop'), ('GoldDown','yellow_down'),
                                  ('GoldBurst','yellow_death'), ('Emerald','green'), ('Gold','yellow_flying'), ('Pink','pink')])
a.add('TankBase',['clown_helium_platform_bot_0001'])
a.add('TankTop',['clown_helium_platform_top_0001'])
a.emit()

def bg(entries):
    return [('clown_bg_' + name, x, y) for name, x, y in entries]

a.layer('Fair', bg([('sky',-5,-31), ('top_clouds',-1,-64), ('low_cloud',14,-21), ('main',-2,-39)]))
a.layer('Rails', bg([('back_coaster',600,82), ('left_slide',-635,-1), ('mid_coaster',-11,-44),
                     ('bulb_row',-620,-116)]))
a.add('Close',['clown_bg_close_coaster'])
# The wooden deck and its front edge straddle the foreground train.
a.add('Deck',['clown_bg_track 1'])
a.add('TrackLip',['clown_bg_track_top'])
for key, name in [('Moon','moon'), ('CloudA','cloud_0003'), ('CloudB','cloud_0002'), ('CloudC','cloud_0001'),
                  ('Gazebo','main_gazeebo_head'), ('Roof','main_gazeebo_top'), ('Balloon','balloon'),
                  ('BalloonLight','balloon_light'), ('BaseBack','ferris_0003'), ('BaseFront','ferris_0001'),
                  ('LightBack','ferris_light_0003'), ('LightFront','ferris_light_0001'),
                  ('LightRim','ferris_light_0004'), ('RailTop','mid_coaster_top')]:
    a.add(key,['clown_bg_'+name])
for key, name in [('MistA','mist_0001'), ('MistB','mist_0002'), ('Shade','shadow')]:
    a.add(key,['clown_fg_back_'+name])
a.layer('Signs', [('clown_fg_right_sign',494,-244),
                  ('clown_fg_left_sign',-538,-277), ('clown_fg_left_arrow',-531,-292),
                  ('clown_fg_right_flag',497,-235)])
for key, name in [('Wheel','ferris_0004'), ('Rim','ferris_0002'), ('Red','cart_red'),
                  ('Blue','cart_blue'), ('Yellow','cart_yellow'), ('Stop','light_red'),
                  ('Go','light_green'), ('Off','light_off')]:
    a.add(key, ['clown_bg_' + name])
a.layer('Lights', bg([('main_'+part+'_light',-2,-39)
                      for part in ('house','fence','booth','tent','gazeebo','pond')]))
a.add('Bulbs',['clown_bg_bulb_row_light'])
a.layer('SignLights',[('clown_fg_left_arrow_light',-531,-292),('clown_fg_right_sign_light',494,-244)])
a.add('WheelLight',['clown_bg_ferris_light_0002'])
a.emit(True)


# Retain the Unity transform tracks. Position keys carry independent Hermite
# slopes, including the small corrections to the Ferris wheel's cart pivots.
def positions(clip, out):
    path = UNITY / 'AnimationClip' / ('anim_clown_level_background_' + clip + '.anim')
    text = path.read_text(encoding='utf8')
    data = text.split('  m_PositionCurves:')[1].split('  m_ScaleCurves:')[0]
    for curve in data.split('  - curve:')[1:]:
        child = re.search(r'    path:([^\n]*)', curve)[1].strip().split('/')[-1]
        name = child or clip
        out.write('constexpr PosKey ' + name + '[] = {\n')
        for item in curve.split('      - serializedVersion:')[1:]:
            values = [float(re.search(r'time: (.*)', item)[1])]
            for attr in ('value', 'inSlope', 'outSlope'):
                pair = re.search(attr + r': \{x: (.*?), y: (.*?),', item)
                values.extend(float(x) for x in pair.groups())
            out.write('    {' + ', '.join(f'{v:.7f}f' for v in values) + '},\n')
        out.write('};\n')


with (ROOT / 'shared/clown_bg_atlas.h').open('a', encoding='utf8') as out:
    out.write('namespace clown_bg {\nstruct PosKey { float t, x, y, ix, iy, ox, oy; };\n')
    for clip in ('carts_1', 'head', 'moon', 'cloud_1', 'cloud_2', 'cloud_3'):
        positions(clip, out)
    out.write('}\n')
