"""Menu de equipo y lista de jefes a la resolucion de la consola (1 texel = 1 pixel de 480x272).

    python platforms/psp/pack_equip_native.py [carpeta builds/psp/assets]

- `equip_card_nat_{ch,mm}.gu`: frente, reverso y lista de cada personaje, ya con su textura y su posicion en la pantalla,
  mas los anillos, casillas, palomitas, estrellas, pestanas y rotulos de la lista. Las dos hojas se cortan igual.
- `equip_icons_nat.gu`: iconos (frente a 80 unidades, reverso a 100 y el aviso de Super Art a 2,2 veces), cursor, brillo,
  marca de equipado y las letras.

Cada imagen se reduce una sola vez, desde el arte de PC y con su desfase exacto respecto al pixel. Las letras van a cada
tamano del menu, con dos dibujos por letra (en el pixel y medio pixel a la derecha): reducir full_*.gu al vuelo con el
filtro bilineal se comia los trazos finos. Tambien genera `equip_native_sheets.h`. Repetir si cambia
`assets/equip_atlas_0.png`, `assets/checklist_atlas_0.png`, sus cabeceras, las letras o las posiciones de equip_menu_data.h.
"""
from __future__ import annotations

from pathlib import Path
import math
import re
import struct
import sys

import numpy as np
from PIL import Image

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
sys.path.insert(0, str(HERE))
from pack_clown import palette_of
from pack_isle1_bg_native import swizzle

SIDE = 512
SX, SY = 480 / 1280, 272 / 720  # sx y sy de gu_backend.cpp.
SHADES = 16                     # Entradas de la paleta reservadas a las letras: blanco con esas opacidades.
SOURCES = [ROOT / p for p in ("assets/equip_atlas_0.png", "assets/checklist_atlas_0.png", "shared/equip_atlas.h",
                              "shared/checklist_atlas.h", "shared/equip_menu_data.h", "shared/bitmap_fonts_data.h",
                              "assets/fonts/bitmap_vogue_extrabold.png", "assets/fonts/bitmap_memphis_medium.png")]
SHEETS = ("equip_card_nat_ch.gu", "equip_card_nat_mm.gu", "equip_icons_nat.gu")
CAPS = "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
SOME = CAPS + CAPS.lower() + "0123456789 .,:;'!?-+&"
# Letra, tamano en unidades de la tarjeta (equip_menu_render.cpp) y signos.
FACES = [("VOGUE_EXTRABOLD", 34, CAPS + " .?-"), ("VOGUE_EXTRABOLD", 37, CAPS + " .?-"), ("VOGUE_EXTRABOLD", 28, SOME),
         ("MEMPHIS_MEDIUM", 50, CAPS + " -"), ("MEMPHIS_MEDIUM", 24, SOME), ("MEMPHIS_MEDIUM", 22, SOME)]


def text_of(path):
    return (ROOT / path).read_text(encoding="utf8")


def table(text, name):
    body = re.search(name + r"\[\w*\] = \{\n(.*?)\n\};", text, re.S)[1]
    return [tuple(int(v) for v in re.findall(r"-?\d+", row)) for row in re.findall(r"\{([^{}]*)\}", body)]


def enum(text, name):
    return {k: int(v) for k, v in re.findall(r"(\w+) = (\d+)", re.search(r"enum " + name + r" \{(.*?)\};", text, re.S)[1])}


def constant(text, name):
    return float(re.search(r"\b" + name + r" = (-?[\d.]+)f", text)[1])


class Piece:
    """Pixeles y su esquina respecto al pixel en que cae el centro de la imagen."""
    def __init__(self, image, dx, dy):
        self.image, self.dx, self.dy = image, dx, dy


def shrink(image, left, top, ux, uy, trim=True):
    """`image` con la esquina en (left, top) pixeles y ux, uy unidades por pixel de origen, sobre la rejilla de la pantalla."""
    kx, ky = ux * SX, uy * SY
    x0, y0 = math.floor(left), math.floor(top)
    x1, y1 = math.ceil(left + image.width * kx), math.ceil(top + image.height * ky)
    pad = 16
    wide = Image.new(image.mode, (image.width + 2 * pad, image.height + 2 * pad))
    wide.paste(image, (pad, pad))
    box = [pad + (v - o) / k for v, o, k in ((x0, left, kx), (y0, top, ky), (x1, left, kx), (y1, top, ky))]
    out = wide.resize((x1 - x0, y1 - y0), Image.Resampling.LANCZOS, box=box)
    if trim:
        alpha = np.asarray(out)[..., 3] if out.mode == "RGBA" else np.asarray(out)
        rows, cols = np.flatnonzero((alpha > 3).any(1)), np.flatnonzero((alpha > 3).any(0))
        assert len(rows), "imagen vacia"
        cut = int(cols[0]), int(rows[0]), int(cols[-1]) + 1, int(rows[-1]) + 1
        out, x0, y0 = out.crop(cut), x0 + cut[0], y0 + cut[1]
    return Piece(out, x0, y0)


