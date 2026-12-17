"""Empaqueta los sprites y audios oficiales de la Win Screen (scene_win.unity)
desde atlas_win_screen y atlas_win_screen_loc + vo_results_*.ogg.
"""
import os
import subprocess
import tempfile
import UnityPy
from PIL import Image

ASSETS_IN = r"G:\Codex_Projects\2026-10-05\que\work\cuphead-unity-pruebas\Assets"
AB_DIR = os.path.join(ASSETS_IN, "StreamingAssets", "AssetBundles")
AUDIO_IN = os.path.join(ASSETS_IN, "AudioClip")

from pathlib import Path
REPO_ROOT = str(Path(__file__).resolve().parents[0])
OUT_ASSETS = os.path.join(REPO_ROOT, "assets")
OUT_AUDIO = os.path.join(OUT_ASSETS, "audio")
OUT_PC = os.path.join(REPO_ROOT, "shared")

PAGE_SIZE = 2048
PAD = 2

WANT_WIN = [
    "winscreen_board",
    "winscreen_line",
    "winscreen_mdhr_title",
    "winscreen_ch_title",
    "winscreen_mm_title",
    "winscreen_grey_star_a",
    "winscreen_grey_star_b",
    "winscreen_grey_star_c",
    "winscreen_main_star_a",
    "winscreen_main_star_b",
    "winscreen_main_star_c",
    *[f"winscreen_star_appear_{i:04d}" for i in range(1, 9)],
    *[f"winscreen_circle_{i:04d}" for i in range(1, 13)],
    "winscreen_ch_0001", "winscreen_ch_0002", "winscreen_ch_0003", "winscreen_ch_0004",
    "winscreen_ch_0005", "winscreen_ch_0006", "winscreen_ch_0007",
    "winscreen_ch_blink_0004", "winscreen_ch_blink_0005", "winscreen_ch_blink_0005a",
    "winscreen_ch_blink_0006", "winscreen_ch_blink_0006a", "winscreen_ch_blink_0007",
    "winscreen_mm_0001", "winscreen_mm_0002", "winscreen_mm_0003", "winscreen_mm_0004",
    "winscreen_mm_0005", "winscreen_mm_0006", "winscreen_mm_0007",
    "winscreen_mm_blink_0004", "winscreen_mm_blink_0005", "winscreen_mm_blink_0005a",
    "winscreen_mm_blink_0006", "winscreen_mm_blink_0006a", "winscreen_mm_blink_0007",
    *[f"results_banner_new_record_{i:04d}" for i in range(1, 22)],
    "results_new_record_red_flash",
    *[f"results_banner_golly_{i:04d}" for i in range(1, 22)],
    "results_golly_red_flash",
    *[f"results_fx_puff_{i:04d}" for i in range(1, 17)],
    *[f"results_fx_stars_{i:04d}" for i in range(1, 27)],
]

WANT_LOC = [
    "winscreen_results_title_a_0001",
    "winscreen_results_title_a_0002",
    "winscreen_results_title_a_0003",
    "results_try_regular_bg",
    "results_try_regular_0001",
    "results_try_regular_0002",
    "results_try_regular_0003",
    *[f"results_try_regular_sheen_{i:04d}" for i in range(1, 10)],
]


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


def trim_and_offset(im, ox_base, oy_base):
    if im.mode != "RGBA":
        im = im.convert("RGBA")
    bbox = im.getbbox()
    if not bbox:
        return Image.new("RGBA", (1, 1), (0, 0, 0, 0)), ox_base, oy_base
    bx0, by0, _, _ = bbox
    return im.crop(bbox), ox_base + bx0, oy_base + by0


def extract_map(bundle_name, names_set):
    env = UnityPy.load(os.path.join(AB_DIR, bundle_name))
    out = {}
    for o in env.objects:
        if o.type.name != "Sprite":
            continue
        s = o.read()
        nm = s.m_Name
        if nm not in names_set or nm in out:
            continue
        ppu = float(s.m_PixelsToUnits) if s.m_PixelsToUnits else 1.0
        scale = 1.0 / ppu
        im = s.image.convert("RGBA")
        tr = s.m_RD.textureRect
        tro = s.m_RD.textureRectOffset
        rw, rh = float(s.m_Rect.width), float(s.m_Rect.height)
        px, py = float(s.m_Pivot.x), float(s.m_Pivot.y)
        ox = (float(tro.x) - px * rw) * scale
        oy = (py * rh - (float(tro.y) + float(tr.height))) * scale
        if abs(scale - 1.0) > 0.005:
            im = im.resize((max(1, int(round(im.width * scale))), max(1, int(round(im.height * scale)))), Image.Resampling.BILINEAR)
        im, ox, oy = trim_and_offset(im, ox, oy)
        out[nm] = (im, int(round(ox)), int(round(oy)))
    return out


