"""Build cover.bin: which parts of every sheet are empty or opaque.

    python platforms/psp/pack_cover.py [assets folder ...]
    python platforms/psp/pack_cover.py --revisar [assets folder ...]

occlusion.h uses it to skip pixels that cannot be seen. The textures are only
read. Every record carries a hash of its palette, so the console ignores it if
another version of that sheet is installed. Without cover.bin everything is
drawn as before.

File: "CVR1", 8 x (offset, count). Each level: count x (path hash, palette
hash) sorted by path, then count x 1024 bytes. A record holds, for each row of
8x8 texel cells, 64 bits "some texel shows" and later 64 bits "all opaque".
"""
from pathlib import Path
import struct
import sys
import lz4.block
import numpy as np
from pack_devil_dragon import replaced
from pack_bands import DETAIL as HD, LEVEL, STREAMED, fnv, read_bank, read_detail

SKIP = ("winscreen_", "ui_atlas", "ui_detail", "end_atlas", "rg_ui_", "hud_", "death_card")
# Detail sheets that are read straight from the card.
LOOSE = {"devil": ("devil_bghq_v1", "devil_far_v1", "devil_hd_v1", "dragon_v1", "trans_v1", "devil_props_v1", "scene_v1", "atk_v1", "head_v2", "cry_v1")}
DETAIL = {**HD}  # Forest y Tree ya son 3/8 puros en forest.lz4 / tree.lz4.
# The 96 KB that open_stage_bank leaves for this next to a streamed bank. One sheet more and nothing would be loaded.
MOST = 96 * 1024 // 1032
EMPTY, OPAQUE = 2, 252  # The packer stores opaque ink as 254 and clear paper as 0 to 2.


def linear(raw, width, height):
    """Undo the 16x8 swizzle."""
    blocks = np.frombuffer(raw, np.uint8).reshape(height // 8, width // 16, 8, 16)
    return blocks.transpose(0, 2, 1, 3).reshape(height, width)


def cover(palette, raw, width, height):
    alpha = np.frombuffer(palette, np.uint8)[3::4][linear(raw, width, height)]
    cells = alpha.reshape(height // 8, 8, width // 8, 8)
    out = []
    for grid in ((cells > EMPTY).any((1, 3)), (cells >= OPAQUE).all((1, 3))):
        bits = np.zeros((64, 64), np.uint8)
        bits[:height // 8, :width // 8] = grid
        out.append(np.packbits(bits, axis=1, bitorder="little").tobytes())
    return b"".join(out)


def worth(record):
    """Cells that this sheet saves: the empty ones and the ones that hide what is behind."""
    cells = np.unpackbits(np.frombuffer(record, np.uint8))
    return int((1 - cells[:4096].astype(int)).sum() + cells[4096:].sum())


def sheets(folder, name):
    bank = read_bank(folder / f"{name}.lz4")
    if bank:
        data, rows = bank
        for key, head, start, size in rows:
            path = key.rstrip(b"\0").decode()
            width, height = struct.unpack_from("<2H", head, 8)
            if path[len("assets/"):].startswith(SKIP) or width % 16 or height % 8:
                continue
            yield path, data[start:start+1024], lz4.block.decompress(
                data[start+1024:start+size], uncompressed_size=width * height), width, height
    source = folder / f"isle_detail_{DETAIL.get(name)}.bin"
    if source.is_file():
        data, level, _, table, sizes = read_detail(source)
        at = table + 4 * len(sizes)
        for i, size in enumerate(sizes):
            yield f"#isle{level}_{i}", data[at:at+1024], lz4.block.decompress(
                data[at+1024:at+size], uncompressed_size=512 * 512), 512, 512
            at += size
    skip = replaced() if (folder / "dragon_v1_0.gu").is_file() else ()
    for group in LOOSE.get(name, ()):
        for item in sorted(folder.glob(group + "_*.gu")):
            if item.name in skip:
                continue
            data = item.read_bytes()
            width, height = struct.unpack_from("<2H", data, 8)
            yield "assets/" + item.name, data[16:1040], data[1040:], width, height


def build(folder, group=0):
    """`group` 0: levels 0 to 7. 1 to 4: eight more levels each, in cover_isle2 to 5."""
    folder = Path(folder)
    index, body = [(0, 0)] * 8, b""
    for name, level in LEVEL.items():
        if level // 8 != group or not (folder / f"{name}.lz4").is_file():
            continue
        records = sorted((fnv(path.encode()), fnv(palette), cover(palette, raw, w, h))
                         for path, palette, raw, w, h in sheets(folder, name))
        if name in STREAMED and len(records) > MOST:
            print(name, "sobran", len(records) - MOST, "hojas: quedan fuera las que menos ahorran")
            records = sorted(sorted(records, key=lambda r: -worth(r[2]))[:MOST])
        index[level % 8] = 68 + len(body), len(records)
        body += b"".join(struct.pack("<II", a, b) for a, b, _ in records)
        body += b"".join(c for _, _, c in records)
        print(name, len(records), "hojas", flush=True)
    return b"CVR1" + b"".join(struct.pack("<II", *i) for i in index) + body


if __name__ == "__main__":
    builds = Path(__file__).resolve().parents[2] / "builds"
    review = "--revisar" in sys.argv
    for item in [a for a in sys.argv[1:] if a != "--revisar"] or [builds / "psp/assets"]:
        for group, name in enumerate(("cover.bin", "cover_isle2.bin", "cover_isle3.bin", "cover_isle4.bin", "cover_isle5.bin")):
            data, out = build(item, group), Path(item) / name
            if review:
                print(out, "igual" if out.is_file() and out.read_bytes() == data else "DISTINTO")
            else:
                out.write_bytes(data)
                print(out, len(data))
