"""King Dice's sheets for the PSP (board and last fight): assets/dice_rey_*.qoi at the size of the console's screen.

    python platforms/psp/pack_dice_rey.py [assets folder of the console]

One texel per pixel, sprites cut into several rectangles and grouped by moment, as in pack_bee.py; pack_palace.py has
what the whole palace shares. What this one adds:

- The inside of the mouth that swallows the screen is plain black. Its largest rectangle is not stored: `dark` says where
  it goes and the console fills it without a texture.
- The vignette is soft and has a hundred shades of alpha: half size, on a sheet of its own (`half_pages` on).
- An arm that is only drawn behind the same drawings of the head loses what they always hide.

Writes dice_rey_atlas_N.gu, dice_rey_bg_atlas_N.gu, dice_rey.tab and dice_rey_sheets.h. Clips are the ones in
shared/dice_rey_atlas.h, that has both sets.
"""
from functools import lru_cache
from pathlib import Path
import re
import sys
import numpy as np
from PIL import Image, ImageFilter
import pack_palace
from pack_bee import UNIT
from pack_palace import ROOT, PalaceAtlas
from pack_robot import MARGIN, SOLID


# Each line is drawn at the same time. `+`: clips that advance together, taken frame by frame.
GROUPS = """
Portrait Empty Marker MarkerMove Spin1 Spin2 Spin3 Back1 Back2 Back3 Choice1 Choice2 Choice3 DieGone Heart
ClubIn ClubWalk PinkIn PinkWalk
Idle
Intro
Reveal
Reveal2
EagerStart EagerToReveal+EagerToRevealBody EagerLeft+EagerLeftBody ToRight+ToRightBody EagerRight+EagerRightBody ToLeft+ToLeftBody
Eat EatEnd EatMouth
AttackLeft+AttackLeftBody
LoopLeft+LoopLeftBody
EndLeft
AttackRight+AttackRightBody
LoopRight+LoopRightBody
EndRight
Death
"""
BG_GROUPS = """
Table Space Cleared Odds SpaceHeart
Painting ChipsLeft ChipsRight
"""

# shared/render_dice_rey.cpp: where each thing that stays still is drawn.
KING = -3, 51
STILL = {"Painting": (7.4, 147.55), "Table": (-5, -142), "Vignette": (-17.176, 80.793)}
KING_CLIPS = re.compile(r"Idle|Intro|Reveal|Eager|To(Left|Right)|Eat|Attack|Loop|End|Death")
EDGE = 640 + 25 + 25  # The camera follows the player up to 25 units; the rest is for the shakes.
ARMS = {"LoopLeftBody": "LoopLeft", "LoopRightBody": "LoopRight"}  # Every one of their drawings has its own head.
DARK = 14, 7  # Units: the smallest side worth a rectangle, and how far inside the black it stays.


def largest(free):
    """The largest rectangle of true cells, (x0, y0, x1, y1)."""
    best, high = (0, 0, 0, 0, 0), np.zeros(free.shape[1] + 1, int)
    for y, row in enumerate(free):
        high[:-1] = np.where(row, high[:-1] + 1, 0)
        stack = []
        for x, h in enumerate(high):
            start = x
            while stack and stack[-1][1] >= h:
                start, tall = stack.pop()
                best = max(best, ((x - start) * tall, start, y + 1 - tall, x, y + 1))
            stack.append((start, h))
    return best[1:]


class ReyAtlas(PalaceAtlas):
    edge = EDGE

    def still(self, name):
        return STILL.get(name) or (KING if KING_CLIPS.match(name) else None)

    def extra(self, name, n):
        """The head in front of an arm, or that it is the mouth."""
        return self.rows(ARMS[name])[n] if name in ARMS else name.startswith("Eat")

    def hide(self, picture, row, extra):
        if isinstance(extra, tuple):
            return self.behind(row, extra)
        if extra and (dark := self.dark(row)):
            hidden = np.zeros((picture.height, picture.width), bool)
            x0, y0, x1, y1 = (v + DARK[1] * s for v, s in zip(dark, (1, 1, -1, -1)))
            hidden[y0:y1, x0:x1] = True  # The rest of the rectangle stays under the drawing: no seam.
            return hidden
        return None

    @lru_cache(None)
    def dark(self, row):
        """The plain black inside a drawing, in its own pixels. None: too small."""
        pixels = np.asarray(self.image(row, 1))
        black = (pixels[..., 3] >= 254) & (pixels[..., :3].max(-1) <= 2)
        tall, wide = (v // UNIT for v in black.shape)
        x0, y0, x1, y1 = (v * UNIT for v in largest(black[:tall * UNIT, :wide * UNIT].reshape(tall, UNIT, wide, UNIT).all((1, 3))))
        return (x0, y0, x1, y1) if min(x1 - x0, y1 - y0) >= DARK[0] * UNIT else None

    def behind(self, row, front):
        """What a drawing with the same anchor lets nobody see."""
        alpha = self.image(front, 1).getchannel("A").point(lambda a: 255 * (a >= SOLID))
        alpha = Image.fromarray(np.pad(np.asarray(alpha), MARGIN))
        solid = np.asarray(alpha.filter(ImageFilter.MinFilter(2 * MARGIN + 1)))[MARGIN:-MARGIN, MARGIN:-MARGIN] > 0
        out = np.zeros((row[4], row[3]), bool)
        dx, dy = row[5] - front[5], row[6] - front[6]
        x0, y0 = max(0, -dx), max(0, -dy)
        x1, y1 = min(row[3], front[3] - dx), min(row[4], front[4] - dy)
        if x1 > x0 and y1 > y0:
            out[y0:y1, x0:x1] = solid[y0 + dy:y1 + dy, x0 + dx:x1 + dx]
        return out

    def darks(self):
        """`dark`: for each drawing of `Eat`, the black rectangle from the anchor of the king (it grows down)."""
        out = []
        for row in self.rows("Eat"):
            x0, y0, x1, y1 = self.dark(row) or (0, 0, 0, 0)
            out.append(f"{{{x0 + row[5]},{y0 + row[6]},{x1 - x0},{y1 - y0}}}" if x1 else "{0,0,0,0}")
        assert self.rows("EatEnd") == self.rows("Eat")[-1:] and all(
            a == b for a, b in zip(self.rows("Eat"), self.rows("EatMouth")) if b[3] > 1)
        return ("struct Dark { int16_t x, y, w, h; };\ninline constexpr Dark dark[] = {\n" +
                "".join(",".join(out[i:i + 8]) + ",\n" for i in range(0, len(out), 8)) + "};\n")


class Scenery(ReyAtlas):
    half = "Vignette"


def build(out):
    pack_palace.build("rey", out, lambda: ReyAtlas("rey"), GROUPS, lambda: Scenery("rey", True), BG_GROUPS, ReyAtlas.darks)


if __name__ == "__main__":
    build(Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets")
