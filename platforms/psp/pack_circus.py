"""Funfair Fever's sheets for the PSP: assets/circus_atlas_*.qoi repacked at the size of the console's screen.

    python platforms/psp/pack_circus.py [assets folder of the console]

The level is seen at zoom 0.811, so one texel per pixel is 0.811 * 3/8 texels per unit of the scene. Every drawing is
reduced to that, trimmed, and:

- Scenery loses the rows that the camera never reaches (its height only depends on how far it has gone).
- What does not fit in a sheet is cut into pieces that overlap by their real neighbours, so no seam shows.
- The sky and what is out of focus (the closest foreground, the shadows of the tents) are stored at half size, on sheets
  of their own: their soft gradients need the 256 colours of a palette.

The level is 27000 units long and its sheets do not fit in memory at once. It is divided into zones of 512 units of the
camera; each sheet says in which ones it is used (`sheet_zones`) and drawings of the same place share a sheet, so that
circus_stage.h can bring them before they appear.

Writes circus_atlas_N.gu, circus_sheets.h and circus.tab (the long tables, in memory only during the level).
"""
from pathlib import Path
import math
import re
import struct
import sys
import numpy as np
from PIL import Image
from pack_clown import SIDE, INK, encode

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
# pack_mountain.py reuses this module with its own values.
LEVEL, TITLE = "circus", "Funfair Fever"
ZOOM = .811
FULL = ZOOM * 3 / 8     # texels per unit
ZONE, FIRST = 512, -512  # camera_x of the first zone
ZONES = 56
LEFT, RIGHT = -86.0, 27157.0
SHAKE = 14              # CupheadLevelCamera.Shake(10) and a margin
HALF_W, HALF_H = 640 / ZOOM, 360 / ZOOM
CELL = 4                # texels; pieces are cut on this grid
SPLIT = 3500            # texels that a cut has to save
SOFT = ("lv_2-1_sky", "lv2-1_fg_near", "lv2-1_pit_tent_tent_shadow", "lv2-1_tramp_tent_tent_shadow")

# Where the camera is when each actor can be on screen (core/src/levels/circus/enemies/*.rs), half a screen included.
VIEW = 900
EVERY = [(LEFT, RIGHT)]


def around(*places, reach=VIEW):
    return [(a - reach, b + reach) for a, b in (p if isinstance(p, tuple) else (p, p) for p in places)]


MAGICIANS = around((-166, 1803), (6543, 8274), (15001, 15939), (16997, 18689))
RUNNERS = around((7900, 9900), (16800, 18450), reach=1700)  # their loose balls roll away
DUNKS = around((11180, 14744))
ACTORS = {
    "Trampoline": around((2299, 6299)), "Bell": around(9979, 16740, 18500), "Runner": RUNNERS, "Ball": RUNNERS,
    "Magician": MAGICIANS, "MagicShot": MAGICIANS, "Balloon": around((-400, 3400)), "BalloonShot": around((-400, 3400)),
    "Dunk": DUNKS, "Rope": around(12611, 14043), "PoleBot": around(12611, 14043),
    "Cannon": around(15185), "CannonShot": [(10800, 16400)], "Arcade": around((18500, 19661)),
    "Pretzel": around((21175, 25100)), "Hotdog": around(26627), "HotdogShot": [(24800, RIGHT)], "HotdogSpark": around(26627),
    "Coin": around(4388, 8721, 13458, 17168, 23100), "SmallBang": MAGICIANS + RUNNERS + around((21175, 25100)),
    "BigBang": around((18500, 19661)), "BossBang": around(15185, 19461, 26627),
}
ACTORS["SmallZap"] = ACTORS["SmallStars"] = ACTORS["SmallBang"]
ACTORS["BigZap"] = ACTORS["BigStars"] = ACTORS["BigBang"]


