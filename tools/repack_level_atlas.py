"""Re-empaqueta blimp_atlas o flower_atlas en grupos por fase y genera .qoi + metadata de grupos en el header.
Uso: python repack_level_atlas.py REPO [blimp|flower] [--dry]"""
import os
import re
import shutil
import subprocess
import sys
from PIL import Image

sys.path.insert(0, os.path.dirname(__file__))
from atlas_packer import pack_items_multipage, _try_pack_single_bin

REPO = sys.argv[1]
WHICH = sys.argv[2]
DRY = "--dry" in sys.argv
PAD = 2
ATLAS = 2048

ASSETS = os.path.join(REPO, "assets")
H = os.path.join(REPO, "shared", f"{WHICH}_atlas.h")
from pathlib import Path
BACKUP = str(Path(__file__).resolve().parents[0].parents[1] / "Principal" / "_respaldo_2026-11-30")
PNG2QOI = os.path.join(os.path.dirname(__file__), "png2qoi.exe")


def blimp_group(name: str) -> int:
    # 0=common, 1=lady, 2=taurus, 3=gemini, 4=sagittarius, 5=moon
    if name.startswith(("BL_14_", "BL_15_", "BC_3_")):
        return 2
    if name.startswith(("BL_16_", "BL_25_", "BL_26_", "BL_L3_", "BC_2_", "BG_", "BGJ_")):
        return 3
    if name.startswith(("BL_21_", "BL_22_", "BL_23_", "BL_24_", "BL_L2_", "BC_1_", "BGS_", "BAR_")):
        return 4
    if name.startswith(("BM_", "BUA_", "BUB_", "BSA_", "BSB_", "BSC_", "BDX_", "BSX_", "BFX_")) or "_NIGHT" in name:
        return 5
    if name.startswith(("BL_", "BC_0_")):
        return 1
    return 0


def flower_group(name: str) -> int:
    # 0=common, 1=phase1, 2=phase2
    if any(k in name for k in ("TRANSITIONINTOPHASE2", "PHASETWO", "POLLEN", "VINE_", "MAINVINE", "EXPLO_3")):
        return 2
    if any(k in name for k in (
        "TOPLASER", "BOTTOMLASER", "POTHANDS", "GATTLING", "PHASEONEDEATH",
        "BOOM_", "BUL_", "CHOMP_", "CLOUD_", "MINI_", "MBUL_", "SEED_", "VENUS_",
        "EXPLO_1", "EXPLO_2", "FL_X_HAND_", "FL_X_GAT_FX", "FL_X_POD_FX",
        "FL_X_PETAL_", "FL_X_LEAF_", "FL_X_SPROUT_", "FL_X_CHOMP_", "FL_X_MINI_",
        "FL_X_MBUL_", "FL_X_BOOM_"
    )):
        return 1
    return 0


CFG = {
    "blimp": {
        "prefix": "BLIMP_",
        "names": ["common", "lady", "taurus", "gemini", "sagittarius", "moon"],
        "fn": blimp_group,
    },
    "flower": {
        "prefix": "FLOWER_",
        "names": ["common", "phase1", "phase2"],
        "fn": flower_group,
    },
}


