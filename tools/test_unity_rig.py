"""Pruebas de unity_anim.py y unity_rig.py con un proyecto de Unity de juguete, escrito aqui mismo."""
import io
import math
import struct
import sys
import tempfile
import unittest
from contextlib import redirect_stderr, redirect_stdout
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools import charte, pngs, unity_anim, unity_rig  # noqa: E402
from tools.level_editor import puppets  # noqa: E402

HEAD = '%YAML 1.1\n%TAG !u! tag:unity3d.com,2011:\n'


def vec(**v):
    return '{' + ', '.join(f'{k}: {x}' for k, x in v.items()) + '}'


def node(i, name, father, children, x, y, q=None, sprite=None, order=0, enabled=1):
    q = q or dict(x=0, y=0, z=0, w=1)
    kids = '[]\n' if not children else '\n' + ''.join(f'  - {{fileID: {c}2}}\n' for c in children)
    out = (f'--- !u!1 &{i}1\nGameObject:\n  m_Name: {name}\n  m_IsActive: 1\n'
           f'--- !u!4 &{i}2\nTransform:\n  m_GameObject: {{fileID: {i}1}}\n  m_LocalRotation: {vec(**q)}\n'
           f'  m_LocalPosition: {vec(x=x, y=y, z=0)}\n  m_LocalScale: {vec(x=1, y=1, z=1)}\n  m_Children:{kids}'
           f'  m_Father: {{fileID: {f"{father}2" if father else 0}}}\n')
    if sprite:
        out += (f'--- !u!212 &{i}3\nSpriteRenderer:\n  m_GameObject: {{fileID: {i}1}}\n  m_Enabled: {enabled}\n'
                f'  m_SortingOrder: {order}\n  m_Sprite: {{fileID: 21300000, guid: {sprite}, type: 2}}\n'
                f'  m_Color: {vec(r=1, g=1, b=1, a=1)}\n  m_FlipX: 0\n  m_FlipY: 0\n')
    return out


def curve(path, keys, names, attribute=''):
    rows = ''.join(f'      - serializedVersion: 2\n        time: {t}\n' + ''.join(
        f'        {field}: {vec(**dict(zip(names, v))) if names else v}\n' for field, v in
        (('value', v), ('inSlope', a), ('outSlope', b))) for t, v, a, b in keys)
    extra = f'    attribute: {attribute}\n' if attribute else ''
    return f'  - curve:\n      serializedVersion: 2\n      m_Curve:\n{rows}{extra}    path: {path}\n'


def turn(deg):
    a = math.radians(deg) / 2
    return 0, 0, math.sin(a), math.cos(a)


SPIN = [(t, turn(d), *([tuple(math.radians(s) / 2 * k for k in (0, 0, math.cos(math.radians(d) / 2),
                                                               -math.sin(math.radians(d) / 2)))] * 2))
        for t, d, s in ((0, 0, 90), (1, 90, 90))]
CLIP = (HEAD + '--- !u!74 &7400000\nAnimationClip:\n  m_Name: jefe_saluda\n  m_RotationCurves:\n'
        + curve('Brazo', SPIN, 'xyzw') + '  m_EulerCurves: []\n  m_PositionCurves:\n'
        + curve('Brazo', [(0, (10, 0, 0), (0, 0, 0), (40, 'Infinity', 0)), (1, (30, 8, 0), (-10, 0, 0), (0, 0, 0))], 'xyz')
        + '  m_ScaleCurves: []\n  m_FloatCurves:\n'
        + curve('', [(0, 1, 0, 'Infinity'), (0.5, 0, 0, 0)], None, 'm_Enabled')
        + '  m_PPtrCurves: []\n  m_SampleRate: 24\n  m_AnimationClipSettings:\n    m_StartTime: 0\n    m_StopTime: 1\n'
          '    m_LoopTime: 1\n')


def sprite_asset(x0, y0, w, h):
    points = [(x0, y0), (x0 + w, y0), (x0, y0 + h), (x0 + w, y0 + h)]
    data = b''.join(struct.pack('<5f', *p, 0, 0, 0) for p in points)
    return (HEAD + 'Sprite:\n  m_RD:\n    serializedVersion: 2\n    texture: {fileID: 0}\n    m_VertexData:\n'
            f'      m_VertexCount: 4\n      m_DataSize: {len(data)}\n      _typelessdata: {data.hex()}\n')


