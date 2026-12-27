"""Pruebas de chlvl.py. Los .chlvl de fixtures/ son los mismos que compara tests/codec.rs contra `encode_level`."""
import copy
import io
import json
import re
import struct
import sys
import tempfile
import unittest
import zlib
from contextlib import redirect_stderr, redirect_stdout
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import chlvl  # noqa: E402

FIXTURES = ROOT / 'core/src/levels/custom/tests/fixtures'
NAMES = ('full', 'train', 'template', 'flight')
MINIMAL = {'arena': {'min_x': -1, 'max_x': 1, 'ground_y': 0, 'ceiling_y': 9},
           'boss': {'x': 0, 'y': 0, 'half_w': 1, 'half_h': 1, 'max_hp': 10}}


def fixture(name):
    level = json.loads((FIXTURES / f'{name}.json').read_text(encoding='utf-8'))
    return level, (FIXTURES / f'{name}.chlvl').read_bytes()


def seal(body, version=2, flags=0):
    return struct.pack('<4sHHII', b'CHLV', version, flags, len(body), zlib.crc32(body)) + body


def run(*args):
    out, err = io.StringIO(), io.StringIO()
    with redirect_stdout(out), redirect_stderr(err):
        code = chlvl.main([str(a) for a in args])
    return code, out.getvalue(), err.getvalue()


class SameBytesAsRust(unittest.TestCase):
    def test_json_packs_to_the_bytes_codec_rs_expects(self):
        for name in NAMES:
            level, data = fixture(name)
            self.assertEqual(chlvl.pack(level), data, name)

    def test_unpack_and_pack_give_the_same_file(self):
        for name in NAMES:
            data = fixture(name)[1]
            text = chlvl.to_json(chlvl.unpack(data))
            self.assertEqual(chlvl.pack(json.loads(text)), data, name)

    def test_template_fixture_is_the_one_init_template_writes(self):
        self.assertEqual((FIXTURES / 'template.json').read_text(encoding='utf-8'), chlvl.to_json(chlvl.TEMPLATE))

    def test_limits_and_sounds_match_the_core(self):
        rust = (ROOT / 'core/src/levels/custom.rs').read_text(encoding='utf-8')
        names = dict(triggers='TRIGGERS', platforms='CUSTOM_PLATS', moves='MOVES', hitboxes='HITBOXES', keys='HIT_KEYS',
                     beams='BEAMS', minions='MINION_SPECS', switches='SWITCHES',
                     cues='CUES', groups='GROUPS', routes='ROUTES', waves='WAVES', rides='RIDES', guns='GUNS')
        for name, _, most in chlvl.TABLES:
            self.assertIn(f'pub const MAX_{names[name]}: usize = {most};', rust)
        custom = ROOT / 'core/src/levels/custom'
        self.assertIn('MAX_GROUP_MEMBERS: usize = 6;', (custom / 'groups.rs').read_text(encoding='utf-8'))
        self.assertIn(f'VERSION: u16 = {chlvl.VERSION};', (custom / 'codec.rs').read_text(encoding='utf-8'))
        sfx = (ROOT / 'core/src/types/sfx.rs').read_text(encoding='utf-8')
        bits = {int(b): n for n, b in re.findall(r'^pub const SFX_(\w+): u32 = 1 << (\d+);', sfx, re.M)}
        self.assertEqual([bits[i] for i in range(32)], chlvl.SFX)


