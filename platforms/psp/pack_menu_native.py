"""Titulo, menus y circulo negro a la resolucion de la consola (1 texel = 1 pixel de 480x272), en un solo archivo.

    python platforms/psp/pack_menu_native.py [carpeta builds/psp/assets]

- `ui_detail/nNNNNNNNN_K.gu`: recortes de menu_ui_official, slot_select_atlas y title_screen_atlas. Los cuadros del
  titulo se reducen ya en su sitio exacto de la pantalla. Las hojas de READY y RUN & GUN (`m8ca045ad_31..45`,
  pack_menu_detail.py) siguen igual: los bancos de los niveles las llevan por su nombre.
- `ui_detail/iris_nat.gu`: el circulo negro que cierra el titulo, en baldosas de 16x16 (`iris_tiles.h`). Solo guarda el
  borde: lo liso se pinta sin textura.
- `menu_ui.bnd`: todas las anteriores y las dos letras del titulo, comprimidas (formato de pack_hd_bank.py). Abrir cada
  hoja suelta cuesta ~70 ms de tarjeta a 333 MHz y ~140 ms a 99 MHz. Sin este archivo se usan las sueltas.
Tambien genera `menu_tiles.h`. Repetir si cambia el arte de los menus o el de las letras.
"""
from __future__ import annotations

from concurrent.futures import ProcessPoolExecutor
from pathlib import Path
import math
import re
import struct
import sys
import zlib

import numpy as np
from PIL import Image

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
SIDE = 512
SX, SY = 480 / 1280, 272 / 720  # sx y sy de gu_backend.cpp.
LIMIT = 131584                  # Mitad del bufer de lectura de gu_assets.cpp.
FONTS = ("vogue_extrabold", "vogue_bold")
OLD_FIRST = 31                  # Primera hoja de pack_menu_detail.py que se conserva.
BLOCK = 16


def atlas(header, name):
    text = (ROOT / "shared" / (header + "_atlas.h")).read_text(encoding="utf8").split(f" {name}[")[1].split("};")[0]
    for line in text.splitlines():
        if m := re.search(r"\{\s*(\d+),\s*(\d+),\s*(\d+),\s*(\d+),\s*(\d+),\s*(-?\d+),\s*(-?\d+)", line):
            yield (*map(int, m.groups()), line.split("//")[-1].strip())


class Art:
    """Hojas de PC, abiertas una sola vez."""
    def __init__(self):
        self.pages = {}

    def crop(self, name, x, y, w, h):
        if name not in self.pages:
            with Image.open(ROOT / "assets" / (name + ".png")) as image:
                self.pages[name] = image.convert("RGBA")
        page = self.pages[name]
        assert x + w <= page.width and y + h <= page.height, (name, x, y, w, h)
        return page.crop((x, y, x + w, y + h))


def shrink(crop, box, size):
    """Reduce `box` (en unidades del recorte, puede salirse) a `size` pixeles."""
    m = 8
    wide = Image.new("RGBA", (crop.width + 2 * m, crop.height + 2 * m))
    wide.paste(crop, (m, m))
    return wide.resize(size, Image.Resampling.LANCZOS, tuple(v + m for v in box))


def menu_pieces(art):
    """(grupo, clave de menu_tiles.h, imagen)."""
    for i, (page, x, y, w, h, ox, oy, label) in enumerate(atlas("title_menu", "MENU_UI_SPRITES")):
        if "CONTROLS_SHEET" in label:  # En PSP los controles se escriben con letras.
            continue
        zoom = 1.17 if i == 0 else 1   # La tarjeta de opciones es tambien la de los creditos, algo mayor.
        size = max(1, round(w * SX * zoom)), max(1, round(h * SY * zoom))
        # El menu de pausa y las opciones van juntos: en una pelea solo hace falta su hoja.
        group = 0 if re.search(r"PAUSE|OPT|VAL_|SLIDER|LANG", label) else 1
        yield group, ("title_menu/menu_ui_official", x, y, w, h, 0, 0, w, h), \
            shrink(art.crop("title_menu/menu_ui_official", x, y, w, h), (0, 0, w, h), size)
    for i, (page, x, y, w, h, ox, oy, label) in enumerate(atlas("title_menu", "SLOT_SPRITES")):
        name = f"title_menu/slot_select_atlas_{page}"
        left, right, zoom = 0, w, 1
        if w > 1300:  # La taza del fondo: se dibuja a 1,04 y se mece hasta 12 unidades; sobra lo que no llega a verse.
            zoom = 1.04
            left, right = max(0, math.floor(-ox - 652 / zoom)), min(w, math.ceil(-ox + 652 / zoom))
        size = max(1, round((right - left) * SX * zoom)), max(1, round(h * SY * zoom))
        assert size[0] <= 508, (label, size)
        yield 2, (name, x, y, w, h, left, 0, right, h), \
            shrink(art.crop(name, x, y, w, h), (left, 0, right, h), size)


