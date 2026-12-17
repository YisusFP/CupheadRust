"""Packs Isle 1 Death Card mugshots, royal timeline bar, notches, and Cuphead/Mugman run icons."""
import os
import re
from PIL import Image

ASSETS_IN = r"G:\Codex_Projects\2026-10-05\que\work\cuphead-unity-pruebas\Assets"
from pathlib import Path
REPO_ROOT = str(Path(__file__).resolve().parents[0])

SPRITE_DIR = os.path.join(ASSETS_IN, "Sprite")
MUG_TEX = os.path.join(ASSETS_IN, "Texture2D", "sactx-2048x4096-BC7-Mugshots-5adc7df7.png")
DC_TEX = os.path.join(ASSETS_IN, "Texture2D", "sactx-2048x2048-BC7-Death_Card-b1bf1b88.png")

OUT_PNG = os.path.join(REPO_ROOT, "assets", "death_card_extra.png")
OUT_HDR = os.path.join(REPO_ROOT, "shared", "death_card_atlas.h")

MUGSHOTS = [
    ("DC_MUG_POTATO", "death_card_mugshot_potato"),
    ("DC_MUG_ONION", "death_card_mugshot_onion"),
    ("DC_MUG_CARROT", "death_card_mugshot_carrot"),
    ("DC_MUG_SLIME1", "death_card_mugshot_slime"),
    ("DC_MUG_SLIME2", "death_card_mugshot_slime2"),
    ("DC_MUG_SLIME3", "death_card_mugshot_slime3grave"),
    ("DC_MUG_FROGS1", "death_card_mugshot_frogs1"),
    ("DC_MUG_FROGS2", "death_card_mugshot_frogs2"),
    ("DC_MUG_FROGS3", "death_card_mugshot_frogs3slotmachine"),
    ("DC_MUG_FLOWER1", "death_card_mugshot_flower"),
    ("DC_MUG_FLOWER2", "death_card_mugshot_superflower"),
    ("DC_MUG_FOREST", "death_card_mugshot_world_1_levels"),
    ("DC_MUG_TREE", "death_card_mugshot_forest1_2"),
    ("DC_MUG_MAUSOLEUM", "death_card_mugshot_mausoleum_ghosts1"),
]


def parse_sprite(sp_name):
    txt = open(os.path.join(SPRITE_DIR, sp_name + ".asset"), encoding="utf-8", errors="ignore").read()
    mr = re.search(
        r"m_Rect:\s*\n\s*serializedVersion:\s*\d+\s*\n\s*x:\s*([0-9.eE+-]+)\s*\n\s*y:\s*([0-9.eE+-]+)\s*\n\s*width:\s*([0-9.eE+-]+)\s*\n\s*height:\s*([0-9.eE+-]+)",
        txt,
    )
    tr = re.search(
        r"textureRect:\s*\n\s*serializedVersion:\s*\d+\s*\n\s*x:\s*([0-9.eE+-]+)\s*\n\s*y:\s*([0-9.eE+-]+)\s*\n\s*width:\s*([0-9.eE+-]+)\s*\n\s*height:\s*([0-9.eE+-]+)",
        txt,
    )
    tro = re.search(r"textureRectOffset:\s*\{x:\s*([0-9.eE+-]+),\s*y:\s*([0-9.eE+-]+)\}", txt)
    mw = float(mr.group(3)) if mr else 300.0
    mh = float(mr.group(4)) if mr else 300.0
    rx, ry, rw, rh = [int(round(float(tr.group(k)))) for k in range(1, 5)]
    tx_off = float(tro.group(1)) if tro else 0.0
    ty_off = float(tro.group(2)) if tro else 0.0
    return (rx, ry, rw, rh, tx_off, ty_off, mw, mh)


def crop_unity(im, rx, ry, rw, rh):
    y0 = im.height - (ry + rh)
    return im.crop((rx, y0, rx + rw, y0 + rh))


def trim_alpha(img, base_ox, base_oy, min_alpha=8):
    mask = img.getchannel("A").point(lambda a: 255 if a > min_alpha else 0)
    bb = mask.getbbox()
    if not bb:
        return img, base_ox, base_oy
    trimmed = img.crop(bb)
    return trimmed, base_ox + bb[0], base_oy + bb[1]


