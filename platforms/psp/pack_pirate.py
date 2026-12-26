"""Captain Brineybeard's sheets for the PSP: assets/pirate_*.qoi repacked at the size of the console's screen.

    python platforms/psp/pack_pirate.py [assets folder of the console]

One texel per pixel, sprites cut into several rectangles and grouped by moment of the fight, as in pack_bee.py. The
camera never moves and most of what is drawn stays where it is, so here each drawing also loses what is never seen:

- The ship, the captain and the sail go past the right edge of the screen.
- The four waves run on the same clock. The two at the back are painted into one drawing (`WaterD`; `WaterC` is left
  empty), and each one loses what the wave in front, the dock or the ship always covers.
- The clouds end where the sea begins, and each one is a whole number of texels wide so that it meets its copy.

Everything here is measured in scene pixels, so `clip_scale` is 1 (the waves and the ink also carry the stretch that
render_pirate.cpp gives them on PC). The ink that darkens the screen is soft: half size, on a sheet of its own.

Writes pirate_atlas_N.gu, pirate_bg_atlas_N.gu, pirate_sheets.h and pirate.tab (the long tables). Clips are the ones in shared/pirate_atlas.h and
shared/pirate_bg_atlas.h; `parts` says where the pieces of each frame are.
"""
from functools import lru_cache, partial
from pathlib import Path
import re
import sys
import numpy as np
from PIL import Image, ImageFilter
import pack_baroness
from pack_bee import BeeAtlas, HALF, SPLIT, UNIT, pack
from pack_wally import Tables

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]

# Each line is drawn at the same time. `+`: clips that advance together, taken frame by frame.
GROUPS = """
Portrait BoatIdle BoatBlink Idle IdleB IdleBP IdleP
Barrel BarrelSafe BarrelReady
BarrelFall BarrelSmash BarrelDown BarrelUp BarrelRise DustA+ChipsA DustB+ChipsB
Laugh
GunStart+GunStartTop
Gun+GunTop Shoot+ShootTop MuzzleA MuzzleB
PinkA PinkB PinkC PeaA PeaB PeaC PinkADie PinkBDie PinkCDie PeaADie PeaBDie PeaCDie
GunEnd+GunEndTop
WhistleStart
WhistleLoop WhistleEnd WhistleA WhistleB WhistleC
Cannon
Cannonball SmokeA SmokeB
SquidEnter+SquidSplashA+SquidSplashB
SquidStart SquidAttack Blob BlobDie
SquidExit
SquidDie
SplatLargeA SplatLargeB SplatLargeC SplatSmallA SplatSmallB
Fin
Bite+SharkSplash BiteEnd
Leave LeaveHurt
Scope DogJump DogSlide DogDead DogBoom DogSplashA DogSplashB
WinceStart Wince
Transform+TransformSplash
Whale+Jaw+Uvula
UvulaShoot BubbleGrow Bubble BubbleDie Fall FallSplash
BeamCharge BeamDelay
BeamGrow Beam BeamFade BeamOpen BeamHold BeamClose
WhaleDeath
Knockout EasyDeath
"""
HALF_GROUPS = """
InkScreen
"""
BG_GROUPS = """
CloudA CloudB CloudC CloudD DockBack DockFront Mast Rail Sail SailFast
WaterD+WaterB+WaterA
WaterC
"""
WAVES = "WaterA", "WaterB", "WaterC", "WaterD"

# shared/render_pirate.cpp and render_pirate_cast.h: where each one is drawn. With a range, it sways up to there.
SPILL = 1.04
BOB = 50
PIRATE, BOAT = (603.9, -44.1), (330.0, -139.9)
AT = {"Knockout": (506.9, 167.9), "Mast": (650.0, 140.1), "Sail": (602.0, 264.1), "SailFast": (602.0, 264.1),
      "Rail": (607.0, 19.1), "DockBack": (-876.0, -390.0), "DockFront": (-876.0, -390.0), "WaterA": (0, -395.5),
      "WaterB": (0, -416.5), "WaterC": (0, -261.7), "WaterD": (0, -195.5), "InkScreen": (0, 0),
      "Fall": None, "FallSplash": None}
AT.update(dict.fromkeys("Idle IdleB IdleBP IdleP Laugh WhistleStart WhistleLoop WhistleEnd GunStart GunStartTop Gun "
                        "GunTop Shoot ShootTop GunEnd GunEndTop".split(), PIRATE))
AT.update(dict.fromkeys("BoatIdle BoatBlink Cannon EasyDeath WinceStart Wince Transform Whale Jaw Uvula UvulaShoot "
                        "BeamCharge BeamDelay BeamOpen BeamHold BeamClose WhaleDeath".split(), BOAT))
