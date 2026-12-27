"""Djimmi's sheets for the PSP: one texel per pixel, grouped by phase, in a bank that swaps phases while you fight.

    python platforms/psp/pack_djimmi.py [assets folder of the console]

Same method as pack_clown.py. Djimmi has twice as much art, so it does not fit in memory at once: djimmi.bnd (DLZ3)
keeps the pages in SEGMENTS order and phase_bank.h only holds what the current phase and the next one draw.

Two savings that the PC sheets do not have:
  * the shaded copies (BlockDark*, BricksDark...) are the lit ones times a fixed lamp, so they become a small grid of
    vertex colours (`shades`);
  * of the plane only the clips that this fight uses are kept, with Mugman's own drawings beside Cuphead's.

Writes djimmi.bnd, djimmi_super.bnd, djimmi.tab, djimmi_sheets.h. The dunes are in pack_djimmi_dunes.py.
"""
from concurrent.futures import ProcessPoolExecutor
from functools import lru_cache
from pathlib import Path
import re
import struct
import sys
import lz4.block
import numpy as np
from PIL import Image
import pack_bands
from pack_clown import HERE, INK, ROOT, SHARP, SIDE, palette_of, up

SOFT = (4, 1)  # What is blurry already, or drawn at twice its size.
HALF = (2, 1)  # Drawn at twice its size: 0.75 texels per pixel.

# (segment, scale, clips that are seen together). A page never mixes segments.
GROUPS = [
    ("Common", SHARP, "PuffA PuffB PuffC ShrinkFx Magnet MagnetZap MagnetPop MagnetTrailA MagnetTrailB MagnetTrailC "
     "MagnetTrailD MagnetTrailE MagnetTrailF Bomb Blast BlastDust GrowFx HitDust HitSpark ParrySpark Carpet"),
    ("Chest", SHARP, "WaitBody AppearBody AppearEndBody AppearEndTop"),
    ("Chest", SHARP, "IdleBody ChestOutBody ChestOutBox ChestOutUnder"),
    ("Chest", SHARP, "ChestInBody ChestInBox ChestInLid ChestBox ChestLid"),
    ("Chest", SHARP, "SkullBody ChestIdleBody"),
    ("Chest", SHARP, "SwordBoil SwordBoilPink SwordSpin SwordSpinPink SwordAttack SwordAttackPink SwordFx SwordFxPink"),
    ("Chest", SHARP, "Gems GobletA GobletB RingA RingB RingC Blue Green Yellow Rose Sphinx SphinxSplit SphinxFx "
     "SplitLeft SplitRight HalfLeft HalfRight Cat CatPink"),
    ("Chest", SHARP, "SkullIn SkullInFlames Skull SkullFlames"),
    ("Chest", SHARP, "MeditateBody Puff PuffLoop"),
    ("Coffin", SHARP, "BlockA BlockB BlockC BlockD BlockE Saw SawDark BaseA BaseB"),
    ("Coffin", SHARP, "HeadPop"),
    ("Coffin", SHARP, "TombIn TombInUnder TombOpen"),
    ("Coffin", SHARP, "TombHole"),
    ("Coffin", SHARP, "TombClose TombCry"),
    ("Coffin", SHARP, "GoopIn Goop GoopDeath EyeTop EyeBottom"),
    ("Coffin", SHARP, "GoopAttack GoopStars"),
    ("Coffin", SHARP, "Classic ClassicPurple Chomper ChomperPurple Grabby GrabbyPurple MummyPop ConfettiA1 "
     "ConfettiA1Purple ConfettiA2 ConfettiA2Purple ConfettiB1 ConfettiB1Purple ConfettiB2 ConfettiB2Purple "
     "ConfettiC1 ConfettiC1Purple ConfettiC2 ConfettiC2Purple"),
    ("Puppet", SHARP, "HeadTurnBody HeadRollBody Spiral MorphBody MorphTop MorphUnder"),
    ("Puppet", SHARP, "PuppetInBody"),
    ("Puppet", SHARP, "PuppetIdleBody"),
    ("Puppet", SHARP, "AimInBody AimBody AimOutBody Spark"),
    ("Puppet", SHARP, "HatIdle HatIn HatAttack HatFx HatBoil HatOut Ghost GhostPink Stream StreamTail ChildA ChildB "
     "ChildC ChildFx"),
    ("Puppet", SHARP, "PuppetDeathBody"),
    ("Puppet", SHARP, "HandPuppetBody HandPuppetLoopBody StringA StringB Dino Robot Rock"),
    ("Puppet", SHARP, "TinyIn TinyDance TinyWarnUp TinyWarnUpSmokeA TinyWarnUpSmokeB TinyWarnDown TinyWarnDownSmokeA "
     "TinyWarnDownSmokeB TinyBoil TinyString TinyDeath TinyDead TinyAim0 TinyAim1 TinyAim2 TinyAim3 TinyAim4 "
     "TinyShoot0 TinyShoot1 TinyShoot2 TinyShoot3 TinyShoot4 TinyShootHead0 TinyShootHead1 TinyShootHead2 "
     "TinyShootHead3 TinyShootHead4 TinyTurn0 TinyTurn1 TinyTurn2 TinyTurn3 TinyShot TinyShotPink TinyShotFx "
     "SparkBlueA SparkBlueB SparkRedA SparkRedB"),
    ("Giant", SHARP, "GiantInBody"),
    ("Giant", SHARP, "GiantSettleBody GiantIdleBody"),
    ("Giant", SHARP, "GiantAttackBody"),
    ("Giant", SHARP, "PyramidIdle PyramidOpen PyramidWarn PyramidShootIn PyramidShoot PyramidEnd Laser StoneIn Stone "
     "StoneInPink StonePink"),
    ("Giant", HALF, "HandBack HandFront"),
    ("Giant", SHARP, "GiantDeathBody GiantPuff"),
]
# The giant stands at (330, 0) and does not fit on the screen: what is beyond the border, with room for a shake.
GIANT = 640 - 330 + 24, 360 + 24
SEGMENTS = ["Scenery", "Common", "Cuphead", "Mugman", "Chest", "Coffin", "Puppet", "Giant", "Super"]
SHARED = ("explo_atlas_0", "ui_atlas_0", "ui_atlas_1", "ui_atlas_2", "ui_atlas_3", "ui_atlas_4")  # Titles and explosions.

