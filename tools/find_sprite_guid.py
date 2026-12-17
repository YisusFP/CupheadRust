"""Busca nombres de sprites por guid filtrando metadatos por palabra clave."""
import os
import re
import sys

SPRITE_DIR = r"G:\Codex_Projects\2026-10-05\que\work\cuphead-unity-pruebas\Assets\Sprite"

targets = [g.lower() for g in sys.argv[1:]]
keywords = ("light", "ray", "sun", "god")
found = {}
for fname in os.listdir(SPRITE_DIR):
    if not fname.endswith(".asset.meta"):
        continue
    low = fname.lower()
    if not any(k in low for k in keywords):
        continue
    with open(os.path.join(SPRITE_DIR, fname), "r", encoding="utf-8", errors="ignore") as f:
        head = f.read(200)
    m = re.search(r"guid:\s*([0-9a-fA-F]+)", head)
    if m and m.group(1).lower() in targets:
        found[m.group(1).lower()] = fname[: -len(".asset.meta")]
for t in targets:
    print(f"{t} -> {found.get(t, 'NOT FOUND')}")
