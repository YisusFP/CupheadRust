"""Efectos de la lapida de Goopy (explosion, polvo del aterrizaje, polvo del golpe y polvo del suelo) en piezas.

Son dibujos enormes casi vacios: los 16 cuadros de la explosion miden 24,8 Mpx de caja y 2,5 de tinta. Cada cuadro se
corta en rectangulos que no se pisan, en una rejilla de 8 unidades (3 texeles de PSP), asi que las piezas que se tocan
casan sin costura a resolucion completa en PC y a 3/8 en PSP (platforms/psp/pack_isle1_native.py).

En slime_atlas.h ocupan el final de SLIME_FRAMES: un cuadro por fila desde SLIME_FX_FIRST (su primera pieza) y despues
las piezas que faltan; SLIME_FX_MORE dice cuales son las del cuadro k: [SLIME_FX_MORE[k], SLIME_FX_MORE[k + 1]).
"""
import numpy as np
from PIL import Image

UNIT, TEXEL = 8, 3
SPLIT = 1000        # Texeles de PSP que debe ahorrar un corte: cada pieza es otro rectangulo que dibujar
LIMIT = 168         # Celdas: 504 texeles, lo que cabe en una hoja de PSP
INK = 10            # Alfa menor: papel vacio
RIM = 2             # Vecinos reales alrededor de cada pieza, para el filtro

# nombre: (clip, hijo, posicion del hijo en su prefab o en la escena). Los cuadros llegan hasta OnEffectComplete.
CLIPS = {
    "BIG_EXPLODE": ("anim_level_slime_big_slime_explode", "Front", (0.0, 220.0)),
    "BIG_EXPLODE_BACK": ("anim_level_slime_big_slime_explode", "Back", (0.0, 270.0)),
    "TOMB_LAND_DUST_FRONT": ("anim_level_slime_tombstone_dust", "Front", (58.0, -31.0)),
    "TOMB_LAND_DUST_BACK": ("anim_level_slime_tombstone_dust", "Back", (57.0, -63.0)),
    "TOMB_SLAM_FRONT": ("anim_level_slime_tombstone_slam_dust_front", "Sprite", (-35.0, -34.0)),
    "TOMB_SLAM_BACK": ("anim_level_slime_tombstone_slam_dust_back", "Sprite", (-35.0, -6.0)),
    "TOMB_DUST_START": ("anim_level_slime_tombstone_dust_start", "Dust", (0.0, -65.0)),
    "TOMB_DUST_LOOP": ("anim_level_slime_tombstone_dust_loop", "Dust", (0.0, -65.0)),
    "TOMB_DUST_END": ("anim_level_slime_tombstone_dust_end", "Dust", (0.0, -65.0)),
    "TOMB_DUST_START_END": ("anim_level_slime_tombstone_dust_start_end", "Dust", (0.0, -65.0)),
    "TOMB_DUST2_START_END": ("anim_level_slime_tombstone_dust_start_end", "Dust2", (0.0, -65.0)),
    "TOMB_DIRT": ("anim_level_slime_tombstone_dirt", "Dirt", (0.0, -70.0)),
}
# Ids nuevos, al final del enum: los que ya existian no se mueven (consts.rs).
ADDED = ("BIG_EXPLODE_BACK", "TOMB_LAND_DUST_FRONT", "TOMB_LAND_DUST_BACK", "TOMB_DUST2_START_END")


def pieces(mask):
    """Rectangulos (en celdas) con toda la tinta: corta de lado a lado mientras ahorre SPLIT texeles."""
    total = np.zeros((mask.shape[0] + 1, mask.shape[1] + 1), int)
    total[1:, 1:] = mask.cumsum(0).cumsum(1)

    def box(x0, y0, x1, y1):
        rows = np.flatnonzero(np.diff(total[y0:y1 + 1, x1] - total[y0:y1 + 1, x0]))
        if not len(rows):
            return None
        cols = np.flatnonzero(np.diff(total[y1, x0:x1 + 1] - total[y0, x0:x1 + 1]))
        return x0 + int(cols[0]), y0 + int(rows[0]), x0 + int(cols[-1]) + 1, y0 + int(rows[-1]) + 1

    def cost(b):
        return ((b[2] - b[0]) * TEXEL + 4) * ((b[3] - b[1]) * TEXEL + 4) if b else 0

    def cut(b):
        big = b[2] - b[0] > LIMIT or b[3] - b[1] > LIMIT
        best, two = 1 << 60 if big else cost(b) - SPLIT, None
        for x in range(b[0] + 1, b[2]):
            halves = box(b[0], b[1], x, b[3]), box(x, b[1], b[2], b[3])
            if cost(halves[0]) + cost(halves[1]) < best:
                best, two = cost(halves[0]) + cost(halves[1]), halves
        for y in range(b[1] + 1, b[3]):
            halves = box(b[0], b[1], b[2], y), box(b[0], y, b[2], b[3])
            if cost(halves[0]) + cost(halves[1]) < best:
                best, two = cost(halves[0]) + cost(halves[1]), halves
        return [b] if two is None else [p for half in two if half for p in cut(half)]

    whole = box(0, 0, mask.shape[1], mask.shape[0])
    return cut(whole) if whole else []


def cut_frame(name, img, ox, oy):
    """Piezas de un sprite, listas para pack_items_multipage: la imagen lleva RIM pixeles vecinos por lado."""
    art = np.asarray(img)
    h, w = art.shape[:2]
    high, wide = -(-h // UNIT), -(-w // UNIT)
    paper = np.zeros((high * UNIT + 2 * RIM, wide * UNIT + 2 * RIM, 4), np.uint8)
    paper[RIM:RIM + h, RIM:RIM + w] = art
    ink = paper[RIM:-RIM, RIM:-RIM, 3].reshape(high, UNIT, wide, UNIT).max((1, 3)) >= INK
    out = []
    for n, (x0, y0, x1, y1) in enumerate(pieces(ink)):
        part = paper[y0 * UNIT:y1 * UNIT + 2 * RIM, x0 * UNIT:x1 * UNIT + 2 * RIM]
        out.append({"name": f"{name}#{n}", "img": Image.fromarray(part), "w": part.shape[1], "h": part.shape[0],
                    "ox": ox + x0 * UNIT, "oy": oy + y0 * UNIT, "rim": RIM})
    return out
