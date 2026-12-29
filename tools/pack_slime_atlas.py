"""Empaqueta los sprites de 'Ruse of an Ooze' (Goopy Le Grande) leyendo los .anim originales.

Cada clip se muestrea a su m_SampleRate respetando los keyframes (holds incluidos),
asi que los tiempos coinciden 1:1 con Unity. Los offsets de escena (hijo 'Sprite')
se hornean en el frame para poder dibujar desde la raiz del jefe. Los efectos de la
lapida van a tamano real y en piezas (slime_fx.py).

    python tools/pack_slime_atlas.py [jefe] [fondo]      (sin argumentos, los dos)
"""
import os
import re
import sys

from atlas_packer import pack_items_multipage
import slime_fx
from unity_extract import SPRITE_DIR, WORLD_SCALE, build_guid_map, load_sprite
from PIL import Image

UNITY_ASSETS = os.environ.get("CUPHEAD_UNITY", r"G:\Codex_Projects\2026-10-05\que\work\cuphead-unity-pruebas\Assets")
CLIP_DIR = os.path.join(UNITY_ASSETS, "AnimationClip")
from pathlib import Path
ROOT = str(Path(__file__).resolve().parents[1])
ASSETS_OUT = os.path.join(ROOT, "assets")
SLIME_H = os.path.join(ROOT, "shared", "slime_atlas.h")
BG_H = os.path.join(ROOT, "shared", "slime_bg_atlas.h")

BOSS_ATLAS = 2048
BG_ATLAS = 2048
PADDING = 2

# offset local del hijo 'Sprite' respecto a la raiz (scene_level_slime.unity)
SMALL_OFF = (-126.0, 184.0)
BIG_OFF = (-126.0, 184.0)
SHADOW_OFF = (-129.0, 187.0)
TOMB_OFF = (-35.0, 0.0)


def build_slime_guid_map():
    guid_to_name = {}
    for fname in os.listdir(SPRITE_DIR):
        if not fname.endswith(".asset.meta") or "slime" not in fname:
            continue
        with open(os.path.join(SPRITE_DIR, fname), "r", encoding="utf-8", errors="ignore") as f:
            head = f.read(300)
        m = re.search(r"guid:\s*([0-9a-fA-F]+)", head)
        if m:
            guid_to_name[m.group(1)] = fname[: -len(".asset.meta")]
    return guid_to_name


def parse_pptr_curves(pptr_block):
    curves = {}
    for m in re.finditer(r"- curve:\n(.*?)\n    attribute:[^\n]*\n    path:[ \t]*([^\n]*)", pptr_block, re.S):
        keys = []
        for km in re.finditer(r"time:\s*([-\d.eE]+)\n\s*value:\s*\{fileID:\s*(-?\d+)(?:,\s*guid:\s*([0-9a-fA-F]+))?", m.group(1)):
            keys.append((float(km.group(1)), int(km.group(2)), km.group(3) or ""))
        keys.sort(key=lambda k: k[0])
        curves[m.group(2).strip()] = keys
    return curves


def eval_pptr(keys, t):
    cur = 0, ""
    for kt, fid, guid in keys:
        if kt <= t + 1e-6:
            cur = fid, guid
    return cur


def sample_clip(clip_name, guid_map, child=None):
    """Cuadros del clip. Con `child`, los de ese hijo hasta OnEffectComplete y None donde no hay sprite."""
    path = os.path.join(CLIP_DIR, clip_name + ".anim")
    with open(path, "r", encoding="utf-8", errors="ignore") as f:
        txt = f.read()
    pptr = re.search(r"m_PPtrCurves:\n(.*?)\n  m_SampleRate", txt, re.S).group(1)
    curves = parse_pptr_curves(pptr)
    first_path = next(iter(curves))
    primary = curves[first_path]
    front = curves.get("Front") if first_path == "Sprite" else None
    sample = float(re.search(r"m_SampleRate:\s*([\d.]+)", txt).group(1))
    stop = float(re.search(r"m_StopTime:\s*([\d.]+)", txt).group(1))
    loop = re.search(r"m_LoopTime:\s*(\d+)", txt).group(1) == "1"
    if child is not None:
        done = re.search(r"- time: ([\d.]+)\n\s*functionName: OnEffectComplete", txt)
        steps = max(1, int(round((float(done.group(1)) if done else stop) * sample)))
        shown = [eval_pptr(curves[child], k / sample) for k in range(steps)]
        return [guid_map.get(guid, "<missing>") if fid else None for fid, guid in shown], sample, loop
    steps = max(1, int(round(stop * sample)))
    frames = []
    last_nonzero = next((k[2] for k in primary if k[1] != 0), "")
    for k in range(steps):
        t = k / sample
        fid, guid = eval_pptr(primary, t)
        if fid == 0 and front:
            ffid, fguid = eval_pptr(front, t)
            if ffid != 0:
                fid, guid = ffid, fguid
        if fid == 0:
            guid = last_nonzero
        else:
            last_nonzero = guid
        if guid:
            frames.append(guid_map.get(guid, "<missing>"))
    return frames, sample, loop


