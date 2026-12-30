"""Hojas de los tres mausoleos para la PSP: assets/mausoleum_atlas_*.qoi a la medida de su pantalla.

    python platforms/psp/pack_mausoleum.py [carpeta builds/psp/assets]

- El nivel se ve con zoom 0,9: un texel por pixel son 0,3375 texeles por unidad. Cada dibujo se reduce con la rejilla de texeles
  puesta en su pivote, asi que las posiciones de la tabla son enteras.
- Lo que no gira se corta en trozos que dejan fuera el papel vacio, con los vecinos de verdad en el borde: no se ve la costura.
- Las hojas van por momentos y en grupos seguidos (MausGroup de shared/mausoleum_atlas.h): en memoria solo estan lo comun de
  la pelea y lo de esa isla, y la escena del caliz se lee al ganar.
- La luz de la ventana (120 cuadros) es un degradado suave: va a 0,08 texeles por unidad (en pantalla cambia 0,7 de 255 de media),
  aparte y detras del ultimo dibujo.

Escribe mausoleum_nat_atlas_N.gu, mausoleum_nat.tab (uint16 principio[] y cuantos[], SpriteFrame trozos[] en texeles; lo lee
RoomTabState, en gu_assets.cpp) y mausoleum_native_sheets.h.
"""
from pathlib import Path
import math
import re
import struct
import sys
import numpy as np
from PIL import Image
from pack_clown import SIDE, encode
import pack_circus
from pack_circus import CELL, Piece, Sheet

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
DENSITY, RAY_DENSITY = .9 * 3 / 8, .08
DUST = 4  # alfa que ya no se ve
SPLIT = 600  # texeles que tiene que ahorrar un corte
# Lo que sale a la vez va junto. Cada tanda empieza donde quepa en las hojas de su grupo.
FIGHT = [("HELP", "GHOST_C", "GHOST_D", "GHOST_E", "HAT_A", "HAT_B")]
ISLE = [("BG", "FG", "TORCH_BACK", "TORCH_FRONT", "URN", "URN_BACK", "URN_LID", "URN_NO_GLOW", "URN_BACK_NO_GLOW", "URN_LID_NO_GLOW",
         "MUGSHOT"), ("URN_SHAKE", "URN_SMALL", "URN_BIG", "CIRCLE", "BIG")]
FINALE = [("URN_SPARKLES", "SPARK", "APPEAR"), ("IDLE", "TALK", "MAGIC", "SPARKLE")]
TURNED = {"GHOST_C", "GHOST_D", "GHOST_E", "CIRCLE", "BIG", "URN_LID_NO_GLOW", "MUGSHOT"}  # giran: enteros


class Art:
    """Las tablas de shared/mausoleum_atlas.h."""

    def __init__(self):
        text = (ROOT / "shared/mausoleum_atlas.h").read_text(encoding="utf8")
        number = lambda name: int(re.search(rf"\b{name} = (-?\d+)", text)[1])  # noqa: E731
        block = lambda name: re.search(rf"{name}[^{{;]*\{{(.*?)\}};", text, re.S)[1]  # noqa: E731
        self.frames = [tuple(map(int, r)) for r in re.findall(r"\{(\d+), " + ", ".join([r"(-?\d+)"] * 6) + r"\}", block(r"MAUS_FRAMES"))]
        assert len(self.frames) == number("MAUS_FRAME_COUNT")
        clip = re.compile(r"MAUS_(\w+) = (\d+),(?: // (\d+) cuadros)?")
        self.clips = {key: range(int(at), int(at) + int(n or 1)) for key, at, n in clip.findall(block("enum MausSpriteId"))}
        self.pieces = {key: range(int(at), int(at) + int(n or 1)) for key, at, n in clip.findall(block("enum MausIslePiece"))}
        self.isles = [int(v) for v in block(r"MAUS_ISLE\[3\]").split(",")]
        self.groups = re.findall(r"MAUS_GROUP_(\w+)", block("enum MausGroup"))
        self.ray = {k: number(f"MAUS_RAY{k}") for k in ("S", "_COLUMNS", "_W", "_H", "_STEP_X", "_STEP_Y", "_X", "_Y", "_SCALE")}
        self.sheets = {}

    def isle(self, number):
        """Las piezas de esa isla. La 1 no tiene fantasmas propios ni retrato, y la 2, ni grande ni antorchas."""
        first, end = self.isles[number - 1], (*self.isles, self.clips["URN_SPARKLES"][0])[number]
        return {k: range(first + r[0], first + r[-1] + 1) for k, r in self.pieces.items() if first + r[-1] < end}

    def image(self, frame):
        page, x, y, w, h, left, top = self.frames[frame]
        if page not in self.sheets:
            with Image.open(ROOT / f"assets/mausoleum_atlas_{page}.qoi") as image:
                self.sheets[page] = image.convert("RGBA")
        return self.sheets[page].crop((x, y, x + w, y + h)), left, top


