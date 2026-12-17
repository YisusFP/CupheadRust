import os
import re
import glob
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from unity_extract import SPRITE_DIR, TEX_DIR, build_guid_map

NAMES = [
    "slime_intro_0027", "lg_slime_idle_0003", "slime_shadow_0001", "slime_jump_0004",
    "lg_slime_jump_0004", "slime_tomb_fall_0001", "slime_tomb_smash_0004", "slime_bg_mg_main_ground",
    "slime_bg_bg_forest", "slime_bg_bg_evergreens", "slime_bg_mg_slime_1", "slime_punch_0010",
    "slime_punch_0015", "slime_punch_0017", "slime_punch_0018",
    "lg_slime_punch_0015", "lg_slime_punch_0017", "lg_slime_punch_0018",
    "slime_tomb_smash_0009", "slime_tomb_smash_0010", "slime_tomb_smash_0011",
]


def parse_sprite_asset(path):
    with open(path, "r", encoding="utf-8", errors="ignore") as f:
        txt = f.read()
    tex_m = re.search(r"m_RD:.*?texture:\s*\{[^}]*guid:\s*([0-9a-fA-F]+)", txt, re.S)
    idx_m = re.search(r"m_IndexBuffer:\s*([0-9a-fA-F]+)", txt)
    idx_bytes = bytes.fromhex(idx_m.group(1))
    indices = struct.unpack(f"<{len(idx_bytes)//2}H", idx_bytes)
    vc_m = re.search(r"m_VertexCount:\s*(\d+)", txt)
    vcount = int(vc_m.group(1))
    vd_m = re.search(r"_typelessdata:\s*([0-9a-fA-F]+)", txt)
    vbytes = bytes.fromhex(vd_m.group(1))
    stride = len(vbytes) // vcount
    verts = []
    for i in range(vcount):
        base = i * stride
        vx, vy, _vz, u, v = struct.unpack_from("<fffff", vbytes, base)
        verts.append((vx, vy, u, v))
    return {"guid": tex_m.group(1), "indices": indices, "verts": verts}


def main():
    guid_map = build_guid_map()
    for name in NAMES:
        p = os.path.join(SPRITE_DIR, name + ".asset")
        if not os.path.exists(p):
            print(name, "MISSING")
            continue
        info = parse_sprite_asset(p)
        vxs = [v[0] for v in info["verts"]]
        vys = [v[1] for v in info["verts"]]
        print(f"{name:28s} bbox vx[{min(vxs):8.1f},{max(vxs):8.1f}] vy[{min(vys):8.1f},{max(vys):8.1f}]  size {max(vxs)-min(vxs):6.1f}x{max(vys)-min(vys):6.1f}")


if __name__ == "__main__":
    main()
