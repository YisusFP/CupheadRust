"""Sally Stageplay's sheets for the PSP: assets/sally_*.qoi repacked at the size of the console's screen.

    python platforms/psp/pack_sally.py [assets folder of the console]

One texel per pixel, sprites cut into several rectangles and grouped by moment of the fight, as in pack_bee.py. The
tables of frames are in sally.tab, that only this level loads, as in pack_wally.py. What this one adds:

- A set is up to 26 layers, one behind the other. Those that do not move are painted together here, as far as the
  actors that go between them allow, and lose what the ones in front always hide. Lanterns, fires and the moon still
  move on their own; the clouds of cardboard, the roof of the church and the footlights stay still.
- What turns keeps one rectangle: a cut would show while it rotates.

Writes sally_atlas_N.gu, sally_bg_atlas_N.gu, sally.tab and sally_sheets.h. Clips of the actors are the ones in
shared/sally_atlas.h; `parts` says where the pieces of each frame are.
"""
from functools import partial
from pathlib import Path
import re
import sys
import numpy as np
from PIL import Image, ImageFilter
import pack_baroness
from pack_bee import HERE, ROOT, SPLIT, UNIT, BeeAtlas, pack
from pack_wally import Tables

# Each line is drawn at the same time. `+`: clips that advance together, taken frame by frame.
GROUPS = """
Portrait
Idle ShadowOut ShadowIn
TakeOff Up RollTrans Roll Fall
Land LandTurn DiveStart Dive
Fan FanStick FanTilt FanGone Heart HeartIn
Kiss
UmbIntro UmbStart UmbSpin UmbEnd
TpOut
TpIn TpLoop TpEnd
IntroWait
Intro1+IntroTop
Priest PriestGone GroomMove
GroomYay GroomOhNo
Tada TadaLoop Wave Drive
GroomCrush Poof Crushed GroomShadow
Run RunEnd Cry
Intro2
MouseRun MouseHover MouseLaunch MouseTrans MouseSpin MouseBreak MouseSpring MouseCrank MouseGear
BabyBoy BabyBoyCry BabyGirl BabyGirlCry Bottle BottleSmash
NunBack NunFront NunPink NunDieBack+NunDieFront Ruler RulerPink RulerBreak RulerPinkBreak
NailDiag NailUp NailCry
PriestSide PriestUp PriestShake
Die2Start+Die2Ropes Die2+Die2Hang
PuppetIdle
PuppetStart PuppetAttack PuppetEnd
PuppetDie
HubbyIdle
HubbyStart HubbyAttack HubbyEnd
HubbyDie
SignBolt SignMeteor SignWave
BoltA BoltB BoltC
Meteor
MeteorSplit MeteorOpen
Star StarSpin
Wheel Trolley CherubRun CherubPush CherubSpin CherubShadow
Wave3 WaveFeet WaveShadow
AngelIdle
Brolly BrollyFloor BrollyShadow
Rose RosePink RoseFloor RoseFloorPink RoseThrow RoseThrown RoseStill
AngelDie
Bird1 Bird2 Bird3 Bird4 Bird5
PriestEnter
PriestBoil PriestBow PriestShock PriestShockBoil
BoyEnter GirlEnter
FianceEnter
BoyBoil BoyBow GirlBoil GirlBow FianceBoil FianceBow
BoyShock BoyShockBoil GirlShock GirlShockBoil FianceShock FianceShockBoil
NunEnter
NunBoil NunBow NunShock NunShockBoil
"""
WHOLE = re.compile(r"Brolly(Floor)?$|Lamp|Cupid")

# shared/render_sally.cpp: before which `order` each set lets an actor in, and which layers move by themselves.
ACTORS = {"church": (5, 48, 55, 59, 60, 61), "house": (7, 14), "nunnery": (7, 10, 29)}
MOVERS = re.compile(r"lanterns?_|back_moon|_fire(_0\d)?$")
LEFT, TOP, WIDE, HIGH = 700, 376, 1400, 752  # The part of the scene that the camera can reach.
SOLID, MARGIN = 250, 6  # A layer hides what is this far inside its opaque ink.
KEEP = "CupidLeft CupidRight Chandelier Car Cloud1 CloudShade1 Cloud2 CloudShade2 Cloud3 CloudShade3".split()


