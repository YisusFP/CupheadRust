"""Atlas de Werner Werman para PC: assets/mouse_atlas_*.qoi por fase y assets/mouse_bg_atlas_*.qoi.

Los clips salen de los .anim, con sus tiempos y sus cuadros en blanco. `shared/render_mouse*.h` pone el orden de capas.
"""
import re

from pack_isle2 import Atlas
from unity_extract import load_sprite

PREFIXES = r'(can_|cat_|mouse_|ghost_|big_cloud_fx|xs_explosion_light|death_card_mugshot_)'
# Dibujos fijos en la pantalla: lo que pasa del borde (con la camara y las sacudidas) nunca se ve.
FIXED = r'(cat_intro|cat_wall|mouse_bg_|mouse_can_explode_0)'
EDGE_X, EDGE_Y = 682, 370
# Desplazamiento de cada uno respecto al centro del nivel (la explosion puede ir en espejo: sobra a los dos lados).
AT = {'cat_intro': (14, 70), 'mouse_can_explode': (0, -134)}


class MouseAtlas(Atlas):
    def __init__(self):
        super().__init__('mouse', PREFIXES)
        self.blanks = True

    def sprite(self, name):
        fresh = name not in self.images
        a = super().sprite(name)
        if fresh and name.startswith('death_card_'): # retratos a 100 pixeles por unidad; el resto va a 1
            img, x, _, _, top = load_sprite(name, self.textures, self.sheets, 100)
            a.update(img=img, w=img.width, h=img.height, ox=round(x * 100), oy=-round(top * 100))
        if fresh and re.match(FIXED, name) and a['w'] > 900:
            dx, dy = next((v for k, v in AT.items() if name.startswith(k)), (0, 0))
            left = max(0, -EDGE_X - dx - a['ox'])
            top = max(0, -EDGE_Y + dy - a['oy'])
            right = min(a['w'], EDGE_X - dx - a['ox'])
            bottom = min(a['h'], EDGE_Y + dy - a['oy'])
            img = a['img'].crop((left, top, right, bottom))
            x, y, right, bottom = img.getbbox() or (0, 0, 1, 1)
            img, left, top = img.crop((x, y, right, bottom)), left + x, top + y
            a.update(img=img, w=img.width, h=img.height, ox=a['ox'] + left, oy=a['oy'] + top)
        return a

    def halves(self, key, name, path):
        """Clip de dibujos muy anchos partido en dos, `key`L y `key`R: asi caben tres por fila en cada pagina."""
        self.clip(key, name, path)
        _, start, count, fps, loop = self.anims.pop()
        source = self.items[start:]
        del self.items[start:]
        for suffix in 'LR':
            self.anims.append((key + suffix, len(self.items), count, fps, loop))
            for a in source:
                half = a['name'] + '#' + suffix
                if half not in self.images:
                    cut = a['w'] // 2 if a['w'] > 900 else a['w']
                    # se pisan 2 px para que no se note la union
                    x0, x1 = (0, cut) if suffix == 'L' else (max(cut - 2, 0) if cut < a['w'] else cut, a['w'])
                    self.images[half] = dict(self.sprite('(vacio)'), name='(vacio)') if x0 == x1 else dict(
                        a, name=half, img=a['img'].crop((x0, 0, x1, a['h'])), w=x1 - x0, ox=a['ox'] + x0)
                self.items.append(self.images[half])

    def level(self, entries, prefix='anim_level_mouse_'):
        for key, name, *path in entries:
            self.clip(key, prefix + name, path[0] if path else '')


