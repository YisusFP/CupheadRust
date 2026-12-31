"""Mr. Chimes' sheets for the PSP: assets/dice_memory_*.qoi at the size of the console's screen, with the plane.

    python platforms/psp/pack_dice_memory.py [assets folder of the console]

As in pack_palace.py, with the plane as in pack_dice_horse.py. What this one adds:

- The layers of the cabinet follow the camera, each one its part (`LAYERS`, from shared/render_dice_memory.cpp): each
  loses what is always past the edge of the screen, and what the ones in front always hide, wherever the camera is.
- The bars are drawn upside down in the scene: here they are stored like that.
- Each layer has its own colours, so it starts its own sheet (`apart`), and the almost solid goes back to solid (`firm`).
"""
from functools import lru_cache
from pathlib import Path
import re
import sys
import numpy as np
from PIL import Image, ImageFilter, ImageOps
import pack_baroness
import pack_bee
import pack_mermaid
from pack_bee import SPLIT, UNIT
from pack_dice_horse import plane_text
from pack_grim import fill
from pack_palace import HERE, ROOT, PalaceAtlas
import pack_palace
from pack_robot import MARGIN, SOLID
from pack_wally import Tables

GROUPS = """
CardBack CardFace PinkDot NoteLoop NoteDeath NoteBurst PuffA PuffB PuffC ShrinkFx GrowFx HitDust HitSpark ExSpark SmallDeathA SmallDeathB Portrait
Magnet MagnetZap MagnetPop MagnetTrailA MagnetTrailB MagnetTrailC MagnetTrailD MagnetTrailE MagnetTrailF Bomb BombBlast BombDust
IntroLoop+ClawIntroLoop Intro+ClawIntro
Closed+ClawClosed
Shake+ClawShake
AttackA+ClawAttackA BraceA+ClawBraceA BraceB+ClawBraceB AttackB+ClawAttackB Release+ClawRelease Opening+ClawOpening
Open+ClawOpen
Closing+ClawClosing
Death+ClawDeath
"""
BG_GROUPS = """
Far Glass
Box Bars
CardFrame
BackPlush MidPlush FrontPlush
"""
# (x, y, part of the camera's way), as in shared/render_dice_memory.cpp. `Bars` go up and down with the cards.
LAYERS = {"Far": (-5, 85.037, .1), "Glass": (-5, 57.3, 0), "Box": (-5, 43.797, 0), "CardFrame": (-5, -5.79, 0),
          "BackPlush": (-5, -253, -.4), "MidPlush": (-5, -222.82, -.5), "FrontPlush": (-5, -259.39, -.6)}
FRONTS = {"Far": ("Box", "CardFrame", "BackPlush", "MidPlush"), "Glass": ("Box", "CardFrame", "BackPlush", "MidPlush"),
          "Box": ("CardFrame", "BackPlush", "MidPlush"), "CardFrame": ("MidPlush",), "BackPlush": ("MidPlush",)}
CAMERA = 35 + 24, 16  # How far it goes from the centre (memory/plane.rs, CAM_REACH), shaking.


class MemoryAtlas(PalaceAtlas):
    whole = r"Magnet|Hit|ExSpark|Portrait|PinkDot"

    def image(self, row, scale):
        picture = super().image(row, scale)
        return ImageOps.flip(picture) if self.space.endswith("_bg") and row in self.rows("Bars") else picture

    def extra(self, name, n):
        return name if self.space.endswith("_bg") and name in LAYERS else None

    def hide(self, picture, row, extra):
        if not extra:
            return None
        x, y, follow = LAYERS[extra]
        across = x + row[5] + np.arange(row[3])
        down = y - row[6] - np.arange(row[4])
        out = np.zeros((row[4], row[3]), bool)
        out[:, np.abs(across) > 640 + (1 - follow) * CAMERA[0]] = True
        out[np.abs(down) > 360 + (1 - follow) * CAMERA[1]] = True
        for front in FRONTS.get(extra, ()):
            there = self.rows(front)[0]
            fx, fy, other = LAYERS[front]
            drift = tuple(int(np.ceil(abs(follow - other) * way)) + MARGIN for way in CAMERA)
            solid = self.solid(there, drift)
            dx, dy = round(row[5] + x - there[5] - fx), round(row[6] - y - there[6] + fy)
            x0, y0 = max(0, -dx), max(0, -dy)
            x1, y1 = min(row[3], there[3] - dx), min(row[4], there[4] - dy)
            if x1 > x0 and y1 > y0:
                out[y0:y1, x0:x1] |= solid[y0 + dy:y1 + dy, x0 + dx:x1 + dx]
        return out

    @lru_cache(None)
    def solid(self, row, drift):
        """Where a drawing lets nobody see behind even if it moves `drift` pixels to any side."""
        solid = np.asarray(self.image(row, 1))[..., 3] >= SOLID
        for axis, way in ((1, drift[0]), (0, drift[1])):
            wide = np.pad(solid.astype(np.int32), [(way, way) if a == axis else (0, 0) for a in (0, 1)])
            total = np.concatenate([np.zeros_like(np.take(wide, [0], axis)), wide.cumsum(axis)], axis)
            size, span = solid.shape[axis], 2 * way + 1
            solid = np.take(total, np.arange(span, span + size), axis) - np.take(total, np.arange(size), axis) == span
        return solid