def ogg_to_wav(src_name, dst_name):
    src = os.path.join(AUDIO_IN, src_name)
    dst = os.path.join(OUT_AUDIO, dst_name)
    os.makedirs(OUT_AUDIO, exist_ok=True)
    with tempfile.TemporaryFile() as err:
        r = subprocess.run(
            ["ffmpeg", "-y", "-i", src, "-ar", "44100", "-ac", "2", "-sample_fmt", "s16", dst],
            stdout=subprocess.DEVNULL, stderr=err,
        )
        if r.returncode != 0:
            raise RuntimeError(f"ffmpeg fallo para {src_name}")
    print(f"  WAV: assets/audio/{dst_name}")


def main():
    os.makedirs(OUT_ASSETS, exist_ok=True)
    win_map = extract_map("atlas_win_screen", set(WANT_WIN) | {"winscreen_bg"})
    loc_map = extract_map("atlas_win_screen_loc", set(WANT_LOC))

    # Guardar winscreen_bg.png completo para rotacion centrada
    env = UnityPy.load(os.path.join(AB_DIR, "atlas_win_screen"))
    for o in env.objects:
        if o.type.name == "Sprite":
            s = o.read()
            if s.m_Name == "winscreen_bg":
                s.image.convert("RGBA").save(os.path.join(OUT_ASSETS, "winscreen_bg.png"))
                print(f"  PNG: assets/winscreen_bg.png ({s.image.width}x{s.image.height})")
                break

    all_names = WANT_WIN + WANT_LOC
    items = []
    for nm in all_names:
        src = win_map.get(nm) or loc_map.get(nm)
        if not src:
            raise RuntimeError(f"Falta sprite de Win Screen: {nm}")
        items.append((nm, src[0], src[1], src[2]))

    packed = [None] * len(items)
    pk = ShelfPacker()
    for i in sorted(range(len(items)), key=lambda k: items[k][1].height, reverse=True):
        nm, im, ox, oy = items[i]
        pg, x, y, w, h = pk.add(im)
        packed[i] = (nm, pg, x, y, w, h, ox, oy)

    for p_idx, page_im in enumerate(pk.pages):
        out_p = os.path.join(OUT_ASSETS, f"winscreen_atlas_{p_idx}.png")
        page_im.save(out_p)
        print(f"  PNG: assets/winscreen_atlas_{p_idx}.png ({page_im.size[0]}x{page_im.size[1]})")

    lines = [
        "#pragma once",
        '#include "atlas_types.h"',
        "// Auto-generado por tools/pack_winscreen.py desde atlas_win_screen y atlas_win_screen_loc.",
        "",
        f"const int WINSCREEN_ATLAS_PAGES = {len(pk.pages)};",
        "",
        "enum WinScreenSprite {",
    ]
    for i, (nm, *_) in enumerate(packed):
        lines.append(f"    WIN_SPR_{nm.upper()} = {i},")
    lines += [
        f"    WIN_SPR_COUNT = {len(packed)}",
        "};",
        "",
        f"static const SpriteFrame WINSCREEN_FRAMES[{len(packed)}] = {{",
    ]
    for nm, pg, x, y, w, h, ox, oy in packed:
        lines.append(f"    {{ {pg}, {x:4d}, {y:4d}, {w:4d}, {h:4d}, {ox:5d}, {oy:5d} }}, // {nm}")
    lines += ["};", ""]
    hdr_path = os.path.join(OUT_PC, "winscreen_atlas.h")
    with open(hdr_path, "w", encoding="utf-8") as f:
        f.write("\n".join(lines))
    print(f"  H:   shared/winscreen_atlas.h ({len(packed)} frames, {len(pk.pages)} pages)")

    ogg_to_wav("vo_results_new_record.ogg", "vo_results_new_record.wav")
    ogg_to_wav("vo_results_perfect_score.ogg", "vo_results_perfect_score.wav")


if __name__ == "__main__":
    main()