class SallyAtlas(BeeAtlas):
    thin = ()
    bleed = True

    def image(self, row, scale, whole=False):
        picture = super().image(row, scale)
        if whole:
            picture.info["whole"] = True
        return picture

    def drawings(self, name):
        for entry in super().drawings(name):
            if entry and WHOLE.match(name):
                key, image, *rest = entry
                entry = (*key, "whole"), partial(self.image, *image.args, True), *rest
            yield entry


class Scenery:
    """The clips of sally_bg_atlas for the console: sets already painted, what moves and the audience."""
    stem, thin, bleed, stains = "sally_bg_atlas", (), False, ()

    def __init__(self):
        self.pc = SallyAtlas(self.stem)
        rows = re.findall(r"static constexpr Layer (\w+)_layers\[\] = \{\n(.*?)\n\};", self.pc.rest, re.S)
        self.layers = {name: [(m[0], float(m[1]), float(m[2]), int(m[3]), int(m[4]), m[5], m[6]) for m in re.findall(
            r"\{(\w+), (-?[\d.]+)f, (-?[\d.]+)f, (-?\d+), (\d+), (\w+)\},(?: // (\w+))?", text)] for name, text in rows}
        self.names, self.clips, self.painted, self.tables, self.lines = [], [], {}, {}, []
        floor = [r for r in self.layers["frame"] if r[3] < 0]
        self.near = self.solid(r for r in self.layers["frame"] if r[3] >= 0)  # The frame of the stage hides too.
        for name in "church house nunnery purgatory finale".split():
            self.set(name, floor, ACTORS.get(name, ()))
        self.set("curtain", [], ())
        self.set("frame", [], (), [r for r in self.layers["frame"] if r[3] == 0], "Wing")
        self.set("frame", [], (), [r for r in self.layers["frame"] if r[3] > 0], "Lights")
        self.lines.append(" ".join(KEEP[:4]))
        self.lines.append(" ".join(KEEP[4:]))
        crowd = [r[0] for r in self.layers["crowd"]]
        self.lines.append(" ".join(crowd))
        for name in KEEP + crowd:
            self.keep(name)
        self.tables["crowd"] = [(r[0], r[1], r[2], r[3], r[4], r[5]) for r in self.layers["crowd"]]

    def neutral(self, name):
        return None

    def keep(self, name, alias=None):
        start, count, fps, loop = self.pc.clips[self.pc.names.index(name)]
        self.names.append(alias or name)
        self.clips.append((start, count, fps, loop))

    def picture(self, rows):
        """The layers, one over the other, as what the camera can see."""
        canvas = Image.new("RGBA", (WIDE, HIGH))
        for name, x, y, *_ in rows:
            _, image, ox, oy, _, _ = next(self.pc.drawings(name))
            sheet = Image.new("RGBA", canvas.size)
            sheet.paste(image(), (round(LEFT + x + ox), round(TOP - y + oy)))
            canvas.alpha_composite(sheet)
        return canvas

    def solid(self, rows):
        alpha = self.picture(rows).getchannel("A").point(lambda a: 255 * (a >= SOLID))
        return np.asarray(alpha.filter(ImageFilter.MinFilter(2 * MARGIN + 1))) > 0

    def set(self, name, floor, actors, rows=None, title=None):
        title = title or name.title()
        rows = sorted([(r[4], 0, r) for r in rows or self.layers[name]] + [(r[4], 1, r) for r in floor],
                      key=lambda e: e[:2])
        runs, last = [], None
        for order, _, row in rows:
            moves = bool(MOVERS.search(row[6]))
            apart = last is None or any(last <= a < order for a in actors)
            if moves or apart or runs[-1][1]:
                runs.append(([], moves))
            runs[-1][0].append(row)
            last = order
        table, fixed, line = [], [], []
        for run, moves in runs:
            if moves:
                clip = f"{title}Lamp{len(table)}"
                self.keep(run[0][0], clip)
                table.append((clip, *run[0][1:6]))
            else:
                clip = f"{title}{len(table)}"
                self.names.append(clip)
                self.clips.append((0, 1, "12.00000f", "true"))
                fixed.append((clip, run))
                table.append((clip, 0.0, 0.0, run[0][3], run[-1][4], "0"))
            line.append(clip)
        # From the front to the back, so that each one knows what hides it.
        hidden = np.zeros((HIGH, WIDE), bool) if name in ("frame", "curtain") else self.near.copy()
        for clip, run in reversed(fixed):
            picture = np.array(self.picture(run))
            picture[..., 3][hidden] = 0
            self.painted[clip] = Image.fromarray(picture)
            hidden |= self.solid(run)
        self.tables.setdefault(name, []).extend(table)
        self.lines.append(" ".join(line))

    def drawings(self, name):
        if name in self.painted:
            picture = self.painted[name]
            box = picture.getchannel("A").point(lambda a: 255 * (a > 8)).getbbox()
            # Same grid of texels in every layer: what meets here meets there.
            x0, y0 = box[0] // 8 * 8, box[1] // 8 * 8
            image = picture.crop((x0, y0, box[2], box[3]))
            yield (name,), lambda: image, x0 - LEFT, y0 - TOP, image.width, image.height
            return
        n = self.names.index(name)
        source = next(p for p, c in zip(self.pc.names, self.pc.clips) if c[0] == self.clips[n][0])
        for entry in self.pc.drawings(source):
            if WHOLE.search(name) and entry:
                key, image, *rest = entry
                entry = (*key, "whole"), partial(self.pc.image, *image.args[:2], True), *rest
            yield entry

    def text(self):
        out = "struct Layer { uint16_t clip; float x, y; int8_t layer; uint8_t order, move; };\n"
        out += re.search(r"enum Move \{.*?\};\n", self.pc.rest)[0]
        out += re.search(r"struct Swing.*?\n.*?\};\n", self.pc.rest, re.S)[0]
        for name, rows in self.tables.items():
            out += f"static constexpr Layer {name}_layers[] = {{\n"
            out += "".join(f"    {{{c}, {x:.1f}f, {y:.1f}f, {layer}, {order}, {move}}},\n"
                           for c, x, y, layer, order, move in rows) + "};\n"
        return out


