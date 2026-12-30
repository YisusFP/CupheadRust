"""Super Arts II y III en PSP: super2_ch.bin, super2_mm.bin, super3_ch.bin y super3_mm.bin.

    python platforms/psp/pack_supers.py [carpeta de assets de PSP]

Parte de las hojas de PC (tools/pack_supers.py). Cada cuadro se rehace entero, se reduce a 3/8 (un texel por pixel) y se
vuelve a cortar para no guardar papel vacio. Las lineas de velocidad y los destellos blancos no son hojas: van en
triangulos (pack_shapes.py). super_bank.h carga con el nivel solo el archivo del super equipado.

Archivo: "SUP1" y ocho cuentas (cuadros, trozos, formas, tiras, filas, contornos, puntos, hojas); cada tabla en ese
orden, con las estructuras de super_bank.h; de cada hoja, principio, tamano y los cuadros de 1/24 en que hace falta; y
las hojas, en franjas como las de pack_bands.py.
"""
from concurrent.futures import ProcessPoolExecutor
import importlib.util
from pathlib import Path
import re
import struct
import sys

import lz4.block
import numpy as np
from PIL import Image

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
if str(ROOT / "tools") not in sys.path:
    sys.path.append(str(ROOT / "tools"))
import pack_bands
from pack_clown import palette_of
from pack_shapes import vectorize
_spec = importlib.util.spec_from_file_location("_tools_pack_supers", ROOT / "tools/pack_supers.py")
_tools_supers = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(_tools_supers)
CHANNELS, HEROES, bled, split = _tools_supers.CHANNELS, _tools_supers.HEROES, _tools_supers.bled, _tools_supers.split

SIDE, SCALE, FAINT = 512, 3 / 8, 6
PIECE = 220  # Texeles que debe ahorrar un corte: lo que cuesta un rectangulo mas.
FLAT = {2: ("LINES", "FX"), 3: ("LINES", "RAYS")}  # En triangulos.
CALM = 8  # Un texel copia al anterior si no se aparta mas que esto (de 255): quita el ruido que ya trae el original.
# Reloj de cada super en cuadros de 1/24, el mismo que super_clock() de super_bank.h: donde empieza cada clip y cuanto dura.
CLOCK = {"SLOW": (64, 43), "FAST": (107, 93), "BLAST": (200, 26), "BOLT": (200, 26), "BORN": (200, 26), "HEART": (222, 40)}


def tables():
    """{(super, conjunto): (cuadros, trozos)} de super_arts_pages.h y {(super, canal): [linea de ch, de mm]}."""
    text = (ROOT / "shared/super_arts_pages.h").read_text(encoding="utf8")
    sets = {}
    for number, kind, what, body in re.findall(r"SUPER(\d)_(FX|CH|MM)_(FRAMES|PIECES)\[\d+\] = \{\n(.*?)\n\};", text, re.S):
        rows = [tuple(float(v.rstrip("f")) for v in row.split(", ")) for row in re.findall(r"\{([^{}]+)\},", body)]
        sets.setdefault((int(number), kind.lower()), {})[what] = rows
    text = (ROOT / "shared/super_arts_clips.h").read_text(encoding="utf8")
    lines = {}
    for number, channel, body in re.findall(r"int16_t SUPER(\d)_([A-Z]+)(?:\[2\])?\[\d+\] = (\{.*?\});", text, re.S):
        parts = [[int(v) for v in re.findall(r"-?\d+", p)] for p in body.split("}, {")]
        lines[int(number), channel] = parts if len(parts) == 2 else parts * 2
    return {k: (v["FRAMES"], v["PIECES"]) for k, v in sets.items()}, lines


def raw(sheets, frame, pieces):
    """El cuadro de PC otra vez en una pieza."""
    first, count = int(frame[3]), int(frame[4])
    mine = [[int(v) for v in p] for p in pieces[first:first + count]]
    full = np.zeros((max(p[6] + p[4] for p in mine), max(p[5] + p[3] for p in mine), 4), np.uint8)
    for page, x, y, w, h, dx, dy in mine:
        full[dy:dy + h, dx:dx + w] = sheets[page][y:y + h, x:x + w]
    return full


