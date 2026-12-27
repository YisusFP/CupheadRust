"""Decorado de Rugged Ridge (scene_level_platforming_3_2F): cada SpriteRenderer que no es un actor, con lo que lo mueve.

- `PARALLAX`: PlatformingLevelParallax (speed 0 = fijo). `MOVER`: hijo de una pieza que mueve el core (MOVERS).
- `TOP`: topBackground del elevador (Drag_Mountains): parallax hasta que arranca y despues se va con ScrollingPieces.
- `BOTTOM`: bottomBackground (Drag_Ruins): llega con ScrollingPieces y recupera su parallax cuando para.
- `LOOP`: los cinco ScrollingBackgroundElevator que dan vueltas mientras sube (`loops`).
- `drift`: ScrollingSprite (nubes y niebla), con sus copias a los lados.

Mascaras (mat_alpha_mask): el alfa del destino recorta lo que lleva mat_alpha_masked. Aqui se resuelven sin stencil:
- Agujeros del muro del castillo: el bosque se dibuja dentro de la caja del agujero y encima va un parche con el trozo de
  muro que la mascara no quita (`patches`).
- Muro del elevador: solo se ve en las cajas de sus mascaras, bajo la diagonal de la rampa. Nubes de la montana (material invertido): fuera de las
  cajas grandes que tapan de x = 8997 a 17101.
"""
import math
import re

import numpy as np
from PIL import Image

from pack_circus_atlas import PAGE, view_range, zones_of
from pack_forest_atlas import ancestors, mono, scripts
from pack_tree_enemies import layer_of

PARALLAX, MOVER, TOP, BOTTOM, LOOP = range(5)
MASKS = {'f2f7e1'}
MASKED, REVERSED = {'4281f6', 'fa645f'}, {'90d414'}  # 166bc6 (cielo del elevador) no tiene mascara antes
HOLES, STONES, CLOUDS = 1, 2, 3
ACTORS = {'LevelCoin', 'MountainPlatformingLevelFlamer', 'MountainPlatformingLevelFan', 'MountainPlatformingLevelWall',
          'MountainLevelGiantPlatform', 'MountainPlatformingLevelScalePart', 'MountainPlatformingLevelCyclops',
          'MountainPlatformingLevelCyclopsPeek'}
LOOPS = [('Level/StoneWallLoop', 1.0), ('Level/Ramp Pieces', 1.0), ('Level/CloudsLoop', 1.25),
         ('Level/ElevatorDecorLoop', 1.25), ('Gameplay/ELEVATOR_BG/BG Pieces', 0.75)]
CAM0 = (-86.0, 145.0)            # camara de la escena: basePos de Drag_Ruins
RISE = (-2549.0, 2670.0)         # recorrido de ScrollingPieces
LOCK = 10114.0                   # x de camara con el elevador en marcha
LIFT_CAM = (LOCK - 900.0, LOCK + 2900.0)
# mg_castle_back_wall_loop va en -52: todo lo de detras baja 50 para que lo enmascarado quepa entre el muro y los marcos.
BEHIND = 50
# Hipotenusa de las mascaras del muro del elevador: x + y no cambia con nada de lo que sube por la rampa.
STONE_EDGE = 9449.0
SEAM = 6  # lo que un parche pasa de su caja: el bosque se recorta por texeles enteros
JOINT = 2
CLOUD_EDGE = 13049.0 - 126.63 * 32


def rotated(img, left, top, unit, sx, sy, angle):
    """El dibujo con su escala y su giro alrededor del pivote (grados, antihorario), a un pixel por unidad."""
    a = math.radians(angle)
    c, s = math.cos(a), math.sin(a)
    left, top, w, h = left * sx, top * sy, img.width * unit * sx, img.height * unit * sy
    pts = [(c * x - s * y, s * x + c * y) for x in (left, left + w) for y in (top, top - h)]
    x0, y1 = math.floor(min(p[0] for p in pts)), math.ceil(max(p[1] for p in pts))
    size = (math.ceil(max(p[0] for p in pts)) - x0, y1 - math.floor(min(p[1] for p in pts)))
    out = placed(size, x0, y1, img, left / sx, top / sy, unit, 0, 0, sx, sy, angle)
    box = out.getchannel('A').getbbox()
    return out.crop(box), x0 + box[0], y1 - box[1], 1.0


def placed(size, x0, y1, img, left, top, unit, x, y, sx, sy, rot):
    """El sprite puesto en el mundo, visto en una ventana de `size` pixeles (1 por unidad) con esquina (x0, y1)."""
    a = math.radians(-rot)
    c, s = math.cos(a), math.sin(a)
    # pixel -> mundo -> local -> texel
    kx, ky = 1 / (sx * unit), 1 / (sy * unit)
    dx, dy = x0 - x, y1 - y
    m = (c * kx, s * kx, (c * dx - s * dy) * kx - left / unit,
         -s * ky, c * ky, -(s * dx + c * dy) * ky + top / unit)
    return img.convert('RGBa').transform(size, Image.Transform.AFFINE, m, Image.Resampling.BICUBIC).convert('RGBA')


