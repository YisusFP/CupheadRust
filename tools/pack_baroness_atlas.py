"""Clip tracks and scene layers for baroness."""
from pack_isle2 import Atlas

a = Atlas('baroness', r'death_gumball|baroness|top_baroness|castle|cupcake|gumball|waffle|candy|.*(jellybean|jawbreak|peppermint)')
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
# Separate scenery, transformation and chase tracks. Unity can key a
# SpriteRenderer to null. Keep that intentional blank instead of holding it.
from pack_isle2 import UNITY, parse_pptr_curves, eval_pptr
from PIL import Image
import re

def tracks(clip, *keys):
    path = UNITY / 'AnimationClip' / ('anim_level_baroness_' + clip + '.anim')
    src = path.read_text(encoding='utf8')
    curves = list(parse_pptr_curves(src.split('m_PPtrCurves:')[-1].split('  m_SampleRate')[0]).values())
    fps = float(re.search(r'm_SampleRate: ([\d.]+)', src)[1])
    stop = float(re.search(r'm_StopTime: ([\d.]+)', src)[1])
    for key, curve in zip(keys, curves):
        if not key:
            continue
        names = []
        for i in range(round(stop*fps)):
            fid, guid = eval_pptr(curve, i/fps)
            names.append(a.resolve(guid) if fid else 'Empty')
        a.add(key, names, fps, 'm_LoopTime: 1' in src)

a.images['Empty'] = dict(name='Empty', img=Image.new('RGBA',(1,1)), w=1,h=1,ox=0,oy=0)
tracks('castle_idle',None,None,None,None,'Blink')
tracks('castle_chase',None,None,None,None,'ChaseWall')
tracks('castle_head_toss',None,'Toss','TossHat')
tracks('castle_teeth_open','TeethOpen')
tracks('castle_teeth_close','TeethClose')
tracks('castle_phase_2_death','Ruins','Defeat','RuinsWall')
tracks('castle_phase_2_death_arms','DeadFront','DeadBack')
tracks('castle_death_easy','EasyDead','EasyWall')
tracks('baroness_to_idle_1','Return')
tracks('baroness_to_idle_2','Idle')
tracks('baroness_transition_1','Grab')
tracks('baroness_transition_2','Pull')
tracks('baroness_transition_3','Break','Cane')
for i in range(4,12):
    keys = ['Tower','Lady','Cover','Wall'] if i==6 else ['Tower','Lady','Wall']
    if i>=10:
        keys = ['Tower','Back','Front','Lady','Cover','Wall']
    tracks('castle_transition_'+str(i), *(key+str(i) for key in keys))
tracks('cupcake_splash_b','SplashB')
tracks('cupcake_splash_c','SplashC')
tracks('gumball_death','BrokenGum')
tracks('gumball_death_turn','BrokenTurn')
tracks('peppermint_shadowshine','Shine','MintShadow')
tracks('waffle_explosion','Split')
tracks('waffle_explosion_reverse','Reform')
tracks('large_jawbreaker_turn','JawTurn')
tracks('gumball_run_body',None,'Closed')
tracks('gumball_run_open_trans',None,'Lift')
tracks('gumball_run_close_trans',None,'Lower')
tracks('gumball_run_legs',None,'Shadow')
tracks('waffle_death_a','WaffleDead','WaffleMouth')
tracks('platform_fast','LeftFast','RightFast')
tracks('platform_sweat','Sweat')
for color in ('green','pink'):
    for phase in ('jump','jump_up_loop','jump_land','jump_antic','death_a'):
        tracks(color+'_jellybean_'+phase, color+'_'+phase)
for i in range(1,6):
    a.add('Cloud'+str(i),['baroness_cloud_'+str(i)])
a.add('Low',['baroness_low_cloud'])
a.add('Mid',['baroness_mid_cloud'])
for i in range(1,5):
    a.add('Candy'+str(i),['baroness_fg_'+str(i)])
a.add('Lantern',['baroness_fg_lantern'])
for key, src in [('Ground','main_ground'), ('FloorFix','floor_fix'),
                 ('FloorEnd','floor_fix_2'), ('Border','fence_border'),
                 ('FenceEnd','fence_extra'), ('WallFix','chase_missing_wall_fix'),
                 ('Wing1','gondola_wing_1'), ('Wing2','gondola_wing_2')]:
    a.add(key,['baroness_'+src])
a.emit(True)
