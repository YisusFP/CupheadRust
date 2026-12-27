"""Atlas de Phantom Express para PC (assets/train_atlas_*.png y assets/train_bg_atlas_*.png).

Los clips salen de los .anim. El fondo trae tiras de hasta 6452 px: se parten en trozos de `TILE` px que
`train_bg::Layer` vuelve a juntar al dibujar.
"""
from pack_isle2 import Atlas
from unity_extract import load_sprite

PREFIXES = r'(train|traincar|phantom_|hand_car|caboose|brick_|specter_|skele|lollipop_|pumpkin_|ghost_|lightning_|pink_skull|wax_ghost|pirate_squidfx|death_card_mugshot_)'
TILE = 1024


class TrainAtlas(Atlas):
    def sprite(self, name):
        fresh = name not in self.images
        a = super().sprite(name)
        if fresh and name.startswith('death_card_'):  # retratos a 100 pixeles por unidad; el resto va a 1
            img, x, _, _, top = load_sprite(name, self.textures, self.sheets, 100)
            a.update(img=img, w=img.width, h=img.height, ox=round(x * 100), oy=-round(top * 100))
        return a

    def play(self, key, name, path=0, fps=None, loop=None, prefix='anim_level_train_'):
        """`clip` sobre los .anim del tren; `loop` corrige los que no repiten en el Animator."""
        self.clip(key, prefix + name, path)
        key, start, count, rate, loops = self.anims.pop()
        self.anims.append((key, start, count, fps or rate, loops if loop is None else loop))

    def strip(self, key, name):
        """Capa del fondo: un clip con un cuadro por trozo, cada uno con su desplazamiento."""
        src = self.sprite(name)
        names = []
        for i, x in enumerate(range(0, src['w'], TILE)):
            img = src['img'].crop((x, 0, min(src['w'], x + TILE), src['h']))
            part = f'{name}#{i}'
            self.images[part] = dict(name=part, img=img, w=img.width, h=img.height, ox=src['ox'] + x, oy=src['oy'])
            names.append(part)
        self.add(key, names)
        self.widths.append((key, src['w']))