def art():
    head, data, check = text_of("shared/equip_atlas.h"), text_of("shared/equip_menu_data.h"), text_of("shared/checklist_atlas.h")
    frames, rects = table(head, "EQUIP_FRAMES"), table(head, "EQUIP_RECTS")
    names, marks = enum(head, "EquipSprite"), enum(check, "ChkSpriteId")
    spots = table(check, "CHK_FRAMES")
    sheet = Image.open(ROOT / "assets/equip_atlas_0.png").convert("RGBA")
    list_sheet = Image.open(ROOT / "assets/checklist_atlas_0.png").convert("RGBA")
    # Centro de la tarjeta en pixeles de pantalla, ya arriba (equip_menu_render).
    home = (640 + constant(data, "EQUIP_PLAYERS_X")) * SX, (360 - constant(data, "EQUIP_PLAYERS_Y")) * SY

    def cut(i):
        page, x, y, w, h, ox, oy = frames[i]
        assert page == 0
        return sheet.crop((x, y, x + w, y + h)), ox, oy

    def fixed(image, lx, ly, trim=True):
        """Algo que siempre sale en el mismo sitio: (lx, ly) es su esquina respecto al centro de la tarjeta."""
        p = shrink(image, home[0] + lx * SX, home[1] + ly * SY, 1, 1, trim)
        return Piece(p.image, p.dx - round(home[0]), p.dy - round(home[1]))

    def card(*layers):
        canvas = Image.new("RGBA", (600, 672))
        for i, x, y in layers:
            image, ox, oy = cut(names[i])
            canvas.alpha_composite(image, (x + ox, y + oy))
        return fixed(canvas, -297.5, -334)

    back_noise = round(334 - constant(data, "EQUIP_BACK_NOISE_Y") - 81)
    cover = round(297.5 + 218 - 55.5), round(334 - 247.5 - 66.5)  # Mugman1POverlay (draw_front).
    cards = {}
    for hero in ("CH", "MM"):
        front = [(f"EQ_FRONT_{hero}", 0, 0)] + ([("EQ_FRONT_MM_1P", *cover)] if hero == "MM" else []) + [("EQ_FRONT_NOISE", 0, 0)]
        cards[hero] = {"FRONT": card(*front), "BACK": card((f"EQ_BACK_{hero}", 0, 0), (f"EQ_BACK_NOISE_{hero}", 0, back_noise))}
    shared = {"RING_6": card(("EQ_BACK_6", 0, 0)), "RING_SUPER": card(("EQ_BACK_SUPER", 0, 0))}

    checks = {}
    tabs = {"WORLD_1_LIGHT": -190, "WORLD_1_DARK": -190, "WORLD_2_DARK": -60, "WORLD_3_DARK": 60, "FINALE_LIGHT": 174}
    where = {"BG": (0, 0), "WORLD123_TOPPER": (-5, 79), **{k: (x, 129) for k, x in tabs.items()}}
    for name, i in marks.items():
        name = name.removeprefix("CHK_EQUIP_CHECKLIST_")
        if name == "TEXT_NOISE" or name.startswith("ARROW"):  # El dibujo no las usa.
            continue
        page, x, y, w, h, ox, oy = spots[i]
        image = list_sheet.crop((x, y, x + w, y + h))
        if name in where:
            lx, ly = where[name]
            p = fixed(image, lx + ox, -ly + oy)
            spot = home[0] + lx * SX, home[1] - ly * SY  # El dibujo redondea el centro: la esquina se cuenta desde ahi.
            assert all(abs(v % 1 - .5) > .02 for v in spot), name
            checks[i] = Piece(p.image, p.dx + round(home[0]) - math.floor(spot[0] + .5), p.dy + round(home[1]) - math.floor(spot[1] + .5))
        else:
            checks[i] = shrink(image, ox * SX, oy * SY, 1, 1)

    icons = {}

    def icon(kind, first, count, w, h=None, raw=None):
        for i in range(names[first], names[first] + count):
            image, ox, oy = cut(i)
            if raw:  # worldmap_draw_contract centra el recorte.
                icons[kind, i] = shrink(image, -image.width * raw * SX / 2, -image.height * raw * SY / 2, raw, raw)
                continue
            ux, uy = w / rects[i][0], (h or w) / rects[i][1]
            icons[kind, i] = shrink(image, (ox * ux - w / 2) * SX, (oy * uy - (h or w) / 2) * SY, ux, uy)

    small, large = constant(data, "EQUIP_FRONT_ICON_SIZE"), constant(data, "EQUIP_BACK_ICON_SIZE")
    sharp = 100 * constant(data, "EQUIP_BACK_CURSOR_SCALE")
    for kind, size, ring in ((0, small, 100), (1, large, sharp)):
        icon(kind, "EQ_SELECTOR", 3, ring)
        icon(kind, "EQ_SHEEN", 5, ring)
        icon(kind, "EQ_EMPTY", 1, size)
        icon(kind, "EQ_W_PEASHOT", 36 if kind else 18, size)
        icon(kind, "EQ_S_BEAM", 27, size)
    icon(0, "EQ_LIST", 4, small)
    mark = [float(v) for v in re.search(r"EQUIP_E_W = (\d+)\.0f \* ([\d.]+)f, EQUIP_E_H = (\d+)\.0f", data).groups()]
    icon(1, "EQ_EQUIP_E", 4, mark[0] * mark[1], mark[2] * mark[1])
    icon(2, "EQ_S_BEAM", 9, 0, raw=2.2)
    return cards, shared, checks, icons, names["EQ_FRAME_COUNT"], len(spots)


