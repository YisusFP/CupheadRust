"""Atlas de Mr. Wheezy, minijefe del Rey Dado, para PC: assets/dice_cigar_{,bg_}atlas_N.qoi y shared/dice_cigar_atlas.h.

    CUPHEAD_UNITY=<export>/Assets  [PNG2QOI=<png2qoi>]  python tools/pack_dice_cigar_atlas.py

Los clips salen de los .anim (tiempos y cuadros en blanco tal cual) y los dibujos, del SpriteAtlas del juego: el export los
deja sin textura. Todo va a su resolucion original.
"""
import json
import os
import shutil
import tempfile
from pathlib import Path

import numpy as np
from PIL import Image

import pack_isle2
import unity_anim
from pack_isle2 import BLANK, UNITY, Atlas
from unity_bundle import atlas_drawings

ROOT = Path(__file__).resolve().parents[1]
BUNDLES = 'cigar_fire_bullet', 'dicecigarlevel', 'dicecigarlevelsmoke', 'mugshots'
PREFIXES = r'(kd_(top_|back_)?cigar_|cigar_fire_bullet|ciggy_demon)'
CLIPS = 'anim_level_dice_palace_cigar_'
SMOKE = 71  # cuadros de `kd_cigar_bg_top_smoke`
EDGE = 2  # pixeles del vecino que rodean a cada mitad de un dibujo partido: sin ellos el filtro dejaria una raya


