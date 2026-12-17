"""Volcado de la escena Unity del nivel Slime: jerarquia, posiciones, sprites y colliders."""
import os
import re

UNITY_ASSETS = r"G:\Codex_Projects\2026-10-05\que\work\cuphead-unity-pruebas\Assets"
SCENE = os.path.join(UNITY_ASSETS, "_CUPHEAD", "Scenes", "Levels", "scene_level_slime.unity")
SPRITE_DIR = os.path.join(UNITY_ASSETS, "Sprite")
SCRIPT_DIR = os.path.join(UNITY_ASSETS, "Scripts", "Assembly-CSharp")


def build_map(folder, suffix, keyword):
    out = {}
    for fname in os.listdir(folder):
        if not fname.endswith(suffix) or keyword not in fname:
            continue
        with open(os.path.join(folder, fname), "r", encoding="utf-8", errors="ignore") as f:
            head = f.read(300)
        m = re.search(r"guid:\s*([0-9a-fA-F]+)", head)
        if m:
            out[m.group(1)] = fname[:-len(suffix)]
    return out


def parse_blocks(path):
    with open(path, "r", encoding="utf-8", errors="ignore") as f:
        txt = f.read()
    blocks = {}
    for m in re.finditer(r"--- !u!(\d+) &(-?\d+)[^\n]*\n(.*?)(?=\n--- !u!|\Z)", txt, re.S):
        cls = int(m.group(1))
        bid = int(m.group(2))
        body = m.group(3)
        fields = {}
        for line in body.split("\n"):
            fm = re.match(r"^  ([A-Za-z_0-9]+):\s*(.*)$", line)
            if fm:
                fields[fm.group(1)] = fm.group(2).strip()
            cl = re.match(r"^  - ([A-Za-z_0-9]+):\s*(.*)$", line)
            if cl:
                fields.setdefault("_list_" + cl.group(1), []).append(cl.group(2).strip())
        fields["_body"] = body
        blocks[bid] = {"class": cls, "fields": fields}
    return blocks


def vec(field):
    m = re.match(r"\{x:\s*([-\d.eE]+),\s*y:\s*([-\d.eE]+)", field or "")
    return (float(m.group(1)), float(m.group(2))) if m else (0.0, 0.0)


def ref(field):
    m = re.match(r"\{fileID:\s*(-?\d+)", field or "")
    return int(m.group(1)) if m else 0



def main():
    blocks = parse_blocks(SCENE)
    sprite_guids = build_map(SPRITE_DIR, ".asset.meta", "slime")
    script_guids = {}
    for fname in os.listdir(SCRIPT_DIR):
        if not fname.endswith(".cs.meta"):
            continue
        with open(os.path.join(SCRIPT_DIR, fname), "r", encoding="utf-8", errors="ignore") as f:
            head = f.read(300)
        m = re.search(r"guid:\s*([0-9a-fA-F]+)", head)
        if m:
            script_guids[m.group(1)] = fname[:-8]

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
        body = f["_body"]
        cm = re.search(r"m_Children:\n(.*?)(?=\n  [A-Za-z_]|\Z)", body, re.S)
        children = [int(x) for x in re.findall(r"fileID:\s*(-?\d+)", cm.group(1))] if cm else []
        transforms[bid] = {
            "go": ref(f.get("m_GameObject", "")),
            "pos": vec(f.get("m_LocalPosition", "")),
            "scale": vec(f.get("m_LocalScale", "")),
            "father": ref(f.get("m_Father", "")),
            "children": [c for c in children if c > 0],
        }
    tr_of_go = {t["go"]: bid for bid, t in transforms.items() if t["go"]}

    def world_pos(go_id):
        tx = tr_of_go.get(go_id)
        if tx is None:
            return (0.0, 0.0)
        x, y = transforms[tx]["pos"]
        father = transforms[tx]["father"]
        while father and father in transforms:
            f = transforms[father]
            x += f["pos"][0]
            y += f["pos"][1]
            father = f["father"]
        return (x, y)

    def describe(go_id, depth=0, lines=None):
        pad = "  " * depth
        name = go_name.get(go_id, "?")
        wx, wy = world_pos(go_id)
        info = f"{pad}{name} world=({wx:.1f},{wy:.1f})"
        for c in go_components.get(go_id, []):
            b = blocks.get(c)
            if not b:
                continue
            f = b["fields"]
            if b["class"] == 212:
                gm = re.search(r"guid:\s*([0-9a-fA-F]+)", f.get("m_Sprite", ""))
                sname = sprite_guids.get(gm.group(1), "?") if gm else "<none>"
                info += f" | sprite={sname} order={f.get('m_SortingOrder', '0')} flipX={f.get('m_FlipX', '0')}"
            elif b["class"] == 58:
                info += f" | circle off={f.get('m_Offset', '')} r={f.get('m_Radius', '')} en={f.get('m_Enabled', '')}"
            elif b["class"] == 61:
                info += f" | box off={f.get('m_Offset', '')} size={f.get('m_Size', '')}"
            elif b["class"] == 114:
                sm = re.search(r"guid:\s*([0-9a-fA-F]+)", f.get("m_Script", ""))
                info += f" | script={script_guids.get(sm.group(1), '?') if sm else '?'}"
        lines.append(info)
        tx = tr_of_go.get(go_id)
        if tx:
            for ch in transforms[tx]["children"]:
                cgo = transforms.get(ch, {}).get("go")
                if cgo:
                    describe(cgo, depth + 1, lines)

    lines = []
    roots = ["Level", "BG", "MG", "FG", "Slime", "BigSlime", "Tombstone", "Dirt", "Dust", "Dust2",
             "ArmCollider", "EyeMaxPosition", "Front"]
    for go_id, name in sorted(go_name.items()):
        if name in roots or name.startswith("slime_bg_"):
            describe(go_id, 0, lines)
    out = os.path.join(os.path.dirname(os.path.abspath(__file__)), "slime_scene.txt")
    with open(out, "w", encoding="utf-8") as f:
        f.write("\n".join(lines))
    print("Wrote", out)


if __name__ == "__main__":
    main()
