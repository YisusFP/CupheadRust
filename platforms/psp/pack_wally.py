"""Wally Warbles' sheets for the PSP: assets/wally_*.png repacked at the size of the console's screen.

    python platforms/psp/pack_wally.py [assets folder of the console]

One texel per pixel and sprites cut into several rectangles, as in pack_baroness.py and pack_grim.py; the plane comes
from pack_djimmi.py, with Mugman's own drawings beside Cuphead's. What this one adds:

- The feathers and pieces that turn keep one rectangle: a cut would show while it rotates.
- The tables of frames are not in the EBOOT but in wally.tab, that only this level loads (wally_stage.h): 70 KB more for
  the sheets of every other level.

Writes wally_atlas_N.gu (the plane goes last), wally_bg_atlas_N.gu, wally.tab and wally_sheets.h. Clips and frames are
the ones in shared/wally_atlas.h and shared/wally_bg_atlas.h.
"""
from pathlib import Path
import re
import struct
import sys
import numpy as np
import pack_baroness
import pack_djimmi
from pack_baroness import TEXEL, UNIT, Piece
from pack_clown import INK, SIDE, Atlas, encode
from pack_grim import fill, loops, rects_of, whole_pieces

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
SPLIT = 900  # Texels a cut has to save.

# Each line is drawn at the same time. `+`: clips that advance together, taken frame by frame.
GROUPS = """
PuffA PuffB PuffC ShrinkFx GrowFx HitDust HitSpark ParrySpark
Magnet MagnetZap MagnetPop MagnetTrailA MagnetTrailB MagnetTrailC MagnetTrailD MagnetTrailE MagnetTrailF Bomb Blast BlastDust ExSpark SmallDeathA SmallDeathB
Bird PinkBird BirdPop PinkPop
IntroLoopFeet+IntroLoopHouse+IntroLoopHead+IntroLoopTop
IntroFeet+IntroHouse+IntroHead
IdleFeet+IdleHouse+IdleHead BlinkFeet+BlinkHouse+BlinkHead
SpitFeet+SpitHouse+SpitHead+SpitTop
EggA EggB EggC ShellA ShellB ShellC EggBreak
LasersFeet+LasersHouse+LasersHead
Cannon CannonDust
WhistleFeet+WhistleHouse+WhistleHead
FeathersInHead FeathersHead Feather FeathersOutHead
PantFeet+PantHouse+PantHead PantOutFeet+PantOutHouse+PantOutHead
Death
DeathLeft+DeathBottom+DeathBack+DeathTop+DeathFront+DeathRight SmokeBack SmokeFront
Son SonTurn SonShoot
OrbitEgg SonLaser OrbitPop SonDie SonDead
NurseL+NurseR
NurseLThrow+NurseRThrow NurseSpit Pill PinkPill YellowHalf BlueHalf LightHalf DarkHalf
BedIdleHead BedNineHead BedMiddleHead BedEndHead
DumpInHead DumpHead+DumpTop DumpPostHead+DumpPostTop DumpOutHead
Apple Boot Fish PinkBoot
HeartInHead HeartLoopHead+HeartLoopTop HeartOutHead
Heart Mouth MouthAttack HeartSpit HeartShot HeartSmoke HeartPuff
BedDeathHead Salt+Pepper
"""
BG_GROUPS = """
L8A L8B L7A L7B L6A L6B L5A L5B L4A L4B L3A L3B L2A L2B L1A L1B
Portrait
"""
WHOLE = re.compile(r"Shell|EggBreak|OrbitPop|Feather$|Cannon$|SonLaser|\w+Half$|Apple|Fish|Heart(Shot|Smoke)|Magnet|Hit|ExSpark|"
                   r"ParrySpark")
SCENERY = re.compile(r"L\d")


def one_piece(atlas, rect):
    """The drawing in a single rectangle."""
    pack = pack_baroness.pieces
    pack_baroness.pieces = lambda ink: [(cols[0], rows[0], cols[-1] + 1, rows[-1] + 1)] if len(
        rows := np.flatnonzero(ink.any(1))) and len(cols := np.flatnonzero(ink.any(0))) else []
    try:
        return pack_baroness.cut_sprite(atlas, rect, None, False)
    finally:
        pack_baroness.pieces = pack


