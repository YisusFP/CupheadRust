"""Beppi's sheets for the PSP: assets/clown_*.png repacked at the size of the console's screen.

    python platforms/psp/pack_clown.py [assets folder of the console]

The PC sheets are 2048x2048. Shrinking each one to 512x512, as the first levels do, leaves a quarter of the
detail and the screen needs three eighths of it. Here every sprite is cut out again, trimmed, reduced to exactly
one texel per pixel and grouped with what is drawn at the same time, so a fight phase uses few sheets.

Writes clown_atlas_N.gu and clown_bg_atlas_N.gu, and clown_sheets.h: the same clips and frames as
shared/clown_atlas.h and shared/clown_bg_atlas.h, in the same units (pixels of the 1280x720 scene).
"""
from functools import lru_cache
from pathlib import Path
import re
import struct
import sys
import numpy as np
from PIL import Image

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
SIDE = 512
INK = 10  # Alpha below this is dust: some brows are a 1395x1000 frame with a few stray pixels.

# (units, texels): `units` scene pixels become `texels`. Rectangles are multiples of these so that no texel is shared.
SHARP = (8, 3)
WIDE = (3, 1)  # Across only, for what is wider than one sheet (a sheet covers 1536 units instead of 1365).

# What is on screen together goes together. In order of appearance; anything not listed goes at the end.
GROUPS = [
    ("Intro Smile Sheen Ready", SHARP),
    ("Drive Reverse Wind Hold FinalHold Launch Rush", SHARP),
    ("Brake Dust Duck Bill Spin PinkDuck PinkBill PinkSpin Bulb FlashDuck BulbBurst "
     "ShardA ShardB ShardC ShardD ShardE ShardF", SHARP),
    ("Crash Wreck Deflated Inflate Rise Extend", SHARP),
    ("TankBase TankTop TankL TankR Pipes Body Bottom Head", SHARP),
    ("PuffA PuffB PuffC TankPuff DogIntro PinkIntro Dog PinkDog DogPop PinkPop Pop", SHARP),
    ("Engine Nose Cart Blue Wheels FrontCar FrontWheel RearCar RearWheel Dummy DummyRear BackDummy BackRear "
     "Chair ChairBack", SHARP),
    ("Horse Green Muzzle GreenMuzzle Spit GreenSpit SpitLoop GreenLoop Leg Rider", SHARP),
    ("Emerald Gold Pink GoldTop GoldDown SprayA SprayB GreenSparkA GreenSparkB GreenSparkC GreenSparkD PinkSparkA "
     "PinkSparkB PinkSparkC PinkSparkD GoldSparkA GoldSparkB GoldSparkC GoldSparkD GoldBurst ShoePuff", SHARP),
    ("DropLower DropHorse DropGreen Drop", SHARP),
    ("LoseHorse LoseGreen Lower Fall Tears", SHARP),
    ("Rising Open OpenBack", WIDE),
    ("Back Canopy", WIDE),
    ("Base Top Face Brow Tongue Attack AttackBrow Rod RearRod Seat RearSeat", SHARP),
    ("FaceStart BrowStart FaceEnd BrowEnd", SHARP),
    ("RollStart RollGround Roll RollEnd Penguin Clap Spark BallShoot BallFx Ball PenguinPop", SHARP),
    ("Death", SHARP),
    ("CanopyDead BackDead", WIDE),
]
BG_GROUPS = [
    ("Sky HighClouds LowClouds Fair Deck TrackLip Shade MidCoaster RailTop MistA MistB LeftSign RightSign Slide "
     "BackCoaster Close Flag", WIDE),
]


