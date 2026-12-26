"""Sprites de Baroness von Bon Bon: un clip por (animacion, objeto de la jerarquia de Unity).

Dos atlas: `baroness` (minijefes, proyectiles, efectos y plataforma) y `baroness_bg` (decorado, castillo y
Baronesa). Las tablas que emite al final dicen que clip va en cada parte del castillo, la Baronesa y el gumball,
en el orden de los enums de `core/src/levels/baroness/anim.rs`.
"""
from pack_isle2 import UNITY, Atlas
from unity_extract import load_sprite

PREFIX = 'anim_level_baroness_'
a = Atlas('baroness', r'.*(baroness|castle|cupcake|gumball|waffle|candy|jellybean|jawbreak|peppermint)')
a.blanks = True  # Unity puede dejar un SpriteRenderer sin sprite: se respeta
made = set()


def clip(key, name, path='', loop=False):
    """El objeto `path` de la animacion `name`; `loop` manda sobre `m_LoopTime` (muchos clips de un tiro lo traen)."""
    a.clip(key, PREFIX + name, path)
    k, start, count, fps, _ = a.anims[-1]
    a.anims[-1] = (k, start, count, fps, loop)
    made.add(key)


def still(key, sprite):
    a.add(key, [sprite])
    made.add(key)


def table(name, rows, columns=None):
    """Tabla de clips (-1: nada)."""
    cell = lambda key: str([x[0] for x in a.anims].index(key)) if key in made else '-1'
    if columns is None:
        a.extra.append(f'static constexpr int16_t {name}[{len(rows)}] = {{{", ".join(map(cell, rows))}}};')
        return
    body = ',\n'.join('    {' + ', '.join(cell(f'{r}_{c}') for c in columns) + '}' for r in rows)
    a.extra.append(f'static constexpr int16_t {name}[{len(rows)}][{len(columns)}] = {{\n{body}\n}};')


# ---------------------------------------------------------------- minijefes, proyectiles y efectos

# Gumball: cuerpo y tapa, en el orden de `GumClip`.
GUM = ['run_body_start', 'run_body_mid', 'run_body', 'run_body_end', 'turn_body', 'run_open_trans',
       'run_open_start', 'run_open', 'run_open_end', 'run_close_trans', 'turn_open']
for i, name in enumerate(GUM):
    clip(f'GumBody{i}', 'gumball_' + name, loop=name in ('run_body', 'run_open'))
    clip(f'GumLid{i}', 'gumball_' + name, 'Lid', loop=name in ('run_body', 'run_open'))
clip('GumLegs', 'gumball_run_legs', 'Legs', True)
clip('GumShadow', 'gumball_run_legs', 'Shadow', True)
clip('GumDust', 'gumball_feet_dust', loop=True)
clip('GumBroken', 'gumball_death', loop=True)
clip('GumBrokenTurn', 'gumball_death_turn')
clip('GumSpark', 'gumball_spark', loop=True)
clip('GumHead', 'gumball_death_head', 'HeadExplode')

# Waffle. `Flap` junta flap_start, la pose y flap_end (un aleteo completo).
a.add('WaffleFlap', [f'waffle_flap_{i:04}' for i in range(1, 10)], 24)
made.add('WaffleFlap')
clip('WaffleTurn', 'waffle_turn')
clip('WaffleTuck', 'waffle_tuck_start')
clip('WaffleTuckLoop', 'waffle_tuck_loop', loop=True)
clip('WaffleBurst', 'waffle_explode')
clip('WaffleReturn', 'waffle_return')
clip('WaffleMouth', 'waffle_explode_mouth', 'Mouth', True)
# En el orden de `WaffleView`: cuatro diagonales y cuatro rectas.
PIECES = [('WafflePart0', 'waffle_explode_eyes', 'Diagonals/LeftEye'),
          ('WafflePart1', 'waffle_explode_eyes', 'Diagonals/RightEye'),
          ('WafflePart2', 'waffle_explode_pieces', 'Diagonals/Bottom Left'),
          ('WafflePart3', 'waffle_explode_pieces', 'Diagonals/Bottom Right'),
          ('WafflePart4', 'waffle_explode_pieces', 'Straights/Up'),
          ('WafflePart5', 'waffle_explode_pieces', 'Straights/Left'),
          ('WafflePart6', 'waffle_explode_pieces', 'Straights/Right'),
          ('WafflePart7', 'waffle_explode_pieces', 'Straights/Down')]
