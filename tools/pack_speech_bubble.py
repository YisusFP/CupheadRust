"""Extrae sfx_shop_item_drop.wav y los 3 sprites de SpeechBubble.prefab (box, tail, arrow)."""
import os
import subprocess
from PIL import Image

ASSETS_IN = r"G:\Codex_Projects\2026-10-05\que\work\cuphead-unity-pruebas\Assets"
from pathlib import Path
REPO_ROOT = str(Path(__file__).resolve().parents[0])

SRC_AUDIO = os.path.join(ASSETS_IN, "AudioClip", "sfx_pirate_pirate_foot.ogg")
DST_AUDIO = os.path.join(REPO_ROOT, "assets", "audio", "sfx_shop_item_drop.wav")

SRC_TEX = os.path.join(ASSETS_IN, "Texture2D", "sactx-1024x1024-BC7-Speech_Bubble-0c5aa77b.png")
OUT_MAP_UI = os.path.join(REPO_ROOT, "assets", "map_ui")

# Rects de Unity (origen abajo-izquierda): (x, y, width, height)
SPEECH_RECTS = {
    "speech_bubble_box.png": (0, 0, 681, 420),
    "speech_bubble_tail.png": (934, 405, 78, 63),
    "speech_bubble_arrow.png": (164, 528, 40, 33),
}


def main():
    os.makedirs(os.path.dirname(DST_AUDIO), exist_ok=True)
    os.makedirs(OUT_MAP_UI, exist_ok=True)

    subprocess.run(
        [
            "ffmpeg",
            "-y",
            "-loglevel",
            "error",
            "-i",
            SRC_AUDIO,
            "-ar",
            "22050",
            "-ac",
            "2",
            "-c:a",
            "pcm_s16le",
            DST_AUDIO,
        ],
        check=True,
    )
    print(f"OK audio: {DST_AUDIO} ({os.path.getsize(DST_AUDIO)} B)")

    tex = Image.open(SRC_TEX).convert("RGBA")
    for fname, (rx, ry, rw, rh) in SPEECH_RECTS.items():
        y0 = tex.height - (ry + rh)
        crop = tex.crop((rx, y0, rx + rw, y0 + rh))
        dst = os.path.join(OUT_MAP_UI, fname)
        crop.save(dst)
        print(f"OK sprite: {dst} ({crop.size[0]}x{crop.size[1]})")


if __name__ == "__main__":
    main()