def up_to_date(out):
    header = HERE / "sally_sheets.h"
    if not header.is_file():
        return False
    counts = re.findall(r"constexpr int pages = (\d+);", header.read_text(encoding="utf8"))
    stems = "sally_atlas", "sally_bg_atlas"
    sheets = [out / f"{stem}_{i}.gu" for stem, n in zip(stems, counts) for i in range(int(n))] + [out / "sally.tab"]
    sources = [p for stem in stems for p in (ROOT / "assets").glob(f"{stem}_*.qoi")]
    sources += [ROOT / "shared" / f"{stem}.h" for stem in stems]
    sources += [HERE / f"pack_{name}.py" for name in ("sally", "bee", "wally", "clown", "baroness", "grim")]
    return all(p.is_file() for p in sheets) and min(p.stat().st_mtime for p in sheets) > max(
        p.stat().st_mtime for p in sources)


def build(out):
    if up_to_date(out):
        return print("sally: hojas al dia")
    out.mkdir(parents=True, exist_ok=True)
    before = pack_baroness.UNIT, pack_baroness.SPLIT
    pack_baroness.SPLIT = SPLIT
    text = "#pragma once\n// platforms/psp/pack_sally.py. Include atlas_types.h first.\n"
    tab, scenery = Tables("sally"), Scenery()
    text += pack(SallyAtlas("sally_atlas"), [(GROUPS, UNIT)], "sally_art", out, tab) + tab.declare("sally_art") + "}\n"
    text += pack(scenery, [("\n".join(scenery.lines), UNIT)], "sally_bg", out, tab)
    text += tab.declare("sally_bg") + scenery.text() + "}\n" + tab.text()
    (out / "sally.tab").write_bytes(tab.data)
    pack_baroness.UNIT, pack_baroness.SPLIT = before
    target = HERE / "sally_sheets.h"
    if not target.is_file() or target.read_text(encoding="utf8") != text:
        target.write_text(text, encoding="utf8", newline="\n")
    for sheet in out.glob("sally_*.gu"):  # encode() leaves the equal ones alone; they are fresh too
        sheet.touch()


if __name__ == "__main__":
    build(Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets")