def add_frames(items, names, dx, dy, tex_cache, guid_map, scale=1.0):
    for sname in names:
        img, min_vx, max_vx, min_vy, max_vy = load_sprite(sname, guid_map, tex_cache, scale_mult=scale)
        ox = round((min_vx + dx) * WORLD_SCALE * scale)
        oy = -round((max_vy + dy) * WORLD_SCALE * scale)
        items.append({"name": sname, "img": img, "w": img.width, "h": img.height, "ox": ox, "oy": oy})


def emit_header(path, pages, items, anims, enum_name, count_name, anims_name, frames_name, pages_name,
                const="static const", tables=(), psp_table=False):
    """`tables`: lineas que van entre los clips y los cuadros. `psp_table`: la PSP lee los cuadros de un .tab."""
    lines = [
        "#pragma once",
        '#include "atlas_types.h"',
        f"// Auto-generado por tools/pack_slime_atlas.py (scene_level_slime.unity)",
        "",
        f"const int {pages_name} = {len(pages)};",
        "",
        f"enum {enum_name} {{",
    ]
    for idx, (aname, *_rest) in enumerate(anims):
        lines.append(f"    {aname} = {idx},")
    lines.append(f"    {count_name} = {len(anims)}")
    lines.append("};")
    lines.append("")
    lines.append(f"{const} SpriteAnimDef {anims_name}[{count_name}] = {{")
    for aname, start, count, fps, loop in anims:
        lines.append(f"    {{ {start:3d}, {count:3d}, {fps:.1f}f, {'true ' if loop else 'false'} }}, // {aname}")
    lines.append("};")
    lines.append("")
    lines.extend(tables)
    if psp_table:
        lines.append("#ifndef __PSP__")
    lines.append(f"{const} SpriteFrame {frames_name}[{len(items)}] = {{")
    for it in items:
        lines.append(
            f"    {{ {it['page']}, {it['ax']:4d}, {it['ay']:4d}, {it['w']:3d}, {it['h']:3d}, {it['ox']:5d}, {it['oy']:5d} }}, // {it['name']}"
        )
    lines.append("};")
    if psp_table:
        lines.append("#endif")
    lines.append("")
    with open(path, "w", encoding="utf-8") as f:
        f.write("\n".join(lines))
    print(f"Generated {path} ({len(items)} frames, {len(pages)} pages)")



SMALL_CLIPS = [
    ("SLIME_SQUISH_START", "anim_level_slime_small_slime_jump_squish_start"),
    ("SLIME_SQUISH_LOOP", "anim_level_slime_small_slime_jump_squish_loop"),
    ("SLIME_SQUISH_END", "anim_level_slime_small_slime_jump_squish_end"),
    ("SLIME_JUMP_UP", "anim_level_slime_small_slime_jump_up"),
    ("SLIME_JUMP_UP_TURN", "anim_level_slime_small_slime_jump_up_turn"),
    ("SLIME_AIR_DOWN", "anim_level_slime_small_slime_jump_down"),
    ("SLIME_AIR_DOWN_TURN", "anim_level_slime_small_slime_jump_down_turn"),
    ("SLIME_APEX", "anim_level_slime_small_slime_jump_apex"),
    ("SLIME_PUNCH_START", "anim_level_slime_small_slime_punch_start"),
    ("SLIME_PUNCH_START_TURN", "anim_level_slime_small_slime_punch_start_turn"),
    ("SLIME_PUNCH_PRE", "anim_level_slime_small_slime_punch_pre_hold"),
    ("SLIME_PUNCH_HOLD", "anim_level_slime_small_slime_punch_hold"),
    ("SLIME_PUNCH_CLIP", "anim_level_slime_small_slime_punch"),
    ("SLIME_PUNCH_END", "anim_level_slime_small_slime_punch_end"),
    ("SLIME_INTRO", "anim_level_slime_small_slime_intro"),
    ("SLIME_IDLE", "anim_level_slime_small_slime_intro_loop"),
    ("SLIME_TRANSFORM", "anim_level_slime_small_slime_transform"),
]

