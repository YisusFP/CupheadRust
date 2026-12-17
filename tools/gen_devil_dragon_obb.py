"""Genera core/src/levels/devil/dragon_obb.rs: cajas orientadas (OBB) del dragon de Fase 1, una fila por
fotograma de DEVIL_P1_DRAGON_ATK (98 a 24 fps).

En el original los Collider1..10 de Dragon_Head/Colliders son hijos cuya posicion y rotacion siguen al cuerpo
fotograma a fotograma; la version anterior solo copiaba tamano/enabled y dejaba las cajas fijas. Sin los
AnimationClip a la mano, aqui se sacan del propio sprite: se traza la columna vertebral de la serpiente
(skeleton del cuerpo oscuro), se parte en 10 tramos de igual longitud (cada tramo = una caja girada que
sigue al cuello) y la cabeza es el rectangulo minimo de los pixeles cercanos a la punta.

Coordenadas: (x, y) relativos a (dragon_x, dragon_y) con el dragon sin voltear (dragon_left = true),
y hacia arriba, mitades de ancho/alto y angulo en radianes.
Uso: python gen_devil_dragon_obb.py <devil_p1_atlas.h> <carpeta assets> <salida.rs>
Requiere: numpy, pillow, opencv-python, scikit-image, scipy, networkx."""
import math, os, re, sys

import cv2
import networkx as nx
import numpy as np
from PIL import Image
from scipy.ndimage import distance_transform_edt, label
from skimage.morphology import skeletonize

ATLAS_H, ASSETS, OUT = sys.argv[1], sys.argv[2], sys.argv[3]
NSEG = 10  # cajas del cuerpo; +1 de la cabeza = 11 (DRAGON_BOX_COUNT)

txt = open(ATLAS_H, encoding="utf-8").read()
anims = {m.group(5): (int(m.group(1)), int(m.group(2)))
         for m in re.finditer(r"\{\s*(\d+),\s*(\d+),\s*([\d.]+)f,\s*(true|false)\s*\}, // (DEVIL_P1_\w+)", txt)}
frames = [tuple(map(int, m.groups())) for m in re.finditer(
    r"\{\s*(\d+),\s*(-?\d+),\s*(-?\d+),\s*(-?\d+),\s*(-?\d+),\s*(-?\d+),\s*(-?\d+),\s*(-?\d+),\s*(-?\d+)\s*\}, //",
    txt.split("DEVIL_P1_FRAMES")[1])]
pages = {}


def frame_img(idx):
    pg, x, y, w, h, dw, dh, ox, oy = frames[idx]
    if pg not in pages:
        pages[pg] = Image.open(os.path.join(ASSETS, f"devil_p1_atlas_{pg}.png")).convert("RGBA")
    return pages[pg].crop((x, y, x + w, y + h)).resize((dw, dh)), ox, oy


def longest_path(sk):
    pts = set(zip(*np.nonzero(sk)))
    g = nx.Graph()
    for y, x in pts:
        for dy in (-1, 0, 1):
            for dx in (-1, 0, 1):
                if (dy or dx) and (y + dy, x + dx) in pts:
                    g.add_edge((y, x), (y + dy, x + dx), weight=math.hypot(dy, dx))
    g = g.subgraph(max(nx.connected_components(g), key=len))
    d = nx.single_source_dijkstra_path_length(g, next(iter(g.nodes)))
    a = max(d, key=d.get)
    d, p = nx.single_source_dijkstra(g, a)
    return p[max(d, key=d.get)]