def title_pieces(art):
    for i, (page, x, y, w, h, ox, oy, label) in enumerate(atlas("title_menu", "TITLE_SPRITES")):
        name = f"title_menu/title_screen_atlas_{page}"
        crop = art.crop(name, x, y, w, h)
        if i == 1:  # TITLE_SPR_BG: ocupa la pantalla exacta.
            yield 3, (name, x, y, w, h, 0, 0, w, h), crop.resize((480, 272), Image.Resampling.LANCZOS)
            continue
        x0, y0 = 640 + ox, (360 if i == 2 else 398) + oy  # draw_title_stage_bg
        a, b = max(0, math.floor(x0 * SX)), min(480, math.ceil((x0 + w) * SX))
        c, d = max(0, math.floor(y0 * SY)), min(272, math.ceil((y0 + h) * SY))
        box = a / SX - x0, c / SY - y0, b / SX - x0, d / SY - y0
        yield 3, (name, x, y, w, h, *(round(v) for v in box)), shrink(crop, box, (b - a, d - c))


def place(pieces):
    """Estantes de arriba abajo; cada grupo empieza hoja, salvo si cabe entero en la anterior."""
    sheets, spots = [], {}
    for group in sorted({g for g, _, _ in pieces}):
        first = len(sheets)
        shelves = []
        for k in sorted((k for k, p in enumerate(pieces) if p[0] == group),
                        key=lambda k: (-pieces[k][2].height, -pieces[k][2].width)):
            w, h = pieces[k][2].size
            shelf = next((s for s in shelves if s[2] >= h and s[3] + w + 2 <= SIDE), None)
            if not shelf:
                page = next((p for p in range(first, len(sheets)) if sheets[p] + h + 2 <= SIDE), None)
                if page is None:
                    page = len(sheets)
                    sheets.append(2)
                shelf = [page, sheets[page], h, 2]
                shelves.append(shelf)
                sheets[page] += h + 4
            spots[k] = shelf[0], shelf[3], shelf[1]
            shelf[3] += w + 4
    return len(sheets), spots


def quantize(pixels):
    from pack_clown import palette_of
    palette, indexed = palette_of(pixels)
    return palette.tobytes() + swizzle(indexed)