def actors():
    a = MouseAtlas()

    a.group('Always')
    a.add('MugMain', ['death_card_mugshot_mouse1'])
    a.add('MugBroken', ['death_card_mugshot_mouse2'])
    a.add('MugCat', ['death_card_mugshot_cat'])
    a.clip('Puff', 'anim_explosion_small_light_skipframes')
    a.level([('SpringFlip', 'spring_flip'), ('SpringLand', 'spring_land'), ('SpringBoil', 'spring_boil'),
             ('SpringLaunch', 'spring_launch'), ('SpringDeath', 'spring_death'), ('Peek', 'bg_cat_peeking_left')])

    a.group('CanSet')
    a.level([('CanUp', 'idle_up'), ('CanBack', 'idle_up', 'Back'), ('CanShade', 'idle_up', 'Shadow'),
             ('Drop', 'intro_down'), ('DropBack', 'intro_down', 'Back'), ('DropShade', 'intro_down', 'Shadow'),
             ('CanIdle', 'idle_down'),
             ('Move', 'move'), ('MoveBack', 'move', 'Back'), ('MoveShade', 'move', 'Shadow'),
             ('Dash', 'dash_start'), ('DashBack', 'dash_start', 'Back'), ('DashShade', 'dash_start', 'Shadow'),
             ('DashFist', 'dash_start', 'Mouse'), ('DashLoop', 'dash_loop'),
             ('DashEnd', 'dash_end'), ('DashEndBack', 'dash_end', 'Back'), ('DashEndShade', 'dash_end', 'Shadow'),
             ('Swell', 'explode'), ('SwellBack', 'explode', 'Back'), ('SwellShade', 'explode', 'Shadow'),
             ('SwellRat', 'explode', 'Mouse_In'), ('Boom', 'explode', 'Explosion'),
             ('Intro', 'intro', 'Mouse_In'),
             ('CannonStart', 'cannon_start', 'Mouse_In'), ('CannonIdle', 'cannon_idle', 'Mouse_In'),
             ('CannonShoot', 'cannon_shoot', 'Mouse_In'), ('CannonEnd', 'cannon_end', 'Mouse_In'),
             ('Catapult', 'catapult_idle', 'Catapult'), ('Pump', 'catapult_idle', 'Catapult/Pump'),
             ('CatapultPump', 'catapult_pump', 'Catapult'), ('PumpPump', 'catapult_pump', 'Catapult/Pump'),
             ('CatapultLoop', 'catapult_pump_loop', 'Catapult'),
             ('CatapultShoot', 'catapult_shoot', 'Catapult'), ('PumpShoot', 'catapult_shoot', 'Catapult/Pump')],
            'animator_level_mouse_can_')
    a.add('Wheels', [f'can_wheels_move_{n:04d}' for n in range(1, 13)])
    a.level([('Cherry', 'cherrybomb'), ('CherryBurst', 'cherrybomb_explosion'), ('FireIntro', 'cherrybomb_fire_intro'),
             ('FireLeft', 'cherrybomb_fire_loop'), ('FireRight', 'cherrybomb_fire_loop_v2'),
             ('Cloud', 'cherrybomb_smoke')])
    a.level([('BallBolt', 'bolt'), ('BallNut', 'nut'), ('BallGum', 'gum'), ('BallCap', 'cap'), ('BallCoin', 'coin')],
            'anim_level_mouse_can_catapult_projectile_')

    a.group('BrokenSet')
    a.level([('Cart', 'cart_move'), ('CartShade', 'cart_move', 'Shadow'),
             ('CartIdle', 'cart_idle'), ('CartIdleShade', 'cart_idle', 'Shadow'),
             ('TinFront', 'can_idle', 'Mouse/CanFront'), ('TinBack', 'can_idle', 'Mouse/CanBack'),
             ('Cannon', 'cannon_idle', 'Mouse/LeftCannon'),
             ('ScissorUp', 'scissor_going_up', 'Scissor'), ('ScissorDown', 'scissor_going_down', 'Scissor'),
             ('RatDown', 'mouse_down_idle', 'Mouse'), ('RatUpStart', 'mouse_up_start', 'Mouse'),
             ('RatUpLoop', 'mouse_up_loop', 'Mouse'), ('RatUpEnd', 'mouse_up_end', 'Mouse'),
             ('RatUp', 'mouse_up_idle', 'Mouse'), ('RatDownStart', 'mouse_down_start', 'Mouse'),
             ('RatDownLoop', 'mouse_down_loop', 'Mouse'), ('RatDownEnd', 'mouse_down_end', 'Mouse'),
             ('RatDying', 'mouse_dying', 'Mouse'),
             ('FlameCharge', 'flame_charge', 'Mouse/LeftFlame/LeftFlameSprite'),
             ('FlameStart', 'flame_transition', 'Mouse/LeftFlame/LeftFlameSprite'),
             ('FlameLoop', 'flame_loop', 'Mouse/LeftFlame/LeftFlameSprite'),
             ('FlameEnd', 'flame_end', 'Mouse/LeftFlame/LeftFlameSprite')], 'anim_level_mouse_broken_can_')
    for letter in 'abcdef':
        a.clip('Saw' + letter.upper(), 'anim_level_mouse_saw_blade_idle_' + letter, 'Saw')
    for letter in 'abcdef':
        a.clip('SawHot' + letter.upper(), 'anim_level_mouse_saw_blade_attack_' + letter, 'Saw')
    for letter in 'abcdefgh':
        a.clip('Stick' + letter.upper(), 'anim_level_mouse_saw_stick_idle_' + letter, 'Stick')

    a.group('EntranceSet')
    a.level([('CatRise', 'cat_intro_start', 'Body'), ('CatEnter', 'cat_intro', 'HeadRoot/Head')])
    for key, path in [('CatBreak', 'HeadFront'), ('WallBurst', 'Explosion'), ('WallPieces', 'Wall')]:
        a.halves(key, 'anim_level_mouse_cat_intro', path)

    a.group('CatSet')
    head, blink = 'HeadRoot/Head', 'HeadRoot/Blink'
    a.level([('Body', 'body_idle', 'Body'), ('ArmL', 'body_idle', 'LeftArmRoot/LeftArm'),
             ('ArmR', 'body_idle', 'RightArmRoot/RightArm'),
             ('HeadIdle', 'head_idle_left', head), ('HeadBack', 'head_idle_left_back', head),
             ('Blink', 'head_idle_left', blink), ('BlinkBack', 'head_idle_left_back', blink),
             ('ClawStart', 'claw_left_start', head), ('Claw', 'claw_left', head), ('ClawEnd', 'claw_left_end', head),
             ('JailStart', 'head_jail_start', head), ('JailLoop', 'head_jail_loop', head),
             ('JailEnd', 'head_jail_end', head),
             ('TailIdle', 'tail_idle_right', 'TailRoot/Tail'), ('TailSwitch', 'tail_switch_to_left', 'TailRoot/Tail'),
             ('PawRaise', 'paw_attack_start'), ('PawSlap', 'paw_attack_main'), ('PawHit', 'paw_attack_hit'),
             ('PawLeaveStart', 'paw_leave_start'), ('PawLeave', 'paw_leave'),
             ('DeadBody', 'body_death', 'Body'), ('DeadHead', 'head_death_start', head),
             ('DeadFront', 'head_death_start', 'HeadFront'), ('DeadDust', 'head_death_start', 'Explosion'),
             ('DeadLoop', 'head_death_loop', 'HeadFront')], 'anim_level_mouse_cat_')
    a.level([('GhostIntro', 'ghost_intro'), ('GhostIdleA', 'ghost_idle_a'), ('GhostIdleB', 'ghost_idle_b'),
             ('GhostDeath', 'ghost_death')])
    for color in ('blue', 'pink'):
        key = color.title()
        a.level([(key + 'Start', f'ghost_attack_{color}_start'), (key + 'Loop', f'ghost_attack_{color}_loop'),
                 (key + 'Fire', f'ghost_attack_{color}_fire')])
        a.level([(key + 'BallIntro', 'intro', 'Sprite'), (key + 'Ball', 'idle', 'Sprite'),
                 (key + 'BallDeath', 'death', 'Sprite')], f'anim_level_mouse_ghost_{color}_ball_')
    for letter in 'abc':
        a.level([('Wood' + letter.upper(), 'wood_piece_' + letter)])
    for letter in 'abc':
        a.level([('WoodDeath' + letter.upper(), f'wood_piece_{letter}_death')])
    a.emit()