class Json(unittest.TestCase):
    def rejects(self, change, where):
        level = copy.deepcopy(fixture('full')[0])
        change(level)
        with self.assertRaises(chlvl.LevelError) as e:
            chlvl.pack(level)
        self.assertIn(where, str(e.exception))

    def test_defaults_and_comments(self):
        level = chlvl.unpack(chlvl.pack({**MINIMAL, '_nota': 'x', 'cues': [{'_nota': 'y'}]}))
        self.assertEqual((level['cues'], level['boss']['max_hp']), ([{}], 10.0))
        self.assertNotIn('n_phases', level['boss'])
        self.assertEqual(set(level), {'arena', 'boss', 'cues'}, 'lo que vale lo de siempre se omite')

    def test_floats_come_back_short(self):
        for v in (0.1, 0.66, 1 / 3, -615.0, 3.4028234e38, 3.4028234663852886e38, 1e-45, 16777216.0):
            data = chlvl.pack({**MINIMAL, 'arena': {**MINIMAL['arena'], 'max_x': v}})
            back = chlvl.unpack(data)['arena']['max_x']
            self.assertEqual(struct.pack('<f', back), struct.pack('<f', v))
        self.assertEqual(repr(back), '16777216.0')
        self.assertIn('"thresholds": [0.8, 0.55, 0.3]', chlvl.to_json(chlvl.unpack(fixture('full')[1])))
        zero = chlvl.pack({**MINIMAL, 'moves': [{'x': -0.0}]})
        self.assertEqual(chlvl.pack(chlvl.unpack(zero)), zero, 'el signo del cero tambien se guarda')

    def test_errors_say_where(self):
        self.rejects(lambda v: v['triggers'][1].update(sped=3), 'triggers[1]: campo desconocido "sped"')
        self.rejects(lambda v: v['triggers'][1].update(keys=[]), 'triggers[1]: campo desconocido "keys"')
        self.rejects(lambda v: v.update(platfroms=[]), 'platfroms')
        self.rejects(lambda v: v['boss'].pop('max_hp'), 'falta "max_hp"')
        self.rejects(lambda v: v.pop('arena'), 'falta "arena"')
        self.rejects(lambda v: v['switches'][0].pop('action'), 'falta "action"')
        self.rejects(lambda v: v['triggers'][0].update(kind='laser'), 'triggers[0].kind')
        self.rejects(lambda v: v['minions'][1]['motion'].update(speed='x'), 'minions[1].motion.speed')
        self.rejects(lambda v: v['beams'][0].update(phases=[8]), 'beams[0].phases')
        self.rejects(lambda v: v['cues'][0].update(sfx=['BOOM']), 'cues[0].sfx')
        self.rejects(lambda v: v['hitboxes'][1]['keys'][2].update(t=None), 'keys[2].t')
        self.rejects(lambda v: v['boss'].update(thresholds=[1, 2]), 'boss.thresholds')
        self.rejects(lambda v: v.update(keys=[]), 'keys')
        self.rejects(lambda v: v['groups'][0].update(mode='azar'), 'groups[0].mode')
        self.rejects(lambda v: v['groups'][0].update(members=[1] * 7), 'groups[0].members')
        self.rejects(lambda v: v['groups'][1].update(members=[-1]), 'groups[1].members[0]')
        self.rejects(lambda v: v['difficulty'].update(hard={}), 'difficulty: campo desconocido "hard"')
        self.rejects(lambda v: v['difficulty']['simple'].update(hp_scale='x'), 'difficulty.simple.hp_scale')

    def test_wrong_types_and_ranges(self):
        for bad in (float('nan'), float('inf'), -float('inf'), 1e39, 10 ** 400, True, '3', None, [1]):
            self.rejects(lambda v: v['arena'].update(max_x=bad), 'arena.max_x')
        for bad in (-1, 256, 1.0, True, '1'):
            self.rejects(lambda v: v['triggers'][0].update(count=bad), 'triggers[0].count')
        for bad in (0, 1, 'si', None):
            self.rejects(lambda v: v['beams'][1].update(aim=bad), 'beams[1].aim')
        for bad in ([1.0], [True], ['0'], 3, 'todas', [[0]]):
            self.rejects(lambda v: v['moves'][0].update(phases=bad), 'moves[0].phases')
        for bad in (3, None, ['box'], {'type': []}, {}):
            self.rejects(lambda v: v['hitboxes'][0].update(shape=bad), 'hitboxes[0].shape')
        for section in ('triggers', 'hitboxes', 'cues'):
            self.rejects(lambda v: v.update({section: {}}), section)
            self.rejects(lambda v: v.update({section: [7]}), section)
        for bad in ([], None, 7):
            with self.assertRaises(chlvl.LevelError):
                chlvl.pack(bad)

    def test_tables_have_a_limit(self):
        for name, _, most in chlvl.TABLES:
            if name == 'keys':
                self.rejects(lambda v: v.update(hitboxes=[{'shape': 'box', 'keys': [{}] * 161}]), 'keys')
                continue
            item = {'hitboxes': {'shape': {'type': 'box'}},
                    'switches': {'action': {'type': 'open_hurtbox'}}}.get(name, {})
            chlvl.pack({**MINIMAL, name: [item] * most})
            self.rejects(lambda v: v.update({name: [item] * (most + 1)}), name)


