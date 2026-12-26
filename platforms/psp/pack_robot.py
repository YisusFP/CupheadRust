"""Dr. Kahl's Robot's sheets for the PSP: assets/robot_*.qoi repacked at the size of the console's screen.

    python platforms/psp/pack_robot.py [assets folder of the console]

One texel per pixel, sprites cut into several rectangles and grouped by moment of the fight, as in pack_bee.py; the
plane comes from pack_djimmi.py and the long tables live in robot.tab, as in pack_wally.py. What this one adds:

- The robot is drawn as up to twelve sprites that walk on the same clock: each step shares its sheets, and each layer
  loses what the edge of the screen, or the torso in front of the rear arm, always hides.
- The junkyard is thirteen layers one behind the other. Each one loses the rows that a nearer one always covers,
  whatever its position, and those that repeat are a whole number of texels wide so that they meet their copy.
- What turns (bombs, bolts, the laser, the magnet...) keeps one rectangle: a cut would show while it rotates.
- The laser, the glow of the gems and the fogs are soft: half size, on sheets of their own (`half_pages` on).

Everything is measured in scene pixels, so `clip_scale` is 1. Writes robot_atlas_N.gu (the plane goes last),
robot_bg_atlas_N.gu, robot.tab and robot_sheets.h. Clips are the ones in shared/robot_atlas.h and
shared/robot_bg_atlas.h.
"""
from functools import lru_cache, partial
from pathlib import Path
import re
import sys
import numpy as np
from PIL import Image, ImageFilter
import pack_baroness
import pack_djimmi
from pack_bee import BeeAtlas, HALF, SPLIT, UNIT, pack
from pack_clown import SIDE, encode
from pack_wally import Tables, clip_table

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]

# Each line is drawn at the same time. `+`: clips that advance together, taken frame by frame.
GROUPS = """
PuffA PuffB PuffC ShrinkFx GrowFx HitDust HitSpark ParrySpark HitTop HitLow
PlaneMagnet MagnetZap MagnetPop MagnetTrailA MagnetTrailB MagnetTrailC MagnetTrailD MagnetTrailE MagnetTrailF PlaneBomb Blast BlastDust ExSpark SmallDeathA SmallDeathB
BoilA BoilB ManBrow ManHide
Ignition Gum+GumHold IntroEnd
WalkTorso+WalkHead+FrWalk+BkWalk+WalkTorsoTop+WalkHose+WalkHeadTop+HatchA+HatchB+HatchC+PortIdle WalkWaist
PortClose PortOpen HatchOpen HatchClose
OrbBack OrbTop OrbPinkBack OrbPinkTop SparkTopIn SparkBtmIn SparkTop SparkBtm OrbLaserIn OrbLaser OrbLaserB OrbLaserOut
Bot BotPieceA BotPieceB BotPieceC BotPoof
BeamWarnStart BeamWarn BeamStart
PortDam+PortDamTop+HatchDam+HatchDamTop SmokeA SmokeB
BkTrans+FrTrans BkPanic+FrPanic
BkExtend+FrExtend
BkSlow+FrSlow BkFast+FrFast
Magnet MagnetLines
TwistEnter TwistExit
TwistShootA TwistShootB TwistyShot
HeadAngry HeadTrans
HeadIdle HeadShoot
CannonSmoke+CannonSmokeBack Bolt Nut
HeartIntro Heart HeartBreak
HeadDeath DeathDance HeliSmall
DeathFall
Heli Bomb BombBlast
InvIntro InvEyeSpin InvPause InvIntroEnd
InvIdle
RedStart RedEnd BlueStart BlueEnd
InvAttack
RedGem BlueGem ShotRed ShotBlue ShotPink
Wall+WallFlame+WallZap
InvDeath+InvDeathGem InvDeathLoop
"""
HALF_GROUPS = """
Beam BeamFade
RedFxIntro RedFxLoop RedFxEnd BlueFxIntro BlueFxLoop BlueFxEnd
"""
BLANK = "BeamCharge"  # Nobody draws it.
BG_GROUPS = """
Sky Clouds4 Clouds3 Clouds2 Clouds1 Hills Fence CraneFront MidPiles FgCrane CraneBack Portrait
FarCity MidCity
CloseCity
FgMisc
Junk
"""
BG_HALF = """
FarFog MauveFog FgFog
"""
WHOLE = re.compile(r"Beam|Magnet|Twisty|Bolt|Nut|Bo(mb|t)$|Heli|Shot|Hit|ExSpark|ParrySpark|OrbPink|PlaneBomb")
PATCH = re.compile(r"Walk\w+Top|PortDam|Hatch")  # Pieces of the body over the body: their edges have no outline.
TURNS = "Clouds2", "Clouds1", "Hills", "Fence", "FarFog", "MidPiles", "MauveFog"  # They repeat edge to edge.

