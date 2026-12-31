"""Hojas de la tienda de Porkrind para la PSP: un texel por pixel de la pantalla, en su sitio exacto.

    python platforms/psp/pack_shop.py [carpeta builds/psp/assets]

- Antes las hojas ya estaban a 3/8, pero cada dibujo se reducia desde su propia esquina y se colocaba en unidades: casi todos
  caian a medio pixel y el filtro los emborronaba. Aqui la rejilla de texeles va en el pivote (el centro de la pantalla, donde
  scene_shop.unity los pone todos) y la tabla lleva texeles enteros. A lo alto son 272/720, no 3/8: la medida de la pantalla.
- Las letras de la pizarra van dibujadas a su tamano real (STYLES). La letra comun guarda ~3 texeles por pixel y al encogerla
  perdia los trazos finos.
- El contador va ya a la escala de su CurrencyCanvas (1,21).
- Lo que no sale de la pantalla y lo que la tienda no dibuja no se guarda.
- Cada tanda tiene su paleta: el fondo, la madera, la tela desenfocada con las letras, los articulos y Porkrind.

Escribe shop_nat_atlas_N.gu, shop_nat.tab (uint16 principio[] y cuantos[], SpriteFrame trozos[] en texeles; lo lee
RoomTabState, en gu_assets.cpp) y shop_native_sheets.h.
"""
from pathlib import Path
import math
import re
import struct
import sys
import numpy as np
from PIL import Image, ImageDraw
from pack_clown import SIDE, encode, palette_of
import pack_circus
from pack_circus import CELL, Piece, Sheet

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
DX, DY = 480 / 1280, 272 / 720
DUST = 4      # alfa que ya no se ve
SOLID = 250   # desde aqui es opaco
SPLIT = 600   # texeles que tiene que ahorrar un corte
HUD = 1.21    # CurrencyCanvas.localScale
NUMBER = HUD * 74.8 / 73  # CurrencyNb_Image mide 74,8 y su dibujo 73
# (nombre, letra, tamano en unidades, refuerzo del trazo)
STYLES = [("NAME", "VOGUE_EXTRABOLD", 41.5, 1.10), ("SUB", "VOGUE_EXTRABOLD", 32.0, 1.15), ("DESC", "MEMPHIS_MEDIUM", 23.7, 1.45),
          ("HINT", "MEMPHIS_MEDIUM", 22.0, 1.50)]
BUTTONS = ("CROSS", "CIRCLE")
# Dibujos de shop_atlas que la tienda no usa.
UNUSED = re.compile(r"shop_coin_|.*_sold$|shop_charm_coffee_(dim|000\d)$|shop_shadow_[abc]_000[23]$")
SCENERY = {"shop-background": "BACK", "shop_table": "WOOD", "shop_table_chalkboard": "WOOD", "shop_drawer_left": "WOOD",
           "shop_drawer_right": "WOOD", "shop_chalk_coin": "WOOD", "shop_draped_fabric": "SOFT"}
ORDER = ("BACK", "WOOD", "SOFT", "ITEMS", "PIG")


def frames(header):
    text = (ROOT / "shared" / header).read_text(encoding="utf8")
    row = re.compile(r"\{ *(\d+), *(\d+), *(\d+), *(\d+), *(\d+), *(-?\d+), *(-?\d+) *\}, // (\S+)")
    return [(m[8], *map(int, m.groups()[:7])) for m in row.finditer(text)]


def glyphs(font):
    text = (ROOT / "shared/bitmap_fonts_data.h").read_text(encoding="utf8")
    body = re.search(rf"BMF_GLYPHS_{font}\[\] = \{{(.*?)\}};", text, re.S)[1]
    rows = [tuple(int(v) for v in m) for m in re.findall(r"\{ *\d+u, (\d+), (\d+), (\d+), (\d+), (-?\d+), (-?\d+),", body)]
    size, ascent = map(int, re.search(rf'"assets/fonts/bitmap_{font.lower()}\.png", (\d+), (\d+)', text).groups())
    return rows, size, ascent


def texels(image, left, top, scale=1.0, screen=False, method=Image.Resampling.LANCZOS):
    """(texeles, x, y) en la rejilla del pivote. `screen`: solo lo que cae dentro de la pantalla."""
    w, h = image.size
    kx, ky = DX * scale, DY * scale
    x0, y0, x1, y1 = math.floor(left * kx), math.floor(top * ky), math.ceil((left + w) * kx), math.ceil((top + h) * ky)
    if screen:
        x0, y0, x1, y1 = max(x0, -240), max(y0, -136), min(x1, 240), min(y1, 136)
    margin = 16
    paper = Image.new("RGBA", (w + 2 * margin, h + 2 * margin))
    paper.paste(image, (margin, margin))
    box = (x0 / kx - left + margin, y0 / ky - top + margin, x1 / kx - left + margin, y1 / ky - top + margin)
    return np.array(paper.resize((x1 - x0, y1 - y0), method, box=box)), x0, y0  # Pillow premultiplica aqui