def shrink(pixels, unit):
    """A 3/8 exactos de unidad: lo que falta para un numero entero de texeles es papel."""
    k = SCALE * unit
    h, w = pixels.shape[:2]
    tw, th = int(np.ceil(w * k - 1e-6)), int(np.ceil(h * k - 1e-6))
    full = np.zeros((int(np.ceil(th / k)) + 1, int(np.ceil(tw / k)) + 1, 4), np.uint8)
    full[:h, :w] = pixels
    small = Image.fromarray(full).convert("RGBa").resize((tw, th), Image.Resampling.LANCZOS, (0, 0, tw / k, th / k))
    out = np.array(small.convert("RGBA"))
    out[out[..., 3] < FAINT] = 0
    return out


class Shelf:
    """Hojas de 512 que se llenan de arriba abajo en el orden en que hacen falta: asi un cuadro toca pocas franjas."""

    def __init__(self, strict, side=SIDE):
        self.pages, self.free, self.use, self.strict, self.side = [], [], [], strict, side

    def put(self, img, when):
        """`when`: de que cuadro a que cuadro hace falta. Una hoja anterior solo admite lo que no alarga su turno."""
        h, w = img.shape[:2]
        for k in range(len(self.pages) + 1):
            if k == len(self.pages):
                self.pages.append(np.zeros((self.side, self.side, 4), np.uint8))
                self.free.append([(0, 0, self.side, self.side)])
                self.use.append(list(when))
            elif self.strict and k < len(self.pages) - 1 and when[1] > self.use[k][1]:
                continue
            spots = [(y + h, x, y) for x, y, x1, y1 in self.free[k] if x + w <= x1 and y + h <= y1]
            if spots:
                break
        _, x, y = min(spots)
        self.pages[k][y:y + h, x:x + w] = img
        self.use[k] = [min(self.use[k][0], when[0]), max(self.use[k][1], when[1])]
        left = []
        for a, b, c, d in self.free[k]:
            if x >= c or x + w <= a or y >= d or y + h <= b:
                left.append((a, b, c, d))
                continue
            left += [r for r in ((a, b, x, d), (x + w, b, c, d), (a, b, c, y), (a, y + h, c, d)) if r[2] - r[0] > 4 and r[3] - r[1] > 4]
        left = sorted(set(left), key=lambda r: (r[0] - r[2]) * (r[3] - r[1]))
        keep = []
        for r in left:
            if not any(o[0] <= r[0] and o[1] <= r[1] and o[2] >= r[2] and o[3] >= r[3] for o in keep):
                keep.append(r)
        self.free[k] = keep
        return k, x, y


