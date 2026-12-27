"""Phantom Express' sheets for the PSP: assets/train_*.qoi repacked at the size of the console's screen.

    python platforms/psp/pack_train.py [assets folder of the console]

One texel per pixel, sprites cut into several rectangles and grouped by moment of the fight, as in pack_bee.py. The long
tables live in train.tab, as in pack_wally.py. What this one adds:

- The landscape is eleven layers that run past, up to 6452 pixels long, which the PC sheets keep in tiles. Here each one
  is a single drawing, a whole number of texels wide so that it meets its copy (`layers` carries those widths).
- Each layer loses the rows that a nearer one always covers, whatever its position.
- Most of what is drawn never changes its height: it loses what the top and the bottom of the screen always hide.
- The dark clouds and the two mists are soft: half size, on sheets of their own (`half_pages` on).

Everything is measured in scene pixels, so `clip_scale` is 1. Writes train_atlas_N.gu, train_bg_atlas_N.gu, train.tab and
train_sheets.h. Clips are the ones in shared/train_atlas.h and shared/train_bg_atlas.h.
"""
from functools import lru_cache, partial
from pathlib import Path
import re
import sys
import numpy as np
from PIL import Image
import pack_baroness
from pack_bee import BeeAtlas, HALF, SPLIT, UNIT, pack
from pack_robot import MARGIN, SOLID, TOP, erase
from pack_wally import Tables

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]

# Each line is drawn at the same time. `+`: clips that advance together, taken frame by frame.
GROUPS = """
Portrait CartTop CartBottom CartWheels CartShadow ValveOn ValveSpin ValveLines SparkA SparkB SparkC
Car CarWindows CarShadow CabooseWheels PlateFront PlateSideA PlateSideB SignA SignB RiderAA RiderBA RiderCA RiderAB RiderBB RiderCB
Pumpkin PumpkinDie Brick BrickFall BrickDie
Caboose CabooseWindows CabooseShadow
SpecterIntro
SpecterIdle
SpecterAttackStart SpecterAttackEnd
SpecterAttack
SpecterDeath
Eye EyeDie EyeBounce
CarBrokenA CarBrokenABack CarBrokenB CarBrokenBBack
ExplodeA+ExplodeB
HandIntro HandIdle
HeadIntro+HeadIntroTop
HeadIdle+HeadIdleTop
HandSlap+HandSlapTop HandHold+HandHoldTop
SlapFx+SlapFxBack
HandOut+HandOutTop HeadOut
HeadDeath HeadDeathLoop
HandDeath
CarCannons CarCannonsBack CannonL CannonM CannonR CannonLShoot CannonMShoot CannonRShoot GhostIntro Ghost Skull SkullDie GhostDie
CannonSmoke
GhoulIntro
GhoulIdle+GhoulIdleTop
GhoulStart+GhoulStartTop
GhoulCharge GhoulRelease GhoulNeck GhoulHead+GhoulHeadTop
ZapStart SineStart BoltDustStart
ZapLoop SineLoop BoltDustLoop
ZapEnd SineEnd BoltDustEnd BoltFlame BoltSpark BurstA BurstB
GhoulEnd+GhoulEndTop
GhoulDieNeck+GhoulDieHead
CarEngine CarEngineTop CarEngineWheels CarEngineBackWheels CarEngineShadow CarEngineRage CarEngineSteam
Run+RunBack+RunCover+TailOff
DoorClosed DoorOpening DoorOpen DoorClosing HeartIdle HeartHit FireSmallOpen FireLargeOpen FireSmall+FireLarge FireSmallClose+FireLargeClose
RunDustA RunDustB RunDustC Fire FireDieA FireDieB FireTrailA FireTrailB FireSpawn
RunAttack+RunBackAttack+RunCoverAttack+TailOffAttack
TailOn
TailOnAttack
NoseSmoke Bomb BombRoll BombDustA BombDustB
Die+DieBack
"""
BG_GROUPS = """
Bg0013
Bg0012
Bg0010
Bg0008
Bg0007a
Bg0006 TracksBack TracksFront
"""
BG_HALF = """
Bg0011
Bg0009 Bg0007b
"""
WHOLE = re.compile(r"Portrait|Rider|Ghost|Fire$")  # They turn, or fade as one piece.
PATCH = re.compile(r"(Head|Hand|Ghoul)\w*Top$|RunCover|GhoulHead|Bolt|Zap|Sine")  # Their edges have no outline.

