"""Atlas de Funhouse Frazzle para PC: assets/funhouse_atlas_*.qoi (personajes) y assets/funhouse_bg_atlas_*.qoi
(decorado), en grupos que se cargan segun por donde va la camara.

Los clips salen de los .anim (tiempos y cuadros en blanco tal cual). El decorado sale de la escena con las reglas de
PlatformingLevelParallax (posicion = basePos + camara * speed; Resources/parallax/data.asset, tema 0) y va en
`funhouse_bg::decor`, ordenado por capa. Las bandas transportadoras (ScrollingSprite con mat_alpha_masked) van en
`funhouse_bg::belts` con su mascara ya calculada: el ovalo de su plataforma menos lo que se dibuja encima.

Uso: python tools/pack_funhouse_atlas.py <guidmap.json>   (el mismo mapa guid -> script de gen_funhouse_scene.py)
"""
import math
import re
import sys

from PIL import Image, ImageChops, ImageFilter

from gen_funhouse_scene import install_world
from pack_forest_atlas import SORT_LAYERS, ancestors, mono
from pack_isle2 import UNITY, Atlas
from unity_extract import load_sprite
from uscene import Scene

SCENE = UNITY / '_CUPHEAD/Scenes/Levels/Platforming/scene_level_platforming_2_2F.unity'
PREFIXES = (r'(lv2-2_|car_honk_|star_cannon_ball_|level_coin_|level_world_1_exit|generic_sm_|sm_generic_|'
            r'blimp_enemy_bullet_fx)')
HALF_W = 360 / 0.811 * 16 / 9
PAGE = 2040  # lado mayor de un sprite dentro de una pagina de 2048
LEVEL = 'anim_platforming_level_'
MASK, MASKED = ('f2f7e1859dbf07346a8edb5920a983e4', '1c5f2d50404c9d946ace306472b59e51'), \
    ('4281f63eb33cd4840a219114ae4cb432', '50a162dbca453424f89eefb8625e5fb9')
# Animators del decorado que solo giran: grados por segundo (Carnival_Circle, Ray_Circle, Spiral_2..4, Sunflower...).
SPINS = ('Carnival_Circle', 'Ray_Circle', 'Spiral_2', 'Spiral_3', 'Spiral_4', 'Sunflower_Circle',
         'Sunflower_Circle_Light')

# AssetRipper perdio la textura de estos 15 cuadros (su nombre empieza por un espacio de ancho cero). Los pixeles siguen
# en las hojas del SpriteAtlas; se localizaron por correlacion (> 0.93) contra el mismo dibujo del otro color.
# nombre: (hoja, x, y, volteo 0/1 horizontal/2 vertical, cuadro del otro color)
SHEET = 'sactx-4096x4096-BC7-PlatformingFunhouseLevel-4d37f9c6_{}.png'
LOST = {
    **{f'lv2-2_jack_idle_a_{i:04}': (*at, f'lv2-2_jack_idle_a_pink_{i:04}') for i, at in enumerate([
        (7, 2270, 795, 1), (7, 868, 1231, 0), (0, 1955, 2708, 0), (0, 858, 3763, 2),
        (6, 3212, 2042, 0), (8, 1271, 377, 0), (7, 3744, 575, 1), (8, 2003, 3567, 2)], 1)},
    **{f'lv2-2_jack_trans_a_to_b_pink_{i:04}': (*at, f'lv2-2_jack_trans_a_to_b_{i:04}') for i, at in enumerate([
        (7, 2172, 2651, 0), (7, 2390, 702, 0), (7, 3728, 1661, 0), (6, 3063, 30, 0),
        (0, 3101, 3495, 0), (7, 1686, 1760, 0), (0, 702, 3526, 0)], 1)},
}


