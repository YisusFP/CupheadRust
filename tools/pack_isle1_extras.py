"""Empaqueta sprites y audio oficiales de Cuphead (Isla 1 base: Super I, Mausoleum I,
Shmup Tutorial, Porkrind's Shop, Die House, HUD HP 4/5 y Checklist) en atlas PNG +
cabeceras C++ en shared/ y WAVs 22050 Hz estereo pcm_s16le en assets/audio/.
"""
import glob
import os
import re
import subprocess
import tempfile
import UnityPy
from PIL import Image, ImageChops, ImageDraw

from unity_extract import parse_sprite_asset

ASSETS_IN = r"G:\Codex_Projects\2026-10-05\que\work\cuphead-unity-pruebas\Assets"
AB_DIR = os.path.join(ASSETS_IN, "StreamingAssets", "AssetBundles")
AUDIO_IN = os.path.join(ASSETS_IN, "AudioClip")

from pathlib import Path
REPO_ROOT = str(Path(__file__).resolve().parents[0])
OUT_ASSETS = os.path.join(REPO_ROOT, "assets")
OUT_AUDIO = os.path.join(OUT_ASSETS, "audio")
OUT_PC = os.path.join(REPO_ROOT, "shared")

PAGE_SIZE = 2048
PAD = 2


class ShelfPacker:
    """Empaquetador 2D sencillo por estantes sobre paginas 2048x2048."""

    def __init__(self, pw=PAGE_SIZE, ph=PAGE_SIZE, pad=PAD):
        self.pw = pw
        self.ph = ph
        self.pad = pad
        self.pages = []
        self._start_page()

    def _start_page(self):
        self.pages.append(Image.new("RGBA", (self.pw, self.ph), (0, 0, 0, 0)))
        self.x = self.pad
        self.y = self.pad
        self.row_h = 0

    def add(self, im):
        w, h = im.size
        if w > self.pw - 2 * self.pad or h > self.ph - 2 * self.pad:
            raise ValueError(f"Sprite demasiado grande: {w}x{h}")
        if self.x + w + self.pad > self.pw:
            self.x = self.pad
            self.y += self.row_h + self.pad
            self.row_h = 0
        if self.y + h + self.pad > self.ph:
            self._start_page()
        page_idx = len(self.pages) - 1
        px, py = self.x, self.y
        self.pages[page_idx].paste(im, (px, py))
        self.x += w + self.pad
        if h > self.row_h:
            self.row_h = h
        return page_idx, px, py, w, h


def trim_and_offset(im, ox_base, oy_base):
    """Recorta borde transparente manteniendo el origen respecto al pivote."""
    if im.mode != "RGBA":
        im = im.convert("RGBA")
    bbox = im.getbbox()
    if not bbox:
        tiny = Image.new("RGBA", (1, 1), (0, 0, 0, 0))
        return tiny, ox_base, oy_base
    bx0, by0, bx1, by1 = bbox
    cropped = im.crop(bbox)
    return cropped, ox_base + bx0, oy_base + by0


def extract_bundle_sprites(bundle_name, want_fn):
    """Extrae sprites filtrados de un AssetBundle devolviendo lista [(key, img, ox, oy, extra)]."""
    env = UnityPy.load(os.path.join(AB_DIR, bundle_name))
    out = []
    seen = set()
    for o in env.objects:
        if o.type.name != "Sprite":
            continue
        s = o.read()
        key = want_fn(s)
        if not key or key in seen:
            continue
        seen.add(key)
        ppu = float(s.m_PixelsToUnits) if s.m_PixelsToUnits else 1.0
        scale = 1.0 / ppu
        im = s.image.convert("RGBA")
        # En algunos AssetBundles tight-packed, textureRect.size puede dif. unos px del m_Rect crop
        tr = s.m_RD.textureRect
        tro = s.m_RD.textureRectOffset
        rw, rh = float(s.m_Rect.width), float(s.m_Rect.height)
        px, py = float(s.m_Pivot.x), float(s.m_Pivot.y)
        ox = (float(tro.x) - px * rw) * scale
        oy = (py * rh - (float(tro.y) + float(tr.height))) * scale
        if abs(scale - 1.0) > 0.005:
            nw = max(1, int(round(im.width * scale)))
            nh = max(1, int(round(im.height * scale)))
            im = im.resize((nw, nh), Image.Resampling.BILINEAR)
        im, ox, oy = trim_and_offset(im, ox, oy)
        out.append((key, im, int(round(ox)), int(round(oy))))
    return out


