"""Cache guid de Sprite -> nombre de asset (una sola vez) y lista de nombres que interesan.

Uso: python3 sprite_guid_cache.py [patron]
Escribe ~/.sprite_guid_name.json y muestra hasta 200 nombres cuyo asset contenga el patron.
"""
import json
import os
import re
import sys

SPRITE_DIR = r"G:\Codex_Projects\2026-10-05\que\work\cuphead-unity-pruebas\Assets\Sprite"
CACHE = os.path.join(os.path.expanduser("~"), ".sprite_guid_name.json")


def main():
    pat = sys.argv[1].lower() if len(sys.argv) > 1 else None
    if os.path.exists(CACHE):
        names = json.load(open(CACHE))
        print("cache:", len(names), "guids")
    else:
        names = {}
        for f in os.listdir(SPRITE_DIR):
            if not f.endswith(".asset.meta"):
                continue
            try:
                with open(os.path.join(SPRITE_DIR, f), "r", encoding="utf-8", errors="ignore") as fh:
                    m = re.search(r"guid:\s*([0-9a-fA-F]+)", fh.read(200))
            except OSError:
                continue
            if m:
                names[m.group(1)] = f[: -len(".asset.meta")]
        json.dump(names, open(CACHE, "w"))
        print("escaneados:", len(names), "guids")
    if pat:
        hits = sorted({v for v in names.values() if pat in v.lower()})
        print("coincidencias:", len(hits))
        for h in hits[:200]:
            print(" ", h)


if __name__ == "__main__":
    main()
