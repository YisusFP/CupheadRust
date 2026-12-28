"""Atlas de Sally Stageplay para PC (assets/sally_atlas_*.qoi y assets/sally_bg_atlas_*.qoi).

Los cuadros salen de los .anim y las capas fijas de `scene_level_sally_stage_play.unity`. Los sprites se guardan a la
resolucion de la textura y `clip_scale` dice cuanto ampliarlos al dibujar.
"""
import os
import re
from concurrent.futures import ThreadPoolExecutor
from statistics import median

import numpy as np
from PIL import Image, ImageChops

from pack_isle2 import BLANK, Atlas, UNITY
from pack_slime_atlas import eval_pptr, parse_pptr_curves
from unity_extract import load_sprite


class SallyAtlas(Atlas):
    def __init__(self, boss='sally'):
        super().__init__(boss, r'sally')
        self.blanks = True
        folder = UNITY / 'Sprite'
        metas = [f for f in os.listdir(folder) if f.endswith('.asset.meta') and f.lower().startswith('sally')]

        def guid(f):
            with (folder / f).open('rb') as stream:
                return re.search(rb'guid: (\w+)', stream.read(256))[1].decode(), f[:-11]

        with ThreadPoolExecutor(24) as pool:
            self.names.update(pool.map(guid, metas))
        self.scanned = True

    def sprite(self, name):
        if name == BLANK:
            return super().sprite(name)
        if name not in self.images:
            if len(self.sheets) > 12:
                self.sheets.clear()
            img, x0, x1, _, y1 = load_sprite(name, self.textures, self.sheets, 1.0, False)
            ratio = img.width / (x1 - x0)
            # una pagina mide 2048: lo que no cabe se guarda reducido y se amplia al dibujar
            limit = 2040 / max(img.width, img.height)
            if limit < 1:
                img = img.resize((int(img.width * limit), int(img.height * limit)), Image.Resampling.LANCZOS)
                ratio *= limit
            self.images[name] = dict(name=name, img=img, w=img.width, h=img.height, x0=x0, y1=y1,
                                     ratio=ratio, ox=0, oy=0)
        return self.images[name]

    def play(self, key, name, path=0, loop=None, fps=None):
        """Un objeto animado (`path`: su ruta en el .anim o su orden) de `anim_level_sally_<name>`."""
        file = UNITY / 'AnimationClip' / f'anim_level_sally_{name}.anim'
        if not file.exists():  # los saludos finales no llevan `level_`
            file = UNITY / 'AnimationClip' / f'anim_{name}.anim'
        src = file.read_text(encoding='utf8')
        curves = parse_pptr_curves(src.split('m_PPtrCurves:')[-1].split('  m_SampleRate')[0])
        curve = list(curves.values())[path] if isinstance(path, int) else curves[path]
        rate = float(re.search(r'm_SampleRate: ([\d.]+)', src)[1])
        stop = float(re.search(r'm_StopTime: ([\d.]+)', src)[1])
        names = []
        for i in range(max(1, round(stop * rate))):
            fid, guid = eval_pptr(curve, i / rate)
            names.append(self.names.get(guid, BLANK) if fid else BLANK)
        self.add(key, names, fps or rate, ('m_LoopTime: 1' in src) if loop is None else loop)

    def face(self, name, prefix=''):
        """Cara de la tarjeta de derrota (`BossPortrait`), a 100 pixeles por unidad."""
        name = f'{prefix}death_card_mugshot_{name}'
        img, x, _, _, top = load_sprite(name, self.textures, self.sheets, 100)
        self.images[name] = dict(name=name, img=img, w=img.width, h=img.height, x0=x * 100, y1=top * 100, ratio=1.0,
                                 ox=0, oy=0)
        return name

    def emit_scaled(self, bg=False):
        scales = []
        for _, start, count, *_ in self.anims:
            frames = self.items[start:start + count]
            ratios = [a['ratio'] for a in frames if 'ratio' in a]
            ratio = median(ratios) if ratios else 1.0
            for near in (1.0, 0.8, 0.5):
                if abs(ratio - near) < 0.02:
                    ratio = near
            for i, a in enumerate(frames):
                if 'ratio' in a:
                    self.items[start + i] = dict(a, ox=round(a['x0'] * ratio), oy=-round(a['y1'] * ratio))
            scales.append(1 / ratio)
        self.extra.insert(0, 'static constexpr float clip_scale[] = {' +
                          ', '.join(f'{s:.5f}f' for s in scales) + '};')
        self.emit(bg)