def write_atlas(pattern_rel, hdr_name, const_prefix, items, enum_name=None, aliases=None):
    """Empaqueta [(name, img, ox, oy)] en assets/<pattern_rel> y genera shared/<hdr_name>."""
    # Ordenar por altura descendente mejora densidad del estante sin perder correspondencia por indice
    packed_entries = [None] * len(items)
    order = sorted(range(len(items)), key=lambda i: items[i][1].height, reverse=True)
    pk = ShelfPacker()
    for i in order:
        name, im, ox, oy = items[i]
        pg, x, y, w, h = pk.add(im)
        packed_entries[i] = (name, pg, x, y, w, h, ox, oy)

    for p_idx, page_im in enumerate(pk.pages):
        out_path = os.path.join(OUT_ASSETS, pattern_rel % p_idx if "%d" in pattern_rel else pattern_rel)
        page_im.save(out_path)
        print(f"  PNG: {os.path.relpath(out_path, REPO_ROOT)} ({page_im.size[0]}x{page_im.size[1]})")

    lines = [
        "#pragma once",
        '#include "atlas_types.h"',
        "// Auto-generado por tools/pack_isle1_extras.py a partir de Cuphead oficial (Isla 1).",
        "",
        f"const int {const_prefix}_ATLAS_PAGES = {len(pk.pages)};",
        f"const int {const_prefix}_FRAME_COUNT = {len(items)};",
        "",
    ]
    if enum_name:
        lines.append(f"enum {enum_name} {{")
        for idx, (name, *_rest) in enumerate(packed_entries):
            cname = re.sub(r"[^A-Za-z0-9_]", "_", name).upper()
            lines.append(f"    {const_prefix}_{cname} = {idx},")
        lines.append("};")
        lines.append("")
    if aliases:
        for k, val in aliases.items():
            lines.append(f"const int {k} = {val};")
        lines.append("")

    lines.append(f"static const SpriteFrame {const_prefix}_FRAMES[{const_prefix}_FRAME_COUNT] = {{")
    for name, pg, x, y, w, h, ox, oy in packed_entries:
        lines.append(f"    {{{pg}, {x:4d}, {y:4d}, {w:4d}, {h:4d}, {ox:5d}, {oy:5d}}}, // {name}")
    lines.append("};")

    hdr_path = os.path.join(OUT_PC, hdr_name)
    with open(hdr_path, "w", encoding="utf-8") as f:
        f.write("\n".join(lines) + "\n")
    print(f"  HDR: shared/{hdr_name} ({len(items)} frames, {len(pk.pages)} pages)")
    return {name: idx for idx, (name, *_r) in enumerate(packed_entries)}


def load_tex_cache():
    guid_to_png = {}
    for m in glob.glob(os.path.join(ASSETS_IN, "Texture2D", "*.png.meta")):
        txt = open(m, encoding="utf-8", errors="ignore").read(300)
        g = re.search(r"guid:\s*([0-9a-f]+)", txt)
        if g:
            guid_to_png[g.group(1)] = m[:-5]
    return guid_to_png


_SRC_IMG_CACHE = {}

