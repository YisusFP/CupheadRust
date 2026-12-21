"""Reorder an existing DLZ1 without recompression. Output to a fresh directory."""
import struct
import sys
from pathlib import Path

ENTRY = struct.Struct("<64s16sII")
LIMIT = 4 * 1024**2


def parse(data):
    magic, count = struct.unpack_from("<4sI", data)
    if magic != b"DLZ1" or not 0 < count <= 136:
        raise ValueError("Invalid directory")
    base = 8 + count * ENTRY.size
    rows = list(ENTRY.iter_unpack(data[8:base]))
    pos = base
    for name, header, offset, size in sorted(rows, key=lambda row: row[2]):
        if offset != pos or header[:4] != b"GU01" or not 1024 < size <= 144*1024:
            raise ValueError(name)
        pos += size
    names = [row[0] for row in rows]
    if pos != len(data) or names != sorted(set(names)) or len(rows) != count:
        raise ValueError("Invalid payload")
    return base, rows


def reorder(data):
    base, rows = parse(data)
    # Take 730B555C. Keep shared phase 3 sheets and leave 11/13/18
    # outside this budget (warm_attacks has a separate allocation).
    drop = {"ui": [1], "devil_p1": [19, 20]}
    cold = {f"assets/{group}_atlas_{n}.gu" for group in drop for n in drop[group]}
    names = [r[0].rstrip(b"\0").decode() for r in rows]
    hot = {i for i, (_, _, off, size) in enumerate(rows)
           if off + size <= LIMIT and names[i] not in cold}
    used = base + sum(rows[i][3] for i in hot)
    for phase, n in [(3,24),(3,20),(1,29),(1,25),(1,24),(1,28),(3,12),(3,25),(3,7),(1,21)]:
        i = names.index(f"assets/devil_p{phase}_atlas_{n}.gu")
        if i not in hot and used + rows[i][3] <= LIMIT:
            hot.add(i)
            used += rows[i][3]
    order = sorted(range(len(rows)), key=lambda i: (i not in hot, rows[i][2]))
    out = bytearray(data[:base])
    for i in order:
        name, header, off, size = rows[i]
        ENTRY.pack_into(out, 8+i*ENTRY.size, name, header, len(out), size)
        out.extend(data[off:off+size])
    for old, new in zip(rows, parse(out)[1]):
        a, b, size = old[2], new[2], old[3]
        if old[:2] != new[:2] or size != new[3] or data[a:a+size] != out[b:b+size]:
            raise ValueError(old[0])
    print(len(rows), len(hot), used, LIMIT-used)
    return out, data[:base] + bytes(order)


if __name__ == "__main__":
    bank, layout = reorder(Path(sys.argv[1]).read_bytes())
    folder = Path(sys.argv[2])
    folder.mkdir()
    (folder / "devil.lz4").write_bytes(bank)
    (folder / "devil_order.bin").write_bytes(layout)
