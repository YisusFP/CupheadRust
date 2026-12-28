"""Revisa menu_tiles.h, iris_tiles.h y menu_ui.bnd (pack_menu_native.py).

    python platforms/psp/check_menu_detail.py [carpeta builds/psp/assets]
"""
from pathlib import Path
import collections, re, struct, sys
import lz4.block
from pack_bands import fnv, unpack

here = Path(__file__).resolve().parent
out = Path(sys.argv[1]) if len(sys.argv) > 1 else here / "../../builds/psp/assets"
header = (here / "menu_tiles.h").read_text()
number = lambda name: int(re.search(name + r"=(\d+)", header)[1])
native, total, old = number("menu_native"), number("menu_pages"), number("menu_old")
prefix, before = re.search(r'menu_prefix\[\]="([^"]+)",menu_old_prefix\[\]="([^"]+)"', header).groups()
rows = [tuple(map(int, line.strip("{},").split(","))) for line in header.splitlines() if re.match(r"\{\d", line)]
assert rows == sorted(rows) and len({t[:5] for t in rows}) == len(rows)
pages = collections.defaultdict(list)
for path, x, y, w, h, l, t, r, b, page, u, v, a, c in rows:
    assert l < r and t < b and (page < native or 0 <= l < r <= w and 0 <= t < b <= h)
    assert min(a, c) > 0 and min(u, v) >= 2 and max(u + a, v + c) <= 510
    for i, j, k, m in pages[page]:
        assert u + a <= i or v + c <= j or u >= k or v >= m
    pages[page].append((u, v, u + a, v + c))
assert sorted(pages) == list(range(total))
name = lambda k: f"ui_detail/{prefix}{k}.gu" if k < native else f"ui_detail/{before}{k - native + old}.gu"
bank = (out / "menu_ui.bnd").read_bytes()
count = struct.unpack_from("<I", bank, 4)[0]
table = {h: (at, size) for h, at, size in struct.iter_unpack("<3I", bank[8:8 + 12 * count])}
packed = [name(k) for k in range(native)] + ["ui_detail/iris_nat.gu", "fonts/full_vogue_extrabold.gu", "fonts/full_vogue_bold.gu"]
for file in {name(k) for k in range(total)} | set(packed):
    data = (out / file).read_bytes()
    assert len(data) == 263184 and struct.unpack_from("<4s4H", data) == (b"GU01", 512, 512, 512, 512), file
    if file in packed:
        at, size = table[fnv(f"assets/{file}".encode())]
        assert size <= 131584 and b"".join(unpack(bank[at:at + size], 512 * 512)) == data[16:], file
assert bank[:4] == b"HDB1" and count == len(packed) <= 32 - 4
runs = [tuple(map(int, m)) for m in re.findall(r"\{(\d+),(\d+),(\d+),(-?\d+)\}", (here / "iris_tiles.h").read_text())]
assert all(0 <= r < 17 and c + n <= 30 and (t < 0 or t % 32 + n <= 32 and t < 1024) for r, c, n, t in runs)
print(f"{len(rows)} recortes, {total} hojas ({native} nativas), menu_ui.bnd {count} hojas iguales, circulo {len(runs)} tiras")
