"""Pruebas de charte.py. arte.charte de fixtures/ es el mismo archivo que abren las pruebas de Rust."""
import copy
import io
import json
import math
import shutil
import struct
import sys
import tempfile
import unittest
from contextlib import redirect_stderr, redirect_stdout
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import charte  # noqa: E402
import chlvl  # noqa: E402
import pngs  # noqa: E402

FIXTURE = ROOT / 'core/src/levels/custom/tests/fixtures/arte'
TEMPLATE = ROOT / 'tools/plantillas/avion'


class Pack(unittest.TestCase):
    @staticmethod
    def content(data):
        """Los registros y los pixeles de un .charte. Los bytes de un .png dependen de la version de zlib."""
        sizes, out = (12, 24, 8, 40, 12, 8, 16, 32, 32), []
        for i, size in enumerate(sizes):
            at, n = struct.unpack_from('<II', data, 16 + 8 * i)
            out.append(data[at:at + n * size])
        with tempfile.TemporaryDirectory() as d:
            for k in range(len(out[0]) // 12):
                at, n, w, h = struct.unpack_from('<IIHH', out[0], 12 * k)
                Path(d, 'p.png').write_bytes(data[at:at + n])
                out.append((w, h, b''.join(pngs.load(Path(d, 'p.png')).rows)))
        return out[1:]

    def test_the_fixture_is_what_packing_gives(self):
        self.assertEqual(self.content(charte.load(FIXTURE).pack()), self.content((FIXTURE / 'arte.charte').read_bytes()),
                         'si el cambio es a proposito: python tools/charte.py pack ' + str(FIXTURE.relative_to(ROOT)))

    def test_the_template_is_the_level_of_the_core_tests(self):
        self.assertEqual((TEMPLATE / 'nivel.json').read_bytes(), (FIXTURE.parent / 'flight.json').read_bytes())
        art, level = charte.load(TEMPLATE), chlvl.load(TEMPLATE / 'nivel.json')[0]
        self.assertEqual(list(charte.lint(art, level)), [])
        self.assertEqual(list(chlvl.lint(level)), [])

    def test_command_line(self):
        with tempfile.TemporaryDirectory() as d:
            shutil.copytree(TEMPLATE, Path(d, 'a'))
            for cmd, made in (('check', None), ('pack', 'arte.charte'), ('header', 'a_rigs.h')):
                out, err = io.StringIO(), io.StringIO()
                with redirect_stdout(out), redirect_stderr(err):
                    self.assertEqual(charte.main([cmd, str(Path(d, 'a'))]), 0)
                self.assertEqual(err.getvalue(), '')
                self.assertTrue(made is None or Path(d, 'a', made).exists(), cmd)
            Path(d, 'a', 'arte.json').write_text('{', encoding='utf-8')
            with redirect_stdout(out), redirect_stderr(err):
                self.assertEqual(charte.main(['pack', str(Path(d, 'a'))]), 1)
            self.assertIn('linea 1', err.getvalue())


class Errors(unittest.TestCase):
    def setUp(self):
        self.data = json.loads((TEMPLATE / 'arte.json').read_text(encoding='utf-8'))

    def art(self, change):
        data = copy.deepcopy(self.data)
        change(data)
        return charte.Art(data, TEMPLATE, chlvl.load(TEMPLATE / 'nivel.json')[0])

    def test_each_mistake_says_where_and_what_there_is(self):
        owl = lambda d: d['rigs']['lechuza']  # noqa: E731
        tracks = lambda d: owl(d)['clips']['volar']['tracks']  # noqa: E731
        for change, *said in (
                (lambda d: owl(d)['parts'][1].update(sprite='cuerpito'), 'rigs.lechuza.parts[1]', 'cuerpito'),
                (lambda d: owl(d)['parts'][1].update(sprite='pico'), 'pico_arriba'),
                (lambda d: owl(d)['parts'][1].update(parent='cola'), 'cuelga de "cola"'),
                (lambda d: owl(d)['parts'][0].update(parent='cabeza'), 'colgando de si misma'),
                (lambda d: owl(d)['parts'][1].update(name='raiz'), '"name" propio'),
                (lambda d: tracks(d).update({'cola.x': [[0, 0]]}), 'ninguna pieza "cola"', 'cabeza'),
                (lambda d: tracks(d).update({'cuerpo.giro': [[0, 0]]}), 'no se puede mover "giro"'),
                (lambda d: tracks(d).update({'cuerpo.x': [[1, 0], [0, 0]]}), 'orden de tiempo'),
                (lambda d: tracks(d).update({'cuerpo.x': [[0, 0, 'rebote']]}), 'rebote', 'smooth'),
                (lambda d: tracks(d).update({'cuerpo.scale': [[0, 1]], 'cuerpo.sx': [[0, 1]]}), 'ya tiene una pista'),
                (lambda d: d['boss'].update(clip='bailar'), 'boss[0].clip', 'volar'),
                (lambda d: d['attacks'][0].update(beam=0), 'attacks[0]', 'solo uno'),
                (lambda d: d['minions'].update(murcielago={'rig': 'polilla'}), 'murcielago', 'polilla'),
                (lambda d: d['sprites'].update(cuerpo={'pivot': 'arriba'}), 'sprites.cuerpo.pivot', 'top'),
                (lambda d: d.update(capas=[]), 'capas', 'layers')):
            with self.assertRaises(chlvl.LevelError) as e:
                self.art(change)
            for text in said:
                self.assertIn(text, str(e.exception))

    def test_lint_says_what_is_left_without_a_drawing(self):
        level = chlvl.load(TEMPLATE / 'nivel.json')[0]
        art = self.art(lambda d: (d['shots'].pop('campana'), d['minions'].update({'7': {'rig': 'polilla'}})))
        said = '\n'.join(charte.lint(art, level))
        for text in ('triggers[3]: sin dibujo', 'minions[7]'):
            self.assertIn(text, said)


class Curves(unittest.TestCase):
    def keys(self, track, prop='x', loop=False):
        data = {'rigs': {'r': {'parts': [{'name': 'a', 'x': 10, 'sx': 2}], 'clips': {
            'c': {'loop': loop, 'tracks': {f'a.{prop}': track}}}}}}
        return charte.Art(data, TEMPLATE).keys

    def test_values_are_relative_to_the_rest_pose(self):
        self.assertEqual([k[1] for k in self.keys([[0, 0], [1, 5]])], [10, 15])
        self.assertEqual([k[1] for k in self.keys([[0, 1], [1, 1.5]], 'sx')], [2, 3])

    def test_tangents(self):
        out = lambda mode: (self.keys([[0, 0, mode], [2, 6]])[0][3], self.keys([[0, 0, mode], [2, 6]])[1][2])  # noqa: E731
        self.assertEqual([out(m) for m in ('linear', 'smooth', 'in', 'out')], [(3, 3), (0, 0), (0, 6), (6, 0)])
        self.assertTrue(math.isinf(out('step')[0]))
        auto = self.keys([[0, 0, 'auto'], [1, 4, 'auto'], [2, 0]], loop=True)
        self.assertEqual((auto[0][3], auto[1][2], auto[1][3], auto[2][2]), (0, 0, 0, 0))
        unity = self.keys([{'t': 0, 'v': 1, 'out': 7}, {'t': 1, 'v': 2, 'in': -3}])
        self.assertEqual((unity[0][3], unity[1][2]), (7, -3))


class Images(unittest.TestCase):
    def test_png_round_trip_and_trim(self):
        img = pngs.Image(9, 7)
        dot = pngs.Image(2, 1, [bytearray([255, 0, 0, 255, 0, 255, 0, 128])])
        img.paste(dot, 3, 4)
        with tempfile.TemporaryDirectory() as d:
            path = Path(d, 'a.png')
            path.write_bytes(img.png())
            back = pngs.load(path)
            self.assertEqual((back.w, back.h, b''.join(back.rows), pngs.size(path)), (9, 7, b''.join(img.rows), (9, 7)))
        self.assertEqual(img.bounds(), (3, 4, 2, 1))

    def test_every_png_kind_the_programs_save(self):
        try:
            from PIL import Image
        except ImportError:
            self.skipTest('sin Pillow')
        base = Image.open(TEMPLATE / 'sprites/ojo.png').convert('RGBA')
        with tempfile.TemporaryDirectory() as d:
            for mode in ('RGBA', 'RGB', 'L', 'LA', 'P', '1'):
                path = Path(d, 'x.png')
                base.convert(mode).save(path)
                self.assertEqual(b''.join(pngs.load(path).rows), Image.open(path).convert('RGBA').tobytes(), mode)


if __name__ == '__main__':
    unittest.main()