# The plane. blimp_atlas ids come from the C++ constants. The poses go up to 21 (Intro); from 22 on they are Mugman's
# entrance as second player and Chalice's.
PLANE_MAIN = {"BL_BASE_PL": range(22), "BL_BASE_PLS": range(22), "BL_BASE_PW": (1, 2, 3, 7), "BL_BASE_PD": (1, 2),
              "BSZ_MUZZLE": (0,)}
PLANE_EXTRA = {"BX_SUPER_INTRO": (0,), "BX_EX_FIRE_INTRO": (0,), "BX_EX_FIRE_LOOP": (0,), "BX_EX_INTRO": (0,),
               "BX_EX_LOOP": (0,), "BX_SUPER_EXPLODE": (0,), "BX_SUPER_BOOM": (0,), "BX_SHRUNK_A": (0,),
               "BX_SHRUNK_B": (0,), "BLX_BASE_C_BOMB": range(22)}
PLANE_PARRY = {"ANIM_PARRY_FX": (0,), "ANIM_PARRY_FX_B": (0,)}
PLANE_SOFT = ("BX_SUPER_EXPLODE", "BX_SUPER_BOOM")  # Smoke of up to 1624 units: it would not fit in a sheet.


class Table:
    """Clips and frames of a generated header, whatever its format, and the pages they point to."""

    def __init__(self, stem):
        self.stem, self.text = stem, (ROOT / "shared" / f"{stem}.h").read_text(encoding="utf8")
        self.clips = [(int(a), int(b), fps, loop) for a, b, fps, loop in
                      re.findall(r"^\s*\{\s*(\d+),\s*(\d+),\s*([\d.]+f),\s*(\w+)\s*\}", self.text, re.M)]
        self.frames = [tuple(map(int, row)) for row in re.findall(
            r"^\s*\{\s*(\d+),\s*(-?\d+),\s*(-?\d+),\s*(\d+),\s*(\d+),\s*(-?\d+),\s*(-?\d+)\s*\}", self.text, re.M)]
        assert max(a + b for a, b, _, _ in self.clips) == len(self.frames), stem

    @property
    def names(self):
        return re.search(r"enum Clip \{([^}]+)\}", self.text)[1].replace(",", " ").split()

    def value(self, name):
        return int(re.search(rf"\b{name} = (\d+)", self.text)[1])

    @lru_cache(None)
    def page(self, number):
        path = next(p for p in (ROOT / "assets" / f"{self.stem}_{number}.{ext}" for ext in ("qoi", "png")) if p.is_file())
        with Image.open(path) as image:
            return image.convert("RGBA")

    def crop(self, row):
        page, x, y, w, h = row[:5]
        return self.page(page).crop((x, y, x + w, y + h))


