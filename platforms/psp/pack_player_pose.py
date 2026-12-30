"""Las poses del jugador que cuphead_atlas no trae, en PSP: player_pose_ch.bin y player_pose_mm.bin.

    python platforms/psp/pack_player_pose.py [carpeta de assets de PSP]

Parte de las hojas de PC (tools/pack_player_pc.py) y de shared/player_clips.h. Lleva el dash, el golpe en el aire, apuntar
sin disparar, el parry completo y su version rosa, agacharse entero, los giros y el final de la entrada de Mugman, a 3/8
(un texel por pixel). Lo que ya trae cuphead_atlas, player_hold o player_scared_atlas no se repite. Lo lee pose_bank.h.

Archivo: "POS1", la firma de PLAYER_SEQ y cuantos dibujos, cuadros y hojas hay; un byte por dibujo de PLAYER_SEQ (0: no
esta aqui; si no, su cuadro mas uno); los SpriteFrame; de cada hoja, principio, tamano y alto; y las hojas, en franjas
como las de pack_bands.py.
"""
from pathlib import Path
import re
import struct
import sys

import lz4.block
import numpy as np
from PIL import Image

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
if sys.path[0] != str(HERE):
    sys.path.insert(0, str(HERE))
import pack_bands
from pack_clown import palette_of
from pack_supers import Shelf, calm, shrink

SIDE, GRID, UNIT = 512, 3, 8  # 3 texeles son 8 unidades: con esquinas en esa rejilla, el SpriteFrame sale en enteros.
FAINT = 6
HAVE = ("_boil_", "_scared_")  # player_hold y player_scared_atlas
# De arriba abajo en la hoja: lo que sale seguido, junto, para tocar pocas franjas.
ORDER = ("aim_straight", "aim_diagonal_up", "aim_up", "aim_diagonal_down", "aim_down", "duck", "parry_0", "parry_pink",
         "run_shoot", "dash", "hit", "intro")


def clips():
    """(PLAYER_SEQ, [cuadro de cuphead_atlas mas parecido], [(rectangulo en player_body, nombre)]); las dos ultimas, por heroe."""
    text = (ROOT / "shared/player_clips.h").read_text(encoding="utf-8")

    def numbers(name):
        part = text[re.search(name + r"(\[\d+\])+ = \{", text).end():]
        return [int(v) for v in re.findall(r"-?\d+", part[:part.index("\n};")])]

    near = numbers("PLAYER_NEAR")
    part = text[text.index("PLAYER_BODY[2]"):]
    body = [([int(v) for v in a.split(",")], n) for a, n in re.findall(r"^\s+\{ ([^}]*) \}, // (\S+)\s*$", part, re.M)]
    n = len(body) // 2
    assert len(near) == len(body) == 2 * n
    return numbers("PLAYER_SEQ"), (near[:n], near[n:]), (body[:n], body[n:])


def signature(seq):
    """player_clips_id() de render_player_body.cpp: el archivo solo vale para la tabla con que se hizo."""
    return pack_bands.fnv(struct.pack(f"<{len(seq)}H", *seq))


def missing(near, body):
    """Los dibujos que faltan en PSP, por orden de hoja: {nombre: rectangulo}."""
    text = (ROOT / "shared/cuphead_atlas.h").read_text(encoding="utf-8")
    old = [n for a, n in re.findall(r"^\s+\{([^}]*)\}, // (\S+)\s*$", text, re.M) if a.count(",") >= 6]

    def key(name):  # Mugman numera algunos con otro ancho y cambia dos nombres.
        name = re.sub("mugman_+", "cuphead_", name).replace("duckshoot", "duck_shoot")
        stem, n = re.match(r"(.+?_)(\d+(?:_mirrored)?)$", name).groups()
        return stem, n.lstrip("0")

    out = {n: r for at, (r, n) in zip(near, body) if not any(k in n for k in HAVE) and (at < 0 or key(old[at]) != key(n))}
    rank = lambda n: next(i for i, k in enumerate(ORDER) if n.split("_", 1)[1].startswith(k))  # noqa: E731
    return dict(sorted(out.items(), key=lambda kv: rank(kv[0])))