def actors():
    a = SallyAtlas()
    a.group('Common')  # Sally (actos 1 y 2), que sale en toda la primera mitad
    for key, name in [('Idle', 'idle'), ('TakeOff', 'jump_take_off'), ('Up', 'jump_moving_up'),
                      ('RollTrans', 'double_jump_transition'), ('Roll', 'double_jump_roll'),
                      ('Fall', 'double_jump_falling'), ('Land', 'land'), ('LandTurn', 'land_turn'),
                      ('DiveStart', 'divekick_transition'), ('Dive', 'divekick_loop'), ('Kiss', 'kiss'),
                      ('UmbIntro', 'umbrella_intro'), ('UmbStart', 'umbrella_spin_start'),
                      ('UmbSpin', 'umbrella_spin_0'), ('UmbEnd', 'umbrella_spin_end'), ('TpOut', 'teleport_out'),
                      ('TpIn', 'teleport_in'), ('TpLoop', 'teleport_loop'), ('TpEnd', 'teleport_end'),
                      ('Intro2', 'intro_ph2')]:
        a.play(key, name)
    a.play('ShadowOut', 'jump_shadow_fade_out', loop=False)
    a.play('ShadowIn', 'jump_shadow_fade_in', loop=False)
    a.add('Portrait', [a.face(f'{n}') for n in ('sally_ph1', 'sally2', 'sally_angel')] +
          [a.face('sally_god_form', 'wide_')])
    a.play('Die2Start', 'death_ph2_start', 'Top', loop=False)
    a.play('Die2Ropes', 'death_ph2_start', 1, loop=False)
    a.play('Die2', 'death_ph2', 'Top')
    a.play('Die2Hang', 'death_ph2', 1)
    for key, name in [('Fan', 'fan_spin'), ('FanStick', 'fan_stick'), ('FanTilt', 'fan_tilt'),
                      ('FanGone', 'fan_disappear'), ('Heart', 'kiss_heart'), ('HeartIn', 'kiss_heart_intro')]:
        a.play(key, name)

    a.group('Church')
    a.play('IntroWait', 'intro_ph1_start')
    a.play('Intro1', 'intro_ph1', '', loop=False)
    a.play('IntroTop', 'intro_ph1', 'Top', loop=False)
    a.play('PriestGone', 'priest_tuck_down_disappear', loop=False)
    a.play('GroomOhNo', 'fiance_ohno')
    for key, name in [('GroomMove', 'fiance_move'), ('GroomYay', 'fiance_yay'), ('Tada', 'fiance_tada'),
                      ('TadaLoop', 'fiance_tada_loop')]:
        a.play(key, name)
    a.play('GroomCrush', 'fiance_death', 0, loop=False)
    a.play('Poof', 'fiance_death_continue', 'Poof', loop=False)
    a.play('Crushed', 'fiance_death_continue', 0, loop=False)
    a.play('GroomShadow', 'fiance_death_shadow')
    a.play('Priest', 'priest_looking_around_1')
    a.play('Cry', 'sally_cry')
    a.play('Run', 'sally_run')
    a.play('RunEnd', 'sally_run_end')
    a.play('Wave', 'sally_wave')
    a.play('Drive', 'fiance_drive')

    a.group('House')
    for key, name in [('MouseRun', 'mouse_run'), ('MouseHover', 'mouse_hover'), ('MouseLaunch', 'mouse_ascend_launch'),
                      ('MouseTrans', 'mouse_trans'), ('MouseSpin', 'mouse_spin_drop'), ('BabyBoy', 'window_baby_boy'),
                      ('BabyBoyCry', 'window_baby_boy_cry'), ('BabyGirl', 'window_baby_girl'),
                      ('BabyGirlCry', 'window_baby_girl_cry'), ('Bottle', 'window_bottle_fall'),
                      ('Ruler', 'window_ruler'), ('RulerPink', 'window_ruler_pink'),
                      ('NailDiag', 'fiance_nail_bite_diag'), ('NailUp', 'fiance_nail_bite_up'),
                      ('PriestSide', 'priest_peek_diag'), ('PriestUp', 'priest_peek_up'),
                      ('NailCry', 'fiance_cry'), ('PriestShake', 'priest_head_shake')]:
        a.play(key, name)
    a.play('BottleSmash', 'window_bottle_smash', 'Sprite', loop=False)
    a.play('RulerBreak', 'window_ruler_death', 'RulerSprite', loop=False)
    a.play('RulerPinkBreak', 'window_ruler_pink_death', 'RulerSprite', loop=False)
    a.play('MouseBreak', 'mouse_death', loop=False)
    for key, part in [('MouseSpring', 'a'), ('MouseCrank', 'b'), ('MouseGear', 'c')]:
        a.play(key, 'mouse_death_part_' + part)
    for suffix, path in [('Back', 'Nun_Back'), ('Front', 'Nun_Front')]:
        a.play('Nun' + suffix, 'window_nun_enter', path, loop=False)
        a.play('NunDie' + suffix, 'window_nun_cry', path, loop=False)
    a.play('NunPink', 'window_nun_enter', 'Nun_Front/Nun_Front_Pink', loop=False)

    a.group('Angel')  # fases 3 y 4
    for key, name in [('PuppetIdle', 'puppet_idle'), ('PuppetStart', 'puppet_attack_start'),
                      ('PuppetAttack', 'puppet_attack'), ('PuppetEnd', 'puppet_attack_end')]:
        a.play(key, name, 0)
    a.play('PuppetDie', 'puppet_death', 0)
    a.play('AngelIdle', 'angel_idle')
    a.play('AngelDie', 'angel_death')
    for key, name in [('HubbyIdle', 'fiance_puppet_idle'), ('HubbyStart', 'fiance_puppet_attack_start'),
                      ('HubbyAttack', 'fiance_puppet_attack'), ('HubbyEnd', 'fiance_puppet_attack_end')]:
        a.play(key, name)
    a.play('HubbyDie', 'fiance_puppet_death')
    for key, name in [('BoltA', 'lightning_a'), ('BoltB', 'lightning_b'), ('BoltC', 'lightning_c'),
                      ('Meteor', 'meteor_idle'), ('MeteorSplit', 'meteor_open'), ('MeteorOpen', 'meteor_open_idle'),
                      ('Star', 'star_boil'), ('StarSpin', 'star_spin'),
                      ('SignBolt', 'sign_lightning'), ('SignMeteor', 'sign_meteor'), ('SignWave', 'sign_wave'),
                      ('Wheel', 'cherub_fire_wheel'), ('Trolley', 'cherub_tolley_boil')]:
        a.play(key, name, -1 if name == 'cherub_tolley_boil' else 0)
    a.play('CherubRun', 'cherub_run', 'Cherub')
    a.play('CherubPush', 'cherub_push', 'Cherub', loop=False)
    a.play('CherubSpin', 'cherub_spin', 'Cherub')
    a.play('CherubShadow', 'cherub_run', 'Cherub/Shadow')
    for key, path in [('Wave3', ''), ('WaveFeet', 'Feet'), ('WaveShadow', 'Shadow')]:
        a.play(key, 'wave', path)
    a.play('Rose', 'rose_fall', 'Normal')
    a.play('RosePink', 'rose_fall', 'Pink')
    a.play('RoseFloor', 'rose_floor_a', 'Normal', loop=False)
    a.play('RoseFloorPink', 'rose_floor_a', 'Pink', loop=False)
    a.play('Brolly', 'umbrella_fall')
    a.play('BrollyFloor', 'umbrella_spin', '')
    a.play('BrollyShadow', 'umbrella_spin', 'Shadow')
    a.play('RoseThrow', 'audience_rose_1_a', loop=False)  # el publico tira la rosa hacia arriba
    a.play('RoseThrown', 'audience_rose_1_b', loop=False)
    a.add('RoseStill', ['sally_ph1-2-3_crowd_rose_still'])
    for i, bird in enumerate(['1_0013', '2_0019', '3_0027', '4_0032', '5_0003']):
        a.play(f'Bird{i + 1}', 'birds', 'Bird_' + bird)
    a.group('Bows')  # el elenco saluda en la fase 4
    for who in ['Boy', 'Girl', 'Fiance', 'Priest', 'Nun']:
        clip = f'sally_{who.lower()}_bow_'
        a.play(who + 'Enter', clip + 'intro', loop=False)
        a.play(who + 'Boil', clip + 'boil')
        a.play(who + 'Bow', clip + 'bowing', loop=False)
        a.play(who + 'Shock', 'sally_boy_shock' if who == 'Boy' else clip + 'shock', loop=False)
        a.play(who + 'ShockBoil', clip + 'shock_boil')
    a.emit_scaled()


