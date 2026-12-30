"""Lee de la escena de Cala Maria los SpriteRenderer con su posicion de mundo (para `mermaid_bg.py`)."""
import math
import re
from pathlib import Path


def _docs(path):
    text = Path(path).read_text(encoding='utf8', errors='replace')
    found = re.finditer(r'^--- !u!(\d+) &(-?\d+)[^\n]*\n(.*?)(?=^--- |\Z)', text, re.M | re.S)
    return {m[2]: (int(m[1]), m[3]) for m in found}


def _get(body, key):
    m = re.search(r'^  %s: (.*)$' % key, body, re.M)
    return m[1] if m else None


def _fid(body, key):
    m = re.search(r'^  %s: \{fileID: (-?\d+)' % key, body, re.M)
    return m[1] if m else None


def _vec(text):
    return [float(x) for x in re.findall(r'[xyzw]: (-?[\d.eE+-]+)', text)]


def _turn(body):
    """Giro de un Transform en grados, de -180 a 180 y al derecho de Unity (contra el reloj)."""
    z, w = _vec(_get(body, 'm_LocalRotation'))[2:]
    return (math.degrees(2 * math.atan2(z, w)) + 180) % 360 - 180


def pieces(scene):
    docs = _docs(scene)
    transforms = {_fid(b, 'm_GameObject'): b for c, b in docs.values() if c in (4, 224)}
    sprites = Path(scene).parents[3] / 'Sprite'
    names = {}
    for meta in sprites.glob('mermaid_ph3_*.asset.meta'):
        names[re.search(r'guid: (\w+)', meta.read_text()[:300])[1]] = meta.name[:-11]
    out = []
    for cls, body in docs.values():
        if cls != 212:
            continue
        sprite = re.search(r'm_Sprite: \{[^}]*guid: (\w+)', body)
        owner = _fid(body, 'm_GameObject')
        if not sprite or sprite[1] not in names or owner not in transforms or _get(body, 'm_Enabled') != '1':
            continue
        x = y = 0.0
        sx, sy = _vec(_get(transforms[owner], 'm_LocalScale'))[:2]
        flip_x, flip_y = _get(body, 'm_FlipX') == '1', _get(body, 'm_FlipY') == '1'
        angle = _turn(transforms[owner])
        if abs(abs(angle) - 180) < .01:  # media vuelta: los dos espejos, sin girar nada
            angle, flip_x, flip_y = 0.0, not flip_x, not flip_y
        node, path = transforms[owner], []
        while node:
            assert node is transforms[owner] or not round(_turn(node), 3), 'un padre girado: falta sumar su giro'
            px, py = _vec(_get(node, 'm_LocalPosition'))[:2]
            kx, ky = _vec(_get(node, 'm_LocalScale'))[:2]
            x, y = x * kx + px, y * ky + py
            path.append(_get(docs[_fid(node, 'm_GameObject')][1], 'm_Name'))
            parent = _fid(node, 'm_Father')
            node = docs[parent][1] if parent in docs else None
        out.append(dict(path='/'.join(reversed(path)), sprite=names[sprite[1]], x=x, y=y, sx=sx, sy=sy,
                        flip=flip_x, flip_y=flip_y, angle=angle, layer=int(_get(body, 'm_SortingLayer')),
                        order=int(_get(body, 'm_SortingOrder'))))
    return out
