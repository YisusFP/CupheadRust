"""Empaqueta los sprites de Cagney Carnation (scene_level_flower) leyendo los .anim originales.

Las animaciones salen de las tablas generadas por gen_animator.py (comentarios `// Estado (clip)` de cada
anim_*_gen.rs): el indice de estado de cada controller es el indice del clip dentro de su grupo, asi el
render solo suma la base del grupo. Los fotogramas repetidos entre clips comparten rectangulo del atlas.

Uso:  ASSETS=<ExportedProject/Assets> REPO=<repo> SPRITE_EXPORT=<CupheadSprites_Isla1/FlowerLevel> python3 pack_flower_atlas.py
"""
import json, os, re, sys, tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
ASSETS = os.environ["ASSETS"]
REPO = os.environ["REPO"]
# pack_frogs_atlas lee SPRITE_MAP al empaquetar; aqui usamos sus piezas (add_frames_exported y ps)
os.environ.setdefault("SPRITE_EXPORT", os.environ.get("SPRITE_EXPORT", ""))
import pack_frogs_atlas as pf
import pack_slime_atlas as ps
import unity_extract
from atlas_packer import pack_items_multipage

GEN = os.path.join(REPO, "core", "src", "levels", "flower")
# (prefijo C++, archivo gen) en el orden de los grupos
GROUPS = [
    ("MAN", "anim_man_gen.rs", ["", "_L1", "_L2"]),
    ("BOOM", "anim_boomerang_gen.rs", [""]),
    ("BUL", "anim_bullet_gen.rs", [""]),
    ("CHOMP", "anim_chomper_gen.rs", ["", "_L1"]),
    ("CLOUD", "anim_cloud_gen.rs", [""]),
    ("EXPLO", "anim_explosion_gen.rs", [""]),
    ("MINI", "anim_mini_gen.rs", [""]),
    ("MBUL", "anim_minibullet_gen.rs", [""]),
    ("POLLEN", "anim_pollen_gen.rs", [""]),
    ("SEED", "anim_seed_gen.rs", [""]),
    ("VENUS", "anim_venus_gen.rs", [""]),
    ("VINE", "anim_vine_gen.rs", [""]),
]
# clips que no tienen controller generado: (nombre C++, clip sin 'anim_level_')
EXTRA = [
    ("PLAT_A", "flower_platform_a_idle"), ("PLAT_B", "flower_platform_b_idle"), ("PLAT_C", "flower_platform_c_idle"),
    ("PLAT_PROP", "flower_platform_propeller_idle"), ("PLAT_SHADOW", "flower_platform_shadow_idle"),
    ("HAND_F_START", "flower_phase_two_front_vinehand_start"), ("HAND_F_FIRST", "flower_phase_two_front_vinehand_first_hold"),
    ("HAND_F_GROW", "flower_phase_two_front_vinehand_grow"), ("HAND_F_SECOND", "flower_phase_two_front_vinehand_second_hold"),
    ("HAND_F_RETRACT", "flower_phase_two_front_vinehand_retract"),
    ("HAND_B_START", "flower_phase_two_back_vinehand_start"), ("HAND_B_FIRST", "flower_phase_two_back_vinehand_first_hold"),
    ("HAND_B_GROW", "flower_phase_two_back_vinehand_grow"), ("HAND_B_SECOND", "flower_phase_two_back_vinehand_second_hold"),
    ("HAND_B_RETRACT", "flower_phase_two_back_vinehand_restract"),
    ("GAT_FX", "flower_man_gattling_fx"), ("POD_FX", "flower_man_pod_hands_fx"),
    ("PETAL_A", "flower_man_phase_two_pollen_petal_a"), ("PETAL_B", "flower_man_phase_two_pollen_petal_b"),
    ("PETAL_PINK_A", "flower_man_phase_two_pollen_petal_pink_a"), ("PETAL_PINK_B", "flower_man_phase_two_pollen_petal_pink_b"),
    ("LEAF_A", "flower_plants_leaf_a"), ("LEAF_B", "flower_plants_leaf_b"),
    ("SPROUT_A", "flower_plants_venus_vine_a_sprout"), ("SPROUT_B", "flower_plants_venus_vine_b_sprout"),
    ("SPROUT_C", "flower_plants_venus_vine_c_sprout"),
    ("CHOMP_DEATH_EXPLO", "flower_plants_chomper_death_explosion"), ("MINI_DEATH_EXPLO", "flower_plants_mini_flower_death_explosion"),
    ("MBUL_DEATH", "flower_man_projectiles_mini_flower_projectile_death"),
    ("BOOM_SHADOW", "flower_boomerang_shadow"),
]
BG_STATIC = ["flower_bg_sky", "flower_bg_sun", "flower_bg_clouds_b", "flower_bg_clouds_a", "flower_bg_hills",
             "flower_bg_sea", "flower_bg_main", "flower_bg_fg", "flower_bg_fg-bush"]
