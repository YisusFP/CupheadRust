"""Re-empaqueta devil_p1/devil_p3 desde las paginas actuales:
- recorta el borde transparente de cada fotograma (ajusta dw/dh/ox/oy),
- (p3) separa los fotogramas en grupos de carga por fase: 0 comun, 1 cabeza fase 2, 2 manos fase 3, 3 llanto fase 4.
Las paginas de cada grupo son contiguas; el header lleva DEVIL_P3_GROUP_FIRST/COUNT.
Uso: python3 repack_devil_atlas.py REPO [p1|p3] [--dry]"""
import os, re, sys
from PIL import Image
sys.path.insert(0, os.path.dirname(__file__))
from atlas_packer import pack_items_multipage, _try_pack_single_bin

REPO, WHICH = sys.argv[1], sys.argv[2]
DRY = "--dry" in sys.argv
H = os.path.join(REPO, "shared", f"devil_{WHICH}_atlas.h")
ASSETS = os.path.join(REPO, "assets")
ATLAS = int(os.environ.get("ATLAS", "2048"))
PAD = 2

# Grupos de carga: solo vive en memoria lo que se ve y lo que viene (ver devil_assets.cpp).
GROUPS = {
    "p1": [
        ("comun", []),  # Idle, diablillos, llamas del tridente, humo...
        ("intro", ["P1_INTRO_WAIT", "P1_INTRO_WAIT_PUP", "P1_INTRO", "P1_INTRO_PUP", "P1_INTRO_PUPILS"]),
        ("aplauso", ["P1_RAM_START", "P1_RAM_LOOP", "P1_RAM_END", "P1_ARM_START", "P1_ARM_CLAP", "P1_ARM_END"]),
        ("arana", ["P1_SPIDER_START", "P1_SPIDER_LOOP", "P1_SPIDER_END", "P1_SPIDER_FALL", "P1_SPIDER_SPLAT", "P1_SPIDER_UP"]),
        ("dragon", ["P1_DRAGON_START", "P1_DRAGON_LEFT", "P1_DRAGON_RIGHT", "P1_DRAGON_MID_L", "P1_DRAGON_MID_R",
                    "P1_DRAGON_ATK", "P1_DRAGON_END"]),
        ("tridente", ["P1_TRIDENT_START", "P1_TRIDENT_HEAD", "P1_TRIDENT_BODY", "P1_TRIDENT_ATK", "P1_TRIDENT_END"]),
        ("muerte", ["P1_DEATH_START", "P1_DEATH_JUMP", "P1_DEATH_SKIN", "P1_HOLE_FRONT", "P1_HOLE_BACK", "P1_GO_SIGN"]),
        ("retratos", ["MUGSHOT_P1", "MUGSHOT_P3"]),  # pantalla final: siempre cargado
    ],
    "p3": [
        ("comun", []),  # cuello, plataformas, fichas, bombas, hacha, murcielagos, lagrimas...
        ("intro", ["P3_HEAD_INTRO"]),
        ("reposo", ["P3_HEAD_IDLE"]),
        ("bomba_izq", ["P3_HEAD_BOMB_L"]),
        ("bomba_der", ["P3_HEAD_BOMB_R"]),
        ("espiral", ["P3_HEAD_SPIRAL"]),
        ("trans_a", ["P3_HEAD_TRANS_A"]),
        ("manos", ["P3_HEAD_GRIMACE", "P3_HEAD_WHINCE_S", "P3_HEAD_WHINCE", "P3_HEAD_WHINCE_E",
                   "P3_HAND_LOOP", "P3_HAND_REL_START", "P3_HAND_REL_LOOP", "P3_FAT_IDLE", "P3_FAT_ATK",
                   "P3_FAT_DEATH", "P3_FAT_DEATH_LOOP"]),
        ("trans_b", ["P3_HEAD_TRANS_B"]),
        ("llanto", ["P3_HEAD_CRY_START", "P3_HEAD_CRY", "P3_HEAD_TEARS_LYR", "P3_HEAD_DEAD"]),
    ],
}
NG = len(GROUPS[WHICH])

src = open(H, encoding="utf-8").read()
prefix = f"DEVIL_{WHICH.upper()}_"
m_pages = re.search(rf"const int {prefix}ATLAS_PAGES = (\d+);", src)
npages = int(m_pages.group(1))
anim_re = re.compile(r"\{\s*(\d+),\s*(\d+),\s*([\d.]+)f,\s*(\w+)\s*\}, // (\w+)")
frame_re = re.compile(r"\{\s*(\d+),\s*(\d+),\s*(\d+),\s*(\d+),\s*(\d+),\s*(\d+),\s*(\d+),\s*(-?\d+),\s*(-?\d+)\s*\}, // (\S+)")
fa = src.index(f"{prefix}ANIMS[")
anims = anim_re.findall(src[fa:src.index("};", fa)])
ff = src.index(f"{prefix}FRAMES[")
frames = frame_re.findall(src[ff:src.index("};", ff)])
print(f"{WHICH}: {npages} paginas, {len(anims)} anims, {len(frames)} fotogramas")

pages = [Image.open(os.path.join(ASSETS, f"devil_{WHICH}_atlas_{i}.png")).convert("RGBA") for i in range(npages)]

# grupo de cada fotograma
group_of_anim = {}
for g, (_, names) in enumerate(GROUPS[WHICH]):
    for n in names:
        group_of_anim["DEVIL_" + n] = g
frame_groups = {}
anim_group_list = []
for st, n, fps, lp, name in anims:
    g = group_of_anim.get(name, 0)
    anim_group_list.append(g)
    for k in range(int(st), int(st) + int(n)):
        key = frames[k][:5]
        frame_groups.setdefault(key, set()).add(g)