def actors():
    a = TrainAtlas('train', PREFIXES)
    a.blanks = True

    a.group('Stage')
    a.play('Caboose', 'caboose_idle', '')
    a.play('CabooseWindows', 'caboose_idle', 'Windows')
    a.play('CabooseWheels', 'caboose_wheels', 'Wheels')
    a.add('CabooseShadow', ['caboose_shadow_0001'])
    a.play('Car', 'passenger_car_idle')
    a.play('CarWindows', 'passenger_car_windows_idle', 'Windows')
    a.add('CarShadow', ['traincar_shadow_0001'])
    for letter in 'AB':  # el C son los canones
        src = 'passenger_car_idle_destroyed_' + letter.lower()
        a.play('CarBroken' + letter, src, '')
        a.play('CarBroken' + letter + 'Back', src, 'Back')
    for pose in 'AB':
        for letter in 'ABC':
            a.play(f'Rider{letter}{pose}', f'passenger_{letter}_pose_{pose}', '')
    a.play('CarCannons', 'passenger_car_idle_destroyed_c', '')
    a.play('CarCannonsBack', 'passenger_car_idle_destroyed_c', 'Back')
    a.play('PlateFront', 'plate_front')
    a.play('PlateSideA', 'plate_side_a')
    a.play('PlateSideB', 'plate_side_b')
    a.play('SignA', 'sign_a')
    a.play('SignB', 'sign_b')
    a.play('CartTop', 'hand_car_idle', '')
    a.play('CartBottom', 'hand_car_idle', 'Sprites/Bottom')
    a.play('CartWheels', 'hand_car_idle', 'Sprites/Wheels')
    a.add('CartShadow', ['hand_car_shadow_0001'])
    a.play('ValveOn', 'hand_car_valves_idle_on', 'Sprites/Valve_Left/Pink')
    a.play('ValveSpin', 'hand_car_valves_spin', 'Sprites/Valve_Left')
    a.play('ValveLines', 'hand_car_valves_effect_idle', 'Sprites/Valve_Left/Lines')
    for letter in 'ABC':
        a.play('Spark' + letter, 'hand_car_valves_spark_' + letter, loop=False)
    a.play('Pumpkin', 'pumpkin_idle')
    a.add('Portrait', [f'death_card_mugshot_{who}' for who in ('eyeballghost', 'skeleton', 'lollipopghost', 'ghosttrain')])
    a.play('PumpkinDie', 'pumpkin_die', loop=False)
    a.play('Brick', 'pumpkin_brick_idle')
    a.play('BrickFall', 'pumpkin_brick_fall')
    a.play('BrickDie', 'pumpkin_brick_die', loop=False)
    a.play('ExplodeA', 'passenger_car_explode_a_a', loop=False)
    a.play('ExplodeB', 'passenger_car_explode_b_a', loop=False)

    a.group('Specter')
    a.play('SpecterIntro', 'blindspecter_intro', loop=False)
    a.play('SpecterIdle', 'blindspecter_idle')
    a.play('SpecterAttackStart', 'blindspecter_attack_start', loop=False)
    a.play('SpecterAttack', 'blindspecter_attack_loop')
    a.play('SpecterAttackEnd', 'blindspecter_attack_end', loop=False)
    a.play('SpecterDeath', 'blindspecter_death')
    a.play('Eye', 'blindspecter_eye_idle', 'Sprite')
    a.play('EyeDie', 'blindspecter_eye_die', 'Sprite', loop=False)
    a.play('EyeBounce', 'blindspecter_eye_effect_a', loop=False)

    a.group('Skeleton')
    for key, name in [('HeadIntro', 'intro'), ('HeadIdle', 'idle')]:
        a.play(key, 'skeleton_head_' + name, '', loop=name == 'idle')
        a.play(key + 'Top', 'skeleton_head_' + name, 'Top', loop=name == 'idle')
    a.play('HeadOut', 'skeleton_head_out', loop=False)
    a.play('HeadDeath', 'skeleton_head_death', loop=False)
    a.play('HeadDeathLoop', 'skeleton_head_death_loop')
    a.play('HandIdle', 'skeleton_hand_idle')
    a.play('HandIntro', 'skeleton_hand_intro', loop=False)
    a.play('HandSlap', 'skeleton_hand_slap', '', loop=False)
    a.play('HandSlapTop', 'skeleton_hand_slap', 'Top', loop=False)
    a.play('HandHold', 'skeleton_hand_slap_hold', '')
    a.play('HandHoldTop', 'skeleton_hand_slap_hold', 'Top')
    a.play('HandOut', 'skeleton_hand_slap_out', '', loop=False)
    a.play('HandOutTop', 'skeleton_hand_slap_out', 'Top', loop=False)
    a.play('HandDeath', 'skeleton_hand_death', loop=False)
    a.play('SlapFx', 'skeleton_slap_effect_a', '', loop=False)
    a.play('SlapFxBack', 'skeleton_slap_effect_a', 'Back', loop=False)

    a.group('Ghouls')
    a.play('GhoulIntro', 'lollipop_ghoul_intro', '', loop=False)
    for key, name in [('GhoulIdle', 'idle'), ('GhoulStart', 'attack_start'), ('GhoulEnd', 'attack_end')]:
        a.play(key, 'lollipop_ghoul_' + name, '', loop=name == 'idle')
        a.play(key + 'Top', 'lollipop_ghoul_' + name, 'Top', loop=name == 'idle')
    a.play('GhoulCharge', 'lollipop_ghoul_attack_charge_loop')
    a.play('GhoulRelease', 'lollipop_ghoul_attack_charge_end')
    a.play('GhoulNeck', 'lollipop_ghoul_attack_loop', '')
    a.play('GhoulHead', 'lollipop_ghoul_attack_loop', 'Head')
    a.play('GhoulHeadTop', 'lollipop_ghoul_attack_loop', 'Head/Top')
    a.play('GhoulDieNeck', 'lollipop_ghoul_die', '', loop=False)
    a.play('GhoulDieHead', 'lollipop_ghoul_die', 'Head', loop=False)
    bolt = dict(prefix='animator_level_train_lollipop_')
    for stage in ('start', 'loop', 'end'):
        up = stage.title()
        a.play('Zap' + up, 'lightning_bolts_' + stage, 'Bolts', loop=stage == 'loop', **bolt)
        a.play('Sine' + up, 'lightning_sine_' + stage, '', loop=stage == 'loop', **bolt)
        a.play('BoltDust' + up, 'lightning_dust_' + stage, 'Dust', loop=stage == 'loop', **bolt)
    a.play('BoltFlame', 'flame_fx', 'Flame', **bolt)
    a.play('BoltSpark', 'spark_fx', 'Spark1', **bolt)
    a.play('BurstA', 'burst_fx', 'Bursts/Burst1', **bolt)
    a.play('BurstB', 'burst_fx', 'Bursts/Burst2', **bolt)
    for key, path in [('CannonL', 'Left'), ('CannonM', 'Middle'), ('CannonR', 'Right')]:
        a.play(key, 'cannon_idle', path)
        a.play(key + 'Shoot', 'cannon_shoot_' + {'L': 'left', 'M': 'middle', 'R': 'right'}[key[-1]], path, loop=False)
    a.play('CannonSmoke', 'lollipop_cannon_smoke', loop=False)
    a.play('GhostIntro', 'lollipop_cannon_ghost_intro')
    a.play('Ghost', 'lollipop_cannon_ghost_attack')
    a.play('GhostDie', 'lollipop_cannon_ghost_death', loop=False)
    a.play('Skull', 'cannon_ghost_skull_fall')
    a.play('SkullDie', 'cannon_ghost_skull_die', loop=False)

    a.group('Engine')
    a.play('CarEngine', 'engine_car_idle', '')
    a.play('CarEngineTop', 'engine_car_idle', 'Top')
    a.play('CarEngineWheels', 'engine_car_idle', 'Wheels')
    a.play('CarEngineBackWheels', 'engine_car_idle', 'Wheels_Back')
    a.add('CarEngineShadow', ['phantom_train_loop_shadow_0001'])
    for letter in 'abc':
        a.play('RunDust' + letter.upper(), 'engine_run_dust_' + letter, loop=False)
    a.play('CarEngineRage', 'engine_car_rage_loop', '')
    a.play('CarEngineSteam', 'engine_car_steam_a', loop=False)
    for key, path in [('Run', ''), ('RunBack', 'Back'), ('RunCover', 'Cover'),
                      ('TailOn', 'Tail/Tail_On'), ('TailOff', 'Tail/Tail_Off')]:
        a.play(key, 'engine_boss_run', path)
        a.play(key + 'Attack', 'engine_boss_attack', path, loop=False)
    a.play('Die', 'engine_boss_die', '')
    a.play('DieBack', 'engine_boss_die', 'Back')
    for key, path, loop in [('DoorOpening', 'Door/Opening', False), ('DoorOpen', 'Door/Opened', True),
                            ('DoorClosing', 'Door/Closing', False), ('DoorClosed', 'Door/Closed', True)]:
        a.play(key, 'engine_boss_door', path, loop=loop)
    a.play('HeartIdle', 'engine_boss_heart_idle', 'Heart')
    a.play('HeartHit', 'engine_boss_heart_hit', 'Heart')
    for key, path in [('FireSmall', 'Heart/SmallFire'), ('FireLarge', 'Heart/LargeFire')]:
        a.play(key + 'Open', 'engine_boss_fire_opening', path, loop=False)
        a.play(key, 'engine_boss_fire_idle', path)
        a.play(key + 'Close', 'engine_boss_fire_closing', path, loop=False)
    a.play('FireSpawn', 'engine_boss_fire_spawn', loop=False)
    a.play('NoseSmoke', 'engine_boss_nose_smoke', 'DropperRoot', loop=False)
    a.play('Fire', 'engine_boss_fire_projectile_a')
    for letter in 'ab':
        a.play('FireDie' + letter.upper(), 'engine_boss_fire_projectile_death_' + letter, loop=False)
        a.play('FireTrail' + letter.upper(), 'engine_boss_fire_projectile_trail_' + letter, loop=False)
        a.play('BombDust' + letter.upper(), 'engine_boss_dropper_dust_' + letter, loop=False)
    a.play('Bomb', 'engine_boss_dropper')
    a.play('BombRoll', 'engine_boss_dropper_attack')
    a.emit()


def scenery():
    a = TrainAtlas('train', PREFIXES)
    a.widths = []
    a.group('Scenery')
    for key in ('0013', '0012', '0011', '0010', '0009', '0008', '0007b', '0007a', '0006'):
        a.strip('Bg' + key, 'train_bg_' + key)
    a.strip('TracksBack', 'phantom_train_tracks_back')
    a.strip('TracksFront', 'phantom_train_tracks_front')
    a.extra.append('struct Layer { uint8_t clip; uint16_t width; float speed; int16_t order; };')
    speeds = [0, 100, 150, 200, 300, 400, 500, 500, 600, 600, 600]  # px/s, `ScrollingSprite`
    orders = [-999, -998, -997, -996, -995, -994, -993, -992, -991, 0, 2]
    rows = [f'    {{{key}, {w}, {s:.1f}f, {o}}},' for (key, w), s, o in zip(a.widths, speeds, orders)]
    a.extra.append('static constexpr Layer layers[] = {\n' + '\n'.join(rows) + '\n};')
    a.emit(bg=True)


if __name__ == '__main__':
    actors()
    scenery()
