"""Limpia los 7 puentes/escaleras bloqueables de map_w1_base_0..3.png y map_w1_top_0..3.png
usando el terreno limpio de Unity, y empaqueta los obstaculos dinamicos, banderas de Run & Gun,
el humo anim_obstacle_poof (big_cloud_fx) y el SFX sfx_worldmap_bridge_poof.wav.
"""
import os
import subprocess
import tempfile
import UnityPy
from PIL import Image, ImageFilter

ASSETS_IN = r"G:\Codex_Projects\2026-10-05\que\work\cuphead-unity-pruebas\Assets"
AB_DIR = os.path.join(ASSETS_IN, "StreamingAssets", "AssetBundles")
AUDIO_IN = os.path.join(ASSETS_IN, "AudioClip")

from pathlib import Path
REPO_ROOT = str(Path(__file__).resolve().parents[0])
OUT_ASSETS = os.path.join(REPO_ROOT, "assets")
OUT_AUDIO = os.path.join(OUT_ASSETS, "audio")
OUT_PC = os.path.join(REPO_ROOT, "shared")

ORG_X, ORG_Y, PPU = -21.50, 10.74, 100.0
PAGE_SIZE = 2048
PAD = 2

# 7 obstaculos desbloqueables de Inkwell Isle 1 (bit i == MAP_GATE_* en worldmap/mod.rs)
OBSTACLES = [
    # (bit, name, poof_x, poof_y, bg_spr, bg_x, bg_y, top0_spr, top0_x, top0_y, top0_sy, top1_spr, top1_x, top1_y, top1_sy)
    (0, "Stairs 3 (Veggies)", -0.180, -5.370,
     "world1_stairs_veggie", -0.160, -5.370,
     "world1_stairs_veggie_front_top", -0.510, -5.670, -6.080,
     None, 0.0, 0.0, 0.0),
    (1, "Stairs 1 (Slime)", -1.300, 5.040,
     "world1_stairs_slime", -1.300, 5.040,
     "world1_stairs_slime_top", -1.310, 5.420, 5.200,
     None, 0.0, 0.0, 0.0),
    (2, "Bridge 2 (Forest)", 2.110, 1.350,
     "world1_bridge_level_1-1", 2.040, 1.210,
     "world1_bridge_level_1-1_front_top", 2.050, 0.754, 0.500,
     "world1_bridge_level_1-1_back_top", 2.030, 1.970, 1.750),
    (3, "Stairs 2 (Tree)", 5.840, 2.250,
     "world1_stairs_level_1-2", 5.860, 2.250,
     "world1_stairs_level_1-2_front_top", 6.202, 1.920, 1.500,
     "world1_stairs_level_1-2_back_top", 5.535, 2.632, 2.450),
    (4, "Bridge 3 (Frogs)", 5.810, -4.020,
     "world1_bridge_frogs", 5.532, -3.816,
     "world1_bridge_frogs_front_top", 6.086, -4.218, -5.140,
     "world1_bridge_frogs_back_top", 5.057, -3.336, -2.850),
    (5, "Stairs 5 (Blimp)", 11.340, 5.170,
     "world1_stairs_blimp", 11.360, 5.170,
     "world1_stairs_blimp_top", 11.361, 5.650, 5.450,
     None, 0.0, 0.0, 0.0),
    (6, "Stairs 4 (Flower)", 12.900, -0.540,
     "world1_stairs_king_dice", 12.920, -0.540,
     "world1_stairs_king_dice_front_top", 12.570, -0.840, -1.300,
     "world1_stairs_king_dice_back_top", 13.287, -0.140, -0.350),
    (7, "Bridge 4 (Shmup Tutorial)", 8.180, 6.010,
     "world1_bridge_plane_tutorial", 8.240, 6.325,
     "world1_bridge_plane_tutorial_front_top", 8.286, 6.840, 6.655,
     None, 0.0, 0.0, 0.0),
]

FLAG_NAMES = (
    [f"level_flag_noA_{i:04d}" for i in range(11, 21)]
    + [f"level_flag_A_{i:04d}" for i in range(11, 21)]
    + [f"level_flag_P_{i:04d}" for i in range(11, 21)]
)
POOF_NAMES = [f"big_cloud_fx_{i:04d}" for i in range(19)]