def tile(pages, rect):
    """(texeles a 3/8 en la rejilla, SpriteFrame sin su sitio). El borde se recorta y vuelve a crecer a la rejilla."""
    page, x, y, w, h, ox, oy = rect
    img = pages[page][y:y + h, x:x + w]
    solid = img[..., 3] >= FAINT
    rows, cols = np.flatnonzero(solid.any(1)), np.flatnonzero(solid.any(0))
    x0, y0 = cols[0], rows[0]
    img = img[y0:rows[-1] + 1, x0:cols[-1] + 1]
    h, w = (-(-v // UNIT) * UNIT for v in img.shape[:2])
    full = np.zeros((h, w, 4), np.uint8)
    full[:img.shape[0], :img.shape[1]] = img
    small = shrink(full, 1)
    assert small.shape[:2] == (h * 3 // 8, w * 3 // 8)
    return small, (w, h, ox + int(x0), oy + int(y0))


def lay(tiles, frames, out):
    """Una hoja mas en `out`: los dibujos en la rejilla, con un texel de papel al menos por medio."""
    shelf, cells = Shelf(True, SIDE // GRID), lambda v: -(-(v + 1) // GRID)
    sheet, end = np.zeros((SIDE, SIDE, 4), np.uint8), 0
    for name, (img, (w, h, ox, oy)) in tiles.items():
        th, tw = img.shape[:2]
        page, x, y = shelf.put(np.zeros((cells(th), cells(tw), 4), np.uint8), (0, 0))
        assert page == 0, "no cabe en una hoja: " + name
        sheet[y * GRID:y * GRID + th, x * GRID:x * GRID + tw] = img
        frames[name] = (len(out), x * UNIT, y * UNIT, w, h, ox, oy)
        end = max(end, y * GRID + th)
    out.append((sheet, next(n for n in (64, 128, 256, 512) if n >= end)))


def squeeze(sheet, h):
    """Paleta y franjas, como las de los bancos (page_lz.h)."""
    palette, indexed = palette_of(sheet)
    blocks = indexed[:h].reshape(h // 8, 8, SIDE // 16, 16).transpose(0, 2, 1, 3).reshape(-1)
    return pack_bands.encode((palette.tobytes(), lz4.block.compress(calm(palette, blocks).tobytes(), store_size=False), SIDE, h))[min(8, h // 64)]


def write(path, seq, body, frames, pages):
    names = list(frames)
    assert len(names) < 256
    blobs = [squeeze(*p) for p in pages]
    head = struct.pack("<4s4I", b"POS1", signature(seq), len(body), len(names), len(blobs))
    table = bytes(names.index(n) + 1 if n in frames else 0 for _, n in body)
    table += b"\0" * (-len(table) % 4) + b"".join(struct.pack("<Bx6h", *frames[n]) for n in names)
    table += b"\0" * (-len(table) % 4)
    at, index = len(head) + len(table) + 12 * len(blobs), b""
    for (_, rows), blob in zip(pages, blobs):
        index += struct.pack("<3I", at, len(blob), rows)
        at += len(blob)
    pack_bands.save(path, head + table + index + b"".join(blobs))
    return at


def build(out):
    seq, near, body = clips()
    for hero, tag in enumerate(("ch", "mm")):
        files = sorted((ROOT / "assets").glob(f"player_body_{tag}_*.png"))
        if not files:
            print(f"Sin player_body_{tag}: sus poses nuevas se quedan con el dibujo parecido")
            continue
        source = [np.array(Image.open(p).convert("RGBA")) for p in files]
        tiles = {n: tile(source, r) for n, r in missing(near[hero], body[hero]).items()}
        frames, pages = {}, []
        for intro in (False, True):  # La entrada va aparte: no estorba en la pelea.
            some = {n: t for n, t in tiles.items() if ("_intro_" in n) == intro}
            if some:
                lay(some, frames, pages)
        size = write(out / f"player_pose_{tag}.bin", seq, body[hero], frames, pages)
        print(f"player_pose_{tag}: {len(frames)} dibujos, hojas de {[h for _, h in pages]} filas, {size // 1024} KB", flush=True)


if __name__ == "__main__":
    build(Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets")