AT.update(dict.fromkeys(["BeamGrow", "Beam", "BeamFade"], (490.0, -64.86)))
STILL = {"DockBack", "DockFront", "BeamGrow", "Beam", "BeamFade", "InkScreen", *WAVES}
# The scene as a picture: what the camera can reach when it shakes, in scene pixels.
LEFT, TOP, WIDE, TALL = -664, 384, 1328, 768
SOLID, MARGIN = 250, 10  # A layer hides what is this far inside its opaque ink.


class PirateAtlas(BeeAtlas):
    thin = frozenset()
    scenery = None  # The other atlas, set in build().

    def neutral(self, name):
        return None

    def spill(self, name):
        return (SPILL, SPILL if name == "InkScreen" else 1) if name in WAVES or name == "InkScreen" else (1, 1)

    def drawn(self, name, n):
        """Frame `n` as (picture, left, top) with its corner in scene pixels from the anchor."""
        clip = self.names.index(name)
        start, count = self.clips[clip][:2]
        page, x, y, w, h, ox, oy = self.frames[start + n % count]
        sx, sy = (self.scale[clip] * s for s in self.spill(name))
        picture = self.page(page).crop((x, y, x + w, y + h))
        size = round(w * sx), round(h * sy)
        if size != picture.size:
            picture = picture.resize(size, Image.Resampling.LANCZOS)
        return picture, round(ox * sx), round(oy * sy)

    def on_scene(self, name, n):
        """The same frame painted over an empty scene."""
        picture, ox, oy = self.drawn(name, n)
        x, y = AT[name]
        scene = Image.new("RGBA", (WIDE, TALL))
        scene.paste(picture, (round(x) + ox - LEFT, TOP - round(y) + oy))
        return scene

    @lru_cache(None)
    def solid(self, name, n):
        """Where this frame lets nothing through."""
        alpha = self.on_scene(name, n).getchannel("A").point(lambda a: 255 * (a >= SOLID))
        return np.asarray(alpha.filter(ImageFilter.MinFilter(2 * MARGIN + 1))) > 0

    @lru_cache(None)
    def always(self, *names):
        """Where some of these waves always lets nothing through, whatever the frame."""
        count = self.clips[self.names.index(names[0])][1]
        out = np.ones((TALL, WIDE), bool)
        for n in range(count):
            out &= np.logical_or.reduce([self.solid(name, n) for name in names])
        return out

    def drawings(self, name):
        clip = self.names.index(name)
        start, count = self.clips[clip][:2]
        if name == "WaterC":  # It is inside WaterD.
            yield from [None] * count
            return
        for n in range(0, count, 2 if name in self.thin else 1):
            row = self.frames[start + n]
            if not row[3]:
                yield None
                continue
            if name in WAVES:
                picture = self.wave(name, n)
                yield (name, n), partial(lambda p: p, picture[0]), *picture[1:], *picture[0].size
                continue
            sx, sy = (self.scale[clip] * s for s in self.spill(name))
            sized = round(row[5] * sx), round(row[6] * sy), round(row[3] * sx), round(row[4] * sy)
            if name.startswith("Cloud"):
                sized = (*sized[:2], self.cloud(name).width, sized[3])
            yield (*row[:5], AT.get(name), name in LIFTED), partial(self.seen, name, n), *sized

    @lru_cache(None)
    def cloud(self, name):
        """One turn of a cloud: render_pirate.cpp repeats it every `w - 1` pixels on PC and every `w` here."""
        picture = self.drawn(name, 0)[0]
        turn = picture.crop((0, 0, picture.width - 1, picture.height))
        return turn.resize((round(turn.width / UNIT) * UNIT, turn.height), Image.Resampling.LANCZOS)

    def wave(self, name, n):
        """A wave without what is behind something else, as a crop of the scene."""
        scene = self.on_scene(name, n)
        hidden = self.always("WaterA") | self.solid("WaterA", n) if name != "WaterA" else np.zeros((TALL, WIDE), bool)
        if name != "WaterA":
            hidden = hidden | self.solid("DockBack", 0)
        if name == "WaterD":
            scene.alpha_composite(self.on_scene("WaterC", n))
            hidden = hidden | self.solid("WaterB", n)
        scene = erase(scene, hidden)
        box = scene.getchannel("A").point(lambda a: 255 * (a > 9)).getbbox()
        x, y = AT[name]
        return scene.crop(box), box[0] + LEFT - round(x), box[1] - TOP + round(y)

    def seen(self, name, n):
        """The drawing without what the edge of the screen or the layers in front always hide."""
        picture, ox, oy = self.drawn(name, n)
        if name.startswith("Cloud"):
            sea = self.always("WaterA", "WaterB", "WaterC", "WaterD").all(1)
            first = TOP - {"CloudA": -210, "CloudB": -160, "CloudC": -130, "CloudD": -110}[name] + oy
            picture = self.cloud(name)
            hidden = np.zeros((picture.height, picture.width), bool)
            rows = np.arange(picture.height) + first
            hidden[(rows >= TALL) | sea[np.clip(rows, 0, TALL - 1)]] = True
            picture = erase(picture, hidden)
            picture.info["wraps"] = True
            return picture
        at = AT.get(name)
        if not at:
            return picture
        cover = np.zeros((TALL, WIDE), bool)
        cover |= self.scenery.always("WaterA")
        if name == "DockBack":
            cover = cover | self.scenery.solid("DockFront", 0)
        hidden = np.ones((picture.height, picture.width), bool)
        for sway in (0,) if name in STILL else (0, BOB, 70):  # 70: `Y_TRANSFORMED`
            left, top = round(at[0]) + ox - LEFT, TOP - round(at[1] + sway) + oy
            here = np.ones_like(hidden)  # Outside the scene nothing is seen.
            x0, y0 = max(0, -left), max(0, -top)
            x1, y1 = min(picture.width, WIDE - left), min(picture.height, TALL - top)
            if x1 > x0 and y1 > y0:
                here[y0:y1, x0:x1] = cover[y0 + top:y1 + top, x0 + left:x1 + left]
            hidden &= here
        if name in LIFTED:  # They fly away upwards: only the sides are safe.
            columns = np.arange(picture.width) + round(at[0]) + ox - LEFT
            hidden = np.broadcast_to((columns < 0) | (columns >= WIDE), hidden.shape)
        return erase(picture, hidden)