# The scene as a picture: what the camera can reach when it shakes.
RIGHT, TOP = 664, 384
# shared/render_robot_giant.h and render_robot_foes.h: (lowest x, lowest y, highest y) of where each one is drawn.
ROOT_AT = 265, -519, -519
AT = {name: ROOT_AT for name in """BoilA BoilB Ignition GumHold IntroEnd Gum ManBrow ManHide WalkWaist WalkTorso
    WalkTorsoTop WalkHose WalkHead FrWalk BkWalk HeadAngry HeadTrans HeadIdle HeadShoot HeadDeath DeathDance
    DeathFall""".split()}
AT.update(dict.fromkeys("HatchA HatchB HatchC HatchOpen HatchClose".split(), (255, -226, -226)))
AT.update(dict.fromkeys("Fr Bk".split(), (260, -61, -43)))
AT.update(dict.fromkeys("InvDeath InvDeathGem InvDeathLoop".split(), (95, -140, 200)))
AT.update(dict.fromkeys("CannonSmoke CannonSmokeBack".split(), (173, 145, 145)))
REACH = 1110  # From the antenna to the farthest corner of the screen.
# render_robot_scenery.h, from the farthest to the nearest: height of each layer.
LAYERS = {"Sky": 73, "FarCity": -59, "MidCity": -31, "Clouds4": 191, "Clouds3": 266, "Clouds2": 274, "CloseCity": 16,
          "Fence": -120, "Clouds1": 315, "Hills": -173, "FarFog": -104, "CraneFront": -241, "CraneBack": -104,
          "MidPiles": -187, "Junk": -196}
SPAWNED = "FarCity", "MidCity", "CloseCity", "CraneBack", "Junk"  # They come and go: they cover nothing for sure.
JITTER = {"CraneBack": 2, "Junk": 5}
SOLID, MARGIN = 245, 6  # A layer hides what is this far inside its opaque ink.


def erase(picture, hidden):
    """The colour stays, so that the edge does not darken when the picture is reduced."""
    pixels = np.array(picture)
    pixels[..., 3][hidden] = 0
    return Image.fromarray(pixels)