for key, name, path in PIECES:
    clip(key, name, path, True)
clip('WaffleDead', 'waffle_death_a')
clip('WaffleDeadMouth', 'waffle_death_a', 'Mouth')
clip('WaffleSplit', 'waffle_explosion')
clip('WaffleReform', 'waffle_explosion_reverse')

# Candy corn y sus maices.
for key, name in [('CornTurnA', 'turn_a'), ('CornBetween', 'turn_between'), ('CornTurnB', 'turn_b'),
                  ('CornTurnEnd', 'turn_end'), ('CornDeathStart', 'death_start')]:
    clip(key, 'large_candycorn_' + name)
clip('CornDeath', 'large_candycorn_death', loop=True)
a.clip('TinyAppear', PREFIX + 'mini_candycorn_appears')
a.anims[-1] = (*a.anims[-1][:4], False)
clip('Tiny', 'mini_candycorn_chomp', loop=True)
clip('TinyDeath', 'mini_candycorn_death_effect')

# Cupcake.
for key, name in [('CakeStart', 'slam_start'), ('CakeUp', 'slam_up'), ('CakeCurl', 'slam_curl'),
                  ('CakeFall', 'slam_fall'), ('CakeFlat', 'slam_flat')]:
    clip(key, 'cupcake_' + name)
clip('CakeHold', 'cupcake_slam_hold', loop=True)
clip('CakeDeath', 'cupcake_death')
for letter in 'abc':
    clip('Splash' + letter.upper(), 'cupcake_splash_' + letter)

# Rompemuelas grande, bolas chicas y fantasma.
clip('Jaw', 'large_jawbreaker_loop', 'Sprite', True)
clip('JawTurn', 'large_jawbreaker_turn', 'Sprite')
clip('JawDeath', 'large_jawbreaker_death1', 'Sprite')
a.add('JawGhost', [f'jawbreak_death_{i:04}' for i in (64, 65, 66)], 24)  # el clip trae dos curvas sin ruta
for color, name in [('Blue', 'blue'), ('Red', 'red')]:
    clip('Mini' + color, name + '_jawbreaker_loop', 'Sprite', True)
    clip('Mini' + color + 'Turn', name + '_jawbreaker_turn', 'Sprite')
    clip('Mini' + color + 'Die', name + '_jawbreaker_death1', 'Sprite')
    clip('Mini' + color + 'Die2', name + '_jawbreaker_death2', 'Sprite')

# Gomitas, racimo, chicles, cabezas y menta.
for color, name in [('Bean', 'green'), ('PinkBean', 'pink')]:
    clip(color, name + '_jellybean_run', loop=True)
    clip(color + 'Die', name + '_jellybean_death_a')
for i, letter in enumerate('123'):
    clip(f'Pop{i}', 'popcorn', f'Baroness_Baroness_Projectile_{letter}', True)
    clip(f'PopFx{i}', 'popcorn', f'Baroness_Baroness_Projectile_{letter}/FX_{letter}', True)
for i, letter in enumerate('abcdef'):
    clip(f'Ball{i}', 'gumball_gumball_' + letter, loop=True)
    clip(f'BallDie{i}', f'gumball_gumball_{letter}_die')
clip('BallTrail', 'gumball_gumball_trail')
clip('Head', 'head', loop=True)
clip('Mint', 'peppermint', loop=True)
clip('MintShine', 'peppermint_shadowshine', 'PeppermintTop', True)
clip('MintShadow', 'peppermint_shadowshine', 'PeppermintBottom', True)