class Scene:
    """The tables of shared/<level>_atlas.h."""

    def __init__(self):
        self.text = (ROOT / f"shared/{LEVEL}_atlas.h").read_text(encoding="utf8")
        self.sprites = [(*map(int, r[:5]), *map(float, r[5:])) for r in self.rows("sprites")]
        self.names = [m[1] for m in re.finditer(r"// (.*)", self.block("sprites"))]
        self.keys = [(float(t), int(s), float(x), float(y)) for t, s, x, y in self.rows("keys")]
        self.tracks = [(int(a), int(n), int(o), int(l), float(x), float(y)) for a, n, o, l, x, y in self.rows("tracks")]
        self.clips = [(float(a), float(b), c == "true", int(n), int(f)) for a, b, c, n, f in self.rows("clips")]
        self.decor = [tuple(v == "true" if v in ("true", "false") else float(v) for v in r) for r in self.rows("decor")]
        self.clip_names = re.findall(r"^    (\w+) = \d+,$", self.text.split("enum ClipId")[1].split("};")[0], re.M)
        path = (ROOT / f"core/src/levels/{LEVEL}/scene_gen.rs").read_text(encoding="utf8").split("CAMERA_PATH")[1].split("];")[0]
        self.path = [(float(a), float(b)) for a, b in re.findall(r"\(([-\d.]+), ([-\d.]+)\)", path)]
        self.mugshot = int(re.search(r"mugshot = (\d+)", self.text)[1])
        self.pages = {}
        assert len(self.names) == len(self.sprites) and len(self.clip_names) == len(self.clips)

    def block(self, name):
        return re.search(rf" {name}\[\] = \{{\n(.*?)\n\}};", self.text, re.S)[1]

    def rows(self, name):
        for line in self.block(name).splitlines():
            yield [v.strip().removesuffix("f") if v.strip() != "false" else "false"
                   for v in line[line.index("{") + 1:line.index("}")].split(",")]

    def page(self, number):
        if number not in self.pages:
            self.pages[number] = read_qoi(ROOT / "assets" / f"{LEVEL}_atlas_{number}.qoi")
        return self.pages[number]

    def height(self, x):
        return float(np.interp(x, [p[0] for p in self.path], [p[1] for p in self.path]))


def read_qoi(path):
    with Image.open(path) as image:
        return image.convert("RGBA")


def zones(spans):
    mask = 0
    for a, b in spans:
        first, last = (max(0, min(ZONES - 1, math.floor((x - FIRST) / ZONE))) for x in (a, b))
        mask |= (1 << (last + 1)) - (1 << first)
    return mask


class Use:
    """How a sprite is seen: the largest scale, the zones, and which of its rows (from the pivot, up)."""

    def __init__(self):
        self.scale, self.zones, self.low, self.high, self.turned = 0, 0, math.inf, -math.inf, False
        self.scenery = False

    def add(self, scale, mask, low=-math.inf, high=math.inf):
        self.scale = max(self.scale, scale)
        self.zones |= mask
        self.low, self.high = min(self.low, low), max(self.high, high)