BIG_CLIPS = [
    ("BIG_SQUISH_START", "anim_level_slime_big_slime_jump_squish_start"),
    ("BIG_SQUISH_LOOP", "anim_level_slime_big_slime_jump_squish_loop"),
    ("BIG_SQUISH_END", "anim_level_slime_big_slime_jump_squish_end"),
    ("BIG_JUMP_UP", "anim_level_slime_big_slime_jump_up"),
    ("BIG_JUMP_UP_TURN", "anim_level_slime_big_slime_jump_up_turn"),
    ("BIG_AIR_DOWN", "anim_level_slime_big_slime_jump_down"),
    ("BIG_AIR_DOWN_TURN", "anim_level_slime_big_slime_jump_down_turn"),
    ("BIG_APEX", "anim_level_slime_big_slime_jump_apex"),
    ("BIG_PUNCH_START", "anim_level_slime_big_slime_punch_start"),
    ("BIG_PUNCH_START_TURN", "anim_level_slime_big_slime_punch_start_turn"),
    ("BIG_PUNCH_PRE", "anim_level_slime_big_slime_punch_pre_hold"),
    ("BIG_PUNCH_HOLD", "anim_level_slime_big_slime_punch_hold"),
    ("BIG_PUNCH_END", "anim_level_slime_big_slime_punch_end"),
    ("BIG_PUNCH_BLINK", "anim_level_slime_big_slime_punch_blink_start"),
    ("BIG_PUNCH_BLINK_TURN", "anim_level_slime_big_slime_punch_blink_start_turn"),
    ("BIG_PUNCH", "anim_level_slime_big_slime_punch"),
    ("BIG_DEATH_GROUND", "anim_level_slime_big_slime_death_ground"),
    ("BIG_DEATH_FALLING", "anim_level_slime_big_slime_death_falling"),
    ("BIG_DEATH_LOOP", "anim_level_slime_big_slime_death_loop"),
    ("BIG_EXPLODE", "anim_level_slime_big_slime_explode"),
]

TOMB_CLIPS = [
    ("TOMB_LAND", "anim_level_slime_tombstone_land"),
    ("TOMB_MOVE_LEFT_START", "anim_level_slime_tombstone_move_left_start"),
    ("TOMB_MOVE_LEFT", "anim_level_slime_tombstone_move_left"),
    ("TOMB_MOVE_RIGHT_START", "anim_level_slime_tombstone_move_right_start"),
    ("TOMB_MOVE_RIGHT", "anim_level_slime_tombstone_move_right"),
    ("TOMB_TURN_LR", "anim_level_slime_tombstone_turn_left_to_right"),
    ("TOMB_TURN_RL", "anim_level_slime_tombstone_turn_right_to_left"),
    ("TOMB_SMASH_START", "anim_level_slime_tombstone_smash_start"),
    ("TOMB_SMASH_PRE", "anim_level_slime_tombstone_smash_pre_hold"),
    ("TOMB_SMASH", "anim_level_slime_tombstone_smash"),
    ("TOMB_DEATH", "anim_level_slime_tombstone_death"),
    ("TOMB_DUST_START", "anim_level_slime_tombstone_dust_start"),
    ("TOMB_DUST_LOOP", "anim_level_slime_tombstone_dust_loop"),
    ("TOMB_DUST_END", "anim_level_slime_tombstone_dust_end"),
    ("TOMB_DUST_START_END", "anim_level_slime_tombstone_dust_start_end"),
    ("TOMB_DIRT", "anim_level_slime_tombstone_dirt"),
    ("TOMB_SLAM_FRONT", "anim_level_slime_tombstone_slam_dust_front"),
    ("TOMB_SLAM_BACK", "anim_level_slime_tombstone_slam_dust_back"),
]