# Plataforma.
clip('Platform', 'platform_base', loop=True)
for speed, key in [('slow', 'Flap'), ('fast', 'FlapFast')]:
    clip(key + 'L', 'platform_' + speed, 'LeftFlapper_TOP', True)
    clip(key + 'R', 'platform_' + speed, 'RightFlapper_BOTTOM', True)
clip('Sweat', 'platform_sweat', 'Sweat')

table('gum_body', [f'GumBody{i}' for i in range(len(GUM))])
table('gum_lid', [f'GumLid{i}' for i in range(len(GUM))])
table('waffle_part', [p[0] for p in PIECES])
table('pop_ball', ['Pop0', 'Pop1', 'Pop2'])
table('pop_fx', ['PopFx0', 'PopFx1', 'PopFx2'])
table('gum_ball', [f'Ball{i}' for i in range(6)])
table('gum_die', [f'BallDie{i}' for i in range(6)])
a.emit()

# ---------------------------------------------------------------- decorado, castillo y Baronesa

made.clear()
for name, src in [('Sky', 'sky_loop'), ('Far', 'far_hills_loop'), ('Near', 'near_hills_loop'),
                  ('Fence', 'fence_loop'), ('Floor', 'ground_loop')]:
    a.add(name, ['baroness_' + src])
a.split('Hills', 'baroness_main_bg_loop')
for i in range(1, 6):
    a.add(f'Cloud{i}', [f'baroness_cloud_{i}'])
for i in range(1, 5):
    a.add(f'Candy{i}', [f'baroness_fg_{i}'])
for key, src in [('Low', 'low_cloud'), ('Mid', 'mid_cloud'), ('Lantern', 'fg_lantern'), ('FarLantern', 'far_lantern'),
                 ('Ground', 'main_ground'), ('FloorFix', 'floor_fix'), ('FloorEnd', 'floor_fix_2'),
                 ('Border', 'fence_border'), ('FenceEnd', 'fence_extra'), ('WallFix', 'chase_missing_wall_fix'),
                 ('Wing1', 'gondola_wing_1'), ('Wing2', 'gondola_wing_2')]:
    a.add(key, ['baroness_' + src])

# Castillo: filas en el orden de `CastleClip`; columnas, las partes de la jerarquia `Castle`.
PARTS = ['MAIN', 'BLACK', 'WALL', 'TOP', 'BOTTOM', 'TEETH', 'LADY', 'LADY_TOP', 'ARM_L', 'ARM_R', 'BLINK']
OBJECT = {'MAIN': '', 'BLACK': 'CastleBlack', 'WALL': 'CastleWall', 'TOP': 'CastleTop', 'BOTTOM': 'CastleBottom',
          'TEETH': 'Teeth', 'LADY': 'BaronessPhase2', 'ARM_L': 'CastleLeftArm', 'ARM_R': 'CastleRightArm',
          'BLINK': 'Blink'}
TOP_BARONESS = ('BaronessPhase2/BaronessPhase2Top', 'path_0x9E7B058C_krhvphN')
CASTLE = [  # (animacion, partes que anima, en bucle)
    ('castle_idle', ['MAIN', 'BLACK', 'WALL', 'TOP', 'BLINK'], True),
    ('castle_open', ['MAIN', 'BLACK'], False),
    ('castle_open_loop', ['MAIN', 'BLACK', 'TOP', 'BOTTOM'], True),
    ('castle_close', ['MAIN', 'BLACK'], False),
    ('castle_transition_4', ['MAIN', 'LADY'], False),
    ('castle_transition_5', ['MAIN', 'LADY', 'WALL'], False),
    ('castle_transition_6', ['MAIN', 'LADY', 'LADY_TOP', 'WALL'], True),
    ('castle_transition_7', ['MAIN', 'LADY', 'WALL'], False),
    ('castle_transition_8', ['MAIN', 'LADY', 'WALL'], False),
    ('castle_transition_9', ['MAIN', 'LADY', 'WALL'], False),
    ('castle_transition_10', ['MAIN', 'LADY', 'LADY_TOP', 'WALL', 'ARM_L', 'ARM_R'], False),
    ('castle_transition_11', ['MAIN', 'LADY', 'LADY_TOP', 'ARM_L', 'ARM_R'], False),
    ('castle_chase', ['MAIN', 'BLACK', 'WALL', 'TOP', 'BOTTOM', 'TEETH', 'LADY', 'LADY_TOP'], True),
    ('castle_head_toss', ['MAIN', 'BLACK', 'WALL', 'TOP', 'BOTTOM', 'TEETH', 'LADY', 'LADY_TOP'], False),
    ('castle_phase_2_death', ['MAIN', 'WALL'], True),
    ('castle_death_easy', ['MAIN', 'WALL'], True),
]
for row, (name, parts, loop) in enumerate(CASTLE):
    for part in parts:
        if part == 'LADY_TOP':
            text = (UNITY / 'AnimationClip' / (PREFIX + name + '.anim')).read_text(encoding='utf8')
            path = next(p for p in TOP_BARONESS if p in text)
        else:
            path = OBJECT[part]
        clip(f'C{row}_{part}', name, path, loop)

