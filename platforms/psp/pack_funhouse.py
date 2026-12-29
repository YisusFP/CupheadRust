"""Funhouse Frazzle's sheets for the PSP: assets/funhouse_atlas_*.qoi and funhouse_bg_atlas_*.qoi at the size of the console's screen.

    python platforms/psp/pack_funhouse.py [assets folder of the console]

Uses pack_circus.py for the common work: one texel per pixel (zoom 0.811), pieces without seams and sheets by zones of the
camera. What is only of this level:

- The PC build paints the conveyor belts through a mask on an auxiliary canvas. Here every hole of a mask becomes a few
  quads (`belt_quads`) and the belt is stored repeated, so that a quad never crosses the end of the drawing.
- The notes of the tubas come out from behind the bell: `bell_edge` says, row by row, where the bell begins.
- The glass of the cars is painted with SCREEN, which ignores alpha: it is stored over black.

Writes funhouse_atlas_N.gu, funhouse_sheets.h and funhouse.tab (the long tables, in memory only during the level).
"""
from pathlib import Path
import math
import re
import struct
import sys
import numpy as np
from PIL import Image
import pack_circus as base
from pack_clown import SIDE, encode

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
FULL, HALF_W, HALF_H, SHAKE = base.FULL, base.HALF_W, base.HALF_H, base.SHAKE
base.LEVEL, base.TITLE = "funhouse", "Funhouse Frazzle"
base.ZONE, base.FIRST, base.ZONES = 512, -512, 49
base.LEFT, base.RIGHT = -86.0, 24600.0
base.SOFT = ()
EDGE_ROW = 8            # units per row of bell_edge


def fields(line):
    return [v.strip().removesuffix("f") if v.strip() != "false" else "false" for v in line[line.index("{") + 1:line.index("}")].split(",")]


class Atlas:
    """shared/funhouse_atlas.h or shared/funhouse_bg_atlas.h."""

    def __init__(self, name):
        self.name = name
        self.text = (ROOT / f"shared/{name}.h").read_text(encoding="utf8")
        self.frames = [tuple(map(int, r)) for r in self.rows("frames")]
        self.clips = [(int(a), int(n), float(fps), loop == "true") for a, n, fps, loop in self.rows("clips")]
        self.clip_names = re.search(r"enum Clip \{(.*?)\}", self.text, re.S)[1].replace(" ", "").replace("\n", "").strip(",").split(",")[:len(self.clips)]
        self.groups = [int(v) for v in re.search(r"clip_group\[\] = \{(.*?)\}", self.text, re.S)[1].split(",") if v.strip()]
        self.zones = [(int(g), float(a), float(b)) for g, a, b in
                      re.findall(r"\{(\d+), ([-\d.]+)f, ([-\d.]+)f\}", self.text[self.text.index("Zone zones[]"):])]
        self.pages = {}

    def block(self, name):
        return re.search(rf" {name}\[\] = \{{\n(.*?)\n\}};", self.text, re.S)[1]

    def rows(self, name):
        return [fields(line) for line in self.block(name).splitlines()]

    def crop(self, frame):
        page, x, y, w, h = frame[:5]
        if page not in self.pages:
            self.pages[page] = base.read_qoi(ROOT / "assets" / f"{self.name}_{page}.qoi")
        return self.pages[page].crop((x, y, x + w, y + h))


class Picture:
    """What base.Drawing needs of a sprite: an image that crops itself."""

    def __init__(self, image):
        self.image = image

    def crop(self, _):
        return self.image


