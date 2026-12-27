"""Pruebas del editor de niveles sin abrir ninguna ventana (la parte con tkinter solo se compila)."""
import ast
import contextlib
import copy
import io
import json
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools import chlvl  # noqa: E402
from tools.level_editor import lanes, poses, scene, schema  # noqa: E402
from tools.level_editor.model import Document, to_text  # noqa: E402
from tools.level_editor.schema import LevelError  # noqa: E402
from tools.level_editor.session import Session, ref_in  # noqa: E402
from tools.level_editor.test_air import AirLevels, Packages, Puppets, Sprites  # noqa: E402, F401
from tools.level_editor.test_reach import Guide, Reach  # noqa: E402, F401
from tools.level_editor.test_simulation import Launcher, RealEngine, Replay, Runner, Traces  # noqa: E402, F401

EDITOR = ROOT / 'tools/level_editor'
FIXTURES = ROOT / 'core/src/levels/custom/tests/fixtures'
NAMES = ('template', 'train', 'full', 'flight')
ARENA = {'min_x': -600, 'max_x': 600, 'ground_y': -250, 'ceiling_y': 350}
BOSS = {'x': 100, 'y': 0, 'half_w': 50, 'half_h': 80, 'max_hp': 100, 'n_phases': 2}


def level(**tables):
    return {'arena': dict(ARENA), 'boss': dict(BOSS), **copy.deepcopy(tables)}


def opened(name):
    return Document.open(FIXTURES / f'{name}.json')


class Poses(unittest.TestCase):
    def test_same_places_as_the_engine(self):
        """Contra lo que dio CustomView: curvas, repeticiones, claves, haces, los tres esbirros e interruptores."""
        data = json.loads((EDITOR / 'fixtures/engine.json').read_text(encoding='utf-8'))
        for ph, frames in data['phases'].items():
            ph = int(ph)  # el motor no paso por la fase anterior: sus movimientos no cuentan
            lv = {**data['level'], 'moves': [m for m in data['level']['moves'] if ph in m['phases']]}
            for frame, want in frames.items():
                near = [self.rows(lv, ph, (int(frame) - back) / 60) for back in (0, 1)]
                for what, rows in want.items():
                    rows = [rows] if what == 'boss' else sorted(rows)
                    off = min(self.distance(got[what], rows) for got in near)
                    # las cajas suman el movimiento del jefe y el del clip, que pueden ir un cuadro separados
                    self.assertLess(off, 5 if what in ('boxes', 'switches') else 0.05, (ph, frame, what, rows))

    @staticmethod
    def rows(lv, ph, t):
        p = poses.pose(lv, ph, t, (-500, lv['arena']['ground_y'] + 62))
        return {'boss': [p.boss[:2]], 'plats': [q[:3] for q in p.plats], 'boxes': [h[:5] for h in p.hits if h.on],
                'beams': [(b.i, b.x, b.y, b.angle, b.active) for b in p.beams if b.on],
                'minions': sorted(m[:3] for m in p.minions), 'switches': [s[:3] for s in p.switches]}

    @staticmethod
    def distance(got, want):
        if len(got) != len(want):
            return 1e9
        return max((abs(a - b) for g, w in zip(got, want) for a, b in zip(g, w)), default=0)

    def test_boss_follows_its_moves(self):
        lv = level(moves=[{'at_time': 1, 'x': 300, 'y': 40, 'secs': 2}, {'at_time': 2, 'x': 0, 'y': 0, 'secs': 1,
                          'ease': 'out_sine', 'phases': [0]}, {'at_time': 5, 'x': -50, 'y': 9, 'phases': [0]}])
        at = lambda t, ph=0: poses.boss_at(lv, ph, t)  # noqa: E731
        self.assertEqual(at(0.5), (100, 0, None, None))
        self.assertAlmostEqual(at(1.5).x, 150, delta=2)
        self.assertAlmostEqual(at(2.0).x, 200, delta=2)  # el segundo lo corta a medio camino y parte de ahi
        self.assertAlmostEqual(at(2.5).x, 200 * (1 - 0.7071), delta=3)
        self.assertEqual(at(4)[:2], (0, 0))
        self.assertEqual(at(5), (-50, 9, 2, None), 'sin duracion aparece de golpe')
        self.assertEqual(at(0, ph=1)[:2], (-50, 9), 'la fase 1 empieza donde lo dejo la 0')

    def test_step_and_eased_keys(self):
        box = {'shape': {'type': 'box'}, 'keys': [
            {'t': 1, 'ox': 10, 'hw_or_r': 5, 'hh': 5, 'enabled': True, 'interp': 'step'},
            {'t': 2, 'ox': 50, 'hw_or_r': 20, 'hh': 5, 'enabled': True, 'interp': 'in_out_sine'},
            {'t': 4, 'ox': 150, 'hw_or_r': 40, 'hh': 5, 'interp': 'linear'}]}
        ox = lambda t: round(poses.sample(box, t)['ox'], 3)  # noqa: E731
        self.assertEqual([ox(t) for t in (0, 1, 1.99, 2, 3, 4, 9)], [10, 10, 10, 50, 100, 150, 150])
        self.assertAlmostEqual(ox(2.5), 50 + 100 * 0.14645, places=2)
        self.assertEqual([poses.sample(box, t)['enabled'] for t in (3.9, 4)], [True, False])
        box.update(looping=True, length=5)
        self.assertEqual((ox(4.9), ox(5), ox(7)), (150, 10, 50))
        fixed = {'ox': 3, 'oy': 4, 'shape': {'type': 'circle', 'r': 9}, 'gated': True}
        self.assertEqual(poses.hit_at(0, fixed, 100, 0, 7), (0, 103, 4, 9, 9, True, 'hurt', True, True))

    def test_every_fixture_draws_in_every_phase(self):
        for name in NAMES:
            lv = opened(name).level
            for ph, t in ((ph, t) for ph in range(4) for t in (0, 0.5, 1.01, 5.5, 12, 60, 120)):
                self.assertTrue(scene.build(lv, ph, t), (name, ph, t))
                self.assertLessEqual(lanes.phase_length(lv, ph), 60)
        now = poses.pose(opened('train').level, 1, 3)
        self.assertEqual([(s.x, s.y) for s in now.switches], [(-430, 0), (-210, 0), (300, 0)])
        self.assertEqual([(h.i, h.gated) for h in now.hits], [(1, True)])
        beam = poses.pose(opened('full').level, 2, 6).beams[0]
        self.assertTrue(beam.on and not beam.active and beam[1:3] == (503, 504))