def uses(scene):
    found = {}
    for spr, x, y, speed, speed_y, sx, sy, rot, r, g, b, a, order, layer, mover, masked, lo, hi in scene.decor:
        use = found.setdefault(int(spr), Use())
        use.scenery = True
        size = max(abs(sx), abs(sy))
        if mover >= 0:  # The letters of the sign: every platform goes with its own neighbourhood.
            at = MOVERS[int(mover)]
            use.add(size, zones(around(at)))
            continue
        a, b = max(lo, LEFT), min(hi, RIGHT)
        if a > b:
            continue
        if rot:
            use.add(size, zones([(a, b)]))
            use.turned = True
            continue
        low, high = math.inf, -math.inf
        for cx in np.linspace(a, b, 200):
            cy = scene.height(cx)
            middle = cy - (y + cy * speed_y)
            ends = sorted((v / sy for v in (middle - HALF_H - SHAKE, middle + HALF_H + SHAKE)))
            low, high = min(low, ends[0]), max(high, ends[1])
        use.add(size, zones([(a, b)]), low, high)
    for name, (_, _, _, count, first) in zip(scene.clip_names, scene.clips):
        actor = name.split("_")[0]
        actor = actor.removesuffix("Smoke").removesuffix("Speedlines").removesuffix("Shapes").removesuffix("Puffs")
        actor = actor.removesuffix("Rotate").removesuffix("Splash").removesuffix("Pole").removesuffix("Platform")
        if actor == "DunkSpark":
            actor = "Dunk"
        if actor in ("ArcadeShot", "ArcadeIntro"):
            actor = "Arcade"
        big = {"Arcade": .9, "Coin": 1.2}.get(actor, 1)
        for start, n, _, _, sx, sy in scene.tracks[first:first + count]:
            for _, spr, _, _ in scene.keys[start:start + n]:
                if spr >= 0:
                    found.setdefault(spr, Use()).add(big * max(abs(sx), abs(sy)), zones(ACTORS[actor]))
    # The card of a defeat, which can come anywhere.
    found.setdefault(scene.mugshot, Use()).add(1, 1 << (ZONES - 1))
    return found


MOVERS = []


class Piece:
    def __init__(self, texels, x, y, w, h):
        self.image = texels[y:y + h + 2, x:x + w + 2]  # with a spare texel around: its neighbours
        self.x, self.y, self.w, self.h = x, y, w, h


def cut(mask, w, h):
    """Rectangles, in texels, that hold the ink. Cuts while it saves SPLIT texels, and always what is too big."""
    limit = (SIDE - 2) // CELL

    def box(x0, y0, x1, y1):
        part = mask[y0:y1, x0:x1]
        rows, cols = np.flatnonzero(part.any(1)), np.flatnonzero(part.any(0))
        return (x0 + cols[0], y0 + rows[0], x0 + cols[-1] + 1, y0 + rows[-1] + 1) if len(rows) else None

    def cost(b):
        if not b:
            return 0
        big = (b[2] - b[0] - 1) // limit + (b[3] - b[1] - 1) // limit
        return ((b[2] - b[0]) * CELL + 2) * ((b[3] - b[1]) * CELL + 2) + big * 10**7

    def halves(b):
        best = cost(b) - SPLIT, None
        for x in range(b[0] + 1, b[2]):
            two = box(b[0], b[1], x, b[3]), box(x, b[1], b[2], b[3])
            if b[2] - b[0] > limit and x - b[0] > limit:
                continue
            best = min(best, (cost(two[0]) + cost(two[1]), two), key=lambda e: e[0])
        for y in range(b[1] + 1, b[3]):
            two = box(b[0], b[1], b[2], y), box(b[0], y, b[2], b[3])
            if b[3] - b[1] > limit and y - b[1] > limit:
                continue
            best = min(best, (cost(two[0]) + cost(two[1]), two), key=lambda e: e[0])
        if best[1] is None:
            return [b]
        return [p for half in best[1] if half for p in halves(half)]

    whole = box(0, 0, mask.shape[1], mask.shape[0])
    return [(a * CELL, b * CELL, min(c * CELL, w) - a * CELL, min(d * CELL, h) - b * CELL) for a, b, c, d in halves(whole)] if whole else []


FIRM = 255  # scenery from this alpha on is opaque, so that what it hides is not painted (occlusion.h)


