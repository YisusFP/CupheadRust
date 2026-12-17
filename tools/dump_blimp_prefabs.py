"""Volcado de prefabs de Hilda Berg: jerarquia, posiciones locales, sprites, colliders y scripts.

Uso: python3 dump_blimp_prefabs.py [salida.txt]
"""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import dump_blimp_scene as d

OBJ_DIR = os.path.join(d.UNITY_ASSETS, "GameObject")
PREFABS = [
    "FlyingBlimp_EnemyA", "FlyingBlimp_EnemyB", "FlyingBlimp_EnemyProjectile", "FlyingBlimp_EnemyEffect",
    "FlyingBlimp_ShootProjectile", "FlyingBlimp_Tornado", "FlyingBlimp_GeminiShoot", "FlyingBlimp_GeminiProjectile",
    "FlyingBlimp_Gemini_SmallFX", "FlyingBlimp_Star_A", "FlyingBlimp_Star_B", "FlyingBlimp_Star_C",
    "FlyingBlimp_Star_Pink", "FlyingBlimp_StarFX", "FlyingBlimp_Sagittarius_Arrow", "FlyingBlimp_Sagittarius_Main_Arrow",
    "FlyingBlimp_UFO_A", "FlyingBlimp_UFO_B", "FlyingBlimp_Trail", "FlyingBlimp_DashExplode",
    "FlyingBlimp_CloudExplosion", "FlyingBlimp_Smoke_Trail_FX",
]


def dump(path, lines):
    blocks = d.parse_blocks(path)
    sprites = d.build_map(d.SPRITE_DIR, ".asset.meta", "blimp")
    sprites.update(d.build_map(d.SPRITE_DIR, ".asset.meta", "moon"))
    sprites.update(d.build_map(d.SPRITE_DIR, ".asset.meta", "ufo"))
    sprites.update(d.build_map(d.SPRITE_DIR, ".asset.meta", "star"))
    sprites.update(d.build_map(d.SPRITE_DIR, ".asset.meta", "sagittarius"))
    scripts = {}
    for fname in os.listdir(d.SCRIPT_DIR):
        if not fname.endswith(".cs.meta"):
            continue
        with open(os.path.join(d.SCRIPT_DIR, fname), "r", encoding="utf-8", errors="ignore") as f:
            m = re.search(r"guid:\s*([0-9a-fA-F]+)", f.read(300))
        if m:
            scripts[m.group(1)] = fname[:-8]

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
        cm = re.search(r"m_Children:\n(.*?)(?=\n  [A-Za-z_]|\Z)", f["_body"], re.S)
        transforms[bid] = {"go": d.ref(f.get("m_GameObject", "")), "pos": d.vec(f.get("m_LocalPosition", "")),
                           "scale": d.vec(f.get("m_LocalScale", "")),
                           "father": d.ref(f.get("m_Father", "")),
                           "children": [int(x) for x in re.findall(r"fileID:\s*(-?\d+)", cm.group(1)) if int(x) > 0] if cm else []}
    tr_of_go = {t["go"]: bid for bid, t in transforms.items() if t["go"]}

    def walk(go, depth):
        tx = tr_of_go.get(go)
        pos = transforms[tx]["pos"] if tx else (0, 0)
        scale = transforms[tx]["scale"] if tx else (1, 1)
        info = f"{'  ' * depth}{go_name.get(go, '?')} pos=({pos[0]:.1f},{pos[1]:.1f}) scale=({scale[0]:.2f},{scale[1]:.2f})"
        for c in go_components.get(go, []):
            b = blocks.get(c)
            if not b:
                continue
            f = b["fields"]
            if b["class"] == 212:
                gm = re.search(r"guid:\s*([0-9a-fA-F]+)", f.get("m_Sprite", ""))
                info += f" | sprite={sprites.get(gm.group(1), '?') if gm else '-'} order={f.get('m_SortingOrder', '0')}"
            elif b["class"] == 58:
                info += f" | circle off={f.get('m_Offset', '')} r={f.get('m_Radius', '')} en={f.get('m_Enabled', '')}"
            elif b["class"] == 61:
                info += f" | box off={f.get('m_Offset', '')} size={f.get('m_Size', '')} en={f.get('m_Enabled', '')}"
            elif b["class"] == 114:
                sm = re.search(r"guid:\s*([0-9a-fA-F]+)", f.get("m_Script", ""))
                info += f" | script={scripts.get(sm.group(1), '?') if sm else '?'}"
        lines.append(info)
        if tx:
            for ch in transforms[tx]["children"]:
                cgo = transforms.get(ch, {}).get("go")
                if cgo:
                    walk(cgo, depth + 1)

    roots = [go for go, n in go_name.items() if n in PREFABS]
    for go in roots:
        walk(go, 0)
    lines.append("")


def main():
    out = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(os.path.abspath(__file__)), "blimp_prefabs.txt")
    lines = []
    for name in PREFABS:
        path = os.path.join(OBJ_DIR, name + ".prefab")
        if not os.path.exists(path):
            lines.append("FALTA " + name)
            continue
        lines.append("# " + name)
        dump(path, lines)
    with open(out, "w", encoding="utf-8") as f:
        f.write("\n".join(lines))
    print("Wrote", out, len(lines))


if __name__ == "__main__":
    main()
