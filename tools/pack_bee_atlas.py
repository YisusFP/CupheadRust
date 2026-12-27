"""Atlas de Rumor Honeybottoms para PC (assets/bee_atlas_*.qoi por fase y assets/bee_bg_atlas_*.png).

Los clips salen de los .anim (tiempos y cuadros en blanco tal cual). El fondo y la miel vienen en la textura a menos
resolucion de la que ocupan en pantalla: se guardan asi y `clip_scale` dice cuanto ampliarlos al dibujar.
"""
import re

from PIL import Image, ImageChops, ImageOps

from pack_isle2 import Atlas
from unity_extract import load_sprite

PREFIXES = r'(bee_|security_bee|queen_bee|bullet_bee|honey_lava|left_bee|right_bee)'
# Sprites cuya textura tiene menos pixeles que su tamano en el juego.
NATIVE = r'(bee_background_hive|honey_lava)'
# Lo mas bajo de la miel que se llega a ver, respecto de su pivote (pantalla a zoom .97 y temblor).
HONEY_FLOOR = -135


class BeeAtlas(Atlas):
    def sprite(self, name):
        if name in self.images or not re.match(NATIVE, name):
            return super().sprite(name)
        if len(self.sheets) > 12:
            self.sheets.clear()
        img, x0, x1, _, y1 = load_sprite(name, self.textures, self.sheets, 1.0, False)
        if name.startswith('honey_lava_b'):  # capa casi transparente: a media resolucion
            img = img.resize((img.width // 2, img.height // 2), Image.Resampling.LANCZOS)
        ratio = img.width / (x1 - x0)
        if name.startswith('honey_lava'):  # lo de abajo nunca entra en pantalla
            rows = min(img.height, round((y1 - HONEY_FLOOR) * ratio))
            img = img.crop((0, 0, img.width, rows))
        self.images[name] = dict(name=name, img=img, w=img.width, h=img.height, ox=round(x0 * ratio),
                                 oy=-round(y1 * ratio), scale=1 / ratio)
        return self.images[name]

    def honey(self, key, name, path):
        """`mat_honey` (Cuphead/Sprites/Honey) mezcla en overlay con lo de detras: se parte en una capa que
        multiplica (`key`Mul) y otra que aclara en modo pantalla (`key`Scr), cada una recortada a lo que cambia."""
        self.clip(key, name, path)
        _, start, count, fps, loop = self.anims.pop()
        source = self.items[start:]
        del self.items[start:]
        done = {}
        for a in source:
            if a['name'] not in done:
                done[a['name']] = [self._layer(a, False), self._layer(a, True)]
        for index, suffix in enumerate(('Mul', 'Scr')):
            self.anims.append((key + suffix, len(self.items), count, fps, loop))
            self.items.extend(done[a['name']][index] for a in source)

    @staticmethod
    def _layer(a, screen):
        r, g, b, alpha = a['img'].split()
        curve = (lambda t: max(0, 2 * t - 255)) if screen else (lambda t: 255 - min(255, 2 * t))
        img = Image.merge('RGB', [ImageChops.multiply(c.point(curve), alpha) for c in (r, g, b)])
        x0, y0, x1, y1 = img.getbbox() or (0, 0, 1, 1)
        img = img.crop((x0, y0, x1, y1))
        if not screen:  # multiplica: el filtrado mezcla el canto con lo de fuera, que ha de ser blanco (`margin`)
            img = ImageOps.expand(ImageOps.invert(img), 1, (255, 255, 255))
            x0, y0 = x0 - 1, y0 - 1
        return dict(a, name=a['name'] + ('#scr' if screen else '#mul'), img=img.convert('RGBA'), w=img.width,
                    h=img.height, ox=a['ox'] + x0, oy=a['oy'] + y0, margin=0 if screen else 1)

    def emit_scaled(self, bg=False):
        scales = [self.items[start].get('scale', 1.0) for _, start, *_ in self.anims]
        self.extra.append('static constexpr float clip_scale[] = {' +
                          ', '.join(f'{s:.5f}f' for s in scales) + '};')
        self.emit(bg)

    def numbered(self, key, prefix, numbers, fps=24, loop=True):
        self.add(key, [f'{prefix}{n:04d}' for n in numbers], fps, loop)


def actors():
    a = BeeAtlas('bee', PREFIXES)
    a.blanks = True
    level = 'anim_level_bee_'

    def clip(key, name, path=''):
        a.clip(key, level + name, path)

    a.group('Always')
    clip('Trail', 'bullet_trail_a')
    # Tarjeta de derrota: una cara por fase (`BeeLevel.BossPortrait`: guardia, reina y avion). 100 pixeles por unidad.
    faces = ['death_card_mugshot_' + x for x in ('beecop', 'queenbee', 'beeplane')]
    for name in faces:
        img, x, _, _, top = load_sprite(name, a.textures, a.sheets, 100)
        a.images[name] = dict(name=name, img=img, w=img.width, h=img.height, ox=round(x * 100), oy=-round(top * 100))
    a.add('Portrait', faces)

    a.group('GuardSet')
    clip('GuardMove', 'guard_move')
    clip('GuardTurn', 'guard_turn')
    clip('GuardAttack', 'guard_attack')
    clip('GuardLeave', 'guard_leave')
    clip('BombIdle', 'guard_bomb_idle')
    clip('BombWarn', 'guard_bomb_warning')
    clip('BombBlast', 'guard_bomb_explode')
    for letter in 'abc':
        clip('Stinger' + letter.upper(), 'guard_bomb_children_idle_' + letter)
    for letter in 'abc':
        clip('StingerPink' + letter.upper(), f'guard_bomb_children_idle_{letter}_pink')
    clip('Grunt', 'grunt_idle')
    clip('GruntDie', 'grunt_die')
    clip('CaseA', 'grunt_briefcase_a')
    clip('CaseB', 'grunt_briefcase_b')
    # la presentacion de la reina solo sale con las tarjetas, a la vez que el policia
    clip('IntroLoop', 'queen_intro_loop')
    clip('Intro', 'queen_intro')

    a.group('QueenSet')
    clip('Warning', 'queen_warning', 'Hand')
    clip('SpellStart', 'queen_spell_start')
    clip('ChargeLoop', 'queen_spell_charge_loop')
    clip('ChargeEnd', 'queen_spell_charge_end')
    clip('AttackStart', 'queen_spell_attack_start')
    clip('AttackLoop', 'queen_spell_attack_loop_follower')
    clip('Repeat', 'queen_spell_attack_end_repeat')
    clip('AttackEnd', 'queen_spell_attack_end')
    clip('CastFx', 'queen_spell_attack_loop_follower', 'Effect')
    clip('WandTrail', 'queen_magic_effect_a')
    clip('Spark', 'magic_spark_a')
    clip('ChainBody', 'queen_chain_body')
    clip('ChainTop', 'queen_chain_body', 'Body_Top')
    clip('Chain', 'queen_chain', 'Chain')
    for key, name in [('HeadIdle', 'closed_loop'), ('HeadStart', 'spit_start'), ('HeadPre', 'spit_attack_pre'),
                      ('HeadDelay', 'spit_delay'), ('HeadAttack', 'spit_attack'), ('HeadEnd', 'spit_attack_end'),
                      ('HeadEndLoop', 'spit_attack_end_loop')]:
        clip(key, 'queen_chain_head_' + name, 'Head')
    clip('Triangle', 'triangle_idle')
    clip('TriangleShoot', 'triangle_attack')
    a.numbered('Seed', 'bee_triangle_magic_bullet_', range(1, 9))
    clip('Follower', 'follower_idle')
    clip('Spit', 'spit', 'Sprite')

    a.group('MorphSet')
    clip('Antic', 'queen_spell_antic')
    clip('Toss', 'queen_spell_toss')
    clip('Cast', 'queen_spell_cast')
    clip('Morph', 'queen_spell_morph')
    clip('FlyDown', 'airplane_fly_down')
    clip('JetA', 'airplane_fly_down', 'AirplaneRoots/JestreamRoot1')
    clip('JetB', 'airplane_fly_down', 'AirplaneRoots/JestreamRoot2')
    clip('Puff', 'airplane_puff')

    a.group('PlaneSet')
    clip('Plane', 'airplane_idle')
    clip('PylonL', 'airplane_idle', 'LeftPylon')
    clip('PylonR', 'airplane_idle', 'RightPylon')
    clip('Backer', 'airplane_idle', 'MidLayer')
    clip('Prop', 'airplane_idle', 'Prop')
    clip('Blink', 'airplane_idle', 'TopLayer')
    for side in ('left', 'right'):
        key = 'Shoot' + side[0].upper()
        path = side.title() + 'Pylon'
        clip(key, f'airplane_{side}_pylon', path)
        clip(key + 'Back', f'airplane_{side}_pylon', f'{path}/{path}_Back')
    clip('SawStart', 'airplane_saw_start')
    clip('SawAnti', 'airplane_saw_anti')
    clip('SawContinue', 'airplane_saw_continue')
    clip('SawLoop', 'airplane_saw_loop')
    clip('SawArm', 'airplane_saw_loop', 'MidLayer')
    clip('SawEnd', 'airplane_saw_end')
    clip('SawEndArm', 'airplane_saw_end', 'MidLayer')
    clip('DeathStart', 'airplane_death_start')
    clip('Death', 'airplane_death')
    clip('DeathHead', 'airplane_death_head', 'MidLayer')
    clip('Punch', 'punch', 'Sprite')
    a.emit_scaled()


def scenery():
    a = BeeAtlas('bee', PREFIXES)
    a.blanks = True
    level = 'anim_level_bee_'
    a.group('Scenery')
    a.add('HiveBack', ['bee_background_hive_back'])
    for letter in 'abcd':
        a.add('Column' + letter.upper(), ['bee_background_hive_center_' + letter])
    hives = ['1A', '1B', '1C', '2A', '2B', '3A', '3B', '4A', '4B']
    for layer in ('back', 'front'):
        for v in hives:
            a.add(layer.title() + v, [f'bee_background_hive_{layer}_{v}'])
    a.clip('LightA', level + 'hive_light', '')
    a.clip('LightB', level + 'hive_light_b', '')
    for letter in 'abcd':
        a.clip('Platform' + letter.upper(), level + 'platform_' + letter, '')
    a.honey('FallA', level + 'honey_waterfall_idle', 'bee_bg_honeyfalls_a_0001')
    a.clip('FallB', level + 'honey_waterfall_idle', 'bee_bg_honeyfalls_b_0001')
    for n, letter in enumerate('abcdef', 1):
        a.honey(f'Drip{n}A', level + 'honey_drip_' + letter, 'bee_bg_drips_one_a_0001')
        a.clip(f'Drip{n}B', level + 'honey_drip_' + letter, 'bee_bg_drips_one_b_0001')
    a.honey('HoneyA', level + 'honey_bottom_idle', 'sprite_honey_bottom_a')
    a.clip('HoneyB', level + 'honey_bottom_idle', 'sprite_honey_bottom_b')
    a.emit_scaled(bg=True)


if __name__ == '__main__':
    actors()
    scenery()