class Scene:
    """Both atlases as one list of sprites, in the form that pack_circus.py expects."""

    def __init__(self):
        self.art, self.bg = Atlas("funhouse_atlas"), Atlas("funhouse_bg_atlas")
        core = (ROOT / "core/src/levels/funhouse/scene_gen.rs").read_text(encoding="utf8")
        path = core.split("CAMERA_PATH")[1].split("];")[0]
        self.path = [(float(a), float(b)) for a, b in re.findall(r"\(([-\d.]+), ([-\d.]+)\)", path)]
        self.switches = [float(x) for x in re.findall(r"^    \(([-\d.]+),", core.split("SWITCHES")[1].split("];")[0], re.M)]
        self.coins = [float(x) for x in re.findall(r"^    \(([-\d.]+),", core.split("const COINS")[1].split("];")[0], re.M)]
        numbers = re.search(r"clip_scale\[\] = \{(.*?)\}", self.bg.text, re.S)[1].replace("f", "").split(",")
        self.scale = [float(v) for v in numbers if v.strip()]
        self.decor = [tuple(map(float, r)) for r in self.bg.rows("decor")]
        self.belts = [tuple(map(float, r)) for r in self.bg.rows("belts")]
        self.speed = float(re.search(r"belt_speed = ([\d.]+)f", self.bg.text)[1])
        # sprites[n] = page (= n), x, y, w, h, left, top, units per pixel
        self.sprites, self.names, self.images, self.index = [], [], {}, {}
        self.clip_names, self.clips, self.tracks, self.keys = [], [], [], []
        for atlas, name, (start, count, *_), order in self.clips_of():
            first = len(self.keys)
            for frame in atlas.frames[start:start + count]:
                self.keys.append((0.0, self.sprite(atlas, frame, order), 0.0, 0.0))
            self.clip_names.append(name)
            self.clips.append((0, 0, True, 1, len(self.tracks)))
            self.tracks.append((first, count, 0, 0, 1.0, 1.0))
        with Image.open(ROOT / "assets/death_card_funhouse.png") as card:
            card = card.convert("RGBA")
        ox, oy = map(int, re.search(r"DC_RG_FUNHOUSE = \{0, 0, 0, \d+, \d+, (-?\d+), (-?\d+)\}",
                                    (ROOT / "shared/rg_death_cards.h").read_text(encoding="utf8")).groups())
        self.mugshot = self.add(card, ox, oy, 1.0, "mugshot")

    def clips_of(self):
        for name, clip in zip(self.art.clip_names, self.art.clips):
            yield self.art, name, clip, 1.0
        for i, clip in enumerate(self.bg.clips):
            yield self.bg, f"C{i}", clip, self.scale[i]

    def add(self, image, ox, oy, unit, name):
        number = len(self.sprites)
        w, h = image.size
        self.sprites.append((number, 0, 0, w, h, ox * unit, -oy * unit, unit))
        self.names.append(name)
        self.images[number] = image
        return number

    def sprite(self, atlas, frame, unit):
        key = atlas.name, frame, unit
        if key not in self.index:
            self.index[key] = self.add(atlas.crop(frame), frame[5], frame[6], unit, atlas.name)
        return self.index[key]

    def page(self, number):
        return Picture(self.images[number])

    def height(self, x):
        return float(np.interp(x, [p[0] for p in self.path], [p[1] for p in self.path]))

    def frames_of(self, atlas, clip):
        start, count, *_ = atlas.clips[clip]
        unit = 1.0 if atlas is self.art else self.scale[clip]
        return [self.sprite(atlas, f, unit) for f in atlas.frames[start:start + count]]


def around(places, reach):
    return [(x - HALF_W - reach, x + HALF_W + reach) for x in places]


# core/src/levels/funhouse/enemies/*.rs
WALLS, TONGUE = (5832.0, 23402.8), (22889.8,)
CANNONS = 6784.0, 8592.8, 10425.8, 11666.8, 13036.8
TUBAS, BOXES = (16532.8, 18771.8, 20410.8), (14421.0, 21214.0)
SCALE = {"BigDuck": .94, "BigTire": .94, "BigDeath": .94, "BigTireDeath": .94, "SmallDuck": .94, "PinkDuck": .94, "Pop": 1.25, "Coin": 1.2}


def actor_spans(scene):
    """Where the camera is while each clip of the actors can be on screen."""
    spans = {}
    for name, group in zip(scene.art.clip_names, scene.art.groups):
        found = [(a, b) for g, a, b in scene.art.zones if g == group]
        if name.startswith("Card"):
            found = around(scene.switches, 90)
        elif name.startswith("Coin"):
            found = around(scene.coins, 90)
        elif name.startswith("Tuba"):
            found = around(TUBAS, 420)
        elif name.startswith("Note"):
            found = around(TUBAS, 420) + [(x - 2 * HALF_W, x + HALF_W) for x in TUBAS]
        elif name.startswith(("Box", "Hat")):
            found = around(BOXES, 260)
        elif name.startswith("Shot"):
            found = around(BOXES, 1500)
        elif name.startswith("Tongue"):
            found = around(TONGUE, 850)
        elif name.startswith(("Wall", "Top", "Bottom", "Eye", "Horn", "Sign")):
            found = around(WALLS, 330)
        elif name.startswith(("Turn", "Straight", "Diag", "StarA", "StarB", "Barrel")):
            found = around(CANNONS, 200)
        spans[name] = found
    return spans