# shared/render_train_cars.h and render_train_cast.h: height of what never leaves it.
HEIGHTS = """
-44 Caboose CabooseWindows CabooseWheels
-51 CabooseShadow CarShadow
-42 Car CarWindows CarBrokenA CarBrokenABack CarBrokenB CarBrokenBBack CarCannons CarCannonsBack ExplodeA ExplodeB
-60 CarEngine CarEngineTop CarEngineWheels CarEngineBackWheels CarEngineShadow CarEngineRage
-36 SpecterIntro SpecterIdle SpecterAttackStart SpecterAttack SpecterAttackEnd SpecterDeath
156 HeadIntro HeadIntroTop HeadIdle HeadIdleTop HeadOut HeadDeath HeadDeathLoop
-44 HandIdle HandIntro HandSlap HandSlapTop HandHold HandHoldTop HandOut HandOutTop HandDeath
-329 SlapFx SlapFxBack
149 GhoulIntro GhoulIdle GhoulIdleTop GhoulStart GhoulStartTop GhoulCharge GhoulRelease GhoulNeck GhoulHead GhoulHeadTop
149 GhoulEnd GhoulEndTop GhoulDieNeck GhoulDieHead
49 ZapStart ZapLoop ZapEnd SineStart SineLoop SineEnd
-266 BoltDustStart BoltDustLoop BoltDustEnd
50 Run RunAttack RunBack RunBackAttack RunCover RunCoverAttack TailOn TailOnAttack TailOff TailOffAttack Die DieBack
50 DoorOpening DoorOpen DoorClosing DoorClosed
"""
AT = {name: int(y) for y, *names in map(str.split, HEIGHTS.strip().splitlines()) for name in names}
SPECTER_X = 397  # It stays there until it dies.
RIGHT = 664


class TrainAtlas(BeeAtlas):
    thin = frozenset()
    # The ghouls, the bones, the lightning and the metal of the engine.
    stains = (204, 156, 172), (243, 243, 243), (255, 238, 32), (142, 116, 158)

    def __init__(self, stem):
        super().__init__(stem)
        source = (ROOT / "shared" / f"{stem}.h").read_text(encoding="utf8")
        # (clip, width, speed, order), from the farthest to the nearest.
        self.layers = re.findall(r"\{(\w+), (\d+), ([\d.]+f), (-?\d+)\},", source.split("layers[]")[-1]) if "layers[]" in source else []
        self.strips = {name: number for number, (name, *_) in enumerate(self.layers)}

    def neutral(self, name):
        return None

    def drawings(self, name):
        if name in self.strips:
            strip = self.strip(name)
            _, oy = self.corner(name)
            yield (name,), partial(self.seen, name, 0), -strip.width // 2, oy, *strip.size
            return
        for n, entry in enumerate(super().drawings(name)):
            if entry is None or entry[5] <= 1:
                yield None
                continue
            key, _, ox, oy, w, h = entry
            yield (*key, AT.get(name), self.edge(name)), partial(self.seen, name, n), ox, oy, w, h

    @staticmethod
    def edge(name):
        return SPECTER_X if name.startswith("Specter") and name != "SpecterDeath" else None

    def tiles(self, name):
        start, count = self.clips[self.names.index(name)][:2]
        return self.frames[start:start + count]

    def corner(self, name):
        return min(row[5] for row in self.tiles(name)), self.tiles(name)[0][6]

    @lru_cache(None)
    def strip(self, name):
        """One turn of a layer, without the soft column at each side."""
        rows = self.tiles(name)
        left = self.corner(name)[0]
        turn = Image.new("RGBA", (max(r[5] + r[3] for r in rows) - left, max(r[4] for r in rows)))
        for row in rows:
            turn.paste(self.image(row, 1), (row[5] - left, 0))
        pixels = np.array(turn)
        pixels[:, :2], pixels[:, -2:] = pixels[:, 2:3], pixels[:, -3:-2]
        step = HALF if name in BG_HALF.split() else UNIT
        wide = round(turn.width / step) * step
        return Image.fromarray(pixels).resize((wide, turn.height), Image.Resampling.LANCZOS)

    @lru_cache(None)
    def covered(self, name):
        """The rows of the scene (from TOP down) that some nearer layer always covers."""
        rows = np.zeros(2 * TOP, bool)
        for other, number in self.strips.items():
            if number <= self.strips[name]:
                continue
            first = TOP + self.corner(other)[1]
            for y in np.flatnonzero((np.asarray(self.strip(other).getchannel("A")) >= SOLID).all(1)):
                if 0 <= first + y < len(rows):
                    rows[first + y] = True
        return np.array([rows[max(0, y - MARGIN):y + MARGIN + 1].all() for y in range(len(rows))])

    def seen(self, name, n):
        """The drawing without what the edge of the screen or the layers in front always hide."""
        if name in self.strips:
            picture, oy = self.strip(name), self.corner(name)[1]
            rows = np.arange(picture.height) + TOP + oy
            outside = (rows < 0) | (rows >= 2 * TOP)
            gone = outside | self.covered(name)[np.clip(rows, 0, 2 * TOP - 1)]
            hidden = np.repeat(gone[:, None], picture.width, 1)
            picture = erase(picture, hidden)
            # Almost opaque: solid, so that the console skips what it covers (occlusion.h).
            picture.putalpha(picture.getchannel("A").point(lambda a: 255 if a >= SOLID - 5 else a))
            picture.info["wraps"] = True
            return picture
        row = self.tiles(name)[n]
        picture = self.image(row, 1)
        if name in AT:
            y = np.arange(picture.height) + row[6] - AT[name]  # It grows down.
            hidden = np.repeat((np.abs(y) > TOP)[:, None], picture.width, 1)
            if self.edge(name):
                hidden[:, np.arange(picture.width) + row[5] + self.edge(name) > RIGHT] = True
            picture = erase(picture, hidden)
        picture.info.update(stain=bool(PATCH.match(name)), whole=bool(WHOLE.match(name)))
        return picture

    def table(self):
        """`layers` of shared/train_bg_atlas.h with the widths of here."""
        rows = "".join(f"    {{{name}, {self.strip(name).width}, {speed}, {order}}},\n" for name, _, speed, order in self.layers)
        return ("struct Layer { uint8_t clip; uint16_t width; float speed; int16_t order; };\n"
                "inline constexpr Layer layers[] = {\n" + rows + "};\n")


