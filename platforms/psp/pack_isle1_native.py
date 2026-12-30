"""Empaquetador nativo 3/8 (1 texel = 1 pixel en PSP 480x272) para niveles de Isla 1.

    python platforms/psp/pack_isle1_native.py [slime] [carpeta builds/psp/assets]

Toma los atlas originales de PC (2048x2048) y reempaqueta cada cuadro unico a escala
nativa de pantalla PSP (3/8 = 0.375x) en hojas 512x512 GU01 con 2 px de relleno de borde
(edge bleed) y coordenadas alineadas a multiplos de 3 texeles (exactas en coordenadas
logicas 8*k sin deriva sub-texel).

Escribe:
  - <out>/<name>_nat_atlas_N.gu
  - <out>/<name>_nat.tab          (tabla SpriteFrame[count], 14 bytes por cuadro)
  - platforms/psp/<name>_native_sheets.h
"""
from __future__ import annotations

from pathlib import Path
import re
import struct
import sys
import numpy as np
from PIL import Image
import pack_slime_fx
from pack_clown import palette_of

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
SOURCE = ROOT / "assets"

SCALE_NUM = 3
SCALE_DEN = 8
SCALE = SCALE_NUM / SCALE_DEN  # 0.375 exacta
LOGICAL_SHEET = 1365           # round(512 / 0.375)
PAD = 2                        # 2 px de edge bleed por lado
PAGE_SIZE = 512
FRAME_STRUCT = struct.Struct("<Bx6h")  # SpriteFrame: uint8 page + pad + 6x int16 = 14 B