uniq = {}
area_before = area_after = 0
for f in frames:
    key = f[:5]
    if key in uniq:
        continue
    p, x, y, w, h = map(int, key)
    dw, dh, ox, oy = map(int, f[5:9])
    img = pages[p].crop((x, y, x + w, y + h))
    bb = img.getchannel("A").getbbox()
    if bb is None:
        bb = (0, 0, 1, 1)
    l, t, r, b = bb
    sx, sy = dw / w, dh / h
    timg = img.crop(bb)
    gs = frame_groups[key]
    g = next(iter(gs)) if len(gs) == 1 else 0
    uniq[key] = {
        "name": "_".join(key), "img": timg, "w": timg.width, "h": timg.height, "g": g,
        "dw": max(1, round(timg.width * sx)), "dh": max(1, round(timg.height * sy)),
        "ox": ox + round(l * sx), "oy": oy + round(t * sy),
    }
    area_before += w * h
    area_after += timg.width * timg.height
print(f"area unica {area_before/2**20:.1f} -> {area_after/2**20:.1f} Mpx recortada")

order = list(range(NG))
all_pages, first, count = [], [], []
for g in order:
    items = [u for u in uniq.values() if u["g"] == g]
    a = sum(u["w"] * u["h"] for u in items)
    if not items:
        first.append(len(all_pages)); count.append(0); continue
    best = None
    for size in (1024, 2048, 4096):  # paginas grandes empacan mejor los sprites enormes de la cabeza
        if any(u["w"] + 2 * PAD > size or u["h"] + 2 * PAD > size for u in items):
            continue
        for u in items:
            u.pop("page", None)
        gp = pack_items_multipage(items, size, PAD)
        # la ultima pagina: el rectangulo potencia de 2 mas chico donde quepa
        tail = [u for u in items if u["page"] == len(gp) - 1]
        dims = [d for d in (128, 256, 512, 1024, 2048, 4096) if d <= size]
        cands = sorted((w * h, w, h) for w in dims for h in dims if w * h < gp[-1].width * gp[-1].height)
        for _, cw, ch in cands:
            coords = _try_pack_single_bin(sorted(tail, key=lambda u: (max(u["w"], u["h"]), u["w"] * u["h"]), reverse=True), cw, ch, PAD)
            if coords is not None:
                img = Image.new("RGBA", (cw, ch), (0, 0, 0, 0))
                for u, ax, ay in coords:
                    img.paste(u["img"], (ax, ay))
                    u["ax"], u["ay"] = ax, ay
                gp[-1] = img
                break
        nbytes = sum(p.width * p.height * 4 for p in gp)
        if best is None or nbytes < best[0]:
            best = (nbytes, gp, {id(u): (u["page"], u["ax"], u["ay"]) for u in items})
    nbytes, gp, place = best
    for u in items:
        u["page"], u["ax"], u["ay"] = place[id(u)]
    for u in items:
        u["page"] += len(all_pages)
    first.append(len(all_pages)); count.append(len(gp))
    print(f"  grupo {g}: {len(items)} sprites {a/2**20:.1f} Mpx -> {len(gp)} paginas {nbytes/2**20:.0f} MB")
    all_pages += gp
mb = sum(p.width * p.height * 4 for p in all_pages) / 2**20
print(f"total {len(all_pages)} paginas = {mb:.0f} MB (antes {npages * 16} MB)")
if DRY:
    sys.exit(0)

for i, p in enumerate(all_pages):
    p.save(os.path.join(ASSETS, f"devil_{WHICH}_atlas_{i}.png"), optimize=False)
for i in range(len(all_pages), npages):
    stale = os.path.join(ASSETS, f"devil_{WHICH}_atlas_{i}.png")
    if os.path.exists(stale):
        Image.new("RGBA", (1, 1)).save(stale)  # sin permiso de borrar: se deja vacia y fuera del rango

out = src[:ff]
lines = [f"{prefix}FRAMES[{len(frames)}] = {{"]
for f in frames:
    u = uniq[f[:5]]
    lines.append(f"    {{ {u['page']:2d}, {u['ax']:4d}, {u['ay']:4d}, {u['w']:4d}, {u['h']:4d}, {u['dw']:4d}, {u['dh']:4d}, {u['ox']:5d}, {u['oy']:5d} }}, // {f[9]}")
body = "\n".join(lines) + "\n"
end = src.index("};", ff)
new = src[:ff] + body + src[end:]
new = new.replace(m_pages.group(0), f"const int {prefix}ATLAS_PAGES = {len(all_pages)};")
P = f"DEVIL_{WHICH.upper()}_"
names = ", ".join(n for n, _ in GROUPS[WHICH])
extra = (f"// Grupos de carga (tools/repack_devil_atlas.py): {names}\n"
         f"const int {P}GROUP_COUNT_N = {NG};\n"
         f"const int {P}GROUP_FIRST[{NG}] = {{{', '.join(map(str, first))}}};\n"
         f"const int {P}GROUP_COUNT[{NG}] = {{{', '.join(map(str, count))}}};\n"
         f"static const uint8_t {P}ANIM_GROUP[{P}ANIM_COUNT] = {{{', '.join(map(str, anim_group_list))}}};\n")
new = re.sub(r"// Grupos de carga.*?ANIM_GROUP\[[^\n]*\n\n?", "", new, flags=re.S)
k = new.index(f"static const SpriteAnimDef {prefix}ANIMS")
new = new[:k] + extra + "\n" + new[k:]
open(H, "w", encoding="utf-8").write(new)
print("escrito", H)
