"""Extracts the 11-page New Game Storybook Intro Cutscene (art + opening/turn animations + audio)."""
import os
import re
import subprocess
from PIL import Image

ASSETS_IN = r"G:\Codex_Projects\2026-10-05\que\work\cuphead-unity-pruebas\Assets"
from pathlib import Path
REPO_ROOT = str(Path(__file__).resolve().parents[0])

OUT_DIR = os.path.join(REPO_ROOT, "assets", "intro_cutscene")
OUT_AUDIO = os.path.join(REPO_ROOT, "assets", "audio")
OUT_HDR = os.path.join(REPO_ROOT, "shared", "intro_cutscene_atlas.h")

TEXTURE_DIR = os.path.join(ASSETS_IN, "Texture2D")
SPRITE_DIR = os.path.join(ASSETS_IN, "Sprite")
ANIM_DIR = os.path.join(ASSETS_IN, "AnimationClip")


def build_tex_guid_map():
    m = {}
    for fn in os.listdir(TEXTURE_DIR):
        if fn.endswith(".png.meta") and ("Book" in fn) and ("LOC" not in fn):
            txt = open(os.path.join(TEXTURE_DIR, fn), encoding="utf-8", errors="ignore").read()
            gm = re.search(r"guid:\s*([0-9a-f]{32})", txt)
            if gm:
                m[gm.group(1)] = os.path.join(TEXTURE_DIR, fn[:-5])
    return m


def build_sprite_guid_map():
    m = {}
    for fn in os.listdir(SPRITE_DIR):
        if fn.startswith("book_") and "_loc_" not in fn.lower() and fn.endswith(".asset.meta"):
            txt = open(os.path.join(SPRITE_DIR, fn), encoding="utf-8", errors="ignore").read()
            gm = re.search(r"guid:\s*([0-9a-f]{32})", txt)
            if gm:
                m[gm.group(1)] = fn[:-11]
    return m


def load_sprite_crop(sp_name, tex_guids, tex_cache):
    fp = os.path.join(SPRITE_DIR, sp_name + ".asset")
    txt = open(fp, encoding="utf-8", errors="ignore").read()
    tr = re.search(
        r"textureRect:\s*\n\s*serializedVersion:\s*\d+\s*\n\s*x:\s*([0-9.eE+-]+)\s*\n\s*y:\s*([0-9.eE+-]+)\s*\n\s*width:\s*([0-9.eE+-]+)\s*\n\s*height:\s*([0-9.eE+-]+)",
        txt,
    )
    tg = re.search(r"texture:\s*\{[^}]*guid:\s*([0-9a-f]{32})", txt)
    if not tr or not tg or tg.group(1) not in tex_guids:
        return None
    tpath = tex_guids[tg.group(1)]
    if tpath not in tex_cache:
        tex_cache[tpath] = Image.open(tpath).convert("RGB")
    im = tex_cache[tpath]
    x, y, rw, rh = [int(round(float(tr.group(k)))) for k in range(1, 5)]
    y0 = im.height - (y + rh)
    return im.crop((x, y0, x + rw, y0 + rh))


def clip_nonloc_frames(clip_idx, sp_guids):
    txt = open(os.path.join(ANIM_DIR, f"anim_cutscene_intro_{clip_idx}.anim"), encoding="utf-8", errors="ignore").read()
    kfs = re.findall(r"time:\s*([0-9.eE+-]+)\s*\n\s*value:\s*\{fileID:\s*\d+,\s*guid:\s*([0-9a-f]{32})", txt)
    out = []
    for t_s, g in kfs:
        name = sp_guids.get(g)
        if name:
            out.append((float(t_s), name))
    out.sort(key=lambda pair: pair[0])
    return out


def cover_crop(im, dst_w, dst_h):
    # Scale uniformly to cover dst_w x dst_h without stretching, then center-crop
    scale = max(dst_w / im.width, dst_h / im.height)
    nw = int(round(im.width * scale))
    nh = int(round(im.height * scale))
    resized = im.resize((nw, nh), Image.Resampling.LANCZOS)
    ox = (nw - dst_w) // 2
    oy = (nh - dst_h) // 2
    return resized.crop((ox, oy, ox + dst_w, oy + dst_h))


