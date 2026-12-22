"""Pruebas del alcance del salto. Las corre tools/test_level_editor.py; ninguna abre una ventana."""
import re
import unittest
from pathlib import Path

from . import poses, reach, scene
from .model import Document
from .reach import Spot
from .session import Session

CORE = Path(__file__).resolve().parents[2] / 'core/src'
ARENA = {'min_x': -600, 'max_x': 600, 'ground_y': -250, 'ceiling_y': 350}
BOSS = {'x': 400, 'y': 0, 'half_w': 50, 'half_h': 80, 'max_hp': 100}

# Lo que dio `game_update` con el jugador corriendo a la derecha y el boton de salto sostenido: (dash, parry) en ese
# cuadro, el punto mas alto y algunos cuadros (n, x, y). Salio de una prueba temporal de core.
ENGINE = [
    ((0, 0), 283.2836, {1: (8.1667, 18.7206), 10: (81.6667, 187.2062), 21: (171.5, 283.2836), 38: (310.3333, 36.5258)}),
    ((22, 0), 283.696, {22: (171.5, 283.696), 39: (483.1668, 283.696), 40: (483.1668, 282.0316), 56: (613.8337, 30.3398)}),
    ((5, 0), 93.6031, {5: (32.6667, 93.6031), 22: (344.3333, 93.6031), 30: (401.4999, 33.6853)}),
    ((0, 21), 488.9274, {22: (179.6667, 308.6192), 37: (302.1667, 488.9274), 62: (506.3331, 25.489)}),
    ((0, 10), 392.8499, {11: (89.8333, 212.5418), 30: (245.0001, 377.6855)}),
]


def standing_on(x, y, half_w):
    return reach.spot_of({**ARENA, 'min_x': -9999, 'max_x': 9999}, x, y, half_w)


class Reach(unittest.TestCase):
    def test_constants_match_the_core(self):
        for file, names in (('types/consts.rs', 'MOVE_SPEED MAX_SPEED_Y GRAVITY_RATE JUMP_POWER JUMP_HOLD_MAX DASH_SPEED '
                                                'DASH_TIME PARRY_POWER'),
                            ('levels/platform.rs', 'LAND_REACH LAND_TOLERANCE')):
            rust = (CORE / file).read_text(encoding='utf-8')
            for name in names.split():
                value = re.search(rf'const {name}: f32 = ([-\d. */()]+);', rust)
                self.assertTrue(value, f'{name} ya no esta en {file}')
                self.assertEqual(eval(value[1], {'__builtins__': {}}), getattr(reach, name), name)
        body = (CORE / 'types/hurtboxes.rs').read_text(encoding='utf-8')
        self.assertIn(f'(y + {reach.FEET}.0, {scene.PLAYER_HALF[0]}.0, {scene.PLAYER_HALF[1]})', body)

    def test_the_path_is_the_one_of_the_engine(self):
        for (dash, parry), top, frames in ENGINE:
            steps = reach.path(dash, parry)
            self.assertAlmostEqual(max(s.y for s in steps), top, delta=0.001)
            for n, (x, y) in frames.items():
                self.assertAlmostEqual(steps[n].x, x, delta=0.001)
                self.assertAlmostEqual(steps[n].y, y, delta=0.001)
        self.assertEqual(reach.peak(), 21)

    def test_each_move_adds_something(self):
        self.assertAlmostEqual(reach.width('jump'), 321.4, delta=0.1)
        self.assertAlmostEqual(reach.width('dash'), 623.0, delta=0.1)
        self.assertGreater(reach.height('parry'), reach.height('jump') + 200)
        self.assertAlmostEqual(reach.height('dash'), reach.height('jump'), delta=1, msg='el dash no sube')

    def test_platforms_from_the_ground(self):
        floor = Spot(-600, 0, 0)
        # subir: la tapa puede quedar hasta 20 px arriba de los pies
        for rise, how in ((100, 'jump'), (302, 'jump'), (304, 'dash'), (306, None)):
            self.assertEqual(reach.reachable(floor, standing_on(50, rise, 60)), how, rise)
        # cruzar un hueco a la misma altura; de cada lado se asoma 25.01 px
        for gap, how in ((300, 'jump'), (340, 'dash'), (660, 'dash'), (700, None)):
            self.assertEqual(reach.reachable(floor, Spot(gap, gap + 100, 0)), how, gap)
            self.assertEqual(reach.reachable(Spot(gap, gap + 100, 0), floor), how, 'igual hacia la izquierda')
        self.assertEqual(reach.reachable(floor, standing_on(400, 0, 74.99)), 'jump', '400 - 74.99 - 25.01 = 300')
        # mas alto se llega menos lejos, y mas abajo, mas
        far = [reach.farthest(rise) for rise in (280, 200, 100, 0, -200)]
        self.assertEqual(far, sorted(far))
        self.assertIsNone(reach.farthest(306, True))
        self.assertAlmostEqual(reach.highest(), 302.03, delta=0.01)

    def test_the_edges_found_by_playing(self):
        """Plataformas al azar cerca del limite: (hueco, altura, como llego el mejor intento con el motor real)."""
        for gap, rise, how in CASES:
            self.assertEqual(reach.reachable(Spot(-900, 0, 0), Spot(gap, gap + 80, rise)), how, (gap, rise))

    def test_limits_pits_and_supports(self):
        self.assertIsNone(reach.spot_of(ARENA, 700, 0, 50), 'fuera de los limites del jugador')
        self.assertEqual(reach.spot_of(ARENA, 600, 0, 50)[:2], (600 - 75.01, 600))
        self.assertIsNone(reach.ground({**ARENA, 'hazard_floor': True}))
        self.assertIsNone(reach.reachable(None, Spot(0, 1, 0)))
        plats = [poses.Plat(0, 0, -100, 50), poses.Plat(1, 10, 0, 50)]
        at = lambda x, feet, **arena: reach.standing({**ARENA, **arena}, plats, x, feet)  # noqa: E731
        under = [at(*where)[0] for where in ((0, 5), (0, -20), (0, -21), (0, -200), (300, 5))]
        self.assertEqual(under, [1, 1, 0, None, None])
        self.assertEqual(at(300, 5)[1].y, -250)
        self.assertEqual(at(300, 5, hazard_floor=True), (None, None))


