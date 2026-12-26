"""Djimmi the Great: una pista por cada SpriteRenderer de scene_level_flying_genie, y sus prefabs.

Los clips del genio se llaman como `anim::Clip` del core mas la capa (`IdleBody`, `ChestInLid`...), para que
render_djimmi_boss.h los encuentre por el numero que da la vista. Las paginas van por fase (`group`): solo la primera
esta siempre cargada (platforms/pc/phase_assets.cpp).

El sarcofago y los rayos de las piramides dejan ver el espacio por un hueco (mat_stencil_mask): aqui se recorta el
hueco del dibujo y se guardan sus franjas, que render_djimmi_masks.h rellena por detras.
"""
import numpy as np
from PIL import Image
from unity_extract import load_sprite
from pack_isle2 import Atlas

a = Atlas('djimmi', r'genie|.*genie_|orb_bullet|marionette_spark|blimp_enemy_bullet|ch_schmup|shmup_|schmup_puff|'
          r'player_schmup|plane_hit|cuphead')
a.blanks = True
a.half = r'genie_ph3_hand_.*|genie_ph1_pillar_face_explode_.*'  # se dibujan al doble
G = 'anim_level_flying_genie_'


def clips(entries, prefix=G):
    for key, name, *track in entries:
        a.clip(key, prefix + name, *(track or ['']))


def holes(key, body, mask, *frames, band=4, across=False):
    """Un clip con el hueco recortado, y por cada cuadro sus franjas de `band` px: (franja, desde, hasta).

    `across`: franjas verticales, para el rayo, que es un hueco muy ancho y poco alto.
    """
    cut, first, spans = [], [0], []
    for f in frames:
        art, hole = a.sprite(body.format(f)), a.sprite(mask.format(f))
        alpha = Image.new('L', art['img'].size)
        alpha.paste(hole['img'].getchannel('A'), (hole['ox'] - art['ox'], hole['oy'] - art['oy']))
        rgba = np.array(art['img'])
        rgba[..., 3] = rgba[..., 3] * (255 - np.array(alpha, np.uint16)) // 255
        name = 'hueco_' + art['name']
        a.images[name] = dict(art, name=name, img=Image.fromarray(rgba))
        cut.append(name)
        solid = np.array(hole['img'].getchannel('A')) > 40
        solid, u, v = (solid.T, hole['oy'], hole['ox']) if across else (solid, hole['ox'], hole['oy'])
        for row in range(0, solid.shape[0], band):
            line = np.concatenate(([0], solid[row:row + band].any(0).astype(np.int8), [0]))
            edges = np.flatnonzero(np.diff(line)).tolist()
            gaps = [k for k in range(1, len(edges) - 1, 2) if edges[k + 1] - edges[k] < 6]
            edges = [e for k, e in enumerate(edges) if k not in gaps and k - 1 not in gaps]
            spans += [(v + row, u + p, u + q) for p, q in zip(edges[::2], edges[1::2])]
        first.append(len(spans))
    a.add(key, cut, 24)
    a.extra += [f'static constexpr int {key}Band = {band};', f'static constexpr int16_t {key}Spans[][3] = {{',
                *('    ' + ' '.join(f'{{{p}, {q}, {r}}},' for p, q, r in spans[i:i + 8])
                  for i in range(0, len(spans), 8)), '};',
                f'static constexpr uint16_t {key}First[] = {{{", ".join(map(str, first))}}};']


# ---- Siempre cargado: el avion (lo que no traen los atlas de Hilda) y el espacio
a.group('Common')
clips([('PuffA', 'puff_a'), ('PuffB', 'puff_b'), ('PuffC', 'puff_c'), ('ShrinkFx', 'shrink_effect_a'),
       ('Magnet', 'weapon_bomb_ex_a', 'Cuphead'), ('MagnetZap', 'weapon_bomb_ex_a', 'Zap'),
       ('MagnetPop', 'weapon_bomb_ex_die_a', 'Cuphead'),
       *[('MagnetTrail' + x.upper(), 'weapon_bomb_ex_trail_' + x) for x in 'abcdef']], 'anim_player_plane_')