def align3(v: int) -> int:
    return ((v + 2) // 3) * 3


def swizzle(indexed: np.ndarray) -> bytes:
    h, w = indexed.shape
    return np.asarray(indexed).reshape(h // 8, 8, w // 16, 16).transpose(0, 2, 1, 3).tobytes()


BANDING = 4.0  # Error de color (de 255) que ya se ve como un escalon


def actor_palette(pixels: np.ndarray):
    """El octree de Pillow, y k-means (pack_clown.py) solo si aplana algun degradado.

    k-means ocupa un 20 % mas comprimido y en los dibujos de color plano no se nota: con todas las hojas asi, las de
    Hilda, Ranas y Verduras dejaban de caber en la RAM. Se mira el color medio de cada bloque de 8x8, que es lo que ve el ojo."""
    image = Image.fromarray(pixels).quantize(256, method=Image.Quantize.FASTOCTREE)
    palette = np.frombuffer(bytes(image.getpalette("RGBA")).ljust(1024, b"\0"), np.uint8).reshape(256, 4)
    indexed = np.asarray(image)
    h, w = indexed.shape

    def ink(c):
        return c[..., :3].astype(np.float32) * c[..., 3:] / 255

    blocks = (h // 8, 8, w // 8, 8)
    error = np.abs((ink(palette[indexed]) - ink(pixels)).reshape(*blocks, 3).mean((1, 3))).max(2)
    solid = (pixels[..., 3] > 200).reshape(blocks).mean((1, 3)) > 0.9
    if solid.any() and np.percentile(error[solid], 95) > BANDING:
        return palette_of(pixels)
    return palette, indexed


def encode_gu(rgba: Image.Image, target: Path, logical: int) -> None:
    palette, indexed = actor_palette(np.asarray(rgba).copy())
    raw = struct.pack("<4s4H4x", b"GU01", logical, logical, PAGE_SIZE, PAGE_SIZE) + palette.tobytes() + swizzle(indexed)
    if target.is_file() and target.read_bytes() == raw:
        target.touch()
        return
    tmp = target.with_suffix(".part")
    tmp.write_bytes(raw)
    tmp.replace(target)


def parse_atlas(name: str) -> tuple[list[tuple[int, int, int, int, int, int, int]], list[tuple[int, int]], list[int]]:
    text = (ROOT / "shared" / f"{name}_atlas.h").read_text(encoding="utf-8")
    m_frames = re.search(r"_FRAMES\[[^\]]*\]\s*=\s*\{(.*?)\};", text, re.S)
    assert m_frames, f"No _FRAMES in shared/{name}_atlas.h"
    frames = [
        tuple(int(x) for x in r)
        for r in re.findall(r"\{\s*(\d+),\s*(-?\d+),\s*(-?\d+),\s*(-?\d+),\s*(-?\d+),\s*(-?\d+),\s*(-?\d+)\s*\}", m_frames.group(1))
    ]
    m_anims = re.search(r"_ANIMS\[[^\]]*\]\s*=\s*\{(.*?)\};", text, re.S)
    anims: list[tuple[int, int]] = []
    if m_anims:
        anims = [(int(a), int(b)) for a, b in re.findall(r"\{\s*(\d+),\s*(\d+),", m_anims.group(1))]
    m_grp = re.search(r"_ANIM_GROUP\[[^\]]*\]\s*=\s*\{(.*?)\};", text, re.S)
    anim_groups = [int(x) for x in re.findall(r"\d+", m_grp.group(1))] if m_grp else []
    return frames, anims, anim_groups


def custom_anim_groups(name: str, anim_count: int, anim_groups: list[int]) -> list[int]:
    """Asigna cada animacion a un grupo de fase para aislar hojas entre fases (modelo C / SheetStore)."""
    if len(anim_groups) == anim_count and anim_count > 0:
        return anim_groups
    if name == "frogs":
        # 0: intro/idle/death, 1: fase 1 (rage/fireballs/spit/fireflies), 2: fase 2 (clap/roll/fan/wind/morph)
        g = [0] * anim_count
        for a in list(range(6, 11)) + list(range(21, 30)) + list(range(39, 46)) + list(range(50, 54)):
            if a < anim_count:
                g[a] = 1
        for a in list(range(11, 20)) + list(range(30, 33)) + list(range(36, 39)) + list(range(46, 49)) + list(range(54, 57)):
            if a < anim_count:
                g[a] = 2
        return g
    if name == "frogs_morph":
        # 0: slot body/coins/death, 1: bison, 2: tiger, 3: snake
        g = [0] * anim_count
        for a in (14, 15, 16, 17, 23):
            if a < anim_count:
                g[a] = 1
        for a in (18, 20, 21, 22):
            if a < anim_count:
                g[a] = 2
        if 19 < anim_count:
            g[19] = 3
        return g
    if name == "blimp_extra":
        # 0: plane/ex/super/enemies/mug, 1: gemtop (20..47), 2: sagarrow/sagtop (48..77), 3: moon bottom (78..88), 4: rest
        g = [0] * anim_count
        for a in range(20, min(48, anim_count)):
            g[a] = 1
        for a in range(48, min(78, anim_count)):
            g[a] = 2
        for a in range(78, min(89, anim_count)):
            g[a] = 3
        return g
    return [0] * anim_count


def up_to_date(name: str, out: Path) -> bool:
    hdr = HERE / f"{name}_native_sheets.h"
    tab = out / f"{name}_nat.tab"
    if not hdr.is_file() or not tab.is_file():
        return False
    m = re.search(r"PAGES\s*=\s*(\d+)", hdr.read_text(encoding="utf-8"))
    if not m:
        return False
    pages = int(m.group(1))
    outputs = [out / f"{name}_nat_atlas_{i}.gu" for i in range(pages)] + [tab]
    if name == "blimp":
        outputs.append(out / "blimp_mug_nat.tab")
    if not all(p.is_file() for p in outputs):
        return False
    sources = list(SOURCE.glob(f"{name}_atlas_*.png")) + list(SOURCE.glob(f"{name}_atlas_*.qoi"))
    sources += [ROOT / "shared" / f"{name}_atlas.h", Path(__file__)]
    if name == "slime":
        sources.append(HERE / "pack_slime_fx.py")
    if name == "blimp":
        sources.append(HERE / "mug_tiles.inc")
    return min(p.stat().st_mtime for p in outputs) > max(p.stat().st_mtime for p in sources)


SKIP_RANGES: dict[str, tuple[int, int]] = {
    "flower": (1516, 1525),  # FL_BG_0..8 van en flower_bg_nat (partidos a 3/8 puro)
    "blimp": (1962, 2046),   # BBG_* van en blimp_bg_nat (partidos a 3/8 puro)
}


def build_group(name: str, out: Path) -> int:
    if up_to_date(name, out):
        print(f"{name}_nat: hojas al dia")
        return 0
    out.mkdir(parents=True, exist_ok=True)
    frames, anims, raw_groups = parse_atlas(name)
    skip_lo, skip_hi = SKIP_RANGES.get(name, (-1, -1))
    text = (ROOT / "shared" / f"{name}_atlas.h").read_text(encoding="utf-8")
    fx = pack_slime_fx.span(text) if name == "slime" else range(0)  # Esas filas son de pack_slime_fx.py
    anim_groups = custom_anim_groups(name, len(anims), raw_groups)
    multi_group = len(set(anim_groups)) > 1

    # Ordena claves unicas agrupadas por fase (grupo) y animacion para aislar fases en SheetStore.
    grouped_keys: dict[int, list[tuple[int, int, int, int, int]]] = {}
    seen: set[tuple[int, int, int, int, int]] = set()
    def visit(idx: int, grp: int) -> None:
        if skip_lo <= idx < skip_hi or idx in fx:
            return
        p, x, y, w, h, _, _ = frames[idx]
        if w <= 0 or h <= 0:
            return
        k = (p, x, y, w, h)
        if k not in seen:
            seen.add(k)
            grouped_keys.setdefault(grp, []).append(k)

    # Recorre en orden de grupo (0=comun primero para que sprites compartidos caigan en el grupo comun).
    for grp in sorted(set(anim_groups) | {0}):
        for ai, (start, count) in enumerate(anims):
            if anim_groups[ai] != grp:
                continue
            for i in range(start, min(start + count, len(frames))):
                visit(i, grp)
    for i in range(len(frames)):
        visit(i, 0)

    def split_scale(keys: list[tuple[int, int, int, int, int]]):
        i38, i14 = [], []
        for k in keys:
            _, _, _, w, h = k
            W38 = max(1, round(w * SCALE))
            H38 = max(1, round(h * SCALE))
            if W38 <= PAGE_SIZE - 6 and H38 <= PAGE_SIZE - 6:
                i38.append((k, W38, H38))
            else:
                W14 = min(PAGE_SIZE, max(1, round(w * 0.25)))
                H14 = min(PAGE_SIZE, max(1, round(h * 0.25)))
                i14.append((k, W14, H14))
        return i38, i14

    def pack_bucket(items: list[tuple[tuple[int, int, int, int, int], int, int]], align: int, base_page: int, scale_num: int):
        b_pages: list[Image.Image] = []
        # Cada hoja guarda estantes: [v, row_h, next_u]
        b_shelves: list[list[list[int]]] = []
        b_placed: dict[tuple[int, int, int, int, int], tuple[int, int, int, int, int, int]] = {}
        al = align3 if align == 3 else (lambda x: x)

        CHUNK = 48
        for base_i in range(0, len(items), CHUNK):
            chunk = sorted(items[base_i:base_i + CHUNK], key=lambda e: (-e[2], -e[1]))
            for k, W, H in chunk:
                px = PAD if W + 2 * PAD + align <= PAGE_SIZE else (1 if W + 2 <= PAGE_SIZE else 0)
                py = PAD if H + 2 * PAD + align <= PAGE_SIZE else (1 if H + 2 <= PAGE_SIZE else 0)
                need_h = H + 2 * py
                chosen = None
                # Busca primero en las ultimas 6 hojas (localidad), luego cualquier hoja previa del mismo grupo.
                recent = list(range(max(0, len(b_pages) - 6), len(b_pages)))
                older = list(range(0, max(0, len(b_pages) - 6)))
                for si in recent + older:
                    for shelf in b_shelves[si]:
                        sv, sh, su = shelf
                        if need_h <= sh and su + W + px <= PAGE_SIZE:
                            chosen = (si, shelf, px, py)
                            break
                    if chosen:
                        break
                if not chosen:
                    for si in recent + older:
                        shelves = b_shelves[si]
                        nv = al(shelves[-1][0] + shelves[-1][1] + py) if shelves else (al(py) if py else 0)
                        if nv + H + py <= PAGE_SIZE:
                            shelf = [nv, al(H + py), al(px) if px else 0]
                            shelves.append(shelf)
                            chosen = (si, shelf, px, py)
                            break
                if not chosen:
                    b_pages.append(Image.new("RGBA", (PAGE_SIZE, PAGE_SIZE), (0, 0, 0, 0)))
                    v0 = al(py) if py else 0
                    u0 = al(px) if px else 0
                    shelf = [v0, al(H + py), u0]
                    b_shelves.append([shelf])
                    chosen = (len(b_pages) - 1, shelf, px, py)

                si, shelf, px, py = chosen
                sv, _, su = shelf
                b_placed[k] = (base_page + si, su, sv, W, H, scale_num)
                shelf[2] = al(su + W + 2 * px)
        return b_pages, b_placed

    pages38: list[Image.Image] = []
    placed38: dict[tuple[int, int, int, int, int], tuple[int, int, int, int, int, int]] = {}
    all_items14: list[tuple[tuple[int, int, int, int, int], int, int]] = []
    if multi_group:
        for grp in sorted(grouped_keys):
            g38, g14 = split_scale(grouped_keys[grp])
            gp, gpl = pack_bucket(g38, 3, len(pages38), 3)
            pages38.extend(gp)
            placed38.update(gpl)
            all_items14.extend(g14)
    else:
        g38, all_items14 = split_scale(grouped_keys.get(0, []))
        pages38, placed38 = pack_bucket(g38, 3, 0, 3)

    pages14, placed14 = pack_bucket(all_items14, 1, len(pages38), 2)
    pages = pages38 + pages14
    placed = {**placed38, **placed14}

    # Carga las paginas fuente y pega cada sprite redimensionado con edge bleed.
    src_cache: dict[int, Image.Image] = {}
    def get_src(p: int) -> Image.Image:
        if p not in src_cache:
            for ext in ("png", "qoi"):
                cand = SOURCE / f"{name}_atlas_{p}.{ext}"
                if cand.is_file():
                    with Image.open(cand) as im:
                        src_cache[p] = im.convert("RGBA")
                    break
            else:
                raise FileNotFoundError(f"{name}_atlas_{p}.png/.qoi")
        return src_cache[p]

    for k, (si, u, v, W, H, _) in placed.items():
        p, x, y, w, h = k
        src = get_src(p)
        crop = src.crop((x, y, x + w, y + h)).resize((W, H), Image.Resampling.LANCZOS)
        pl = min(PAD, u)
        pr = min(PAD, PAGE_SIZE - (u + W))
        pt = min(PAD, v)
        pb = min(PAD, PAGE_SIZE - (v + H))
        arr = np.asarray(crop)
        if pl or pr or pt or pb:
            arr = np.pad(arr, ((pt, pb), (pl, pr), (0, 0)), mode="edge")
        pages[si].paste(Image.fromarray(arr), (u - pl, v - pt))

    fx_first, fx_fall, fx_dust = len(pages), 0, 0
    if fx:
        assert not pages14
        fx_pages, fx_placed, fx_fall, fx_dust = pack_slime_fx.pack(text, frames, get_src, len(pages))
        pages += fx_pages
        pages38 = pages
        placed.update(fx_placed)

    for i, im in enumerate(pages):
        logical = LOGICAL_SHEET if i < len(pages38) else 2048
        encode_gu(im, out / f"{name}_nat_atlas_{i}.gu", logical)
    # Limpia hojas sobrantes si antes habia mas
    for stale in out.glob(f"{name}_nat_atlas_*.gu"):
        idx = int(stale.stem.rsplit("_", 1)[1])
        if idx >= len(pages):
            stale.unlink()

    # Genera tabla binaria SpriteFrame[len(frames)]
    tab_bytes = bytearray()
    for idx, (p, x, y, w, h, ox, oy) in enumerate(frames):
        if w <= 0 or h <= 0 or (skip_lo <= idx < skip_hi):
            tab_bytes += FRAME_STRUCT.pack(0, 0, 0, w, h, ox, oy)
        else:
            si, u, v, _, _, snum = placed[(p, x, y, w, h)]
            if snum == 3:
                assert u % 3 == 0 and v % 3 == 0
                lx = (u // 3) * 8
                ly = (v // 3) * 8
            else:
                lx = u * 4
                ly = v * 4
            tab_bytes += FRAME_STRUCT.pack(si, lx, ly, w, h, ox, oy)
    (out / f"{name}_nat.tab").write_bytes(bytes(tab_bytes))

    up = name.upper()
    extra_hdr = ""
    if name == "blimp":
        mug_src = (HERE / "mug_tiles.inc").read_text(encoding="utf-8")
        mpaths = re.findall(r'"([^"]+)"', mug_src.split("mugPaths[]=")[1].split("};")[0])
        mtiles = [
            tuple(map(int, m))
            for m in re.findall(
                r"\{(\d+),(\d+),(\d+),(\d+),(\d+),(\d+),(\d+),(\d+),(\d+),(\d+)\}",
                mug_src.split("mugTiles[]=")[1].split("};")[0],
            )
        ]
        mug_rows = []
        for mid, t in enumerate(mtiles):
            mp = mpaths[t[0]]
            if "blimp_atlas_" not in mp:
                continue
            old_p = int(re.search(r"blimp_atlas_(\d+)", mp).group(1))
            key = (old_p, t[1], t[2], t[3], t[4])
            si, u, v, _, _, snum = placed[key]
            lx = (u // 3) * 8 if snum == 3 else u * 4
            ly = (v // 3) * 8 if snum == 3 else v * 4
            mug_rows.append((si, lx, ly, t[3], t[4], mid))
        mug_rows.sort()
        mug_blob = b"".join(struct.pack("<6H", *r) for r in mug_rows)
        (out / "blimp_mug_nat.tab").write_bytes(mug_blob)
        extra_hdr = (
            f"constexpr unsigned BLIMP_MUG_NAT_COUNT = {len(mug_rows)}u;\n"
            f"constexpr unsigned BLIMP_MUG_NAT_BYTES = {len(mug_blob)}u;\n"
        )

    if fx:
        extra_hdr = (
            "// Efectos de la lapida (pack_slime_fx.py): primero las hojas de la caida, en el orden en que se ven.\n"
            f"constexpr int {up}_NAT_FX_FIRST = {fx_first};\n"
            f"constexpr int {up}_NAT_FX_FALL = {fx_fall};\n"
            f"constexpr int {up}_NAT_FX_DUST = {fx_first + fx_dust}; // De ahi al final, el polvo de cada aterrizaje\n"
        )

    hdr = (
        "#pragma once\n"
        f"// Auto-generado por platforms/psp/pack_isle1_native.py ({name}, escala nativa PSP 3/8).\n"
        f"constexpr int {up}_NAT_PAGES = {len(pages)};\n"
        f"constexpr int {up}_NAT_38_PAGES = {len(pages38)};\n"
        f"constexpr int {up}_NAT_FRAMES = {len(frames)};\n"
        f"constexpr unsigned {up}_NAT_TAB_BYTES = {len(tab_bytes)}u;\n"
        + extra_hdr
    )
    hdr_path = HERE / f"{name}_native_sheets.h"
    if not hdr_path.is_file() or hdr_path.read_text(encoding="utf-8") != hdr:
        hdr_path.write_text(hdr, encoding="utf-8", newline="\n")

    used_px = sum(W * H for _, _, _, W, H, _ in placed.values())
    occ = 100.0 * used_px / (len(pages) * PAGE_SIZE * PAGE_SIZE)
    extra = f" (+{len(pages14)} hojas 1/4)" if pages14 else ""
    print(f"{name}_nat: {len(pages)} hojas 3/8{extra} ({occ:.1f}% ocupado), {len(placed)} cuadros unicos, tab={len(tab_bytes)} B")
    return len(pages)


DEFAULT_GROUPS = [
    "slime",
    "potato", "onion", "carrot", "radish", "dirt",
    "flower", "flower_puff",
    "frogs", "frogs_morph",
    "blimp", "blimp_extra",
]


def build(out: Path, names: list[str] | None = None) -> None:
    for name in (names or DEFAULT_GROUPS):
        build_group(name, out)


if __name__ == "__main__":
    args = sys.argv[1:]
    out = ROOT / "builds/psp/assets"
    names = [a for a in args if not any(c in a for c in ("/", "\\", ":"))]
    paths = [a for a in args if any(c in a for c in ("/", "\\", ":"))]
    if paths:
        out = Path(paths[0])
    build(out, names or DEFAULT_GROUPS)