class FunhouseAtlas(Atlas):
    def __init__(self):
        super().__init__('funhouse', PREFIXES)
        self.blanks = True
        self.half = r'$^'
        self.zones = []

    def zone(self, name, *spans):
        """Grupo de paginas y los tramos de camara en los que hace falta."""
        self.group(name)
        self.zones.append(spans)

    def sprite(self, name):
        if name in self.images or name == '(vacio)':
            return super().sprite(name)
        if len(self.sheets) > 3:
            self.sheets.clear()
        if name in LOST:
            return self.lost(name, *LOST[name])
        img, x0, x1, _, y1 = load_sprite(name, self.textures, self.sheets)
        ratio = min(1.0, PAGE / img.width, PAGE / img.height)
        if ratio < 1:  # estos ya vienen en la textura a menos resolucion que en pantalla
            img = img.resize((round(img.width * ratio), round(img.height * ratio)), Image.Resampling.LANCZOS)
        self.images[name] = dict(name=name, img=img, w=img.width, h=img.height, ox=round(x0 * ratio),
                                 oy=-round(y1 * ratio), scale=1 / ratio)
        return self.images[name]

    def lost(self, name, sheet, x, y, flip, twin):
        ref, pad = self.sprite(twin), 4
        path = str(UNITY / 'Texture2D' / SHEET.format(sheet))
        if path not in self.sheets:
            self.sheets[path] = Image.open(path).convert('RGBA')
        img = self.sheets[path].crop((x - pad, y - pad, x + ref['w'] + pad, y + ref['h'] + pad))
        if flip:
            img = img.transpose(Image.Transpose.FLIP_LEFT_RIGHT if flip == 1 else Image.Transpose.FLIP_TOP_BOTTOM)
        near = Image.new('L', img.size)
        near.paste(ref['img'].getchannel('A').point(lambda v: 255 if v > 8 else 0), (pad, pad))
        near = near.filter(ImageFilter.MaxFilter(2 * pad + 1))  # sin los sprites vecinos de la hoja
        img.putalpha(ImageChops.multiply(img.getchannel('A'), near))
        return self.derived(name, dict(ref, ox=ref['ox'] - pad, oy=ref['oy'] - pad), img)

    def derived(self, key, src, img):
        """Cuadro hecho a partir de otro, con su mismo lienzo."""
        x0, y0, x1, y1 = img.getbbox() or (0, 0, 1, 1)
        self.images[key] = dict(src, name=key, img=img.crop((x0, y0, x1, y1)), w=x1 - x0, h=y1 - y0,
                                ox=src['ox'] + x0, oy=src['oy'] + y0)
        return self.images[key]

    def reshape(self, first, make):
        """Cambia los cuadros de los clips desde `first` por make(cuadro)."""
        for _, start, count, *_ in self.anims[first:]:
            for i in range(start, start + count):
                if self.items[i]['name'] != '(vacio)':
                    self.items[i] = make(self.items[i])

    def finish(self, bg=False):
        spans = [f'{{{g}, {a:.0f}.f, {b:.0f}.f}}' for g, z in enumerate(self.zones) for a, b in z]
        self.extra.append('// Tramos de camara (x) en los que hace falta cada grupo.')
        self.extra.append('struct Zone { uint8_t group; float from, to; };')
        self.extra.append('static constexpr Zone zones[] = {' + ', '.join(spans) + '};')
        self.emit(bg)


def masked(atlas, a, mask):
    """Deja de `a` solo lo que cae dentro de `mask` (mat_alpha_masked_non_destructive)."""
    key = a['name'] + '#in'
    if key in atlas.images:
        return atlas.images[key]
    window = Image.new('L', a['img'].size)
    window.paste(mask['img'].getchannel('A'), (mask['ox'] - a['ox'], mask['oy'] - a['oy']))
    img = a['img'].copy()
    img.putalpha(ImageChops.multiply(img.getchannel('A'), window))
    return atlas.derived(key, a, img)


def premultiplied(atlas, f):
    """Para mezclar en modo pantalla (mat_parry_top) sin que cuente el color de lo transparente."""
    key = f['name'] + '#pre'
    if key in atlas.images:
        return atlas.images[key]
    r, g, b, alpha = f['img'].split()
    return atlas.derived(key, f, Image.merge('RGBA', [ImageChops.multiply(c, alpha) for c in (r, g, b)] + [alpha]))