class RobotAtlas(BeeAtlas):
    thin = frozenset()
    stains = (168, 193, 185), (122, 161, 151), (202, 219, 215)  # The metal of the robot.

    def neutral(self, name):
        return None

    def drawings(self, name):
        if name == BLANK:
            yield from [None] * self.clips[self.names.index(name)][1]
            return
        for n, entry in enumerate(super().drawings(name)):
            if entry is None:
                yield None
                continue
            key, _, ox, oy, w, h = entry
            if name in TURNS:
                w = self.turn(name).width
                ox = -w // 2
            yield (*key, self.place(name), self.hides(name, n)), partial(self.seen, name, n), ox, oy, w, h

    @staticmethod
    def place(name):
        """Two clips can share a drawing only if they lose the same."""
        return AT.get(name) or AT.get(name[:2] if name[:2] in ("Fr", "Bk") else None)

    @staticmethod
    def hides(name, n):
        return n if name == "BkWalk" else bool(WHOLE.match(name))

    def row(self, name, n):
        clip = self.names.index(name)
        start, count = self.clips[clip][:2]
        return self.frames[start + n % count], self.scale[clip]

    @lru_cache(None)
    def turn(self, name):
        """One turn of a layer that repeats, without the soft column at each side."""
        row, scale = self.row(name, 0)
        picture = np.array(self.image(row, scale))
        picture[:, :3], picture[:, -3:] = picture[:, 3:4], picture[:, -4:-3]
        step = HALF if scale > 1 else UNIT
        wide = round(picture.shape[1] / step) * step
        return Image.fromarray(picture).resize((wide, picture.shape[0]), Image.Resampling.LANCZOS)

    @lru_cache(None)
    def covered(self, name):
        """The rows of the scene (from TOP down) that some nearer layer always covers."""
        rows = np.zeros(2 * TOP, bool)
        nearer = list(LAYERS)[list(LAYERS).index(name) + 1:]
        for other in nearer:
            if other in SPAWNED or other not in TURNS:
                continue
            row, scale = self.row(other, 0)
            alpha = np.asarray(self.turn(other).getchannel("A"))
            solid = (alpha >= SOLID).all(1)
            first = TOP - LAYERS[other] + round(row[6] * scale)
            for y in np.flatnonzero(solid):
                if 0 <= first + y < len(rows):
                    rows[first + y] = True
        # Only what is well inside: the edge of a texel mixes both.
        return np.array([rows[max(0, y - MARGIN):y + MARGIN + 1].all() for y in range(len(rows))])

    def seen(self, name, n):
        """The drawing without what the edge of the screen or the layers in front always hide."""
        row, scale = self.row(name, n)
        picture = self.turn(name) if name in TURNS else self.image(row, scale)
        ox, oy = round(row[5] * scale), round(row[6] * scale)
        hidden = np.zeros((picture.height, picture.width), bool)
        x, y = np.arange(picture.width) + ox, np.arange(picture.height) + oy
        at = self.place(name)
        if name in LAYERS:
            sway = JITTER.get(name, 0)
            rows = y + TOP - LAYERS[name]
            gone = np.array([(r - sway >= 2 * TOP) or all(
                k < 0 or k >= 2 * TOP or self.covered(name)[k] for k in range(r - sway, r + sway + 1)) for r in rows])
            hidden[gone] = True
            if name == "Sky":
                hidden[:, np.abs(x) > RIGHT] = True
        elif at:
            hidden[:, x + at[0] > RIGHT] = True
            hidden[y - at[2] > TOP] = True
            hidden[at[1] - y > TOP] = True
        elif name.startswith("Beam"):
            hidden[:, x < -REACH] = True
        if name == "BkWalk":
            hidden |= self.behind(row, "WalkTorso", n)
        picture = erase(picture, hidden) if hidden.any() else picture.copy()
        if name in LAYERS:  # Almost opaque: solid, so that the console skips what it covers (occlusion.h).
            picture.putalpha(picture.getchannel("A").point(lambda a: 255 if a >= SOLID - 5 else a))
        picture.info.update(wraps=name in TURNS, stain=bool(PATCH.match(name)), whole=bool(WHOLE.match(name)))
        return picture

    def behind(self, row, other, n):
        """What the same step of another layer with the same anchor lets nobody see."""
        front, _ = self.row(other, n)
        alpha = self.image(front, 1).getchannel("A").point(lambda a: 255 * (a >= SOLID))
        alpha = np.pad(np.asarray(alpha), MARGIN)
        solid = np.asarray(Image.fromarray(alpha).filter(ImageFilter.MinFilter(2 * MARGIN + 1)))[MARGIN:-MARGIN, MARGIN:-MARGIN] > 0
        out = np.zeros((row[4], row[3]), bool)
        dx, dy = row[5] - front[5], row[6] - front[6]  # From one corner to the other; it grows down.
        x0, y0 = max(0, -dx), max(0, -dy)
        x1, y1 = min(row[3], front[3] - dx), min(row[4], front[4] - dy)
        if x1 > x0 and y1 > y0:
            out[y0:y1, x0:x1] = solid[y0 + dy:y1 + dy, x0 + dx:x1 + dx]
        return out