def undo_atlas_flip(crop, txt):
    """SpritePackingRotation (bits 2-5 de settingsRaw): Unity puede guardar el sprite volteado en su atlas."""
    raw = re.search(r"settingsRaw:\s*(\d+)", txt)
    turn = (int(raw.group(1)) >> 2) & 15 if raw else 0
    if turn > 3:
        raise ValueError("Sprite girado 90 grados en el atlas: sin soporte")
    if turn in (1, 3):
        crop = crop.transpose(Image.Transpose.FLIP_LEFT_RIGHT)
    if turn in (2, 3):
        crop = crop.transpose(Image.Transpose.FLIP_TOP_BOTTOM)
    return crop


def mask_to_mesh(crop, asset_path, txt, left, bottom):
    """Borra lo que queda fuera de la malla del sprite: en los atlas apretados el rectangulo pisa a los vecinos.

    `left` y `bottom`: esquina del recorte respecto al pivote, en pixeles. Usa las posiciones y no las uv, que faltan en
    los sprites volteados del export.
    """
    info = parse_sprite_asset(asset_path)
    ppu = float(re.search(r"m_PixelsToUnits:\s*([\d.]+)", txt).group(1))
    pts = [(v[0] * ppu - left, crop.height - (v[1] * ppu - bottom)) for v in info["verts"]]
    mask = Image.new("L", crop.size)
    draw = ImageDraw.Draw(mask)
    for t in range(0, len(info["indices"]), 3):
        draw.polygon([pts[i] for i in info["indices"][t:t + 3]], fill=255)
    crop.putalpha(ImageChops.multiply(crop.getchannel("A"), mask))
    return crop


def load_standalone_sprite(asset_name, tex_by_guid):
    """Carga un Sprite/*.asset desde Texture2D/*.png convirtiendo rect Unity bottom-up."""
    p = os.path.join(ASSETS_IN, "Sprite", asset_name + ".asset")
    txt = open(p, encoding="utf-8", errors="ignore").read()
    gm = re.search(r"texture:\s*\{[^}]*guid:\s*([0-9a-f]+)", txt)
    mr = re.search(
        r"m_Rect:\s*\n\s*serializedVersion:\s*2\s*\n\s*x:\s*([\d.-]+)\s*\n\s*y:\s*([\d.-]+)\s*\n\s*width:\s*([\d.-]+)\s*\n\s*height:\s*([\d.-]+)",
        txt,
    )
    tr = re.search(
        r"textureRect:\s*\n\s*serializedVersion:\s*2\s*\n\s*x:\s*([\d.-]+)\s*\n\s*y:\s*([\d.-]+)\s*\n\s*width:\s*([\d.-]+)\s*\n\s*height:\s*([\d.-]+)",
        txt,
    )
    tro = re.search(r"textureRectOffset:\s*\{x:\s*([\d.-]+),\s*y:\s*([\d.-]+)\}", txt)
    pm = re.search(r"m_Pivot:\s*\{x:\s*([\d.-]+),\s*y:\s*([\d.-]+)\}", txt)
    tex_path = tex_by_guid[gm.group(1)]
    src = _SRC_IMG_CACHE.get(tex_path)
    if src is None:
        src = Image.open(tex_path).convert("RGBA")
        _SRC_IMG_CACHE[tex_path] = src
    mw, mh = (float(mr.group(3)), float(mr.group(4))) if mr else (0.0, 0.0)
    rect_m = tr if (tr and float(tr.group(3)) > 0 and float(tr.group(4)) > 0) else mr
    rx, ry, rw, rh = [int(round(float(x))) for x in rect_m.groups()]
    if mw <= 0.0:
        mw, mh = float(rw), float(rh)
    tox = float(tro.group(1)) if tro else 0.0
    toy = float(tro.group(2)) if tro else 0.0
    px, py = (float(pm.group(1)), float(pm.group(2))) if pm else (0.5, 0.5)
    y0 = src.height - (ry + rh)
    crop = undo_atlas_flip(src.crop((rx, y0, rx + rw, y0 + rh)), txt)
    crop = mask_to_mesh(crop, p, txt, tox - px * mw, toy - py * mh)
    ox = tox - px * mw
    oy = py * mh - (toy + rh)
    crop, ox, oy = trim_and_offset(crop, ox, oy)
    return asset_name, crop, int(round(ox)), int(round(oy))