# las mas cercanas al limite, de las 4000 que se jugaron con el motor
CASES = [
    (277.1, 135.2, 'jump'), (301.5, 81.5, 'jump'), (276.2, 155.3, 'jump'), (275.7, 153.4, 'jump'),
    (124.9, 302.0, 'jump'), (242.0, 229.8, 'jump'), (241.9, 227.3, 'jump'), (233.5, 239.2, 'jump'),
    (499.4, 292.4, 'dash'), (556.5, 242.0, 'dash'), (44.0, 303.1, 'dash'), (106.4, 303.1, 'dash'),
    (604.6, 169.4, 'dash'), (514.7, 286.2, 'dash'), (303.4, 83.1, 'dash'), (47.3, 302.6, 'dash'),
    (597.6, 187.6, None), (597.7, 187.8, None), (639.2, 90.5, None), (590.3, 201.0, None),
    (598.7, 186.2, None), (623.9, 138.9, None), (599.5, 177.4, None), (657.1, 59.6, None),
]


class Guide(unittest.TestCase):
    def setUp(self):
        self.s = Session(Document({'arena': ARENA, 'boss': BOSS, 'platforms': [
            {'x0': -350, 'y0': -100, 'half_w': 60}, {'x0': 500, 'y0': 40, 'half_w': 40},
            {'x0': -300, 'y0': 200, 'half_w': 60}, {'x0': 0, 'y0': 0, 'half_w': 60, 'phases': [1]}]}))
        self.s.reach = True

    def notes(self):
        return [x.text for x in self.s.shapes() if 'llega' in x.text]

    def test_it_is_off_until_asked_and_never_in_the_way(self):
        shapes = self.s.shapes()
        guide = [x for x in shapes if x.style.startswith('reach')]
        self.assertEqual({x.style for x in guide} & {'reach_jump', 'reach_dash', 'reach_parry'},
                         {'reach_jump', 'reach_dash', 'reach_parry'})
        self.assertTrue(all(x.ref is None for x in guide), 'no se puede tocar')
        for x in guide:
            if x.kind == 'line' and x.style != 'reach_limit':
                self.assertTrue(all(-600 <= px <= 600 for px in x.pts[0::2]))
                self.assertGreaterEqual(min(x.pts[1::2]), -250, 'termina en el suelo')
        self.s.reach = False
        self.assertFalse([x for x in self.s.shapes() if x.style.startswith('reach')])
        self.assertFalse(self.s.doc.dirty)

    def test_it_follows_the_player(self):
        s = self.s
        self.assertEqual(self.notes(), ['llega con salto', 'llega con salto', 'no llega'], 'desde todo el suelo')
        player = next(x for x in s.shapes() if x.ref == scene.PLAYER)
        s.snap = False
        s.begin_drag(player)
        s.drag_to(player, -350 - player.at[0], -100 + reach.FEET - player.at[1])
        arc = next(x for x in s.shapes() if x.style == 'reach_jump' and x.kind == 'line')
        self.assertEqual(arc.pts[:2], (-350, -100), 'sale de sus pies')
        self.assertEqual(self.notes(), ['no llega', 'llega con salto'], 'desde la 0: la 1 queda lejos')
        s.set_phase(1)
        self.assertEqual(len(self.notes()), 3, 'solo las de la fase')