def pack_grid_sheet(frames, cell_w, cell_h, cols, rows):
    sheet = Image.new("RGB", (cols * cell_w, rows * cell_h), (0, 0, 0))
    for i, im in enumerate(frames):
        cx = (i % cols) * cell_w
        cy = (i // cols) * cell_h
        tile = cover_crop(im, cell_w, cell_h)
        sheet.paste(tile, (cx, cy))
    return sheet


def convert_audio(src_ogg, dst_wav, ar=44100):
    subprocess.run(
        ["ffmpeg", "-y", "-loglevel", "error", "-i", src_ogg, "-ar", str(ar), "-ac", "2", "-c:a", "pcm_s16le", dst_wav],
        check=True,
    )
    print(f"OK audio: {os.path.relpath(dst_wav, REPO_ROOT)} ({os.path.getsize(dst_wav)} B)")


def main():
    os.makedirs(OUT_DIR, exist_ok=True)
    os.makedirs(OUT_AUDIO, exist_ok=True)

    # 1. Audio
    convert_audio(os.path.join(ASSETS_IN, "_CUPHEAD", "audio", "music", "MUS_Intro.ogg"),
                  os.path.join(OUT_AUDIO, "bgm_intro_cutscene.wav"), 22050)
    audio_map = {
        "AudioClip/cutscene_pageturn_01.ogg": "sfx_intro_pageturn_01.wav",
        "AudioClip/cutscene_pageturn_02.ogg": "sfx_intro_pageturn_02.wav",
        "AudioClip/cutscene_pageturn_03.ogg": "sfx_intro_pageturn_03.wav",
        "AudioClip/intro_devil_laugh.ogg": "sfx_intro_devil_laugh.wav",
        "AudioClip/intro_dice_roll.ogg": "sfx_intro_dice_roll.wav",
        "AudioClip/intro_devil_slam.ogg": "sfx_intro_devil_slam.wav",
        "AudioClip/intro_devil_kick.ogg": "sfx_intro_devil_kick.wav",
    }
    for src_rel, dst_name in audio_map.items():
        convert_audio(os.path.join(ASSETS_IN, src_rel), os.path.join(OUT_AUDIO, dst_name), 22050)

    # 2. Sprites
    tex_guids = build_tex_guid_map()
    sp_guids = build_sprite_guid_map()
    tex_cache = {}

    # Hold pages: book_p1_0000 .. book_p11_0000 -> 1280x720 crisp PNGs
    for i in range(1, 12):
        im = load_sprite_crop(f"book_p{i}_0000", tex_guids, tex_cache)
        assert im is not None, f"Missing book_p{i}_0000"
        page = cover_crop(im, 1280, 720)
        dst = os.path.join(OUT_DIR, f"page_{i:02d}.png")
        page.save(dst, optimize=True)
        print(f"OK page {i:02d}: {dst} ({os.path.getsize(dst)} B)")

    # Opening anim (intro_1): subsample every 2nd frame (~12fps) excluding last hold frame -> 48 frames in 3 sheets (4x4 each @ 480x270)
    open_kfs = clip_nonloc_frames(1, sp_guids)
    # Trim trailing book_p1_0000 hold duplicates (wait frames at end of intro_1)
    while len(open_kfs) > 1 and open_kfs[-1][1] == "book_p1_0000":
        open_kfs.pop()
    open_dur = open_kfs[-1][0] + (1.0 / 24.0) if open_kfs else 4.2
    open_sub = open_kfs[::2]
    open_imgs = [load_sprite_crop(name, tex_guids, tex_cache) for _, name in open_sub]
    open_imgs = [im for im in open_imgs if im is not None]
    CELL_W, CELL_H = 480, 270
    OPEN_COLS, OPEN_ROWS = 4, 4
    per_sheet = OPEN_COLS * OPEN_ROWS
    open_sheets = (len(open_imgs) + per_sheet - 1) // per_sheet
    for s in range(open_sheets):
        chunk = open_imgs[s * per_sheet : (s + 1) * per_sheet]
        sh = pack_grid_sheet(chunk, CELL_W, CELL_H, OPEN_COLS, OPEN_ROWS)
        dst = os.path.join(OUT_DIR, f"open_{s}.png")
        sh.save(dst, optimize=True)
        print(f"OK open sheet {s}: {len(chunk)} frames -> {dst} ({os.path.getsize(dst)} B)")

    # Page turns: intro_2 .. intro_11 (note: clip 10 + 11 form turn 9 -> page 10 -> turn 10 -> page 11; verify!)
    # Let's extract turns 2..11 each at 12fps (12 frames -> 4x3 sheet @ 480x270)
    turn_counts = []
    turn_durs = []
    # Page i -> Page i+1 (i=0..9): clips 2..11 correspond to turns 1..10, EXCEPT turn 9 uses clip 10 first half + clip 11?
    # Wait: earlier output showed:
    #   intro_2: book_p1_turn_0001 .. book_p2_0000
    #   ...
    #   intro_9: book_p8_turn_0001 .. book_p9_0000
    #   intro_10: book_p9_turn_0001 .. book_p9_turn_0022 (end=0.875)
    #   intro_11: book_p9_turn_0023 .. book_p11_0000 (end=1.0)
    # Combine intro_10 frames with book_p10_0000 hold, or subsample each clip cleanly!
    TURN_COLS, TURN_ROWS = 4, 3
    for t_idx in range(10):
        clip_num = t_idx + 2
        kfs = clip_nonloc_frames(clip_num, sp_guids)
        dur = kfs[-1][0] + (1.0 / 24.0) if kfs else 1.0
        sub = kfs[::2][:12]
        imgs = [load_sprite_crop(name, tex_guids, tex_cache) for _, name in sub]
        imgs = [im for im in imgs if im is not None]
        sh = pack_grid_sheet(imgs, CELL_W, CELL_H, TURN_COLS, TURN_ROWS)
        dst = os.path.join(OUT_DIR, f"turn_{t_idx + 1:02d}.png")
        sh.save(dst, optimize=True)
        turn_counts.append(len(imgs))
        turn_durs.append(dur)
        print(f"OK turn {t_idx + 1:02d} (clip {clip_num}): {len(imgs)} frames ({dur:.3f}s) -> {dst} ({os.path.getsize(dst)} B)")

    with open(OUT_HDR, "w", encoding="utf-8") as f:
        f.write("#pragma once\n\n")
        f.write(f"static const int INTRO_CUTSCENE_PAGES = 11;\n")
        f.write(f"static const int INTRO_CELL_W = {CELL_W};\n")
        f.write(f"static const int INTRO_CELL_H = {CELL_H};\n")
        f.write(f"static const int INTRO_OPEN_COLS = {OPEN_COLS};\n")
        f.write(f"static const int INTRO_OPEN_ROWS = {OPEN_ROWS};\n")
        f.write(f"static const int INTRO_OPEN_SHEETS = {open_sheets};\n")
        f.write(f"static const int INTRO_OPEN_FRAMES = {len(open_imgs)};\n")
        f.write("// Cuadros de cada clip original (anim_cutscene_intro_1..11, 24 por segundo; el ultimo es la pagina quieta).\n")
        f.write("static const float INTRO_FPS = 24.0f;\n")
        f.write("static const int INTRO_COVER_HOLD = 68; // La portada queda quieta 68 cuadros antes de abrirse.\n")
        f.write("static const int INTRO_KEYS[11] = {102, 25, 24, 24, 24, 25, 22, 24, 24, 22, 25};\n")
        f.write(f"static const int INTRO_TURN_COLS = {TURN_COLS};\n")
        f.write("static const int INTRO_TURN_FRAMES[10] = {" + ", ".join(str(x) for x in turn_counts) + "};\n")
    print(f"OK header: {OUT_HDR}")


if __name__ == "__main__":
    main()