class Atlas:
    """Clips, frames and pages of one of the generated headers."""

    def __init__(self, stem):
        self.stem = stem
        text = (ROOT / "shared" / f"{stem}.h").read_text(encoding="utf8")
        self.names = re.search(r"enum Clip \{([^}]+)\}", text)[1].replace(",", " ").split()
        clips, frames = text.split("SpriteFrame frames[]")
        frames, self.rest = frames.split("};", 1)  # The fair also keeps its animation curves there.
        self.clips = [(int(a), int(b), fps, loop) for a, b, fps, loop in
                      re.findall(r"\{(\d+), (\d+), ([\d.]+f), (\w+)\}", clips.split("clips[]")[1])]
        self.frames = [tuple(map(int, row)) for row in re.findall(
            r"\{\s*(\d+),\s*(-?\d+),\s*(-?\d+),\s*(\d+),\s*(\d+),\s*(-?\d+),\s*(-?\d+)\s*\}", frames)]
        assert len(self.names) == len(self.clips) and sum(c[1] for c in self.clips) == len(self.frames), stem

    @lru_cache(None)
    def page(self, number):
        with Image.open(ROOT / "assets" / f"{self.stem}_{number}.png") as image:
            return image.convert("RGBA")


def up(value, step):
    return -(-value // step) * step


class Cut:
    """One trimmed sprite and the texels it becomes."""

    def __init__(self, atlas, rect, scale, bleed):
        page, x, y, w, h = rect
        image = atlas.page(page).crop((x, y, x + w, y + h))
        box = image.getchannel("A").point(lambda a: 255 if a >= INK else 0).getbbox()
        self.empty = box is None
        if self.empty:
            return
        across, down = scale, SHARP
        self.dx, self.dy = box[0], box[1]
        self.w, self.h = up(box[2] - box[0], across[0]), up(box[3] - box[1], down[0])
        size = self.w // across[0] * across[1], self.h // down[0] * down[1]
        if bleed:  # Scenery reaches its border: go on with the same colour instead of fading out.
            image = Image.fromarray(np.pad(np.asarray(image), ((0, down[0]), (0, across[0]), (0, 0)), mode="edge"))
        # Pillow premultiplies here: transparent paper does not stain the edges.
        self.image = image.crop((self.dx, self.dy, self.dx + self.w, self.dy + self.h)).resize(size, Image.Resampling.LANCZOS)
        self.tw, self.th = size


class Sheet:
    """Skyline packer. Sprites start on multiples of the texel step and keep one spare texel around them."""

    def __init__(self, scale):
        self.scale, self.sky, self.cuts = scale, [0] * SIDE, []

    def place(self, cut):
        step_x, step_y = self.scale[1], SHARP[1]
        w, h = cut.tw + 2, cut.th + 2
        best = None
        # The spare texel comes first, so the sprite starts on a multiple of the step.
        for x in range(step_x - 1, SIDE - w + 1, step_x):
            top = up(max(self.sky[x:x + w]) + 1, step_y) - 1
            if top + h <= SIDE and (best is None or top < best[0]):
                best = top, x
        if best is None:
            return False
        y, x = best
        self.sky[x:x + w] = [y + h] * w
        self.cuts.append((cut, x, y))
        return True

    def pixels(self):
        sheet = np.zeros((SIDE + 8, SIDE + 8, 4), np.uint8)
        for cut, x, y in self.cuts:
            sheet[y:y + cut.th + 2, x:x + cut.tw + 2] = np.pad(np.asarray(cut.image), ((1, 1), (1, 1), (0, 0)), mode="edge")
        return sheet[:SIDE, :SIDE]


def palette_of(pixels, stains=()):
    """256 colours: the octree of Pillow, refined with a few rounds of k-means over premultiplied colour.

    `stains`: clear colours with an entry of their own, for the texels with alpha 1 (pack_bee.stain)."""
    marked = pixels[..., 3] == 1
    if len(stains) and marked.any():
        rest = pixels.copy()
        rest[marked] = 0
        palette, indexed = palette_of(rest)
        used = np.bincount(indexed.reshape(-1), minlength=256)
        spare = 1 + np.argsort(used[1:], kind="stable")[:len(stains)]
        full = palette.astype(np.float32)
        full[:, :3] *= full[:, 3:] / 255
        others = np.setdiff1d(np.arange(256), spare)
        for i in spare:  # The colours that were almost unused go to the nearest one.
            indexed[indexed == i] = others[((full[others] - full[i]) ** 2).sum(1).argmin()]
        palette = palette.copy()
        palette[spare] = [(*c, 0) for c in stains]
        far = ((pixels[marked][:, None, :3].astype(np.float32) - np.float32(stains)) ** 2).sum(-1)
        indexed[marked] = spare[far.argmin(1)]
        return palette, indexed
    image = Image.fromarray(pixels)
    start = np.frombuffer(bytes(image.quantize(256, method=Image.Quantize.FASTOCTREE).getpalette("RGBA")).ljust(1024, b"\0"),
                          np.uint8).reshape(256, 4).astype(np.float32)
    flat = pixels.reshape(-1, 4)
    colours, inverse, counts = np.unique(flat.view(np.uint32), return_inverse=True, return_counts=True)
    rgba = colours.view(np.uint8).reshape(-1, 4).astype(np.float32)
    rgba[rgba[:, 3] == 0] = 0

    def lift(c):  # Colour matters as much as it shows.
        return np.concatenate([c[:, :3] * c[:, 3:] / 255, c[:, 3:]], 1)

    points, centres, weight = lift(rgba), lift(start), np.sqrt(counts).astype(np.float32)
    centres[0] = 0  # Clear paper stays clear.

    def nearest():
        near = np.empty(len(points), np.int64)
        norm = (centres ** 2).sum(1)
        for i in range(0, len(points), 8192):
            part = points[i:i + 8192]
            near[i:i + 8192] = (norm - 2 * part @ centres.T).argmin(1)
        return near

    for _ in range(12):
        near = nearest()
        total = np.bincount(near, weight, 256)
        for axis in range(4):
            mean = np.bincount(near, weight * points[:, axis], 256)
            centres[:, axis] = np.where(total > 0, mean / np.maximum(total, 1e-6), centres[:, axis])
        # Unused entries go where the error is largest.
        idle = np.flatnonzero(total == 0)
        if len(idle):
            idle = idle[:len(points)]  # Una hoja con menos colores que huecos.
            error = ((points - centres[near]) ** 2).sum(1) * weight
            centres[idle] = points[np.argsort(-error)[:len(idle)]]
        centres[0] = 0
    near = nearest()
    alpha = centres[:, 3:]
    colour = np.where(alpha > 0, centres[:, :3] * 255 / np.maximum(alpha, 1e-3), 0)
    palette = np.concatenate([colour, alpha], 1).round().clip(0, 255).astype(np.uint8)
    return palette, near[inverse.reshape(-1)].astype(np.uint8).reshape(SIDE, SIDE)


def encode(pixels, size, target, stains=()):
    palette, indexed = palette_of(pixels, stains)
    blocks = indexed.reshape(SIDE // 8, 8, SIDE // 16, 16).transpose(0, 2, 1, 3)  # GU_PSM_T8 swizzle, as in pack.py
    raw = struct.pack("<4s4H4x", b"GU01", *size, SIDE, SIDE) + palette.tobytes() + blocks.tobytes()
    if not target.is_file() or target.read_bytes() != raw:
        tmp = target.with_suffix(".part")
        tmp.write_bytes(raw)
        tmp.replace(target)


def pack(atlas, groups, space, out, tab=None):
    listed = [(names.split(), scale) for names, scale in groups]
    rest = set(atlas.names) - {n for names, _ in listed for n in names}
    listed.append(([n for n in atlas.names if n in rest], SHARP))
    where, sheets, loose = {}, [], []
    for names, scale in listed:
        cuts = {}
        for name in names:
            start, count = atlas.clips[atlas.names.index(name)][:2]
            for row in atlas.frames[start:start + count]:
                if row[:5] not in where and row[:5] not in cuts:
                    cuts[row[:5]] = Cut(atlas, row[:5], scale, space == "clown_bg")
        mine = []
        for rect, cut in sorted(cuts.items(), key=lambda e: 0 if e[1].empty else -e[1].th):
            if cut.empty:
                where[rect] = None
                continue
            # Small groups finish the sheet that the previous one left half empty.
            room = mine or [s for s in loose if s.scale == scale]
            sheet = next((s for s in room if s.place(cut)), None)
            if sheet is None:
                sheet = Sheet(scale)
                sheets.append(sheet)
                assert sheet.place(cut), rect
            if sheet not in mine:
                mine.append(sheet)
            where[rect] = sheet, cut
        loose = mine[-1:]
    for old in out.glob(f"{atlas.stem}_*.gu"):
        if int(old.stem.rsplit("_", 1)[1]) >= len(sheets):
            old.unlink()
    rows = {}
    for number, sheet in enumerate(sheets):
        (ux, tx), (uy, ty) = sheet.scale, SHARP
        # 512 texels are 1365.33 units: load_clown sets the exact scale.
        encode(sheet.pixels(), (SIDE * ux // tx, SIDE * uy // ty), out / f"{atlas.stem}_{number}.gu")
        for cut, x, y in sheet.cuts:
            rows[id(cut)] = number, (x + 1) * ux / tx, (y + 1) * uy / ty
    lines = []
    for row in atlas.frames:
        found = where[row[:5]]
        if found is None:
            lines.append("{0,0,0,0,0,0,0}")
            continue
        _, cut = found
        number, u, v = rows[id(cut)]
        assert u == int(u) and v == int(v)
        lines.append(f"{{{number},{int(u)},{int(v)},{cut.w},{cut.h},{row[5] + cut.dx},{row[6] + cut.dy}}}")
    body = f"namespace {space} {{\nconstexpr int pages = {len(sheets)};\n"
    body += "enum Clip { " + ", ".join(atlas.names) + " };\ninline constexpr SpriteAnimDef clips[] = {\n"
    body += "".join(f"{{{a},{b},{fps},{loop}}}, // {name}\n" for (a, b, fps, loop), name in zip(atlas.clips, atlas.names))
    if tab:
        tab.add(space, "SpriteFrame", "frames", [tuple(map(int, re.findall(r"-?\d+", row))) for row in lines])
        body += "};\n" + tab.declare(space)
    else:
        body += "};\ninline constexpr SpriteFrame frames[] = {\n"
        body += "".join(",".join(lines[i:i + 5]) + ",\n" for i in range(0, len(lines), 5)) + "};"
    used = sum((c.tw + 2) * (c.th + 2) for s in sheets for c, _, _ in s.cuts) / (SIDE * SIDE * len(sheets))
    print(f"{atlas.stem}: {len(sheets)} hojas, {used:.0%} ocupado", flush=True)
    return body + atlas.rest


def build(out):
    from pack_wally import Tables
    out.mkdir(parents=True, exist_ok=True)
    # No include: .isle/ has its own copy of atlas_types.h and two paths to it would define the structs twice.
    tab = Tables("clown")
    text = "#pragma once\n// platforms/psp/pack_clown.py. Include atlas_types.h first.\n"
    text += pack(Atlas("clown_atlas"), GROUPS, "clown_art", out, tab)
    text += pack(Atlas("clown_bg_atlas"), BG_GROUPS, "clown_bg", out, tab) + tab.text()
    (out / "clown.tab").write_bytes(tab.data)
    print(f"clown.tab: {len(tab.data)} bytes", flush=True)
    target = HERE / "clown_sheets.h"
    if not target.is_file() or target.read_text(encoding="utf8") != text:
        target.write_text(text, encoding="utf8", newline="\n")


if __name__ == "__main__":
    build(Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets")
