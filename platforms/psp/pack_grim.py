"""Grim Matchstick's sheets for the PSP: assets/grim_*.png repacked at the size of the console's screen.

    python platforms/psp/pack_grim.py [assets folder of the console]

One texel per pixel and sprites cut into several rectangles, as in pack_baroness.py. Four things of its own:

- What is on screen in the same instant shares a sheet, frame by frame: the four bands of the tower, the three heads...
  so each step of an animation asks for one sheet instead of four.
- The clouds that scroll are cut from their loop, so the end of one copy already carries the start of the next.
- The night tower and the two lightning versions of every night cloud are the same drawings in other colours. They are
  not stored: `night_tones` says how to repaint the palette (palette_tone.h).
- The two curtains of rain in front of everything are one: `RainNear` already has `RainFront` under it.

Writes grim_atlas_N.gu, grim_bg_atlas_N.gu and grim_sheets.h. Clips and frames are the ones in shared/grim_atlas.h and
shared/grim_bg_atlas.h; `parts` says where the pieces of each frame are.
"""
from pathlib import Path
import re
import sys
from types import SimpleNamespace
import numpy as np
from PIL import Image
from pack_clown import INK, SIDE, Atlas, encode
import pack_baroness
from pack_baroness import TEXEL, UNIT, Sheet

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
SPLIT = 900  # Texels a cut has to save. Smaller pieces also fill the sheets better: 52 instead of 70.

# Each line is drawn at the same time. `+`: clips that advance together, taken frame by frame.
GROUPS = """
CloudAUp CloudAOn CloudAOnTop CloudAOff CloudAOffTop CloudADown CloudADownTop CloudBUp CloudBOn CloudBOnTop CloudBOff
CloudBOffTop CloudBDown CloudBDownTop CloudCUp CloudCOn CloudCOnTop CloudCOff CloudCOffTop CloudCDown CloudCDownTop

Idle
PeashotIn PeashotIdle PeashotOut
Zinger EyeRings EyeSmokeA EyeSmokeB Ring PinkRing Meteor MeteorSmoke Dash
MeteorStart MeteorLoop MeteorEnd MeteorAttack MeteorBack MeteorOut
Tail
Intro

SideFly
SideLand+LandTop
SideMain+MainTop
TongueIn Tongue FireStart FireLoop FireEnd SmokeStart SmokeLoop SmokeEnd
Leader MarcherA MarcherB MarcherC CrouchStart CrouchLoop CrouchEnd JumpStart JumpLoop
SideBurn+BurnTop+BurnBack

HeadLow+Heads+HeadTop+Body
Spittle OrbStart Orb OrbPop Spark
LowShotUp
LowShotDown
TopShotUp
TopShotDown
WarnOneIn WarnOne BlowOneIn BlowOne WarnTwoIn WarnTwo BlowTwoIn BlowTwo
TorchOut
FlameStart Flame FlameEnd
HeadsBurn
"""
BG_GROUPS = """
SkyA SkyB Far5A Far5B Far4A Far4B Far3A Far3B Far2A Far2B Far1A Far1B Near3A Near3B Near2A Near2B Near1A Near1B
SpireA+SpireB+SpireC+SpireD
Grow
NightSkyA NightSkyB NightFar4A NightFar4B NightFar5A NightFar5B NightNear3A NightNear3B NightNear2A NightNear2B
NightNear1A NightNear1B
RainBack
RainNear
BoltA BoltB BoltC BoltD BoltE BoltF BoltG BoltH BoltI BoltJ
Portrait
"""
SCENERY = re.compile(r"(Night)?(Sky|Far|Near)")
MARGIN = 2 * UNIT
NIGHT = "Sky Far4 Far5 Near3 Near2 Near1".split()  # The order of `night_tones`
MISSING = re.compile(r"DarkSpire|Night\w+Flash|RainFront")


