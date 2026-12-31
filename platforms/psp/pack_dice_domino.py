"""Pip and Dot's sheets for the PSP: assets/dice_domino_*.qoi at the size of the console's screen.

    python platforms/psp/pack_dice_domino.py [assets folder of the console]

As in pack_palace.py. What this one adds:

- Five layers scroll and repeat (`LOOPS`): each one is stored with the beginning of its next copy at its end, because its
  length is not a whole number of texels. render_dice_domino.cpp knows the real length.
- The vignette is soft: half size, on a sheet of its own (`half_pages` on).
- The curves of the scenery travel with its clips (`curves`): the drawing is the same as on PC.
"""
from pathlib import Path
import re
import sys
import numpy as np
from PIL import Image
import pack_baroness
import pack_bee
import pack_palace
from pack_baroness import TEXEL
from pack_bee import UNIT, up
from pack_clown import INK
from pack_grim import whole_pieces
from pack_palace import ROOT, PalaceAtlas

GROUPS = """
Portrait BirdLeft BirdDropStart BirdDrop BirdDropEnd BirdRight BirdDeath Dots Top1 Top2 Mid1 Mid2 Btm1 Btm2 MeltStart Melt
GemBlue GemOrange GemPink GemLines HitA HitB HitC Blast Poof
IntroStart Intro
Idle
BallAttack
BirdAttack
DeathStart Death
"""
BG_GROUPS = """
White Floor Wall
Close Teeth Under Cog4 Cog3 Casing Cog2 Cog1 BackWall Back1 Tube1 Top1 Back2 Tube2 Top2
Far Mid
Tile1 Tile2 Tile3 Tile4 Tile5 GearSmall GearMid GearBig Wheel WallShadow FloorShadow
"""
# shared/render_dice_domino.cpp. Of what only moves along one axis, the other one.
STILL = {"White": (-45, -6), "Vignette": (0, 0), "Under": (-125, -389.513), "FloorShadow": (589, -285)}
LOOPS = {"Far": 1, "Mid": 0, "Close": 1, "Teeth": 0, "Floor": 0}  # Axis: 0 = sideways.
LAP = 3  # Pixels of the scene: each copy goes to a whole pixel of the screen, that is up to 2.7 of these.


class DominoAtlas(PalaceAtlas):
    whole = r"Cog|Casing|Gear|Wheel|Hit|Blast|Poof|Portrait"

    def still(self, name):
        return STILL.get(name) if self.space.endswith("_bg") else None


class Scenery(DominoAtlas):
    half = "Vignette"

    def drawings(self, name):
        if name in LOOPS:
            yield self.loop(name)
        else:
            yield from super().drawings(name)

    def loop(self, name):
        row, axis = self.rows(name)[0], LOOPS[name]
        x, y = (v // UNIT * UNIT for v in row[5:7])
        w, h = (up(size + LAP, UNIT) if n == axis else up(at % UNIT + size, UNIT)
                for n, (size, at) in enumerate(zip(row[3:5], row[5:7])))
        reach = [1, 1]
        reach[1 - axis] = 0
        one, around = self.image(row, 1), Image.new("RGBA", (w + 2 * UNIT, h + 2 * UNIT))
        for turn in (-1, 0, 1):
            around.paste(one, (row[5] - x + UNIT + turn * reach[0] * row[3], row[6] - y + UNIT + turn * reach[1] * row[4]))
        picture = Image.new("RGBA", (1, 1))
        picture.info["pieces"] = pieces(np.asarray(around), w, h)
        return ("loop", name), lambda: picture, x, y, w, h


def pieces(pixels, wide, tall):
    """Like pack_bee.cut, of a drawing that already has UNIT real pixels around it."""
    ink = (pixels[UNIT:-UNIT, UNIT:-UNIT, 3] >= INK).reshape(tall // UNIT, UNIT, wide // UNIT, UNIT).any((1, 3))
    size = (wide // UNIT + 2) * TEXEL, (tall // UNIT + 2) * TEXEL
    small = np.asarray(Image.fromarray(pixels).resize(size, Image.Resampling.LANCZOS))
    small = small[TEXEL - 1:1 - TEXEL, TEXEL - 1:1 - TEXEL]
    pack_baroness.UNIT = UNIT
    return [pack_baroness.Piece(small, cell, (wide, tall)) for cell in whole_pieces(ink)]


def curves(_):
    """`Key`, `Track`, `keys` and `curves` of dice_domino_bg, that has no room of its own in pack_palace.build."""
    text = (ROOT / "shared/dice_domino_atlas.h").read_text(encoding="utf8").split("\nnamespace dice_domino_bg ")[1]
    found = re.search(r"struct Key \{.*?\bcurves\[\] = \{.*?\n?\};", text, re.S)[0].replace("static constexpr", "inline constexpr")
    return f"}}\nnamespace dice_domino_bg {{\n{found}\n}}\nnamespace dice_domino_art {{\n"


def build(out):
    if pack_palace.up_to_date("domino", out):
        return print("dice_domino: hojas al dia")
    cut = pack_bee.cut
    pack_bee.cut = lambda image, *more: image.info["pieces"] if "pieces" in image.info else cut(image, *more)
    pack_palace.build("domino", out, lambda: DominoAtlas("domino"), GROUPS, lambda: Scenery("domino", True), BG_GROUPS, curves)
    pack_bee.cut = cut


if __name__ == "__main__":
    build(Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets")