# `Write Defaults`: lo que un clip no anima vuelve al sprite de la escena.
still('WallStill', 'baroness_castle_idle_wall_0001')
still('BlackStill', 'baroness_castle_open_black_0001')

clip('ArmChaseL', 'castle_phase_2_arms', 'CastleLeftArm', True)
clip('ArmChaseR', 'castle_phase_2_arms', 'CastleRightArm', True)
clip('ArmDeathL', 'castle_phase_2_death_arms', 'CastleLeftArm', True)
clip('ArmDeathR', 'castle_phase_2_death_arms', 'CastleRightArm', True)
clip('TeethOpen', 'castle_teeth_open', 'Teeth')
clip('TeethClose', 'castle_teeth_close', 'Teeth')
clip('Eyes', 'castle_eyes_open_loop', 'CastleEyes', True)
clip('EyesTop', 'castle_eyes_open_loop', 'CastleEyesTop', True)
clip('Defeat', 'castle_phase_2_death', 'BaronessPhase2/BaronessPhase2Dead', True)

# La Baronesa de la torre, en el orden de `LadyClip` (0 = escondida).
LADY = [None, ('intro_start', ''), ('intro', ''), ('pop_up', 'BaronessShootPoint'), ('idle', 'BaronessShootPoint'),
        ('shoot', 'BaronessShootPoint'), ('leave', 'BaronessShootPoint'), ('mad_start', 'BaronessPopOutPoint'),
        ('mad_loop', 'BaronessPopOutPoint'), ('mad_end', 'BaronessPopOutPoint'), ('to_idle_1', ''),
        ('to_idle_2', ''), ('transition_1', ''), ('transition_2', ''), ('transition_3', ''),
        ('death', 'BaronessShootPoint')]
for i, entry in enumerate(LADY):
    if entry:
        clip(f'Lady{i}', 'baroness_' + entry[0], entry[1],
             entry[0] in ('intro_start', 'idle', 'mad_loop', 'to_idle_2', 'transition_2', 'death'))
clip('Cane', 'baroness_transition_3_top', 'BaronessTopLayer')

# Tarjeta de derrota: la cara segun quien te gano (`BaronessLevel.BossPortrait`), en el orden de `boss_id`; 0 es la
# Baronesa. 100 pixeles por unidad.
faces = ['death_card_mugshot_' + x for x in ('baronesshead', 'gumball', 'waffle', 'candycorn', 'cupcake', 'jawbreaker')]
for name in faces:
    img, x, _, _, top = load_sprite(name, a.textures, a.sheets, 100)
    a.images[name] = dict(name=name, img=img, w=img.width, h=img.height, ox=round(x * 100), oy=-round(top * 100))
a.add('Portrait', faces)

a.extra.append('enum CastlePart { ' + ', '.join(PARTS) + ', PARTS };')
table('castle_part', [f'C{i}' for i in range(len(CASTLE))], PARTS)
table('lady_clip', [f'Lady{i}' for i in range(len(LADY))])
a.emit(True)