def seen(d, low, high):
    """Range of camera_x where something that goes from `low` to `high` around its pivot touches the screen."""
    room = 1 - d[6]
    return (d[4] + low - HALF_W - SHAKE) / room, (d[4] + high + HALF_W + SHAKE) / room


def uses(scene):
    found, ranges = {}, []
    for d in scene.decor:
        clip, belt, k, sx, sy, rot, spin = int(d[0]), int(d[3]), *d[6:11]
        numbers = scene.frames_of(scene.bg, clip)
        boxes = [scene.sprites[n] for n in numbers]
        left, right = min(b[5] for b in boxes) * sx, max(b[5] + b[3] * b[7] for b in boxes) * sx
        top, bottom = max(b[6] for b in boxes) * sy, min(b[6] - b[4] * b[7] for b in boxes) * sy
        turned = rot != 0 or spin != 0
        if turned:
            reach = max(math.hypot(x, y) for x in (left, right) for y in (top, bottom))
            left, right = -reach, reach
        lo, hi = seen(d, min(left, right), max(left, right))
        if belt >= 0:
            assert k == 0
            mask = scene.sprites[scene.frames_of(scene.bg, int(scene.belts[belt][3]))[0]]
            x = scene.belts[belt][4]
            lo, hi = x - HALF_W - SHAKE, x + mask[3] * mask[7] + HALF_W + SHAKE
        ranges.append((lo, hi))
        a, b = max(lo, base.LEFT), min(hi, base.RIGHT)
        if belt >= 0 or a > b:
            continue
        low, high = math.inf, -math.inf
        if not turned:
            for cx in np.linspace(a, b, 200):
                cy = scene.height(cx)
                middle = cy - (d[5] + cy * k)
                ends = sorted(v / sy for v in (middle - HALF_H - SHAKE, middle + HALF_H + SHAKE))
                low, high = min(low, ends[0]), max(high, ends[1])
        for n in numbers:
            use = found.setdefault(n, base.Use())
            use.scenery, use.turned = True, use.turned or turned
            use.add(max(abs(sx), abs(sy)), base.zones([(a, b)]), low, high)
    spans = actor_spans(scene)
    for i, name in enumerate(scene.art.clip_names):
        if name == "TubaMask":
            continue
        size = next((v for key, v in SCALE.items() if name.startswith(key)), 1)
        for n in scene.frames_of(scene.art, i):
            found.setdefault(n, base.Use()).add(size, base.zones(spans[name]))
    found.setdefault(scene.mugshot, base.Use()).add(1, 1 << (base.ZONES - 1))
    return found, ranges


def over_black(image):
    """For SCREEN: what is transparent adds nothing. The atlas already brings this drawing premultiplied."""
    pixels = np.array(image)
    pixels[..., 3] = np.where(pixels[..., :3].max(-1) > 3, 255, 0)
    return Image.fromarray(pixels)


# --- belts -----------------------------------------------------------------------------------------------------------

def holes(alpha):
    """Each hole of a mask as its columns: (x, first row, last row + 1)."""
    solid = alpha > 127
    columns = [(x, *np.flatnonzero(solid[:, x])[[0, -1]]) for x in range(solid.shape[1]) if solid[:, x].any()]
    group = []
    for column in columns:
        if group and column[0] != group[-1][0] + 1:
            yield group
            group = []
        group.append(column)
    if group:
        yield group


def own_holes(scene):
    """Which holes of its mask belong to each belt. A mask also shows a part of the neighbouring belts, which bring their own
    drawing: a belt keeps the hole where its own strip is hung."""
    owned = {}
    for d in scene.decor:
        if d[3] < 0:
            continue
        belt = scene.belts[int(d[3])]
        mask = scene.sprites[scene.frames_of(scene.bg, int(belt[3]))[0]]
        k = mask[7]
        spans = [(belt[4] + hole[0][0] * k, belt[4] + (hole[-1][0] + 1) * k, hole)
                 for hole in holes(np.asarray(scene.images[mask[0]].getchannel("A"))) if len(hole) >= 4]  # smaller: a speck
        owned[int(d[3])] = [min(spans, key=lambda s: max(s[0] - d[4], d[4] - s[1], 0))]
    return owned