def layers():
    """(grupo, orden, sprite, x, y) de las capas fijas, del volcado de la escena."""
    out = []
    scene = UNITY / '_CUPHEAD/Scenes/Levels/scene_level_sally_stage_play.unity'
    docs = {m[2]: (int(m[1]), m[3]) for m in re.finditer(
        r'^--- !u!(\d+) &(-?\d+).*?\n(.*?)(?=^--- !u!|\Z)', scene.read_text(encoding='utf8'), re.M | re.S)}

    def ref(text, key):
        m = re.search(key + r': \{fileID: (-?\d+)', text)
        return m[1] if m else '0'

    def xy(text, key):
        m = re.search(key + r': \{x: ([-\d.e]+), y: ([-\d.e]+)', text)
        return (float(m[1]), float(m[2])) if m else (0.0, 0.0)

    transforms = {k: t for k, (c, t) in docs.items() if c in (4, 224)}
    by_object = {ref(t, 'm_GameObject'): k for k, t in transforms.items()}

    # quien se balancea (`churchSwingies`...) y sobre que punto
    handler = next(t for c, t in docs.values() if c == 114 and 'churchSwingies:' in t)
    swings = [k for name in ('churchSwingies', 'purgSwingies', 'finaleSwingies')
              for k in re.findall(r'fileID: (\d+)', re.search(name + r':((?:\n  - .*)+)', handler)[1])]

    def swing_of(key):
        while key in transforms:
            if key in swings:
                return swings.index(key) + 1
            key = ref(transforms[key], 'm_Father')
        return 0

    def world(key):
        t = transforms[key]
        (x, y), (sx, sy) = xy(t, 'm_LocalPosition'), xy(t, 'm_LocalScale')
        name = re.search(r'm_Name: (.*)', docs[ref(t, 'm_GameObject')][1])[1]
        parent = ref(t, 'm_Father')
        if parent not in transforms:
            return x, y, sx, sy, name
        px, py, psx, psy, path = world(parent)
        return px + psx * x, py + psy * y, psx * sx, psy * sy, path + '/' + name

    for kind, text in docs.values():
        if kind != 212 or 'm_Enabled: 0' in text:
            continue
        guid = re.search(r'm_Sprite: \{fileID: -?\d+, guid: (\w+)', text)
        if not guid:
            continue
        key = by_object[ref(text, 'm_GameObject')]
        x, y, _, _, path = world(key)
        material = re.search(r'm_Materials:\n  - \{fileID: \d+, guid: (\w+)', text)[1]
        layer = int(re.search(r'm_SortingLayer: (-?\d+)', text)[1])
        order = int(re.search(r'm_SortingOrder: (-?\d+)', text)[1])
        out.append((path, layer, order, guid[1], x, y, material, swing_of(key)))
    return out, [world(k)[:2] for k in swings]