def actors():
    a = FunhouseAtlas()
    ever = (-1000, 30000)

    a.zone('Always', ever)
    gravity = 'anim_platforming_gravity_switch_'
    for key, name in [('CardIdle', 'idle'), ('CardUp', 'spin_up'), ('CardSlow', 'slow_up')]:
        a.clip(key, gravity + name)
    a.clip('CardStars', gravity + 'sparkles', 'Sparkles')
    a.clip('CoinIdle', 'anim_level_coin_idle')
    a.clip('CoinDeath', 'anim_level_coin_death')
    for v in 'ABC':
        a.clip('Blast' + v, 'anim_platformer_small_explosion_' + v)
    a.clip('Lightning', 'anim_platformer_small_explosion_lightning')
    for v in 'AB':
        a.clip('Stars' + v, 'anim_platformer_small_explosion_stars_' + v)

    a.zone('Cars', (-1000, 7100))
    for n, v in enumerate('ABCD', 1):
        a.clip('Car' + v, 'anim_platforming_car', f'CarSprite{n}')
        first = len(a.anims)
        a.clip('Dome' + v, 'anim_platforming_car', f'CarSprite{n}/Canopy')
        a.reshape(first, lambda f: premultiplied(a, f))
    for v in 'abc':
        a.clip('Honk' + v.upper(), 'anim_platforming_car_honk_' + v)

    a.zone('Ducks', (-1000, 5600))
    a.clip('BigDuck', 'anim_platforming_big_duck_idle', 'Body')
    a.clip('BigTire', 'anim_platforming_big_duck_idle', 'Body/BackTire')
    a.clip('BigDeath', 'anim_platforming_big_duck_death', 'Body')
    a.clip('BigTireDeath', 'anim_platforming_big_duck_death', 'Body/BackTire')
    a.clip('SmallDuck', 'anim_platforming_small_duck', 'Body')
    a.clip('PinkDuck', LEVEL + 'small_duck_pink', 'Body')

    walls = [(4300, 7000), (21900, 25000)]
    wall = 'anim_funhouse_wall1_'
    a.zone('WallSet', *walls)
    a.clip('WallClosed', wall + 'wall_bothclosed', 'Wall')
    for side in ('Top', 'Bottom'):
        name = wall + 'wall_' + side.lower()
        a.clip(side + 'Opening', name + 'open_start', 'Wall')
        a.clip(side + 'Open', name + 'open', 'Wall')
        a.clip(side + 'Closing', name + 'close', 'Wall')
        a.clip(side + 'Cover', name + 'open', 'Wall/MouthCover')
        a.clip(side + 'Teeth', name + 'open', 'Wall/Teeth')
    a.clip('WallDead', wall + 'wall_death', 'Wall')
    a.clip('WallDeadCover', wall + 'wall_death', 'Wall/Cover')
    a.clip('EyeIdle', wall + 'eye_idle')
    a.clip('EyeHit', wall + 'eye_hit')
    a.clip('HornTop', wall + 'horn_attack_top', 'GunTop')
    a.clip('HornBottom', wall + 'horn_attack_bottom', 'GunBottom')
    a.clip('HornFxA', wall + 'horn_FX')
    a.clip('HornFxB', wall + 'horn_FX_2')
    a.clip('Kiss', wall + 'kiss')

    a.zone('TongueSet', walls[1])
    a.clip('SignTop', LEVEL + 'wall2_uh_oh_top', 'UhOhTop')
    a.clip('SignBottom', LEVEL + 'wall2_uh_oh_bottom', 'UhOhBottom')
    for key, name in [('TongueIn', 'tongue_intro'), ('Tongue', 'tongue'), ('TongueOut', 'tongue_outro')]:
        a.clip(key, LEVEL + 'funwall_' + name)
        a.clip(key + 'Shadow', LEVEL + 'funwall_' + name, 'Shadow')

    a.zone('CannonSet', (5400, 14300))
    cannon = 'anim_level_starcannon_'
    for v in 'ab':
        for key, name in [('Idle', 'idle'), ('Anti', 'shoot_anti'), ('Shoot', 'shoot')]:
            a.clip('Star' + v.upper() + key, f'{cannon}star_{v}_{name}')
    for barrel in '12':
        path = 'BlasterBarrel' + barrel
        for n in range(1, 5):
            a.clip(f'Turn{n}Barrel{barrel}', cannon + 'barrel_rotation' + (f'_{n}' if n > 1 else ''), path)
        a.clip('StraightBarrel' + barrel, cannon + 'barrel_shoot_straight', path)
        a.clip('DiagBarrel' + barrel, cannon + 'barrel_shoot_diag', path)
    a.clip('BarrelSmoke', cannon + 'fx_straight', 0)
    a.clip('StarShot', cannon + 'bullet')
    for n in '123':
        a.clip('Pop' + n, 'anim_level_flying_blimp_enemy_effect_' + n)

    a.zone('RocketSet', (5400, 15000))
    a.clip('RocketIdle', LEVEL + 'rocket_idle', 'Sprite')
    a.clip('RocketTurn', LEVEL + 'rocket_trans_to_spin', 'Sprite')
    a.clip('RocketSpin', LEVEL + 'rocket_spin', 'Sprite')
    a.clip('RocketWheel', LEVEL + 'rocket_spin_wheel', 'Wheel')
    a.clip('RocketFlash', LEVEL + 'rocket_explosion')
    a.clip('RocketSmoke', LEVEL + 'rocket_jet_smoke')
    a.clip('RocketLines', LEVEL + 'rocket_jet_firecracker_FX')
    for v in 'abc':
        a.clip('RocketMini' + v.upper(), LEVEL + 'rocket_jet_explosion_mini_' + v)

    a.zone('JackSet', (13000, 22300))
    for color in ('green', 'pink'):
        key = 'Jack' + color.title()
        for suffix, name in [('A', 'a'), ('AB', 'trans_a_b'), ('B', 'b'), ('BA', 'trans_b_a')]:
            a.clip(key + suffix, f'{LEVEL}jack_idle_{color}_{name}')
    a.clip('Box', LEVEL + 'jackbox_boil')
    front = a.sprite('lv2-2_jackinthebox_box_hole_mask_0001')
    # la cara de la caja tapa al sombrero izquierdo (mat_alpha_masked_non_destructive_reversed)
    first = len(a.anims)
    a.clip('BoxFront', LEVEL + 'jackbox_boil')
    a.reshape(first, lambda f: masked(a, f, front))
    a.clip('BoxHole', LEVEL + 'jackbox_boil', 'Hole')
    first = len(a.anims)
    for name in ('spin', 'up', 'left', 'down', 'right'):
        a.clip('BoxEye' + name.title(), LEVEL + 'jackbox_eye_' + name, 'Eye')
    a.reshape(first, lambda f: masked(a, f, front))
    for side in ('Top', 'Left', 'Bottom', 'Right'):
        a.clip('Hat' + side, LEVEL + 'jackbox_hat_boil', side)
    a.clip('BoxHead', LEVEL + 'jackbox_jack_head', 'JackPopOut')
    shot = LEVEL + 'jackbox_projectile'
    for side in ('top', 'left', 'bottom', 'right'):
        a.clip('Shot' + side.title(), f'{shot}_{side}_start')
    a.clip('ShotIdle', shot)
    a.clip('ShotAim', shot + '_move_start')
    a.clip('ShotMove', shot + '_move', 'Sprite')

    a.zone('TubaSet', (15000, 21700))
    tuba = LEVEL + 'tuba_'
    for name in ('idle', 'anti', 'attack', 'finish', 'death'):
        a.clip('Tuba' + name.title(), tuba + name)
    # recorta las notas mientras salen de la campana (mat_alpha_masked_non_destructive_reversed)
    a.clip('TubaMask', tuba + 'attack', 'Mask')
    a.clip('TubaFxA', tuba + 'attack_a_fx', 'Tuba_Attack_FX')
    a.clip('TubaFxB', tuba + 'attack_b_fx', 'Tuba_Attack_FX')
    for n in '1234':
        a.clip('TubaSmoke' + n, tuba + 'death', 'DeathFX' + n)
    for key, name in [('NoteBW', 'bw'), ('NoteA1', 'a1'), ('NoteA2', 'a2'), ('NoteA3', 'a3'), ('NoteEnd', 'exclaim')]:
        a.clip(key, tuba + 'attack_' + name)
    a.finish()