def texels(image, left, top, unit, density):
    """(texeles, x, y): la imagen (`unit` unidades por pixel, esquina en left, top) en la rejilla de texeles del pivote."""
    w, h = image.size
    x0, y0 = math.floor(left * density), math.floor(top * density)
    x1, y1 = math.ceil((left + w * unit) * density), math.ceil((top + h * unit) * density)
    margin = math.ceil(4 / density / unit)
    paper = Image.new("RGBA", (w + 2 * margin, h + 2 * margin))
    paper.paste(image, (margin, margin))
    box = [(at / density - corner) / unit + margin for at, corner in ((x0, left), (y0, top), (x1, left), (y1, top))]
    return np.array(paper.resize((x1 - x0, y1 - y0), Image.Resampling.LANCZOS, box=box)), x0, y0  # Pillow premultiplica aqui


class Drawing:
    def __init__(self, small, x, y, whole):
        h, w = small.shape[:2]
        small[small[..., 3] < DUST] = 0
        ink = small[..., 3] > 0
        self.pieces = []
        if not ink.any():
            return
        spare = np.pad(small, ((1, 1), (1, 1), (0, 0)))
        if whole:
            rows, columns = np.flatnonzero(ink.any(1)), np.flatnonzero(ink.any(0))
            boxes = [(columns[0], rows[0], columns[-1] - columns[0] + 1, rows[-1] - rows[0] + 1)]
        else:
            cells = np.zeros((-(-h // CELL), -(-w // CELL)), bool)
            ys, xs = np.nonzero(ink)
            cells[ys // CELL, xs // CELL] = True
            before, pack_circus.SPLIT = pack_circus.SPLIT, SPLIT
            boxes = pack_circus.cut(cells, w, h)
            pack_circus.SPLIT = before
        self.pieces = [(Piece(spare, *map(int, b)), x + int(b[0]), y + int(b[1])) for b in boxes]


def arrange(batches):
    sheets = []
    for batch in batches:
        for piece in sorted((p for d in batch for p, _, _ in d.pieces), key=lambda p: -p.image.shape[0]):
            for sheet in sheets:
                at = sheet.find(piece)
                if at:
                    break
            else:
                sheets.append(Sheet(False))
                sheet, at = sheets[-1], (0, 0)
            sheet.place(piece, at, 0)
    return sheets


def build(out):
    if up_to_date(out):
        return print("mausoleum: hojas al dia")
    out.mkdir(parents=True, exist_ok=True)
    art = Art()
    drawings = {}

    def group(clips, batches):
        used = set()
        rows = []
        for batch in batches:
            rows.append([])
            for key in batch:
                for frame in clips.get(key, ()):
                    image, left, top = art.image(frame)
                    drawings[frame] = Drawing(*texels(image, left, top, 1, DENSITY), key in TURNED)
                    rows[-1].append(drawings[frame])
                used.add(key)
        assert used >= set(clips), set(clips) - used
        return rows

    def rays():
        s = art.ray
        with Image.open(ROOT / "assets/mausoleum_rays.png") as image:
            grid = image.convert("RGBA")
        for i in range(s["S"]):
            x, y = i % s["_COLUMNS"] * s["_STEP_X"], i // s["_COLUMNS"] * s["_STEP_Y"]
            cell = grid.crop((x, y, x + s["_W"], y + s["_H"]))
            drawings[len(art.frames) + i] = Drawing(*texels(cell, s["_X"], s["_Y"], s["_SCALE"], RAY_DENSITY), True)
        return [[drawings[len(art.frames) + i] for i in range(s["S"])]]

    fight = {k: r for k, r in art.clips.items() if k in FIGHT[0]}
    finale = {k: r for k, r in art.clips.items() if k not in FIGHT[0]}
    plan = {"FIGHT": lambda: group(fight, FIGHT), "FINALE": lambda: group(finale, FINALE), "RAYS": rays}
    plan |= {f"ISLE{i}": lambda i=i: group(art.isle(i), ISLE) for i in (1, 2, 3)}
    sheets, first, count = [], [], []
    for name in (*art.groups, "RAYS"):
        made = arrange(plan[name]())
        first.append(len(sheets))
        count.append(len(made))
        sheets += made
        print(f"  {name}: {len(made)} hojas, {sum(s.used for s in made) / len(made) / SIDE / SIDE:.0%} ocupado")
    for old in out.glob("mausoleum_nat_atlas_*.gu"):
        if int(old.stem.rsplit("_", 1)[1]) >= len(sheets):
            old.unlink()
    spot = {}
    for number, sheet in enumerate(sheets):
        encode(sheet.pixels(), (SIDE, SIDE), out / f"mausoleum_nat_atlas_{number}.gu")
        (out / f"mausoleum_nat_atlas_{number}.gu").touch()  # encode() no toca las iguales
        for piece, x, y in sheet.items:
            spot[id(piece)] = number, x + 1, y + 1
    begin, many, parts = [], [], b""
    for frame in range(len(art.frames) + art.ray["S"]):
        pieces = drawings[frame].pieces
        begin.append(len(parts) // 14)
        many.append(len(pieces))
        parts += b"".join(struct.pack("<Bx6h", *spot[id(p)], p.w, p.h, x, y) for p, x, y in pieces)
    data = struct.pack(f"<{len(begin)}H{len(many)}H", *begin, *many) + parts
    (out / "mausoleum_nat.tab").write_bytes(data)
    numbers = lambda values: "{" + ", ".join(map(str, values)) + "}"  # noqa: E731
    text = f"""#pragma once
#include "isle1_rooms_native_sheets.h"
// GENERADO por platforms/psp/pack_mausoleum.py. No editar a mano.
// Los tres mausoleos. Los trozos de la tabla estan en texeles: DENSITY dice cuantos son una unidad.
constexpr int MAUS_NAT_PAGES = {len(sheets)};
constexpr int MAUS_NAT_FRAMES = {len(begin)}; // los de MAUS_FRAMES y los {art.ray["S"]} de la luz de la ventana
constexpr unsigned MAUS_NAT_TAB_BYTES = {len(data)};
constexpr float MAUS_NAT_DENSITY = {DENSITY:.4f}f, MAUS_NAT_RAY_DENSITY = {RAY_DENSITY}f;
constexpr int MAUS_NAT_GROUP_RAYS = {len(art.groups)}; // detras de los de MausGroup
constexpr int MAUS_NAT_GROUP_FIRST[] = {numbers(first)};
constexpr int MAUS_NAT_GROUP_COUNT[] = {numbers(count)};
"""
    target = HERE / "mausoleum_native_sheets.h"
    if not target.is_file() or target.read_text(encoding="utf8") != text:
        target.write_text(text, encoding="utf8", newline="\n")
    print(f"mausoleum: {len(sheets)} hojas, {len(parts) // 14} trozos, tabla de {len(data)} bytes")


def up_to_date(out):
    header = HERE / "mausoleum_native_sheets.h"
    if not header.is_file():
        return False
    count = int(re.search(r"MAUS_NAT_PAGES = (\d+)", header.read_text(encoding="utf8"))[1])
    made = [out / f"mausoleum_nat_atlas_{i}.gu" for i in range(count)] + [out / "mausoleum_nat.tab"]
    sources = [*(ROOT / "assets").glob("mausoleum_atlas_*.qoi"), ROOT / "assets/mausoleum_rays.png", ROOT / "shared/mausoleum_atlas.h",
               Path(__file__), HERE / "pack_circus.py", HERE / "pack_clown.py"]
    return all(p.is_file() for p in made) and min(p.stat().st_mtime for p in made) > max(p.stat().st_mtime for p in sources)


if __name__ == "__main__":
    build(Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets")