def pack_hud_hp_extra(tex_by_guid):
    print("[1/7] Packing HUD HP extra...")
    wanted = ["hud_hp_4", "hud_hp_5", "hud_hp_6", "hud_hp_7", "hud_hp_8", "hud_hp_9"]
    items = [load_standalone_sprite(n, tex_by_guid) for n in wanted]
    write_atlas("hud_hp_extra.png", "hud_hp_extra.h", "HUD_HP_EX", items, enum_name="HudHpExtraId")


def pack_super_fx():
    print("[2/7] Packing Super Beam + Smoke Dash + Whetstone FX...")

    def filter_player(s):
        n = s.m_Name
        rw = float(s.m_Rect.width)
        if n.startswith("cuphead_super_beam_fx_a_"):
            return "SB_FXA_" + n[-4:]
        if n.startswith("cuphead_super_beam_air_"):
            return "SB_AIR_" + n[-4:]
        if re.match(r"^cuphead_super_beam_\d{4}$", n):
            num = int(n[-4:])
            if rw >= 600.0:
                if num <= 20:
                    return f"SB_BEAM_{num:04d}"
                return None
            else:
                return f"SB_BODY_{num:04d}"
        if re.match(r"^ch_charm_parry_attack_\d{4}$", n):
            return "WHET_" + n[-4:]
        return None

    def filter_playerfx(s):
        n = s.m_Name
        if n.startswith("dashbomb_smoke_a_") or n.startswith("dashbomb_smoke_b_"):
            return "SMOKE_" + n[-6:].upper()
        if n.startswith("ch_charm_parry_attack_spark_"):
            return "WHET_SPARK_" + n[-4:]
        return None

    items = extract_bundle_sprites("atlas_player", filter_player) + extract_bundle_sprites("atlas_playerfx", filter_playerfx)
    items.sort(key=lambda x: x[0])
    write_atlas("super_fx_atlas_%d.png", "super_fx_atlas.h", "SFX_FX", items, enum_name="SuperFxId")


def pack_mausoleum():
    print("[3/7] Packing Mausoleum I...")
    prefixes = (
        "mausoleum_bg_w1",
        "mausoleum_fg_w1",
        "mausoleum_mg_w1_",
        "chalice_urn_sparkles_",
        "chalice_appear_",
        "chalice_spark_",
        "chalice_help_",
        "legendary_ghost_",
        "mausoleum_ghost_a_",
        "mausoleum_ghost_b_",
        "mausoleum_ghost_c_",
        "mausoleum_ghost_d_",
        "mausoleum_ghost_e_",
    )

    def filter_maus(s):
        n = s.m_Name
        if n.startswith("mausoleum_mg_w1_urn"):
            return n
        for p in prefixes:
            if n == p or n.startswith(p):
                # Omitir variantes hat/extra innecesarias para mantener atlas compacto
                if "hat" in n or "down_beam" in n:
                    return None
                return n
        return None

    items = extract_bundle_sprites("atlas_mausoleumlevel", filter_maus)
    items.sort(key=lambda x: x[0])
    write_atlas("mausoleum_atlas_%d.png", "mausoleum_atlas.h", "MAUS", items, enum_name="MausSpriteId")


def pack_shmup_tutorial():
    print("[4/7] Packing Shmup Tutorial...")

    def filter_tut(s):
        n = s.m_Name
        if n.startswith("shmup_tutorial_blueprint_bg_"):
            idx = int(n[-4:])
            return n if idx <= 8 else None
        if n in ("shmup_tutorial_linework", "shmup_tutorial_pink_sphere_1", "shmup_tutorial_pink_sphere_2"):
            return n
        return None

    def filter_text(s):
        if s.m_Name == "shmup_tutorial_exit(english_only)":
            return "shmup_tutorial_exit"
        return None

    items = extract_bundle_sprites("atlas_shmup_tutorial", filter_tut) + extract_bundle_sprites("atlas_shmup_tutorial_text", filter_text)
    items.sort(key=lambda x: x[0])
    write_atlas("shmup_tut_atlas_%d.png", "shmup_tut_atlas.h", "STUT", items, enum_name="ShmupTutSpriteId")