def spin_of(name):
    """Curva de giro de un clip de decorado, en grados por segundo."""
    src = (UNITY / 'AnimationClip' / (name + '.anim')).read_text(encoding='utf8')
    end = [float(z) for z in re.findall(r'value: \{x: \S+, y: \S+, z: (\S+)\}', src.split('m_EulerCurves:')[1])][1]
    return round(end / 360) * 360 / float(re.search(r'm_StopTime: ([\d.]+)', src)[1])


def controller_clip(guid, cache={}):
    """Clip del estado por defecto de un AnimatorController con un solo estado."""
    if not cache:
        clips = {}
        for meta in (UNITY / 'AnimationClip').glob('*.meta'):
            if meta.name[:-10] in SPINS or meta.name.startswith(LEVEL + 'star_'):
                clips[re.search(r'guid: (\w+)', meta.read_text())[1]] = meta.name[:-10]
        for meta in [m for pat in ('Star_*', 'lv2-2_*') for m in (UNITY / 'AnimatorController').glob(pat + '.meta')]:
            motion = re.search(r'm_Motion: \{.*guid: (\w+)', meta.with_suffix('').read_text())
            cache[re.search(r'guid: (\w+)', meta.read_text())[1]] = clips.get(motion[1]) if motion else None
    return cache[guid]


