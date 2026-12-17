"""Resuelve la cadena de padres de un Transform de la escena y su posicion de mundo.

Uso: python3 scene_chain.py <fileID> [otro ...]
"""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import dump_blimp_scene as d

blocks = d.parse_blocks(d.SCENE)
go_name = {bid: b["fields"].get("m_Name", "?") for bid, b in blocks.items() if b["class"] == 1}
tr = {}
for bid, b in blocks.items():
    if b["class"] != 4:
        continue
    f = b["fields"]
    tr[bid] = {
        "go": d.ref(f.get("m_GameObject", "")),
        "pos": d.vec(f.get("m_LocalPosition", "")),
        "z": re.search(r"z:\s*([-\d.eE]+)", f.get("m_LocalPosition", "")),
        "father": d.ref(f.get("m_Father", "")),
    }
for arg in sys.argv[1:]:
    cur = int(arg)
    acc = [0.0, 0.0]
    chain = []
    while cur and cur in tr:
        t = tr[cur]
        acc[0] += t["pos"][0]
        acc[1] += t["pos"][1]
        chain.append(f"{go_name.get(t['go'], '?')}({t['pos'][0]:.1f},{t['pos'][1]:.1f})")
        cur = t["father"]
    print(arg, "world=", tuple(round(v, 1) for v in acc))
    print("   ", " <- ".join(chain))