def pack_shop():
    print("[5/7] Packing Porkrind's Shop...")
    glow_prefixes = (
        "shop_weapon_boomerang_000",
        "shop_weapon_bounce_000",
        "shop_weapon_charge_000",
        "shop_weapon_homing_000",
        "shop_weapon_spread_000",
        "shop_item_hp2_000",
        "shop_item_sugarcube_000",
        "shop_item_whetstone_000",
    )

    def filter_shop(s):
        n = s.m_Name
        if "chaos" in n:
            return None
        if n in ("shop_charm_coffee_0001", "shop_charm_coffee_0002", "shop_charm_coffee_0003"):
            return n if int(round(s.m_Rect.height)) == 305 else None
        if n == "shop_weapon_homing_dim" and int(round(s.m_RD.textureRect.width)) > 110:
            return None
        if n == "shop_weapon_spread_dim" and int(round(s.m_RD.textureRect.width)) > 156:
            return None
        # Saltar frames sin brillo cuando el item tiene su variante *_glow dedicada
        if any(n.startswith(p) for p in glow_prefixes) and not (n.endswith("_glow") or n.endswith("_dim")):
            return None
        return n

    def filter_coin(s):
        if s.m_Name.startswith("shop_coin_"):
            return s.m_Name
        return None

    items = extract_bundle_sprites("atlas_shop", filter_shop) + extract_bundle_sprites("atlas_shop_coin", filter_coin)
    items.sort(key=lambda x: x[0])
    write_atlas("shop_atlas_%d.png", "shop_atlas.h", "SHOP_SPR", items, enum_name="ShopSpriteId")


def pack_dice_gate():
    print("[6/7] Packing Die House (Isle 1)...")

    def filter_dice(s):
        n = s.m_Name
        if n == "die_house_world2_bg":
            return None
        return n

    items = extract_bundle_sprites("atlas_dicehouse", filter_dice)
    items.sort(key=lambda x: x[0])
    write_atlas("dice_gate_atlas_%d.png", "dice_gate_atlas.h", "DICE_SPR", items, enum_name="DiceSpriteId")


def pack_checklist(tex_by_guid):
    print("[7/7] Packing Checklist UI...")
    names = [
        "equip_checklist_bg",
        "equip_checklist_text_noise",
        "equip_checklist_world123_topper",
        "equip_checklist_selector_0001",
        "equip_checklist_selector_0002",
        "equip_checklist_selector_0003",
        "equip_checklist_world_1_light",
        "equip_checklist_world_1_dark",
        "equip_checklist_world_2_dark",
        "equip_checklist_world_3_dark",
        "equip_checklist_finale_light",
        "equip_checklist_arrow_0001",
        "equip_checklist_arrow_0002",
        "equip_checklist_arrow_0003",
        "equip_checklist_arrow_0004",
        "equip_checklist_arrow_0005",
        "equip_checklist_box_0001",
        "equip_checklist_box_0002",
        "equip_checklist_box_0003",
        "equip_checklist_box_0004",
        "equip_checklist_box_0005",
        "equip_checklist_checkmark_0001",
        "equip_checklist_checkmark_0002",
        "equip_checklist_checkmark_0003",
        "equip_checklist_checkmark_0004",
        "equip_checklist_checkmark_0005",
        "equip_checklist_expert_star_0001",
        "equip_checklist_expert_star_0002",
        "equip_checklist_expert_star_0003",
    ]
    items = [load_standalone_sprite(n, tex_by_guid) for n in names]
    write_atlas("checklist_atlas_%d.png", "checklist_atlas.h", "CHK", items, enum_name="ChkSpriteId")


