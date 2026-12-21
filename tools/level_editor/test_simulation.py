"""Pruebas de la simulacion en el editor. Las corre tools/test_level_editor.py; ninguna abre una ventana.

`fixtures/trace.json` es lo que escribio `sim_chlvl train.chlvl --bot dispara --frames 200`. Las de `RealEngine` usan el
simulador de verdad y se saltan si no esta compilado (cargo build --example sim_chlvl --offline --release).
"""
import copy
import json
import os
import re
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from . import poses, scene, simulate
from .model import Document
from .schema import LevelError
from .session import Session
from .trace import VERSION, Trace

HERE = Path(__file__).resolve().parent
CORE = HERE.parents[1] / 'core'
LEVELS = CORE / 'src/levels/custom/tests/fixtures'
DATA = json.loads((HERE / 'fixtures/trace.json').read_text(encoding='utf-8'))


def train():
    return Document.open(LEVELS / 'train.json')


def recorded():
    """Una sesion viendo la traza guardada."""
    s = Session(train())
    s.watch(Trace(DATA, copy.deepcopy(s.level)))
    return s


class Traces(unittest.TestCase):
    def test_frames_become_poses(self):
        trace = Trace(DATA, train().level)
        self.assertEqual([trace.span(ph) for ph in range(3)], [(0, 130), (130, 200), (200, 200)])
        first, last = trace.pose(0), trace.pose(199)
        self.assertEqual((first.boss[:2], [p.i for p in first.plats]), ((470, 40), [0]))
        self.assertEqual([(h.i, h.circle, h.gated) for h in first.hits], [(0, False, False)])
        self.assertEqual([(h.i, h.circle, h.gated) for h in last.hits], [(1, True, True)], 'el corazon, cerrado')
        self.assertEqual([m.i for m in trace.pose(100).minions], [0])
        self.assertEqual([trace.at(*at) for at in ((0, 1.0), (1, 0), (1, 99), (3, 0))], [59, 130, 199, None])

    def test_a_trace_that_cannot_be_read_says_why(self):
        for change, why in (({'version': 99}, 'compila de nuevo'), ({'frames': []}, 'ningún cuadro'),
                            ({'report': None, 'frames': [{}]}, 'incompleta')):
            with self.assertRaisesRegex(LevelError, why):
                Trace({**DATA, **change}, {})

    def test_the_summary_warns_about_the_pool(self):
        def lines(**report):
            trace = Trace({**DATA, 'report': {**DATA['report'], **report}}, {})
            return {text: (level, frame) for level, text, frame in trace.summary()}
        calm = lines()
        self.assertNotIn('bad', [level for level, _ in calm.values()])
        self.assertTrue(any('Sin K.O.' in text for text in calm))
        full = lines(peak=48, peak_frame=70, lost=10, fired=90)
        self.assertEqual(full['El pool se llenó: 10 de 100 tiros no salieron'], ('bad', 70))
        self.assertEqual(full['Proyectiles: hasta 48 de 48 a la vez'], ('bad', 70))
        self.assertIn(('warn', 70), lines(peak=48, peak_frame=70).values(), 'lleno, pero sin perder nada')
        self.assertEqual(lines(peak=40)['Proyectiles: hasta 40 de 48 a la vez'][0], 'warn')
        end = lines(ko=150, hits=[3, 60, 90, 120])
        self.assertEqual(end['K.O. a los 2.5 s'], ('ok', 150))
        self.assertEqual(end['Con 3 de vida habría caído a los 1.5 s'], ('warn', 90))

    def test_versions_match(self):
        rust = (CORE / 'examples/sim_chlvl/trace.rs').read_text(encoding='utf-8')
        self.assertEqual(int(re.search(r'VERSION: u32 = (\d+);', rust)[1]), VERSION)


class Replay(unittest.TestCase):
    def test_time_and_phase_follow_the_fight(self):
        s, told = recorded(), []
        s.listen(told.append)
        self.assertEqual((s.ph, s.frame), (0, 0))
        s.set_time(1.0)
        self.assertEqual((s.frame, round(s.t, 2)), (59, 1.0))
        s.advance(1.5)
        self.assertEqual((s.ph, int(s.frame)), (1, 149), 'pasa sola a la fase siguiente')
        self.assertIn('phase', told[-1])
        s.set_phase(3)
        self.assertEqual((s.ph, int(s.frame), s.reached(3)), (1, 149, False), 'a esa fase no se llego')
        s.set_phase(0)
        self.assertEqual((s.ph, s.frame), (0, 0))
        s.advance(1000)
        self.assertEqual(s.frame, 0, 'al final vuelve a empezar')
        self.assertAlmostEqual(s.length(), 130 / 60, places=2)

    def test_every_frame_draws_what_was_recorded(self):
        s = recorded()
        for k, frame in enumerate(DATA['frames']):
            s.set_frame(k)
            styles = [x.style for x in s.shapes()]
            self.assertEqual(styles.count('proj') + styles.count('proj_pink'), len(frame.get('p', ())))
            self.assertEqual(styles.count('bullet'), len(frame.get('d', ())))
            self.assertEqual(sum(x in ('player_real', 'player_hit') for x in styles), 1)
            self.assertNotIn('player', styles, 'el de referencia no sale')

    def test_touching_a_projectile_picks_its_trigger(self):
        frame = {**DATA['frames'][150], 'p': [[0, 5, 300, 14, 2]], 'h': [], 'b': [470, 40, 60, 0, 0, 1]}
        s = Session(train())
        s.watch(Trace({**DATA, 'frames': [frame]}, copy.deepcopy(s.level)))
        shapes = s.shapes()
        self.assertEqual(scene.pick(shapes, 5, 300).ref, ('triggers', 0))
        self.assertIn('proj_pink', [x.style for x in shapes])
        self.assertIn('cambio de fase', [x.text for x in shapes])

    def test_editing_goes_back_to_the_level(self):
        s = recorded()
        s.set_time(1)
        s.select(('platforms', 0))
        self.assertTrue(s.trace, 'elegir no la quita')
        s.set('half_w', 99)
        self.assertIsNone(s.trace)
        self.assertEqual((s.ph, round(s.t, 2)), (0, 1.0), 'sigue en el mismo instante')
        s = recorded()
        plat = next(x for x in s.shapes() if x.ref == ('platforms', 0) and x.kind == 'box')
        s.begin_drag(plat)
        s.drag_to(plat, 40, 0)
        s.end_drag()
        self.assertEqual((s.trace, s.level['platforms'][0]['x0']), (None, -280))
        s.watch(None)
        self.assertFalse(s.playing)


