"""Rumor Honeybottoms' sheets for the PSP: assets/bee_*.qoi repacked at the size of the console's screen.

    python platforms/psp/pack_bee.py [assets folder of the console]

One texel per pixel, sprites cut into several rectangles and grouped by moment of the fight, as in pack_grim.py. Three
things of its own:

- Most of the hive comes at less than its size on screen (`clip_scale` in shared/bee_bg_atlas.h). It is enlarged
  first, so every frame here is measured in scene pixels and `clip_scale` is 1.
- The honey is two layers per drawing (`Mul` multiplies, `Scr` lightens). Their alpha is 255 everywhere: what can be
  left out is what does nothing, white in the first and black in the second.
- The pool of honey at the bottom and the one behind it are soft, so they are stored at half that size (`half_pages`
  on; bee_stage.h sets their scale), and the faint one (`HoneyB`, a fifth opaque) with every other frame.

Writes bee_atlas_N.gu, bee_bg_atlas_N.gu and bee_sheets.h. Clips are the ones in shared/bee_atlas.h and
shared/bee_bg_atlas.h; `parts` says where the pieces of each frame are.
"""
from functools import partial
from pathlib import Path
import re
import sys
import numpy as np
from PIL import Image
import pack_baroness
from pack_baroness import TEXEL, Piece, Sheet
from pack_clown import INK, SIDE, Atlas, encode
from pack_grim import fill, whole_pieces

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
UNIT, HALF = 8, 16  # Scene pixels that become TEXEL texels.
SPLIT = 900
NEUTRAL = {"Mul": 255, "Scr": 0}

# Each line is drawn at the same time. `+`: clips that advance together, taken frame by frame.
GROUPS = """
Trail Portrait
GuardMove GuardTurn
GuardAttack
GuardLeave
BombIdle BombWarn BombBlast StingerA StingerB StingerC StingerPinkA StingerPinkB StingerPinkC
CaseA CaseB Grunt GruntDie
IntroLoop
Intro
Warning SpellStart ChargeLoop ChargeEnd AttackStart AttackLoop+CastFx Repeat AttackEnd
WandTrail Spark Triangle TriangleShoot Seed Follower
ChainBody+ChainTop+Chain HeadIdle HeadStart HeadPre HeadDelay HeadAttack HeadEnd HeadEndLoop Spit
Antic Toss
Cast
Morph
FlyDown JetA+JetB Puff
Backer+Prop+Plane+PylonL+PylonR+Blink
ShootL+ShootLBack ShootR+ShootRBack Punch
SawStart SawAnti
SawContinue
SawLoop+SawArm
SawEnd+SawEndArm
DeathStart
Death DeathHead
"""
BG_GROUPS = """
PlatformA PlatformB PlatformC PlatformD LightA LightB
HiveBack ColumnA ColumnB ColumnC ColumnD
Back1A Front1A Back1B Front1B Back1C Front1C
Back2A Front2A Back2B Front2B
Back3A Front3A Back3B Front3B
Back4A Front4A Back4B Front4B
FallAMul+FallAScr+FallB
Drip1AMul+Drip1AScr+Drip1B Drip2AMul+Drip2AScr+Drip2B Drip3AMul+Drip3AScr+Drip3B
Drip4AMul+Drip4AScr+Drip4B Drip5AMul+Drip5AScr+Drip5B Drip6AMul+Drip6AScr+Drip6B
"""
# Half size, on sheets of their own.
HALF_GROUPS = """
HoneyAMul+HoneyAScr
HoneyB
"""
EVERY_OTHER = {"HoneyB", "HoneyAMul", "HoneyAScr"}  # La miel es suave: a 12 por segundo cabe en la RAM.