clips([('Bomb', 'cuphead'), ('Blast', 'explosion'), ('BlastDust', 'explosion', 'Bottom')], 'anim_weapon_bomb_')
a.add('GrowFx', [f'player_schmup_morph_fx_grow_{i:04}' for i in range(1, 5)], 24)
a.add('HitDust', [f'plane_hit_fx_{i:04}' for i in range(1, 12)], 24)
a.add('HitSpark', [f'plane_hit_fx_b_{i:04}' for i in range(1, 10)], 24)
a.add('ParrySpark', [f'cuphead_slap_spark_{i:04}' for i in range(1, 10)], 24)
for i in (1, 2, 3):
    a.add(f'Space{i}', [f'genie_space_bg_{i:04}'])
clips([('Carpet', 'genie_idle_carpet', 'Bottom')])

# ---- Cofre
a.group('Chest')
clips([
    ('WaitBody', 'genie_intro_start'), ('AppearBody', 'genie_intro'), ('AppearEndBody', 'genie_intro_end'),
    ('IdleBody', 'genie_idle'), ('ChestInBody', 'chest_intro'), ('ChestInBox', 'chest_intro', 'Chest'),
    ('ChestInLid', 'chest_intro', 'ChestTop'), ('ChestIdleBody', 'genie_chest_idle'),
    ('ChestBox', 'chest_idle', 'Chest'), ('ChestLid', 'chest_idle', 'ChestTop'), ('SkullBody', 'skull_attack_start'),
    ('ChestOutBody', 'chest_outro'), ('ChestOutBox', 'chest_outro', 'Chest'), ('ChestOutUnder', 'chest_outro', 'Bottom'),
    ('MeditateBody', 'genie_meditate'), ('Puff', 'smoke_puff_start'), ('PuffLoop', 'smoke_puff'),
])
n = len(a.anims)
clips([('AppearEndTop', 'genie_intro_end', 'Top')])
a.moved(n, a.curve(G + 'genie_intro_end', 'Top'))
clips([
    ('SwordBoil', 'scimitar_boil'), ('SwordBoilPink', 'scimitar_boil_pink'), ('SwordSpin', 'scimitar_spin'),
    ('SwordSpinPink', 'scimitar_spin_pink'), ('SwordAttack', 'scimitar_attack'),
    ('SwordAttackPink', 'scimitar_attack_pink'), ('SwordFx', 'scimitar_fx', 'FX'), ('SwordFxPink', 'scimitar_fx_pink', 'FX'),
    # en el orden de `Variation`, el numero que sortea FlyingGenieLevelGem
    ('Gems', 'treasure_urn'), ('GobletA', 'treasure_goblet_a'), ('GobletB', 'treasure_goblet_b'),
    ('RingA', 'treasure_ring_a'), ('RingB', 'treasure_ring_b'), ('RingC', 'treasure_ring_c'),
    ('Blue', 'treasure_gem_blue'), ('Green', 'treasure_gem_green'), ('Yellow', 'treasure_gem_yellow'),
    ('Rose', 'treasure_gem_pink'),
    ('Sphinx', 'sphinx_idle'), ('SphinxSplit', 'sphinx_split'), ('SphinxFx', 'sphinx_split', 'FX'),
    ('SplitLeft', 'sphinx_split', 'Sphinx_Left'), ('SplitRight', 'sphinx_split', 'Sphinx_Right'),
    ('HalfLeft', 'sphinx_halves', 'Sphinx_Left'), ('HalfRight', 'sphinx_halves', 'Sphinx_Right'),
    ('Cat', 'scarab_idle', 'Sprite'), ('CatPink', 'scarab_idle_pink', 'Sprite'),
    ('SkullIn', 'skull_projectile_flames_once'), ('SkullInFlames', 'skull_projectile_flames_once', 'Flames'),
    ('Skull', 'skull_projectile'), ('SkullFlames', 'skull_projectile', 'Flames'),
])