def pack_hourglass(tex_by_guid):
    print("[8/8] Packing SceneLoader Hourglass...")
    items = [load_standalone_sprite(f"HOURGLASS_NEW_{i:03d}", tex_by_guid) for i in range(1, 54)]
    write_atlas("hourglass_atlas_%d.png", "hourglass_atlas.h", "HGLASS", items, enum_name="HourglassSpriteId")


def pack_contract(tex_by_guid):
    print("[9/9] Packing Soul Contract Popup sprites & SFX...")
    names = [f"scroll_contract_{i:04d}" for i in range(1, 11)] + [f"scroll_contract_fx_{i:04d}" for i in range(2, 16)]
    items = [load_standalone_sprite(n, tex_by_guid) for n in names]
    write_atlas("contract_atlas_%d.png", "contract_atlas.h", "CONTRACT_SPR", items, enum_name="ContractSpriteId")
    os.makedirs(OUT_AUDIO, exist_ok=True)
    contract_sfx = [
        ("sfx_worldmap_soul_contract_open.ogg", "sfx_soul_contract_open.wav"),
        ("sfx_worldmap_soul_contract_stamp_shimmer_loop.ogg", "sfx_soul_contract_shimmer.wav"),
    ]
    for src_name, dst_name in contract_sfx:
        src = os.path.join(AUDIO_IN, src_name)
        dst = os.path.join(OUT_AUDIO, dst_name)
        ffmpeg_to_wav(src, dst)
        print(f"  SFX: assets/audio/{dst_name} ({os.path.getsize(dst)} B)")


def ffmpeg_to_wav(src_path, dst_path):
    subprocess.run(
        ["ffmpeg", "-y", "-loglevel", "error", "-i", src_path, "-ar", "22050", "-ac", "2", "-c:a", "pcm_s16le", dst_path],
        check=True,
    )


def pack_audio():
    print("[Audio] Converting official music & SFX...")
    os.makedirs(OUT_AUDIO, exist_ok=True)
    music_bundles = [
        ("music_mus_mausoleum", "bgm_mausoleum.wav"),
        ("music_mus_legendaryghost", "bgm_mausoleum_win.wav"),
        ("music_mus_porkrindsemporium", "bgm_shop.wav"),
        ("music_mus_dicegate_full", "bgm_dicegate_full.wav"),
        ("music_mus_dicegate_empty", "bgm_dicegate_empty.wav"),
    ]
    with tempfile.TemporaryDirectory() as tmp:
        for bname, wav_name in music_bundles:
            dst = os.path.join(OUT_AUDIO, wav_name)
            env = UnityPy.load(os.path.join(AB_DIR, bname))
            wrote = False
            for o in env.objects:
                if o.type.name == "AudioClip":
                    ac = o.read()
                    for k, data in ac.samples.items():
                        tmp_in = os.path.join(tmp, k)
                        open(tmp_in, "wb").write(data)
                        ffmpeg_to_wav(tmp_in, dst)
                        wrote = True
                        break
                if wrote:
                    break
            print(f"  MUS: assets/audio/{wav_name} ({os.path.getsize(dst)} B)")

    sfx_map = [
        ("sfx_player_super_beam_start_01.ogg", "sfx_super_beam_start.wav"),
        ("sfx_player_super_beam_firing_loop.ogg", "sfx_super_beam_loop.wav"),
        ("sfx_player_super_beam_end_ground_01.ogg", "sfx_super_beam_end.wav"),
        ("sfx_player_super_beam.wav", "sfx_super_beam_hit.wav"),
        ("mausoleum_victory.ogg", "sfx_maus_victory.wav"),
        ("sfx_level_mausoluem_jar_shake_01.ogg", "sfx_maus_jar_shake.wav"),
        ("sfx_level_mausoluem_ghost_jar_travel_01.ogg", "sfx_maus_jar_travel.wav"),
        ("sfx_level_mausoluem_ghost_jar_queen_ghost_appear_01.ogg", "sfx_maus_queen_appear.wav"),
        ("sfx_level_mausoluem_ghost_jar_burst_01.ogg", "sfx_maus_jar_burst.wav"),
        ("sfx_anim_player_chalice_powerup.ogg", "sfx_maus_power_up.wav"),
        ("sfx_anim_mausoleum_regular_ghost_1_death_01.ogg", "sfx_maus_ghost_death.wav"),
        ("sfx_store_pig_welcome.ogg", "sfx_shop_welcome.wav"),
        ("sfx_store_pig_goodbye.ogg", "sfx_shop_bye.wav"),
        ("sfx_store_piggy_purchase_grunt.ogg", "sfx_shop_nod.wav"),
        ("sfx_store_panel_slide_open.ogg", "sfx_shop_open.wav"),
        ("sfx_store_panel_slide_close.ogg", "sfx_shop_close.wav"),
        ("sfx_store_navigate_item.ogg", "sfx_shop_move.wav"),
        ("sfx_store_purchase.ogg", "sfx_shop_buy.wav"),
        ("sfx_pirate_pirate_foot.ogg", "sfx_shop_item_drop.wav"),
        ("sfx_level_dicegate_kingdice_exit.ogg", "sfx_dice_exit.wav"),
        ("kingdice_curious_001.ogg", "sfx_dice_talk_01.wav"),
        ("kingdice_laugh_001.ogg", "sfx_dice_laugh_01.wav"),
    ]
    for src_name, dst_name in sfx_map:
        src = os.path.join(AUDIO_IN, src_name)
        dst = os.path.join(OUT_AUDIO, dst_name)
        ffmpeg_to_wav(src, dst)
        print(f"  SFX: assets/audio/{dst_name} ({os.path.getsize(dst)} B)")