def apart(steps, loose, ordered):
    return loose + fill(steps, [], ordered)


def firm(out, stem, pages):
    """As in pack_dice_horse.py: the almost solid goes back to solid, or occlusion.h does not count on it."""
    for number in range(pages):
        path = out / f"{stem}_{number}.gu"
        raw = bytearray(path.read_bytes())
        palette = np.frombuffer(raw, np.uint8, 1024, 16).reshape(256, 4)
        palette[palette[:, 3] >= SOLID, 3] = 255
        path.write_bytes(raw)


def up_to_date(out):
    header = HERE / "dice_memory_sheets.h"
    if not pack_palace.up_to_date("memory", out) or not header.is_file():
        return False
    sources = [ROOT / "shared" / f"{stem}.h" for stem in ("blimp_atlas", "blimp_extra_atlas", "cuphead_atlas")]
    sources += [HERE / f"pack_{n}.py" for n in ("mermaid", "djimmi", "dice_horse")]
    sources += [HERE / "mug_tiles.inc", HERE / "mermaid_sheets.h"]
    return (out / "dice_memory.tab").stat().st_mtime > max(p.stat().st_mtime for p in sources)


def build(out):
    if up_to_date(out):
        return print("dice_memory: hojas al dia")
    out.mkdir(parents=True, exist_ok=True)
    before = pack_baroness.UNIT, pack_baroness.SPLIT
    pack_baroness.SPLIT = SPLIT
    tab = Tables("dice_memory")
    text = pack_bee.pack(MemoryAtlas("memory"), [(GROUPS, UNIT)], "dice_memory_art", out, tab)
    own = int(re.search(r"pages = (\d+)", text)[1])
    firm(out, "dice_memory_atlas", own)
    pack_baroness.UNIT, pack_baroness.SPLIT = UNIT, before[1]
    segments, total, clips = pack_mermaid.plane(out, own, tab, "dice_memory")
    pack_baroness.SPLIT = SPLIT
    text = text.replace(f"pages = {own};", f"pages = {total};\nconstexpr int boss_pages = {own};", 1)
    text = ("#pragma once\n// platforms/psp/pack_dice_memory.py. Include atlas_types.h first.\n#include \"mermaid_sheets.h\"\n"
            + text + tab.declare("dice_memory_art") + "}\n")
    pack_bee.fill = apart
    scenery = pack_bee.pack(MemoryAtlas("memory", True), [(BG_GROUPS, UNIT)], "dice_memory_bg", out, tab)
    pack_bee.fill = fill
    firm(out, "dice_memory_bg_atlas", int(re.search(r"pages = (\d+)", scenery)[1]))
    text += scenery + tab.declare("dice_memory_bg") + "}\n"
    text += plane_text(segments, clips).replace("dice_horse_plane", "dice_memory_plane")
    text += tab.declare("dice_memory_plane") + "}\n" + tab.text()
    pack_baroness.UNIT, pack_baroness.SPLIT = before
    (out / "dice_memory.tab").write_bytes(tab.data)
    print(f"dice_memory.tab: {len(tab.data)} bytes", flush=True)
    target = HERE / "dice_memory_sheets.h"
    if not target.is_file() or target.read_text(encoding="utf8") != text:
        target.write_text(text, encoding="utf8", newline="\n")
    for sheet in out.glob("dice_memory_*.gu"):  # encode() leaves the equal ones alone; they are fresh too
        sheet.touch()


if __name__ == "__main__":
    build(Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets")
