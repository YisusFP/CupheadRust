"""Imprime los campos serializados de los componentes FlyingBlimpLevel* de la escena, resolviendo
referencias (fileID) a nombre y posicion de mundo. Uso: python3 dump_blimp_fields.py
"""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import dump_blimp_scene as d

blocks = d.parse_blocks(d.SCENE)

go_name, go_components = {}, {}
for bid, b in blocks.items():
    if b["class"] == 1:
        f = b["fields"]
        go_name[bid] = f.get("m_Name", "?")
        go_components[bid] = [int(x) for x in re.findall(r"component:\s*\{fileID:\s*(-?\d+)", f["_body"])]
transforms = {}
for bid, b in blocks.items():
    if b["class"] != 4:
        continue
    f = b["fields"]
    transforms[bid] = {"go": d.ref(f.get("m_GameObject", "")), "pos": d.vec(f.get("m_LocalPosition", "")),
                       "father": d.ref(f.get("m_Father", ""))}
tr_of_go = {t["go"]: bid for bid, t in transforms.items() if t["go"]}
comp_go = {}
for go, comps in go_components.items():
    for c in comps:
        comp_go[c] = go


def world_pos(go_id):
    tx = tr_of_go.get(go_id)
    if tx is None:
        return None
    x, y = transforms[tx]["pos"]
    fa = transforms[tx]["father"]
    while fa and fa in transforms:
        x += transforms[fa]["pos"][0]
        y += transforms[fa]["pos"][1]
        fa = transforms[fa]["father"]
    return (x, y)


script_guids = {}
for fname in os.listdir(d.SCRIPT_DIR):
    if not fname.endswith(".cs.meta"):
        continue
    with open(os.path.join(d.SCRIPT_DIR, fname), "r", encoding="utf-8", errors="ignore") as f:
        m = re.search(r"guid:\s*([0-9a-fA-F]+)", f.read(300))
    if m:
        script_guids[m.group(1)] = fname[:-8]

for bid, b in blocks.items():
    if b["class"] != 114:
        continue
    sm = re.search(r"guid:\s*([0-9a-fA-F]+)", b["fields"].get("m_Script", ""))
    sname = script_guids.get(sm.group(1)) if sm else None
    if not sname or not sname.startswith("FlyingBlimpLevel"):
        continue
    go = comp_go.get(bid)
    print(f"== {sname} en {go_name.get(go)} world={world_pos(go)}")
    for line in b["fields"]["_body"].split("\n")[3:]:
        m = re.match(r"^  ([A-Za-z_0-9]+):\s*(.*)$", line)
        if not m:
            continue
        name, val = m.group(1), m.group(2)
        if name in ("m_ObjectHideFlags", "m_CorrespondingSourceObject", "m_PrefabInstance", "m_PrefabAsset",
                    "m_GameObject", "m_Enabled", "m_EditorHideFlags", "m_Script", "m_Name", "m_EditorClassIdentifier"):
            continue
        fm = re.search(r"fileID:\s*(-?\d+)", val)
        if fm and int(fm.group(1)) > 0:
            tid = int(fm.group(1))
            tgo = comp_go.get(tid, tid if tid in go_name else None)
            if tgo is None and tid in transforms:
                tgo = transforms[tid]["go"]
            print(f"   {name} = {go_name.get(tgo, tid)} world={world_pos(tgo)}")
        elif val.strip() and not val.strip().startswith("{"):
            print(f"   {name} = {val}")
    print()
