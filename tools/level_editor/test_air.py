"""Pruebas de los niveles de avion y de los titeres en el editor, sin abrir ventana."""
import copy
import json
import math
import tempfile
import unittest
from pathlib import Path

from .. import charte, chlvl
from . import flight, package, poses, puppets, scene, schema, simulate
from .model import Document
from .painter import Image
from .puppetdoc import PuppetDoc
from .schema import LevelError
from .session import Session

TEMPLATE = package.TEMPLATES / 'avion'


def template():
    return Document.open(TEMPLATE / 'nivel.json')


class Copy(unittest.TestCase):
    """Cada prueba con su propia copia de la plantilla."""

    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.dir = Path(tmp.name)
        self.level = package.start('avion', self.dir / 'mi nivel')


class AirLevels(unittest.TestCase):
    def test_routes_go_through_their_points(self):
        r = {'points': [[0, 0], [100, 0], [100, 300]], 'secs': 4}
        for shape in ('line', 'curve'):
            r['shape'] = shape
            for t, want in ((0, (0, 0)), (1, (100, 0)), (4, (100, 300)), (9, (100, 300))):
                self.assertLess(math.dist(flight.at(r, t), want), 1e-6, (shape, t))
        self.assertTrue(flight.done(r, 4) and not flight.done({**r, 'mode': 'loop'}, 4))
        self.assertLess(math.dist(flight.at({**r, 'mode': 'ping_pong'}, 8), (0, 0)), 1e-6)
        self.assertEqual(flight.at({**r, 'relative': True}, 0, (5, 6)), (5, 6))
        orbit = {'shape': 'orbit', 'points': [[10, 20], [5, 7]], 'secs': 2}
        self.assertLess(math.dist(flight.at(orbit, 0.5), (10, 27)), 1e-6)

    def test_waves_come_one_by_one_and_rides_carry_the_boss(self):
        lv = template().level
        self.assertEqual([len(poses.pose(lv, 0, t).minions) for t in (3.9, 4.05, 4.45, 5.6, 9.45)], [0, 1, 2, 5, 5])
        boss = poses.pose(lv, 0, 3).boss
        self.assertEqual((boss.move, boss.ride), (None, 0))
        self.assertLess(math.dist(boss[:2], flight.at(lv['routes'][0], 3)), 6)

    @unittest.skipUnless(simulate.state() == 'listo', 'falta compilar el simulador')
    def test_the_preview_agrees_with_the_engine(self):
        lv = copy.deepcopy(template().level)
        trace = simulate.run(lv, bot='quieto', secs=20)
        for k in range(5, len(trace), 11):
            f, real = trace.frames[k], trace.pose(k)
            if f['ph']:
                break
            for back in (0, 1):
                p = poses.pose(lv, 0, f['t'] - back / 60, real.boss[:2])
                pairs = [(p.boss, real.boss), *((a[1:], b[1:]) for a, b in zip(*(sorted(q.minions, key=lambda m: m.x)
                                                                         for q in (p, real))))]
                far = max(math.dist(a[:2], b[:2]) for a, b in pairs)
                if len(p.minions) == len(real.minions) and far < 6:
                    break
            else:
                self.fail(f'cuadro {k}: {far}')

    def test_points_are_dragged_added_and_removed(self):
        s = Session(template())
        s.select(('routes', 1))
        grip = next(q for q in s.shapes() if q.ref == ('routes', 1) and q.part == 'pt2')
        s.begin_drag(grip)
        s.drag_to(grip, 40, -30)
        s.end_drag()
        pts = s.level['routes'][1]['points']
        self.assertEqual((pts[2], len(pts)), ([100, 200], 5))
        s.toggle_point(200, 140, 9)
        self.assertEqual(s.level['routes'][1]['points'][2], [200, 140], 'entra entre sus vecinos')
        s.toggle_point(200, 140, 9)
        self.assertEqual(len(s.level['routes'][1]['points']), 5)
        s.undo()
        self.assertEqual(len(s.level['routes'][1]['points']), 6)
        s.select(('flight',))
        grip = next(q for q in s.shapes() if q.ref == ('flight',))
        s.begin_drag(grip)
        s.drag_to(grip, 20, 20)
        s.end_drag()
        self.assertEqual((s.level['flight']['start_x'], s.level['flight']['start_y']), (-360, 20))

    def test_dragging_a_riding_boss_moves_its_route(self):
        s = Session(template())
        s.snap = False
        s.set_time(3)
        body = next(q for q in s.shapes() if q.ref == ('boss',) and q.moves)
        s.begin_drag(body)
        s.drag_to(body, 0, 40)
        self.assertEqual(s.level['routes'][0]['points'][0][0], 390)
        s.end_drag()
        chlvl.pack(s.level)

    def test_deleting_keeps_the_numbers_right(self):
        doc = template()
        doc.delete(('routes', 0))
        self.assertEqual([w.get('route', 255) for w in doc.level['waves']], [0, 1, 255])
        self.assertEqual([r['route'] for r in doc.level['rides']], [255, 2])
        doc.delete(('triggers', 1))
        self.assertEqual((doc.level['guns'][0]['trigger'], doc.level['groups'][1]['members']), (1, [2]))
        doc.delete(('minions', 0))
        self.assertEqual([w['minion'] for w in doc.level['waves']], [255, 255, 0])
        self.assertTrue(any('no existe' in w for w in doc.check()[1]))

    def test_new_elements_work_and_names_are_unique(self):
        s = Session(Document())
        s.set('on', True, ('flight',))
        for table in ('routes', 'waves', 'rides', 'guns'):
            s.add(table)
        chlvl.pack(s.level)
        self.assertTrue(scene.build(s.level, 0, 1, sel=('waves', 0)))
        s.rename(('routes', 0), 'arco')
        self.assertIn((0, '0 · arco'), schema.choices(s.level, 'waves', 'route'))
        s.duplicate()
        s.add('routes')
        with self.assertRaises(LevelError):
            s.rename(('routes', 1), 'arco')
        s.set('on', False, ('flight',))
        self.assertEqual(schema.parse(schema.TABLES['routes'][0].fields[0][1], '1, 2; 3,5'), [[1, 2], [3, 5]])