FAKE = '''import json, pathlib, sys
a = sys.argv[1:]
mode, level, opts = a[0], pathlib.Path(a[1]).read_bytes(), dict(zip(a[2::2], a[3::2]))
assert level[:4] == b"CHLV"
text = "{" if mode == "basura" else pathlib.Path(sys.argv[0]).with_name("trace.json").read_text()
if mode == "bien":
    data = json.loads(text)
    data["report"]["bot"] = opts["--bot"] + opts["--difficulty"] + opts["--frames"]
    text = json.dumps(data)
if mode != "nada":
    pathlib.Path(opts["--out"]).write_text(text)
if mode == "falla":
    sys.exit("error: no es un nivel valido")
'''


class Runner(unittest.TestCase):
    def test_runs_the_program_on_the_level_being_edited(self):
        level = train().level
        with tempfile.TemporaryDirectory() as d:
            fake = Path(d, 'falso.py')
            fake.write_text(FAKE, encoding='utf-8')
            Path(d, 'trace.json').write_text(json.dumps(DATA), encoding='utf-8')

            def run(mode):
                return simulate.run(level, 'expert', 'quieto', 5, [sys.executable, str(fake), mode])
            self.assertEqual(run('bien').report['bot'], 'quietoexpert300')
            for mode, why in (('falla', 'no es un nivel valido'), ('basura', 'No se entiende'), ('nada', 'código 0')):
                with self.assertRaisesRegex(LevelError, why):
                    run(mode)
            with self.assertRaisesRegex(LevelError, 'No se pudo ejecutar'):
                simulate.run(level, command=[str(Path(d, 'no_existe'))])
        with self.assertRaises(LevelError):
            simulate.run({'arena': {}})

    def test_knows_when_it_has_to_be_compiled(self):
        with tempfile.TemporaryDirectory() as d, mock.patch.dict(os.environ):
            os.environ.pop('CARGO_TARGET_DIR', None)
            core = Path(d)
            source, exe = core / 'src/levels/a.rs', simulate.program(core)
            for p in (source, exe):
                p.parent.mkdir(parents=True)
            source.write_text('')
            self.assertEqual(simulate.state(core), 'falta')
            exe.write_text('')
            os.utime(source, (1000, 1000))
            self.assertEqual(simulate.state(core), 'listo')
            os.utime(source, (4e9, 4e9))
            self.assertEqual(simulate.state(core), 'viejo')
            with mock.patch('shutil.which', return_value=None):
                with self.assertRaisesRegex(LevelError, 'cargo build --example'):
                    simulate.build(core)


@unittest.skipUnless(simulate.state() == 'listo', 'sim_chlvl no esta compilado o quedo viejo')
class RealEngine(unittest.TestCase):
    def test_fixtures(self):
        r = simulate.run(train().level, secs=60).report
        self.assertEqual((r['phases'][0], len(r['phases']), r['n_phases'], r['lost']), (0, 2, 2, 0))
        self.assertTrue(r['ko'] and r['switches'] and r['parries'], r)
        trace = simulate.run(Document.open(LEVELS / 'full.json').level, 'expert', secs=30)
        r = trace.report
        self.assertEqual((len(trace), r['difficulty'], r['n_phases']), (1800, 'expert', 4))
        self.assertEqual(r['peak'], max(len(f.get('p', ())) for f in trace.frames))
        self.assertEqual(len(r['hits']), sum(f['j'][4] for f in trace.frames))
        self.assertLessEqual(r['peak'], r['max_projs'])
        for k in range(0, 1800, 50):
            self.assertTrue(scene.replay(trace, k))

    def test_the_editor_preview_agrees_with_the_real_fight(self):
        level = json.loads((HERE / 'fixtures/engine.json').read_text(encoding='utf-8'))['level']
        trace = simulate.run(level, bot='quieto', secs=15)
        for k in range(0, 900, 7):
            real, near = trace.pose(k), [poses.pose(level, 0, (k + 1 - back) / 60) for back in (0, 1)]
            for name, slack in (('plats', 0.1), ('hits', 5)):
                want = [r[1:3] for r in getattr(real, name)]
                seen = [[r[1:3] for r in getattr(p, name) if getattr(r, 'on', True)] for p in near]
                off = [max(abs(a - b) for g, w in zip(got, want) for a, b in zip(g, w))
                       for got in seen if len(got) == len(want)]
                self.assertLess(min(off, default=1e9), slack, (k, name))
            self.assertLess(min(abs(p.boss.x - real.boss.x) + abs(p.boss.y - real.boss.y) for p in near), 0.2, k)