class BeeAtlas(Atlas):
    thin = EVERY_OTHER
    bleed = False
    stains = ()  # Colours of the clear paper beside the ink, for `stain`.

    def __init__(self, stem):
        super().__init__(stem)
        found = re.search(r"clip_scale\[\] = \{([^}]+)\}", self.rest)
        self.scale = [float(x.strip().rstrip("f")) for x in found[1].split(",")] if found else [1.0] * len(self.names)
        self.cache = {}

    def page(self, number):
        if number not in self.cache:
            with Image.open(ROOT / "assets" / f"{self.stem}_{number}.qoi") as image:
                self.cache[number] = image.convert("RGBA")
        return self.cache[number]

    def neutral(self, name):
        """What the empty part of a blend layer is worth. None: ordinary alpha."""
        return NEUTRAL.get(name[-3:]) if self.stem == "bee_bg_atlas" else None

    def drawings(self, name):
        """The frames of a clip as (key, image, ox, oy, w, h), in scene pixels. None for a blank one."""
        clip = self.names.index(name)
        start, count = self.clips[clip][:2]
        scale = self.scale[clip]
        for row in self.frames[start:start + count:2 if name in self.thin else 1]:
            page, x, y, w, h, ox, oy = row
            if not w:
                yield None
                continue
            yield ((page, x, y, w, h, scale), partial(self.image, row, scale), round(ox * scale), round(oy * scale),
                   round(w * scale), round(h * scale))

    def image(self, row, scale):
        piece = self.page(row[0]).crop((row[1], row[2], row[1] + row[3], row[2] + row[4]))
        if scale == 1:
            return piece
        return piece.resize((round(row[3] * scale), round(row[4] * scale)), Image.Resampling.LANCZOS)


