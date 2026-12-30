"""Manchas lisas convertidas en triangulos: las lineas de velocidad y los destellos blancos de los Super Arts II y III.

Son de un solo color con un resplandor siempre igual alrededor, y ocupan hasta tres pantallas: como textura gastarian ocho
hojas; asi son unos KB y el GE solo pinta lo que se ve. Lo usa pack_supers.py; las dibuja super_bank.h.

Una forma: color, tiras (relleno: filas y, x izquierda, x derecha) y contornos (punto y normal hacia fuera, para el
borde suave). Coordenadas en unidades del juego por 4, respecto al pivote y con la y hacia abajo.
"""
import numpy as np

GRID = 4


def contours(field, iso):
    """Marching squares: contornos cerrados (listas de (x, y)) con lo de dentro a la izquierda del avance."""
    f = np.pad(field, 1).astype(np.float64)
    inside = f >= iso
    a, b, c, d = inside[:-1, :-1], inside[:-1, 1:], inside[1:, 1:], inside[1:, :-1]
    kind = a * 1 + b * 2 + c * 4 + d * 8
    # Lado de cada cruce: 0 arriba, 1 derecha, 2 abajo, 3 izquierda.
    table = {1: [(0, 3)], 2: [(1, 0)], 3: [(1, 3)], 4: [(2, 1)], 5: [(0, 3), (2, 1)], 6: [(2, 0)], 7: [(2, 3)], 8: [(3, 2)],
             9: [(0, 2)], 10: [(1, 0), (3, 2)], 11: [(1, 2)], 12: [(3, 1)], 13: [(0, 1)], 14: [(3, 0)]}

    def cross(y, x, side):
        p, q = {0: ((y, x), (y, x + 1)), 1: ((y, x + 1), (y + 1, x + 1)), 2: ((y + 1, x), (y + 1, x + 1)), 3: ((y, x), (y + 1, x))}[side]
        t = (iso - f[p]) / (f[q] - f[p])
        return (p, q), (p[1] + (q[1] - p[1]) * t - 1, p[0] + (q[0] - p[0]) * t - 1)
    step, spot = {}, {}
    for y, x in zip(*np.nonzero((kind > 0) & (kind < 15))):
        for s, e in table[int(kind[y, x])]:
            (ks, ps), (ke, pe) = cross(y, x, s), cross(y, x, e)
            step[ks], spot[ks], spot[ke] = ke, ps, pe
    out = []
    while step:
        start = at = next(iter(step))
        loop = []
        while at in step:
            loop.append(spot[at])
            at = step.pop(at)
        if at == start and len(loop) > 2:
            out.append(np.array(loop))
    return out


def area(p):
    x, y = p[:, 0], p[:, 1]
    return .5 * float((x * np.roll(y, -1) - np.roll(x, -1) * y).sum())


def simple(points, slack):
    """Douglas-Peucker de un contorno cerrado, partido por sus dos puntos mas lejanos."""
    def walk(p):
        if len(p) < 3:
            return [p[0]]
        a, b = p[0], p[-1]
        d = b - a
        n = np.hypot(*d)
        far = np.abs((p[:, 0] - a[0]) * d[1] - (p[:, 1] - a[1]) * d[0]) / n if n > 1e-9 else np.hypot(*(p - a).T)
        k = int(far.argmax())
        return [a] if far[k] <= slack else walk(p[:k + 1]) + walk(p[k:])
    i = int(np.hypot(*(points - points[0]).T).argmax())
    j = int(np.hypot(*(points - points[i]).T).argmax())
    i, j = min(i, j), max(i, j)
    return np.array(walk(points[i:j + 1]) + walk(np.concatenate([points[j:], points[:i + 1]])))


def normals(p):
    """Normal hacia fuera de cada vertice, alargada en las esquinas (hasta el doble) para que el borde no se estreche."""
    d = np.roll(p, -1, 0) - p
    n = np.stack([d[:, 1], -d[:, 0]], 1) / np.maximum(np.hypot(*d.T), 1e-9)[:, None]
    m = n + np.roll(n, 1, 0)
    size = np.hypot(*m.T)
    m = np.where(size[:, None] > .2, m / np.maximum(size, 1e-9)[:, None], n)
    return m * np.clip(1 / np.maximum((m * n).sum(1), .3), 1, 1.8)[:, None]