class CigarAtlas(Atlas):
    drawings = {}

    def __init__(self):
        super().__init__('dice_cigar', PREFIXES)
        self.blanks = True
        cache = ROOT / 'tools/cache/sprite_guid.json'
        if cache.is_file():
            self.names.update(json.loads(cache.read_text()))
        if not self.drawings:
            for name in BUNDLES:
                self.drawings.update(atlas_drawings(UNITY / 'StreamingAssets/AssetBundles' / f'atlas_{name}'))

    def drawing(self, name):
        """(imagen, x, y, pixeles por unidad). El export repite cada sprite con `_0` al final."""
        return self.drawings[name if name in self.drawings else name.rsplit('_', 1)[0]]()

    def sprite(self, name):
        if name == BLANK:
            return super().sprite(name)
        if name not in self.images:
            img, x, y, unit = self.drawing(name)
            assert name.startswith('death_card') or abs(unit - 1) < 1e-6, (name, unit)
            box = img.getbbox()
            img = img.crop(box)
            self.images[name] = dict(name=name, img=img, w=img.width, h=img.height, ox=round(x) + box[0], oy=round(y) + box[1])
        return self.images[name]

    def play(self, key, name, path='', loop=None):
        self.clip(key, CLIPS + name, path)
        if loop is not None:
            *head, _ = self.anims.pop()
            self.anims.append((*head, loop))

    def halves(self, name, pixels, x, y, wrap=False):
        """Parte un dibujo mas ancho que lo que entra bien en una hoja. Devuelve los nombres de sus dos mitades."""
        w = pixels.shape[1]
        around = np.pad(pixels, ((EDGE, EDGE), (0, 0), (0, 0)))
        around = np.pad(around, ((0, 0), (EDGE, EDGE), (0, 0)), mode='wrap' if wrap else 'constant')
        out = []
        for side, left, right in (('L', 0, w // 2), ('R', w // 2, w)):
            part = around[:, left:right + 2 * EDGE]
            rows = np.flatnonzero(part[EDGE:-EDGE].any(axis=(1, 2)))
            top, bottom = (rows[0], rows[-1] + 1) if len(rows) else (0, 1)
            img = Image.fromarray(part[top:bottom + 2 * EDGE])
            out.append(f'{name}_{side}')
            self.images[out[-1]] = dict(name=out[-1], img=img, w=img.width, h=img.height, margin=EDGE,
                                        ox=round(x) + left - EDGE, oy=round(y) + int(top) - EDGE)
        return out


def actors():
    a = CigarAtlas()
    a.group('Fight')
    # el jefe, en el orden de `smoker::INTRO..DEATH_LOOP`; en `Hidden` su cuerpo no se ve
    a.play('Intro', 'cigar_intro_start')
    a.play('Wake', 'cigar_intro_end')
    a.play('Idle', 'cigar_idle')
    a.play('Attack', 'cigar_attack')
    a.play('Vanish', 'cigar_teleport')
    a.add('Hidden', [BLANK] * 2, 24)
    a.play('Appear', 'cigar_teleport_end')
    a.play('Death', 'cigar_death')
    a.play('DeathLoop', 'cigar_death_loop')
    # `m_Enabled` de su SpriteRenderer: el cuerpo no sale hasta el cuadro 7
    _, start, *_ = a.anims[-3]
    a.items[start:start + 7] = [a.sprite(BLANK)] * 7
    # Arm y Arm/Flame: el mechero de la entrada
    for key, clip in (('Intro', 'cigar_intro_start'), ('Wake', 'cigar_intro_end')):
        a.play(key + 'Arm', clip, 'Arm')
        a.play(key + 'Flame', clip, 'Arm/Flame')
    # Top y Bottom: la ceniza del cenicero. Donde un clip no los mueve quedan los sprites de la escena (`Rest`)
    a.add('RestTop', ['kd_top_cigar_ash_main_0001'])
    a.add('RestBottom', ['kd_cigar_ash_body_main_0001'])
    for key, clip in (('Vanish', 'cigar_teleport'), ('Hidden', 'cigar_teleport_warning'), ('Appear', 'cigar_teleport_end')):
        a.play(key + 'Top', clip, 'Top')
        a.play(key + 'Bottom', clip, 'Bottom')
    # la que deja en el otro cenicero (LeftAshesTop y RightAshesTop, con su AshesBottom)
    a.add('LeftoverTop', ['kd_top_cigar_ash_0004'])
    a.add('LeftoverBottom', ['kd_cigar_ash_body_0016'])
    a.play('Spit', 'bullet')
    a.play('Trail', 'bullet_fx', loop=False)
    a.play('Ghost', 'demon')
    for letter in 'abc':
        a.play('Wisp' + letter.upper(), 'demon_fx_' + letter, loop=False)
    for letter in 'ab':
        a.play('Smoke' + letter.upper(), 'effect_' + letter, loop=False)
        a.play('Smoke' + letter.upper() + 'Back', 'effect_' + letter, 'Bottom', loop=False)
    a.add('Portrait', ['death_card_mugshot_cigar'])
    # `Root` del fantasma, de donde salen sus jirones: un punto por cuadro de 60 Hz (el clip dura 50)
    clip = unity_anim.Clip(UNITY / 'AnimationClip' / (CLIPS + 'demon.anim'))
    root = clip.find('position', 'Root')
    points = [unity_anim.value(root, i / 60)[:2] for i in range(round(clip.stop * 60))]
    a.extra.append(f'static constexpr float ghost_root[{len(points)}][2] = {{' +
                   ', '.join(f'{{{x:.2f}f, {y:.2f}f}}' for x, y in points) + '};')
    a.emit()


def scenery():
    a = CigarAtlas()
    a.group('Scenery')
    # `ScrollingSprite`: da la vuelta, asi que a cada mitad la rodea la otra
    img, x, y, unit = a.drawing('kd_cigar_bg_smokers-loop')
    for key, name in zip(('SmokersL', 'SmokersR'), a.halves('smokers', np.asarray(img), x, y, wrap=True)):
        a.add(key, [name])
    a.extra.append(f'constexpr float smokers_scale = {1 / unit:.6f}f; // no va a un pixel por unidad')
    a.extra.append(f'constexpr float smokers_width = {img.width / unit:.3f}f;')
    for key, name in (('SmokeBottom', 'mg_smoke_btm'), ('SmokeLeft', 'mg_smoke_top_left'), ('SmokeRight', 'mg_smoke_top_right'),
                      ('SmokeFront', 'smoke_fg'), ('LeftTray', 'ashtray_left_bk'), ('LeftTrayFront', 'ashtray_left_fr'),
                      ('RightTray', 'ashtray_right_bk'), ('RightTrayFront', 'ashtray_right_fr')):
        a.add(key, ['kd_cigar_bg_' + name])
    # el fuego: FireFG.controller encadena a y b en el del fondo, y b y a en el del medio
    for key, clips in (('FireFar', ('back_a', 'back_b')), ('FireMid', ('mid_b', 'mid_a')), ('FireNear', ('front_a',))):
        first = len(a.anims)
        for n, clip in enumerate(clips):
            a.play(f'{key}{n}', 'fire_' + clip, 0)
        parts, a.anims[first:] = a.anims[first:], []
        a.anims.append((key, parts[0][1], sum(p[2] for p in parts), parts[0][3], True))
    # SmokeTop y SmokeTop2 (shader Screen, que da s + d(1 - s)): el color ya multiplicado por su alfa, sobre negro
    names = []
    for n in range(1, SMOKE + 1):
        name = f'kd_cigar_bg_top_smoke_{n:04d}'
        img, x, y, _ = a.drawing(name)
        rgba = np.asarray(img).astype(np.uint16)
        ink = ((rgba[..., :3] * rgba[..., 3:] + 127) // 255).astype(np.uint8)
        names.append(a.halves(name, ink, x, y))
    for part in [p for pair in names for p in pair]:
        a.images[part]['img'] = a.images[part]['img'].convert('RGBA')
    a.add('SmokeTopL', [pair[0] for pair in names])
    a.add('SmokeTopR', [pair[1] for pair in names])
    a.emit(bg=True)


def publish(tmp):
    """Las hojas, a assets/; las dos cabeceras, juntas en shared/dice_cigar_atlas.h."""
    head = [(tmp / 'shared' / f'dice_cigar{s}_atlas.h').read_text(encoding='utf8') for s in ('', '_bg')]
    second = head[1].split('// tools/pack_dice_cigar_atlas.py\n')[1]
    (ROOT / 'shared/dice_cigar_atlas.h').write_text(head[0].rstrip('\n') + '\n\n' + second, encoding='utf8', newline='\n')
    total = 0
    for stem in ('dice_cigar_atlas', 'dice_cigar_bg_atlas'):
        count = len(list((tmp / 'assets').glob(stem + '_*.qoi')))
        for n in range(count):
            total += shutil.copyfile(tmp / 'assets' / f'{stem}_{n}.qoi', ROOT / 'assets' / f'{stem}_{n}.qoi').stat().st_size
        if (ROOT / 'assets' / f'{stem}_{count}.qoi').exists():
            print(f'OJO: borra {stem}_{count}.qoi y las que sigan: son de una version anterior')
    print(f'{total / 1e6:.1f} MB en assets/')


if __name__ == '__main__':
    os.environ.setdefault('PNG2QOI', str(ROOT / 'tools/png2qoi.exe'))
    with tempfile.TemporaryDirectory() as folder:
        pack_isle2.ROOT = Path(folder)
        for name in ('assets', 'shared'):
            (Path(folder) / name).mkdir()
        actors()
        scenery()
        publish(Path(folder))