def up_to_date(out):
    header = HERE / "train_sheets.h"
    if not header.is_file():
        return False
    counts = re.findall(r"constexpr int pages = (\d+);", header.read_text(encoding="utf8"))
    stems = "train_atlas", "train_bg_atlas"
    sheets = [out / f"{stem}_{i}.gu" for stem, n in zip(stems, counts) for i in range(int(n))] + [out / "train.tab"]
    sources = [p for stem in stems for p in (ROOT / "assets").glob(f"{stem}_*.qoi")]
    sources += [ROOT / "shared" / f"{stem}.h" for stem in stems]
    sources += [HERE / f"pack_{name}.py" for name in ("train", "robot", "bee", "wally", "clown", "baroness", "grim")]
    return all(p.is_file() for p in sheets) and min(p.stat().st_mtime for p in sheets) > max(
        p.stat().st_mtime for p in sources)


def build(out):
    if up_to_date(out):
        return print("train: hojas al dia")
    out.mkdir(parents=True, exist_ok=True)
    before = pack_baroness.UNIT, pack_baroness.SPLIT
    pack_baroness.SPLIT = SPLIT
    tab = Tables("train")
    text = "#pragma once\n// platforms/psp/pack_train.py. Include atlas_types.h first.\n"
    text += pack(TrainAtlas("train_atlas"), [(GROUPS, UNIT)], "train_art", out, tab) + tab.declare("train_art") + "}\n"
    scenery = TrainAtlas("train_bg_atlas")
    text += pack(scenery, [(BG_GROUPS, UNIT), (BG_HALF, HALF)], "train_bg", out, tab)
    text += scenery.table() + tab.declare("train_bg") + "}\n" + tab.text()
    (out / "train.tab").write_bytes(tab.data)
    pack_baroness.UNIT, pack_baroness.SPLIT = before
    target = HERE / "train_sheets.h"
    if not target.is_file() or target.read_text(encoding="utf8") != text:
        target.write_text(text, encoding="utf8", newline="\n")
    for sheet in out.glob("train_*.gu"):  # encode() leaves the equal ones alone; they are fresh too
        sheet.touch()


if __name__ == "__main__":
    build(Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets")
