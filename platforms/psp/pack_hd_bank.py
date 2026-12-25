"""Join the loose HD sheets of The Devil in one compressed file. Lossless.

    python platforms/psp/pack_hd_bank.py [assets folder ...]
    python platforms/psp/pack_hd_bank.py --revisar [assets folder ...]

Opening a file on the Memory Stick walks its folder, which took ~110 ms per
sheet, longer than some poses last: the boss was then drawn with the normal
sheet. devil_hd.bnd stays open during the fight. The .gu files are only read,
and without devil_hd.bnd the console uses them as before. Run it again if any
of those sheets changes.

File: "HDB1", count, count x (path hash, offset, size) sorted by hash, blobs in
the row band format of pack_bands.py.
"""
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path
import struct
import sys
import lz4.block
from pack_bands import encode, fnv, unpack
from pack_cover import LOOSE
from pack_devil_dragon import replaced

GROUPS = (*LOOSE["devil"], "actor_v1")
LIMIT = 131584  # Half of the read buffer in gu_assets.cpp.
PAGE = 512 * 512


def number(path):
    return int(path.stem.rsplit("_", 1)[1])


def sheets(folder):
    skip = replaced() if (folder / "dragon_v1_0.gu").is_file() else ()
    for group in GROUPS:
        yield from (p for p in sorted(folder.glob(group + "_*.gu"), key=number) if p.name not in skip)


def blob(path):
    data = path.read_bytes()
    if struct.unpack_from("<4s4H", data) != (b"GU01", 512, 512, 512, 512) or len(data) != 1040 + PAGE:
        raise ValueError(path)
    variants = encode((data[16:1040], lz4.block.compress(data[1040:], store_size=False), 512, 512))
    return variants[max(c for c in variants if c > 1 and len(variants[c]) <= LIMIT)]


def build(folder):
    folder = Path(folder)
    files = list(sheets(folder))
    if not files:
        return None
    with ProcessPoolExecutor() as pool:
        blobs = list(pool.map(blob, files, chunksize=4))
    at, rows = 8 + 12 * len(files), []
    for path, data in zip(files, blobs):
        rows.append((fnv(f"assets/{path.name}".encode()), at, len(data)))
        at += len(data)
    assert len({r[0] for r in rows}) == len(rows) <= 352
    print(f"devil_hd: {len(files)} hojas, {at} bytes, la mayor {max(map(len, blobs))}", flush=True)
    return struct.pack("<4sI", b"HDB1", len(rows)) + b"".join(struct.pack("<3I", *r) for r in sorted(rows)) + b"".join(blobs)


def check(folder):
    data = (Path(folder) / "devil_hd.bnd").read_bytes()
    count = struct.unpack_from("<I", data, 4)[0]
    table = {h: (at, size) for h, at, size in struct.iter_unpack("<3I", data[8:8 + 12 * count])}
    files = list(sheets(Path(folder)))
    assert len(files) == count
    for path in files:
        at, size = table[fnv(f"assets/{path.name}".encode())]
        assert b"".join(unpack(data[at:at+size], PAGE)) == path.read_bytes()[16:], path.name
    print(folder, count, "hojas iguales")


if __name__ == "__main__":
    for item in [a for a in sys.argv[1:] if a != "--revisar"] or [Path(__file__).resolve().parents[2] / "builds/psp/assets"]:
        if "--revisar" in sys.argv:
            check(item)
        elif (data := build(item)):
            (Path(item) / "devil_hd.bnd").write_bytes(data)