def add_plane(out, tab, pages):
    """The plane's sheets after the boss' `pages`: (text of `robot_plane`, how many there are in all)."""
    plane = pack_djimmi.Packer()
    tables = pack_djimmi.plane(plane, out)
    plane.number()
    plane.spot = {k: (page + pages, u, v) for k, (page, u, v) in plane.spot.items()}
    clips = ""

    def rows(lines):
        return [tuple(map(int, re.findall(r"-?\d+", line))) for line in lines]

    for name, rows_of, frames, mugs in tables():
        clips += clip_table(f"{name}_clips", rows_of)
        tab.add("robot_plane", "SpriteFrame", f"{name}_frames", rows(frames))
        if name == "main":
            tab.add("robot_plane", "SpriteFrame", "mug_frames", rows(mugs))
    segments, at = [], pages
    for name in ("Common", "Cuphead", "Mugman", "Super"):
        segments.append((name.lower(), at))
        at += len(plane.sheets[name])
    for number, sheet in enumerate(plane.order, pages):
        units, texels = sheet.scale
        encode(sheet.pixels(), (SIDE * units // texels,) * 2, out / f"robot_atlas_{number}.gu")
    print(f"avion: {len(plane.order)} hojas, {segments}")
    text = "namespace robot_plane {\n// Primera hoja de cada grupo; las del super, a 1/4, van al final.\nconstexpr int "
    text += ", ".join(f"{name} = {first}" for name, first in segments) + ";\n" + clips
    return text + tab.declare("robot_plane") + "}\n", at


def up_to_date(out):
    header = HERE / "robot_sheets.h"
    if not header.is_file():
        return False
    counts = re.findall(r"constexpr int pages = (\d+);", header.read_text(encoding="utf8"))
    stems = "robot_atlas", "robot_bg_atlas"
    sheets = [out / f"{stem}_{i}.gu" for stem, n in zip(stems, counts) for i in range(int(n))] + [out / "robot.tab"]
    sources = [p for stem in stems for p in (ROOT / "assets").glob(f"{stem}_*.qoi")]
    sources += [ROOT / "shared" / f"{stem}.h" for stem in (*stems, "blimp_atlas", "blimp_extra_atlas", "cuphead_atlas")]
    sources += [HERE / f"pack_{name}.py" for name in ("robot", "bee", "clown", "baroness", "grim", "wally", "djimmi")]
    sources.append(HERE / "mug_tiles.inc")
    return all(p.is_file() for p in sheets) and min(p.stat().st_mtime for p in sheets) > max(
        p.stat().st_mtime for p in sources)


def build(out):
    if up_to_date(out):
        return print("robot: hojas al dia")
    out.mkdir(parents=True, exist_ok=True)
    before = pack_baroness.UNIT, pack_baroness.SPLIT
    pack_baroness.SPLIT = SPLIT
    tab = Tables("robot")
    actors = pack(RobotAtlas("robot_atlas"), [(GROUPS + BLANK, UNIT), (HALF_GROUPS, HALF)], "robot_art", out, tab)
    scenery = pack(RobotAtlas("robot_bg_atlas"), [(BG_GROUPS, UNIT), (BG_HALF, HALF)], "robot_bg", out, tab)
    pack_baroness.UNIT, pack_baroness.SPLIT = before
    pages = int(re.search(r"constexpr int pages = (\d+);", actors)[1])
    plane, total = add_plane(out, tab, pages)
    actors = actors.replace(f"constexpr int pages = {pages};", f"constexpr int pages = {total};", 1)
    text = "#pragma once\n// platforms/psp/pack_robot.py. Include atlas_types.h first.\n"
    text += actors + tab.declare("robot_art") + "}\n" + scenery + tab.declare("robot_bg") + "}\n" + plane + tab.text()
    (out / "robot.tab").write_bytes(tab.data)
    print(f"robot.tab: {len(tab.data)} bytes")
    target = HERE / "robot_sheets.h"
    if not target.is_file() or target.read_text(encoding="utf8") != text:
        target.write_text(text, encoding="utf8", newline="\n")
    for sheet in out.glob("robot_*.gu"):  # encode() leaves the equal ones alone; they are fresh too
        sheet.touch()


if __name__ == "__main__":
    build(Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets")
