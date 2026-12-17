"""Indice guid -> nombre de Sprite, limitado a los assets de Hilda Berg y del avion.

Lee solo los .asset.meta cuyo nombre contiene alguna de las palabras clave (asi no recorre
las 346k entradas del proyecto). Uso: python3 blimp_guid_cache.py
"""
import json
import os
import re
import sys

SPRITE_DIR = r"G:\Codex_Projects\2026-10-05\que\work\cuphead-unity-pruebas\Assets\Sprite"
CACHE = os.path.join(os.path.expanduser("~"), ".blimp_guid_name.json")
KEYS = [
    "blimp", "moon", "ufo", "star", "cloud", "arrow", "gemini", "tornado", "sparkle", "trail",
    "constellation", "constell", "taurus", "sagit", "sagg", "dim", "sky", "hills", "mist", "night",
    "shoot", "bullet", "laser", "beam", "piece", "catherine", "gear", "plane", "cuphead", "dust",
    "explo", "smoke", "pink", "wind", "wheel",
]


def main():
    names = {}
    files = os.listdir(SPRITE_DIR)
    todo = [f for f in files if f.endswith(".asset.meta") and any(k in f.lower() for k in KEYS)]
    print("candidatos:", len(todo), "de", len(files), flush=True)
    for i, f in enumerate(todo):
        try:
            with open(os.path.join(SPRITE_DIR, f), "r", encoding="utf-8", errors="ignore") as fh:
                m = re.search(r"guid:\s*([0-9a-fA-F]+)", fh.read(200))
        except OSError:
            continue
        if m:
            names[m.group(1)] = f[: -len(".asset.meta")]
        if i % 20000 == 0:
            print(" ", i, flush=True)
    prev = {}
    if os.path.exists(CACHE):
        prev = json.load(open(CACHE))
    prev.update(names)
    json.dump(prev, open(CACHE, "w"))
    print("guardados:", len(names), "total cache:", len(prev), flush=True)
    if len(sys.argv) > 1:
        pat = sys.argv[1].lower()
        hits = sorted({v for v in prev.values() if pat in v.lower()})
        print("coincidencias:", len(hits))
        for h in hits[:200]:
            print(" ", h)


if __name__ == "__main__":
    main()