def up(value, step):
    return -(-value // step) * step


def stain(texels):
    """The empty paper around the ink takes its colour, still clear (alpha 1: see pack_clown.palette_of). The console
    mixes the colour of a texel with its neighbours', and black paper leaves a dark line around what is not outlined."""
    ink = texels[..., 3] >= 8
    for move in ((0, 1), (0, -1), (1, 0), (-1, 0), (1, 1), (1, -1), (-1, 1), (-1, -1)):
        near = np.roll(ink, move, (0, 1)) & ~ink & (texels[..., 3] != 1)
        colour = np.roll(texels, move, (0, 1))
        near &= colour[..., :3].max(-1) > 90  # Outlines are black already.
        texels[near] = colour[near]
        texels[near, 3] = 1


def cut(image, neutral, unit, bleed=False):
    """The pieces of a drawing that is already in scene pixels. `bleed`: what reaches the edge of the image goes on
    past it, so that a straight cut does not darken where it meets what is behind."""
    w, h = image.size
    wide, tall = up(w, unit), up(h, unit)
    blank = (0, 0, 0, 0) if neutral is None else (neutral, neutral, neutral, 255)
    canvas = Image.new("RGBA", (wide, tall), blank)
    canvas.paste(image, (0, 0))
    # Lanczos brightens the ink a little beside its edge; without an outline that shows.
    kernel = Image.Resampling.HAMMING if image.info.get("stain") else Image.Resampling.LANCZOS
    small = np.asarray(canvas.resize((wide // unit * TEXEL, tall // unit * TEXEL), kernel))
    pixels = np.asarray(canvas).astype(np.int16)
    mask = pixels[..., 3] >= INK if neutral is None else (np.abs(pixels[..., :3] - neutral).max(-1) > 4)
    ink = mask.reshape(tall // unit, unit, wide // unit, unit).any((1, 3))
    padded = np.empty((small.shape[0] + 2, small.shape[1] + 2, 4), np.uint8)
    padded[:] = blank
    padded[1:-1, 1:-1] = small
    if image.info.get("wraps"):  # It repeats sideways: past each edge comes the other one.
        padded[1:-1, 0], padded[1:-1, -1] = small[:, -1], small[:, 0]
    if bleed:
        filled = np.pad(np.asarray(image), ((unit, tall - h + unit), (unit, wide - w + unit), (0, 0)), mode="edge")
        size = wide // unit * TEXEL + 2 * TEXEL, tall // unit * TEXEL + 2 * TEXEL
        around = np.asarray(Image.fromarray(filled).resize(size, Image.Resampling.LANCZOS))
        padded = around[TEXEL - 1:1 - TEXEL, TEXEL - 1:1 - TEXEL]
    if image.info.get("stain"):
        stain(padded)
    pack_baroness.UNIT = unit
    if image.info.get("whole") and ink.any():  # It turns: a cut would show.
        rows, cols = np.flatnonzero(ink.any(1)), np.flatnonzero(ink.any(0))
        return [Piece(padded, (cols[0], rows[0], cols[-1] + 1, rows[-1] + 1), (w, h))]
    return [Piece(padded, cell, (w, h)) for cell in whole_pieces(ink)]


def pack(atlas, sets, space, out, tab=None):
    """`sets`: (lines, unit). Sheets of different units are never shared. `tab`: pack_wally.Tables for the long ones."""
    listed = [line for groups, _ in sets for line in groups.strip().splitlines()]
    named = [n for line in listed for n in re.split(r"[\s+]+", line)]
    assert sorted(named) == sorted(atlas.names), sorted(set(atlas.names) ^ set(named))
    where, sheets, units, frames_of = {}, [], [], {}
    half_from = None
    for groups, unit in sets:
        loose = []
        if unit != UNIT:
            half_from = len(sheets)
        for line in groups.strip().splitlines():
            steps = []
            for item in line.split():
                names = item.split("+")
                lists = [list(atlas.drawings(n)) for n in names]
                for n, entries in zip(names, lists):
                    frames_of[n] = entries
                for i in range(max(map(len, lists))):
                    for n, entries in zip(names, lists):
                        if i >= len(entries) or entries[i] is None:
                            continue
                        key, image = entries[i][:2]
                        if key not in where:
                            where[key] = cut(image(), atlas.neutral(n), unit, atlas.bleed)
                            steps.append(where[key])
            area = sum(p.tw * p.th for pieces in steps for p in pieces)
            made = fill(steps, loose, area > 2 * SIDE * SIDE)
            sheets[len(sheets) - len(loose):] = made
            units[len(units) - len(loose):] = [unit] * len(made)
            loose = made[-1:]  # The next line finishes the sheet that this one left half empty.
    for old in out.glob(f"{atlas.stem}_*.gu"):
        if int(old.stem.rsplit("_", 1)[1]) >= len(sheets):
            old.unlink()
    spot = {}
    for number, (sheet, unit) in enumerate(zip(sheets, units)):
        side = SIDE * unit // TEXEL  # Not a whole number of scene pixels: bee_stage.h sets the exact scale.
        encode(sheet.pixels(), (side, side), out / f"{atlas.stem}_{number}.gu", atlas.stains)
        for piece, x, y in sheet.items:
            spot[id(piece)] = number, (x + 1) * unit // TEXEL, (y + 1) * unit // TEXEL
    parts, first, begins = ["{0,0,0,0,0,0,0,0}"], [], {None: 0}
    frames, clips = [], []
    for name, (start, count, fps, loop) in zip(atlas.names, atlas.clips):
        entries = frames_of[name]
        if name in atlas.thin:
            fps = f"{float(fps.rstrip('f')) / 2:.5f}f"
        clips.append((len(frames), len(entries), fps, loop))
        for entry in entries:
            if entry is None:
                frames.append("{0,0,0,1,1,0,0}")  # Empty drawings keep one unit so that nobody divides by zero.
                first.append(0)
                continue
            key, _, ox, oy, w, h = entry
            found = where[key]
            if key not in begins:
                begins[key] = len(parts) if found else 0
                for i, p in enumerate(found):
                    number, u, v = spot[id(p)]
                    parts.append(f"{{{number},{int(i + 1 < len(found))},{u},{v},{p.w},{p.h},{p.dx},{p.dy}}}")
            first.append(begins[key])
            page = spot[id(found[0])][0] if found else 0
            frames.append(f"{{{page},0,0,{w},{h},{ox},{oy}}}")
    assert len(parts) < 65536 and len(sheets) < 256

    def table(kind, name, rows, each):
        if tab and kind != "float":
            tab.add(space, kind, name, [tuple(map(int, re.findall(r"-?\d+", str(row)))) for row in rows])
            return ""
        return f"inline constexpr {kind} {name}[] = {{\n" + "".join(
            ",".join(map(str, rows[i:i + each])) + ",\n" for i in range(0, len(rows), each)) + "};\n"

    body = f"namespace {space} {{\nconstexpr int pages = {len(sheets)};\n"
    if half_from is not None:
        body += f"constexpr int half_pages = {half_from}; // Desde esta, a la mitad.\n"
    body += "enum Clip { " + ", ".join(atlas.names) + " };\ninline constexpr SpriteAnimDef clips[] = {\n"
    body += "".join(f"{{{a},{b},{fps},{loop}}}, // {n}\n" for (a, b, fps, loop), n in zip(clips, atlas.names)) + "};\n"
    body += table("SpriteFrame", "frames", frames, 5)
    body += table("SpritePart", "parts", parts, 4) + table("uint16_t", "first", first, 24)
    if space != "bee_art":  # Everything is in scene pixels already.
        body += table("float", "clip_scale", ["1.f"] * len(atlas.names), 24)
    full = sum(p.tw * p.th for s in sheets for p, _, _ in s.items) / (SIDE * SIDE * len(sheets))
    print(f"{atlas.stem}: {len(sheets)} hojas, {full:.0%} ocupado, {len(parts)} piezas para {len(where)} dibujos", flush=True)
    return body


def up_to_date(out):
    header = HERE / "bee_sheets.h"
    if not header.is_file():
        return False
    counts = re.findall(r"constexpr int pages = (\d+);", header.read_text(encoding="utf8"))
    stems = "bee_atlas", "bee_bg_atlas"
    sheets = [out / f"{stem}_{i}.gu" for stem, n in zip(stems, counts) for i in range(int(n))] + [out / "bee.tab"]
    sources = [p for stem in stems for p in (ROOT / "assets").glob(f"{stem}_*.qoi")]
    sources += [ROOT / "shared" / f"{stem}.h" for stem in stems]
    sources += [Path(__file__), HERE / "pack_clown.py", HERE / "pack_baroness.py", HERE / "pack_grim.py"]
    return all(p.is_file() for p in sheets) and min(p.stat().st_mtime for p in sheets) > max(
        p.stat().st_mtime for p in sources)


def build(out):
    if up_to_date(out):
        return print("bee: hojas al dia")
    from pack_wally import Tables
    out.mkdir(parents=True, exist_ok=True)
    before = pack_baroness.UNIT, pack_baroness.SPLIT
    pack_baroness.SPLIT = SPLIT
    tab = Tables("bee")
    text = "#pragma once\n// platforms/psp/pack_bee.py. Include atlas_types.h first.\n"
    text += pack(BeeAtlas("bee_atlas"), [(GROUPS, UNIT)], "bee_art", out, tab) + tab.declare("bee_art") + "}\n"
    text += pack(BeeAtlas("bee_bg_atlas"), [(BG_GROUPS, UNIT), (HALF_GROUPS, HALF)], "bee_bg", out, tab) + tab.declare("bee_bg") + "}\n" + tab.text()
    (out / "bee.tab").write_bytes(tab.data)
    print(f"bee.tab: {len(tab.data)} bytes", flush=True)
    pack_baroness.UNIT, pack_baroness.SPLIT = before
    target = HERE / "bee_sheets.h"
    if not target.is_file() or target.read_text(encoding="utf8") != text:
        target.write_text(text, encoding="utf8", newline="\n")
    for sheet in out.glob("bee_*.gu"):  # encode() leaves the equal ones alone; they are fresh too
        sheet.touch()


if __name__ == "__main__":
    build(Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets")