def letters():
    """[(avance, [en el pixel, medio pixel a la derecha])] por letra; las esquinas, desde la pluma y la linea base."""
    text = text_of("shared/bitmap_fonts_data.h")
    out = []
    for font, size, signs in FACES:
        body = re.search(r"BMF_GLYPHS_" + font + r"\[\] = \{(.*?)\};", text, re.S)[1]
        glyphs = {int(r[0]): r for r in (re.findall(r"-?[\d.]+", row) for row in re.findall(r"\{([^{}]*)\}", body))}
        real, ascent, _, tall = map(int, re.search(r'bitmap_' + font.lower() + r'\.png", (\d+), (\d+), (\d+), (\d+)', text).groups())
        k = size / real
        with Image.open(ROOT / f"assets/fonts/bitmap_{font.lower()}.png") as image:
            alpha = image.convert("RGBA").getchannel("A")
        face = {}
        for sign in sorted(set(signs)):
            if ord(sign) not in glyphs:
                continue
            _, x, y, w, h, ox, oy = (int(float(v)) for v in glyphs[ord(sign)][:7])
            both = [shrink(alpha.crop((x, y, x + w, y + h)), ox * k * SX + half, (oy - ascent) * k * SY, k, k)
                    for half in (0, .5)] if w and sign != " " else []
            if both:  # Las mismas filas en los dos dibujos.
                top, bottom = min(p.dy for p in both), max(p.dy + p.image.height for p in both)
                both = [Piece(p.image.crop((0, top - p.dy, p.image.width, bottom - p.dy)), p.dx, top) for p in both]
            face[sign] = float(glyphs[ord(sign)][7]) * k * SX, both
        out.append((font, size, face, ascent * k * .35, tall * k))
    return out


class Sheet:
    """Rectangulos maximos libres: cada pieza va al hueco en que mejor encaja, con un texel vacio a la derecha y debajo."""
    def __init__(self):
        self.free, self.at, self.area = [(1, 1, SIDE - 1, SIDE - 1)], {}, 0

    def put(self, key, w, h):
        w, h = w + 1, h + 1
        room = [(min(c - a - w, d - b - h), b, a) for a, b, c, d in self.free if c - a >= w and d - b >= h]
        assert room, f"no cabe {key}"
        _, y, x = min(room)
        split = []
        for a, b, c, d in self.free:
            if x >= c or y >= d or x + w <= a or y + h <= b:
                split.append((a, b, c, d))
                continue
            split += [r for r in ((a, b, x, d), (x + w, b, c, d), (a, b, c, y), (a, y + h, c, d)) if r[2] > r[0] and r[3] > r[1]]
        split = sorted(set(split))
        self.free = [r for r in split if not any(q != r and q[0] <= r[0] and q[1] <= r[1] and q[2] >= r[2] and q[3] >= r[3] for q in split)]
        self.at[key] = x, y
        self.area += w * h

    def used(self):
        return f"{100 * self.area / SIDE ** 2:.0f} %"