TWINKLE = "flower_bg_water_twinkle"


def parse_groups():
    """[(CPP_NAME, clip|None)] en orden; guarda GROUP_BASE[(prefijo, sufijo capa)] = indice del primer estado."""
    out, bases = [], {}
    for prefix, fname, layers in GROUPS:
        t = open(os.path.join(GEN, fname), encoding="utf-8").read()
        starts = [m.start() for m in re.finditer(r"pub static TABLE\w*: AnimTable", t)]
        for li, s in enumerate(starts):
            e = starts[li + 1] if li + 1 < len(starts) else len(t)
            seg = t[s:e]
            sfx = "" if li == 0 else f"_L{li}"
            consts = {}
            for m in re.finditer(r"^\s+// (.+) \((\S+)\)\s*$", seg, re.M):
                clip = None if m.group(2) == "None" else m.group(2)
                out.append((f"FL_{prefix}{sfx}_{len(consts)}_{re.sub(r'[^A-Z0-9]', '', m.group(1).upper())}", clip))
                consts[len(consts)] = 1
            bases[(prefix, sfx)] = len(out) - len(consts)
    return out, bases


def main():
    # guid de sprite -> nombre (los .anim referencian sprites por guid)
    cache_f = os.path.expanduser("~/.flower_guid_name.json")
    if os.path.exists(cache_f):
        guid_name = json.load(open(cache_f))
    else:
        guid_name = {}
        sdir = os.path.join(ASSETS, "Sprite")
        for f in os.listdir(os.environ["SPRITE_EXPORT"]):  # solo los sprites exportados (el proyecto tiene 346k)
            if f.endswith(".png"):
                mp = os.path.join(sdir, f[:-4] + ".asset.meta")
                if os.path.exists(mp):
                    m = re.search(r"guid:\s*([0-9a-fA-F]+)", open(mp, encoding="utf-8", errors="ignore").read(400))
                    if m:
                        guid_name[m.group(1)] = f[:-4]
        json.dump(guid_name, open(cache_f, "w"))
    print("guid sprites:", len(guid_name), flush=True)
    with tempfile.NamedTemporaryFile("w", suffix=".json", delete=False) as tf:
        json.dump(guid_name, tf)
    os.environ["SPRITE_MAP"] = tf.name
    guid_map = {}  # no se usa con sprites exportados (add_frames_exported lee los PNG)
    anim_list, bases = parse_groups()
    anim_list += [(f"FL_X_{n}", c) for n, c in EXTRA]
    anim_list += [("FL_BG_TWINKLE", TWINKLE)] + [(f"FL_BG_{i}", "@" + s) for i, s in enumerate(BG_STATIC)]
    name_map = guid_name
    cache, uniq, uniq_idx, frames_of, anims = {}, [], {}, [], []
    for cpp, clip in anim_list:
        if clip is None:
            anims.append((cpp, len(frames_of), 0, 24.0, False))
            continue
        if clip.startswith("@"):
            names, fps, loop = [clip[1:]], 12.0, False
        else:
            cname = clip if clip.startswith("anim_") or os.path.exists(os.path.join(ASSETS, "AnimationClip", clip + ".anim")) else "anim_level_" + clip
            try:
                names, fps, loop = ps.sample_clip(cname, name_map)
            except Exception as ex:  # clip sin sprites (solo colliders/transform)
                print("  sin sprites:", cpp, clip, ex)
                anims.append((cpp, len(frames_of), 0, 24.0, False))
                continue
        first = len(frames_of)
        for sn in names:
            if sn not in uniq_idx:
                tmp = []
                ps.add_frames(tmp, [sn], 0.0, 0.0, cache, guid_map)
                uniq_idx[sn] = len(uniq)
                uniq.append(tmp[0])
            frames_of.append(uniq_idx[sn])
        anims.append((cpp, first, len(frames_of) - first, fps, loop))
    pages = pack_items_multipage(uniq, pf.ATLAS, pf.PADDING)
    for i, page in enumerate(pages):
        p = os.path.join(pf.OUT, f"flower_atlas_{i}.png")
        page.save(p)
        print("Saved", p, page.size)
    items = [dict(uniq[u]) for u in frames_of]
    ps.emit_header(os.path.join(REPO, "shared", "flower_atlas.h"), pages, items, anims, "FlowerAnim",
                   "FLOWER_ANIM_COUNT", "FLOWER_ANIMS", "FLOWER_FRAMES", "FLOWER_ATLAS_PAGES")
    with open(os.path.join(REPO, "shared", "flower_atlas.h"), "a", encoding="utf-8") as h:
        h.write("\n// base de cada grupo de controller (suma el indice de estado del core)\n")
        for (pre, suf), b in bases.items():
            h.write(f"const int FL_BASE_{pre}{suf} = {b};\n")
    print(len(uniq), "sprites unicos,", len(frames_of), "fotogramas,", len(pages), "paginas")


if __name__ == "__main__":
    main()
