"""What the levels of King Dice's palace share on their way to the PSP. Used by pack_dice_<name>.py.

Every level has one header with two sets, shared/dice_<name>_atlas.h: the actors (dice_<name>_art) and the scenery
(dice_<name>_bg). Their sheets are assets/dice_<name>_atlas_N.qoi and assets/dice_<name>_bg_atlas_N.qoi.

- What never moves loses what the edge of the screen always hides (`still`, `edge`).
- The grid of texels starts at the anchor of each drawing and not at its corner: with the anchor on a whole pixel of the
  screen (shared/still_grid.h puts it there), every texel is.
"""
from functools import lru_cache, partial
from pathlib import Path
import re
import numpy as np
from PIL import Image
import pack_baroness
from pack_bee import HALF, SPLIT, UNIT, BeeAtlas, pack
from pack_robot import erase
from pack_wally import Tables

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
SIDE, TOP = 640 + 24, 360 + 16  # From the centre to what the shakes of the camera can reach.


class PalaceAtlas(BeeAtlas):
    thin = frozenset()
    half = ""        # Clips that are stored at half size, one after another.
    edge = SIDE      # More if the camera follows the player.
    top = TOP        # More if it leans.
    whole = None     # Regex: they turn, a cut would show.

    def __init__(self, name, scenery=False):
        self.stem = f"dice_{name}_bg_atlas" if scenery else f"dice_{name}_atlas"
        self.space = f"dice_{name}_{'bg' if scenery else 'art'}"
        self.cache, self.rest = {}, ""
        text = (ROOT / f"shared/dice_{name}_atlas.h").read_text(encoding="utf8")
        text = re.split(rf"\bnamespace {self.space}\s", text)[1].split("\nnamespace ")[0]
        self.names = re.search(r"enum Clip \{([^}]+)\}", text)[1].replace(",", " ").split()
        clips, frames = (text.split(f" {table}[]")[1].split("};")[0] for table in ("clips", "frames"))
        self.clips = [(int(a), int(b), fps, loop) for a, b, fps, loop in
                      re.findall(r"\{(\d+), (\d+), ([\d.]+f), (\w+)\}", clips)]
        self.frames = [tuple(map(int, row)) for row in re.findall(r"\{" + r",".join([r"\s*(-?\d+)\s*"] * 7) + r"\}", frames)]
        self.scale = [1.0] * len(self.names)
        assert len(self.names) == len(self.clips) and sum(c[1] for c in self.clips) == len(self.frames), self.stem

    def neutral(self, name):
        return None

    def still(self, name):
        """Where the anchor of a clip always is, in the scene. None: it moves."""
        return None

    def extra(self, name, n):
        """Whatever else changes how this drawing is stored, for `hide`."""
        return None

    def hide(self, picture, row, extra):
        """Mask of what nobody sees, or None."""
        return None

    def rows(self, name):
        start, count = self.clips[self.names.index(name)][:2]
        return self.frames[start:start + count]

    def drawings(self, name):
        whole = bool(self.whole and re.match(self.whole, name))
        for n, row in enumerate(self.rows(name)):
            if row[3] <= 1:
                yield None
                continue
            at, extra = self.still(name), self.extra(name, n)
            step = HALF if name in self.half.split() else UNIT
            left, top = row[5] % step, row[6] % step
            yield ((*row, at, extra), partial(self.seen, row, at, extra, whole, left, top),
                   row[5] - left, row[6] - top, row[3] + left, row[4] + top)

    def seen(self, row, at, extra, whole, left, top):
        picture = self.image(row, 1)
        hidden = np.zeros((picture.height, picture.width), bool)
        if at:
            hidden[:, np.abs(np.arange(picture.width) + row[5] + at[0]) > self.edge] = True
            hidden[np.abs(np.arange(picture.height) + row[6] - at[1]) > self.top] = True  # It grows down.
        more = self.hide(picture, row, extra)
        if more is not None:
            hidden |= more
        out = Image.new("RGBA", (picture.width + left, picture.height + top))
        out.paste(erase(picture, hidden), (left, top))
        out.info["whole"] = whole
        return out


def up_to_date(name, out):
    header = HERE / f"dice_{name}_sheets.h"
    if not header.is_file():
        return False
    stems = f"dice_{name}_atlas", f"dice_{name}_bg_atlas"
    counts = re.findall(r"constexpr int pages = (\d+);", header.read_text(encoding="utf8"))
    sheets = [out / f"{stem}_{i}.gu" for stem, n in zip(stems, counts) for i in range(int(n))] + [out / f"dice_{name}.tab"]
    sources = [p for stem in stems for p in (ROOT / "assets").glob(f"{stem}_*.qoi")]
    sources += [ROOT / f"shared/dice_{name}_atlas.h"]
    sources += [HERE / f"pack_{n}.py" for n in (f"dice_{name}", "palace", "bee", "robot", "wally", "clown", "baroness", "grim")]
    return all(p.is_file() for p in sheets) and min(p.stat().st_mtime for p in sheets) > max(
        p.stat().st_mtime for p in sources)


def build(name, out, actors, groups, scenery, bg_groups, extra=""):
    """`actors` and `scenery`: functions that make each atlas. `extra`: more lines for the actors' namespace."""
    if up_to_date(name, out):
        return print(f"dice_{name}: hojas al dia")
    out.mkdir(parents=True, exist_ok=True)
    before = pack_baroness.UNIT, pack_baroness.SPLIT
    pack_baroness.SPLIT = SPLIT
    tab, text = Tables(f"dice_{name}"), f"#pragma once\n// platforms/psp/pack_dice_{name}.py. Include atlas_types.h first.\n"
    for atlas, lines in ((actors(), groups), (scenery(), bg_groups)):
        sets = [(lines, UNIT)] + ([(atlas.half, HALF)] if atlas.half else [])
        text += pack(atlas, sets, atlas.space, out, tab)
        text += (extra(atlas) if callable(extra) and not atlas.stem.endswith("_bg_atlas") else "")
        text += tab.declare(atlas.space) + "}\n"
    text += tab.text()
    (out / f"dice_{name}.tab").write_bytes(tab.data)
    print(f"dice_{name}.tab: {len(tab.data)} bytes", flush=True)
    pack_baroness.UNIT, pack_baroness.SPLIT = before
    target = HERE / f"dice_{name}_sheets.h"
    if not target.is_file() or target.read_text(encoding="utf8") != text:
        target.write_text(text, encoding="utf8", newline="\n")
    for sheet in out.glob(f"dice_{name}_*.gu"):  # encode() leaves the equal ones alone; they are fresh too
        sheet.touch()