class Cut:
    """One trimmed sprite and the texels it becomes. `scale` is (units, texels) for both axes."""

    def __init__(self, image, scale, bleed=False, exact=None):
        box = image.getchannel("A").point(lambda a: 255 if a >= INK else 0).getbbox()
        self.empty = box is None
        if self.empty:
            return
        units, texels = self.scale = scale
        if exact:  # Mugman's drawings are already small: `exact` is their size in units.
            box, image = (0, 0, *exact), image
        self.dx, self.dy = box[0], box[1]
        self.w, self.h = up(box[2] - box[0], units), up(box[3] - box[1], units)
        self.tw, self.th = self.w // units * texels, self.h // units * texels
        if exact:
            size = max(1, round(exact[0] * texels / units)), max(1, round(exact[1] * texels / units))
            small = image.resize(size, Image.Resampling.LANCZOS)
            self.image = Image.new("RGBA", (self.tw, self.th))
            self.image.paste(small, (0, 0))
            return
        if bleed:  # Scenery reaches its border: go on with the same colour instead of fading out.
            image = Image.fromarray(np.pad(np.asarray(image), ((0, units), (0, units), (0, 0)), mode="edge"))
        self.image = image.crop((self.dx, self.dy, self.dx + self.w, self.dy + self.h)).resize(
            (self.tw, self.th), Image.Resampling.LANCZOS)


class Sheet:
    """Skyline packer, as in pack_clown.py, with one scale for both axes."""

    def __init__(self, scale):
        self.scale, self.sky, self.cuts = scale, [0] * SIDE, []

    def place(self, cut):
        step = self.scale[1]
        w, h = cut.tw + 2, cut.th + 2
        best = None
        for x in range(step - 1, SIDE - w + 1, step):
            top = up(max(self.sky[x:x + w]) + 1, step) - 1
            if top + h <= SIDE and (best is None or top < best[0]):
                best = top, x
        if best is None:
            return False
        y, x = best
        self.sky[x:x + w] = [y + h] * w
        self.cuts.append((cut, x, y))
        return True

    paper = 0, 0, 0, 0

    def pixels(self):
        sheet = np.full((SIDE + 8, SIDE + 8, 4), self.paper, np.uint8)
        for cut, x, y in self.cuts:
            sheet[y:y + cut.th + 2, x:x + cut.tw + 2] = np.pad(np.asarray(cut.image), ((1, 1), (1, 1), (0, 0)), mode="edge")
        return sheet[:SIDE, :SIDE]