def write(path, colour, white=None):
    """`white`: opacidad de las letras. Se llevan 16 entradas de la paleta, las que menos usa el resto."""
    palette, indexed = palette_of(np.asarray(colour).copy())
    palette, indexed = np.array(palette, np.uint8), np.array(indexed, np.uint8)
    if white is not None:
        used = np.bincount(indexed.reshape(-1), minlength=256)
        spare = 1 + np.argsort(used[1:], kind="stable")[:SHADES]
        full = palette.astype(np.float32)
        full[:, :3] *= full[:, 3:] / 255
        others = np.setdiff1d(np.arange(256), spare)
        for i in spare:
            indexed[indexed == i] = others[((full[others] - full[i]) ** 2).sum(1).argmin()]
        levels = np.round(np.linspace(255 / SHADES, 255, SHADES)).astype(np.int32)
        palette[spare] = [(255, 255, 255, v) for v in levels]
        steps = np.concatenate([[0], levels])
        near = np.abs(white.astype(np.int32)[..., None] - steps).argmin(-1)
        assert not (np.asarray(colour)[..., 3][near > 0]).any()
        indexed[near > 0] = spare[near[near > 0] - 1]
    raw = struct.pack("<4s4H4x", b"GU01", SIDE, SIDE, SIDE, SIDE) + palette.tobytes() + swizzle(indexed)
    if not path.is_file() or path.read_bytes() != raw:
        part = path.with_suffix(".part")
        part.write_bytes(raw)
        part.replace(path)
    path.touch()
    shown = palette[indexed].astype(np.float32)
    want = np.asarray(colour).astype(np.float32)
    gap = np.abs(shown[..., :3] * shown[..., 3:] - want[..., :3] * want[..., 3:]).max(-1) / 255
    ink = want[..., 3] > 0
    print(f"{path.name}: error de color medio {gap[ink].mean():.2f}, percentil 99 {np.percentile(gap[ink], 99):.1f}")


def paste(sheet, pieces):
    page = Image.new("RGBA", (SIDE, SIDE))
    for key, p in pieces:
        page.paste(p.image, sheet.at[key])
    return page