# What `LaunchPirate` throws into the air.
LIFTED = {"Idle", "IdleB", "IdleBP", "IdleP", "Mast", "Rail", "Sail", "SailFast"}


def erase(picture, hidden):
    """The colour stays, so that the edge does not darken when the picture is reduced."""
    pixels = np.array(picture)
    pixels[..., 3][hidden] = 0
    return Image.fromarray(pixels)


def up_to_date(out):
    header = HERE / "pirate_sheets.h"
    if not header.is_file():
        return False
    counts = re.findall(r"constexpr int pages = (\d+);", header.read_text(encoding="utf8"))
    stems = "pirate_atlas", "pirate_bg_atlas"
    sheets = [out / f"{stem}_{i}.gu" for stem, n in zip(stems, counts) for i in range(int(n))] + [out / "pirate.tab"]
    sources = [p for stem in stems for p in (ROOT / "assets").glob(f"{stem}_*.qoi")]
    sources += [ROOT / "shared" / f"{stem}.h" for stem in stems]
    sources += [HERE / f"pack_{name}.py" for name in ("pirate", "bee", "clown", "baroness", "grim", "wally")]
    return all(p.is_file() for p in sheets) and min(p.stat().st_mtime for p in sheets) > max(
        p.stat().st_mtime for p in sources)


def build(out):
    if up_to_date(out):
        return print("pirate: hojas al dia")
    out.mkdir(parents=True, exist_ok=True)
    before = pack_baroness.UNIT, pack_baroness.SPLIT
    pack_baroness.SPLIT = SPLIT
    actors, scenery = PirateAtlas("pirate_atlas"), PirateAtlas("pirate_bg_atlas")
    actors.scenery = scenery.scenery = scenery
    text = "#pragma once\n// platforms/psp/pack_pirate.py. Include atlas_types.h first.\n"
    tab = Tables("pirate")
    text += pack(actors, [(GROUPS, UNIT), (HALF_GROUPS, HALF)], "pirate_art", out, tab) + tab.declare("pirate_art") + "}\n"
    text += pack(scenery, [(BG_GROUPS, UNIT)], "pirate_bg", out, tab) + tab.declare("pirate_bg") + "}\n" + tab.text()
    (out / "pirate.tab").write_bytes(tab.data)
    pack_baroness.UNIT, pack_baroness.SPLIT = before
    target = HERE / "pirate_sheets.h"
    if not target.is_file() or target.read_text(encoding="utf8") != text:
        target.write_text(text, encoding="utf8", newline="\n")
    for sheet in out.glob("pirate_*.gu"):  # encode() leaves the equal ones alone; they are fresh too
        sheet.touch()


if __name__ == "__main__":
    build(Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets")