def calm(palette, blocks):
    """Las mismas texeles, ya en el orden de la hoja, con tramos lisos mas largos: se comprimen casi un quinto mejor."""
    colour = palette.astype(np.int32)
    shown = np.concatenate([colour[:, :3] * colour[:, 3:] // 255, colour[:, 3:]], 1)
    near = np.abs(shown[:, None] - shown[None]).max(-1) <= CALM
    near[0] = near[:, 0] = False  # El papel limpio no se toca.
    near = near.tolist()
    out, last = blocks.tolist(), 0
    for i, v in enumerate(out):
        if v != last:
            if near[v][last]:
                out[i] = last
            else:
                last = v
    return np.array(out, np.uint8)


def compress(pages):
    with ProcessPoolExecutor(4) as pool:
        jobs = []
        for palette, indexed in pool.map(palette_of, pages):
            blocks = indexed.reshape(SIDE // 8, 8, SIDE // 16, 16).transpose(0, 2, 1, 3).reshape(-1)
            jobs.append((palette.tobytes(), lz4.block.compress(calm(palette, blocks).tobytes(), store_size=False), SIDE, SIDE))
        return [variants[8] for variants in pool.map(pack_bands.encode, jobs)]


def bank(number, hero, sets, lines, source):
    """Tablas y hojas de un archivo."""
    frames, when = [], {}
    for kind in ("fx", hero):
        rows, pieces = sets[number, kind]
        count = 1 + int(max(p[0] for p in pieces))
        sheets = [np.array(Image.open(source / f"super{number}_{kind}_{i}.png").convert("RGBA")) for i in range(count)]
        frames += [(raw(sheets, f, pieces), *f[:3]) for f in rows]
    flat = set()
    for channel, *_ in CHANNELS[number]:
        start, length = CLOCK.get(channel, (0, 0))
        line = lines[number, channel][HEROES.index(hero)]
        for f, i in enumerate(line):
            if i >= 0:
                a, b = when.get(i, (1 << 14, -1))
                # Un clip que da vueltas necesita sus cuadros hasta que acaba.
                when[i] = min(a, start + f), max(b, start + (length if length > len(line) else f))
        if channel in FLAT[number]:
            flat |= {i for i in line if i >= 0}
    for i in range(len(frames)):  # Los destellos: desde que sale el jugador hasta que deja de brillar.
        when.setdefault(i, (32, 140))
    t = dict(frames=[None] * len(frames), pieces=[], shapes=[], strips=[], rows=[], loops=[], points=[])
    shelf = Shelf(number == 3)  # El II cabe en dos: da igual cual acaba antes.
    for i in sorted(range(len(frames)), key=lambda i: (when[i], i)):
        pixels, left, top, unit = frames[i]
        if i in flat:
            first = len(t["shapes"])
            for colour, strips, loops in vectorize(pixels, left, top, unit, i in lines[number, "LINES"][0]):
                t["shapes"].append((*colour, len(t["strips"]), len(strips), len(t["loops"]), len(loops)))
                for rows in strips:
                    t["strips"].append((len(t["rows"]), len(rows)))
                    t["rows"] += [tuple(int(round(v)) for v in row) for row in rows]
                for loop in loops:
                    t["loops"].append((len(t["points"]), len(loop)))
                    t["points"] += [(int(x), int(y), int(round(nx * 60)), int(round(ny * 60))) for x, y, nx, ny in loop]
            t["frames"][i] = (0.0, 0.0, 0.0, first, len(t["shapes"]) - first)
            # Lo que reserva super_shapes.h, 16 bytes por vertice, debe caber en la lista del GE (256 KB).
            most = sum(3 * t["strips"][k][1] + 2 for s in t["shapes"][first:] for k in range(s[4], s[4] + s[5]))
            most += sum(3 * (3 * t["loops"][k][1] + 5) for s in t["shapes"][first:] for k in range(s[6], s[6] + s[7]))
            assert most * 16 < 200 * 1024, most
            continue
        small = shrink(pixels, unit)
        first = len(t["pieces"])
        for piece in split(small[..., 3] > 0, PIECE):
            page, x, y = shelf.put(bled(small, piece), when[i])
            t["pieces"].append((page, x + 1, y + 1, piece[2] - piece[0], piece[3] - piece[1], piece[0], piece[1]))
        t["frames"][i] = (left, top, 1 / SCALE, first, len(t["pieces"]) - first)
    return t, shelf.pages, shelf.use


TABLES = (("frames", "<3f2H"), ("pieces", "<7h"), ("shapes", "<4B4H"), ("strips", "<2H"), ("rows", "<3h"), ("loops", "<2H"),
          ("points", "<2h2b"))


def write(path, t, blobs, use):
    counts = [len(t[k]) for k, _ in TABLES] + [len(blobs)]
    assert max(counts) < 1 << 16
    body = b""
    for key, form in TABLES:
        body += b"".join(struct.pack(form, *row) for row in t[key])
        body += b"\0" * (-len(body) % 4)
    at, index = 36 + len(body) + 12 * len(blobs), b""
    for blob, (a, b) in zip(blobs, use):
        index += struct.pack("<2I2H", at, len(blob), a, b)
        at += len(blob)
    pack_bands.save(path, b"SUP1" + struct.pack("<8I", *counts) + body + index + b"".join(blobs))
    return len(body) + len(index)


def build(out):
    sets, lines = tables()
    for number in CHANNELS:
        for hero in HEROES:
            t, pages, use = bank(number, hero, sets, lines, ROOT / "assets")
            blobs = compress(pages)
            size = write(out / f"super{number}_{hero}.bin", t, blobs, use)
            print(f"super{number}_{hero}: {len(pages)} hojas {sum(map(len, blobs)) // 1024} KB, tablas {size // 1024} KB",
                  [(a, b, len(x) // 1024) for (a, b), x in zip(use, blobs)], flush=True)


if __name__ == "__main__":
    build(Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets")