def rolling(s, go, roll):
    """ScrollingSprite.Update: por unidad de avance, cuanto se mueve en mundo; y por donde va al empezar."""
    tr = s.objs[s.go_tr[go]][1]
    parent = s.objs[tr['m_Father']['fileID']][1]['m_GameObject']['fileID']
    _, _, px, py, turn = s.go_world(parent)
    c, n = math.cos(math.radians(turn)), math.sin(math.radians(turn))
    start = float(tr['m_LocalPosition']['x'])
    sign, slope = 1 if int(roll['negativeDirection']) else -1, 0
    if int(roll['isRotated']):  # pos -= transform.right (en mundo) * speed, sobre la posicion local
        right = math.radians(s.go_world(go)[4])
        sign, slope = (-1 if math.cos(right) > 0 else 1), math.tan(right)
    ux, uy = c * px - n * py * slope, n * px + c * py * slope
    return dict(ux=ux * sign, uy=uy * sign, start=start * sign, back_x=start * ux, back_y=start * uy)


def collect(s, atlas):
    """SpriteRenderers del decorado y de las bandas, con su posicion para camara 0 y su velocidad."""
    out = []
    for fid, (cls, v) in s.objs.items():
        go = v.get('m_GameObject', {}).get('fileID') if cls == 'SpriteRenderer' else None
        if go is None or not int(v.get('m_Enabled', 1)) or not s.active(go):
            continue
        path, guid = s.path(go), v['m_Sprite'].get('guid')
        if not guid or path.startswith(('Gameplay/Ennemies', 'Gameplay/Reverse', 'Gameplay/Level_Coin')):
            continue
        x, y, sx, sy, rot = s.go_world(go)
        d = dict(name=atlas.resolve(guid), x=x, y=y, sx=sx, sy=sy, rot=rot, k=0.0, spin=0.0, anim=None,
                 layer=SORT_LAYERS[int(v['m_SortingLayerID']) % 2**32], order=int(v['m_SortingOrder']),
                 mat=v['m_Materials'][0].get('guid', ''), belt=None)
        for c in s.comps(go):
            if c[1] == 'Animator':
                clip = controller_clip(c[2]['m_Controller']['guid'])
                if clip in SPINS:
                    d['spin'] = spin_of(clip)
                else:
                    d['anim'] = clip
        for a in ancestors(s, go):
            p = mono(s, a, 'PlatformingLevelParallax')
            if p is None:
                continue
            assert int(p['_theme']) == 0 and not int(p['overrideLayerYSpeed'])
            assert all(float(p['_color'][c]) == 1 for c in 'rgba'), path
            layer, near = int(p['_layer']) + 1, int(p['_side'])
            rx, ry, *_ = s.go_world(a)
            d.update(k=(-0.05 if near else 0.05) * layer, layer=7 if near else 0,
                     x=float(p['basePos']['x']) + x - rx, y=float(p['basePos']['y']) + y - ry,
                     order=(100 if near else -100) * layer + int(p['_sortingOrderOffset']))
            child = mono(s, go, 'PlatformingLevelParallaxChild')
            d['order'] += int(child['_sortingOrderOffset']) if child else 0
            break
        roll = mono(s, go, 'ScrollingSprite') or mono(s, go, 'FunhousePlatformingLevelConveyorBelt')
        if roll:
            assert int(roll['axis']) == 0 and int(roll['count']) == 1 and float(roll['offset']) == 0
            assert float(roll['speed']) == 100
            d['belt'] = rolling(s, go, roll)
            # la vuelta deja localPosition.x en [0, ancho): el transform de la escena es solo el arranque
            d['x'] -= d['belt'].pop('back_x')
            d['y'] -= d['belt'].pop('back_y')
        out.append(d)
    out.sort(key=lambda d: (d['layer'], d['order']))
    return out


