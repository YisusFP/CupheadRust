"""Efectos de la lapida de Goopy a resolucion nativa (3/8). Los llama pack_isle1_native.py con las hojas del jefe.

En assets/slime_atlas_N.png cada cuadro viene en piezas de 8 en 8 unidades (tools/slime_fx.py). Aqui se junta el
cuadro, se reescala entero y se vuelve a cortar por el mismo sitio (3 texeles por cada 8 unidades), con un texel de sus
vecinos reales alrededor: las piezas que se tocan casan sin raya.

Las hojas van por momento: primero la caida, con la explosion y el polvo del aterrizaje en el orden en que se ven, y
despues lo que se repite en cada pasada y cada golpe.
"""
import re
import sys
from pathlib import Path
import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
from atlas_packer import _place_in_page

UNIT, TEXEL, PAGE = 8, 3, 512
CELLS = 170     # Casillas de 3 texeles por lado; la primera deja sitio al borde
LAND_AT = 0.05  # La lapida toca el suelo 0,05 s despues de aplastar al slime (tombstone.rs: y 70 -> -80)
FALL = {"BIG_EXPLODE": 0.0, "BIG_EXPLODE_BACK": 0.0, "TOMB_LAND_DUST_FRONT": LAND_AT, "TOMB_LAND_DUST_BACK": LAND_AT}
DUST = "SLIME_DUST_A", "SLIME_DUST_B", "BIG_DUST_A", "BIG_DUST_B"  # Cada aterrizaje, antes de la lapida: hojas propias


def read(text):
    """(primera fila de efectos, {clip: (fps, [filas de cada cuadro])})."""
    first, count = (int(re.search(rf"SLIME_FX_{k} = (\d+)", text)[1]) for k in ("FIRST", "COUNT"))
    more = [int(x) for x in re.findall(r"\d+", re.search(r"SLIME_FX_MORE\[[^\]]*\] = \{(.*?)\};", text, re.S)[1])]
    clips = {}
    for start, n, fps, name in re.findall(r"\{\s*(\d+),\s*(\d+), ([\d.]+)f, \w+\s*\}, // (\w+)", text):
        if first <= int(start) < first + count:
            rows = range(int(start), int(start) + int(n))
            clips[name] = float(fps), [[at, *range(more[at - first], more[at - first + 1])] for at in rows]
    return first, clips


def span(text):
    """Filas de SLIME_FRAMES que son de los efectos: la primera pieza de cada cuadro y las que le siguen."""
    first = int(re.search(r"SLIME_FX_FIRST = (\d+)", text)[1])
    more = re.findall(r"\d+", re.search(r"SLIME_FX_MORE\[[^\]]*\] = \{(.*?)\};", text, re.S)[1])
    return range(first, int(more[-1]))


def slices(rows, frames, source):
    """{rectangulo de origen: su trozo a 3/8 con un texel de borde} de un cuadro."""
    parts = [frames[i] for i in rows if frames[i][3] > 0]
    if not parts:
        return {}
    left, top = min(p[5] for p in parts), min(p[6] for p in parts)
    wide, high = max(p[5] + p[3] for p in parts) - left, max(p[6] + p[4] for p in parts) - top
    whole = Image.new("RGBA", (wide, high))
    for page, x, y, w, h, ox, oy in parts:
        whole.paste(source(page).crop((x, y, x + w, y + h)), (ox - left, oy - top))
    small = whole.resize((wide * TEXEL // UNIT, high * TEXEL // UNIT), Image.Resampling.LANCZOS)
    art = np.pad(np.asarray(small), ((1, 1), (1, 1), (0, 0)))
    out = {}
    for page, x, y, w, h, ox, oy in parts:
        u, v = (ox - left) * TEXEL // UNIT, (oy - top) * TEXEL // UNIT
        out[page, x, y, w, h] = art[v:v + h * TEXEL // UNIT + 2, u:u + w * TEXEL // UNIT + 2]
    return out


def pack(text, frames, source, base):
    """Hojas, sitio de cada rectangulo (como `placed` de pack_isle1_native), cuantas hojas son de la caida y cuantas van
    antes de las del polvo de aterrizaje."""
    _, clips = read(text)
    steps = sorted((FALL[name] + i / fps, name, i) for name, (fps, shown) in clips.items() if name in FALL
                   for i in range(len(shown)))
    falling = [clips[name][1][i] for _, name, i in steps]
    looping = [rows for name, (_, shown) in clips.items() if name not in FALL and name not in DUST
               for rows in shown]
    dust = [rows for name in DUST for rows in clips[name][1]]
    sheets, placed, ends = [], {}, []

    def room(w, h):
        """Sitio en una de las dos ultimas hojas de este momento, o en una nueva."""
        for sheet, holes in open_sheets[-2:]:
            pos = _place_in_page(holes, w + 1, h + 1)
            if pos:
                return sheet, pos
        sheets.append(np.zeros((PAGE, PAGE, 4), np.uint8))
        open_sheets.append((len(sheets) - 1, [(1, 1, CELLS, CELLS)]))
        return len(sheets) - 1, _place_in_page(open_sheets[-1][1], w + 1, h + 1)

    for moment in (falling, looping, dust):
        open_sheets = []
        for rows in moment:
            for key, art in sorted(slices(rows, frames, source).items(), key=lambda e: -e[1].shape[0] * e[1].shape[1]):
                if key in placed:
                    continue
                sheet, pos = room(key[3] // UNIT, key[4] // UNIT)
                u, v = pos[0] * TEXEL, pos[1] * TEXEL
                sheets[sheet][v - 1:v - 1 + art.shape[0], u - 1:u - 1 + art.shape[1]] = art
                placed[key] = base + sheet, u, v, art.shape[1] - 2, art.shape[0] - 2, 3
        ends.append(len(sheets))
    return [Image.fromarray(s) for s in sheets], placed, ends[0], ends[1]