class Drawing:
    """A sprite reduced to the texels of the console, and its pieces."""

    def __init__(self, scene, number, use):
        page, x, y, w, h, left, top, unit = scene.sprites[number]
        name = scene.names[number]
        image = scene.page(page).crop((x, y, x + w, y + h))
        density = FULL * use.scale / (2 if name.startswith(SOFT) else 1)
        if number == scene.mugshot:
            density = 3 / 8 / unit
        # What the camera sees of it.
        rows0, rows1 = 0, h
        if use.scenery and not use.turned and math.isfinite(use.low) and math.isfinite(use.high):
            rows0 = max(0, math.floor((top - use.high) / unit) - 2)
            rows1 = min(h, math.ceil((top - use.low) / unit) + 2)
            if rows1 - rows0 < 2:
                rows0, rows1 = 0, 0
        self.pieces = []
        if rows1 <= rows0:
            return
        if (rows0, rows1) != (0, h):
            image, top, h = image.crop((0, rows0, w, rows1)), top - rows0 * unit, rows1 - rows0
        ink = np.asarray(image.getchannel("A")) >= INK
        if not ink.any():
            return
        tw, th = max(1, round(w * unit * density)), max(1, round(h * unit * density))
        self.left, self.top = left, top
        self.ux, self.uy = w * unit / tw, h * unit / th
        small = np.array(image.resize((tw, th), Image.Resampling.LANCZOS))  # Pillow premultiplies here
        if use.scenery:
            alpha = small[..., 3].astype(int) * 255 // FIRM
            small[..., 3] = np.minimum(alpha, 255)
        # Scenery that reaches its border goes on with the same colour instead of fading out.
        texels = np.pad(small, ((1, 1), (1, 1), (0, 0)), mode="edge" if use.scenery else "constant")
        cells = np.zeros((-(-th // CELL), -(-tw // CELL)), bool)
        ys, xs = np.nonzero(small[..., 3] >= 4)
        cells[ys // CELL, xs // CELL] = True
        self.pieces = [Piece(texels, *b) for b in cut(cells, tw, th)]


class Sheet:
    """Skyline packer; every piece brings its own spare texels."""

    def __init__(self, soft):
        self.sky, self.items, self.zones, self.used, self.soft = np.zeros(SIDE, int), [], 0, 0, soft

    def find(self, piece):
        h, w = piece.image.shape[:2]
        if w > SIDE or h > SIDE or self.used + w * h > SIDE * SIDE:
            return None
        tops = np.lib.stride_tricks.sliding_window_view(self.sky, w).max(1)
        x = int(tops.argmin())
        return (x, int(tops[x])) if tops[x] + h <= SIDE else None

    def place(self, piece, at, mask):
        x, y = at
        h, w = piece.image.shape[:2]
        self.sky[x:x + w] = y + h
        self.items.append((piece, x, y))
        self.used += w * h
        self.zones |= mask

    def pixels(self):
        sheet = np.zeros((SIDE, SIDE, 4), np.uint8)
        for piece, x, y in self.items:
            h, w = piece.image.shape[:2]
            sheet[y:y + h, x:x + w] = piece.image
        return sheet


def bits(mask):
    return bin(mask).count("1")


def arrange(scene, found, drawings):
    """Sheets for all the pieces. Neighbours in the level go together; the frames of a clip too."""
    order = {}
    for i, name in enumerate(scene.clip_names):
        for start, n, *_ in scene.tracks[scene.clips[i][4]:scene.clips[i][4] + scene.clips[i][3]]:
            for key in scene.keys[start:start + n]:
                order.setdefault(key[1], (1, i))
    groups = {}
    for number, drawing in drawings.items():
        groups.setdefault((order.get(number, (0, 0)), found[number].zones, scene.names[number].startswith(SOFT)), []).append(number)
    sheets = []
    # First what is always on screen, then from left to right.
    for (_, mask, soft), numbers in sorted(groups.items(), key=lambda g: (-(bits(g[0][1]) > ZONES * .6), g[0][1] & -g[0][1], g[0])):
        items = sorted((p for n in numbers for p in drawings[n].pieces), key=lambda p: -p.image.shape[0])
        for piece in items:
            area = piece.image.shape[0] * piece.image.shape[1]
            best = None
            for sheet in sheets:
                if sheet.soft != soft:
                    continue
                # Texels that would be in memory in zones where they are not used.
                waste = bits(sheet.zones & ~mask) * area + bits(mask & ~sheet.zones) * max(sheet.used, SIDE * SIDE // 3)
                if waste > WASTE * SIDE * SIDE or best and waste >= best[0]:
                    continue
                at = sheet.find(piece)
                if at:
                    best = waste, sheet, at
            if best is None:
                sheets.append(Sheet(soft))
                best = 0, sheets[-1], (0, 0)
            best[1].place(piece, best[2], mask)
    return sheets


WASTE = 6


def table(kind, rows, form):
    return kind, b"".join(struct.pack(form, *r) for r in rows)


# How each row of `decor` travels in the .tab, and what the header says of it.
DECOR = ("struct Decor { uint16_t spr; float x, y, speed, speed_y, sx, sy, rot; uint8_t r, g, b, a; int16_t order; uint8_t layer; "
         "int8_t mover; bool masked; float lo, hi; };")
DECOR_FORM, DECOR_BYTES = "<H2x7f4BhBb?3x2f", 52


def decor_row(d, begin):
    return begin, *d[1:8], *map(int, d[8:15]), d[15], *d[16:18]


def places(text):
    """The short tables of the level, which go in the header."""
    return "".join(re.search(rf"static constexpr float {n}\[\]\[\d\] = .*?;\n", text)[0].replace("static constexpr", "inline constexpr")
                   for n in ("dunk_at", "rope_at", "coin_at", "windows"))


def build(out, uses=uses):
    scene = Scene()
    movers = (ROOT / f"core/src/levels/{LEVEL}/scene_gen.rs").read_text(encoding="utf8")
    MOVERS[:] = [float(x) for x in re.findall(r"Mover \{ ox: ([-\d.]+)", movers)]
    if up_to_date(out):
        return print(f"{LEVEL}: hojas al dia")
    out.mkdir(parents=True, exist_ok=True)
    found = uses(scene)
    drawings = {n: Drawing(scene, n, use) for n, use in sorted(found.items())}
    sheets = arrange(scene, found, drawings)
    for old in out.glob(f"{LEVEL}_atlas_*.gu"):
        if int(old.stem.rsplit("_", 1)[1]) >= len(sheets):
            old.unlink()
    spot = {}
    for number, sheet in enumerate(sheets):
        encode(sheet.pixels(), (SIDE, SIDE), out / f"{LEVEL}_atlas_{number}.gu")
        for piece, x, y in sheet.items:
            spot[id(piece)] = number, x + 1, y + 1
    images, begins = [(0, 0, 0, 0, 0, 0, 0., 0., 1., 1.)], {}  # 0: nothing to draw
    for number, d in drawings.items():
        begins[number] = len(images) if d.pieces else 0
        for i, p in enumerate(d.pieces):
            page, u, v = spot[id(p)]
            images.append((page, int(i + 1 < len(d.pieces)), u, v, p.w, p.h, d.left + p.x * d.ux, d.top - p.y * d.uy, d.ux, d.uy))
    data, lines = b"", []
    for name, (kind, packed) in {
        "sprites": table("Image", images, "<BB4h2x4f"),
        "keys": table("Key", [(t, begins[s] if s >= 0 else -1, x, y) for t, s, x, y in scene.keys], "<fh2x2f"),
        "tracks": table("Track", [(a, n, o, l, x, y) for a, n, o, l, x, y in scene.tracks], "<HHhBx2f"),
        "decor": table("Decor", [decor_row(d, begins[int(d[0])]) for d in scene.decor], DECOR_FORM),
    }.items():
        lines.append((kind, name, len(data)))
        data += packed
    (out / f"{LEVEL}.tab").write_bytes(data)
    text = scene.text
    enum = text[text.index("enum ClipId"):text.index("static constexpr Clip clips[]")].replace("constexpr uint16_t", "constexpr uint16_t")
    clips = "inline constexpr Clip clips[] = {\n" + scene.block("clips") + "\n};\n"
    front = re.search(r"decor_front = (\d+)", text)[1]
    body = f"""#pragma once
#include <cstdint>
// GENERADO por platforms/psp/pack_{LEVEL}.py. No editar a mano.
// {TITLE} en PSP: lo mismo que shared/{LEVEL}_atlas.h, con sus hojas a la medida de la pantalla. Las tablas largas
// se leen de assets/{LEVEL}.tab.
namespace {LEVEL}_art
{{
constexpr int pages = {len(sheets)};
// Un trozo: rectangulo en texeles, esquina respecto al pivote y unidades por texel. `more`: le sigue otro del mismo dibujo.
struct Image {{ uint8_t page, more; int16_t x, y, w, h; float left, top, ux, uy; }};
struct Key {{ float t; int16_t spr; float x, y; }};
struct Track {{ uint16_t first, count; int16_t order; uint8_t layer; float sx, sy; }};
struct Clip {{ float len, end; bool loop; uint8_t tracks; uint16_t first; }};
{DECOR}
static_assert(sizeof(Image) == 28 && sizeof(Key) == 16 && sizeof(Track) == 16 && sizeof(Decor) == {DECOR_BYTES}, "{LEVEL}.tab");

{enum}{clips}{places(text)}constexpr int decor_count = {len(scene.decor)};
constexpr int decor_front = {front};
constexpr uint16_t mugshot = {begins[scene.mugshot]};
constexpr int mugshot_page = {images[begins[scene.mugshot]][0]};
// En que tramos de la camara se usa cada hoja: bit k = de {FIRST} + {ZONE} k en adelante.
constexpr int zone_size = {ZONE}, zone_first = {FIRST}, zone_count = {ZONES};
inline constexpr uint64_t sheet_zones[] = {{
"""
    marks = [f"0x{s.zones:x}ull" for s in sheets]
    body += "".join("    " + ", ".join(marks[i:i + 5]) + ",\n" for i in range(0, len(marks), 5)) + "};\n"
    body += "".join(f"inline const {kind} *{name};\n" for kind, name, _ in lines) + "}\n"
    body += f"namespace {LEVEL}_tab {{\nconstexpr unsigned bytes = {len(data)};\n// Reparte la memoria donde se leyo assets/{LEVEL}.tab.\n"
    body += "inline void use(const unsigned char *at)\n{\n"
    body += "".join(f"    {LEVEL}_art::{name} = reinterpret_cast<const {LEVEL}_art::{kind} *>(at + {at});\n" for kind, name, at in lines) + "}\n}\n"
    target = HERE / f"{LEVEL}_sheets.h"
    if not target.is_file() or target.read_text(encoding="utf8") != body:
        target.write_text(body, encoding="utf8", newline="\n")
    for sheet in out.glob(f"{LEVEL}_atlas_*.gu"):  # encode() leaves the equal ones alone; they are fresh too
        sheet.touch()
    use = sum(s.used for s in sheets) / (SIDE * SIDE * len(sheets))
    crowd = [sum(s.zones >> k & 1 for s in sheets) for k in range(ZONES)]
    print(f"{LEVEL}: {len(sheets)} hojas, {use:.0%} ocupado, {len(images)} trozos; por zona, {max(crowd)} como mucho y {sum(crowd) / ZONES:.0f} de media; {LEVEL}.tab {len(data)} bytes")
    print("  hojas por zona:", *crowd)


def up_to_date(out):
    header = HERE / f"{LEVEL}_sheets.h"
    if not header.is_file():
        return False
    count = int(re.search(r"constexpr int pages = (\d+);", header.read_text(encoding="utf8"))[1])
    sheets = [out / f"{LEVEL}_atlas_{i}.gu" for i in range(count)] + [out / f"{LEVEL}.tab"]
    sources = [*(ROOT / "assets").glob(f"{LEVEL}_atlas_*.qoi"), ROOT / f"shared/{LEVEL}_atlas.h", HERE / f"pack_{LEVEL}.py", Path(__file__), HERE / "pack_clown.py"]
    return all(p.is_file() for p in sheets) and min(p.stat().st_mtime for p in sheets) > max(p.stat().st_mtime for p in sources)


if __name__ == "__main__":
    build(Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets")