class Packages(Copy):
    def test_a_copy_of_the_template_is_ready_to_play(self):
        doc = Document.open(self.level)
        errors, warnings, _ = package.check(doc)
        self.assertEqual((errors, warnings), ([], []))
        made = package.export(doc, self.dir / 'mio.chlvl')
        self.assertEqual([p.name for p, _ in made], ['mio.chlvl', 'mio.charte'])
        with self.assertRaises(LevelError):
            package.start('avion', self.level.parent)

    def test_art_finds_its_elements_by_name(self):
        doc = Document.open(self.level)
        doc.delete(('triggers', 0))
        art = package.art_beside(self.level, {**doc.level, 'triggers': [{'_nombre': 'engrane'}, *doc.level['triggers']]})
        shot = charte.ROLES.index('shots')
        self.assertEqual(sorted(b[1] for b in art.binds if b[0] == shot), [0, 1, 2, 3, 4])
        errors, *_ = package.check(doc)
        self.assertIn('"_nombre": "engrane"', errors[0])


class Sprites(Copy):
    def test_every_moment_of_the_template_is_dressed(self):
        s = Session(Document.open(self.level))
        for ph in range(3):
            s.set_phase(ph)
            for t in (0, 1.3, 4.6, 6.4, 12):
                s.set_time(t)
                names = {s.file.art.sprites[d.sprite]['name'] for d in s.drawn()}
                self.assertTrue({'cuerpo', 'nubes_cerca'} <= names, (ph, t))
        s.set_phase(0)
        s.set_time(5)
        self.assertIn('polilla_cuerpo', {s.file.art.sprites[d.sprite]['name'] for d in s.drawn()})
        s.sprites = False
        self.assertEqual(s.drawn(), [])

    def test_a_broken_file_keeps_the_last_good_one_and_says_why(self):
        s = Session(Document.open(self.level))
        art = self.level.with_name('arte.json')
        good, text = s.file.art, art.read_text(encoding='utf-8')
        art.write_text(text.replace('"rig": "polilla"', '"rig": "polila"'), encoding='utf-8')
        self.assertTrue(s.file.refresh(s.level))
        self.assertIs(s.file.art, good)
        self.assertIn('polila', s.file.error)
        art.write_text(text + '\n', encoding='utf-8')
        s.file.refresh(s.level)
        self.assertEqual(s.file.error, '')

    @unittest.skipUnless(Image, 'sin Pillow')
    def test_painting_puts_a_sprite_where_its_corners_are(self):
        s = Session(Document.open(self.level))
        art, painter = s.file.art, s.file.painter
        moon = art.rig_ids['capa:luna']
        for turn in (0, 30):
            d = puppets.draw(art, moon, puppets.locals_of(art, moon, 0, 0), puppets.trs(20, 10, turn))
            img = painter.paint(Image.new('RGB', (400, 300)), d, 0, 0, 1)
            left, top, right, low = img.convert('L').point(lambda v: 255 * (v > 40)).getbbox()
            xs, ys = zip(*puppets.corners(art, d[0]))
            self.assertLessEqual(200 + min(xs) - 2, left)
            self.assertGreaterEqual(200 + max(xs) + 2, right)
            self.assertTrue(abs((left + right) / 2 - 220) < 25 and abs((top + low) / 2 - 140) < 25)