class Decor:
    def __init__(self, art, scene, movers):
        self.art, self.s = art, scene
        by_path = {scene.path(g): g for g, (c, _) in scene.objs.items() if c == 'GameObject'}
        self.movers = [by_path[p] for p in movers]
        self.loops = [by_path[p] for p, _ in LOOPS]
        self.top = by_path['Gameplay/Elevator/ScrollingPieces/Drag_Mountains']
        self.bottom = by_path['Level_Art/BG/Drag_Ruins']
        self.cloud_edge = CLOUD_EDGE
        self.rows, self.holes, self.stones, self.props, self.drifts = [], [], [], [], []

    def add_all(self):
        for _, (cls, v) in self.s.objs.items():
            if cls == 'SpriteRenderer' and int(v.get('m_Enabled', 1)) and (v.get('m_Sprite') or {}).get('guid'):
                go = v['m_GameObject']['fileID']
                if self.s.active(go):
                    self.add(go, v)
        self.patches()
        self.close_joints()
        self.rows.sort(key=lambda d: (d['layer'], d['order']))

    def close_joints(self):
        """Lo que se repite en fila deja en la escena un pixel vacio entre copia y copia: el borde con tinta sigue JOINT
        unidades. Lo que da vueltas (`drifts`) mide justo una vuelta: la niebla es traslucida y dos capas se notarian."""
        rounds = {d['spr']: self.drifts[d['drift']][1] / abs(d['sx']) for d in self.rows if d['drift'] >= 0}
        for number in {d['spr'] for d in self.rows}:
            it = self.art.items[self.art.order[number]]
            if not re.search(r'loop|cloud|^sky_', it['name']) or '@' in it['name']:
                continue
            pixels, unit = np.asarray(it['img']), it['unit']
            alpha = pixels[..., 3] >= 100
            sides = [side.mean() > 0.25 for side in (alpha[:, 0], alpha[:, -1], alpha[0], alpha[-1])]
            left, right, top, bottom = (math.ceil(JOINT / unit) * int(inked) for inked in sides)
            wide = None
            if number in rounds:
                wide = rounds[number] / unit  # en texeles, con decimales
                if abs(wide - it['w']) > 8:
                    continue
                left, right, top, bottom = 0, max(0, math.ceil(wide) - it['w']), 0, 0
            img = Image.fromarray(np.pad(pixels, ((top, bottom), (left, right), (0, 0)), mode='edge'))
            it.update(left=it['left'] - left * unit, top=it['top'] + top * unit)
            wide = wide or img.width
            size = min(math.ceil(wide), PAGE)
            if wide != size:  # encoge menos de un texel, o un 0.2 % en las tiras que ya llenaban la pagina
                it['unit'] *= wide / size
                img = img.convert('RGBa').resize((size, round(img.height * size / wide)), Image.Resampling.BICUBIC,
                                                 (0, 0, wide, img.height)).convert('RGBA')
            it.update(img=img, w=img.width, h=img.height)

    def motion(self, go, chain, x, y):
        """Lo que mueve al sprite y su posicion relativa a eso."""
        s, d = self.s, dict(speed=0.0, speed_y=0.0, mode=PARALLAX, link=-1)
        for a in chain:
            p = mono(s, a, 'PlatformingLevelParallax')
            if p is not None:
                k, back = int(p['_layer']) + 1, int(p['_side']) == 0
                rx, ry, *_ = s.go_world(a)
                x, y = float(p['basePos']['x']) + x - rx, float(p['basePos']['y']) + y - ry
                child = mono(s, go, 'PlatformingLevelParallaxChild')
                speed = (0.05 if back else -0.05) * k
                d.update(speed=speed, speed_y=float(p['overrideYSpeed']) if int(p['overrideLayerYSpeed']) else speed,
                         layer=0 if back else 7, col=p['_color'], order=(-100 if back else 100) * k + int(p['_sortingOrderOffset'])
                         + (int(child['_sortingOrderOffset']) if child else 0))
                break
        if self.top in chain:
            d['mode'] = TOP
        elif self.bottom in chain:
            d['mode'] = BOTTOM
        else:
            for mode, roots in ((LOOP, self.loops), (MOVER, self.movers)):
                root = next((a for a in chain if a in roots), None)
                if root is not None:
                    d.update(mode=mode, link=roots.index(root))
                    if mode == MOVER:  # relativo al origen que da el core
                        rx, ry, *_ = s.go_world(root)
                        x, y = x - rx, y - ry
                    break
        return d, x, y

    def span(self, d, x, reach):
        """x de camara entre las que se puede ver."""
        lo, hi = view_range(x, reach, d['speed'])
        if d['mode'] == PARALLAX:
            return [(lo, hi)]
        if d['mode'] == TOP:
            return [(lo, min(hi, LOCK)), LIFT_CAM] if lo < LOCK else [LIFT_CAM]
        if d['mode'] == BOTTOM:
            after = view_range(x + CAM0[0] * d['speed'] + RISE[0] - LOCK * d['speed'], reach, d['speed'])
            return [LIFT_CAM] + ([after] if after[1] > LOCK else [])
        if d['mode'] == LOOP:  # quietos hasta que arranca el elevador
            return [(min(lo, LIFT_CAM[0]), LIFT_CAM[0]), LIFT_CAM] if hi > 0 and lo < LIFT_CAM[1] else [LIFT_CAM]
        ox, _, *_ = self.s.go_world(self.movers[d['link']])
        if d['link'] == len(self.movers) - 1:  # ScrollingPieces
            after = view_range(x + ox + RISE[0], reach, 0)
            return [view_range(x + ox, reach, 0), (max(after[0], LIFT_CAM[0]), after[1])]
        return [view_range(x + ox, reach + 200, 0)]

    def add(self, go, v):
        s = self.s
        chain = list(ancestors(s, go))
        if any(n in ACTORS for a in chain for n in scripts(s, a) if n):
            return
        x, y, sx, sy, rot = s.go_world(go)
        sx, sy = (-sx if int(v.get('m_FlipX', 0)) else sx), (-sy if int(v.get('m_FlipY', 0)) else sy)
        d = dict(rot=rot, col=v['m_Color'], layer=layer_of(v), order=int(v['m_SortingOrder']), name=s.path(go), clip=0, drift=-1)
        move, x, y = self.motion(go, chain, x, y)
        d.update(move)
        guid, material = v['m_Sprite']['guid'], (v.get('m_Materials') or [{}])[0].get('guid', '')[:6]
        if material in MASKS:
            self.mask(d, guid, x, y, sx, sy, rot)
            return
        if any(c[1] == 'Animator' for c in s.comps(go)):
            self.props.append(dict(d, go=go, x=x, y=y, sx=sx, sy=sy))
            return
        if material in MASKED:
            d['clip'] = STONES if d['mode'] == LOOP else HOLES
        elif material in REVERSED:
            d['clip'] = CLOUDS
        if d['clip'] and abs(rot) > 0.1:  # la PSP recorta por texeles: lo girado va ya girado
            assert sx > 0 and sy > 0
            sid = self.turned(guid, sx, sy, rot, STONE_EDGE - x - y if d['clip'] == STONES else None)
            if sid is None:
                return
            d['rot'], rot, sx, sy = 0.0, 0.0, 1.0, 1.0
        else:
            sid = self.art.sprite(guid, 0)
        it = self.art.items[self.art.order[sid]]
        reach = max(abs(it['left']), abs(it['left'] + it['w'] * it['unit']), abs(it['top']),
                    abs(it['top'] - it['h'] * it['unit'])) * max(abs(sx), abs(sy))
        sc = mono(s, go, 'ScrollingSprite')
        if sc is not None:
            size = self.size(guid) * abs(sx) - float(sc['offset'])
            d['drift'] = len(self.drifts)
            self.drifts.append((float(sc['speed']), size, int(sc['count'])))
            reach += size * (int(sc['count']) + 1)
        spans = self.span(d, x, reach)
        if d['clip'] == CLOUDS:
            spans = [(lo, min(hi, CLOUD_EDGE + 640 / 0.811)) for lo, hi in spans]
        for lo, hi in spans:
            it['zones'] |= zones_of(lo, hi)
        self.rows.append(dict(d, spr=sid, x=x, y=y, sx=sx, sy=sy, lo=min(a for a, _ in spans), hi=max(b for _, b in spans)))

    def loop_rows(self):
        """ScrollingBackgroundElevator.SetUp: startPos y endPos respecto a la posicion en la escena."""
        s, out = self.s, []
        for go, (_, rate) in zip(self.loops, LOOPS):
            v = mono(s, go, 'ScrollingBackgroundElevator')
            x, y, *_ = s.go_world(go)
            first, last = (s.go_world(s.objs[v[k]['fileID']][1]['m_GameObject']['fileID'])[:2] for k in ('firstSprite', 'lastSprite'))
            start = (first[0] - x, first[1] - y) if int(v['isBackground']) else (-800 * math.sqrt(0.5), 800 * math.sqrt(0.5))
            out.append((rate, *start, last[0] - x, last[1] - y))
        return out

    def size(self, guid):
        """sprite.bounds.size.x: el rect entero, no lo opaco."""
        text = (self.art.assets / 'Sprite' / (self.art.names[guid] + '.asset')).read_text(encoding='utf8')
        return float(re.search(r'\n    width: (\S+)', text)[1]) / float(re.search(r'm_PixelsToUnits: (\S+)', text)[1])

    def turned(self, guid, sx, sy, rot, edge):
        """El dibujo ya girado y, con `edge`, sin lo que pasa de x + y = edge. None si no queda nada."""
        name = f'{self.art.names[guid]}@{sx:.2f},{sy:.2f},{rot:.0f}' + ('' if edge is None else f',{edge:.0f}')
        if name not in self.art.items:
            img, left, top, unit = self.art.load(guid)
            img, left, top, unit = rotated(img, left, top, unit, sx, sy, rot)
            if edge is not None:
                pixels = np.array(img)
                across = left + np.arange(img.width)[None, :] + top - np.arange(img.height)[:, None]
                pixels[..., 3] = np.where(across > edge, 0, pixels[..., 3])
                img = Image.fromarray(pixels)
                box = img.getchannel('A').getbbox()
                if box is None:
                    return None
                img, left, top = img.crop(box), left + box[0], top - box[1]
            self.art.include(name, img, left, top, unit)
        return self.art.items[name]['id']

    def mask(self, d, guid, x, y, sx, sy, rot):
        if self.art.names[guid].startswith('whiteSquare') or d['order'] == -6:
            return  # cajas de las nubes (CLOUD_EDGE) y StoneWall_masked, que no tapan nada visible
        img, left, top, unit = self.art.load(guid)
        if d['order'] == -12:
            self.stones.append((d['mode'] == BOTTOM, x + left, y + top, x + left + img.width * unit, y + top - img.height * unit))
            return
        assert d['order'] == -51, d
        turned, left, top, _ = rotated(img, left, top, unit, sx, sy, rot)
        x0, y1 = math.floor(x + left), math.ceil(y + top)
        self.holes.append(dict(x0=x0, y1=y1, x1=math.ceil(x + left + turned.width), y0=math.floor(y + top - turned.height),
                               img=img, at=(x, y, sx, sy, rot), base=self.art.load(guid)[1:]))

    def patches(self):
        for d in self.rows:
            if d['clip'] == HOLES or (d['layer'] == 0 and d['order'] <= -52):
                d['order'] -= BEHIND
        walls = [d for d in self.rows if 'mg_castle_back_wall_loop' in d['name'] and d['layer'] == 0]
        for n, h in enumerate(sorted(self.holes, key=lambda h: h['x0'])):
            h = dict(h, x0=h['x0'] - SEAM, y0=h['y0'] - SEAM, x1=h['x1'] + SEAM, y1=h['y1'] + SEAM)
            size = (h['x1'] - h['x0'], h['y1'] - h['y0'])
            wall = Image.new('RGBA', size)
            for d in walls:
                it = self.art.items[self.art.order[d['spr']]]
                wall.alpha_composite(placed(size, h['x0'], h['y1'], it['img'], it['left'], it['top'], it['unit'], d['x'], d['y'],
                                            d['sx'], d['sy'], d['rot']))
            gone = np.zeros(size[::-1], np.uint8)
            for o in self.holes:  # el bosque se ve por todas las mascaras que caen en la caja
                if o['x0'] < h['x1'] and o['x1'] > h['x0'] and o['y0'] < h['y1'] and o['y1'] > h['y0']:
                    cut = placed(size, h['x0'], h['y1'], o['img'], *o['base'], *o['at']).getchannel('A')
                    gone = np.maximum(gone, np.asarray(cut))
            alpha = np.asarray(wall.getchannel('A')).astype(int) * (255 - gone.astype(int)) // 255
            wall.putalpha(Image.fromarray(alpha.astype(np.uint8)))
            box = wall.getchannel('A').getbbox()
            sid = self.art.include(f'patch_{n}', wall.crop(box), float(box[0]), float(-box[1]), 1.0)
            lo, hi = view_range(h['x0'] + size[0] / 2, size[0] / 2, 0)
            self.art.items[f'patch_{n}']['zones'] |= zones_of(lo, hi)
            self.rows.append(dict(rot=0.0, col=dict(r=1, g=1, b=1, a=1), layer=0, order=-51, speed=0.0, speed_y=0.0, mode=PARALLAX,
                                  link=-1, clip=0, drift=-1, name=f'parche {n}', spr=sid, x=float(h['x0']), y=float(h['y1']),
                                  sx=1.0, sy=1.0, lo=lo, hi=hi))
