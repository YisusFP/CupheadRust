"""Escenas de la primera llegada a las islas 2 y 3 para PSP, desde lo que deja tools/pack_isle_cutscenes.py.

    python platforms/psp/pack_isle_cutscenes.py [carpeta builds/psp/assets]

Los recortes de esas hojas ya caen cada 8 unidades: reducidas a 3/8 exactos queda un texel por pixel. Cada plano lleva sus hojas,
asi que cada una tiene su paleta. La tabla .bin es la misma que en PC.
"""
from pathlib import Path
import shutil
import struct
import sys

import numpy as np
from PIL import Image

HERE = Path(__file__).resolve().parent
SOURCE = HERE.parents[1] / "assets"
PAGE, FULL, SIDE = 1365, 1368, 512  # 1368 unidades son 513 texeles justos; la ultima fila siempre va vacia


def build(out: Path) -> None:
    from pack import swizzle
    from pack_clown import palette_of
    out.mkdir(parents=True, exist_ok=True)
    tables = sorted(SOURCE.glob("isle_cut_w?.bin"))
    if not tables:
        print("Faltan assets/isle_cut_w*.bin (tools/pack_isle_cutscenes.py): se llega a las islas sin su escena")
    for table in tables:
        pages = struct.unpack_from("<H", table.read_bytes(), 4)[0]
        done = 0
        for i in range(pages):
            path = SOURCE / f"{table.stem}_atlas_{i}.png"
            target = out / f"{path.stem}.gu"
            if target.is_file() and target.stat().st_mtime > max(path.stat().st_mtime, Path(__file__).stat().st_mtime):
                continue
            sheet = Image.new("RGBA", (FULL, FULL))
            with Image.open(path) as source:
                assert source.size == (PAGE, PAGE), path
                sheet.paste(source.convert("RGBA"), (0, 0))
            small = np.array(sheet.resize((SIDE + 1, SIDE + 1), Image.Resampling.LANCZOS))[:SIDE, :SIDE]
            small[small[..., 3] < 3] = 0
            palette, indexed = palette_of(small.copy(order="C"))
            data = struct.pack("<4s4H4x", b"GU01", PAGE, PAGE, SIDE, SIDE) + np.uint8(palette).tobytes()
            tmp = target.with_suffix(".part")
            tmp.write_bytes(data + swizzle(Image.fromarray(np.uint8(indexed).reshape(SIDE, SIDE))))
            tmp.replace(target)
            done += 1
        shutil.copy2(table, out / table.name)
        print(f"{table.stem}: {pages} hojas ({done} nuevas)")


if __name__ == "__main__":
    build(Path(sys.argv[1]) if len(sys.argv) > 1 else HERE.parents[1] / "builds/psp/assets")