def pack(atlas, groups, out, looped):
    """(sheets, clips, frames, parts, first): the tables of an atlas once its drawings are in sheets."""
    listed = [line for line in groups.strip().splitlines() if line]
    named = {n for line in listed for n in re.split(r"[\s+]+", line)}
    assert named == set(atlas.names), sorted(set(atlas.names) ^ named)
    where, sheets, loose = {}, [], []
    for line in listed:
        steps = []
        for rect, item in rects_of(atlas, line):
            if rect in where:
                continue
            if rect in looped:
                where[rect] = looped[rect][0]
            elif rect[3] < 2:
                where[rect] = []
            else:
                where[rect] = one_piece(atlas, rect) if WHOLE.match(item) else pack_baroness.cut_sprite(atlas, rect, None, False)
            steps.append(where[rect])
        area = sum(p.tw * p.th for cut in steps for p in cut)
        made = fill(steps, loose, area > 2 * SIDE * SIDE and not SCENERY.match(line))
        sheets[len(sheets) - len(loose):] = made
        loose = made[-1:]  # The next line finishes the sheet that this one left half empty.
    spot = {id(piece): (number, (x + 1) * UNIT // TEXEL, (y + 1) * UNIT // TEXEL)
            for number, sheet in enumerate(sheets) for piece, x, y in sheet.items}
    parts, begins, first, frames = [(0,) * 8], {None: 0}, [], []
    for row in atlas.frames:
        rect, found = row[:5], where[row[:5]]
        key = rect if found else None
        if key not in begins:
            begins[key] = len(parts)
            for i, p in enumerate(found):
                parts.append((spot[id(p)][0], int(i + 1 < len(found)), *spot[id(p)][1:], p.w, p.h, p.dx, p.dy))
        first.append(begins[key])
        wide = looped[rect][1] if rect in looped else row[3]
        # Empty drawings keep one unit so that nobody divides by zero.
        frames.append((spot[id(found[0])][0] if found else 0, 0, 0, max(1, wide), max(1, row[4]), row[5], row[6]))
    full = sum(p.tw * p.th for s in sheets for p, _, _ in s.items) / (SIDE * SIDE * len(sheets))
    print(f"{atlas.stem}: {len(sheets)} hojas, {full:.0%} ocupado, {len(parts)} piezas para {len(where)} dibujos", flush=True)
    return sheets, frames, parts, first


def write_sheets(stem, sheets, out):
    """`sheets`: (pixels, units, texels). 512 texels are not a whole number of units: wally_stage.h sets the scale."""
    for old in out.glob(f"{stem}_*.gu"):
        if int(old.stem.rsplit("_", 1)[1]) >= len(sheets):
            old.unlink()
    for number, (pixels, units, texels) in enumerate(sheets):
        encode(pixels, (SIDE * units // texels,) * 2, out / f"{stem}_{number}.gu")


def clip_table(name, clips, notes=None):
    notes = notes or [""] * len(clips)
    return f"inline constexpr SpriteAnimDef {name}[] = {{\n" + "".join(
        f"{{{a},{b},{fps},{loop}}},{' // ' + n if n else ''}\n" for (a, b, fps, loop), n in zip(clips, notes)) + "};\n"


class Tables:
    """`name`.tab, which is only in memory during its level, and the pointers to each of its tables."""
    KINDS = {"SpriteFrame": "<Bx6h", "SpritePart": "<BB6h", "uint16_t": "<H"}

    def __init__(self, name="wally"):
        self.name, self.data, self.lines = name, b"", []

    def add(self, space, kind, name, rows):
        rows = [r if isinstance(r, tuple) else (r,) for r in rows]
        self.lines.append((space, kind, name, len(self.data)))
        self.data += b"".join(struct.pack(self.KINDS[kind], *r) for r in rows)

    def declare(self, space):
        return "".join(f"inline const {kind}* {name};\n" for s, kind, name, _ in self.lines if s == space)

    def text(self):
        body = f"namespace {self.name}_tab {{\nconstexpr unsigned bytes = {len(self.data)};\n"
        body += f"// Reparte la memoria donde se leyo assets/{self.name}.tab.\ninline void use(const unsigned char* at) {{\n"
        body += "".join(f"    {s}::{name} = reinterpret_cast<const {kind}*>(at + {offset});\n"
                        for s, kind, name, offset in self.lines)
        return body + "}\n}\n"


def up_to_date(out):
    header = HERE / "wally_sheets.h"
    if not header.is_file():
        return False
    counts = re.findall(r"constexpr int pages = (\d+)", header.read_text(encoding="utf8"))
    stems = "wally_atlas", "wally_bg_atlas"
    sheets = [out / f"{stem}_{i}.gu" for stem, n in zip(stems, counts) for i in range(int(n))] + [out / "wally.tab"]
    sources = [p for stem in stems for p in (ROOT / "assets").glob(f"{stem}_*.png")]
    sources += [ROOT / "shared" / f"{stem}.h" for stem in (*stems, "blimp_atlas", "blimp_extra_atlas", "cuphead_atlas")]
    sources += [HERE / f"pack_{n}.py" for n in ("wally", "clown", "baroness", "grim", "djimmi")] + [HERE / "mug_tiles.inc"]
    return all(p.is_file() for p in sheets) and min(p.stat().st_mtime for p in sheets) > max(
        p.stat().st_mtime for p in sources)


def build(out):
    if up_to_date(out):
        return print("wally: hojas al dia")
    out.mkdir(parents=True, exist_ok=True)
    pack_baroness.pieces, pack_baroness.SPLIT = whole_pieces, SPLIT
    tab, boss, scenery = Tables(), Atlas("wally_atlas"), Atlas("wally_bg_atlas")

    sheets, *tables = pack(boss, GROUPS, out, {})
    bg_sheets, *bg_tables = pack(scenery, BG_GROUPS, out, loops(scenery, "render_wally.cpp", stretch=2))
    for space, (frames, parts, first) in (("wally_art", tables), ("wally_bg", bg_tables)):
        tab.add(space, "SpriteFrame", "frames", frames)
        tab.add(space, "SpritePart", "parts", parts)
        tab.add(space, "uint16_t", "first", first)

    plane = pack_djimmi.Packer()
    plane_tables = pack_djimmi.plane(plane, out)
    plane.number()
    plane.spot = {k: (page + len(sheets), u, v) for k, (page, u, v) in plane.spot.items()}
    clips = ""
    for name, rows_of, frames, mugs in plane_tables():
        def rows(lines):
            return [tuple(map(int, re.findall(r"-?\d+", line))) for line in lines]
        clips += clip_table(f"{name}_clips", rows_of)
        tab.add("wally_plane", "SpriteFrame", f"{name}_frames", rows(frames))
        if name == "main":
            tab.add("wally_plane", "SpriteFrame", "mug_frames", rows(mugs))
    segments, at = [], len(sheets)
    for name in ("Common", "Cuphead", "Mugman", "Super"):
        segments.append((name.lower(), at))
        at += len(plane.sheets[name])
    write_sheets("wally_atlas", [(s.pixels(), UNIT, TEXEL) for s in sheets] + [(s.pixels(), *s.scale) for s in plane.order], out)
    write_sheets("wally_bg_atlas", [(s.pixels(), UNIT, TEXEL) for s in bg_sheets], out)
    (out / "wally.tab").write_bytes(tab.data)
    print(f"avion: {len(plane.order)} hojas, {segments}; wally.tab: {len(tab.data)} bytes")

    text = "#pragma once\n// platforms/psp/pack_wally.py. Include atlas_types.h first.\n"
    for space, atlas, pages in (("wally_art", boss, at), ("wally_bg", scenery, len(bg_sheets))):
        text += f"namespace {space} {{\nconstexpr int pages = {pages};\nenum Clip {{ {', '.join(atlas.names)} }};\n"
        text += clip_table("clips", atlas.clips, atlas.names) + tab.declare(space) + "}\n"
    text += "namespace wally_plane {\n// Primera hoja de cada grupo; las del super, a 1/4, van al final.\nconstexpr int "
    text += ", ".join(f"{name} = {first}" for name, first in segments) + ";\n" + clips + tab.declare("wally_plane") + "}\n"
    text += tab.text()
    target = HERE / "wally_sheets.h"
    if not target.is_file() or target.read_text(encoding="utf8") != text:
        target.write_text(text, encoding="utf8", newline="\n")
    for sheet in out.glob("wally_*.gu"):  # encode() leaves the equal ones alone; they are fresh too
        sheet.touch()


if __name__ == "__main__":
    build(Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets")
