"""scene_level_clown, sorting layers Background, Middle and Foreground."""
import re
from pack_isle2 import Atlas, ROOT, UNITY
from unity_extract import load_sprite

a = Atlas('clown', r'([gy]_|green_)?clown|umbrella|swing|([a-f]_)?lightbulb|coaster|balloon|duck|'
          r'pink_|p_duck|penguin|horseshoe|helium')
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
    ('PuffA','helium_fx_1'), ('PuffB','helium_fx_2'), ('PuffC','helium_fx_3'), ('TankPuff','tank_puff_left'),
    *[(f'{key}Spark{x.upper()}', f'horseshoe_sparkle_{color}_{x}')
      for key, color in [('Green','green'), ('Pink','pink'), ('Gold','yellow')] for x in 'abcd'],
    ('ShoePuff','horseshoe_puff'),
])
a.clips('anim_clown_level_', [
    ('FlashDuck','duck_spark'), ('BulbBurst','bulb_explosion'),
    *[('Shard' + x.upper(), 'bulb_piece_' + x) for x in 'abcdef'],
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

# One sprite per layer: ParallaxLayer, ScrollingSprite and ClownLevelBackgroundLights move or fade each on its own.
# Their positions live in shared/render_clown_fair.h.
for key, name in [('Sky','sky'), ('HighClouds','top_clouds'), ('LowClouds','low_cloud'), ('Fair','main'),
                  ('BackCoaster','back_coaster'), ('Slide','left_slide'), ('MidCoaster','mid_coaster'),
                  ('BulbRow','bulb_row'), ('Close','close_coaster')]:
    a.add(key,['clown_bg_'+name])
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
for key, name in [('LeftSign','left_sign'), ('RightSign','right_sign'), ('Arrow','left_arrow'), ('Flag','right_flag'),
                  ('ArrowLight','left_arrow_light'), ('SignLight','right_sign_light')]:
    a.add(key,['clown_fg_'+name])
for key, name in [('Wheel','ferris_0004'), ('Rim','ferris_0002'), ('Red','cart_red'),
                  ('Blue','cart_blue'), ('Yellow','cart_yellow'), ('Stop','light_red'),
                  ('Go','light_green'), ('Off','light_off')]:
    a.add(key, ['clown_bg_' + name])
for part in ('house','fence','booth','tent','gazeebo','pond'):
    a.add(part.capitalize()+'Light',['clown_bg_main_'+part+'_light'])
a.add('Bulbs',['clown_bg_bulb_row_light'])
a.add('WheelLight',['clown_bg_ferris_light_0002'])
# Defeat card, one face per phase (ClownLevel.BossPortrait), drawn by shared/render_end.cpp. 100 pixels per unit.
faces = ['death_card_mugshot_clown' + x for x in ('', '_balloon', '_horse', '_carousel')]
for name in faces:
    img, x, _, _, top = load_sprite(name, a.textures, a.sheets, 100)
    a.images[name] = dict(name=name, img=img, w=img.width, h=img.height, ox=round(x*100), oy=-round(top*100))
a.add('Portrait', faces)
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


# The carts also darken while they pass behind the wheel (m_Color, the same in r, g and b).
def tints(clip, out):
    text = (UNITY / 'AnimationClip' / ('anim_clown_level_background_' + clip + '.anim')).read_text(encoding='utf8')
    for curve in text.split('  m_FloatCurves:')[1].split('  m_EditorCurves:')[0].split('  - curve:')[1:]:
        if 'attribute: m_Color.r' not in curve:
            continue
        out.write('constexpr TintKey ' + re.search(r'path: Carts/(\w+)', curve)[1] + '_tint[] = {\n')
        for item in curve.split('      - serializedVersion:')[1:]:
            values = [float(re.search(attr + r': (.*)', item)[1]) for attr in ('time', 'value', 'inSlope', 'outSlope')]
            out.write('    {' + ', '.join(f'{v:.7f}f' for v in values) + '},\n')
        out.write('};\n')


with (ROOT / 'shared/clown_bg_atlas.h').open('a', encoding='utf8') as out:
    out.write('namespace clown_bg {\nstruct PosKey { float t, x, y, ix, iy, ox, oy; };\n')
    out.write('struct TintKey { float t, v, in, out; };\n')
    for clip in ('carts_1', 'head', 'moon', 'cloud_1', 'cloud_2', 'cloud_3'):
        positions(clip, out)
    tints('carts_1', out)
    out.write('}\n')