class Documents(unittest.TestCase):
    def test_undo_and_redo_go_back_exactly(self):
        doc = opened('train')
        states = [copy.deepcopy(doc.level)]
        for step in (lambda: doc.set(('boss',), 'x', 200), lambda: doc.add('beams', 1, 2.5),
                     lambda: doc.duplicate(('platforms', 0)), lambda: doc.delete(('minions', 0))):
            step()
            states.append(copy.deepcopy(doc.level))
        self.assertTrue(doc.dirty)
        for want in states[-2::-1]:
            self.assertTrue(doc.undo())
            self.assertEqual(doc.level, want)
        self.assertIsNone(doc.undo())
        self.assertFalse(doc.dirty)
        for want in states[1:]:
            self.assertTrue(doc.redo())
            self.assertEqual(doc.level, want)
        doc.undo()
        doc.set(('boss',), 'y', 7)
        self.assertFalse(doc.can_redo, 'un cambio nuevo olvida lo deshecho')

    def test_a_change_that_does_not_fit_leaves_everything_as_it_was(self):
        doc = opened('template')
        before = copy.deepcopy(doc.level)
        for ref, name, value in ((('boss',), 'x', float('nan')), (('boss',), 'x', 'a'),
                                 (('triggers', 0), 'count', 300), (('moves', 0), 'ease', 'rebote'),
                                 (('minions', 0), 'motion', {'type': 'chase', 'a': 1})):
            with self.assertRaises(LevelError):
                doc.set(ref, name, value)
        with self.assertRaises(LevelError), doc.change('a medias') as lv:
            lv['boss']['x'], lv['boss']['y'] = 5, 'a'
        doc.set(('platforms', 0), 'manual', False)  # lo de siempre: no hay nada que anotar
        self.assertEqual((doc.level, doc.can_undo), (before, False))

    def test_edit_save_and_export(self):
        with tempfile.TemporaryDirectory() as d:
            for name in NAMES:
                doc = opened(name)
                doc.set(('boss',), 'x', 123.5)
                doc.set((), 'seed', 99)
                out, js = Path(d, f'{name}.chlvl'), Path(d, f'{name}.json')
                self.assertEqual(doc.export(out), out.stat().st_size)
                self.assertTrue(doc.dirty, 'exportar no es guardar')
                doc.save(js)
                self.assertFalse(doc.dirty)
                for path in (out, js):
                    with contextlib.redirect_stdout(io.StringIO()), contextlib.redirect_stderr(io.StringIO()):
                        self.assertEqual(chlvl.main(['validate', str(path)]), 0)
                back = Document.open(out)
                self.assertEqual((back.path, back.level['boss']['x'], back.level['seed']), (None, 123.5, 99))
                self.assertEqual(chlvl.pack(back.level), chlvl.pack(Document.open(js).level))
            self.assertIn('_nota', js.read_text(encoding='utf-8'), 'los comentarios se conservan')
            js.write_text('{"arena": ', encoding='utf-8')
            for bad in (js, FIXTURES / 'no_existe.json'):
                with self.assertRaises((ValueError, OSError)):
                    Document.open(bad)
            self.assertEqual({p.suffix for p in Path(d).iterdir()}, {'.json', '.chlvl'}, 'sin temporales')

    def test_comments_with_brackets_survive(self):
        for note in ('usa [la caja 2]', 'fases [1,2]'):
            lv = level(_nota=note)
            self.assertEqual(json.loads(to_text(lv)), lv)
        self.assertEqual(to_text(chlvl.TEMPLATE), chlvl.to_json(chlvl.TEMPLATE))

    def test_deleting_fixes_the_numbers_of_the_others(self):
        plat, box = {'x0': 10, 'y0': 20}, {'shape': {'type': 'box'}}
        doc = Document(level(
            platforms=[plat, plat, plat], hitboxes=[box, box], triggers=[{'manual': True}] * 3,
            groups=[{'members': [0, 1, 2, 1]}],
            switches=[{'x': 1, 'action': {'type': 'move_platform', 'plat_idx': 2},
                       'anchor': {'type': 'plat', 'plat_idx': 1}},
                      {'action': {'type': 'open_hurtbox', 'box_idx': 1}, 'anchor': {'type': 'plat', 'plat_idx': 2}}]))
        doc.delete(('triggers', 1))
        doc.delete(('platforms', 1))
        doc.delete(('hitboxes', 1))
        a, b = doc.level['switches']
        self.assertEqual(doc.level['groups'][0]['members'], [0, 1])
        self.assertEqual((a['action']['plat_idx'], a['anchor'], a['x'], a['y']), (1, 'arena', 11, 20))
        self.assertEqual((b['action']['box_idx'], b['anchor']['plat_idx']), (255, 1))
        self.assertTrue(any('255' in w for w in doc.check()[1]), 'chlvl.py avisa del que se quedo sin caja')

    def test_everything_can_be_added_up_to_its_limit(self):
        for table, (_, most) in schema.TABLES.items():
            doc = Document(level(hitboxes=[{'shape': {'type': 'circle', 'r': 5}}] if table == 'keys' else []))
            for i in range(most):
                ref = doc.add(table, 1, i / 10, 0)
                self.assertTrue(doc.exists(ref))
                self.assertEqual(doc.check()[0], [])
            for again in (lambda: doc.add(table, 1, 0, 0), lambda: doc.duplicate(ref)):
                with self.assertRaisesRegex(LevelError, f'máximo es {most}'):
                    again()

    def test_keys_keep_the_pose_and_their_order(self):
        doc = Document(level(hitboxes=[{'ox': 5, 'oy': 6, 'shape': {'type': 'box', 'hw': 7, 'hh': 8}}]))
        first = doc.add('keys', t=1, box=0)
        self.assertEqual(poses.hit_at(0, doc.level['hitboxes'][0], 0, 0, 3)[1:5], (5, 6, 7, 8))
        doc.set(first, 'ox', 100)
        second = doc.duplicate(first)
        self.assertEqual(second, (*first[:3], 1))
        self.assertEqual(doc.set(second, 't', 0.2), first, 'paso a ser la primera')
        doc.delete(second)
        doc.delete(first)
        self.assertEqual(doc.level['hitboxes'][0], {'ox': 100, 'oy': 6, 'shape': {'type': 'box', 'hw': 7, 'hh': 8}})