class Import(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.assets, self.out = Path(tmp.name, 'Assets'), Path(tmp.name, 'nivel')
        files = {
            'GameObject/Jefe.prefab': HEAD + node(1, 'Jefe', 0, (2, 4), 500, 70, sprite='aa1', order=1)
            + node(2, 'Brazo', 1, (3,), 10, 0, sprite='aa2') + node(3, 'Mano', 2, (), 0, -5.5, dict(x=0, y=1, z=0, w=0), 'aa2', 5)
            + node(4, 'Choque', 1, (), 0, 0),
            'AnimationClip/jefe_saluda.anim': CLIP, 'AnimationClip/jefe_quieto.anim': CLIP.replace('jefe_saluda', 'jefe_quieto'),
            'Sprite/cuerpo.asset': sprite_asset(-10.25, -4, 20, 30), 'Sprite/brazo.asset': sprite_asset(-2, -12, 4, 12)}
        for (name, text), guid in zip(files.items(), ('cc1', 'bb1', 'bb2', 'aa1', 'aa2')):
            path = self.assets / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(text, encoding='utf8')
            Path(f'{path}.meta').write_text(f'fileFormatVersion: 2\nguid: {guid}\n', encoding='utf8')
        scene = unity_rig.Scene(self.assets / 'GameObject/Jefe.prefab')
        self.make = lambda: unity_rig.Importer(self.assets, scene, scene.find(''), self.out, 'jefe')

    def test_the_puppet_moves_like_in_unity(self):
        imp = self.make()
        rig = imp.rig(sorted((self.assets / 'AnimationClip').glob('*.anim')))
        self.assertEqual([p['name'] for p in rig['parts']], ['raiz', 'Brazo', 'Mano'], 'lo que no dibuja no viene')
        self.assertEqual(list(rig['clips']), ['quieto', 'saluda'])
        unity_rig.merge(self.out, 'jefe', rig, imp.sprites)
        art = charte.load(self.out)
        clip = unity_anim.Clip(self.assets / 'AnimationClip/jefe_saluda.anim')
        place = clip.find('position', 'Brazo')
        for t in (0, 0.2, 0.5, 0.77, 0.99):
            root, arm, hand = puppets.locals_of(art, 0, art.clip_ids[0]['saluda'], t)
            self.assertAlmostEqual(arm[puppets.X], unity_anim.value(place, t)[0], delta=0.01)
            self.assertAlmostEqual(arm[puppets.Y], 0, msg='una tangente infinita es un escalon')
            self.assertAlmostEqual(arm[puppets.ROT], 90 * t, delta=1.5)
            self.assertEqual(root[puppets.SPRITE] == charte.NO_SPRITE, t >= 0.5, 'apagado no se dibuja')
            self.assertEqual(hand[puppets.SX], -1, 'girado 180 en y es un espejo')
        body, z = art.sprites[art.sprite_ids['cuerpo']], [p[2][7] for p in art.parts]
        self.assertAlmostEqual(body['pivot'][0] * body['scale'], 10.25, places=2)
        self.assertAlmostEqual(body['pivot'][1] * body['scale'], 26, places=2)
        self.assertTrue(z[1] < z[0] < z[2])

    def test_your_own_drawings_stay(self):
        (self.out / 'sprites').mkdir(parents=True)
        mine = pngs.Image(40, 60).png()
        (self.out / 'sprites/cuerpo.png').write_bytes(mine)
        imp = self.make()
        imp.rig([])
        self.assertEqual((self.out / 'sprites/cuerpo.png').read_bytes(), mine)
        self.assertEqual((imp.sprites['cuerpo']['scale'], imp.boxes), (0.5, ['brazo']))

    def test_command_line_says_what_is_missing(self):
        out, err = io.StringIO(), io.StringIO()
        with redirect_stdout(out), redirect_stderr(err):
            code = unity_rig.main([str(self.assets / 'GameObject/Jefe.prefab'), str(self.out), '--root', 'Cola'])
        self.assertEqual(code, 1)
        self.assertIn('«Cola»', err.getvalue())


class Curves(unittest.TestCase):
    def test_values_between_keys(self):
        k = unity_anim.Key
        c = unity_anim.Curve('position', '', '', [k(0, (0.0,), (0.0,), (0.0,)), k(2, (10.0,), (0.0,), (math.inf,)),
                                                  k(3, (4.0,), (0.0,), (0.0,))])
        self.assertEqual([unity_anim.value(c, t)[0] for t in (-1, 0, 1, 2, 2.9, 3, 9)], [0, 0, 5, 10, 10, 4, 4])


if __name__ == '__main__':
    unittest.main()