def main():
    cfg = CFG[WHICH]
    prefix = cfg["prefix"]
    gnames = cfg["names"]
    ng = len(gnames)
    gfn = cfg["fn"]

    src = open(H, encoding="utf-8").read()
    m_pages = re.search(rf"const int {prefix}ATLAS_PAGES = (\d+);", src)
    npages = int(m_pages.group(1))
    anim_re = re.compile(r"\{\s*(\d+),\s*(\d+),\s*([\d.]+)f,\s*(\w+)\s*\}, // (\w+)")
    frame_re = re.compile(r"\{\s*(\d+),\s*(\d+),\s*(\d+),\s*(\d+),\s*(\d+),\s*(-?\d+),\s*(-?\d+)\s*\}, // (\S+)")
    fa = src.index(f"{prefix}ANIMS[")
    anims = anim_re.findall(src[fa:src.index("};", fa)])
    ff = src.index(f"{prefix}FRAMES[")
    frames = frame_re.findall(src[ff:src.index("};", ff)])
    print(f"{WHICH}: {npages} paginas, {len(anims)} anims, {len(frames)} frames")

    pages = [Image.open(os.path.join(ASSETS, f"{WHICH}_atlas_{i}.png")).convert("RGBA") for i in range(npages)]

    frame_groups = {}
    anim_group_list = []
    for st, cnt, _, _, name in anims:
        g = gfn(name)
        anim_group_list.append(g)
        for k in range(int(st), int(st) + int(cnt)):
            key = frames[k][:5]
            frame_groups.setdefault(key, set()).add(g)

    uniq = {}
    for f in frames:
        key = f[:5]
        if key in uniq:
            continue
        p, x, y, w, h = map(int, key)
        ox, oy = int(f[5]), int(f[6])
        crop = pages[p].crop((x, y, x + w, y + h))
        gs = frame_groups[key]
        g = next(iter(gs)) if len(gs) == 1 else 0
        uniq[key] = {"name": "_".join(key), "img": crop, "w": w, "h": h, "ox": ox, "oy": oy, "g": g}

    all_pages, first, count = [], [], []
    for g in range(ng):
        items = [u for u in uniq.values() if u["g"] == g]
        if not items:
            first.append(len(all_pages))
            count.append(0)
            continue
        for u in items:
            u.pop("page", None)
        gp = pack_items_multipage(items, ATLAS, PAD)
        tail = [u for u in items if u["page"] == len(gp) - 1]
        dims = [d for d in (128, 256, 512, 1024, 2048) if d <= ATLAS]
        cands = sorted((w * h, w, h) for w in dims for h in dims if w * h < gp[-1].width * gp[-1].height)
        for _, cw, ch in cands:
            coords = _try_pack_single_bin(
                sorted(tail, key=lambda u: (max(u["w"], u["h"]), u["w"] * u["h"]), reverse=True),
                cw, ch, PAD,
            )
            if coords is not None:
                img = Image.new("RGBA", (cw, ch), (0, 0, 0, 0))
                for u, ax, ay in coords:
                    img.paste(u["img"], (ax, ay))
                    u["ax"], u["ay"] = ax, ay
                gp[-1] = img
                break
        for u in items:
            u["page"] += len(all_pages)
        first.append(len(all_pages))
        count.append(len(gp))
        nbytes = sum(p.width * p.height * 4 for p in gp)
        print(f"  grupo {g} ({gnames[g]}): {len(items)} sprites -> {len(gp)} paginas ({nbytes / 2**20:.1f} MB)")
        all_pages += gp

    total_mb = sum(p.width * p.height * 4 for p in all_pages) / 2**20
    print(f"total: {len(all_pages)} paginas = {total_mb:.1f} MB (antes {npages} paginas)")
    if DRY:
        return

    # Guardar PNG temporales, convertir a QOI y mover PNGs viejos a backup
    bak_dir = os.path.join(BACKUP, f"_{WHICH}_png_bak")
    os.makedirs(bak_dir, exist_ok=True)
    for i in range(npages):
        old_p = os.path.join(ASSETS, f"{WHICH}_atlas_{i}.png")
        if os.path.exists(old_p):
            shutil.move(old_p, os.path.join(bak_dir, f"{WHICH}_atlas_{i}.png"))

    tmp_pngs = []
    for i, p in enumerate(all_pages):
        tp = os.path.join(ASSETS, f"{WHICH}_atlas_{i}.png")
        p.save(tp, optimize=False)
        tmp_pngs.append(tp)

    res = subprocess.run([PNG2QOI] + tmp_pngs, capture_output=True, text=True)
    if res.returncode != 0:
        print(res.stdout)
        print(res.stderr)
        sys.exit(res.returncode)
    for tp in tmp_pngs:
        os.remove(tp)

    lines = [f"{prefix}FRAMES[{len(frames)}] = {{"]
    for f in frames:
        u = uniq[f[:5]]
        lines.append(
            f"    {{ {u['page']:2d}, {u['ax']:4d}, {u['ay']:4d}, {u['w']:4d}, {u['h']:4d}, {u['ox']:5d}, {u['oy']:5d} }}, // {f[7]}"
        )
    body = "\n".join(lines) + "\n"
    end = src.index("};", ff)
    new = src[:ff] + body + src[end:]
    new = new.replace(m_pages.group(0), f"const int {prefix}ATLAS_PAGES = {len(all_pages)};")
    extra = (
        f"// Grupos de carga (tools/repack_level_atlas.py): {', '.join(gnames)}\n"
        f"const int {prefix}GROUP_COUNT_N = {ng};\n"
        f"const int {prefix}GROUP_FIRST[{ng}] = {{{', '.join(map(str, first))}}};\n"
        f"const int {prefix}GROUP_COUNT[{ng}] = {{{', '.join(map(str, count))}}};\n"
        f"static const uint8_t {prefix}ANIM_GROUP[{prefix}ANIM_COUNT] = {{{', '.join(map(str, anim_group_list))}}};\n"
    )
    new = re.sub(r"// Grupos de carga.*?ANIM_GROUP\[[^\n]*\n\n?", "", new, flags=re.S)
    k = new.index(f"static const SpriteAnimDef {prefix}ANIMS")
    new = new[:k] + extra + "\n" + new[k:]
    open(H, "w", encoding="utf-8").write(new)
    print("escrito", H)


if __name__ == "__main__":
    main()
