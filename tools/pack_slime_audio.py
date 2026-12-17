import os
import subprocess

UNITY_ASSETS = r"G:\Codex_Projects\2026-10-05\que\work\cuphead-unity-pruebas\Assets"
CLIP_DIR = os.path.join(UNITY_ASSETS, "AudioClip")
MUS_DIR = os.path.join(UNITY_ASSETS, "_CUPHEAD", "audio", "music")
from pathlib import Path
OUT_DIR = str(Path(__file__).resolve().parents[0] / "assets/audio")

SOUNDS = [
    ("bgm_slime.wav", os.path.join(MUS_DIR, "MUS_Slime.ogg")),
    ("sfx_slime_intro.wav", os.path.join(CLIP_DIR, "sfx_slime_small_intro_anim.ogg")),
    ("sfx_slime_tiphat_01.wav", os.path.join(CLIP_DIR, "sfx_slime_tiphat_01.ogg")),
    ("sfx_slime_tiphat_02.wav", os.path.join(CLIP_DIR, "sfx_slime_tiphat_02.ogg")),
    ("sfx_slime_tiphat_03.wav", os.path.join(CLIP_DIR, "sfx_slime_tiphat_03.ogg")),
    ("sfx_slime_small_jump_01.wav", os.path.join(CLIP_DIR, "sfx_slime_small_jump_01.ogg")),
    ("sfx_slime_small_jump_02.wav", os.path.join(CLIP_DIR, "sfx_slime_small_jump_02.ogg")),
    ("sfx_slime_small_jump_03.wav", os.path.join(CLIP_DIR, "sfx_slime_small_jump_03.ogg")),
    ("sfx_slime_small_jump_04.wav", os.path.join(CLIP_DIR, "sfx_slime_small_jump_04.ogg")),
    ("sfx_slime_small_land_01.wav", os.path.join(CLIP_DIR, "sfx_slime_small_land_01.ogg")),
    ("sfx_slime_small_land_02.wav", os.path.join(CLIP_DIR, "sfx_slime_small_land_02.ogg")),
    ("sfx_slime_small_land_03.wav", os.path.join(CLIP_DIR, "sfx_slime_small_land_03.ogg")),
    ("sfx_slime_small_land_04.wav", os.path.join(CLIP_DIR, "sfx_slime_small_land_04.ogg")),
    ("sfx_slime_small_land_05.wav", os.path.join(CLIP_DIR, "sfx_slime_small_land_05.ogg")),
    ("sfx_slime_big_jump_01.wav", os.path.join(CLIP_DIR, "sfx_slime_big_jump_01.ogg")),
    ("sfx_slime_big_jump_02.wav", os.path.join(CLIP_DIR, "sfx_slime_big_jump_02.ogg")),
    ("sfx_slime_big_jump_03.wav", os.path.join(CLIP_DIR, "sfx_slime_big_jump_03.ogg")),
    ("sfx_slime_big_jump_04.wav", os.path.join(CLIP_DIR, "sfx_slime_big_jump_04.ogg")),
    ("sfx_slime_big_jump_05.wav", os.path.join(CLIP_DIR, "sfx_slime_big_jump_05.ogg")),
    ("sfx_slime_big_land_01.wav", os.path.join(CLIP_DIR, "sfx_slime_big_land_01.ogg")),
    ("sfx_slime_big_land_02.wav", os.path.join(CLIP_DIR, "sfx_slime_big_land_02.ogg")),
    ("sfx_slime_big_land_03.wav", os.path.join(CLIP_DIR, "sfx_slime_big_land_03.ogg")),
    ("sfx_slime_big_land_04.wav", os.path.join(CLIP_DIR, "sfx_slime_big_land_04.ogg")),
    ("sfx_slime_big_land_05.wav", os.path.join(CLIP_DIR, "sfx_slime_big_land_05.ogg")),
    ("sfx_slime_big_land_06.wav", os.path.join(CLIP_DIR, "sfx_slime_big_land_06.ogg")),
    ("sfx_slime_big_punch_01.wav", os.path.join(CLIP_DIR, "sfx_slime_big_punch_01.ogg")),
    ("sfx_slime_big_punch_02.wav", os.path.join(CLIP_DIR, "sfx_slime_big_punch_02.ogg")),
    ("sfx_slime_big_punch_03.wav", os.path.join(CLIP_DIR, "sfx_slime_big_punch_03.ogg")),
    ("sfx_slime_big_punch_04.wav", os.path.join(CLIP_DIR, "sfx_slime_big_punch_04.ogg")),
    ("sfx_slime_transform.wav", os.path.join(CLIP_DIR, "sfx_slime_small_transform.ogg")),
    ("sfx_slime_stretch_punch_01.wav", os.path.join(CLIP_DIR, "sfx_slime_small_stretch_punch_01.ogg")),
    ("sfx_slime_stretch_punch_02.wav", os.path.join(CLIP_DIR, "sfx_slime_small_stretch_punch_02.ogg")),
    ("sfx_slime_blink_01.wav", os.path.join(CLIP_DIR, "sfx_slime_blink_01.ogg")),
    ("sfx_slime_blink_02.wav", os.path.join(CLIP_DIR, "sfx_slime_blink_02.ogg")),
    ("sfx_slime_blink_03.wav", os.path.join(CLIP_DIR, "sfx_slime_blink_03.ogg")),
    ("sfx_slime_tomb_splat_01.wav", os.path.join(CLIP_DIR, "sfx_slime_tombstone_splat_01.ogg")),
    ("sfx_slime_tomb_splat_02.wav", os.path.join(CLIP_DIR, "sfx_slime_tombstone_splat_02.ogg")),
    ("sfx_slime_tomb_splat_03.wav", os.path.join(CLIP_DIR, "sfx_slime_tombstone_splat_03.ogg")),
    ("sfx_slime_tomb_splat_04.wav", os.path.join(CLIP_DIR, "sfx_slime_tombstone_splat_04.ogg")),
    ("sfx_slime_tomb_splat_05.wav", os.path.join(CLIP_DIR, "sfx_slime_tombstone_splat_05.ogg")),
    ("sfx_slime_tomb_taunt_01.wav", os.path.join(CLIP_DIR, "sfx_slime_tombstone_taunts_01.ogg")),
    ("sfx_slime_tomb_taunt_02.wav", os.path.join(CLIP_DIR, "sfx_slime_tombstone_taunts_02.ogg")),
    ("sfx_slime_tomb_taunt_04.wav", os.path.join(CLIP_DIR, "sfx_slime_tombstone_taunts_04.ogg")),
    ("sfx_slime_tomb_taunt_05.wav", os.path.join(CLIP_DIR, "sfx_slime_tombstone_taunts_05.ogg")),
    ("sfx_slime_big_death.wav", os.path.join(CLIP_DIR, "sfx_slime_big_death_01.ogg")),
    ("sfx_slime_tomb_drop.wav", os.path.join(CLIP_DIR, "sfx_slime_tombstone_drop_onto_slime.ogg")),
    ("sfx_slime_tomb_slide_01.wav", os.path.join(CLIP_DIR, "sfx_slime_tombstone_slide_01.ogg")),
    ("sfx_slime_tomb_slide_02.wav", os.path.join(CLIP_DIR, "sfx_slime_tombstone_slide_02.ogg")),
    ("sfx_slime_tomb_slide_03.wav", os.path.join(CLIP_DIR, "sfx_slime_tombstone_slide_03.ogg")),
    ("sfx_slime_tomb_slide_04.wav", os.path.join(CLIP_DIR, "sfx_slime_tombstone_slide_04.ogg")),
    ("sfx_slime_tomb_slide_05.wav", os.path.join(CLIP_DIR, "sfx_slime_tombstone_slide_05.ogg")),
    ("sfx_slime_tomb_splat_start.wav", os.path.join(CLIP_DIR, "sfx_slime_tombstone_splat_start.ogg")),
    ("sfx_slime_tomb_death.wav", os.path.join(CLIP_DIR, "sfx_slime_tombstone_death.ogg")),
]


def main():
    os.makedirs(OUT_DIR, exist_ok=True)
    for out_name, src in SOUNDS:
        if not os.path.exists(src):
            print(f"MISSING {src}")
            continue
        dst = os.path.join(OUT_DIR, out_name)
        cmd = ["ffmpeg", "-y", "-loglevel", "error", "-i", src,
               "-ar", "22050", "-ac", "2", "-c:a", "pcm_s16le", dst]
        subprocess.run(cmd, check=True)
        print(f"Converted {out_name}")


if __name__ == "__main__":
    main()