class Sessions(unittest.TestCase):
    def drag(self, s, shape, *path):
        s.begin_drag(shape)
        for dx, dy in path:
            s.drag_to(shape, dx, dy)
        s.end_drag()

    def shape(self, s, ref, part='pos', kind=None):
        return next(x for x in s.shapes() if x.ref == ref and x.part == part and x.at and kind in (None, x.kind))

    def test_drag_is_one_step_and_lands_on_the_grid(self):
        s = Session(Document(level()))
        s.level['boss']['x'] = 110  # fuera de la cuadricula: cae en ella, no se queda corrido
        self.drag(s, self.shape(s, ('boss',)), (3, 3), (50, 50), (33, -17))
        self.assertEqual((s.level['boss']['x'], s.level['boss']['y']), (140, -20))
        s.snap = False
        self.drag(s, self.shape(s, ('boss',)), (0.5, 0.25))
        self.assertEqual(s.level['boss']['x'], 140.5)
        s.undo()
        s.undo()
        self.assertEqual((s.level['boss']['x'], s.doc.can_undo), (110, False))

    def test_each_thing_moves_what_is_seen(self):
        s = Session(Document(level(
            moves=[{'x': 300, 'y': 0, 'secs': 1}], platforms=[{'x0': -100, 'x1': 100, 'secs': 2}],
            hitboxes=[{'shape': {'type': 'circle'}, 'keys': [{'t': 0, 'enabled': True}, {'t': 1, 'ox': 40}]}],
            minions=[{'half_w': 9, 'half_h': 9, 'motion': {'type': 'patrol', 'dx': 50, 'secs': 1}}],
            beams=[{'length': 100, 'active_secs': 9}],
            switches=[{'radius': 5, 'action': {'type': 'move_platform'}, 'anchor': 'boss'}])))
        s.snap = False
        s.set_time(3)
        s.select(('beams', 0))
        self.drag(s, self.shape(s, ('beams', 0), 'tip'), (-100, 100))
        self.assertEqual((s.level['beams'][0]['angle'], s.level['beams'][0]['length']), (90, 100))
        self.drag(s, self.shape(s, ('boss',), kind='box'), (10, 20))
        self.assertEqual((s.level['moves'][0]['x'], s.level['moves'][0]['y'], s.level['boss']['x']), (310, 20, 100))
        self.assertEqual(s.sel, ('moves', 0), 'el jefe ya llego a su destino: eso es lo que se arrastra')
        self.drag(s, self.shape(s, ('platforms', 0), kind='box'), (5, 6))
        self.drag(s, self.shape(s, ('platforms', 0), 'p1'), (1, 1))
        self.assertEqual([s.level['platforms'][0][n] for n in ('x0', 'y0', 'x1', 'y1')], [-95, 6, 106, 7])
        s.set_time(0)
        self.drag(s, self.shape(s, ('hitboxes', 0)), (2, 3))
        self.assertEqual([k['ox'] for k in s.level['hitboxes'][0]['keys']], [2, 42], 'el clip entero')
        self.drag(s, self.shape(s, ('minions', 0), 'end'), (7, 8))
        self.drag(s, self.shape(s, ('switches', 0)), (-4, 4))
        self.assertEqual(s.level['minions'][0]['motion'], {'type': 'patrol', 'dx': 57, 'dy': 8, 'secs': 1})
        self.assertEqual((s.level['switches'][0]['x'], s.level['switches'][0]['y']), (-4, 4))

    def test_any_drag_leaves_a_valid_level_that_can_be_undone(self):
        for name in NAMES:
            for ph in range(4):
                s = Session(opened(name))
                s.set_phase(ph)
                s.set_time(2.5)
                before, refs = copy.deepcopy(s.level), {x.ref for x in s.shapes() if x.ref}
                for ref in sorted(refs - {scene.PLAYER}):
                    s.select(ref)
                    for shape in [x for x in s.shapes() if x.ref and x.ref[:2] == ref[:2] and x.at]:
                        self.drag(s, shape, (37, -21))
                        self.assertEqual(s.doc.check()[0], [], (name, shape))
                        s.undo()
                        self.assertEqual(s.level, before, (name, shape))

    def test_picking_prefers_handles_then_what_is_in_front(self):
        s = Session(Document(level(hitboxes=[{'shape': {'type': 'box', 'hw': 20, 'hh': 20}}],
                                   platforms=[{'x0': -300, 'half_w': 50, 'secs': 1}])))
        pick = lambda x, y, **kw: scene.pick(s.shapes(), x, y, **kw)  # noqa: E731
        self.assertEqual(pick(110, 5).ref, ('hitboxes', 0))
        self.assertEqual(pick(110, 5, sel=('boss',)).ref, ('boss',), 'lo elegido se puede arrastrar aunque lo tapen')
        self.assertEqual(pick(110, 5, sel=('hitboxes', 0), deeper=True).ref, ('boss',))
        self.assertEqual([pick(x, y).part for x, y in ((150, 80), (-300, -1), (-340, -1))], ['size', 'p0', 'pos'])
        self.assertIsNone(pick(-400, 300))

    def test_time_lanes(self):
        s = Session(opened('template'))
        s.select(('moves', 0))
        self.assertEqual(s.ph, 1, 'pasa a la fase del elemento')
        found = lanes.events(s.level, 1)
        self.assertEqual([(e.ref, e.at, e.secs) for e in found['moves']], [(('moves', 0), 0.5, 1.5)])
        self.assertEqual([e.dim for e in found['triggers']], [True, True], 'los manuales esperan a su grupo')
        self.assertEqual([r for r, _ in lanes.rows(found['triggers'], 0.2)], [0, 1], 'uno por renglon')
        s.doc.begin('mover')
        for at in (0.9, 1.98):
            s.drag_time(('moves', 0), at, 0.5)
        s.end_drag()
        self.assertEqual(s.level['moves'][0]['at_time'], 2)
        self.assertEqual(s.undo(), 'mover')
        self.assertEqual(s.level['moves'][0]['at_time'], 0.5)

    def test_session_survives_deletes_and_undo(self):
        s = Session(opened('template'))
        s.add('hitboxes')
        s.add('keys')
        self.assertEqual(s.sel, ('hitboxes', 0, 'keys', 0))
        s.undo()
        s.undo()
        self.assertEqual(s.sel, ('boss',))
        with self.assertRaises(LevelError):
            s.add('keys')
        s.advance(1.5)
        s.advance(100)
        self.assertEqual(s.t, 0)