class Packer:
    def __init__(self):
        self.where, self.sheets = {}, {name: [] for name in SEGMENTS}

    def add(self, segment, scale, items):
        """items: {key: Cut}. The small ones finish the last sheet of the segment before opening another."""
        sheets, mine = self.sheets[segment], []
        loose = sheets[-2:]

        def order(item):  # Taller than half a sheet: only the width matters, the widest first to pair it with a narrow one.
            cut = item[1]
            return (2, 0) if cut.empty else (0, -cut.tw) if cut.th > SIDE // 2 else (1, -cut.th)
        for key, cut in sorted(items.items(), key=order):
            if cut.empty:
                self.where[key] = None
                continue
            room = mine + [s for s in loose if s.scale == scale and s not in mine]
            sheet = next((s for s in room if s.place(cut)), None)
            if sheet is None:
                sheet = Sheet(scale)
                sheets.append(sheet)
                assert sheet.place(cut), key
            if sheet not in mine:
                mine.append(sheet)
            self.where[key] = sheet, cut

    def alone(self, segment, key, cut, paper):
        """A sheet for a single drawing, in the middle, on `paper`."""
        sheet = Sheet(cut.scale)
        sheet.paper = paper
        step = cut.scale[1]
        sheet.cuts = [(cut, up((SIDE - cut.tw) // 2, step) - 1, up((SIDE - cut.th) // 2, step) - 1)]
        self.sheets[segment].append(sheet)
        self.where[key] = sheet, cut

    def number(self):
        self.order = [sheet for name in SEGMENTS for sheet in self.sheets[name]]
        self.spot = {}
        for page, sheet in enumerate(self.order):
            units, texels = sheet.scale
            for cut, x, y in sheet.cuts:
                self.spot[id(cut)] = page, (x + 1) * units // texels, (y + 1) * units // texels

    def row(self, key, ox, oy):
        found = self.where[key]
        if found is None:
            return "{0,0,0,0,0,0,0}"
        cut = found[1]
        page, u, v = self.spot[id(cut)]
        return f"{{{page},{u},{v},{cut.w},{cut.h},{ox + cut.dx},{oy + cut.dy}}}"


def table_text(kind, name, clips, rows):
    text = f"inline constexpr SpriteAnimDef {name}[] = {{\n" + "".join(
        f"{{{a},{b},{fps},{loop}}},\n" for a, b, fps, loop in clips) + "};\n"
    if rows is None:
        return text
    return text + f"inline constexpr SpriteFrame {kind}[] = {{\n" + "".join(
        ",".join(rows[i:i + 5]) + ",\n" for i in range(0, len(rows), 5)) + "};\n"


# ---- Shades: dark drawing = lit drawing * lamp(x, y), with the lamp on a grid of (COLS+1) x (ROWS+1) corners.
COLS, ROWS = 6, 4


def lamp(lit, dark):
    """Least squares over the opaque pixels of every frame of the clip, relative to the box of its first frame."""
    corners = (COLS + 1) * (ROWS + 1)
    normal, target = np.zeros((corners, corners)), np.zeros(corners)
    for a, b in zip(lit, dark):
        a, b = np.asarray(a, np.float64), np.asarray(b, np.float64)
        h, w = a.shape[:2]
        yy, xx = np.nonzero((a[..., 3] > 200) & (b[..., 3] > 200))
        pick = slice(None, None, max(1, len(yy) // 20000))
        yy, xx = yy[pick], xx[pick]
        l, d = a[yy, xx, :3].sum(1), b[yy, xx, :3].sum(1)
        u, v = xx / w * COLS, yy / h * ROWS
        i, j = np.minimum(u.astype(int), COLS - 1), np.minimum(v.astype(int), ROWS - 1)
        fu, fv = u - i, v - j
        rows = np.zeros((len(yy), corners))
        n = np.arange(len(yy))
        for di, dj, k in ((0, 0, (1 - fu) * (1 - fv)), (1, 0, fu * (1 - fv)), (0, 1, (1 - fu) * fv), (1, 1, fu * fv)):
            rows[n, (j + dj) * (COLS + 1) + i + di] = k * l
        normal += rows.T @ rows
        target += rows.T @ d
    # A little pull towards the mean for the corners that no opaque pixel reaches.
    mean = target.sum() / max(1e-9, normal.sum())
    pull = normal.trace() / corners * .002
    return np.linalg.solve(normal + np.eye(corners) * pull, target + pull * mean).clip(.3, 1.12)


def shade_rows(table, names, pairs):
    """{clip: corners}. Corners above 1 cannot be drawn, so there the dark sheet is the one that is kept."""
    out = {}
    for name, dark in pairs:
        start, count = table.clips[names.index(name)][:2]
        other = table.clips[names.index(dark)][0]
        lit, shaded = [], []
        for k in range(0, count, max(1, count // 4)):
            p, q = table.frames[start + k], table.frames[other + k]
            box = min(p[5], q[5]), min(p[6], q[6])
            size = max(p[5] + p[3], q[5] + q[3]) - box[0], max(p[6] + p[4], q[6] + q[4]) - box[1]
            for row, pile in ((p, lit), (q, shaded)):
                paper = Image.new("RGBA", size)
                paper.paste(table.crop(row), (row[5] - box[0], row[6] - box[1]))
                pile.append(paper)
        grid = lamp(lit, shaded)
        error = [np.abs(np.asarray(a, np.float32)[..., :3] * upsample(grid, a.size)[..., None] - np.asarray(b, np.float32)[..., :3])
                 [(np.asarray(a)[..., 3] > 200) & (np.asarray(b)[..., 3] > 200)].mean() for a, b in zip(lit, shaded)]
        print(f"  {name}: sombra {grid.min():.2f} a {grid.max():.2f}, error {np.mean(error):.1f}/255")
        out[name] = grid
    return out


def upsample(grid, size):
    w, h = size
    u, v = (np.arange(w) + .5) / w * COLS, (np.arange(h) + .5) / h * ROWS
    i, j = np.minimum(u.astype(int), COLS - 1), np.minimum(v.astype(int), ROWS - 1)
    g = grid.reshape(ROWS + 1, COLS + 1)
    fu, fv = (u - i)[None], (v - j)[:, None]
    return (g[j][:, i] * (1 - fu) + g[j][:, i + 1] * fu) * (1 - fv) + (g[j + 1][:, i] * (1 - fu) + g[j + 1][:, i + 1] * fu) * fv


# ---- The holes that show space: rows of 4 units in the PC header, joined here into a few trapezoids.
def holes(text, name, slack=1.6):
    band = int(re.search(rf"{name}Band = (\d+)", text)[1])
    spans = [tuple(map(int, s)) for s in re.findall(
        r"\{(-?\d+), (-?\d+), (-?\d+)\}", re.search(rf"{name}Spans\[\]\[3\] = \{{(.*?)\}};", text, re.S)[1])]
    firsts = list(map(int, re.search(rf"{name}First\[\] = \{{([^}}]*)\}}", text)[1].replace(",", " ").split()))
    parts, starts = [], [0]
    for a, b in zip(firsts, firsts[1:]):
        rows, open_runs, runs = {}, [], []
        for r, x0, x1 in spans[a:b]:
            rows.setdefault(r, []).append((x0, x1))
        for r in sorted(rows):
            still = []
            for run in open_runs:
                last, u, v = run[-1]
                over = [s for s in rows[r] if s[0] < v and s[1] > u] if last == r - band else []
                # One to one, or the run ends here and another begins.
                if len(over) == 1 and sum(o[-1][1] < over[0][1] and o[-1][2] > over[0][0] for o in open_runs) == 1:
                    run.append((r, *over[0]))
                    still.append(run)
            taken = {s[-1][1:] for s in still}
            fresh = [[(r, *s)] for s in rows[r] if s not in taken]
            runs += fresh
            open_runs = still + fresh
        for run in runs:
            knots = [0]
            while knots[-1] < len(run) - 1:
                far = knots[-1] + 1
                for end in range(knots[-1] + 2, len(run)):
                    (r0, a0, b0), (r1, a1, b1) = run[knots[-1]], run[end]
                    if any(abs(a0 + (a1 - a0) * (r - r0) / (r1 - r0) - u) > slack or
                           abs(b0 + (b1 - b0) * (r - r0) / (r1 - r0) - v) > slack for r, u, v in run[knots[-1]:end]):
                        break
                    far = end
                knots.append(far)
            corners = [run[k] for k in knots]
            corners = [(r + band / 2, u - 1, v + 1) for r, u, v in corners]
            corners[0] = corners[0][0] - band / 2, *corners[0][1:]
            if len(corners) == 1:
                corners.append((corners[0][0] + band, *corners[0][1:]))
            else:
                corners[-1] = corners[-1][0] + band / 2, *corners[-1][1:]
            parts += [(*map(round, p), *map(round, q)) for p, q in zip(corners, corners[1:])]
        starts.append(len(parts))
    print(f"  {name}: {len(spans)} franjas -> {len(parts)} trapecios, {max(np.diff(starts))} como mucho por cuadro")
    return parts, f"inline constexpr uint16_t {name}First[] = {{{','.join(map(str, starts))}}};\n"


# ---- Mugman's plane, from the sheets that pack_mug.py made of his own drawings.
def mug_tiles():
    text = (HERE / "mug_tiles.inc").read_text()
    poses = re.findall(r"^\s*\{(-?\d+),(-?\d+),(\d+),(\d+)\}", (HERE / "mug_poses.inc").read_text(), re.M)
    paths = re.search(r"mugPaths\[\]=\{([^}]*)\}", text)[1].replace('"', "").split(",")
    prefix = re.search(r'mugPrefix\w*(?:\[\])?="([^"]+)"', text)[1]
    tiles = re.findall(r"\{" + ",".join([r"(\d+)"] * 10) + r"\}", text)
    assert len(tiles) == len(poses)
    found = {}
    for tile, pose in zip(tiles, poses):
        path, x, y, w, h, page, u, v, a, b = map(int, tile)
        if match := re.fullmatch(r"assets/blimp_atlas_(\d+)\.gu", paths[path]):
            found[int(match[1]), x, y, w, h] = (page, u, v, a, b), tuple(map(int, pose))
    return prefix, found


@lru_cache(None)
def gu_page(path):
    raw = Path(path).read_bytes()
    w, h, tw, th = struct.unpack_from("<4H", raw, 4)
    palette = np.frombuffer(raw, np.uint8, 1024, 16).reshape(256, 4)
    blocks = np.frombuffer(raw, np.uint8, tw * th, 1040).reshape(th // 8, tw // 16, 8, 16)
    return Image.fromarray(palette[blocks.transpose(0, 2, 1, 3).reshape(th, tw)])


def plane(packer, out):
    """Adds the plane to Common, Cuphead and Mugman and returns a function that gives its tables."""
    main, extra, parry = Table("blimp_atlas"), Table("blimp_extra_atlas"), Table("cuphead_atlas")
    prefix, mug = mug_tiles()
    items = {"Common": {}, "Cuphead": {}, "Mugman": {}}
    smoke = {}
    used = []
    for table, picks in ((main, PLANE_MAIN), (extra, PLANE_EXTRA), (parry, PLANE_PARRY)):
        ids = {table.value(name) + k for name, ks in picks.items() for k in ks}
        soft = {table.value(name) for name in PLANE_SOFT if name in picks}
        used.append((table, ids))
        for i in ids:
            for row in table.frames[table.clips[i][0]:sum(table.clips[i][:2])]:
                key, his = (table.stem, *row[:5]), mug.get(row[:5]) if table is main else None
                if key in smoke or key in items["Common"] or key in items["Cuphead"]:
                    continue
                if i in soft:
                    smoke[key] = Cut(table.crop(row), SOFT)
                    continue
                items["Cuphead" if his else "Common"][key] = Cut(table.crop(row), SHARP)
                if his:
                    (page, u, v, a, b), (_, _, w, h) = his
                    image = gu_page(str(out / "mug" / f"{prefix}{page}.gu")).crop((u, v, u + a, v + b))
                    items["Mugman"]["mug", *key] = Cut(image, SHARP, exact=(w, h))
    for segment, cuts in items.items():
        packer.add(segment, SHARP, cuts)
    packer.add("Super", SOFT, smoke)

    def tables():
        """[(name, clips, rows, Mugman's rows)] once the sheets have a number."""
        found = []
        for (table, ids), name in zip(used, ("main", "extra", "parry")):
            clips, rows, mugs, start = [], [], [], 0
            for i in range(max(ids) + 1):
                a, b, fps, loop = table.clips[i]
                if i not in ids:
                    clips.append((0, 0, "1.0f", "false"))
                    continue
                clips.append((start, b, fps, loop))
                start += b
                for row in table.frames[a:a + b]:
                    key, his = (table.stem, *row[:5]), mug.get(row[:5]) if table is main else None
                    rows.append(packer.row(key, row[5], row[6]))
                    mugs.append(packer.row(("mug", *key), row[5] + his[1][0], row[6] + his[1][1]) if his else rows[-1])
            found.append((name, clips, rows, mugs))
        return found
    return tables


def plane_text(tables):
    text = ""
    for name, clips, rows, mugs in tables:
        text += table_text(f"{name}_frames", f"{name}_clips", clips, rows)
        if name == "main":
            text += "// Mugman\ninline constexpr SpriteFrame mug_frames[] = {\n" + "".join(
                ",".join(mugs[i:i + 5]) + ",\n" for i in range(0, len(mugs), 5)) + "};\n"
    return "namespace djimmi_plane {\n" + text + "}\n"


# ---- Scenery: the sky in halves, and the lit or the dark drawing, whichever is brighter.
def scenery(packer):
    table = Table("djimmi_bg_atlas")
    names = table.names
    shades = shade_rows(table, names, [(n, n + "Dark") for n in ("Forest", "Bricks", "Hiero", "Trees")] +
                        [("MountA", "MountDarkA"), ("MountB", "MountDarkB")])
    keep = "SkyA SkyB MountA MountB Forest Bricks Hiero Trees Portrait".split()  # Portrait: the defeat card.
    for name in ("MountA", "MountB"):  # Kept in the dark version, the brighter one: the sun side is dimmed.
        shades[name] = 1 / shades[name]
    clips, rows, items = [], [], {}
    for name in keep:
        start, count, fps, loop = table.clips[names.index(name)]
        source = names.index({"MountA": "MountDarkA", "MountB": "MountDarkB"}.get(name, name))
        frames = table.frames[table.clips[source][0]:][:count]
        limit = SIDE * SHARP[0] // SHARP[1] - 16
        parts = -(-frames[0][3] // limit)
        step = -(-frames[0][3] // parts // 8) * 8
        for part in range(parts):
            clips.append((f"{name}{part}" if parts > 1 else name, len(rows), count, fps, loop))
            if parts > 1 and name in shades:  # The distant layers have the same light everywhere.
                shades[f"{name}{part}"] = np.full_like(shades[name], np.median(shades[name]))
            for k, row in enumerate(frames):
                x0, x1 = part * step, min(row[3], (part + 1) * step)
                image = table.crop(row).crop((x0, 0, x1, row[4]))
                items[name, part, k] = Cut(image, SHARP, bleed=name != "Portrait")
                rows.append(((name, part, k), row[5] + x0, row[6]))
    packer.add("Scenery", SHARP, items)
    shades = {c[0]: shades[c[0]] for c in clips if c[0] in shades}

    # BG_Gradient multiplies the desert. It only changes with the height, so gu_dunes applies it to the corners of the
    # film: how much light is lost, of 255, every 8 rows of the console from row 72.
    _, _, _, _, high, _, oy = row = table.frames[table.clips[names.index("Shade")][0]]
    middle = np.asarray(table.crop(row), np.float32)[:, 400:1000].mean(1)
    lost = [middle[min(high - 1, max(0, round(y * 720 / 272 - (360 + 130 + oy))))] for y in range(72, 273, 8)]
    lost = [0 if y * 720 / 272 < 360 + 130 + oy else round(float(m[3] - m[:3].mean())) for y, m in zip(range(72, 273, 8), lost)]

    def write():
        body = "namespace djimmi_bg {\ninline constexpr uint8_t gradient[] = {" + ",".join(map(str, lost)) + "};\nenum Clip { " + ", ".join(c[0] for c in clips) + " };\n"
        return body + table_text("frames", "clips", [c[1:] for c in clips], [packer.row(*r) for r in rows]) + "}\n"
    return write, shades


def shade_text(name, shades, order):
    text = f"// Rejilla de {COLS}x{ROWS} de luz para la copia en sombra: 128 = igual que a pleno sol.\n"
    text += f"namespace {name} {{\ninline constexpr uint8_t lamps[][{(COLS + 1) * (ROWS + 1)}] = {{\n"
    listed = [n for n in order if n in shades]
    for n in listed:
        text += "{" + ",".join(str(int(np.clip(round(v * 128), 0, 255))) for v in shades[n]) + f"}}, // {n}\n"
    text += "};\ninline constexpr int lamp_of(int clip) {\n    switch(clip) {\n"
    text += "".join(f"    case {n}: return {i};\n" for i, n in enumerate(listed))
    return text + "    default: return -1;\n    }\n}\n}\n"


def compress(sheets):
    """Row bands of every sheet (pack_bands.py)."""
    with ProcessPoolExecutor() as pool:
        jobs = []
        for palette, indexed in pool.map(palette_of, [s.pixels() for s in sheets]):
            blocks = indexed.reshape(SIDE // 8, 8, SIDE // 16, 16).transpose(0, 2, 1, 3)
            jobs.append((palette.tobytes(), lz4.block.compress(blocks.tobytes(), store_size=False), SIDE, SIDE))
        return [variants[8] for variants in pool.map(pack_bands.encode, jobs)]


def shared_pages(out):
    for name in SHARED:
        raw = (out / f"{name}.gu").read_bytes()
        w, h = struct.unpack_from("<2H", raw, 8)
        packed = lz4.block.compress(raw[1040:], store_size=False)
        yield f"assets/{name}.gu", raw[:16], pack_bands.encode((raw[16:1040], packed, w, h))[8]


def write_bank(sheets, blobs, counts, out):
    """djimmi.bnd: DLZ3 (pack_bands.py) with the pages in the order of SEGMENTS, so that each one is a single read.
    djimmi_super.bnd: HDB1 (pack_hd_bank.py) with the explosion of the super, read when it is about to happen."""
    pages, sizes, at = [], {}, 0
    for name, count in counts:
        rows = []
        for i in range(at, at + count):
            units, texels = sheets[i].scale
            side = SIDE * units // texels
            rows.append((f"assets/djimmi_atlas_{i}.gu", struct.pack("<4s4H4x", b"GU01", side, side, SIDE, SIDE), blobs[i]))
        if name == "Common":
            rows += shared_pages(out)
        sizes[name] = sum(len(r[2]) for r in rows)
        if name == "Super":
            super_pages = rows
        else:
            pages += rows
        at += count
    offset, records = 20 + len(pages) * pack_bands.ENTRY.size, []
    for path, head, blob in pages:
        records.append(pack_bands.ENTRY.pack(path.encode(), head, offset, len(blob)))
        offset += len(blob)
    pack_bands.save(out / "djimmi.bnd", struct.pack("<4sIIII", b"DLZ3", len(pages), 0, 0, 0) + b"".join(sorted(records)) +
                    b"".join(p[2] for p in pages))
    offset, records = 8 + 12 * len(super_pages), []
    for path, _, blob in super_pages:
        records.append((pack_bands.fnv(path.encode()), offset, len(blob)))
        offset += len(blob)
    pack_bands.save(out / "djimmi_super.bnd", struct.pack("<4sI", b"HDB1", len(records)) + b"".join(
        struct.pack("<3I", *r) for r in sorted(records)) + b"".join(p[2] for p in super_pages))
    return sizes


def preview(sheets, folder):
    folder.mkdir(exist_ok=True)
    for i, sheet in enumerate(sheets):
        Image.fromarray(sheet.pixels()).save(folder / f"{i}.png")


def build(out):
    out.mkdir(parents=True, exist_ok=True)
    boss, packer = Table("djimmi_atlas"), Packer()
    names = boss.names
    print("Djimmi:")
    pairs = [(n, n.replace("Block", "BlockDark").replace("Base", "BaseDark"))
             for n in "BlockA BlockB BlockC BlockD BlockE BaseA BaseB".split()]
    shades = shade_rows(boss, names, pairs)
    dark = {d for _, d in pairs}
    write_scenery, bg_shades = scenery(packer)
    plane_tables = plane(packer, out)
    # The three layers of space turn around the middle of the screen and show through holes. Each one has a sheet of its
    # own, clear around it (the first one, black), so the holes need no clipping: outside the drawing there is nothing.
    for name in ("Space1", "Space2", "Space3"):
        row = boss.frames[boss.clips[names.index(name)][0]]
        image, black = boss.crop(row), name == "Space1"
        if black:
            image = Image.alpha_composite(Image.new("RGBA", image.size, (0, 0, 0, 255)), image)
        packer.alone("Common", row[:5], Cut(image, SOFT), (0, 0, 0, 255) if black else (0, 0, 0, 0))
    listed = {n for _, _, group in GROUPS for n in group.split()} | {"Space1", "Space2", "Space3"}
    assert listed | dark == set(names) and not listed & dark, set(names) ^ (listed | dark)
    for segment, scale, group in GROUPS:
        cuts = {}
        for name in group.split():
            start, count = boss.clips[names.index(name)][:2]
            for row in boss.frames[start:start + count]:
                if row[:5] not in packer.where and row[:5] not in cuts:
                    image = boss.crop(row)
                    if name.startswith("Giant") and name.endswith("Body"):
                        seen = Image.new("RGBA", image.size)
                        box = (0, max(0, -GIANT[1] - row[6]), max(0, min(row[3], GIANT[0] - row[5])),
                               max(0, min(row[4], GIANT[1] - row[6])))
                        seen.paste(image.crop(box), box[:2])
                        image = seen
                    cuts[row[:5]] = Cut(image, scale)
        packer.add(segment, scale, cuts)
    packer.number()
    rows = []
    for name, (start, count, _, _) in zip(names, boss.clips):
        for row in boss.frames[start:start + count]:
            rows.append("{0,0,0,0,0,0,0}" if name in dark else packer.row(row[:5], row[5], row[6]))
    text = "#pragma once\n// platforms/psp/pack_djimmi.py. Include atlas_types.h first.\n"
    counts = [(name, len(packer.sheets[name])) for name in SEGMENTS]
    text += f"namespace djimmi_art {{\nconstexpr int pages = {len(packer.order)};\n"
    text += "enum Clip { " + ", ".join(names) + " };\nenum Segment { " + ", ".join(f"Seg{n}" for n in SEGMENTS) + ", SEGMENTS };\n"
    firsts = np.cumsum([0] + [c for _, c in counts]).tolist()
    text += f"inline constexpr uint8_t segment_first[] = {{{','.join(map(str, firsts))}}};\n"
    text += "// Texeles por unidad de cada hoja, en octavos.\ninline constexpr uint8_t page_scale[] = {" + ",".join(
        str(8 * s.scale[1] // s.scale[0]) for s in packer.order) + "};\n"
    # The two largest tables travel with the sheets: in the EBOOT they would take 55 KB from every other level.
    text += table_text("", "clips", boss.clips, None)
    numbers = [list(map(int, re.findall(r"-?\d+", r))) for r in rows]
    assert all(len(n) == 7 for n in numbers)
    text += f"inline const SpriteFrame* frames;  // djimmi.tab: {len(rows)}\n"
    tomb, first = holes(boss.text, "TombHole")
    text += f"inline const int16_t (*TombHoleParts)[6];  // Behind the frames: {len(tomb)}\n" + first
    laser, first = holes(boss.text, "Laser")
    text += "inline constexpr int16_t LaserParts[][6] = {\n" + "".join(
        ",".join("{" + ",".join(map(str, p)) + "}" for p in laser[i:i + 6]) + ",\n" for i in range(0, len(laser), 6)) + "};\n" + first
    text += f"constexpr int frame_count = {len(rows)}, tomb_parts = {len(tomb)};\n"
    pack_bands.save(out / "djimmi.tab", np.array(numbers, "<i2").tobytes() + np.array(tomb, "<i2").tobytes())
    for name in ("int LIP_TOP", "int16_t LIP[][2]", "float SPIRAL_AT[][2]"):
        start = boss.text.index(f"static constexpr {name}") + len("static ")
        text += "inline " + boss.text[start:boss.text.index(";", start) + 1] + "\n"
    text += "}\n"
    text += write_scenery() + plane_text(plane_tables())
    text += shade_text("djimmi_art", shades, names) + shade_text("djimmi_bg", bg_shades, list(bg_shades))
    target = HERE / "djimmi_sheets.h"
    if not target.is_file() or target.read_text(encoding="utf8") != text:
        target.write_text(text, encoding="utf8", newline="\n")
    blobs = compress(packer.order)
    sizes = write_bank(packer.order, blobs, counts, out)
    for name, count in counts:
        area = sum((c.tw + 2) * (c.th + 2) for s in packer.sheets[name] for c, _, _ in s.cuts)
        print(f"  {name}: {count} hojas, {area / (SIDE * SIDE * max(1, count)):.0%} ocupado, {sizes[name] / 1024:.0f} KB")
    print(f"  total: {len(packer.order)} hojas, {sum(sizes.values()) / 1024:.0f} KB")
    return packer


if __name__ == "__main__":
    packed = build(Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets")
    if len(sys.argv) > 2:
        preview(packed.order, Path(sys.argv[2]))
