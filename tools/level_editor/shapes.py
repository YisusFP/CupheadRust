"""Las figuras con las que se arma la arena, en coordenadas del mundo."""
from dataclasses import dataclass


@dataclass(frozen=True)
class Shape:
    kind: str  # box (x0 y0 x1 y1), circle (x y r), poly, line, arrow, dot (punto de agarre) o text (x y)
    pts: tuple
    style: str  # nombre en theme.STYLES
    ref: tuple = None  # que se selecciona al tocarla (None = adorno)
    part: str = 'pos'  # que se mueve al arrastrarla: pos, p0, p1, end, tip o size
    moves: tuple = None  # a quien mueve, si no es a `ref`
    at: tuple = None  # punto del mundo que se arrastra
    center: tuple = None  # desde donde se miden `tip` y `size`
    text: str = ''


def box(x, y, hw, hh, style, ref=None, **kw):
    return Shape('box', (x - hw, y - hh, x + hw, y + hh), style, ref, at=(x, y), **kw)


def dot(x, y, style, ref, part='pos', **kw):
    return Shape('dot', (x, y), style, ref, part, at=(x, y), **kw)


def text(x, y, words, style='label'):
    return Shape('text', (x, y), style, text=words)


def size_dot(x, y, hw, hh, ref, moves=None):
    return dot(x + hw, y + hh, 'size', ref, 'size', center=(x, y), moves=moves)
