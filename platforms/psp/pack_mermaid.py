"""Cala Maria's sheets for the PSP: assets/mermaid_*.qoi repacked at the size of the console's screen.

    python platforms/psp/pack_mermaid.py [assets folder of the console]

One texel per pixel, sprites cut into several rectangles and grouped by moment of the fight, as in pack_bee.py; the
plane comes from pack_djimmi.py, as in pack_wally.py. The camera only goes up and down with the plane (CAMERA) and each
layer of the sea follows it in part (FOLLOW), so each drawing loses what is never seen:

- What the sea in front always covers. The waves are solid from their lowest crest down (`lines`), so everything that
  stands in the water ends there, and each wave ends where the next one begins.
- What is always past the edges of the screen, with the reach that every actor has (PLACES).

Everything here is measured in scene pixels, so `clip_scale` is 1. The petrifying ray, a glow bigger than the screen, is
stored at half size. A wave is a whole number of texels wide so that it meets its copy.

Writes mermaid_atlas_N.gu (the plane goes last), mermaid_bg_atlas_N.gu, mermaid_sheets.h and mermaid.tab (the long
tables). Clips are the ones in shared/mermaid_atlas.h and shared/mermaid_bg_atlas.h.
"""
from functools import lru_cache, partial
from pathlib import Path
import re
import sys
import numpy as np
from PIL import Image
import pack_baroness
import pack_djimmi
from pack_baroness import TEXEL
from pack_bee import BeeAtlas, HALF, SPLIT, UNIT, pack
from pack_clown import SIDE, encode
from pack_wally import Tables, clip_table

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]

# Each line is drawn at the same time. `+`: clips that advance together, taken frame by frame.
GROUPS = """
PuffA PuffB PuffC ShrinkFx GrowFx HitDust HitSpark ParrySpark ExSpark SmallDeathA SmallDeathB Portrait
Magnet MagnetZap MagnetPop MagnetTrailA MagnetTrailB MagnetTrailC MagnetTrailD MagnetTrailE MagnetTrailF Bomb BombBlast BombDust
SplashSmallA SplashSmallB SplashMediumA SplashMediumB
Wake HipSplashL HipSplashR
Idle Blink
Intro
MediumBottom1+MediumBottom2+MediumTop1+MediumTop2
YellStart
AnticipationLoop AnticipationEnd YellAttack+YellTop YellBack YellWave
GhostA GhostB GhostC GhostFlyA GhostFlyB GhostFlyC GhostTurnA GhostTurnB GhostTurnC GhostTail
YellEnd
SummonStart SummonLoop SummonEnd
SeaIntroLoop SeaIntro SeaSpitStart SeaSpit SeaDeath SeaDeathFx
SprayStart Spray SprayEnd SprayHitA SprayHitB SprayHitC
PufferA PufferB PufferC PufferD PufferDieA PufferDieB PufferDieC PufferDieD PufferPoof
TurtleIntroLoop TurtleIntro TurtleIdle TurtleShootA TurtleShootB ShootFxFront ShootFxBack Cannonball Spiral SpiralFlame
CannonBoom
TurtleDeath TurtleDeathLoop
Tuckdown
TuckdownLoop
LargeBottom1+LargeBottom2+LargeBottom3+LargeTop1+LargeTop2+LargeTop3
SpreadIdle SpreadStart SpreadAttack SpreadRepeat SpreadLoopTop SpreadLaunchTop SpitFx
SpreadA SpreadB SpreadPinkA SpreadPinkB SpreadFxA SpreadFxB
SpreadLaunchLoop SpreadLaunch
FishBody JumpSpread JumpHomer
HomerIdle HomerStart HomerAttack HomerRepeat HomerLoopTop HomerLaunchTop
HomerSlow HomerTurn HomerFast HomerSpark
HomerLaunchLoop HomerLaunch
Transform+TransformLeft+TransformRight
SinkLeft SinkRight
MerdusaInit MerdusaIntro
MerdusaIdle MerdusaBlink
EelRise EelIntro EelIdle EelAttack EelRecover EelLeave EelSink
EelShot EelShotPink EelSpark EelSparkPink EelSegmentA EelSegmentB EelHead
ZapStart
ZapLoop
ZapEnd
StoneCuphead ShakeCuphead CrackCuphead StoneMugman ShakeMugman CrackMugman StoneFlash StonePoofA StonePoofB StonePoofC StoneBreak+StoneBreakTop
MerdusaEasyDeath
Body LeftArm RightArm HeadIdle
HeadSkull Skull SkullPop SkullDrop BubbleA BubbleB BubbleC BubbleD
HeadBlastAttack BlastStart Blast
HeadBoth
PillarTopA PillarTopB PillarBottom PillarPlain PillarSingle
HeadDeath
HeadDeathLoop
"""
HALF_GROUPS = """
BeamBottom
Beam
"""
BG_GROUPS = """
BackD+BackC+BackB+BackA+FrontA+FrontB
Sky Cloud1 Cloud2 Cloud3 Cloud4 Cloud5
FarIslands
Islands
MidIslands
Debris ForeRocks ForeShips CloseShips
CaveWall Coral CoralFg CoralDarkFg
"""
UNUSED = {"MerdusaInit"}

