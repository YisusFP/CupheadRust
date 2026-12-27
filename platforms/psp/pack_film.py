"""Animaciones a pantalla completa como rollo continuo (film.h): el logo del arranque y el libro de partida nueva.

  python3 pack_film.py salida [carpeta Assets de Unity]

Cada cuadro va a 480x272, 256 colores y swizzle, con su paleta delante: 1024 + 480*272 bytes, que son
257 sectores justos. La PSP lee uno por uno del archivo ya abierto; no hay hojas que buscar ni descomprimir.
El libro sale del proyecto de Unity (clips anim_cutscene_intro_1..11). Sin esa carpeta solo se hace el logo.
"""
import re
import struct
import sys
from multiprocessing import Pool
from pathlib import Path

import imagequant
import numpy as np
from PIL import Image

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
W, H = 480, 272
HEAD = 512
FRAME = 1024 + W * H
PER_FILE = 180  # ~23.7 MB por archivo
Image.MAX_IMAGE_PIXELS = None


def encode(im):
    im = im.convert("RGB").convert("RGBA")
    ix, pal = imagequant.quantize_raw_rgba_bytes(im.tobytes(), W, H, 0.7, 256)
    pal = list(pal) + [0] * (1024 - len(pal))
    pal[3::4] = [255] * 256
    a = np.frombuffer(ix, np.uint8).reshape(H, W)
    a = a.reshape(H // 8, 8, W // 16, 16).swapaxes(1, 2)
    return bytes(pal) + a.tobytes()


def decode(data):
    pal = np.frombuffer(data[:1024], np.uint8).reshape(256, 4)
    a = np.frombuffer(data[1024:], np.uint8).reshape(H // 8, W // 16, 8, 16).swapaxes(1, 2).reshape(H, W)
    return Image.fromarray(pal[a][:, :, :3])


def write(out, name, images):
    with Pool() as pool:
        frames = pool.map(encode, images, chunksize=8)
    assert all(len(f) == FRAME for f in frames) and FRAME % 512 == 0
    out = Path(out)
    out.mkdir(parents=True, exist_ok=True)
    for part in range((len(frames) + PER_FILE - 1) // PER_FILE):
        chunk = frames[part * PER_FILE:(part + 1) * PER_FILE]
        path = out / f"film_{name}_{part}.bin"
        head = struct.pack("<4s3I", b"FLM1", len(frames), part * PER_FILE, len(chunk))
        path.write_bytes(head.ljust(HEAD, b"\0") + b"".join(chunk))
        print(path.name, len(chunk), "cuadros", path.stat().st_size)


def splash(assets):
    text = (ROOT / "shared/title_menu_atlas.h").read_text()
    table = lambda key: text.split(key + "[")[1].split("};")[0].split("{", 1)[1]
    rects = [list(map(int, m.groups())) for m in
             re.finditer(r"\{\s*(\d+),\s*(\d+),\s*(\d+),\s*(\d+),\s*(\d+),", table("MDHR_SPRITES"))]
    order = [int(n) for n in re.findall(r"\d+", re.sub(r"//.*", "", table("MDHR_LOGO_SEQ")))]
    pages = {}
    for k in order:
        page, x, y, w, h = rects[k]
        if page not in pages:
            pages[page] = Image.open(Path(assets) / f"title_menu/mdhr_splash_atlas_{page}.png").convert("RGBA")
        base = Image.new("RGBA", (w, h), (248, 212, 54, 255))
        base.alpha_composite(pages[page].crop((x, y, x + w, y + h)))
        yield base.convert("RGB").resize((W, H), Image.Resampling.LANCZOS)


def guid(path):
    return re.search(r"guid: (\w+)", path.read_text(errors="ignore"))[1]


def book(unity):
    """Los 341 cuadros en orden de aparicion: 102 de la apertura y diez cambios de pagina."""
    unity = Path(unity)
    tex = {guid(p): p.with_suffix("") for p in (unity / "Texture2D").glob("*Book*.png.meta") if "LOC" not in p.name}
    sprites = {guid(p): p.with_suffix("") for p in (unity / "Sprite").glob("book_*.asset.meta")
               if "_loc_" not in p.name.lower()}
    opened, cut = {}, {}
    for clip in range(1, 12):
        text = (unity / f"AnimationClip/anim_cutscene_intro_{clip}.anim").read_text()
        text = text[text.index("m_PPtrCurves"):text.index("m_SampleRate")]
        curve = next(c for c in re.split(r"\n  - curve:", text)[1:] if re.search(r"\n    path: Book\s*\n", c + "\n"))
        for key in re.findall(r"time: [\d.eE-]+\s+value: \{fileID: -?\d+, guid: (\w+)", curve):
            if key not in cut:
                body = sprites[key].read_text()
                x, y, w, h = [round(float(v)) for v in re.search(
                    r"textureRect:\s*serializedVersion: \d+\s*x: (\S+)\s*y: (\S+)\s*width: (\S+)\s*height: (\S+)",
                    body).groups()]
                sheet = tex[next(g for g in re.findall(r"texture: \{[^}]*guid: (\w+)", body) if g in tex)]
                if sheet not in opened:
                    opened.clear()  # 48 MB cada una
                    opened[sheet] = Image.open(sheet).convert("RGB")
                im = opened[sheet]
                # La camara ve 1280x720 del centro del sprite de 1360x800, a escala 1.
                x += (w - 1280) // 2
                y = im.height - y - h + (h - 720) // 2
                cut[key] = im.resize((W, H), Image.Resampling.LANCZOS, box=(x, y, x + 1280, y + 720))
            yield cut[key]


if __name__ == "__main__":
    out = sys.argv[1]
    if (ROOT / "assets/title_menu/mdhr_splash_atlas_0.png").exists():
        write(out, "splash", list(splash(ROOT / "assets")))
    if len(sys.argv) > 2:
        write(out, "book", list(book(sys.argv[2])))
