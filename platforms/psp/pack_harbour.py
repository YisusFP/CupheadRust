"""Perilous Piers' sheets for the PSP: assets/harbour_atlas_*.qoi repacked at the size of the console's screen.

    python platforms/psp/pack_harbour.py [assets folder of the console]

The same as pack_circus.py, whose pieces do the work: one texel per pixel, scenery without the rows that the camera never
reaches, and sheets by zones of the camera. What is only of this level is the sea: six layers of 70 drawings each, all of
them on the same frame at the same time. Packed by layer, every frame would touch six sheets and leave them at once; packed
by frame, the layers of a frame share a sheet and the next one is always known (harbour_stage.h). They make two streams:
FAR is on screen during the whole level and NEAR only from the docks on.

Writes harbour_atlas_N.gu, harbour_sheets.h and harbour.tab.
"""
from pathlib import Path
import math
import re
import struct
import sys
import numpy as np
from PIL import Image
import pack_circus as base

HERE, ROOT, SIDE = base.HERE, base.ROOT, base.SIDE
LEVEL = "harbour"
ZONE, FIRST, ZONES = 512, -512, 62
LEFT, RIGHT = -86.0, 30720.0
FRAMES = 70
FAR, NEAR = (4, 5, 6), (1, 2, 3)
COLUMN = 168  # three across a sheet, with their spare texels
SAG = 60  # units that a box sinks under the player
around = base.around


def configure():
    """pack_circus.py keeps its values in the module, and pack.py runs several levels in a row."""
    base.LEVEL, base.TITLE = LEVEL, "Perilous Piers"
    base.ZONE, base.FIRST, base.ZONES = ZONE, FIRST, ZONES
    base.LEFT, base.RIGHT = LEFT, RIGHT
    base.SOFT = ("lv3-1_far_sky",)
    base.FIRM = 255
    base.WASTE = 2.5  # with 6 the busiest zone asked for 300 KB more


# Where the camera is when each actor can be on screen (core/src/levels/harbour/enemies/data.rs).
BARNACLES = (1822, 3442, 5495, 13846, 16745)
URCHINS = (4273, 4911, 6086, 7740, 9520, 11928, 18701)
ICEBERGS = {"IcebergA": (25063, 28327), "IcebergB": (23583,), "IcebergC": (26727,)}
CRABS = [(5400, 11700)]
FISH = [(LEFT, 11700)]
STARS = [(10600, 20700)]
CLAWS = [(11800, 18400)]  # it wakes up with the player at 11929; going back, the zone before keeps it as a neighbour
RIDE = [(21100, RIGHT)]
KRILL = [(21900, RIGHT)]
BROKEN = around(*(x for places in ICEBERGS.values() for x in places), reach=1300)
ACTORS = {
    "Barnacle": around(*BARNACLES), "BarnacleShot": around(*BARNACLES, reach=1700), "BarnacleShotRotate": around(*BARNACLES, reach=1700),
    "Urchin": around(*URCHINS, reach=2000), "Crab": CRABS, "Fish": FISH, "Krill": KRILL, "Starfish": STARS, "StarPop": STARS,
    "BubbleBlue": STARS, "BubblePink": STARS, "Lobster": CLAWS, "LobsterSplash": CLAWS, "LobsterShot": CLAWS, "Megasplash": CLAWS,
    "BossBang": CLAWS, "Clam": RIDE, "ClamShot": RIDE, "Buoy": around(13205, 16090, 20903), "Coin": around(4325, 8724, 13167, 18591, 25452),
    "TentacleA": around(19768, 22128), "TentacleB": around(20421), "TentacleC": around(21558),
    "SmallBang": around(*BARNACLES, *URCHINS, reach=2000) + FISH + KRILL, "BigBang": CRABS + BROKEN,
    **{name: around(*places) for name, places in ICEBERGS.items()},
}
for part in ("", "Gems", "Tentacles", "Splash", "Squish", "Wince", "Shot", "Puff"):
    ACTORS["Octopus" + part] = RIDE
for piece in "ABCDE":
    ACTORS["RockPiece" + piece] = BROKEN
