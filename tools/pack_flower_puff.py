"""Empaqueta Flower_Puff (anim_level_flower_man_projectiles_acorn_puff): el soplo que sale de la bellota de Cagney
al lanzarla (FlowerLevelSeedBullet.spawn_effect_cr). Va aparte del atlas por fases de la flor para no re-agruparlo.

Uso:  ASSETS=<ExportedProject/Assets> REPO=<repo> SPRITE_EXPORT=<CupheadSprites_Isla1/FlowerLevel> python3 pack_flower_puff.py
"""
import json, os, re, sys, tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
ASSETS = os.environ["ASSETS"]
REPO = os.environ["REPO"]
EXPORT = os.environ["SPRITE_EXPORT"]
CLIP = "anim_level_flower_man_projectiles_acorn_puff"
PREFIX = "flower_acorn_puff_"

# guid de sprite -> nombre (solo los del soplo; el .anim los referencia por guid)
guid_name = {}
for f in sorted(os.listdir(EXPORT)):
    if f.startswith(PREFIX) and f.endswith(".png"):
        meta = os.path.join(ASSETS, "Sprite", f[:-4] + ".asset.meta")
        m = re.search(r"guid:\s*([0-9a-fA-F]+)", open(meta, encoding="utf-8", errors="ignore").read(400))
        guid_name[m.group(1)] = f[:-4]
with tempfile.NamedTemporaryFile("w", suffix=".json", delete=False) as tf:
    json.dump(guid_name, tf)
os.environ["SPRITE_MAP"] = tf.name

import pack_frogs_atlas as pf  # noqa: E402  (cambia ps.add_frames por la version de PNG exportados)
import pack_slime_atlas as ps  # noqa: E402
from atlas_packer import pack_items_multipage  # noqa: E402

names, fps, loop = ps.sample_clip(CLIP, guid_name)
uniq, idx, frames_of = [], {}, []
for sn in names:
    if sn not in idx:
        tmp = []
        ps.add_frames(tmp, [sn], 0.0, 0.0, {}, {})
        idx[sn] = len(uniq)
        uniq.append(tmp[0])
    frames_of.append(idx[sn])
pages = pack_items_multipage(uniq, 1024, pf.PADDING)
for i, page in enumerate(pages):
    page.save(os.path.join(REPO, "assets", f"flower_puff_atlas_{i}.png"))
items = [dict(uniq[u]) for u in frames_of]
hdr = os.path.join(REPO, "shared", "flower_puff_atlas.h")
ps.emit_header(hdr, pages, items, [("FLP_PUFF", 0, len(items), fps, loop)], "FlowerPuffAnim",
               "FLOWER_PUFF_ANIM_COUNT", "FLOWER_PUFF_ANIMS", "FLOWER_PUFF_FRAMES", "FLOWER_PUFF_ATLAS_PAGES")
txt = open(hdr, encoding="utf-8").read().replace(
    "// Auto-generado por tools/pack_slime_atlas.py (scene_level_slime.unity)",
    "// Auto-generado por tools/pack_flower_puff.py (" + CLIP + ")")
open(hdr, "w", encoding="utf-8").write(txt)
print(len(uniq), "sprites,", len(items), "fotogramas a", fps, "fps,", len(pages), "pagina(s)")