def build(out: Path) -> None:
    header = HERE / "equip_native_sheets.h"
    outputs = [header, *(out / n for n in SHEETS)]
    if all(p.is_file() for p in outputs) and min(p.stat().st_mtime for p in outputs) > max(
            p.stat().st_mtime for p in (*SOURCES, Path(__file__))):
        print("equip_nat: hojas al dia")
        return
    out.mkdir(parents=True, exist_ok=True)
    cards, shared, checks, icons, frame_count, check_count = art()
    faces = letters()

    # Las dos tarjetas comparten recortes: cada hueco mide lo de la pieza mas grande.
    board = Sheet()
    bits = [(("shared", k), p) for k, p in shared.items()] + [(("check", i), p) for i, p in checks.items()]
    slots = [(("card", k), *(max(cards[h][k].image.size[a] for h in cards) for a in (0, 1))) for k in ("FRONT", "BACK")]
    for key, w, h in sorted(slots + [(k, *p.image.size) for k, p in bits], key=lambda e: (-e[2], -e[1])):
        board.put(key, w, h)
    for hero, name in (("CH", SHEETS[0]), ("MM", SHEETS[1])):
        write(out / name, paste(board, [(("card", k), p) for k, p in cards[hero].items()] + bits))

    pad = Sheet()
    glyphs = [((f, sign, n), p) for f, (_, _, face, *_) in enumerate(faces) for sign, (_, both) in face.items() for n, p in enumerate(both)]
    for key, p in sorted([*icons.items(), *glyphs], key=lambda e: (-e[1].image.height, -e[1].image.width)):
        pad.put(key, *p.image.size)
    white = np.zeros((SIDE, SIDE), np.uint8)
    for key, p in glyphs:
        x, y = pad.at[key]
        white[y:y + p.image.height, x:x + p.image.width] = np.asarray(p.image)
    write(out / SHEETS[2], paste(pad, icons.items()), white)
    print(f"ocupado: tarjetas {board.used()}, iconos {pad.used()}; {len(icons)} iconos, {len(glyphs)} dibujos de letra")

    def row(sheet, key, p):
        x, y = sheet.at[key]
        return f"{{{x},{y},{p.image.width},{p.image.height},{p.dx},{p.dy}}}"

    order = [i for i in range(frame_count) if any((k, i) in icons for k in range(3))]
    lines = ["#pragma once", "#include <cstdint>",
             "// Auto-generado por platforms/psp/pack_equip_native.py. Texeles = pixeles de 480x272; dx, dy: esquina desde el pixel del",
             "// centro de la imagen (las letras, desde la pluma y la linea base).",
             "struct EquipPiece { uint16_t u, v; uint8_t w, h; int16_t dx, dy; };",
             "// [personaje][frente, reverso]",
             "static const EquipPiece EQUIP_NAT_CARD[2][2] = {"]
    for hero in ("CH", "MM"):
        lines.append("    {" + ", ".join(row(board, ("card", k), cards[hero][k]) for k in ("FRONT", "BACK")) + "},")
    lines += ["};", "// Anillos de seis iconos y de los tres Super Arts.",
              "static const EquipPiece EQUIP_NAT_RING[2] = {" + ", ".join(row(board, ("shared", k), p) for k, p in shared.items()) + "};",
              f"static const EquipPiece EQUIP_NAT_CHECK[{check_count}] = {{ // ChkSpriteId; w = 0: no se usa."]
    lines += [f"    {row(board, ('check', i), checks[i]) if i in checks else '{}'}," for i in range(check_count)]
    lines += ["};", f"constexpr int EQUIP_NAT_FIRST = {order[0]}, EQUIP_NAT_ICONS = {order[-1] - order[0] + 1};",
              "// [frente, reverso][EquipSprite - EQUIP_NAT_FIRST]; w = 0: no se usa.",
              "static const EquipPiece EQUIP_NAT_ICON[2][EQUIP_NAT_ICONS] = {"]
    for kind in (0, 1):
        lines.append("    {")
        lines += [f"        {row(pad, (kind, i), icons[kind, i]) if (kind, i) in icons else '{}'}," for i in range(order[0], order[-1] + 1)]
        lines.append("    },")
    big = sorted(i for k, i in icons if k == 2)
    lines += ["};", f"constexpr int EQUIP_NAT_SUPER_FIRST = {big[0]}; // El aviso de Super Art conseguida.",
              f"static const EquipPiece EQUIP_NAT_SUPER[{len(big)}] = {{",
              *[f"    {row(pad, (2, i), icons[2, i])}," for i in big], "};",
              "// Dos dibujos: [0] en el pixel, [1] medio pixel a la derecha. advance: pixeles.",
              "struct EquipGlyph { float advance; uint16_t u[2], v[2]; uint8_t w[2]; int8_t dx[2]; uint8_t h; int8_t dy; char sign; };",
              "// BitmapFontId, tamano, signos, linea base desde el centro y alto de linea (unidades)",
              "struct EquipFace { uint8_t font, size, count; float base, line; const EquipGlyph* glyphs; };"]
    for f, (font, size, face, *_) in enumerate(faces):
        lines.append(f"static const EquipGlyph EQUIP_NAT_FACE_{f}[] = {{ // {font} {size}")
        for sign, (advance, both) in face.items():
            quoted = "'\\''" if sign == "'" else f"'{sign}'"
            if not both:
                lines.append(f"    {{{advance:.4f}f, {{}}, {{}}, {{}}, {{}}, 0, 0, {quoted}}},")
                continue
            a, b = both
            assert a.dy == b.dy and a.image.height == b.image.height
            pair = lambda x, y: f"{{{x},{y}}}"
            spots = [pad.at[f, sign, n] for n in (0, 1)]
            lines.append(f"    {{{advance:.4f}f, {pair(spots[0][0], spots[1][0])}, {pair(spots[0][1], spots[1][1])}, "
                         f"{pair(a.image.width, b.image.width)}, {pair(a.dx, b.dx)}, {a.image.height}, {a.dy}, {quoted}}},")
        lines.append("};")
    lines += ["static const EquipFace EQUIP_NAT_FACES[] = {",
              *[f"    {{BMF_{font}, {size}, {len(face)}, {base:.4f}f, {tall:.4f}f, EQUIP_NAT_FACE_{f}}}," for f, (font, size, face, base, tall) in enumerate(faces)], "};"]
    text = "\n".join(lines) + "\n"
    if not header.is_file() or header.read_text(encoding="utf8") != text:
        header.write_text(text, encoding="utf8", newline="\n")
    header.touch()


if __name__ == "__main__":
    build(Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets")