def scenery():
    a = MouseAtlas()
    a.group('Scenery')
    for key, name in [('Room', 'background'), ('Wall1', 'phase_1_wall'), ('Wall2', 'phase_2_wall'),
                      ('Wall3A', 'phase_3_wall_a'), ('Wall3B', 'phase_3_wall_b'), ('FloorFront', 'phase_1_wall_MASK'),
                      ('FrontA', 'foreground_a'), ('FrontB1', 'foreground_b1'), ('FrontB2', 'foreground_b2'),
                      ('Broken3A', 'phase_3_foreground_a'), ('Broken3B1', 'phase_3_foreground_b1'),
                      ('Broken3B2', 'phase_3_foreground_b2'),
                      ('BulletA', 'bullet_a'), ('BulletB', 'bullet_b'), ('BulletC', 'bullet_c'),
                      ('BulletD', 'bullet_d'), ('Die', 'die'), ('BlueSpool', 'blue_stool'), ('Table', 'table'),
                      ('ThimbleA', 'thimble_a'), ('ThimbleB', 'thimble_b'), ('RedSpool', 'red_stool')]:
        a.add(key, ['mouse_bg_' + name])
    a.clip('Shelf', 'anim_level_mouse_bg_wall_phase_2_start', 'wall_bg_platform')
    a.emit(bg=True)


if __name__ == '__main__':
    actors()
    scenery()
