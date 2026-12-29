"""Atlas de Tipsy Troop, minijefe del Rey Dado, para PC: assets/dice_booze_{,bg_}atlas_N.qoi y shared/dice_booze_atlas.h.

    CUPHEAD_UNITY=<export>/Assets  [PNG2QOI=<png2qoi>]  python tools/pack_dice_booze_atlas.py

Los clips salen de los .anim (tiempos y cuadros en blanco tal cual) y los dibujos, del SpriteAtlas del juego: el export los
deja sin textura. Todo va a su resolucion original.
"""
import json
import os
import shutil
import tempfile
from math import floor
from pathlib import Path

import pack_isle2
from pack_isle2 import BLANK, UNITY, Atlas
from unity_bundle import atlas_drawings

ROOT = Path(__file__).resolve().parents[1]
BUNDLES = 'diceboozelevel', 'mugshots'
PREFIXES = r'(decanter|martini|scotch|kingdice_alcohol)_'

# Adornos fijos de la escena: clip -> sprite. Su sitio y su orden, en shared/render_dice_booze.cpp.
SCENERY = [('Backdrop', 'backdrop'), ('DemonPair', 'demon-pair'), ('Table4', 'table4'), ('Spotlight4', 'spotlight-table4'),
           ('Table3', 'table3'), ('TiredDemon', 'tired-demon'), ('CigarAshtray', 'cigar+ashtray'),
           ('Spotlight3', 'spotlight-table3'), ('LeftPlant', 'left-plant'), ('PottedPlant', 'potted-plant'), ('Ghost', 'Ghost'),
           ('Table2', 'table2'), ('MobCouple', 'mob-couple'), ('Drinks2', 'drinks-table2'), ('HorseSkeleton', 'horse-skeleton'),
           ('Spotlight2', 'spotlight-table2'), ('FloatingDemon', 'floating-demon'), ('Table1', 'table1'),
           ('BeastLady', 'beastlady'), ('DemonLord', 'demon-lord'), ('Drinks1', 'drinks-table1'),
           ('Spotlight1', 'spotlight-table1'), ('FurStoleWoman', 'fur-stole-woman'), ('DemonLordArm', 'demon-lord-front-arm'),
           ('FancyCouple', 'fancy-couple'), ('Ground', 'Ground_(Table)'), ('Front', 'Foreground')]


class BoozeAtlas(Atlas):
    drawings = {}

    def __init__(self):
        super().__init__('dice_booze', PREFIXES)
        self.blanks = True
        cache = ROOT / 'tools/cache/sprite_guid.json'
        if cache.is_file():
            self.names.update(json.loads(cache.read_text()))
        if not self.drawings:
            for name in BUNDLES:
                self.drawings.update(atlas_drawings(UNITY / 'StreamingAssets/AssetBundles' / f'atlas_{name}'))

    def sprite(self, name):
        if name == BLANK:
            return super().sprite(name)
        if name not in self.images:
            img, x, y, unit = self.drawings[name]()
            assert name.startswith('death_card') or abs(unit - 1) < 1e-6, (name, unit)
            box = img.getbbox()
            img = img.crop(box)
            # el recorte del bundle trae centesimas de ruido: el sitio real cae en pixeles enteros o medios
            x, y = (round(v * 2 + .01) / 2 for v in (x, y))
            self.images[name] = dict(name=name, img=img, w=img.width, h=img.height,
                                     ox=floor(x + .5) + box[0], oy=floor(y + .5) + box[1])
        return self.images[name]

    def play(self, key, name, path=''):
        self.clip(key, 'anim_level_dice_palace_booze_' + name, path)


def actors():
    a = BoozeAtlas()
    a.group('Fight')
    # cada bebida, en el orden de `drinks::IDLE..DEATH`
    a.play('DecanterIdle', 'decanter_idle')
    a.play('DecanterAttack', 'decanter_attack')
    a.play('DecanterDeath', 'decanter_death')
    a.play('MartiniIdle', 'martini_idle')
    a.play('MartiniAttack', 'martini_attack')
    a.play('MartiniDeath', 'martini_death')
    a.play('TumblerIdle', 'tumbler_idle')
    a.play('TumblerStart', 'tumbler_attack_start')
    a.play('TumblerHold', 'tumbler_attack_warning')
    a.play('TumblerAttack', 'tumbler_attack')
    a.play('TumblerDeath', 'tumbler_death')
    a.play('Wave', 'tumbler_attack_spray', 'Spray_Out')
    a.play('Spray', 'decanter_spray_down')
    a.play('OliveAppear', 'olive_appear')
    a.play('OliveFly', 'olive_fly')
    a.play('OliveSpit', 'olive_attack')
    a.play('OliveDeath', 'olive_death')
    a.play('Pimento', 'olive_pimento', 'Sprite')
    a.play('PimentoPink', 'olive_pimento_pink', 'Sprite')
    a.add('Portrait', ['death_card_mugshot_alcohol'])
    a.group('Entrance')
    for key, name in [('DecanterIntro', 'decanter'), ('MartiniIntro', 'martini'), ('TumblerIntro', 'tumbler')]:
        a.play(key, name + '_intro')
    a.emit()


def scenery():
    a = BoozeAtlas()
    a.group('Scenery')
    for key, name in SCENERY:
        a.add(key, ['kingdice_alcohol_bg_' + name])
    a.emit(bg=True)


def publish(tmp):
    """Las hojas, a assets/; las dos cabeceras, juntas en shared/dice_booze_atlas.h."""
    head = [(tmp / 'shared' / f'dice_booze{s}_atlas.h').read_text(encoding='utf8') for s in ('', '_bg')]
    second = head[1].split('// tools/pack_dice_booze_atlas.py\n')[1]
    (ROOT / 'shared/dice_booze_atlas.h').write_text(head[0].rstrip('\n') + '\n\n' + second, encoding='utf8', newline='\n')
    total = 0
    for stem in ('dice_booze_atlas', 'dice_booze_bg_atlas'):
        count = len(list((tmp / 'assets').glob(stem + '_*.qoi')))
        for n in range(count):
            total += shutil.copyfile(tmp / 'assets' / f'{stem}_{n}.qoi', ROOT / 'assets' / f'{stem}_{n}.qoi').stat().st_size
        extra = ROOT / 'assets' / f'{stem}_{count}.qoi'
        if extra.exists():
            print('OJO: borra', extra.name, 'y las que sigan: son de una version anterior')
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
