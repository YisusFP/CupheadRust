"""Lee un AnimationClip de Unity (.anim en texto, como lo exporta AssetRipper): sus curvas y lo que valen en un instante.

Unity guarda por clave el valor y dos tangentes (inSlope, outSlope), y entre dos claves va una curva de Hermite; una
tangente infinita es un escalon. Lo usan pack_isle2.py (jefes del juego) y unity_rig.py (niveles custom).
"""
import math
import re
from bisect import bisect_right
from collections import namedtuple

Key = namedtuple('Key', 't v into out')  # v, into y out son tuplas del mismo largo
# path: la pieza dentro del titere ('' = su raiz). kind: position, scale, euler, rotation, float o sprite.
Curve = namedtuple('Curve', 'kind path attribute keys')
SECTIONS = {'m_RotationCurves': 'rotation', 'm_EulerCurves': 'euler', 'm_PositionCurves': 'position',
            'm_ScaleCurves': 'scale', 'm_FloatCurves': 'float', 'm_PPtrCurves': 'sprite'}


def _numbers(text):
    """`1.5` o `{x: 1, y: Infinity, z: 0}` -> tupla."""
    found = re.findall(r'[xyzw]: ([^,}]+)', text) or [text]
    return tuple(float(v) for v in found)


class Clip:
    def __init__(self, path):
        src = path.read_text(encoding='utf8')
        grab = lambda name, default: float((re.search(rf'{name}: ([-\d.eE]+)', src) or [0, default])[1])  # noqa: E731
        self.name = (re.search(r'^  m_Name: (.*)$', src, re.M) or [0, path.stem])[1].strip()
        self.fps, self.start, self.stop = grab('m_SampleRate', 60), grab('m_StartTime', 0), grab('m_StopTime', 0)
        self.loop, self.curves = 'm_LoopTime: 1' in src, []
        for m in re.finditer(r'^  (m_\w+):(.*)\n((?:(?:  -|   ).*\n)*)', src, re.M):
            if m[1] in SECTIONS:
                self.curves += [self._curve(SECTIONS[m[1]], b) for b in re.split(r'^  - curve:', m[3], flags=re.M)[1:]]

    @staticmethod
    def _curve(kind, block):
        path = (re.search(r'^    path:(.*)$', block, re.M) or [0, ''])[1].strip()
        attribute = (re.search(r'^    attribute:(.*)$', block, re.M) or [0, ''])[1].strip()
        if kind == 'sprite':
            keys = [Key(float(t), (g[1] if (g := re.search(r'guid: (\w+)', ref)) else None,), None, None)
                    for t, ref in re.findall(r'time: (\S+)\s+value: (\{.*\})', block)]
        else:
            keys = [Key(float(t), *map(_numbers, rest)) for t, *rest in
                    re.findall(r'time: (\S+)\s+value: (.+)\s+inSlope: (.+)\s+outSlope: (.+)', block)]
        return Curve(kind, path, attribute, keys)

    def find(self, kind, path, attribute=None):
        """La curva de esa pieza, o None."""
        return next((c for c in self.curves if (c.kind, c.path) == (kind, path)
                     and attribute in (None, c.attribute)), None)


def value(curve, t):
    """Lo que vale en el segundo `t`, como lo calcula Unity. Antes de la primera clave y despues de la ultima no cambia."""
    keys = curve.keys
    i = bisect_right([k.t for k in keys], t + 1e-6)
    if i == 0 or i == len(keys) or curve.kind == 'sprite':
        return keys[max(i, 1) - 1].v
    a, b = keys[i - 1], keys[i]
    d, out = b.t - a.t, []
    u = (t - a.t) / d
    for p, m, q, n in zip(a.v, a.out, b.v, b.into):
        if math.isinf(m) or math.isinf(n):
            out.append(p)
            continue
        out.append((2 * u ** 3 - 3 * u * u + 1) * p + (u ** 3 - 2 * u * u + u) * m * d
                   + (3 * u * u - 2 * u ** 3) * q + (u ** 3 - u * u) * n * d)
    return tuple(out)