# render_mermaid_scenery.h: height of each wave, from the farthest to the nearest.
WAVES = {"BackD": -250, "BackC": -253, "BackB": -287, "BackA": -350, "FrontA": -399, "FrontB": -367}
LEFT, RIGHT = -664, 664  # What the camera reaches when it shakes.
CAMERA = (-52, 132)  # Its lowest and highest height (core/src/levels/mermaid/plane.rs), shaking.
# How much of the camera's way each layer goes (`ParallaxLayer`); the rest stays still in the scene.
FOLLOW = {"BackD": .42, "BackC": .34, "BackB": .26, "BackA": .15, "FrontA": 0, "FrontB": -.2,
          "Sky": .5, "FarIslands": .5, "Islands": .47, "MidIslands": .3, "ForeRocks": -.45, "CloseShips": -.6}
FOLLOW.update({f"Cloud{i}": .5 for i in range(1, 6)})
MARGIN = 8  # The solid part of a wave begins this far above what is left out.
ANY = (-9999, 9999)


def reach(follow):
    """Highest and lowest height ever on screen in a layer that follows the camera that much."""
    low, high = (y * (1 - follow) for y in CAMERA)
    return high + 368, low - 368


def place(x, y, behind=None, scale=1.0, flipped=False):
    """Where the pivot can be: (least x, most x), (least y, most y), which wave hides what is lower, and if it is drawn
    upside down."""
    return tuple(map(float, x)), tuple(map(float, y)), behind, scale, flipped


# shared/render_mermaid_cast.h, render_mermaid_things.h and render_mermaid_fx.h. The reach of each actor was measured in
# eighteen fights of the core (six per difficulty).
QUEEN, SINKING, MEDUSA = (303, 461), (-602, 122), (303, 377)
PLACES = {"Intro": [place((373, 377), (-419, 122), "FrontA")], "Transform": [place((303, 377), (-102, 122), "FrontA")]}
for name in "Idle Blink YellStart AnticipationLoop AnticipationEnd YellAttack YellTop YellBack YellEnd SummonStart " \
            "SummonLoop SummonEnd Tuckdown SpreadStart SpreadAttack SpreadRepeat SpreadLaunchLoop SpreadLaunch " \
            "SpreadLoopTop SpreadLaunchTop HomerStart HomerAttack HomerRepeat HomerLaunchLoop HomerLaunch HomerLoopTop " \
            "HomerLaunchTop FishBody".split():
    PLACES[name] = [place(QUEEN, (118, 122), "FrontA")]
for name in "TuckdownLoop SpreadIdle HomerIdle".split():
    PLACES[name] = [place(QUEEN, SINKING, "FrontA")]
for name in "TransformLeft TransformRight SinkLeft SinkRight".split():
    PLACES[name] = [place(ANY, (-401, -177), "FrontA")]
for name in "MerdusaIntro MerdusaIdle MerdusaBlink ZapStart ZapLoop ZapEnd MerdusaEasyDeath".split():
    PLACES[name] = [place(MEDUSA, (118, 122), "FrontA")]
for name in "Beam BeamBottom".split():
    PLACES[name] = [place((-530, -456), (88, 92), "FrontA")]
for name in "HeadIdle HeadSkull HeadBlastAttack HeadBoth HeadDeath HeadDeathLoop".split():
    PLACES[name] = [place((388, 503), (-45, 282))]