class ShelfPacker:
    def __init__(self, pw=PAGE_SIZE, ph=PAGE_SIZE, pad=PAD):
        self.pw, self.ph, self.pad = pw, ph, pad
        self.pages = []
        self._start_page()

    def _start_page(self):
        self.pages.append(Image.new("RGBA", (self.pw, self.ph), (0, 0, 0, 0)))
        self.x = self.pad
        self.y = self.pad
        self.row_h = 0

    def add(self, im):
        w, h = im.size
        if self.x + w + self.pad > self.pw:
            self.x = self.pad
            self.y += self.row_h + self.pad
            self.row_h = 0
        if self.y + h + self.pad > self.ph:
            self._start_page()
        pg = len(self.pages) - 1
        px, py = self.x, self.y
        self.pages[pg].paste(im, (px, py))
        self.x += w + self.pad
        if h > self.row_h:
            self.row_h = h
        return pg, px, py, w, h


def sprite_raw_and_offset(s, extra_scale=1.0):
    ppu = float(s.m_PixelsToUnits) if s.m_PixelsToUnits else 1.0
    scale = (100.0 / ppu) * extra_scale if ppu > 2.0 else extra_scale
    im = s.image.convert("RGBA")
    tr = s.m_RD.textureRect
    tro = s.m_RD.textureRectOffset
    rw, rh = float(s.m_Rect.width), float(s.m_Rect.height)
    px, py = float(s.m_Pivot.x), float(s.m_Pivot.y)
    ox = (float(tro.x) - px * rw) * scale
    oy = (py * rh - (float(tro.y) + float(tr.height))) * scale
    if abs(scale - 1.0) > 0.005:
        im = im.resize((max(1, int(round(im.width * scale))), max(1, int(round(im.height * scale)))),
                       Image.Resampling.BILINEAR)
    return im, ox, oy


def trim_and_offset(im, ox_base, oy_base):
    if im.mode != "RGBA":
        im = im.convert("RGBA")
    bbox = im.getbbox()
    if not bbox:
        return Image.new("RGBA", (1, 1), (0, 0, 0, 0)), ox_base, oy_base
    bx0, by0, _, _ = bbox
    return im.crop(bbox), ox_base + bx0, oy_base + by0


def load_bundles(names):
    out = {}
    for ab in names:
        env = UnityPy.load(os.path.join(AB_DIR, ab))
        for o in env.objects:
            if o.type.name == "Sprite":
                s = o.read()
                if s.m_Name not in out:
                    out[s.m_Name] = s
    return out