def swizzle(indexed):
    return indexed.reshape(SIDE // 8, 8, SIDE // 16, 16).transpose(0, 2, 1, 3).tobytes()


def write(target, data):
    if not target.is_file() or target.read_bytes() != data:
        tmp = target.with_suffix(".part")
        tmp.write_bytes(data)
        tmp.replace(target)


def iris(art):
    """El circulo negro: `rows` = (fila de 16 px, columna, cuantas, primera baldosa o -1-alfa)."""
    frames = [f for f in atlas("ui", "UI_FRAMES")][77:93]
    text = (ROOT / "shared" / "ui_atlas.h").read_text(encoding="utf8")
    assert re.search(r"\{\s*\"?[^{}]*\b77\s*,\s*17\b", text), "UI_ANIM_IRIS ya no empieza en 77"
    sheet = np.zeros((SIDE, SIDE), np.uint8)
    per, used, rows, starts = SIDE // BLOCK, 0, [], []
    for page, x, y, w, h, ox, oy, label in frames:
        starts.append(len(rows))
        assert (w, h) == (512, 288), label
        crop = np.asarray(art.crop(f"ui_atlas_{page}", x, y, w, h))
        assert not crop[crop[..., 3] > 0][:, :3].any(), label  # Todo es negro: la hoja solo guarda alfa.
        alpha = np.asarray(Image.fromarray(crop[..., 3]).resize((480, 272), Image.Resampling.LANCZOS)).copy()
        middle = int(alpha[130:142, 230:250].max())
        alpha[alpha >= 253] = 255
        alpha[np.abs(alpha.astype(int) - middle) <= 2] = middle  # El rizo del filtro no cuenta como borde.
        for r in range(272 // BLOCK):
            c = 0
            while c < 480 // BLOCK:
                cell = lambda k: alpha[r * BLOCK:(r + 1) * BLOCK, k * BLOCK:(k + 1) * BLOCK]
                flat = lambda k: int(cell(k)[0, 0]) if (cell(k) == cell(k)[0, 0]).all() else None
                n, value = 1, flat(c)
                if value is not None:
                    while c + n < 480 // BLOCK and flat(c + n) == value:
                        n += 1
                    if value:
                        rows.append((r, c, n, -1 - value))
                else:
                    while c + n < 480 // BLOCK and flat(c + n) is None and (used + n) % per:
                        n += 1
                    assert used + n <= per * per
                    rows.append((r, c, n, used))
                    for k in range(n):
                        v, u = divmod(used + k, per)
                        sheet[v * BLOCK:(v + 1) * BLOCK, u * BLOCK:(u + 1) * BLOCK] = cell(c + k)
                    used += n
                c += n
    starts.append(len(rows))
    print(f"iris: {used} baldosas, {len(rows)} tiras")
    palette = np.zeros((256, 4), np.uint8)
    palette[:, 3] = np.arange(256)
    lines = ["// Generado por pack_menu_native.py: circulo negro del titulo, 16 cuadros de 480x272.",
             "struct IrisRun { signed char row, column, count; short tile; }; // tile<0: liso, con alfa -1-tile",
             "static constexpr short iris_start[]={" + ",".join(map(str, starts)) + "};",
             "static const IrisRun iris_runs[]={"]
    lines += ["".join("{%d,%d,%d,%d}," % r for r in rows[i:i + 12]) for i in range(0, len(rows), 12)]
    return "\n".join(lines) + "\n};\n", palette.tobytes() + swizzle(sheet)


def pack(item):
    """Una hoja (paleta y texeles) para el banco."""
    import lz4.block
    from pack_bands import encode
    name, raw = item
    variants = encode((raw[:1024], lz4.block.compress(raw[1024:], store_size=False), SIDE, SIDE))
    fit = [c for c in variants if c > 1 and len(variants[c]) <= LIMIT]
    return variants[max(fit)] if fit else None


def build(out):
    from pack_bands import fnv
    out = Path(out)
    folder = out / "ui_detail"
    folder.mkdir(parents=True, exist_ok=True)
    art = Art()
    pieces = [*menu_pieces(art), *title_pieces(art)]
    count, spots = place(pieces)

    old = (HERE / "menu_tiles.h").read_text(encoding="ascii")
    old_first = int(m[1]) if (m := re.search(r"menu_native=(\d+)", old)) else OLD_FIRST
    names = re.findall(r'^"assets/(.+)\.gu",', old, re.M)
    keep = [tuple(map(int, line.strip("{},").split(","))) for line in old.splitlines() if re.match(r"\{\d", line)]
    keep = [(r[0], *r[1:9], r[9] - old_first + count, *r[10:]) for r in keep if r[9] >= old_first]
    rows = [(names.index(key[0]), *key[1:], page, x, y, *image.size)
            for k, (_, key, image) in enumerate(pieces) for page, x, y in [spots[k]]]
    assert len(keep) == 64 and all(-2048 < v < 4096 for r in rows + keep for v in r)
    table = "\n".join("{" + ",".join(map(str, r)) + "}," for r in sorted(rows + keep))

    canvas = [Image.new("RGBA", (SIDE, SIDE)) for _ in range(count)]
    for k, (_, _, image) in enumerate(pieces):
        page, x, y = spots[k]
        canvas[page].paste(image, (x, y))
    with ProcessPoolExecutor() as pool:
        raws = list(pool.map(quantize, [np.asarray(c) for c in canvas]))
    code, ring = iris(art)
    prefix = "n%08x_" % (zlib.crc32(table.encode() + b"".join(raws)) & 0xffffffff)
    head = struct.pack("<4s4H4x", b"GU01", SIDE, SIDE, SIDE, SIDE)
    sheets = [(f"ui_detail/{prefix}{k}.gu", raw) for k, raw in enumerate(raws)] + [("ui_detail/iris_nat.gu", ring)]
    for name, raw in sheets:
        write(out / name, head + raw)
    for font in FONTS:
        data = (out / f"fonts/full_{font}.gu").read_bytes()
        assert data[:12] == head[:12] and len(data) == 1040 + SIDE * SIDE, font
        sheets.append((f"fonts/full_{font}.gu", data[16:]))

    with ProcessPoolExecutor() as pool:
        blobs = list(pool.map(pack, sheets))
    entries, body = [], b""
    at = 8 + 12 * sum(b is not None for b in blobs)
    for (name, _), blob in zip(sheets, blobs):
        if blob is None:
            print("  suelta (no cabe en el bufer):", name)
            continue
        entries.append((fnv(f"assets/{name}".encode()), at + len(body), len(blob)))
        body += blob
    assert len({e[0] for e in entries}) == len(entries)
    write(out / "menu_ui.bnd", struct.pack("<4sI", b"HDB1", len(entries)) +
          b"".join(struct.pack("<3I", *e) for e in sorted(entries)) + body)
    print(f"menu_ui.bnd: {len(entries)} hojas, {len(body)} bytes, la mayor {max(e[2] for e in entries)}")

    text = "\n".join(["// Generado por pack_menu_native.py", "static const char* const ui_paths[]={",
                      *(f'"assets/{n}.gu",' for n in names), "};", "static const MenuTile ui_tiles[]={", table, "};",
                      f"static constexpr int menu_native={count},menu_pages={max(r[9] for r in keep) + 1};",
                      f"static constexpr int menu_old={OLD_FIRST};",
                      f'static const char menu_prefix[]="{prefix}",menu_old_prefix[]="m8ca045ad_";', ""])
    for name, data in (("menu_tiles.h", text), ("iris_tiles.h", code)):
        write(HERE / name, data.encode("ascii"))
    groups = {}
    for k, p in enumerate(pieces):
        groups.setdefault(p[0], set()).add(spots[k][0])
    print(prefix, {g: sorted(s) for g, s in groups.items()})


if __name__ == "__main__":
    build(sys.argv[1] if len(sys.argv) > 1 else ROOT / "builds/psp/assets")
