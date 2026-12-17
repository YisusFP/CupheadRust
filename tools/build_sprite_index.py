"""Indice completo guid -> nombre de Sprite del export de AssetRipper (todas las islas).

Lee los ~173k .asset.meta de Assets/Sprite una sola vez y guarda tools/cache/sprite_guid.json.
Los empaquetadores (pack_*_atlas.py) lo usan para pasar de los guid de los .anim a nombres de
sprite sin filtrar por palabras clave (asi no se pierden sprites como orb_* o los del avion).

Uso: python3 build_sprite_index.py [--budget SEGUNDOS]
     (ASSETS=<.../ExportedProject/Assets> para otro export). Si se corta, vuelve a correrlo:
     sigue desde donde se quedo.
"""
import json
import os
import re
import sys
import time
from concurrent.futures import ThreadPoolExecutor

ASSETS = os.environ.get("ASSETS", r"C:\Users\alons\Downloads\cuphead-unity-recuperado\ExportedProject\Assets")
SPRITE_DIR = os.path.join(ASSETS, "Sprite")
CACHE_DIR = os.path.join(os.path.dirname(os.path.abspath(__file__)), "cache")
OUT = os.path.join(CACHE_DIR, "sprite_guid.json")
PROGRESS = os.path.join(CACHE_DIR, "sprite_guid.progress")
GUID = re.compile(rb"guid:\s*([0-9a-fA-F]+)")


def read_guid(name):
    with open(os.path.join(SPRITE_DIR, name), "rb") as f:
        m = GUID.search(f.read(160))
    return name, m.group(1).decode().lower() if m else None


def main():
    budget = float(sys.argv[sys.argv.index("--budget") + 1]) if "--budget" in sys.argv else 0.0
    t0 = time.time()
    os.makedirs(CACHE_DIR, exist_ok=True)
    names = sorted(n for n in os.listdir(SPRITE_DIR) if n.endswith(".asset.meta"))
    out = json.load(open(OUT)) if os.path.exists(OUT) else {}
    pos = int(open(PROGRESS).read()) if os.path.exists(PROGRESS) else 0
    if pos == 0 and out and len(out) >= len(names) * 0.99:
        print("indice ya completo:", len(out), "sprites")
        return
    with ThreadPoolExecutor(16) as ex:
        while pos < len(names):
            chunk = names[pos : pos + 2000]
            for name, guid in ex.map(read_guid, chunk):
                if guid:
                    out[guid] = name[: -len(".asset.meta")]
            pos += len(chunk)
            print(f"  {pos}/{len(names)}", flush=True)
            if budget and time.time() - t0 > budget:
                break
    json.dump(out, open(OUT, "w"))
    if pos >= len(names):
        if os.path.exists(PROGRESS):
            os.remove(PROGRESS)
        print("listo:", len(out), "sprites en", OUT)
    else:
        open(PROGRESS, "w").write(str(pos))
        print("cortado por tiempo; vuelve a correrlo para seguir")


if __name__ == "__main__":
    main()
