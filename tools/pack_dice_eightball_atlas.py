"""Atlas de Mangosteen, minijefe del Rey Dado, para PC: assets/dice_eightball_{,bg_}atlas_N.qoi y shared/dice_eightball_atlas.h.

    CUPHEAD_UNITY=<export>/Assets  [PNG2QOI=<png2qoi>]  python tools/pack_dice_eightball_atlas.py

Los clips salen de los .anim (tiempos y cuadros en blanco tal cual) y los dibujos, de los SpriteAtlas del juego: el export los
deja sin textura. Todo va a su resolucion original. Ademas:
- `holes`: los `8ball_shoot_mask` son rectangulos lisos; basta con su caja (el portal solo se ve por ahi);
- `Lit`: la silueta de cada cuadro del jefe a la mitad, para el destello al recibir dano. Su shader es Screen y el jefe es negro:
  el destello que suma el propio dibujo no se le notaria;
- `curves`: posicion, escala y giro de lo que se mece en el fondo, con las claves y tangentes de Unity.
"""
import os
import re
import shutil
import sys
import tempfile
from math import floor
from pathlib import Path

import numpy as np
from PIL import Image

import pack_isle2
import unity_anim
from pack_isle2 import BLANK, UNITY, Atlas
from unity_bundle import atlas_drawings

ROOT = Path(__file__).resolve().parents[1]
STEM = 'dice_eightball'
BUNDLES = 'diceeightballlevel', 'mugshots'
PREFIXES = r'(8ball_|kd_8ball_)'
CLIP = 'anim_level_dice_palace_eight'
LIT = 2  # la silueta va a 1/LIT
DECOR = [('Back', 'background', 'background'), ('Red', 'ball_red-solid', 'red_solid'), ('Cue', 'cue_back', 'cue_back'),
         ('Rack', 'triangle_rack', 'triangle'), ('Blue', 'ball_white-blue-stripe', 'white_blue_stripe'),
         ('Green', 'ball_white-green-stripe', 'white_green_stripe'), ('Purple', 'ball_purple-solid', 'purple_ball'),
         ('Stripe', 'ball_white-orange-stripe', 'white_orange_ball'), ('Orange', 'ball_orange-solid', 'orange_solid'),
         ('Yolk', 'ball_light-orange-solid', 'light_orange_solid')]


class EightBallAtlas(Atlas):
    drawings = {}

    def __init__(self):
        super().__init__(STEM, PREFIXES)
        self.blanks = True
        if not self.drawings:
            for name in BUNDLES:
                self.drawings.update(atlas_drawings(UNITY / 'StreamingAssets/AssetBundles' / f'atlas_{name}'))

    def sprite(self, name):
        if name == BLANK:
            return super().sprite(name)
        if name not in self.images:
            lit = name.startswith('lit ')
            img, x, y, _ = self.drawings[name[4:] if lit else name]()
            box = img.getbbox()
            img = img.crop(box)
            # el recorte del bundle trae centesimas de ruido: el sitio real cae en pixeles enteros o medios
            ox, oy = (floor(round(v * 2 + .01) / 2 + .5) + b for v, b in zip((x, y), box))
            if lit:
                img, ox, oy = silhouette(img, ox, oy)
            self.images[name] = dict(name=name, img=img, w=img.width, h=img.height, ox=ox, oy=oy)
        return self.images[name]

    def frames(self, name, path=''):
        """Dibujo de cada cuadro del clip. Se mira a mitad de cuadro: hay claves en el 2,01 y el juego casi nunca cae justo en
        el borde."""
        clip = unity_anim.Clip(UNITY / 'AnimationClip' / f'{CLIP}{name}.anim')
        curve = clip.find('sprite', path)
        guids = [unity_anim.value(curve, (i + .5) / clip.fps)[0] for i in range(max(1, round(clip.stop * clip.fps)))]
        return [self.resolve(g) if g else BLANK for g in guids], clip.fps, clip.loop

    def play(self, key, name, path=''):
        self.add(key, *self.frames(name, path))