# ---- Columnas: cada bloque con su version en sombra. `A`..`E` son PickBlock 1..5; `B` es la cabeza de Djimmi
a.group('Pillars')
for x in 'abcde':
    dark = 'Dark_GenieHead' if x == 'b' else 'Block_Dark'
    clips([('Block' + x.upper(), 'pillar_' + x), ('BlockDark' + x.upper(), 'pillar_' + x, dark)])
clips([('HeadPop', 'pillar_explode'), ('Saw', 'bouncer', 'Sprite'), ('SawDark', 'bouncer', 'Sprite/Sprite_Dark')])
for x in 'ab':
    a.add('Base' + x.upper(), [f'genie_bg_pillars_base_{x}_sunny'])
    a.add('BaseDark' + x.upper(), [f'genie_bg_pillars_base_{x}_shady'])

# ---- Sarcofago
a.group('Coffin')
OPEN = 'genie_ph1_tomb_opening_{:04}'
clips([('TombIn', 'genie_casket_intro', 'Tomb'), ('TombInUnder', 'genie_casket_intro'),
       ('TombOpen', 'genie_casket_open_start', 'Tomb'), ('TombClose', 'genie_casket_close', 'Tomb'),
       ('TombCry', 'genie_casket_cry', 'Tomb')])
# el hueco existe del cuadro 7 al 20 de `tomb_opening`
holes('TombHole', OPEN, 'mask_' + OPEN, *range(8, 21))
clips([('GoopIn', 'genie_goop_intro'), ('Goop', 'genie_goop_idle'), ('GoopAttack', 'genie_goop_attack'),
       ('GoopStars', 'genie_goop_attack', 'Top'), ('GoopDeath', 'genie_goop_death'),
       ('EyeTop', 'eye_projectile_top'), ('EyeBottom', 'eye_projectile_bottom')])
for key, name in (('Classic', 'classic'), ('Chomper', 'chomper'), ('Grabby', 'grabby')):
    clips([(key, 'mummy_' + name), (key + 'Purple', 'mummy_' + name, 'Purple')])
clips([('MummyPop', 'confetti_spark_fx')])
for x in ('a1', 'a2', 'b1', 'b2', 'c1', 'c2'):
    clips([('Confetti' + x.upper(), 'confetti_' + x), ('Confetti' + x.upper() + 'Purple', 'confetti_' + x, 'Purple')])
# borde izquierdo de ENEMY_MASK (tapa al goop y a las momias dentro del sarcofago), una fila cada 8 px desde arriba
lip = a.sprite('enemymask_genie_ph1_tomb_opening_0018')
alpha = np.array(lip['img'].getchannel('A'))
edge = [(lip['ox'] + int(np.argmax(row > 20)), lip['ox'] + int(np.argmax(row > 235))) if (row > 235).any()
        else (lip['ox'] + lip['w'],) * 2 for row in alpha[::8]]
a.extra += [f'static constexpr int LIP_TOP = {-lip["oy"]};', 'static constexpr int16_t LIP[][2] = {',
            *('    ' + ' '.join(f'{{{p}, {q}}},' for p, q in edge[i:i + 12]) for i in range(0, len(edge), 12)), '};']

# ---- Transformacion y marioneta
a.group('Puppet')
clips([('HeadTurnBody', 'genie_meditate_headroll_start'), ('HeadRollBody', 'genie_meditate_headroll_loop'),
       ('Spiral', 'genie_meditate_headroll_loop', 'Top'), ('MorphBody', 'genie_morph'), ('MorphTop', 'genie_morph', 'Top'),
       ('MorphUnder', 'genie_morph', 'Bottom'), ('PuppetInBody', 'genie_marionette_intro'),
       ('PuppetIdleBody', 'genie_marionette_idle'), ('AimInBody', 'genie_marionette_attack_start'),
       ('AimBody', 'genie_marionette_attack'), ('AimOutBody', 'genie_marionette_attack_end'),
       ('PuppetDeathBody', 'genie_marionette_death')])