class Puppets(Copy):
    def setUp(self):
        super().setUp()
        self.doc = PuppetDoc(self.level.with_name('arte.json'))
        self.names = [n for n, _ in self.doc.parts('lechuza')]

    def world(self, part, clip=None, t=0):
        rig = self.doc.art.rig_ids['lechuza']
        return puppets.place(self.doc.art, rig, self.doc.pose('lechuza', clip, t))[self.names.index(part)][0]

    def near(self, a, b, slack=0.05):
        for x, y in zip(a, b):
            self.assertAlmostEqual(x, y, delta=slack)

    def test_what_hangs_follows(self):
        before = self.world('mano_izq')
        self.doc.put('lechuza', 'cuerpo', {'x': 50})
        self.near(self.world('mano_izq'), (*before[:4], before[4] + 50, before[5]))
        self.doc.undo()
        self.near(self.world('mano_izq'), before)
        self.assertFalse(self.doc.dirty)

    def test_keys_say_the_pose_that_was_asked(self):
        for part, values in (('cabeza', {'rot': 25}), ('brazo_der', {'sx': -1.2}), ('parpado_izq', {'sy': 0.5})):
            for clip, t in (('volar', 0.3), ('lanzar', 0.5), ('volar', 0)):
                self.doc.put('lechuza', part, values, clip, t)
                pose = self.doc.pose('lechuza', clip, t)[self.names.index(part)]
                for prop, v in values.items():
                    self.assertAlmostEqual(pose[charte.PROPS.index(prop)], v, delta=0.01, msg=(part, clip, t))
        turn = [self.doc.pose('lechuza', 'volar', t)[self.names.index('cabeza')][2] for t in (0, 1.5999)]
        self.assertAlmostEqual(*turn, delta=0.1, msg='un bucle cierra donde empezo')
        self.doc.drop_keys('lechuza', 'volar', 'cabeza', 0.3)
        self.assertNotIn(0.3, self.doc.times('lechuza', 'volar', 'cabeza'))

    def test_hanging_and_removing_leave_things_in_place(self):
        for part, parent in (('llave', 'cabeza'), ('mano_der', None), ('ojo_izq', 'brazo_der')):
            before = self.world(part)
            self.doc.hang('lechuza', part, parent)
            self.names = [n for n, _ in self.doc.parts('lechuza')]
            self.near(self.world(part), before)
        before = self.world('ojo_der')
        self.doc.delete_part('lechuza', 'cabeza')
        self.names = [n for n, _ in self.doc.parts('lechuza')]
        self.near(self.world('ojo_der'), before)
        with self.assertRaises(LevelError):
            self.doc.hang('lechuza', 'cuerpo', 'brazo_izq')

    def test_moving_a_pivot_does_not_move_the_drawing(self):
        def corners():
            rig = self.doc.art.rig_ids['lechuza']
            d = next(d for d in puppets.draw(self.doc.art, rig, self.doc.pose('lechuza', None, 0))
                     if d.part == self.names.index('ceja_izq'))
            return [c for p in puppets.corners(self.doc.art, d) for c in p]
        before = corners()
        self.doc.pivot('lechuza', 'ceja_izq', self.doc.pose('lechuza', None, 0), 30, 12)
        self.near(corners(), before)

    def test_new_rigs_clips_and_parts_are_saved(self):
        self.doc.add_rig('nuevo', 'luna')
        part = self.doc.add_part('nuevo', 'eje', 'luna')
        self.doc.add_clip('nuevo', 'saluda', 2)
        self.doc.put('nuevo', part, {'rot': 40, 'x': 9}, 'saluda', 1)
        self.doc.save()
        text = self.doc.path.read_text(encoding='utf-8')
        self.assertEqual(json.loads(text), self.doc.data)
        self.assertIn('_ayuda', text, 'los comentarios se conservan')
        self.assertLess(max(map(len, text.splitlines())), 420)
        self.assertEqual(json.loads(charte.to_text(self.doc.data)), self.doc.data)
        self.assertEqual(package.check(Document.open(self.level))[0], [])
        with self.assertRaises(LevelError):
            self.doc.add_clip('nuevo', 'saluda')
        with self.assertRaises(LevelError):
            self.doc.put('polilla_que_no_existe' if 'polilla' not in self.doc.data['rigs'] else 'engrane', 'dibujo', {'x': 3})

    def test_dragging_is_undone_in_one_step(self):
        for k in range(5):
            self.doc.put('lechuza', 'cabeza', {'x': k}, merge='arrastre')
        self.doc.settle()
        self.doc.put('lechuza', 'cabeza', {'x': 77}, merge='arrastre')
        self.doc.undo()
        self.assertEqual(self.doc.pose('lechuza', None, 0)[self.names.index('cabeza')][0], 4)
        self.doc.undo()
        self.assertFalse(self.doc.dirty)