def strips(loops):
    """Relleno por la regla par-impar: tiras de filas (y, izquierda, derecha). Los huecos salen solos."""
    edges = []
    for p in loops:
        for (x0, y0), (x1, y1) in zip(p, np.roll(p, -1, 0)):
            if y0 != y1:
                edges.append((x0, y0, x1, y1) if y0 < y1 else (x1, y1, x0, y0))
    levels = sorted({y for p in loops for y in p[:, 1]})

    def at(e, y):
        return e[0] + (e[2] - e[0]) * (y - e[1]) / (e[3] - e[1])
    done, live = [], []
    for ya, yb in zip(levels, levels[1:]):
        middle = (ya + yb) / 2
        row = sorted((e for e in edges if e[1] <= ya and e[3] >= yb), key=lambda e: at(e, middle))
        fresh = []
        for left, right in zip(row[::2], row[1::2]):
            top, low = (ya, at(left, ya), at(right, ya)), (yb, at(left, yb), at(right, yb))
            for s in live:
                last = s['rows'][-1]
                if abs(last[1] - top[1]) < 1e-6 and abs(last[2] - top[2]) < 1e-6:
                    live.remove(s)
                    if s['edges'] == (left, right):
                        s['rows'][-1] = low
                    else:
                        s['rows'].append(low)
                        s['edges'] = left, right
                    break
            else:
                s = dict(rows=[top, low], edges=(left, right))
            fresh.append(s)
        done += live
        live = fresh
    return [s['rows'] for s in done + live]


def parts(gray, alpha):
    """Zonas de un mismo gris de un cuadro de lineas: [(gris, cobertura)]."""
    solid = alpha > 150
    label = np.zeros(alpha.shape, np.int32)
    count, levels = 0, []
    h, w = alpha.shape
    for y, x in zip(*np.nonzero(solid)):
        if label[y, x]:
            continue
        count += 1
        todo, values, label[y, x] = [(y, x)], [], count
        while todo:
            a, b = todo.pop()
            values.append(int(gray[a, b]))
            for c, d in ((a, b + 1), (a, b - 1), (a + 1, b), (a - 1, b)):
                if 0 <= c < h and 0 <= d < w and solid[c, d] and not label[c, d] and abs(int(gray[c, d]) - int(gray[y, x])) < 12:
                    label[c, d] = count
                    todo.append((c, d))
        levels.append(int(np.median(values)))
    # El borde suave es de la zona vecina mas parecida.
    for _ in range(2):
        grown = label.copy()
        for dy, dx in ((0, 1), (0, -1), (1, 0), (-1, 0)):
            near = np.roll(label, (dy, dx), (0, 1))
            grown = np.where((grown == 0) & (alpha > 8), near, grown)
        label = grown
    return [(g, np.where(label == i + 1, alpha, 0)) for i, g in enumerate(levels)]


def shape(field, iso, slack, least, place):
    """Contornos simplificados y ya en la rejilla del archivo. `place`: de texeles a unidades."""
    loops = []
    for p in contours(field, iso):
        if abs(area(p)) < least:
            continue
        p = simple(p, slack)
        p = np.round(place(p) * GRID)
        keep = np.abs(p - np.roll(p, 1, 0)).max(1) > 0
        if keep.sum() > 2:
            loops.append(p[keep])
    return loops


def vectorize(pixels, left, top, unit, lines):
    """[(color rgba, tiras, contornos)] de un cuadro de PC."""
    def place(p):
        return np.stack([left + (p[:, 0] + .5) * unit, -top + (p[:, 1] + .5) * unit], 1)
    alpha = pixels[..., 3].astype(np.float64)
    out = []
    if lines:
        for gray, field in parts(pixels[..., 0], alpha):
            loops = shape(field, 90, 1.0, 14, place)
            if loops:
                out.append(((gray, gray, gray, 180), loops))
    else:
        loops = shape(alpha, 200, .45 / (unit * 3 / 8), 6 / (unit * 3 / 8) ** 2, place)  # .45 pixeles de PSP
        if loops:
            out.append(((255, 255, 255, 255), loops))
    return [(colour, strips(loops), [np.concatenate([p, normals(p)], 1) for p in loops]) for colour, loops in out]
