"""Agrega un clip que falta a devil_p1_atlas/devil_p3_atlas sacando los sprites del juego instalado
(Cuphead_Data: bundles de StreamingAssets/AssetBundles) con UnityPy. Los sprites van a resolucion original.
Muestrea la curva m_Sprite de `path` a 24 fps (con holds), agrega una pagina PNG nueva y una animacion
al final del enum (no cambia los indices existentes). Despues hay que correr repack_devil_atlas.py y png2qoi.
Uso: python3 add_devil_clip.py REPO p1 ANIM_NAME clip.anim PATH BUNDLE [--loop]"""
import os, re, sys, json
import UnityPy
from PIL import Image
sys.path.insert(0, os.path.dirname(__file__))
from atlas_packer import pack_items_multipage

REPO, WHICH, ANIM, CLIP, PATH, BUNDLE = sys.argv[1:7]
LOOP = "--loop" in sys.argv
HOME = os.environ["HOME"]
CLIPS = HOME + "/mnt/cuphead-unity-recuperado/ExportedProject/Assets/AnimationClip"
GAME = HOME + "/mnt/Cuphead_Data/StreamingAssets/AssetBundles/"
H = os.path.join(REPO, "shared", f"devil_{WHICH}_atlas.h")
P = f"DEVIL_{WHICH.upper()}_"
guid_map = json.load(open("/tmp/w/devil_map.json"))

c = open(os.path.join(CLIPS, CLIP), encoding="utf-8", errors="ignore").read()
pp = c[c.index("m_PPtrCurves"):c.index("m_SampleRate")]
keys = None
for cur in re.split(r"\n  - curve:", pp)[1:]:
    if re.search(r"path:[ \t]*([^\n]*)", cur).group(1) == PATH:
        keys = [(float(t), guid_map.get(g)) for t, _, g in re.findall(r"time: ([\d.e-]+)\n\s*value: \{fileID: (-?\d+)(?:, guid: (\w+))?", cur)]
stop = float(re.search(r"m_StopTime:\s*([\d.]+)", c).group(1))
n = max(1, round(stop * 24))
frames = []
for k in range(n):
    t = k / 24 + 1e-6
    cur = None
    for kt, name in keys:
        if kt <= t:
            cur = name
    frames.append(cur or keys[0][1])
print(ANIM, len(frames), "fotogramas,", len(set(frames)), "sprites")

env = UnityPy.load(GAME + BUNDLE)
atlas = [o.read() for o in env.objects if o.type.name == "SpriteAtlas"][0]
rd = {(k[0].data_0_, k[0].data_1_, k[0].data_2_, k[0].data_3_, k[1]): v for k, v in atlas.m_RenderDataMap}
want = set(frames)
items = {}
for o in env.objects:
    if o.type.name != "Sprite":
        continue
    s = o.read()
    if s.m_Name not in want:
        continue
    k = s.m_RenderDataKey
    v = rd[(k[0].data_0_, k[0].data_1_, k[0].data_2_, k[0].data_3_, k[1])]
    img = s.image.convert("RGBA")
    W, Hh = s.m_Rect.width, s.m_Rect.height
    minx = v.textureRectOffset.x - s.m_Pivot.x * W
    maxy = v.textureRectOffset.y + v.textureRect.height - s.m_Pivot.y * Hh
    items[s.m_Name] = {"name": s.m_Name, "img": img, "w": img.width, "h": img.height,
                       "ox": round(minx), "oy": round(-maxy)}
missing = want - set(items)
assert not missing, missing

src = open(H, encoding="utf-8").read()
npages = int(re.search(rf"const int {P}ATLAS_PAGES = (\d+);", src).group(1))
pages = pack_items_multipage(list(items.values()), 2048, 2)
for i, pg in enumerate(pages):
    pg.save(os.path.join(REPO, "assets", f"devil_{WHICH}_atlas_{npages + i}.png"))
src = src.replace(f"const int {P}ATLAS_PAGES = {npages};", f"const int {P}ATLAS_PAGES = {npages + len(pages)};")
# animacion nueva al final del enum
m = re.search(rf"    {P}ANIM_COUNT = (\d+)", src) or re.search(rf"    DEVIL_{WHICH.upper()}_ANIM_COUNT = (\d+)", src)
count = int(m.group(1))
src = src.replace(m.group(0), f"    DEVIL_{ANIM} = {count},\n    {P}ANIM_COUNT = {count + 1}")
fa = src.index(f"{P}ANIMS[")
fa_end = src.index("};", fa)
nfr = int(re.search(rf"{P}FRAMES\[(\d+)\]", src).group(1))
src = src[:fa_end] + f"    {{ {nfr:4d}, {len(frames):3d}, 24.0f, {'true ' if LOOP else 'false'} }}, // DEVIL_{ANIM}\n" + src[fa_end:]
ff = src.index(f"{P}FRAMES[")
ff_end = src.index("};", ff)
lines = ""
for f in frames:
    u = items[f]
    lines += f"    {{ {npages + u['page']:2d}, {u['ax']:4d}, {u['ay']:4d}, {u['w']:4d}, {u['h']:4d}, {u['w']:4d}, {u['h']:4d}, {u['ox']:5d}, {u['oy']:5d} }}, // {f}\n"
src = src[:ff_end] + lines + src[ff_end:]
src = src.replace(f"{P}FRAMES[{nfr}]", f"{P}FRAMES[{nfr + len(frames)}]")
# la tabla de grupos queda vieja: la regenera repack_devil_atlas.py
src = re.sub(r"// Grupos de carga.*?ANIM_GROUP\[[^\n]*\n\n?", "", src, flags=re.S)
open(H, "w", encoding="utf-8").write(src)
print("agregado", ANIM, "en", H)