def frame_boxes(idx):
    im, ox, oy = frame_img(idx)
    a = np.asarray(im).astype(int)
    lum = (a[..., 0] * 3 + a[..., 1] * 6 + a[..., 2]) / 10
    m = ((a[..., 3] > 200) & (lum < 165)).astype(np.uint8)  # cuerpo oscuro, sin el brillo blanco
    core = cv2.morphologyEx(m, cv2.MORPH_OPEN, cv2.getStructuringElement(cv2.MORPH_ELLIPSE, (41, 41)))
    lab, nl = label(core)
    if nl > 1:
        sizes = np.bincount(lab.ravel())
        sizes[0] = 0
        core = (lab == sizes.argmax()).astype(np.uint8)
    dist = distance_transform_edt(core)
    sk = skeletonize(core > 0)
    if sk.sum() < 40:
        # Ultimos fotogramas: solo queda la punta de la cabeza saliendo de cuadro.
        ys, xs = np.nonzero(m)
        (hx, hy), (hw, hh), ha = cv2.minAreaRect(np.c_[xs, ys].astype(np.float32))
        off = [(0.0, 0.0, 0.0, 0.0, 0.0)] * NSEG
        return off + [(ox + hx, -(oy + hy), hw / 2 * 0.88, hh / 2 * 0.88, -math.radians(ha))]
    path = longest_path(sk)
    if path[0][1] > path[-1][1]:
        path = path[::-1]  # cola (izquierda) -> cabeza (derecha)
    pts = np.array([(x, y) for y, x in path], float)
    rad = np.array([dist[y, x] for y, x in path])
    arc = np.r_[0, np.cumsum(np.hypot(*np.diff(pts, axis=0).T))]
    neck = max(arc[-1] - 150.0, arc[-1] * 0.4)
    at = lambda s: np.array([np.interp(s, arc, pts[:, 0]), np.interp(s, arc, pts[:, 1])])

    boxes = []
    edges = np.linspace(0.0, neck, NSEG + 1)
    for s0, s1 in zip(edges, edges[1:]):
        p0, p1 = at(s0), at(s1)
        sel = (arc >= s0) & (arc <= s1)
        r = float(np.median(rad[sel])) if sel.any() else float(rad.mean())
        c, dv = (p0 + p1) / 2, p1 - p0
        boxes.append((ox + c[0], -(oy + c[1]), math.hypot(*dv) / 2 + 6.0, r * 0.95 + 10.0,
                      math.atan2(-dv[1], dv[0])))

    hm = cv2.morphologyEx(m, cv2.MORPH_OPEN, cv2.getStructuringElement(cv2.MORPH_ELLIPSE, (21, 21)))
    ys, xs = np.nonzero(hm)
    tip = pts[-1]
    near = (xs - tip[0]) ** 2 + (ys - tip[1]) ** 2 < 175 ** 2
    hp = np.c_[xs[near], ys[near]].astype(np.float32)
    hp = hp[hp[:, 0] > at(neck)[0] - 10]
    (hx, hy), (hw, hh), ha = cv2.minAreaRect(hp)
    boxes.append((ox + hx, -(oy + hy), hw / 2 * 0.88, hh / 2 * 0.88, -math.radians(ha)))
    return boxes


start, count = anims["DEVIL_P1_DRAGON_ATK"]
rows = [frame_boxes(start + k) for k in range(count)]
with open(OUT, "w", encoding="utf-8") as f:
    f.write("// Auto-generado por tools/gen_devil_dragon_obb.py desde los sprites de DEVIL_P1_DRAGON_ATK. No editar a mano.\n")
    f.write("// Una fila por fotograma (24 fps): 10 tramos del cuerpo + cabeza. (x, y, mitad_ancho, mitad_alto, angulo_rad)\n")
    f.write("// relativos a (dragon_x, dragon_y) con el dragon sin voltear (dragon_left = true), y hacia arriba.\n// Una caja con mitad_ancho 0 esta apagada (el cuerpo ya salio de cuadro).\n")
    f.write(f"pub const DRAGON_OBB_FPS: f32 = 24.0;\n\n")
    f.write(f"pub static DRAGON_OBB: [[(f32, f32, f32, f32, f32); {NSEG + 1}]; {count}] = [\n")
    for r in rows:
        f.write("    [" + ", ".join(f"({x:.1f}, {y:.1f}, {w:.1f}, {h:.1f}, {a:.4f})" for x, y, w, h, a in r) + "],\n")
    f.write("];\n")
print("ok", OUT, len(rows))