n = len(a.anims)
a.add('Spark', [f'marionette_spark_{i:04}' for i in (2, 3, 4, 5)] * 2, 24)
a.moved(n, a.curve(G + 'genie_marionette_attack', 'Spark'))
a.extra += ['static constexpr float SPIRAL_AT[][2] = {' + ', '.join(
    f'{{{x:.1f}f, {y:.1f}f}}' for x, y in a.curve(G + 'genie_meditate_headroll_loop', 'Top')) + '};']
clips([('HatIdle', 'hat_idle'), ('HatIn', 'hat_attack_intro'), ('HatAttack', 'hat_attack'),
       ('HatFx', 'hat_attack', 'FX'), ('HatBoil', 'hat_attack_boil'), ('HatOut', 'hat_attack_outro'),
       ('Ghost', 'genie_marionette_blue_projectile'), ('GhostPink', 'genie_marionette_pink_projectile'),
       ('Stream', 'gemini_projectile'), ('StreamTail', 'gemini_projectile', 'FlyingBlimp_GeminiProjectile (1)')])
clips([('ChildA', 'bullet_1'), ('ChildB', 'bullet_2'), ('ChildC', 'bullet_3'), ('ChildFx', 'effect_1')],
      'anim_level_flying_blimp_enemy_')

# ---- Ruta secreta: el titere pequeño
a.group('Tiny')
clips([('HandPuppetBody', 'genie_morph_puppet'), ('HandPuppetLoopBody', 'genie_morph_puppet_loop'),
       ('StringA', 'genie_morph_puppet_loop', 'Top'), ('StringB', 'genie_morph_puppet_loop', 'Top2'),
       ('Dino', 'genie_morph_puppet_loop', 'Puppet_Dino'), ('Robot', 'genie_morph_puppet_loop', 'Puppet_Robot'),
       ('Rock', 'genie_morph_puppet_loop', 'Puppet_Rock')])
P = G + 'genie_puppet_'
clips([('TinyIn', 'intro'), ('TinyDance', 'dance', 'Sprite'),
       ('TinyWarnUp', 'up_warning_shot', 'Sprite'), ('TinyWarnUpSmokeA', 'up_warning_shot', 'SpriteTop'),
       ('TinyWarnUpSmokeB', 'up_warning_shot', 'SpriteTop2'),
       ('TinyWarnDown', 'down_warning_shot', 'Sprite'), ('TinyWarnDownSmokeA', 'down_warning_shot', 'SpriteTop_Flipped'),
       ('TinyWarnDownSmokeB', 'down_warning_shot', 'SpriteTop_Flipped2'),
       ('TinyBoil', 'up_delay', 'Sprite'), ('TinyString', 'down_shoot', 'SpriteBottom'),
       ('TinyDeath', 'death_start', 'Sprite'), ('TinyDead', 'death_loop', 'Sprite')], P)
# de arriba a abajo: cabeza apuntando, cuerpo y cabeza al disparar
AIMS = ('up', 'up_right', 'right', 'down_right', 'down')
for key, track in (('TinyAim', 'SpriteTop'),):
    clips([(key + str(i), d + '_delay', track) for i, d in enumerate(AIMS)], P)
clips([('TinyShoot' + str(i), d + '_shoot', 'Sprite') for i, d in enumerate(AIMS)], P)
clips([('TinyShootHead' + str(i), d + '_shoot', 'SpriteTop') for i, d in enumerate(AIMS)], P)
# giros de la cabeza entre dos direcciones vecinas, en el mismo sentido
clips([('TinyTurn' + str(i), d + '_warning', 'SpriteTop') for i, d in enumerate(AIMS[1:])], P)
clips([('TinyShot', 'puppet_bullet'), ('TinyShotPink', 'puppet_bullet_pink'), ('TinyShotFx', 'puppet_shot_fx'),
       ('SparkBlueA', 'puppet_bullet_blue_spark_A'), ('SparkBlueB', 'puppet_bullet_blue_spark_B'),
       ('SparkRedA', 'puppet_bullet_pink_spark_A'), ('SparkRedB', 'puppet_bullet_pink_spark_B')])

