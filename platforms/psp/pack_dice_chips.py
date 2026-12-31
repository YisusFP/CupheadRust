"""Chips Bettigan's sheets for the PSP: assets/dice_chips_*.qoi at the size of the console's screen.

    python platforms/psp/pack_dice_chips.py [assets folder of the console]

As in pack_palace.py. What this one adds:

- The camera leans up to a degree, so nothing lands on the grid of the screen and what the edge hides is a bit less.
- The three sheets of the scenery are shared out by hand (`by_colour`).
- The smoke is drawn with Screen, where black does nothing: it goes at half size on sheets of its own (`half_pages` on)
  and its black is clear, so that occlusion.h skips it (`tidy`).
- The port enters with the scene already started: the first drawings of the hand are never seen.
"""
from pathlib import Path
import re
import sys
import numpy as np
from PIL import Image
import pack_bee
import pack_palace
from pack_grim import fill, fits
from pack_palace import ROOT, SIDE, TOP, PalaceAtlas

GROUPS = """
Portrait Open2 Open3 Open4 Open5 Open6 Open7 Open8 Close2 Close3 Close4 Close5 Close6 Close7 Close8 CloseBody Idle Bounce
Open1 Close1
Intro
Fall Crash Laid HatStart HatFloat HatLand
"""
BG_GROUPS = """
Far Main Arm Pile Hands
"""
SMOKE = "Smoke", "Smoke2", "Cigar", "Cigar2"
BLACK = 3  # Of 255. Added to the picture it does not reach half a step of the 5-6-5 screen.
STEP = 4  # Of 255: the colours of the smoke.
FAR = 668  # `edge` of the picture at the back: with this its two halves fit side by side.
UNSEEN = 16  # Drawings of `Intro` before MINI_LEAD (0.708 s at 24 per second), core/src/levels/dice_palace/mod.rs.


class ChipsAtlas(PalaceAtlas):
    edge, top = SIDE + 16, TOP + 24
    whole = r"(?!Intro|Crash|Far|Main|Smoke|Cigar)"  # The rest is small: in one piece it turns without a seam.
    # shared/render_dice_chips.cpp
    fixed = {"Intro": (464, 221), "Far": (-18.06, 56.363), "Main": (-2.5277, -5.6372), "Arm": (485, -172),
             "Pile": (-279.53, -339.64), "Hands": (-538, -319), "Smoke": (-15, 0), "Smoke2": (-15, 0)}

    def still(self, name):
        return self.fixed.get(name)

    def drawings(self, name):
        for n, entry in enumerate(super().drawings(name)):
            yield None if name == "Intro" and n < UNSEEN else entry


def by_colour(far, main, arm, pile, hands):
    """The scenery's three sheets. Together the two players asked for more than 256 colours and their suits went grey."""
    middle = max(p.dx + p.w for p in main) / 2
    left, right = ([p for p in main if (p.dx + p.w / 2 < middle) == first] for first in (True, False))
    return [sheet for part in ([far], [left, pile, hands], [right, arm]) for sheet in fits(part, 1)]


class Scenery(ChipsAtlas):
    half = "\n".join(SMOKE)

    def neutral(self, name):
        return 0 if name in SMOKE else None

    def seen(self, row, at, extra, whole, left, top):
        self.edge = FAR if at == self.fixed["Far"] else ChipsAtlas.edge
        out = super().seen(row, at, extra, whole, left, top)
        if row not in self.smoke:
            return out
        pixels = np.array(out)
        pixels[pixels[..., 3] < 255] = 0
        pixels[pixels[..., :3].max(-1) <= BLACK] = 0
        pixels[..., 3] = 255
        return Image.fromarray(pixels)

    @property
    def smoke(self):
        if not hasattr(self, "_smoke"):
            self._smoke = {row for name in SMOKE for row in self.rows(name)}
        return self._smoke


def tidy(out, name="dice_chips"):
    """The console looks at alpha to know what is empty; Screen does not. The colours go to the steps of the 5-6-5 screen's
    green: the grain of the smoke stops filling the memory card and nobody can tell."""
    text = (pack_palace.HERE / f"{name}_sheets.h").read_text(encoding="utf8").split(f"namespace {name}_bg")[1]
    first, pages = (int(re.search(rf"int {word} = (\d+);", text)[1]) for word in ("half_pages", "pages"))
    for number in range(first, pages):
        path = out / f"{name}_bg_atlas_{number}.gu"
        raw = np.frombuffer(path.read_bytes(), np.uint8)
        assert raw[:4].tobytes() == b"GU01"
        palette, texels = raw[16:1040].reshape(256, 4), raw[1040:]
        colours = np.minimum((palette[:, :3].astype(int) + STEP // 2) // STEP * STEP, 255)
        colours[palette[:, 3] == 0] = 0
        colours, index = np.unique(colours, axis=0, return_inverse=True)  # Black is the first.
        table = np.zeros((256, 4), np.uint8)
        table[:len(colours), :3], table[1:len(colours), 3] = colours, 255
        path.write_bytes(raw[:16].tobytes() + table.tobytes() + index.reshape(-1).astype(np.uint8)[texels].tobytes())


def build(out):
    if pack_palace.up_to_date("chips", out):
        return print("dice_chips: hojas al dia")
    pack_bee.fill = lambda steps, loose, ordered: by_colour(*steps) if len(steps) == 5 and not loose else fill(steps, loose, ordered)
    pack_palace.build("chips", out, lambda: ChipsAtlas("chips"), GROUPS, lambda: Scenery("chips", True), BG_GROUPS)
    pack_bee.fill = fill
    tidy(out)


if __name__ == "__main__":
    build(Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets")