def stamp(atlas, canvas, corner, d, scale):
    """Alfa de `d` dibujado sobre un lienzo de mundo (esquina superior izquierda, `scale` px por unidad)."""
    f = atlas.sprite(d['name'])
    c, n = math.cos(math.radians(d['rot'])), math.sin(math.radians(d['rot']))
    k = f['scale']
    # de pixel del lienzo a pixel del sprite
    wx, wy = corner[0] - d['x'], corner[1] - d['y']
    u, v = (c / d['sx'] / k, n / d['sx'] / k), (-n / d['sy'] / k, c / d['sy'] / k)
    coef = (u[0] / scale, -u[1] / scale, u[0] * wx + u[1] * wy - f['ox'],
            -v[0] / scale, v[1] / scale, -(v[0] * wx + v[1] * wy) - f['oy'])
    alpha = Image.new('L', (f['w'] + 2, f['h'] + 2))
    alpha.paste(f['img'].getchannel('A'), (1, 1))
    coef = (*coef[:2], coef[2] + 1, *coef[3:5], coef[5] + 1)
    return alpha.transform(canvas, Image.Transform.AFFINE, coef, Image.Resampling.BILINEAR)


def belt_mask(atlas, items, belt, key):
    """Alfa de destino al llegar a la banda: AlphaMask la abre y lo opaco que se dibuja despues la vuelve a cerrar."""
    f, scale = atlas.sprite(belt['name']), 0.5
    half_w, half_h = 1.6 * f['w'] * f['scale'] * abs(belt['sx']), 1.2 * f['h'] * f['scale'] * abs(belt['sy']) + 80
    corner = (belt['x'] - half_w, belt['y'] + half_h)
    size = (round(2 * half_w * scale), round(2 * half_h * scale))
    window = Image.new('L', size)
    for d in items:
        if d is belt:
            break
        if d['layer'] != 0 or d['k'] or d['belt'] is not None or abs(d['x'] - belt['x']) > half_w + 700:
            continue
        a = stamp(atlas, size, corner, d, scale)
        if d['mat'] in MASK:
            window = ImageChops.lighter(window, a)
        else:
            window = ImageChops.multiply(window, ImageChops.invert(a))
    x0, y0, x1, y1 = window.getbbox()
    img = Image.merge('RGBA', [Image.new('L', (x1 - x0, y1 - y0), 255)] * 3 + [window.crop((x0, y0, x1, y1))])
    atlas.images[key] = dict(name=key, img=img, w=img.width, h=img.height, ox=0, oy=0, scale=1 / scale)
    return corner[0] + x0 / scale, corner[1] - y0 / scale


def seen_from(atlas, d):
    """Tramo de camara (x) desde el que se ve."""
    f = atlas.sprite(d['name'])
    reach = HALF_W + math.hypot(f['w'] * d['sx'], f['h'] * d['sy']) * f['scale'] / (1 if d['rot'] or d['spin'] else 2)
    centre = d['x'] + (0 if d['rot'] or d['spin'] else (f['ox'] + f['w'] / 2) * f['scale'] * d['sx'])
    return (centre - reach) / (1 - d['k']), (centre + reach) / (1 - d['k'])