PLACES["Body"] = [place(ANY, (-616, -94), "FrontA")]
# In the cave the two waves of the front go behind everything but the body: nothing hides the head, the right arm or the
# coral. What turns while it moves (the left arm, the debris, the farthest wreck) is kept whole.
PLACES["RightArm"] = [place(ANY, (-1200, -102))]
# The eels at their highest, the ones behind the first wave and the ones between the two of the front.
EELS = [(-35, "FrontA"), (-144, "FrontA"), (-163, "FrontA"), (-46, "FrontA"),
        (-286, "FrontB"), (-365, "FrontB"), (-229, "FrontB"), (-133, "FrontB")]
for name in "EelRise EelIntro EelIdle EelAttack EelRecover EelLeave EelSink".split():
    PLACES[name] = [place(ANY, (y - 500, y + 2), wave) for y, wave in EELS]
for name in "TurtleIntroLoop TurtleIntro TurtleIdle TurtleShootA TurtleShootB TurtleDeath TurtleDeathLoop".split():
    PLACES[name] = [place(ANY, (-700, -260), "FrontB")]
for name in "SeaIntroLoop SeaIntro SeaSpitStart SeaSpit SeaDeath SeaDeathFx".split():
    PLACES[name] = [place(ANY, (-600, -215), "FrontB")]
for name in "SprayStart Spray SprayEnd".split():
    PLACES[name] = [place(ANY, (215, 290), "FrontA")]
PLACES["Wake"] = [place((361, 519), (-914, -190), "FrontA")]
PLACES["HipSplashL"] = PLACES["HipSplashR"] = [place((361, 519), (-194, -170), "FrontA")]
for name in "LargeBottom1 LargeBottom2 LargeBottom3 LargeTop1 LargeTop2 LargeTop3".split():
    PLACES[name] = [place((303, 511), (-216, -38), "FrontA")]
for name in "MediumBottom1 MediumBottom2 MediumTop1 MediumTop2".split():
    PLACES[name] = [place(ANY, (-202, -170), "FrontA")]

# render_mermaid_scenery.h
PLACES["Sky"] = [place((0, 0), (67, 67), "BackD")]
PLACES.update({f"Cloud{i}": [place(ANY, (y, y), "BackD")] for i, y in zip((5, 4, 3, 2, 1), (68, 366, 67, 72, 261))})
PLACES["FarIslands"] = PLACES["Islands"] = [place(ANY, (-460, -460), "BackD")]
PLACES["MidIslands"] = [place(ANY, (-214, -198), "BackD")]
PLACES["ForeRocks"] = [place(ANY, (-440, -440))]
PLACES["CloseShips"] = [place(ANY, (-468, -442))]
# FAR_WALLS and NEAR_WALLS: drawing, height and if it is upside down.
WALLS = [(0, 1, False), (1, 1, False), (2, 1.25, False), (0, 1, True), (1, 1.2, True), (0, 1.2, True), (2, 1.32, True)]