def pack_rg_ui(tex_by_guid):
    print("[Extra] Packing Run & Gun RUN 'N GUN! / BRAVO! banners + SFX...")
    names = [f"level_text_rungun_{i:04d}" for i in range(14)] + [
        f"level_bravo_{i:04d}" for i in range(27)
    ]
    items = [load_standalone_sprite(n, tex_by_guid) for n in names]
    write_atlas("rg_ui_atlas_%d.png", "rg_ui_atlas.h", "RG_UI", items, enum_name="RgUiSpriteId")
    os.makedirs(OUT_AUDIO, exist_ok=True)
    for idx, letter in enumerate(("a", "b", "c", "d"), start=1):
        src = os.path.join(AUDIO_IN, f"sfx_platforming_outro_bravo_{letter}.ogg")
        dst = os.path.join(OUT_AUDIO, f"sfx_bravo_{idx:02d}.wav")
        ffmpeg_to_wav(src, dst)
        print(f"  SFX: assets/audio/sfx_bravo_{idx:02d}.wav ({os.path.getsize(dst)} B)")


def main():
    import argparse
    ap = argparse.ArgumentParser()
    ap.add_argument("--only", default="", help="Opcional: 'checklist' para empaquetar solo checklist")
    args = ap.parse_args()
    os.makedirs(OUT_ASSETS, exist_ok=True)
    tex_by_guid = load_tex_cache()
    if args.only == "checklist":
        pack_checklist(tex_by_guid)
        return
    if args.only == "hourglass":
        pack_hourglass(tex_by_guid)
        return
    if args.only == "contract":
        pack_contract(tex_by_guid)
        return
    if args.only == "rg_ui":
        pack_rg_ui(tex_by_guid)
        return
    pack_hud_hp_extra(tex_by_guid)
    pack_super_fx()
    pack_mausoleum()
    pack_shmup_tutorial()
    pack_shop()
    pack_dice_gate()
    pack_checklist(tex_by_guid)
    pack_audio()
    print("OK: Todos los assets y audio extra de Isla 1 empaquetados.")


if __name__ == "__main__":
    main()