def scenery(guidmap):
    s = Scene(str(SCENE), guidmap)
    install_world(s)
    a = FunhouseAtlas()
    items = collect(s, a)
    belts = [d for d in items if d['belt'] is not None]
    assert all(d['mat'] in MASKED for d in belts)
    for n, d in enumerate(belts):
        d['mask'] = f'mask{n}'
        d['mask_at'] = belt_mask(a, items, d, d['mask'])
    shown = [d for d in items if d['mat'] not in MASK]

    # un clip por sprite (o por animacion); primero los que se ven casi todo el nivel y luego por orden de aparicion
    use = {}
    for d in shown:
        lo, hi = seen_from(a, d)
        if hi < -86 or lo > 23790:
            continue
        for key in [d['anim'] or d['name']] + ([d['mask']] if d['belt'] is not None else []):
            old = use.get(key, (lo, hi))
            use[key] = (min(old[0], lo), max(old[1], hi))
    use = {k: (max(lo, -1000), min(hi, 25000)) for k, (lo, hi) in use.items()}
    order = sorted(use, key=lambda k: (use[k][1] - use[k][0] < 11000, use[k][0] + use[k][1]))
    clips, area, spans = {}, 1e9, []
    for key in order:
        frame = a.sprite(key) if key in a.images or not key.startswith(LEVEL) else None
        size = frame['w'] * frame['h'] if frame else 3e5
        if area + size > 7.0e6:
            a.group(f'Part{len(spans)}')
            spans.append(use[key])
            area = 0
        area += size
        spans[-1] = (min(spans[-1][0], use[key][0]), max(spans[-1][1], use[key][1]))
        clips[key] = len(a.anims)
        if frame:
            a.add(f'C{clips[key]}', [key])
        else:
            a.clip(f'C{clips[key]}', key)
    a.zones = [[span] for span in spans]
    assert len(spans) <= 16

    shown = [d for d in shown if seen_from(a, d)[1] > -86 and seen_from(a, d)[0] < 23790]
    front = next(i for i, d in enumerate(shown) if d['layer'] > 0)
    a.extra += ['// PlatformingLevelParallax: posicion = (x, y) + camara * k. `spin` en grados por segundo; `belt` >= 0: banda',
                '// de `belts`. Ordenado por SortingLayer (0 Background, 1 Default, 3 Player, 7 Foreground) y sortingOrder.',
                'struct Decor { uint16_t clip; int16_t order; uint8_t layer; int8_t belt; float x, y, k, sx, sy, rot, spin; };',
                f'constexpr int backdrop = {front}; // los primeros son de Background',
                'static constexpr Decor decor[] = {']
    for d in shown:
        belt = next((i for i, b in enumerate(belts) if b is d), -1)
        nums = ', '.join(f'{d[k]:.3f}f' for k in ('x', 'y', 'k', 'sx', 'sy', 'rot', 'spin'))
        key = d['anim'] or d['name']
        a.extra.append(f"    {{{clips[key]}, {d['order']}, {d['layer']}, {belt}, {nums}}}, // {key}")
    a.extra += ['};', '// ScrollingSprite: hacia donde rueda en mundo por px de avance, avance inicial, y su mascara (esquina superior',
                '// izquierda en mundo).', 'constexpr float belt_speed = 100.f;',
                'struct Belt { float ux, uy, start; uint16_t mask; float x, y; };', 'static constexpr Belt belts[] = {']
    for d in belts:
        x, y = d['mask_at']
        roll = d['belt']
        a.extra.append(f"    {{{roll['ux']:.5f}f, {roll['uy']:.5f}f, {roll['start']:.2f}f, {clips[d['mask']]}, {x:.2f}f, "
                       f"{y:.2f}f}},")
    a.extra.append('};')
    scales = [a.items[start].get('scale', 1.0) for _, start, *_ in a.anims]
    a.extra.append('static constexpr float clip_scale[] = {' + ', '.join(f'{v:.5f}f' for v in scales) + '};')
    a.finish(bg=True)


if __name__ == '__main__':
    actors()
    scenery(sys.argv[1])