class MermaidAtlas(BeeAtlas):
    thin = frozenset()
    scenery = None  # The other atlas, set in build().

    def neutral(self, name):
        return None

    @lru_cache(None)
    def drawn(self, name, n):
        """Frame `n` as (picture, left, top) with its corner in scene pixels from the pivot."""
        clip = self.names.index(name)
        page, x, y, w, h, ox, oy = self.frames[self.clips[clip][0] + n]
        k = self.scale[clip]
        picture = self.page(page).crop((x, y, x + w, y + h))
        size = round(w * k), round(h * k)
        if size != picture.size:
            picture = picture.resize(size, Image.Resampling.LANCZOS)
        return picture, round(ox * k), round(oy * k)

    @lru_cache(None)
    def line(self, wave, follow):
        """Height from which this wave and the ones in front of it always hide a layer that follows the camera so."""
        best, names = reach(follow)[1], list(WAVES)
        for name in names[names.index(wave):]:
            low = 9999
            for n in range(self.clips[self.names.index(name)][1]):
                picture, _, oy = self.drawn(name, n)
                solid = (np.asarray(picture)[:-4, 4:-4, 3] >= 240).all(1)  # Its last rows are never on screen.
                low = min(low, WAVES[name] - oy - (np.flatnonzero(~solid)[-1] + 1))
            best = max(best, low - MARGIN + min(y * (FOLLOW[name] - follow) for y in CAMERA))
        return best

    @lru_cache(None)
    def coral(self, n):
        """The pieces of the coral with drawing `n`: [(y, height, turn)]."""
        text = (ROOT / "shared/mermaid_bg_atlas.h").read_text(encoding="utf8").split("coral[] = {")[1].split("};")[0]
        rows = [[float(v.rstrip("f")) for v in row.split(",")] for row in re.findall(r"\{([^{}]+)\}", text)]
        return [(y, sy, angle) for frame, _, y, _, sy, angle, _, _ in rows if int(frame) == n]

    def turned(self, name, n):
        return self is self.scenery and name == "Coral" and any(angle for _, _, angle in self.coral(n))

    def places(self, name, n):
        if self is not self.scenery or name not in ("Coral", "CaveWall"):
            return PLACES.get(name)
        if name == "CaveWall":
            return [place(ANY, (100, 100), None, k, flipped) for wall, k, flipped in WALLS if wall == n]
        if self.turned(name, n):
            return None
        return [place(ANY, (y, y), None, abs(sy), sy < 0) for y, sy, _ in self.coral(n)]

    def window(self, name, n):
        """(left, top, right, bottom) of the part of frame `n` that is ever seen, in its own pixels."""
        picture, ox, oy = self.drawn(name, n)
        w, h = picture.size
        follow = FOLLOW.get(name, 0)
        top_seen, bottom_seen = reach(follow)
        if name in WAVES:
            names = list(WAVES)
            after = names[names.index(name) + 1:]
            # The two of the front change places in the cave: neither can count on the other.
            floor = bottom_seen if name.startswith("Front") else self.line(after[0], follow)
            return 0, 0, w, min(h, round(WAVES[name] - oy - floor))
        places = self.places(name, n)
        if not places:
            return 0, 0, w, h
        seen = []
        for (x0, x1), (y0, y1), behind, k, flipped in places:
            floor = self.scenery.line(behind, follow) if behind else bottom_seen
            if flipped:  # Its first row is the lowest.
                seen.append((LEFT - x1 - ox * k, floor - y1 - oy * k, RIGHT - x0 - ox * k, top_seen - y0 - oy * k, k))
                continue
            seen.append((LEFT - x1 - ox * k, y0 - oy * k - top_seen, RIGHT - x0 - ox * k, y1 - oy * k - floor, k))
        left, top = (max(0, int(min(s[i] / s[4] for s in seen)) // UNIT * UNIT) for i in (0, 1))
        right, bottom = (min(size, max(0, -int(-max(s[i] / s[4] for s in seen)) + 1)) for i, size in ((2, w), (3, h)))
        return left, top, right, bottom

    def drawings(self, name):
        clip = self.names.index(name)
        start, count = self.clips[clip][:2]
        for n in range(0, count, 2 if name in self.thin else 1):
            row = self.frames[start + n]
            left, top, right, bottom = self.window(name, n) if row[3] > 1 else (0,) * 4
            if name in UNUSED or right <= left or bottom <= top:
                yield None
                continue
            picture, ox, oy = self.drawn(name, n)
            if name in WAVES:
                wide = round(max(r[3] for r in self.frames[start:start + count]) / UNIT) * UNIT
                yield (name, *row[:5]), partial(self.wave, name, n, wide, bottom), ox, oy, wide, picture.height
                continue
            key = (*row[:5], self.scale[clip], left, top, right, bottom)
            yield key, partial(self.seen, name, n, (left, top, right, bottom)), ox, oy, *picture.size

    def seen(self, name, n, window):
        """The colour stays, so that the edge does not darken when the picture is reduced."""
        picture = self.drawn(name, n)[0]
        pixels = np.array(picture)
        hidden = np.ones(pixels.shape[:2], bool)
        hidden[window[1]:window[3], window[0]:window[2]] = False
        pixels[..., 3][hidden] = 0
        picture = Image.fromarray(pixels)
        if self.turned(name, n):
            picture.info["whole"] = True
        return picture

    def wave(self, name, n, wide, bottom):
        picture = self.drawn(name, n)[0]
        inside = picture.crop((2, 0, picture.width - 2, picture.height)).resize((wide, picture.height), Image.Resampling.LANCZOS)
        pixels = np.array(inside)
        pixels[bottom:, :, 3] = 0
        inside = Image.fromarray(pixels)
        inside.info["wraps"] = True
        return inside


def coral_text():
    """The pieces of the coral of the cave, as they are on PC."""
    text = (ROOT / "shared/mermaid_bg_atlas.h").read_text(encoding="utf8")
    at = text.index("struct Piece")
    return text[at:text.index("};\n", text.index("coral[]")) + 3].replace("static constexpr", "inline constexpr")


def plane(out, before, tab, boss="mermaid"):
    """The sheets of the plane, after `before` of `boss`: ([(name, first sheet)], total, text)."""
    packer = pack_djimmi.Packer()
    tables = pack_djimmi.plane(packer, out)
    packer.number()
    packer.spot = {k: (page + before, u, v) for k, (page, u, v) in packer.spot.items()}
    clips = ""
    for name, rows_of, frames, mugs in tables():
        def rows(lines):
            return [tuple(map(int, re.findall(r"-?\d+", line))) for line in lines]
        clips += clip_table(f"{name}_clips", rows_of)
        tab.add(f"{boss}_plane", "SpriteFrame", f"{name}_frames", rows(frames))
        if name == "main":
            tab.add(f"{boss}_plane", "SpriteFrame", "mug_frames", rows(mugs))
    segments, at = [], before
    for name in ("Common", "Cuphead", "Mugman", "Super"):
        segments.append((name.lower(), at))
        at += len(packer.sheets[name])
    for number, sheet in enumerate(packer.order, before):
        units, texels = sheet.scale
        encode(sheet.pixels(), (SIDE * units // texels,) * 2, out / f"{boss}_atlas_{number}.gu")
    print(f"avion: {len(packer.order)} hojas, {segments}")
    return segments, at, clips


def up_to_date(out):
    header = HERE / "mermaid_sheets.h"
    if not header.is_file():
        return False
    counts = re.findall(r"constexpr int pages = (\d+)", header.read_text(encoding="utf8"))
    stems = "mermaid_atlas", "mermaid_bg_atlas"
    sheets = [out / f"{stem}_{i}.gu" for stem, n in zip(stems, counts) for i in range(int(n))] + [out / "mermaid.tab"]
    sources = [p for stem in stems for p in (ROOT / "assets").glob(f"{stem}_*.qoi")]
    sources += [ROOT / "shared" / f"{stem}.h" for stem in (*stems, "blimp_atlas", "blimp_extra_atlas", "cuphead_atlas")]
    sources += [HERE / f"pack_{n}.py" for n in ("mermaid", "bee", "clown", "baroness", "grim", "wally", "djimmi")]
    sources += [HERE / "mug_tiles.inc"]
    return all(p.is_file() for p in sheets) and min(p.stat().st_mtime for p in sheets) > max(
        p.stat().st_mtime for p in sources)


def build(out):
    if up_to_date(out):
        return print("mermaid: hojas al dia")
    out.mkdir(parents=True, exist_ok=True)
    before = pack_baroness.UNIT, pack_baroness.SPLIT
    pack_baroness.SPLIT = SPLIT
    actors, scenery = MermaidAtlas("mermaid_atlas"), MermaidAtlas("mermaid_bg_atlas")
    actors.scenery = scenery.scenery = scenery
    print("agua:", {name: round(scenery.line(name, 0)) for name in WAVES})
    tab = Tables("mermaid")
    text = pack(actors, [(GROUPS, UNIT), (HALF_GROUPS, HALF)], "mermaid_art", out, tab)
    own = int(re.search(r"pages = (\d+)", text)[1])
    pack_baroness.UNIT, pack_baroness.SPLIT = UNIT, before[1]
    segments, total, clips = plane(out, own, tab)
    text = text.replace(f"pages = {own};", f"pages = {total}, boss_pages = {own};", 1)
    text = "#pragma once\n// platforms/psp/pack_mermaid.py. Include atlas_types.h first.\n" + text
    text += tab.declare("mermaid_art") + "}\n"
    pack_baroness.SPLIT = SPLIT
    text += pack(scenery, [(BG_GROUPS, UNIT)], "mermaid_bg", out, tab) + tab.declare("mermaid_bg") + coral_text() + "}\n"
    pack_baroness.UNIT, pack_baroness.SPLIT = before
    text += "namespace mermaid_plane {\n// Primera hoja de cada grupo; las del super, a 1/4, van al final.\nconstexpr int "
    text += ", ".join(f"{name} = {first}" for name, first in segments) + ";\n" + clips
    text += tab.declare("mermaid_plane") + "}\n" + tab.text()
    (out / "mermaid.tab").write_bytes(tab.data)
    target = HERE / "mermaid_sheets.h"
    if not target.is_file() or target.read_text(encoding="utf8") != text:
        target.write_text(text, encoding="utf8", newline="\n")
    for sheet in out.glob("mermaid_*.gu"):  # encode() leaves the equal ones alone; they are fresh too
        sheet.touch()


if __name__ == "__main__":
    build(Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets")