for size in ("Small", "Big"):
    ACTORS[size + "Zap"] = ACTORS[size + "Stars"] = ACTORS[size + "Bang"]
# The size that view.rs gives to each one; the rest, 1.
SCALE = {"Barnacle": .85, "Urchin": .9, "Crab": .79, "Fish": .93, "Krill": .85, "Starfish": .93, "Lobster": .97, "LobsterSplash": .97,
         "LobsterShot": 1.2, "Clam": .9, "Buoy": .93, "Coin": 1.2, "TentacleA": .92, "TentacleB": .92, "TentacleC": .92,
         **{"Octopus" + p: .92 for p in ("", "Gems", "Tentacles", "Splash", "Squish", "Wince")}}
# How much of the detail stays, by the beginning of the clip's name: smoke, foam and rubble, as in pack_mountain.py.
DETAIL = {"Big": .6, "Small": .8, "BossBang": .6, "Megasplash": .5, "LobsterSplash": .8, "OctopusPuff": .7, "OctopusSplash": .8, "RockPiece": .8}


class Scene(base.Scene):
    """The tables of shared/harbour_atlas.h: here the place of a child is in its track and not in its keys."""

    def __init__(self):
        self.text = (ROOT / f"shared/{LEVEL}_atlas.h").read_text(encoding="utf8")
        self.sprites = [(*map(int, r[:5]), *map(float, r[5:])) for r in self.rows("sprites")]
        self.names = [m[1] for m in re.finditer(r"// (.*)", self.block("sprites"))]
        self.keys = [(float(t), int(s)) for t, s in self.rows("keys")]
        self.tracks = [(*map(int, r[:4]), *map(float, r[4:])) for r in self.rows("tracks")]
        self.clips = [(float(a), float(b), c == "true", int(n), int(f)) for a, b, c, n, f in self.rows("clips")]
        self.water = [(*map(int, r[:3]), *map(float, r[3:])) for r in self.rows("water")]
        self.decor = [(int(r[0]), *map(float, r[1:7]), *map(int, r[7:15]), *map(float, r[15:])) for r in self.rows("decor")]
        self.clip_names = re.findall(r"^    (\w+) = \d+,$", self.text.split("enum ClipId")[1].split("};")[0], re.M)
        path = (ROOT / f"core/src/levels/{LEVEL}/scene_gen.rs").read_text(encoding="utf8").split("CAMERA_PATH")[1].split("];")[0]
        self.path = [(float(a), float(b)) for a, b in re.findall(r"\(([-\d.]+), ([-\d.]+)\)", path)]
        self.mugshot = int(re.search(r"mugshot = (\d+)", self.text)[1])
        self.pages = {}
        assert len(self.names) == len(self.sprites) and len(self.clip_names) == len(self.clips)
        assert int(re.search(r"water_frames = (\d+)", self.text)[1]) == FRAMES and len(self.water) == 6


def span(d):
    a, b = max(d[15], LEFT), min(d[16], RIGHT)
    return (a, b) if a <= b else None


def uses(scene):
    found = {}
    for d in scene.decor:
        spr, x, y, speed, sx, sy, rot = d[:7]
        sag, water = d[13], d[14]
        if water:
            continue
        use = found.setdefault(spr, base.Use())
        use.scenery = True
        size, seen = max(abs(sx), abs(sy)), span(d)
        if not seen:
            continue
        if rot:
            use.add(size, base.zones([seen]))
            use.turned = True
            continue
        low, high = math.inf, -math.inf
        slack = base.SHAKE + (SAG if sag >= 0 else 0)
        for cx in np.linspace(*seen, 300):
            cy = scene.height(cx)
            middle = cy - (y + cy * speed)
            ends = sorted((v / sy for v in (middle - base.HALF_H - slack, middle + base.HALF_H + slack)))
            low, high = min(low, ends[0]), max(high, ends[1])
        use.add(size, base.zones([seen]), low, high)
    for name, (_, _, _, count, first) in zip(scene.clip_names, scene.clips):
        actor = name.split("_")[0]
        detail = next((v for k, v in DETAIL.items() if name.startswith(k)), 1)
        for start, n, _, _, _, _, sx, sy in scene.tracks[first:first + count]:
            for _, spr in scene.keys[start:start + n]:
                if spr >= 0:
                    found.setdefault(spr, base.Use()).add(detail * SCALE.get(actor, 1) * max(abs(sx), abs(sy)), base.zones(ACTORS[actor]))
    # The card of a defeat, which can come anywhere.
    found.setdefault(scene.mugshot, base.Use()).add(1, 1 << (ZONES - 1))
    return found