def outline(columns, tolerance):
    """The columns worth keeping: between two of them, straight edges are at most `tolerance` pixels away."""
    keep = {0, len(columns) - 1}

    def split(a, b):
        if b - a < 2:
            return
        x = np.array([c[0] for c in columns[a:b + 1]], float)
        worst, at = 0, None
        for side in (1, 2):
            y = np.array([c[side] for c in columns[a:b + 1]], float)
            away = np.abs(y - np.interp(x, [x[0], x[-1]], [y[0], y[-1]]))
            if away.max() > worst:
                worst, at = away.max(), a + int(away.argmax())
        if worst > tolerance:
            keep.add(at)
            split(a, at)
            split(at, b)

    split(0, len(columns) - 1)
    return [columns[i] for i in sorted(keep)]


class Belts:
    """Strips stored repeated and the quads of every hole."""

    def __init__(self, scene):
        self.scene, self.strips, self.rows, self.quads, self.owned = scene, {}, [], [], own_holes(scene)
        for d in scene.decor:
            if int(d[3]) >= 0:
                self.add(d, scene.belts[int(d[3])], self.owned[int(d[3])])

    def add(self, d, belt, owned):
        scene = self.scene
        clip, sx, sy, rot = int(d[0]), d[7], d[8], math.radians(d[9])
        strip = scene.frames_of(scene.bg, clip)[0]
        _, _, _, w, h, left, top, unit = scene.sprites[strip]
        period, density = w * unit, FULL * max(abs(sx), abs(sy))
        # The longest stretch of belt that fits in a sheet after a whole turn.
        stretch = (SIDE - 12) / (FULL * abs(sx)) - period
        c, s = math.cos(rot), math.sin(rot)
        # World to strip: along (0..period) and down (0..h), in units of the drawing.
        inverse = (c / sx, s / sx, -left - (d[4] * c + d[5] * s) / sx, s / sy, -c / sy, top - (d[4] * s - d[5] * c) / sy)
        ux, uy = belt[0], belt[1]
        step = (c * ux + s * uy) / sx  # +-1: the way it rolls along the strip
        assert abs(abs(step) - 1) < 2e-3, step
        mask = scene.sprites[scene.frames_of(scene.bg, int(belt[3]))[0]]
        k = mask[7]
        cells = []
        for *_, hole in owned:
            # One unit more on each side (a third of a pixel), or the dark bottom of the platform shows along the edge.
            points = [(belt[4] + (x + .5) * k, belt[5] - a * k + 1, belt[5] - (b + 1) * k - 1) for x, a, b in outline(hole, 1.)]
            points[0] = (points[0][0] - k / 2, *points[0][1:])
            points[-1] = (points[-1][0] + k / 2, *points[-1][1:])
            points = [self.inside(p, inverse, h * unit) for p in points]
            if max(a - b for _, a, b in points) < 1:
                continue
            cells += self.stretches(points, inverse, stretch)
        first = len(self.rows)
        for cell in cells:
            along = [inverse[0] * x + inverse[1] * y + inverse[2] for x, a, b in cell for y in (a, b)]
            self.rows.append([len(self.quads), len(cell) - 1, min(along)])
            for p, q in zip(cell, cell[1:]):
                self.quads.append((p[0], p[1], p[2], q[0], q[1], q[2]))
            longest = max(along) - min(along)
            size = self.strips.setdefault((strip, round(abs(sx), 5)), [0, density, set(), []])
            size[0] = max(size[0], longest)
        self.strips[strip, round(abs(sx), 5)][2].add((owned[0][0], owned[0][1]))
        self.strips[strip, round(abs(sx), 5)][3].append((first, len(self.rows) - first, inverse, step, period, belt[2]))

    @staticmethod
    def inside(point, inverse, height):
        """The PC build paints nothing above or below the strip."""
        x, a, b = point
        ends = sorted((v - inverse[3] * x - inverse[5]) / inverse[4] for v in (0, height))
        return x, float(np.clip(a, *ends)), float(np.clip(b, *ends))

    @staticmethod
    def stretches(points, inverse, limit):
        length = abs(inverse[0]) * (points[-1][0] - points[0][0]) + abs(inverse[1]) * 200
        parts = max(1, math.ceil(length / limit))
        if parts == 1:
            return [points]
        cuts = np.linspace(points[0][0], points[-1][0], parts + 1)
        xs = [p[0] for p in points]
        out = []
        for a, b in zip(cuts, cuts[1:]):
            row = [float(v) for v in [a, *[x for x in xs if a < x < b], b]]
            out.append([(x, float(np.interp(x, xs, [p[1] for p in points])), float(np.interp(x, xs, [p[2] for p in points]))) for x in row])
        return out

    def drawings(self):
        """One piece per strip: the drawing repeated as far as its longest stretch needs."""
        for (strip, sx), (longest, _, places, belts) in self.strips.items():
            _, _, _, w, h, _, _, unit = self.scene.sprites[strip]
            image = self.scene.images[strip]
            period = w * unit
            tw, th = round(period * FULL * sx), max(8, round(h * unit * FULL))
            total = min(SIDE - 2, math.ceil((longest + period) / period * tw) + 4)
            small = np.array(image.resize((tw, th), Image.Resampling.LANCZOS))
            small[..., 3] = 255
            texels = np.pad(np.take(small, np.arange(-1, total + 1) % tw, axis=1), ((1, 1), (0, 0), (0, 0)), mode="edge")
            yield (strip, sx), base.Piece(texels, 0, 0, total, th), (tw / period, th / (h * unit)), places, belts