def silhouette(img, ox, oy):
    """Blanco por su alfa sobre negro, en una caja que cae en pixeles enteros a 1/LIT."""
    left, top = ox % LIT, oy % LIT
    size = [-(-(n + pad) // LIT) * LIT for n, pad in zip(img.size, (left, top))]
    alpha = Image.new('L', size)
    alpha.paste(img.getchannel('A'), (left, top))
    alpha = alpha.reduce(LIT)
    out = Image.merge('RGBA', (alpha, alpha, alpha, Image.new('L', alpha.size, 255)))
    return out, (ox - left) // LIT, (oy - top) // LIT


BOSS = [('IntroStart', '_ball_eight_intro_start'), ('Intro', '_ball_eight_intro'), ('RightIdle', '_ball_eight_right_idle'),
        ('RightToMiddle', '_ball_eight_right_to_middle'), ('MiddleIdle', '_ball_eight_middle_idle'),
        ('MiddleToLeft', '_ball_eight_middle_to_left'), ('LeftIdle', '_ball_eight_left_idle'),
        ('LeftToMiddle', '_ball_eight_left_to_middle'), ('MiddleToRight', '_ball_eight_middle_to_right'),
        ('AttackStart', '_ball_eight_attack_start'), ('Attack', '_ball_eight_attack'), ('AttackEnd', '_ball_eight_attack_end'),
        ('Death', '_ball_eight_death')]
BALL = [('SmashStart', 'rightside_up_smash_start'), ('SmashLoop', 'rightside_up_smash_loop'),
        ('SmashEnd', 'rightside_up_smash_end'), ('Idle', 'idle_boil'), ('Jump', 'jump'), ('JumpBoil', 'jump_boil'),
        ('Turn', 'jump_turn'), ('FlipBoil', 'jump_upsidedown_boil'), ('FlipSmash', 'upsidedown_smash'),
        ('FlipIdle', 'upsidedown_smash_boil'), ('FlipJump', 'upsidedown_jump'), ('FlipJumpBoil', 'upsidedown_jump_boil')]


def actors():
    a = EightBallAtlas()
    a.group('Fight')
    # en el orden de dice_eightball::boss y dice_eightball::ball: el C++ suma el numero de la vista
    for key, name in BOSS:
        a.play(key, name)
    for color in 'ABC':
        for key, name in BALL:
            a.play(f'{color}{key}', 'ball_cuemen_' + name, color)
    a.play('Portal', '_ball_eight_background', 'Background')
    a.play('SplashBack', '_ball_eight_death_splash', 'Bottom')
    a.play('SplashFront', '_ball_eight_death_splash', 'Top')
    a.play('Shadow', 'ball_cuemen_shadow')
    a.play('DustBack', 'ball_cuemen_dust', 'Dust_Back')
    a.play('DustFront', 'ball_cuemen_dust', 'Dust_Front')
    a.play('Shot', '_ball_projectile')
    a.play('Charge', '_ball_projectile_effect')
    a.play('ChargeBack', '_ball_projectile_effect', 'Bottom')
    a.play('Flash', '_ball_attack_effect')
    a.add('Portrait', ['death_card_mugshot_8ball'])
    a.group('Glow')
    for key, name in BOSS:
        names, fps, loop = a.frames(name)
        a.add('Lit' + key, ['lit ' + n for n in names], fps, loop)
    holes(a)
    a.emit()


def holes(a):
    """Caja de `8Ball/Mask` (desde el pivote, hacia abajo) en cada cuadro de AttackStart, Attack y AttackEnd, seguidos. Fuera de
    ellos se queda en la primera."""
    a.extra += ['// 8Ball/Mask: izquierda, arriba, ancho y alto, seguidos los cuadros de AttackStart, Attack y AttackEnd.',
                'struct Hole { int16_t x, y, w, h; };', 'static constexpr Hole holes[] = {']
    for name in ('_ball_eight_attack_start', '_ball_eight_attack', '_ball_eight_attack_end'):
        for n in a.frames(name, 'Mask')[0]:
            s = a.sprite(n)
            solid = s['img'].getchannel('A').point(lambda v: 255 * (v > 127))  # BC7 mancha un poco la orilla
            x0, y0, x1, y1 = solid.getbbox()
            assert np.asarray(solid)[y0:y1, x0:x1].all(), f'{n} ya no es un rectangulo'
            a.extra.append(f"    {{{s['ox'] + x0}, {s['oy'] + y0}, {x1 - x0}, {y1 - y0}}}, // {n}")
    a.extra.append('};')


def scenery():
    a = EightBallAtlas()
    a.group('Scenery')
    for key, sprite, _ in DECOR:
        a.add(key, ['8ball_bg_' + sprite])
    for key, name in [('Table', '8ball_main'), ('FrontCue', '8ball_fg_cue_green'), ('FrontRed', '8ball_fg_ball_red-solid'),
                      ('FrontStripe', '8ball_fg_ball_white-yellow-stripe')]:
        a.add(key, [name])
    curves(a)
    a.emit(bg=True)


def curves(a):
    keys, tracks, lens = [], [], []
    for _, _, name in DECOR:
        clip = unity_anim.Clip(UNITY / 'AnimationClip' / f'{CLIP}_ball_{name}.anim')
        assert clip.loop
        row = []
        for kind, axis in [('position', 0), ('position', 1), ('scale', 0), ('scale', 1), ('euler', 2)]:
            curve = clip.find(kind, '')
            row.append((len(keys), len(curve.keys) if curve else 0))
            keys += [(k.t, k.v[axis], k.into[axis], k.out[axis]) for k in curve.keys] if curve else []
        tracks.append(row)
        lens.append(clip.stop)
    num = lambda v: f'{v:.6g}' + ('' if re.search(r'[.e]', f'{v:.6g}') else '.') + 'f'  # noqa: E731
    a.extra += ['// Curvas de lo que se mece, de Back a Yolk: x, y, escala x, escala y y giro (primera clave y cuantas).',
                'struct Key { float t, v, in, out; };', 'struct Track { uint8_t first, count; };',
                'static constexpr Key keys[] = {',
                *('    {' + ', '.join(num(v) for v in k) + '},' for k in keys), '};',
                'static constexpr Track tracks[][5] = {',
                *('    {' + ', '.join(f'{{{f}, {n}}}' for f, n in row) + '},' for row in tracks), '};',
                f'static constexpr float lengths[] = {{{", ".join(num(v) for v in lens)}}};']


def publish(tmp):
    """Las hojas, a assets/; las dos cabeceras, juntas en shared/dice_eightball_atlas.h."""
    head = [(tmp / 'shared' / f'{STEM}{s}_atlas.h').read_text(encoding='utf8') for s in ('', '_bg')]
    second = head[1].split(f'// tools/pack_{STEM}_atlas.py\n')[1]
    (ROOT / f'shared/{STEM}_atlas.h').write_text(head[0].rstrip('\n') + '\n\n' + second, encoding='utf8', newline='\n')
    total = 0
    for stem in (f'{STEM}_atlas', f'{STEM}_bg_atlas'):
        count = len(list((tmp / 'assets').glob(stem + '_*.qoi')))
        for n in range(count):
            total += shutil.copyfile(tmp / 'assets' / f'{stem}_{n}.qoi', ROOT / 'assets' / f'{stem}_{n}.qoi').stat().st_size
        extra = ROOT / 'assets' / f'{stem}_{count}.qoi'
        if extra.exists():
            print('OJO: borra', extra.name, 'y las que sigan: son de una version anterior')
    print(f'{total / 1e6:.1f} MB en assets/')


if __name__ == '__main__':
    os.environ.setdefault('PNG2QOI', str(ROOT / 'tools/png2qoi.exe'))
    sys.stdout.reconfigure(encoding='utf8')
    with tempfile.TemporaryDirectory() as folder:
        pack_isle2.ROOT = Path(folder)
        for name in ('assets', 'shared'):
            (Path(folder) / name).mkdir()
        actors()
        scenery()
        publish(Path(folder))