# ---- Djimmi gigante
a.group('Giant')
clips([('GiantInBody', 'genie_giant_intro'), ('GiantSettleBody', 'genie_giant_idle_start'),
       ('GiantIdleBody', 'genie_giant_idle'), ('GiantAttackBody', 'genie_giant_attack'),
       ('GiantDeathBody', 'genie_giant_death'), ('GiantPuff', 'genie_giant_puff'),
       ('HandBack', 'genie_giant_hands', 'HandBottom'), ('HandFront', 'genie_giant_hands', 'HandTop'),
       ('PyramidIdle', 'pyramid_idle_eyes_closed'), ('PyramidOpen', 'pyramid_open_start'),
       ('PyramidWarn', 'pyramid_open_warning'), ('PyramidShootIn', 'pyramid_open_shoot_start'),
       ('PyramidShoot', 'pyramid_open_shoot_loop'), ('PyramidEnd', 'pyramid_open_end'),
       ('StoneIn', 'ring_start'), ('Stone', 'ring_loop'), ('StoneInPink', 'ring_pink_start'),
       ('StonePink', 'ring_pink_loop')])
holes('Laser', 'genie_pyramid_laser_{:04}', 'mask_genie_pyramid_laser_{:04}',
      *range(1, 7), *range(11, 16), *range(7, 11), band=10, across=True)
a.emit()

# ---- Fondo: la camara gira alrededor del oasis, asi que lo lejano va a la derecha y lo cercano a la izquierda.
# El desierto va aparte (pack_djimmi_dunes.py): son 288 cuadros de pantalla completa.
a.half = 'nada'
for key, name in (('Sky', 'sky_loop'), ('Mount', 'mountains_sunny'), ('MountDark', 'mountains_shady')):
    a.split(key, 'genie_bg_' + name)
for key, name in (('Forest', 'forest'), ('Bricks', 'pillars_bricks_btm'), ('Hiero', 'pillars_tophieroglyphs')):
    a.add(key, [f'genie_bg_{name}_sunny'])
    a.add(key + 'Dark', [f'genie_bg_{name}_shady'])
a.add('Trees', [f'genie_bg_tree_sunny_{i:04}' for i in (1, 2)])
a.add('TreesDark', [f'genie_bg_tree_shady_{i:04}' for i in (1, 2)])
# TreeSpawner trae cinco palmeras con peso 0: con eso solo alterna las dos primeras.
# BG_Gradient multiplica: se guarda con el color ya multiplicado por su alfa, como pide SDL_BLENDMODE_MUL
shade = a.sprite('genie_bg_dark_gradient_multiply')
rgba = np.array(shade['img'].convert('RGBA'))
rgba[..., :3] = rgba[..., :3].astype(np.uint16) * rgba[..., 3:] // 255
a.images['sombra'] = dict(shade, name='sombra', img=Image.fromarray(rgba))
a.add('Shade', ['sombra'])
# Tarjeta de derrota: una cara por fase, en el orden de FlyingGenieLevel.BossPortrait (shared/render_djimmi_card.h).
# Aqui son 100 px por unidad.
faces = ['death_card_mugshot_' + x for x in ('genie1', 'geniepillar', 'geniecasket', 'marionette', 'genie3')]
for name in faces:
    img, x, _, _, top = load_sprite(name, a.textures, a.sheets, 100)
    a.images[name] = dict(name=name, img=img, w=img.width, h=img.height, ox=round(x * 100), oy=-round(top * 100))
a.add('Portrait', faces)
a.emit(True)