def rects_of(atlas, line):
    """The drawings of a line, in the order in which they are seen."""
    for item in line.split():
        ranges = [atlas.clips[atlas.names.index(name)][:2] for name in item.split("+")]
        for n in range(max(count for _, count in ranges)):
            for start, count in ranges:
                if n < count:
                    yield atlas.frames[start + n][:5], item


def loops(atlas, renderer="render_grim.cpp", stretch=0):
    """{rectangle: (pieces, width)} of the layers of a renderer that repeat (ScrollingSprite).

    `stretch`: rounding may leave the last half this many pixels short of the next copy; its border fills them."""
    source = (ROOT / "shared" / renderer).read_text(encoding="utf8")
    found = {}
    for name, width in re.findall(r"\{bg::(\w+)A, [^,]+, [^,]+, (\d+)\}", source):
        width = int(width)
        halves = [atlas.frames[atlas.clips[atlas.names.index(name + half)][0]] for half in "AB"]
        halves = [row for row in halves if row[3] > 1]
        start, top = halves[0][5], min(row[6] for row in halves)
        last = halves[-1]
        lap = width - (last[5] - start + last[3])
        lap = lap if 0 < lap <= stretch else 0
        tall = max(row[6] + row[4] for row in halves) - top
        # What the PC draws: copies on top of each other, in this order.
        strip = Image.new("RGBA", (width + 2 * MARGIN, tall))
        for copy in (-1, 0, 1):
            for page, x, y, w, h, ox, oy in halves:
                layer = Image.new("RGBA", strip.size)
                half, at = atlas.page(page).crop((x, y, x + w, y + h)), MARGIN + ox - start + copy * width
                if lap and ox == last[5]:
                    layer.paste(half, (at + lap, oy - top))
                layer.paste(half, (at, oy - top))
                strip.alpha_composite(layer)
        for i, row in enumerate(halves):
            left = row[5] - start
            wide = (halves[i + 1][5] - start if i + 1 < len(halves) else min(width, left + row[3] + lap)) - left
            box = MARGIN + left - UNIT, row[6] - top, MARGIN + left + up(wide) + UNIT, row[6] - top + row[4]
            found[row[:5]] = cut_loop(np.asarray(strip.crop(box)), wide), wide
    return found