# grupo -> (prefijo de ruta, capas que no se dibujan aqui)
SCENES = [('Frame', ('Backgrounds/Main/Floor/', 'Backgrounds/Main/Main Stage/')),
          ('Curtain', ('Backgrounds/Curtain/',)),
          ('Church', ('Backgrounds/Background_Church/',)),
          ('House', ('Backgrounds/Background_House/',)),
          ('Nunnery', ('Backgrounds/Background_Nunnery/',)),
          ('Purgatory', ('Backgrounds/Background_Purgatory/',)),
          ('Finale', ('Backgrounds/Background_Finale/',))]
# lo que se coloca a mano: nubes, candelabro, coche y personajes
SKIP = re.compile(r'Cupid_|Chandelier$|Church/Car$|/Cloud |HUSBAND_|Fiance$|Priest$|Sally$|SallyEndRoot$|/Poof$|/Shadow$')
# Materiales: el resto se dibuja normal. Los rayos de luz del final giran bajo una mascara y no estan aqui.
MASK, MASKED = 'f2f7e1859dbf07346a8edb5920a983e4', '4281f63eb33cd4840a219114ae4cb432'
OUTSIDE = '166bc6769fed07840b1038cbd2dabcef'  # al reves: solo donde no hay mascara
CLEAR = 'edac28980aec4134694e5440e908a838'
MULTIPLY = 'c05a466a45cf2c84c96ddc66869a3d7e'
# Movimientos de una capa que no son balanceo (`Layer::move`).
MOVES = [(r'back_moon$', 'MOON'), (r'back_moon_shadow$', 'MOON_SHADE'), (r'shine_flicker_01$', 'FLICKER_A'),
         (r'shine_flicker_02$', 'FLICKER_B')]