class Binary(unittest.TestCase):
    def rejects(self, data, msg=''):
        with self.assertRaises(chlvl.LevelError) as e:
            chlvl.unpack(data)
        self.assertIn(msg, str(e.exception))

    def test_damage_is_rejected(self):
        data = fixture('full')[1]
        for bit in range(len(data) * 8):
            bad = bytearray(data)
            bad[bit // 8] ^= 1 << bit % 8
            self.rejects(bytes(bad))
        for n in range(len(data)):
            self.rejects(data[:n])
            if n >= 16:
                self.rejects(seal(data[16:n]), 'faltan bytes')

    def test_each_error(self):
        data = fixture('full')[1]
        body = data[16:]
        self.rejects(b'PNG!' + data[4:], 'no es un archivo')
        for version in (0, 1, 4):
            self.rejects(seal(body, version=version), f'version {version}')
        self.rejects(seal(body, flags=1), 'opciones')
        self.rejects(data + b'\0', 'mide')
        self.rejects(seal(body + b'\0'), 'sobran bytes')
        self.rejects(data[:16] + b'\x01' + body[1:], 'CRC')
        for bits in (0x7FC00000, 0x7F800000, 0xFF800000):
            self.rejects(seal(body[:4] + struct.pack('<I', bits) + body[8:]), 'arena.max_x')
        self.rejects(seal(body[:16] + b'\2' + body[17:]), 'hazard_floor')
        self.rejects(seal(body[:85] + b'\x21' + body[86:]), 'triggers: tiene 33')
        self.assertEqual(body[85], 4)


class CommandLine(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.dir = Path(tmp.name)

    def test_template_pack_validate_unpack(self):
        js, bin_ = self.dir / 'nivel.json', self.dir / 'nivel.chlvl'
        self.assertEqual(run('init-template', js)[0], 0)
        self.assertEqual(run('pack', js)[0], 0)
        self.assertEqual(bin_.read_bytes(), fixture('template')[1])
        for f in (js, bin_):
            code, out, err = run('validate', f)
            self.assertEqual((code, err), (0, ''))
            self.assertIn('correcto', out)
        before = js.read_text(encoding='utf-8')
        for cmd, f in (('unpack', bin_), ('init-template', js)):
            code, _, err = run(cmd, f)
            self.assertEqual((code, js.read_text(encoding='utf-8')), (1, before), 'no pisa un .json a mano')
            self.assertIn('--force', err)
        self.assertEqual(run('unpack', bin_, '--force')[0], 0)
        self.assertEqual(run('unpack', bin_, '-o', self.dir / 'otro.json')[0], 0)
        self.assertEqual(run('pack', self.dir / 'otro.json')[0], 0)
        self.assertEqual((self.dir / 'otro.chlvl').read_bytes(), bin_.read_bytes())

    def test_bad_files_fail_with_a_message_and_write_nothing(self):
        cases = {'a.json': b'{"arena": ', 'b.json': b'[]', 'c.json': b'\xff\xfe', 'd.chlvl': b'CHLV', 'e.json': None,
                 'f.json': json.dumps({**MINIMAL, 'seed': float('nan')}).encode()}
        for name, data in cases.items():
            f = self.dir / name
            if data is not None:
                f.write_bytes(data)
            for cmd in ('validate', 'pack' if f.suffix == '.json' else 'unpack'):
                code, out, err = run(cmd, f)
                self.assertEqual((code, out), (1, ''), name)
                self.assertTrue(err.startswith('error:'), err)
        self.assertEqual(sorted(p.name for p in self.dir.iterdir()), ['a.json', 'b.json', 'c.json', 'd.chlvl', 'f.json'])

    def test_old_levels_keep_their_version_and_new_parts_ask_for_the_new_one(self):
        version = lambda level: struct.unpack_from('<H', chlvl.pack(level), 4)[0]
        self.assertEqual(version(MINIMAL), 2)
        for extra in ({'flight': {'on': True}}, {'routes': [{}]}, {'triggers': [{}] * 17}):
            self.assertEqual(version({**MINIMAL, **extra}), 3, extra)

    def test_validate_warns_about_flight(self):
        level = {**MINIMAL, 'flight': {'on': True}, 'minions': [{'phases': []}], 'triggers': [{}],
                 'routes': [{'points': [[0, 0]]}, {'points': [[0, 0], [1, 1]]}],
                 'waves': [{'minion': 4, 'route': 9}, {'route': 0, 'count': 5, 'gap': 1, 'repeat_every': 2}],
                 'rides': [{'route': 7}], 'guns': [{'minion': 3, 'trigger': 0}, {'trigger': 8}]}
        warnings = '\n'.join(chlvl.lint(chlvl.unpack(chlvl.pack(level))))
        for text in ('waves[0].minion', 'waves[0].route', 'waves[1]: se repite', 'rides[0].route', 'guns[0].minion',
                     'no es "manual"', 'guns[1].trigger', 'routes[0]: necesita', 'routes[1]: nadie'):
            self.assertIn(text, warnings)
        self.assertEqual(list(chlvl.lint(chlvl.unpack(fixture('flight')[1]))), [])

    def test_validate_warns_about_references(self):
        heart = {'shape': {'type': 'circle', 'r': 5}, 'gated': True, 'keys': [{'t': 2}, {'t': 1}]}
        level = {**MINIMAL, 'hitboxes': [heart, {'shape': {'type': 'box'}}],
                 'switches': [{'action': {'type': 'move_platform', 'plat_idx': 3}},
                              {'action': {'type': 'open_hurtbox', 'box_idx': 1}}],
                 'triggers': [{}, {'manual': True}, {'manual': True}], 'groups': [{'members': [0, 2, 9]}]}
        warnings = list(chlvl.lint(chlvl.unpack(chlvl.pack(level))))
        self.assertEqual(len(warnings), 7, warnings)
        for text in ('la plataforma 3', 'la caja 1', 'en orden de t', 'ningun interruptor', 'disparador 0 no',
                     'disparador 9 no', 'triggers[1]'):
            self.assertTrue(any(text in w for w in warnings), text)
        for name in ('train', 'template'):
            self.assertEqual(list(chlvl.lint(chlvl.unpack(fixture(name)[1]))), [])


if __name__ == '__main__':
    unittest.main()