def cut_loop(pixels, wide):
    """Like cut_sprite, with UNIT real pixels at each side."""
    tall, across = pixels.shape[0], pixels.shape[1]
    ink = (pixels[..., 3] >= INK)[:, UNIT:-UNIT]
    ink = np.pad(ink, ((0, up(tall) - tall), (0, 0))).reshape(-1, UNIT, ink.shape[1] // UNIT, UNIT).any((1, 3))
    pixels = np.pad(pixels, ((UNIT, up(tall) - tall + UNIT), (0, 0), (0, 0)), mode="edge")
    size = across // UNIT * TEXEL, pixels.shape[0] // UNIT * TEXEL
    small = np.asarray(Image.fromarray(pixels).resize(size, Image.Resampling.LANCZOS))
    small = small[TEXEL - 1:1 - TEXEL, TEXEL - 1:1 - TEXEL]
    return [pack_baroness.Piece(small, cell, (wide, tall)) for cell in whole_pieces(ink)]


def up(value):
    return -(-value // UNIT) * UNIT


def curtains(atlas):
    """Pixels of RainNear over RainFront, frame by frame: {rectangle of RainNear: (pixels, ox, oy)}."""
    found = {}
    for n in range(atlas.clips[atlas.names.index("RainNear")][1]):
        under, over = (sprite(atlas, clip, n) for clip in ("RainFront", "RainNear"))
        ox, oy = min(under[1], over[1]), min(under[2], over[2])
        size = [max(a[1 + i] + a[0].shape[1 - i] for a in (under, over)) - (ox, oy)[i] for i in (0, 1)]
        canvas = Image.new("RGBA", size)
        for pixels, x, y in (under, over):
            layer = Image.new("RGBA", size)
            layer.paste(Image.fromarray(pixels.astype(np.uint8)), (x - ox, y - oy))
            canvas.alpha_composite(layer)
        start = atlas.clips[atlas.names.index("RainNear")][0]
        found[atlas.frames[start + n][:5]] = canvas, ox, oy
    return found


def whole_pieces(mask, cut=pack_baroness.pieces):
    """What is wider than a sheet goes in columns that fit."""
    out, step = [], (SIDE - 2 - TEXEL) // TEXEL
    columns = -(-mask.shape[1] // step)
    for i in range(columns):
        x0, x1 = mask.shape[1] * i // columns, mask.shape[1] * (i + 1) // columns
        out += [(x0 + a, y0, x0 + b, y1) for a, y0, b, y1 in cut(mask[:, x0:x1])]
    return out


def fits(drawings, limit, before=()):
    """The pieces in at most `limit` new sheets after `before`, tallest first. None if there is no room."""
    sheets = [copy_of(s) for s in before]
    for piece in sorted((p for cut in drawings for p in cut), key=lambda p: -p.th):
        if any(s.place(piece) for s in sheets):
            continue
        if len(sheets) >= limit + len(before):
            return None
        sheets.append(Sheet())
        assert sheets[-1].place(piece)
    return sheets


def copy_of(sheet):
    twin = Sheet()
    twin.sky, twin.items = sheet.sky.copy(), list(sheet.items)
    return twin


def fill(steps, loose, ordered):
    """Sheets for a line. In a long animation each pair takes as many consecutive steps as it can hold."""
    if not ordered:
        return fits(steps, 99, loose)
    done, at = [], 0
    while at < len(steps):
        end, best = at + 1, fits(steps[at:at + 1], 2, loose)
        while end < len(steps):
            more = fits(steps[at:end + 1], 2, loose)
            if more is None:
                break
            end, best = end + 1, more
        done += best
        at, loose = end, []
    return done


def pack(atlas, groups, space, out, tab=None):
    blank = {n for n in atlas.names if MISSING.match(n)}
    listed = [line for line in groups.strip().splitlines() if line]
    named = {n for line in listed for n in re.split(r"[\s+]+", line)}
    assert named | blank == set(atlas.names) and not named & blank, sorted(set(atlas.names) - named - blank)
    where, sheets, loose = {}, [], []
    looped, merged = (loops(atlas), curtains(atlas)) if space == "grim_bg" else ({}, {})
    for line in listed:
        steps = []
        for rect, item in rects_of(atlas, line):
            if rect not in where:
                if rect in looped:
                    where[rect] = looped[rect][0]
                elif rect in merged:
                    image = merged[rect][0]  # passes for an atlas of one page
                    whole = SimpleNamespace(page=lambda number, image=image: image)
                    where[rect] = pack_baroness.cut_sprite(whole, (0, 0, 0, *image.size), None, False)
                else:
                    where[rect] = pack_baroness.cut_sprite(atlas, rect, None, False) if rect[3] else []
                steps.append(where[rect])
        area = sum(p.tw * p.th for cut in steps for p in cut)
        made = fill(steps, loose, area > 2 * SIDE * SIDE and not SCENERY.match(line))
        sheets[len(sheets) - len(loose):] = made
        loose = made[-1:]  # The next line finishes the sheet that this one left half empty.
    for old in out.glob(f"{atlas.stem}_*.gu"):
        if int(old.stem.rsplit("_", 1)[1]) >= len(sheets):
            old.unlink()
    spot, units = {}, SIDE * UNIT // TEXEL  # 512 texels are 1365.33 units: grim_stage.h sets the exact scale.
    for number, sheet in enumerate(sheets):
        encode(sheet.pixels(), (units, units), out / f"{atlas.stem}_{number}.gu")
        for piece, x, y in sheet.items:
            spot[id(piece)] = number, (x + 1) * UNIT // TEXEL, (y + 1) * UNIT // TEXEL
    parts, first, begins = ["{0,0,0,0,0,0,0,0}"], [], {None: 0}
    keep, rows, clips = [None], [(0,) * 7], []  # The missing clips share one empty frame.
    for name, (start, count, fps, loop) in zip(atlas.names, atlas.clips):
        if name in blank:
            clips.append((0, 1, fps, loop))
            continue
        clips.append((len(rows), count, fps, loop))
        rows += atlas.frames[start:start + count]
        keep += [row[:5] for row in atlas.frames[start:start + count]]
    for rect in keep:
        found = where.get(rect) or []
        key = rect if found else None
        if key not in begins:
            begins[key] = len(parts)
            for i, p in enumerate(found):
                number, u, v = spot[id(p)]
                parts.append(f"{{{number},{int(i + 1 < len(found))},{u},{v},{p.w},{p.h},{p.dx},{p.dy}}}")
        first.append(begins[key])
    page = {rect: spot[id(cut[0])][0] if cut else 0 for rect, cut in where.items()}
    # Empty drawings keep one unit so that nobody divides by zero.
    frames = []
    for row, key in zip(rows, keep):
        w, h, ox, oy = row[3:]
        if key in looped:
            w = looped[key][1]
        elif key in merged:
            image, ox, oy = merged[key]
            w, h = image.size
        frames.append(f"{{{page.get(key, 0)},0,0,{max(1, w)},{max(1, h)},{ox},{oy}}}")

    def table(kind, name, rows, each):
        if tab:
            tab.add(space, kind, name, [tuple(map(int, re.findall(r"-?\d+", str(row)))) for row in rows])
            return ""
        return f"inline constexpr {kind} {name}[] = {{\n" + "".join(
            ",".join(map(str, rows[i:i + each])) + ",\n" for i in range(0, len(rows), each)) + "};\n"

    body = f"namespace {space} {{\nconstexpr int pages = {len(sheets)};\n"
    body += "enum Clip { " + ", ".join(atlas.names) + " };\ninline constexpr SpriteAnimDef clips[] = {\n"
    body += "".join(f"{{{a},{b},{fps},{loop}}}, // {n}\n" for (a, b, fps, loop), n in zip(clips, atlas.names)) + "};\n"
    body += table("SpriteFrame", "frames", frames, 5)
    body += table("SpritePart", "parts", parts, 4) + table("uint16_t", "first", first, 24)
    if tab:
        body += tab.declare(space)
    full = sum(p.tw * p.th for s in sheets for p, _, _ in s.items) / (SIDE * SIDE * len(sheets))
    print(f"{atlas.stem}: {len(sheets)} hojas, {full:.0%} ocupado, {len(parts)} piezas para {len(where)} dibujos", flush=True)
    return body


def sprite(atlas, clip, n=0, half=False):
    """(pixels, ox, oy) of a frame; `half`, at the size of the lightning versions."""
    _, x, y, w, h, ox, oy = row = atlas.frames[atlas.clips[atlas.names.index(clip)][0] + n]
    image = atlas.page(row[0]).crop((x, y, x + w, y + h))
    if half:
        canvas = Image.new("RGBA", (w + ox % 2 + (w + ox) % 2, h + oy % 2 + (h + oy) % 2))
        canvas.paste(image, (ox % 2, oy % 2))
        image, ox, oy = canvas.resize((canvas.width // 2, canvas.height // 2), Image.Resampling.BOX), ox // 2, oy // 2
    return np.asarray(image).astype(np.float32), ox, oy


def fit(pairs):
    """The 3x4 matrix that turns the colours of one drawing into those of its twin, and its mean error."""
    x, y = [], []
    for (a, ax, ay), (b, bx, by) in pairs:
        left, top = max(ax, bx), max(ay, by)
        w = min(ax + a.shape[1], bx + b.shape[1]) - left
        h = min(ay + a.shape[0], by + b.shape[0]) - top
        if w <= 0 or h <= 0:
            continue
        a = a[top - ay:top - ay + h, left - ax:left - ax + w]
        b = b[top - by:top - by + h, left - bx:left - bx + w]
        both = (a[..., 3] > 90) & (b[..., 3] > 90)
        x.append(a[both][:, :3])
        y.append(b[both][:, :3])
    x, y = np.concatenate(x), np.concatenate(y)
    x = np.concatenate([x, np.ones((len(x), 1), np.float32)], 1)
    # A little pull towards zero: the grey clouds do not tell one channel from another.
    pull = np.diag([len(x) * .5] * 3 + [0]).astype(np.float32)
    matrix = np.linalg.solve(x.T @ x + pull, x.T @ y).T
    return matrix, float(np.sqrt(((x @ matrix.T - y) ** 2).mean()))


def tones(atlas):
    rows = []
    # DarkSpire, then each night layer under the first and the second flash.
    pairs = [(sprite(atlas, "Spire" + band, n), sprite(atlas, "DarkSpire" + band, n)) for band in "ABCD" for n in range(0, 180, 9)]
    rows.append(("la torre de noche", *fit(pairs)))
    for flash in ("One", "Two"):
        for layer in NIGHT:
            # Halves that do not overlap: a lightning version may hold in one what the night keeps in two.
            pairs = [(sprite(atlas, f"Night{layer}{a}", half=True), sprite(atlas, f"Night{layer}Flash{flash}{b}"))
                     for a in "AB" for b in "AB"]
            rows.append((f"Night{layer} con Flash{flash}", *fit([p for p in pairs if min(p[0][0].shape[1], p[1][0].shape[1]) > 4])))
    print("paletas de noche, error medio por canal (0 a 255):", ", ".join(f"{e:.1f}" for _, _, e in rows))
    lines = ["{{" + ",".join("{" + ",".join(f"{v:.4f}f" for v in line) + "}" for line in m) + f"}}}}, // {n}\n" for n, m, _ in rows]
    return ("// DarkSpire; las capas de noche (Sky, Far4, Far5, Near3, Near2, Near1) con el primer destello y con el segundo.\n"
            "inline constexpr PaletteTone night_tones[] = {\n" + "".join(lines) + "};\n")


def up_to_date(out):
    header = HERE / "grim_sheets.h"
    if not header.is_file():
        return False
    counts = re.findall(r"constexpr int pages = (\d+);", header.read_text(encoding="utf8"))
    stems = "grim_atlas", "grim_bg_atlas"
    sheets = [out / f"{stem}_{i}.gu" for stem, n in zip(stems, counts) for i in range(int(n))] + [out / "grim.tab"]
    sources = [p for stem in stems for p in (ROOT / "assets").glob(f"{stem}_*.png")]
    sources += [ROOT / "shared" / f"{stem}.h" for stem in stems]
    sources += [Path(__file__), HERE / "pack_clown.py", HERE / "pack_baroness.py"]
    return all(p.is_file() for p in sheets) and min(p.stat().st_mtime for p in sheets) > max(
        p.stat().st_mtime for p in sources)


def build(out):
    if up_to_date(out):
        return print("grim: hojas al dia")
    from pack_wally import Tables
    out.mkdir(parents=True, exist_ok=True)
    pack_baroness.pieces, pack_baroness.SPLIT = whole_pieces, SPLIT
    scenery = Atlas("grim_bg_atlas")
    tab = Tables("grim")
    text = "#pragma once\n// platforms/psp/pack_grim.py. Include atlas_types.h first.\n"
    text += pack(Atlas("grim_atlas"), GROUPS, "grim_art", out, tab) + "}\n"
    text += pack(scenery, BG_GROUPS, "grim_bg", out, tab) + tones(scenery) + "}\n" + tab.text()
    (out / "grim.tab").write_bytes(tab.data)
    print(f"grim.tab: {len(tab.data)} bytes", flush=True)
    target = HERE / "grim_sheets.h"
    if not target.is_file() or target.read_text(encoding="utf8") != text:
        target.write_text(text, encoding="utf8", newline="\n")
    for sheet in out.glob("grim_*.gu"):  # encode() leaves the equal ones alone; they are fresh too
        sheet.touch()


if __name__ == "__main__":
    build(Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets")