class Drawing:
    def __init__(self, small, x, y, whole=False):
        h, w = small.shape[:2]
        alpha = small[..., 3]
        small[alpha < DUST] = 0
        alpha[alpha >= SOLID] = 255
        ink = alpha > 0
        self.pieces = []
        if not ink.any():
            return
        spare = np.pad(small, ((1, 1), (1, 1), (0, 0)), mode="edge")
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


def letters(font, size, boost):
    """Cada letra a su tamano en pantalla, desde la pluma y la linea base."""
    rows, em, ascent = glyphs(font)
    with Image.open(ROOT / f"assets/fonts/bitmap_{font.lower()}.png") as image:
        sheet = image.convert("RGBA")
    for x, y, w, h, left, top in rows:
        if not w or not h:
            yield Drawing(np.zeros((1, 1, 4), np.uint8), 0, 0)
            continue
        small, tx, ty = texels(sheet.crop((x, y, x + w, y + h)), left, top - ascent, size / em, method=Image.Resampling.BOX)
        alpha = small[..., 3] / 255
        small[..., 3] = np.minimum(255, 255 * alpha ** (1 / boost) + .5)  # los trazos de menos de un pixel no se pierden
        small[..., :3] = 255
        yield Drawing(small, tx, ty, True)


def button(kind):
    """Boton de la consola: circulo oscuro con borde claro. 15 pixeles, dibujado a 16 veces su tamano."""
    n, k = 15, 16
    big = Image.new("RGBA", (n * k, n * k))
    pen = ImageDraw.Draw(big)
    pen.ellipse((0, 0, n * k - 1, n * k - 1), fill=(236, 232, 222, 255))
    pen.ellipse((k, k, (n - 1) * k - 1, (n - 1) * k - 1), fill=(34, 32, 36, 255))
    if kind == "CROSS":
        for a, b in (((4.6, 4.6), (10.4, 10.4)), ((10.4, 4.6), (4.6, 10.4))):
            pen.line([(a[0] * k, a[1] * k), (b[0] * k, b[1] * k)], fill=(150, 184, 240, 255), width=int(1.5 * k))
    else:
        pen.ellipse((4 * k, 4 * k, 11 * k, 11 * k), outline=(240, 128, 118, 255), width=int(1.4 * k))
    return Drawing(np.array(big.resize((n, n), Image.Resampling.LANCZOS)), -(n // 2), -(n // 2), True)


def dithered(pixels, target):
    """El fondo es opaco: 256 colores suyos, con el error repartido (Floyd-Steinberg) para que los degradados no hagan escalones."""
    palette, _ = palette_of(pixels)
    solid = np.unique(palette[palette[:, 3] == 255], axis=0)[:255]
    colours = np.zeros((256, 4), np.uint8)
    colours[1:len(solid) + 1] = solid
    model = Image.new("P", (1, 1))
    model.putpalette(np.concatenate([solid[:, :3], np.repeat(solid[:1, :3], 256 - len(solid), 0)]).tobytes())
    ink = pixels[..., 3] > 0
    filled = pixels[..., :3].copy()
    index = np.asarray(Image.fromarray(filled).quantize(palette=model, dither=Image.Dither.FLOYDSTEINBERG)).astype(np.uint8)
    index = np.where(ink, np.minimum(index, len(solid) - 1) + 1, 0).astype(np.uint8)
    blocks = index.reshape(SIDE // 8, 8, SIDE // 16, 16).transpose(0, 2, 1, 3)
    target.write_bytes(struct.pack("<4s4H4x", b"GU01", SIDE, SIDE, SIDE, SIDE) + colours.tobytes() + blocks.tobytes())


def arrange(drawings):
    sheets = []
    for piece in sorted((p for d in drawings for p, _, _ in d.pieces), key=lambda p: (-p.image.shape[0], -p.image.shape[1])):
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
        return print("shop: hojas al dia")
    out.mkdir(parents=True, exist_ok=True)
    made, groups, pages = [], {k: [] for k in ORDER}, {}

    def add(drawing, group):
        made.append(drawing)
        groups[group].append(drawing)

    def crop(name, page, x, y, w, h):
        if (name, page) not in pages:
            with Image.open(ROOT / f"assets/{name}_{page}.png" if name == "shop_atlas" else ROOT / f"assets/{name}.png") as image:
                pages[name, page] = image.convert("RGBA")
        return pages[name, page].crop((x, y, x + w, y + h))

    shop, extra = frames("shop_atlas.h"), frames("shop_extra_atlas.h")
    for name, page, x, y, w, h, left, top in shop:
        if UNUSED.match(name):
            made.append(Drawing(np.zeros((1, 1, 4), np.uint8), 0, 0))
            continue
        still = name in SCENERY and name != "shop_drawer_left"  # la puerta izquierda corre
        group = SCENERY.get(name) or ("PIG" if name.startswith("pig_") else "WOOD" if name.startswith("shopkeep") else "ITEMS")
        add(Drawing(*texels(crop("shop_atlas", page, x, y, w, h), left, top, screen=still)), group)
    for name, page, x, y, w, h, left, top in extra:
        dust = "dust" in name
        scale = 1 if dust else HUD if "icon" in name else NUMBER
        add(Drawing(*texels(crop("shop_extra_atlas", page, x, y, w, h), left, top, scale)), "ITEMS" if dust else "SOFT")
    bases = []
    for _, font, size, boost in STYLES:
        bases.append(len(made))
        for letter in letters(font, size, boost):
            add(letter, "SOFT")
    first_button = len(made)
    for kind in BUTTONS:
        add(button(kind), "SOFT")

    sheets = []
    for group in ORDER:
        mine = arrange(groups[group])
        print(f"  {group}: {len(mine)} hojas, {sum(s.used for s in mine) / len(mine) / SIDE / SIDE:.0%} ocupado")
        sheets += [(s, group) for s in mine]
    for old in out.glob("shop_nat_atlas_*.gu"):
        if int(old.stem.rsplit("_", 1)[1]) >= len(sheets):
            old.unlink()
    spot = {}
    for number, (sheet, group) in enumerate(sheets):
        target = out / f"shop_nat_atlas_{number}.gu"
        if group == "BACK":
            dithered(sheet.pixels(), target)
        else:
            encode(sheet.pixels(), (SIDE, SIDE), target)
        target.touch()  # encode() no toca las iguales
        for piece, x, y in sheet.items:
            spot[id(piece)] = number, x + 1, y + 1
    begin, many, parts = [], [], b""
    for drawing in made:
        begin.append(len(parts) // 14)
        many.append(len(drawing.pieces))
        parts += b"".join(struct.pack("<Bx6h", *spot[id(p)], p.w, p.h, x, y) for p, x, y in drawing.pieces)
    data = struct.pack(f"<{len(begin)}H{len(many)}H", *begin, *many) + parts
    (out / "shop_nat.tab").write_bytes(data)
    styles = "\n".join(f"constexpr int SHOP_NAT_{name} = {base};\nconstexpr float SHOP_NAT_{name}_SIZE = {size}f;"
                       for (name, _, size, _), base in zip(STYLES, bases))
    text = f"""#pragma once
// GENERADO por platforms/psp/pack_shop.py. No editar a mano.
// La tienda de Porkrind. Los trozos de la tabla estan en pixeles de la pantalla, desde el pivote de cada dibujo.
constexpr int SHOP_NAT_PAGES = {len(sheets)};
constexpr int SHOP_NAT_FRAMES = {len(made)}; // SHOP_SPR_FRAMES, SHOP_EXTRA_FRAMES, las letras y los botones
constexpr unsigned SHOP_NAT_TAB_BYTES = {len(data)}u;
constexpr float SHOP_NAT_HUD = {HUD}f; // el contador ya va a esta escala
// Letras de la pizarra: el primer dibujo de cada estilo, en el orden de BMF_GLYPHS_*, desde la pluma y la linea base.
{styles}
constexpr int SHOP_NAT_CROSS = {first_button}, SHOP_NAT_CIRCLE = {first_button + 1};
"""
    target = HERE / "shop_native_sheets.h"
    if not target.is_file() or target.read_text(encoding="utf8") != text:
        target.write_text(text, encoding="utf8", newline="\n")
    print(f"shop: {len(sheets)} hojas, {len(parts) // 14} trozos, tabla de {len(data)} bytes")


def up_to_date(out):
    header = HERE / "shop_native_sheets.h"
    if not header.is_file():
        return False
    count = int(re.search(r"SHOP_NAT_PAGES = (\d+)", header.read_text(encoding="utf8"))[1])
    made = [out / f"shop_nat_atlas_{i}.gu" for i in range(count)] + [out / "shop_nat.tab"]
    sources = [*(ROOT / "assets").glob("shop_atlas_*.png"), ROOT / "assets/shop_extra_atlas.png", ROOT / "shared/shop_atlas.h",
               ROOT / "shared/shop_extra_atlas.h", ROOT / "shared/bitmap_fonts_data.h", ROOT / "assets/fonts/bitmap_vogue_extrabold.png",
               ROOT / "assets/fonts/bitmap_memphis_medium.png", Path(__file__), HERE / "pack_circus.py", HERE / "pack_clown.py"]
    return all(p.is_file() for p in made) and min(p.stat().st_mtime for p in made) > max(p.stat().st_mtime for p in sources)


if __name__ == "__main__":
    build(Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets")