# --- tubas -----------------------------------------------------------------------------------------------------------

def bell_edges(scene):
    """For each frame of the mask of the bell: its top and, every EDGE_ROW units, how far to the left it begins."""
    clip = scene.art.clip_names.index("TubaMask")
    rows, frames = [], []
    for n in scene.frames_of(scene.art, clip):
        _, _, _, w, h, left, top, _ = scene.sprites[n]
        solid = np.asarray(scene.images[n].getchannel("A")) > 127
        first = len(rows)
        for y in range(0, h, EDGE_ROW):
            columns = np.flatnonzero(solid[y:y + EDGE_ROW].any(0))
            rows.append(left + (columns[0] if len(columns) else w))
        frames.append((first, len(rows) - first, top))
    return rows, frames


# --- output ----------------------------------------------------------------------------------------------------------

def numbers(values, form="{}"):
    values = [form.format(v) for v in values]
    return "".join("    " + ", ".join(values[i:i + 12]) + ",\n" for i in range(0, len(values), 12))


def real(value):
    text = f"{value:.6g}"
    return text + ("f" if "." in text or "e" in text else ".f")


def build(out):
    if up_to_date(out):
        return print("funhouse: hojas al dia")
    out.mkdir(parents=True, exist_ok=True)
    scene = Scene()
    found, ranges = uses(scene)
    glass = {n for i, name in enumerate(scene.art.clip_names) if name.startswith("Dome") for n in scene.frames_of(scene.art, i)}
    for n in glass:
        scene.images[n] = over_black(scene.images[n])
    belts = Belts(scene)
    drawings = {n: base.Drawing(scene, n, use) for n, use in sorted(found.items())}
    # A strip of a belt is one more drawing, which nobody may cut.
    strips = {}
    for key, piece, density, places, rows in belts.drawings():
        number = scene.add(Image.new("RGBA", (1, 1)), 0, 0, 1.0, "belt")
        drawing = base.Drawing.__new__(base.Drawing)
        drawing.pieces, drawing.left, drawing.top, drawing.ux, drawing.uy = [piece], 0, 0, 1 / density[0], 1 / density[1]
        drawings[number], found[number] = drawing, base.Use()
        found[number].add(1, base.zones([(a - HALF_W, b + HALF_W) for a, b in places]))
        strips[key] = number, density, rows
    sheets = base.arrange(scene, found, drawings)
    for old in out.glob("funhouse_atlas_*.gu"):
        if int(old.stem.rsplit("_", 1)[1]) >= len(sheets):
            old.unlink()
    spot = {}
    for number, sheet in enumerate(sheets):
        encode(sheet.pixels(), (SIDE, SIDE), out / f"funhouse_atlas_{number}.gu")
        for piece, x, y in sheet.items:
            spot[id(piece)] = number, x + 1, y + 1
    images, begins = [(0, 0, 0, 0, 0, 0, 0., 0., 1., 1.)], {}  # 0: nothing to draw
    for number, d in drawings.items():
        begins[number] = len(images) if d.pieces else 0
        for i, p in enumerate(d.pieces):
            page, u, v = spot[id(p)]
            images.append((page, int(i + 1 < len(d.pieces)), u, v, p.w, p.h, d.left + p.x * d.ux, d.top - p.y * d.uy, d.ux, d.uy))

    frames, clips = [], {"art": [], "bg": []}
    for kind, atlas in (("art", scene.art), ("bg", scene.bg)):
        for i, (_, count, fps, loop) in enumerate(atlas.clips):
            clips[kind].append((len(frames), count, fps, loop))
            frames += [begins.get(n, 0) for n in scene.frames_of(atlas, i)]
    decor = [(int(d[0]), int(d[1]), int(d[2]), int(d[3]), *d[4:11], lo, hi) for d, (lo, hi) in zip(scene.decor, ranges)]
    order = [int(d[3]) for d in scene.decor if d[3] >= 0]
    assert sorted(order) == list(range(len(scene.belts)))
    belt_rows = [None] * len(order)
    for number, density, rows in strips.values():
        page, _, u, v = images[begins[number]][:4]
        for row in rows:
            first, count, inverse, step, period, start = row
            at = next(i for i, d in enumerate(d for d in scene.decor if d[3] >= 0) if belts_first(belts, scene, i) == first)
            belt_rows[order[at]] = (page, first, count, period, start, step, density[0], density[1], u, v, *inverse)
    edges, bells = bell_edges(scene)

    data, lines = b"", []
    for kind, name, rows, form in (
            ("Image", "images", images, "<BB4h2x4f"), ("uint16_t", "frames", [(f,) for f in frames], "<H"),
            ("Decor", "decor", decor, "<HhBbxx9f"), ("BeltQuad", "belt_quads", belts.quads, "<6f")):
        data += b"\0" * (-len(data) % 4)
        lines.append((kind, name, len(data)))
        data += b"".join(struct.pack(form, *r) for r in rows)
    (out / "funhouse.tab").write_bytes(data)

    def clip_table(name, rows):
        body = "".join(f"    {{{a}, {n}, {real(fps)}, {'true' if loop else 'false'}}},\n" for a, n, fps, loop in rows)
        return f"inline constexpr SpriteAnimDef {name}[] = {{\n{body}}};\n"

    text = f"""#pragma once
#include "../../shared/atlas_types.h"
// GENERADO por platforms/psp/pack_funhouse.py. No editar a mano.
// Funhouse Frazzle en PSP: lo de shared/funhouse_atlas.h y funhouse_bg_atlas.h con hojas a la medida de la pantalla. Las
// tablas largas se leen de assets/funhouse.tab.
namespace funhouse_art
{{
constexpr int pages = {len(sheets)};
// Un trozo: rectangulo en texeles, esquina respecto al pivote y unidades por texel. `more`: le sigue otro del mismo dibujo.
struct Image {{ uint8_t page, more; int16_t x, y, w, h; float left, top, ux, uy; }};
static_assert(sizeof(Image) == 28, "funhouse.tab");
enum Clip : int {{ {', '.join(scene.art.clip_names)} }};
{clip_table('clips', clips['art'])}inline const Image *images;
inline const uint16_t *frames; // primer trozo de cada cuadro
constexpr uint16_t mugshot = {begins[scene.mugshot]};
constexpr int mugshot_page = {images[begins[scene.mugshot]][0]};
// Donde empieza la campana de la tuba, por filas de bell_row unidades: lo que hay a su izquierda de las notas se ve.
constexpr float bell_row = {EDGE_ROW}.f;
struct Bell {{ uint8_t first, count; float top; }};
inline constexpr Bell bells[] = {{{', '.join(f'{{{a}, {n}, {real(t)}}}' for a, n, t in bells)}}};
inline constexpr int16_t bell_edge[] = {{
{numbers(map(int, edges))}}};
// En que tramos de la camara se usa cada hoja: bit k = de {base.FIRST} + {base.ZONE} k en adelante.
constexpr int zone_size = {base.ZONE}, zone_first = {base.FIRST}, zone_count = {base.ZONES};
inline constexpr uint64_t sheet_zones[] = {{
{numbers((s.zones for s in sheets), '0x{:x}ull')}}};
}}
namespace funhouse_bg
{{
{clip_table('clips', clips['bg'])}// `lo`, `hi`: camara_x entre las que asoma.
struct Decor {{ uint16_t clip; int16_t order; uint8_t layer; int8_t belt; float x, y, k, sx, sy, rot, spin, lo, hi; }};
static_assert(sizeof(Decor) == 44, "funhouse.tab");
constexpr int decor_count = {len(decor)};
inline const Decor *decor;
// Una banda: su dibujo repetido en la hoja `page` y sus tramos. `inverse` lleva del mundo al dibujo.
struct BeltQuad {{ float x0, top0, low0, x1, top1, low1; }};
struct BeltRun {{ uint16_t first, count; float along; }};
struct Belt {{ uint8_t page; uint16_t first, count; float period, start, step, du, dv, u, v, inverse[6]; }};
constexpr float belt_speed = {real(scene.speed)};
inline const BeltQuad *belt_quads;
inline constexpr BeltRun belt_runs[] = {{
{''.join(f'    {{{a}, {n}, {real(x)}}},{chr(10)}' for a, n, x in belts.rows)}}};
inline constexpr Belt belts[] = {{
{''.join('    {' + ', '.join(map(str, b[:3])) + ', ' + ', '.join(map(real, b[3:10])) + ', {' + ', '.join(f'{v:.9g}f' if '.' in f'{v:.9g}' or 'e' in f'{v:.9g}' else f'{v:.9g}.f' for v in b[10:]) + '}},' + chr(10) for b in belt_rows)}}};
}}
namespace funhouse_tab
{{
constexpr unsigned bytes = {len(data)};
// Reparte la memoria donde se leyo assets/funhouse.tab.
inline void use(const unsigned char *at)
{{
"""
    for kind, name, at in lines:
        space = "funhouse_bg" if name in ("decor", "belt_quads") else "funhouse_art"
        typed = kind if kind == "uint16_t" else f"{space}::{kind}"
        text += f"    {space}::{name} = reinterpret_cast<const {typed} *>(at + {at});\n"
    text += "}\n}\n"
    target = HERE / "funhouse_sheets.h"
    if not target.is_file() or target.read_text(encoding="utf8") != text:
        target.write_text(text, encoding="utf8", newline="\n")
    for sheet in out.glob("funhouse_atlas_*.gu"):
        sheet.touch()
    used = sum(s.used for s in sheets) / (SIDE * SIDE * len(sheets))
    crowd = [sum(s.zones >> k & 1 for s in sheets) for k in range(base.ZONES)]
    print(f"funhouse: {len(sheets)} hojas, {used:.0%} ocupado, {len(images)} trozos, {len(belts.quads)} cuadrilateros de banda; "
          f"por zona, {max(crowd)} como mucho y {sum(crowd) / base.ZONES:.0f} de media; funhouse.tab {len(data)} bytes")
    print("  hojas por zona:", *crowd)


def belts_first(belts, scene, index):
    """First run of the belt that is `index` in the order of the scene (Belts.add goes in that order)."""
    firsts = sorted(row[0] for size in belts.strips.values() for row in size[3])
    return firsts[index]


def up_to_date(out):
    header = HERE / "funhouse_sheets.h"
    if not header.is_file():
        return False
    count = int(re.search(r"constexpr int pages = (\d+);", header.read_text(encoding="utf8"))[1])
    sheets = [out / f"funhouse_atlas_{i}.gu" for i in range(count)] + [out / "funhouse.tab"]
    sources = [*(ROOT / "assets").glob("funhouse_*atlas_*.qoi"), ROOT / "assets/death_card_funhouse.png", ROOT / "shared/funhouse_atlas.h",
               ROOT / "shared/funhouse_bg_atlas.h", Path(__file__), Path(base.__file__), HERE / "pack_clown.py"]
    return all(p.is_file() for p in sheets) and min(p.stat().st_mtime for p in sheets) > max(p.stat().st_mtime for p in sources)


if __name__ == "__main__":
    build(Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets")