class Wave:
    """One drawing of a layer of the sea, in columns as tall as itself.

    All the drawings of a layer are reduced on the same grid of texels, counted from the pivot. On a grid of its own each
    one would round its height in its own way, and the crests would tremble."""

    def __init__(self, scene, number, sx, sy, tones=None):
        page, x, y, w, h, left, top, unit = scene.sprites[number]
        image = np.asarray(scene.page(page).crop((x, y, x + w, y + h)))
        tw = round(w * unit * base.FULL * sx)
        step = 1 / (base.FULL * sy)  # units per row of texels
        first, last = math.ceil(top / step - 1e-6), math.floor((top - h * unit) / step + 1e-6)
        above, below = round((first * step - top) / unit), round((top - h * unit - last * step) / unit)
        full = np.pad(image, ((above, below), (0, 0), (0, 0)), mode="edge")
        full[:above] = 0
        small = np.array(Image.fromarray(full).resize((tw, first - last), Image.Resampling.HAMMING))
        # The water is painted at 95 %, over its own colour: made solid, what it hides is not painted (occlusion.h).
        solid = max(1, int(image[-1, :, 3].min()))
        small[..., 3] = np.minimum(small[..., 3].astype(int) * 255 // solid, 255)
        self.small = small
        if tones is not None:
            small = tones.paint(small)
        texels = np.pad(small, ((1, 1), (1, 1), (0, 0)), mode="edge")
        self.left, self.top, self.ux, self.uy = left, first * step, w * unit / tw, step
        # Each column loses the empty rows over its own crests, and all of them end at the bottom.
        self.pieces = []
        for x in range(0, tw, COLUMN):
            w = min(COLUMN, tw - x)
            rows = np.flatnonzero((small[:, x:x + w, 3] >= 4).any(1))
            y = min(int(rows[0]) if len(rows) else 0, first - last - 2)
            self.pieces.append(base.Piece(texels, x, y, w, first - last - y))


class Tones:
    """The colours of a layer of the sea, the same in its 70 drawings.

    It is flat paint: with a palette for each sheet the same blue would change from one to the next, and the grain of the
    reduction would take three times the memory once compressed."""

    def __init__(self, samples, count):
        texels = np.concatenate([s.reshape(-1, 4) for s in samples])
        texels = texels[texels[:, 3] == 255][:, :3]
        side = 1024
        strip = np.resize(texels, (-(-len(texels) // side), side, 3))
        palette = Image.fromarray(strip).quantize(count, Image.Quantize.MEDIANCUT, kmeans=4).getpalette()[:3 * count]
        self.colours = np.array(palette, np.uint8).reshape(-1, 3)

    def paint(self, small):
        rgb = small[..., :3].astype(int)
        best = ((rgb[..., None, :] - self.colours.astype(int)) ** 2).sum(-1).argmin(-1)
        out = np.zeros_like(small)
        out[..., :3] = self.colours[best]
        out[..., 3] = np.minimum((small[..., 3].astype(int) + 16) // 32 * 32, 255)  # the border of the crests, in eight steps
        out[out[..., 3] == 0] = 0
        return out


TONES = 8  # 12 took 150 KB more


def sea(scene, found, drawings):
    """The sheets of the water, by frame. Returns them and, for each stream, the one of every frame."""
    sheets, where = [], []
    for stream in (FAR, NEAR):
        mask, layers = 0, []
        for d in scene.decor:
            if d[14] in stream:
                if span(d):
                    mask |= base.zones([span(d)])
                if d[14] not in [k for k, *_ in layers]:
                    layers.append((d[14], d[0], abs(d[4]), abs(d[5])))
        assert len(layers) == 3
        opened, frames = len(sheets), []
        tones = {k: Tones([Wave(scene, first + i, sx, sy).small for i in range(0, FRAMES, 10)], TONES) for k, first, sx, sy in layers}
        for k in range(FRAMES):
            pieces = []
            for layer, first, sx, sy in layers:
                wave = drawings[first + k] = Wave(scene, first + k, sx, sy, tones[layer])
                found[first + k] = base.Use()
                found[first + k].add(1, mask)
                pieces += wave.pieces
            used = []
            for piece in sorted(pieces, key=lambda p: (-p.image.shape[0], -p.image.shape[1])):
                # A drawing may begin in one sheet and end in the next: never in more than two.
                for i in range(max(opened, len(sheets) - 2), len(sheets) + 1):
                    if i == len(sheets):
                        sheets.append(base.Sheet(False))
                    at = sheets[i].find(piece)
                    if at:
                        sheets[i].place(piece, at, mask)
                        used.append(i)
                        break
            assert len(used) == len(pieces) and max(used) - min(used) < 2
            frames.append((min(used), max(used)))
        where.append(frames)
    return sheets, where


def edges(pixels):
    """The transparency in sixteen steps: a tenth less of memory, and more of the 256 colours left for the drawing."""
    out = pixels.copy()
    alpha = out[..., 3].astype(int)
    out[..., 3] = np.where(alpha >= 248, 255, np.minimum((alpha + 8) // 16 * 16, 255))
    out[out[..., 3] == 0] = 0
    return out


def build(out):
    configure()
    if up_to_date(out):
        return print(f"{LEVEL}: hojas al dia")
    out.mkdir(parents=True, exist_ok=True)
    scene = Scene()
    found = uses(scene)
    drawings = {n: base.Drawing(scene, n, use) for n, use in sorted(found.items())}
    sheets = base.arrange(scene, found, drawings)
    land = len(sheets)
    waves, where = sea(scene, found, drawings)
    sheets += waves
    for old in out.glob(f"{LEVEL}_atlas_*.gu"):
        if int(old.stem.rsplit("_", 1)[1]) >= len(sheets):
            old.unlink()
    spot = {}
    for number, sheet in enumerate(sheets):
        base.encode(edges(sheet.pixels()), (SIDE, SIDE), out / f"{LEVEL}_atlas_{number}.gu")
        for piece, x, y in sheet.items:
            spot[id(piece)] = number, x + 1, y + 1
    images, begins = [(0, 0, 0, 0, 0, 0, 0., 0., 1., 1.)], {}  # 0: nothing to draw
    for number, d in sorted(drawings.items()):
        begins[number] = len(images) if d.pieces else 0
        for i, p in enumerate(d.pieces):
            page, u, v = spot[id(p)]
            images.append((page, int(i + 1 < len(d.pieces)), u, v, p.w, p.h, d.left + p.x * d.ux, d.top - p.y * d.uy, d.ux, d.uy))
    first = {d[14]: d[0] for d in scene.decor if d[14]}
    pieces = {k: len(drawings[n].pieces) for k, n in first.items()}
    for k, n in first.items():  # Decor.spr + frame * pieces
        assert all(begins[n + i] == begins[n] + i * pieces[k] for i in range(FRAMES)), k
    data, lines = b"", []
    for name, (kind, packed) in {
        "sprites": base.table("Image", images, "<BB4h2x4f"),
        "keys": base.table("Key", [(t, begins[s] if s >= 0 else -1) for t, s in scene.keys], "<fh2x"),
        "tracks": base.table("Track", scene.tracks, "<HHhBx4f"),
        "decor": base.table("Decor", [(begins[d[0]], *d[1:]) for d in scene.decor], "<H2x6f4BhBbB3x2f"),
    }.items():
        lines.append((kind, name, len(data)))
        data += packed
    (out / f"{LEVEL}.tab").write_bytes(data)
    text = scene.text
    enum = text[text.index("enum ClipId"):text.index("static constexpr Clip clips[]")]
    clips = "inline constexpr Clip clips[] = {\n" + scene.block("clips") + "\n};\n"
    water = "".join("    {%d, %d, %d, %d, %.4ff, %.4ff, %.4ff},\n" % (*w[:3], pieces[k], *w[3:]) for k, w in enumerate(scene.water, 1))
    streams = "".join("    {" + ", ".join("{%d, %d}" % (land + a, land + b) for a, b in frames) + "},\n" for frames in where)
    front = re.search(r"decor_front = (\d+)", text)[1]
    body = f"""#pragma once
#include <cstdint>
// GENERADO por platforms/psp/pack_{LEVEL}.py. No editar a mano.
// Perilous Piers en PSP: lo mismo que shared/{LEVEL}_atlas.h, con sus hojas a la medida de la pantalla. Las tablas largas
// se leen de assets/{LEVEL}.tab.
namespace {LEVEL}_art
{{
constexpr int pages = {len(sheets)};
// Un trozo: rectangulo en texeles, esquina respecto al pivote y unidades por texel. `more`: le sigue otro del mismo dibujo.
struct Image {{ uint8_t page, more; int16_t x, y, w, h; float left, top, ux, uy; }};
struct Key {{ float t; int16_t spr; }};
struct Track {{ uint16_t first, count; int16_t order; uint8_t layer; float x, y, sx, sy; }};
struct Clip {{ float len, end; bool loop; uint8_t tracks; uint16_t first; }};
struct Decor {{ uint16_t spr; float x, y, speed, sx, sy, rot; uint8_t r, g, b, a; int16_t order; uint8_t layer; int8_t sag; uint8_t water; float lo, hi; }};
// Sus cuadros van seguidos desde Decor.spr, cada uno en `pieces` trozos; bajo las olas sigue un color plano hasta bottom.
struct Water {{ uint8_t r, g, b, pieces; float left, right, bottom; }};
static_assert(sizeof(Image) == 28 && sizeof(Key) == 8 && sizeof(Track) == 24 && sizeof(Decor) == 48, "{LEVEL}.tab");
constexpr int water_frames = {FRAMES};

{enum}{clips}inline constexpr Water water[] = {{
{water}}};
constexpr int decor_count = {len(scene.decor)};
constexpr int decor_front = {front};
constexpr uint16_t mugshot = {begins[scene.mugshot]};
constexpr int mugshot_page = {images[begins[scene.mugshot]][0]};
// Las hojas del mar van al final, desde water_page. Las de cada cuadro (de una a otra): el mar de lejos y el de los muelles.
constexpr int water_page = {land}, water_streams = 2;
inline constexpr uint8_t water_sheet[water_streams][water_frames][2] = {{
{streams}}};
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
    crowd = [sum(s.zones >> k & 1 for s in sheets[:land]) for k in range(ZONES)]
    wet = [sum(s.zones >> k & 1 for s in waves) for k in range(ZONES)]
    print(f"{LEVEL}: {len(sheets)} hojas ({land} del nivel y {len(waves)} del mar), {use:.0%} ocupado, {len(images)} trozos; "
          f"por zona, {max(crowd)} como mucho y {sum(crowd) / ZONES:.0f} de media, sin el mar; {LEVEL}.tab {len(data)} bytes")
    print("  hojas por zona:", *crowd)
    print("  del mar:", *wet)


def up_to_date(out):
    header = HERE / f"{LEVEL}_sheets.h"
    if not header.is_file():
        return False
    count = int(re.search(r"constexpr int pages = (\d+);", header.read_text(encoding="utf8"))[1])
    sheets = [out / f"{LEVEL}_atlas_{i}.gu" for i in range(count)] + [out / f"{LEVEL}.tab"]
    sources = [*(ROOT / "assets").glob(f"{LEVEL}_atlas_*.qoi"), ROOT / f"shared/{LEVEL}_atlas.h", Path(__file__), Path(base.__file__), HERE / "pack_clown.py"]
    return all(p.is_file() for p in sheets) and min(p.stat().st_mtime for p in sheets) > max(p.stat().st_mtime for p in sources)


if __name__ == "__main__":
    build(Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets")