QMARK_CLIPS = [
    ("QMARK_A_START", "anim_level_slime_question_mark_a_start"),
    ("QMARK_A_LOOP", "anim_level_slime_question_mark_a_loop"),
    ("QMARK_A_END", "anim_level_slime_question_mark_a_end"),
    ("QMARK_B_START", "anim_level_slime_question_mark_b_start"),
    ("QMARK_B_LOOP", "anim_level_slime_question_mark_b_loop"),
    ("QMARK_B_END", "anim_level_slime_question_mark_b_end"),
    ("QMARK_C_START", "anim_level_slime_question_mark_c_start"),
    ("QMARK_C_LOOP", "anim_level_slime_question_mark_c_loop"),
    ("QMARK_C_END", "anim_level_slime_question_mark_c_end"),
]

# El clip tiene Loop Time, pero su estado sale con exitTime 1: se ve una sola vez.
PLAYED_ONCE = ("QMARK_A_END",)

SHADOW_CLIPS = [("SLIME_SHADOW", "anim_level_slime_small_slime_shadow")]

# Estados del Animator sin clip (m_Motion fileID 0): el SpriteRenderer conserva el sprite serializado en la
# escena. animator_level_slime_tombstone.controller -> estado "Fall" (default) muestra slime_tomb_fall_0001
# durante TweenPositionY(550, -80, 0.2) hasta Continue -> Land (Steam av 122534: f2790-2796).
# Van al final para no renumerar los ids A_* existentes.
STATIC_SPRITES = [("TOMB_FALL", "slime_tomb_fall_0001", TOMB_OFF)]

BG_SPRITES = [
    "slime_bg_bg_far_forest", "slime_bg_bg_evergreens", "slime_bg_bg_forest",
    "slime_bg_mg_slime_1", "slime_bg_mg_slime_2", "slime_bg_mg_slime_3",
    "slime_bg_mg_rock_1", "slime_bg_mg_rock_2", "slime_bg_mg_rock_3", "slime_bg_mg_rock_4",
    "slime_bg_mg_stick_1", "slime_bg_mg_stick_2", "slime_bg_mg_main_ground",
    "slime_bg_fg_mushrooms_left", "slime_bg_fg_mushrooms_right",
    "slime_bg_fg_leaves_1", "slime_bg_fg_leaves_2",
    "slime_bg_fg_left_branch", "slime_bg_fg_right_branches",
    # haces de luz (LightRay.cs): mascaras aditivas del bosque
    "light_ray_mask_a", "light_ray_mask_b", "light_ray_mask_c", "light_ray_mask_d",
]