class Stencil:
    """El alfa del cuadro en pixeles de la escena, que `mat_alpha_mask` usa de mascara (0 = agujero), para dejar ya
    recortadas las sombras que se dibujan con ella."""

    def __init__(self):
        self.cover = np.ones((1600, 2400), np.float32)

    def put(self, a, name, x, y, material):
        """Dibuja una capa. Devuelve el sprite que hay que poner en el atlas, si se ve."""
        pic = a.sprite(name)
        size = round(pic['w'] / pic['ratio']), round(pic['h'] / pic['ratio'])
        left, top = round(1200 + x + pic['x0']), round(800 - y - pic['y1'])
        x0, y0 = max(0, -left), max(0, -top)
        x1, y1 = min(size[0], 2400 - left), min(size[1], 1600 - top)
        cover = self.cover[top + y0:top + y1, left + x0:left + x1]
        ink = np.asarray(pic['img'].resize(size).getchannel('A'), np.float32)[y0:y1, x0:x1] / 255
        if material == CLEAR:
            cover[:] = 1
        elif material == MASK:
            cover[:] = 1 - ink
        elif material in (MASKED, OUTSIDE):
            gate = np.zeros((size[1], size[0]), np.float32)
            gate[y0:y1, x0:x1] = cover if material == OUTSIDE else 1 - cover
            gate = Image.fromarray((gate * 255).astype(np.uint8)).resize(pic['img'].size, Image.Resampling.BILINEAR)
            img = pic['img'].copy()
            img.putalpha(ImageChops.multiply(img.getchannel('A'), gate))
            if not img.getchannel('A').point(lambda v: 255 if v > 8 else 0).getbbox():
                return None
            name += '_recortada'
            a.images[name] = dict(pic, name=name, img=img)
            return name
        else:
            cover += ink * (1 - cover)
            return name
        return None


def scenery():
    a = SallyAtlas()
    found, swings = layers()
    tables = []
    for group, prefixes in SCENES:
        a.group(group)
        rows, stencil = [], Stencil()
        for path, layer, order, guid, x, y, material, swing in sorted(found, key=lambda s: (s[1], s[2])):
            name = a.names.get(guid)
            if not name or not path.startswith(prefixes) or SKIP.search(path) or material == MULTIPLY:
                continue
            if material == MASKED and 'light' in name:
                continue
            name = stencil.put(a, name, x, y, material)
            if not name:
                continue
            key = f'{group}{len(rows)}'
            a.add(key, [name])
            move = next((m for pattern, m in MOVES if re.search(pattern, path)), swing)
            # SortingLayer de Unity: -1 Background, 0 Default (los dos detras del jugador), 6 Foreground (delante)
            rows.append(f'    {{{key}, {x:.1f}f, {y:.1f}f, {layer}, {order}, {move}}}, // {name}')
        tables.append((group, rows))
    a.group('Props')
    a.add('CupidLeft', ['sally_bg_stage_church_cupids_left'])
    a.add('CupidRight', ['sally_bg_stage_church_cupids_right'])
    a.add('Chandelier', ['sally_bg_church_chandelier'])
    a.add('Car', ['sally_bg_church_car'])
    a.add('Vignette', ['sally_bg_vignette'])
    for i in (1, 2, 3):
        a.add(f'Cloud{i}', [f'sally_bg_church_cloud_{i}'])
        a.add(f'CloudShade{i}', [f'sally_bg_church_cloud_{i}_shadow'])
    crowd = [f[5:-5] for f in sorted(os.listdir(UNITY / 'AnimationClip'))
             if re.match(r'anim_level_sally_audience_(cane_a|clap_1_a|clap_2_A|clap_3_b|fist_a)\.anim$', f)]
    where = {'cane_a': (-242, -491), 'clap_1_a': (311, -460), 'clap_2_A': (-512, -473), 'clap_3_b': (70, -479),
             'fist_a': (551, -477)}
    rows = []
    for i, clip in enumerate(crowd):
        who = clip.replace('level_sally_audience_', '')
        a.play(f'Crowd{i}', 'audience_' + who, loop=True)
        rows.append(f'    {{Crowd{i}, {where[who][0]}.0f, {where[who][1]}.0f, 6, {i}, 0}},')
    tables.append(('Crowd', rows))
    a.extra += ['struct Layer { uint16_t clip; float x, y; int8_t layer; uint8_t order, move; };',
                '// `Layer::move`: 0 quieta, 1 en adelante cuelga de `swings[move - 1]`, y estos.',
                'enum Move { ' + ', '.join(f'{m} = {250 + i}' for i, (_, m) in enumerate(MOVES)) + ' };',
                'struct Swing { float x, y; };',
                'static constexpr Swing swings[] = {' + ', '.join(f'{{{x:.1f}f, {y:.1f}f}}' for x, y in swings) + '};']
    for group, rows in tables:
        a.extra += [f'static constexpr Layer {group.lower()}_layers[] = {{', *rows, '};']
    a.emit_scaled(bg=True)


if __name__ == '__main__':
    actors()
    scenery()