def clean_map_tiles(w1_sprites):
    """Borra los 7 obstaculos bloqueables de map_w1_base_0..3 y map_w1_top_0..3 usando el terreno limpio."""
    base_stitched = Image.new("RGBA", (4096, 2304))
    top_stitched = Image.new("RGBA", (4096, 2304))
    for i in range(4):
        ox, oy = (i % 2) * 2048, (i // 2) * 1152
        base_stitched.paste(Image.open(os.path.join(OUT_ASSETS, f"map_w1_base_{i}.png")).convert("RGBA"), (ox, oy))
        top_stitched.paste(Image.open(os.path.join(OUT_ASSETS, f"map_w1_top_{i}.png")).convert("RGBA"), (ox, oy))

    # Construir fondo limpio de Unity (oceano + islas base, sin puentes/escaleras desbloqueables)
    clean_bg = Image.new("RGBA", (4096, 2304), (0, 0, 0, 255))
    bg_layers = [
        ("world1_ocean_01", -11.435, -0.878),
        ("world1_ocean_02", 8.995, -0.878),
        ("world1_large_island_main_01", -0.245, 0.120),
        ("world1_large_island_main_02", 12.153, 0.120),
        ("world1_small_island_main", -12.110, 0.800),
    ]
    for nm, wx, wy in bg_layers:
        im, ox, oy = sprite_raw_and_offset(w1_sprites[nm], 1.0)
        cx = int(round((wx - ORG_X) * PPU + ox))
        cy = int(round((ORG_Y - wy) * PPU + oy))
        clean_bg.alpha_composite(im, (cx, cy))

    # Construir mascaras exactas de silueta por cada uno de los obstaculos (bg + top0 + top1)
    obs_mask = Image.new("L", (4096, 2304), 0)
    top_mask = Image.new("L", (4096, 2304), 0)
    for row in OBSTACLES:
        bit, _, _, _, bg_nm, bx, by, t0_nm, t0x, t0y, _, t1_nm, t1x, t1y, _ = row
        pairs = [
            (obs_mask, bg_nm, bx, by),
            (obs_mask, t0_nm, t0x, t0y),
            (obs_mask, t1_nm, t1x, t1y),
            (top_mask, t0_nm, t0x, t0y),
            (top_mask, t1_nm, t1x, t1y),
        ]
        if bit == 7:
            pairs.append((top_mask, bg_nm, bx, by))
        for m_dst, nm, wx, wy in pairs:
            if not nm:
                continue
            im, ox, oy = sprite_raw_and_offset(w1_sprites[nm], 1.0)
            cx = int(round((wx - ORG_X) * PPU + ox))
            cy = int(round((ORG_Y - wy) * PPU + oy))
            a = im.getchannel("A").point(lambda v: 255 if v > 8 else 0)
            m_dst.paste(255, (cx, cy), a)

    # Dilatar 2 px (kernel 5x5) para eliminar anti-aliasing residual sin tocar arte vecino
    obs_mask = obs_mask.filter(ImageFilter.MaxFilter(5))
    top_mask = top_mask.filter(ImageFilter.MaxFilter(5))

    base_stitched.paste(clean_bg, (0, 0), obs_mask)
    zero_alpha = Image.new("L", (4096, 2304), 0)
    top_alpha = top_stitched.getchannel("A")
    inv_top = top_mask.point(lambda v: 0 if v > 0 else 255)
    # Solo borra alpha en top donde top_mask esta activo
    from PIL import ImageChops
    new_top_alpha = ImageChops.darker(top_alpha, inv_top)
    top_stitched.putalpha(new_top_alpha)

    for i in range(4):
        ox, oy = (i % 2) * 2048, (i // 2) * 1152
        box = (ox, oy, ox + 2048, oy + 1152)
        base_stitched.crop(box).save(os.path.join(OUT_ASSETS, f"map_w1_base_{i}.png"))
        top_stitched.crop(box).save(os.path.join(OUT_ASSETS, f"map_w1_top_{i}.png"))
    print("  Limpiados map_w1_base_0..3.png y map_w1_top_0..3.png (sin puentes/escaleras bloqueados)")


def ogg_to_wav(src_name, dst_name):
    src = os.path.join(AUDIO_IN, src_name)
    dst = os.path.join(OUT_AUDIO, dst_name)
    os.makedirs(OUT_AUDIO, exist_ok=True)
    with tempfile.TemporaryFile() as err:
        r = subprocess.run(
            ["ffmpeg", "-y", "-i", src, "-ar", "22050", "-ac", "2", "-sample_fmt", "s16", dst],
            stdout=subprocess.DEVNULL, stderr=err,
        )
        if r.returncode != 0:
            raise RuntimeError(f"ffmpeg fallo para {src_name}")
    print(f"  WAV: assets/audio/{dst_name}")


def main():
    sprites = load_bundles(["atlas_world_1", "atlas_world_1_common", "atlas_map_common", "atlas_big_cloud_fx"])
    clean_map_tiles(sprites)

    obs_spr_names = []
    for row in OBSTACLES:
        for nm in (row[4], row[7], row[11]):
            if nm and nm not in obs_spr_names:
                obs_spr_names.append(nm)

    all_items = []
    idx_by_name = {}
    for nm in obs_spr_names + FLAG_NAMES + ["world1_icon_broken_mausoleum"]:
        im, ox, oy = sprite_raw_and_offset(sprites[nm], 1.0)
        im, ox, oy = trim_and_offset(im, ox, oy)
        idx_by_name[nm] = len(all_items)
        all_items.append((nm, im, int(round(ox)), int(round(oy))))

    # Poof cloud (ppu=1.0, escala prefab 0.01 -> empaquetado a 0.5x y dibujado a scale=2.0 en C++)
    for nm in POOF_NAMES:
        im, ox, oy = sprite_raw_and_offset(sprites[nm], 0.5)
        im, ox, oy = trim_and_offset(im, ox, oy)
        idx_by_name[nm] = len(all_items)
        all_items.append((nm, im, int(round(ox)), int(round(oy))))

    packed = [None] * len(all_items)
    pk = ShelfPacker()
    for i in sorted(range(len(all_items)), key=lambda k: all_items[k][1].height, reverse=True):
        nm, im, ox, oy = all_items[i]
        pg, x, y, w, h = pk.add(im)
        packed[i] = (nm, pg, x, y, w, h, ox, oy)

    for p_idx, page_im in enumerate(pk.pages):
        out_p = os.path.join(OUT_ASSETS, f"world1_obstacles_atlas_{p_idx}.png")
        page_im.save(out_p)
        print(f"  PNG: assets/world1_obstacles_atlas_{p_idx}.png ({page_im.size[0]}x{page_im.size[1]})")

    lines = [
        "#pragma once",
        '#include "atlas_types.h"',
        "// Auto-generado por tools/pack_world1_extras.py (obstaculos Isla 1, banderas Run & Gun, humo poof).",
        "",
        f"const int W1_OBS_ATLAS_PAGES = {len(pk.pages)};",
        f"const int W1_OBS_COUNT = {len(OBSTACLES)};",
        f"const int W1_OBS_FLAG_NOA_START = {idx_by_name['level_flag_noA_0011']};",
        f"const int W1_OBS_FLAG_A_START = {idx_by_name['level_flag_A_0011']};",
        f"const int W1_OBS_FLAG_P_START = {idx_by_name['level_flag_P_0011']};",
        f"const int W1_OBS_POOF_START = {idx_by_name['big_cloud_fx_0000']};",
        "const int W1_OBS_POOF_FRAMES = 19;",
        f"const int W1_OBS_BROKEN_MAUSOLEUM = {idx_by_name['world1_icon_broken_mausoleum']};",
        "",
        "struct W1ObstacleDef {",
        "    uint8_t gate_bit;",
        "    float poof_wx, poof_wy;",
        "    int bg_spr; float bg_wx, bg_wy;",
        "    int top0_spr; float top0_wx, top0_wy, top0_sort_y;",
        "    int top1_spr; float top1_wx, top1_wy, top1_sort_y;",
        "};",
        "",
        "static const W1ObstacleDef W1_OBSTACLES[W1_OBS_COUNT] = {",
    ]
    for row in OBSTACLES:
        bit, nm, px, py, bgn, bx, by, t0n, t0x, t0y, t0sy, t1n, t1x, t1y, t1sy = row
        bgi = idx_by_name[bgn]
        t0i = idx_by_name[t0n] if t0n else -1
        t1i = idx_by_name[t1n] if t1n else -1
        lines.append(
            f"    {{ 1u << {bit}, {px:7.3f}f, {py:7.3f}f, {bgi:2d}, {bx:7.3f}f, {by:7.3f}f, "
            f"{t0i:2d}, {t0x:7.3f}f, {t0y:7.3f}f, {t0sy:7.3f}f, "
            f"{t1i:2d}, {t1x:7.3f}f, {t1y:7.3f}f, {t1sy:7.3f}f }}, // {nm}"
        )
    lines += [
        "};",
        "",
        f"static const SpriteFrame W1_OBS_FRAMES[{len(packed)}] = {{",
    ]
    for nm, pg, x, y, w, h, ox, oy in packed:
        lines.append(f"    {{ {pg}, {x:4d}, {y:4d}, {w:4d}, {h:4d}, {ox:5d}, {oy:5d} }}, // {nm}")
    lines += ["};", ""]

    hdr_path = os.path.join(OUT_PC, "world1_obstacles_atlas.h")
    with open(hdr_path, "w", encoding="utf-8") as f:
        f.write("\n".join(lines))
    print(f"  H:   shared/world1_obstacles_atlas.h ({len(packed)} frames, {len(pk.pages)} pages)")

    ogg_to_wav("sfx_WorldMap_bridge_building_poof.ogg", "sfx_worldmap_bridge_poof.wav")
    ogg_to_wav("sfx_worldmap_super_open.ogg", "sfx_worldmap_super_open.wav")
    ogg_to_wav("sfx_worldmap_super_loop.ogg", "sfx_worldmap_super_loop.wav")
    ogg_to_wav("sfx_worldmap_coin_open.ogg", "sfx_worldmap_coin_open.wav")
    ogg_to_wav("sfx_worldmap_mausoleum_destruction.ogg", "sfx_worldmap_mausoleum_destruction.wav")


if __name__ == "__main__":
    main()