def boss():
    os.makedirs(ASSETS_OUT, exist_ok=True)
    name_map = build_slime_guid_map()     # guid de Sprite -> nombre de sprite
    guid_map = build_guid_map()           # guid de Texture2D -> png
    tex_cache = {}

    items, anims = [], []
    tables = [
        (SMALL_CLIPS, SMALL_OFF),
        (BIG_CLIPS, BIG_OFF),
        (TOMB_CLIPS, TOMB_OFF),
        (QMARK_CLIPS, (0.0, 0.0)),
        (SHADOW_CLIPS, SHADOW_OFF),
    ]
    for clips, (dx, dy) in tables:
        for cpp_name, clip in clips:
            if cpp_name in slime_fx.CLIPS:
                anims.append([cpp_name])  # Se completa abajo: sus cuadros van al final
                continue
            frames, fps, loop = sample_clip(clip, name_map)
            first = len(items)
            add_frames(items, frames, dx, dy, tex_cache, guid_map)
            anims.append((cpp_name, first, len(items) - first, fps, loop and cpp_name not in PLAYED_ONCE))
    for cpp_name, sprite, (dx, dy) in STATIC_SPRITES:
        first = len(items)
        add_frames(items, [sprite], dx, dy, tex_cache, guid_map)
        anims.append((cpp_name, first, 1, 12.0, False))
    anims += [[name] for name in slime_fx.ADDED]

    # Efectos: la primera pieza de cada cuadro en su fila y las demas detras de todas.
    fx_first, fx_frames = len(items), []
    for row, (cpp_name, *rest) in enumerate(anims):
        if rest:
            continue
        clip, child, (dx, dy) = slime_fx.CLIPS[cpp_name]
        frames, fps, loop = sample_clip(clip, name_map, child)
        anims[row] = (cpp_name, fx_first + len(fx_frames), len(frames), fps, loop)
        for sprite in frames:
            whole = []
            if sprite:
                add_frames(whole, [sprite], dx, dy, tex_cache, guid_map)
                whole = slime_fx.cut_frame(sprite, whole[0]["img"], whole[0]["ox"], whole[0]["oy"])
            fx_frames.append(whole)
    empty = {"name": "vacio", "page": 0, "ax": 0, "ay": 0, "w": 0, "h": 0, "ox": 0, "oy": 0}
    items += [parts[0] if parts else dict(empty) for parts in fx_frames]
    more = [len(items)]
    for parts in fx_frames:
        items += parts[1:]
        more.append(len(items))

    pages = pack_items_multipage([it for it in items if it["w"]], BOSS_ATLAS, PADDING)
    for it in items:
        rim = it.pop("rim", 0)
        if rim:
            it.update(ax=it["ax"] + rim, ay=it["ay"] + rim, w=it["w"] - 2 * rim, h=it["h"] - 2 * rim)
    for i, page in enumerate(pages):
        page.save(os.path.join(ASSETS_OUT, f"slime_atlas_{i}.png"))
    for stale in Path(ASSETS_OUT).glob("slime_atlas_*.png"):
        if int(stale.stem.rsplit("_", 1)[1]) >= len(pages):
            stale.unlink()
    lines = ["// Efectos de la lapida en piezas (tools/slime_fx.py): las que siguen a la primera del cuadro SLIME_FX_FIRST + k",
             "// son [SLIME_FX_MORE[k], SLIME_FX_MORE[k + 1]).",
             f"const int SLIME_FX_FIRST = {fx_first};",
             f"const int SLIME_FX_COUNT = {len(fx_frames)};",
             "CH_RODATA uint16_t SLIME_FX_MORE[SLIME_FX_COUNT + 1] = {"]
    lines += ["    " + ", ".join(map(str, more[i:i + 16])) + "," for i in range(0, len(more), 16)]
    lines += ["};", ""]
    emit_header(SLIME_H, pages, items, anims, "SlimeAnim", "SLIME_ANIM_COUNT", "SLIME_ANIMS", "SLIME_FRAMES",
                "SLIME_ATLAS_PAGES", "CH_RODATA", lines, True)


def background():
    os.makedirs(ASSETS_OUT, exist_ok=True)
    name_map, guid_map, tex_cache = build_slime_guid_map(), build_guid_map(), {}
    bg_items, bg_anims = [], []
    for name in BG_SPRITES:
        first = len(bg_items)
        add_frames(bg_items, [name], 0.0, 0.0, tex_cache, guid_map)
        if name.startswith("light_ray_mask"):
            # LightRay.cs usa la mascara en un shader; en SDL se precocina a alfa
            # (luminancia -> alpha, RGB blanco) para dibujarla con BLEND normal.
            img = bg_items[-1]["img"].convert("RGBA")
            r, g, b, a = img.split()
            lum = Image.merge("RGB", (r, g, b)).convert("L")
            alpha = Image.composite(lum, Image.new("L", img.size, 0), a)
            white = Image.new("RGBA", img.size, (255, 255, 255, 255))
            white.putalpha(alpha)
            bg_items[-1]["img"] = white
        bg_anims.append((name.upper().replace("SLIME_BG_", "BG_"), first, 1, 12.0, False))
    frames, fps, loop = sample_clip("slime_bg_stream", name_map)
    first = len(bg_items)
    add_frames(bg_items, frames, 0.0, 0.0, tex_cache, guid_map)
    bg_anims.append(("BG_STREAM", first, len(bg_items) - first, fps, loop))

    bg_pages = pack_items_multipage(bg_items, BG_ATLAS, PADDING)
    for i, page in enumerate(bg_pages):
        path = os.path.join(ASSETS_OUT, f"slime_bg_atlas_{i}.png")
        page.save(path)
        print(f"Saved {path} ({page.width}x{page.height})")
    emit_header(BG_H, bg_pages, bg_items, bg_anims, "SlimeBgAnim", "SLIME_BG_ANIM_COUNT",
                "SLIME_BG_ANIMS", "SLIME_BG_FRAMES", "SLIME_BG_ATLAS_PAGES")


if __name__ == "__main__":
    wanted = sys.argv[1:] or ["jefe", "fondo"]
    if "jefe" in wanted:
        boss()
    if "fondo" in wanted:
        background()
