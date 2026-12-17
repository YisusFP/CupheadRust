"""Lista los sprites (nombres) que usa un clip .anim, usando el cache ~/.blimp_guid_name.json.

Uso: python3 anim_sprites.py <clip> [otro clip ...]
"""
import json
import os
import re
import sys

ASSETS = r"G:\Codex_Projects\2026-10-05\que\work\cuphead-unity-pruebas\Assets"
CACHE = os.path.join(os.path.expanduser("~"), ".blimp_guid_name.json")


def main():
    names = json.load(open(CACHE))
    for clip in sys.argv[1:]:
        path = os.path.join(ASSETS, "AnimationClip", clip + ".anim")
        txt = open(path, encoding="utf-8", errors="ignore").read()
        guids = []
        for g in re.findall(r"guid:\s*([0-9a-f]+)", txt):
            if g not in guids:
                guids.append(g)
        missing = [g for g in guids if g not in names]
        print(clip, "->", [names.get(g, "?" + g) for g in guids], "faltan", len(missing))


if __name__ == "__main__":
    main()