def main():
    mug_im = Image.open(MUG_TEX).convert("RGBA")
    dc_im = Image.open(DC_TEX).convert("RGBA")

    entries = []

    # 1. 14 Isle 1 mugshots (keep exact circle center via m_Rect & textureRectOffset)
    for enum_name, sp_name in MUGSHOTS:
        rx, ry, rw, rh, tx_off, ty_off, mw, mh = parse_sprite(sp_name)
        crop = crop_unity(mug_im, rx, ry, rw, rh)
        # Unity sprite center = (mw/2, mh/2), bottom-left ty_off -> top-left Y = mh - (ty_off + rh)
        ox = int(round(tx_off - mw * 0.5))
        oy = int(round(mh * 0.5 - (ty_off + rh)))
        crop, ox, oy = trim_alpha(crop, ox, oy)
        entries.append((enum_name, crop, ox, oy))

    # 2. Timeline royal_line track cropped neatly to (58, 388, 474, 24) inside 595x668
    rl_full = crop_unity(dc_im, 0, 0, 595, 668)
    rl_crop = rl_full.crop((58, 388, 58 + 474, 388 + 24))
    entries.append(("DC_ROYAL_LINE", rl_crop, 58 - 298, 388 - 333))

    # 3. Timeline notches (marker_cropped_0001 & 0002)
    for idx in (1, 2):
        rx, ry, rw, rh, tx_off, ty_off, mw, mh = parse_sprite(f"death_card_marker_cropped_{idx:04d}")
        crop = crop_unity(dc_im, rx, ry, rw, rh)
        entries.append((f"DC_MARKER_{idx}", crop, -(rw // 2), -(rh // 2)))

    # 4. 16-frame Cuphead & Mugman running icons (201x201 centered pivot)
    for prefix, enum_prefix in (("deathcard_ch_run", "DC_CH_RUN"), ("deathcard_mm_run", "DC_MM_RUN")):
        for frame in range(1, 17):
            rx, ry, rw, rh, tx_off, ty_off, mw, mh = parse_sprite(f"{prefix}_{frame:04d}")
            crop = crop_unity(dc_im, rx, ry, rw, rh)
            ox = int(round(tx_off - mw * 0.5))
            oy = int(round(mh * 0.5 - (ty_off + rh)))
            crop, ox, oy = trim_alpha(crop, ox, oy)
            entries.append((f"{enum_prefix}_{frame:04d}", crop, ox, oy))

    # Shelf pack into a single RGBA atlas (max width 1024)
    ATLAS_W = 1024
    PAD = 2
    x, y, row_h = PAD, PAD, 0
    placed = []
    for name, img, ox, oy in entries:
        w, h = img.size
        if x + w + PAD > ATLAS_W:
            x = PAD
            y += row_h + PAD
            row_h = 0
        placed.append((name, img, x, y, w, h, ox, oy))
        x += w + PAD
        row_h = max(row_h, h)
    atlas_h = y + row_h + PAD
    # Round up to multiple of 4
    atlas_h = (atlas_h + 3) & ~3

    sheet = Image.new("RGBA", (ATLAS_W, atlas_h), (0, 0, 0, 0))
    for _, img, px, py, _, _, _, _ in placed:
        sheet.paste(img, (px, py))
    sheet.save(OUT_PNG, optimize=True)
    print(f"OK atlas: {OUT_PNG} ({ATLAS_W}x{atlas_h}, {len(placed)} sprites, {os.path.getsize(OUT_PNG)} B)")

    with open(OUT_HDR, "w", encoding="utf-8") as f:
        f.write("#pragma once\n")
        f.write('#include "atlas_types.h"\n\n')
        f.write("enum DeathCardSprite {\n")
        for idx, (name, _, _, _, _, _, _, _) in enumerate(placed):
            f.write(f"    {name} = {idx},\n")
        f.write(f"    DC_SPR_COUNT = {len(placed)}\n")
        f.write("};\n\n")
        f.write(f"static const SpriteFrame DC_FRAMES[{len(placed)}] = {{\n")
        for name, _, px, py, w, h, ox, oy in placed:
            f.write(f"    {{ 0, {px:4d}, {py:4d}, {w:3d}, {h:3d}, {ox:4d}, {oy:4d} }}, // {name}\n")
        f.write("};\n")
    print(f"OK header: {OUT_HDR}")


if __name__ == "__main__":
    main()