class Schema(unittest.TestCase):
    def test_every_field_and_variant_has_words(self):
        def walk(kind):
            if isinstance(kind, chlvl.Struct):
                for name, inner, _ in kind.fields:
                    self.assertTrue(name in schema.LABELS or name in schema.HIDDEN or len(name) == 1, name)
                    walk(inner)
            elif isinstance(kind, chlvl.Enum):
                for name, (_, inner) in kind.variants.items():
                    self.assertIn(name, schema.WORDS)
                    walk(inner)
        for kind in [schema.LEVEL, schema.ROOT['arena'], schema.ROOT['boss']] + [k for k, _ in schema.TABLES.values()]:
            walk(kind)

    def test_text_values(self):
        self.assertEqual(schema.parse(chlvl.F, ' -3,5 '), -3.5)
        self.assertEqual(schema.parse(chlvl.FLOATS3, '0.5, 0, 1'), [0.5, 0, 1])
        self.assertEqual((schema.show([0.5, 0.0]), schema.show(3735928559)), ('0.5, 0', '3735928559'))
        for kind, text in ((chlvl.F, 'x'), (chlvl.F, 'inf'), (chlvl.U8, '1.5'), (chlvl.U8, '256'),
                           (chlvl.FLOATS3, '1, 2')):
            with self.assertRaises(LevelError):
                schema.parse(kind, text)

    def test_messages_point_to_their_element(self):
        self.assertEqual(ref_in('switches[2].action: no existe'), ('switches', 2))
        self.assertEqual(ref_in('hitboxes[1].keys: deben ir'), ('hitboxes', 1))
        self.assertEqual((ref_in('boss.x: falta'), ref_in('groups: algo')), (('boss',), None))

    def test_only_the_window_needs_tkinter(self):
        code = 'import sys, tools.level_editor.session, tools.level_editor.play; sys.exit("tkinter" in sys.modules)'
        self.assertEqual(subprocess.run([sys.executable, '-c', code], cwd=ROOT).returncode, 0)
        for path in EDITOR.glob('*.py'):
            ast.parse(path.read_text(encoding='utf-8'), str(path))


if __name__ == '__main__':
    unittest.main()
