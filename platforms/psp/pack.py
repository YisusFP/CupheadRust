"""Build the PSP atlas cache from the project's existing textures and sound bank."""
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import re
from pack_sfx import build_banks
import shutil
import subprocess
import sys
import struct
import wave
import numpy as np
from PIL import Image

HERE = Path(__file__).resolve().parent
SOURCE = HERE.parents[1] / "assets"
OUT = HERE.parents[1] / "builds" / "psp" / "assets"
GROUPS = ("cuphead ui explo slime_bg "
          "devil_bg devil_bg2 devil_p1 "
          "devil_p3 weapons super_fx").split()
SINGLE = ("hud_atlas hud_mm_cards frogs_slot frogs_slot_flash player_scared_atlas hud_hp_extra "
          "hud_weapon_0 hud_weapon_1 hud_weapon_2 hud_weapon_3 hud_weapon_4 hud_weapon_5 "
          "hud_weapon_6 hud_weapon_7").split()
MUSIC = "veggies slime frogs flower flying_blimp devil_p1 devil_p3 clown baroness djimmi grim bee wally pirate mouse mermaid robot sally train circus funhouse mountain harbour kings_court king_dice casino_1 casino_2 casino_3".split()


def convert(path):
    target = OUT / path.relative_to(SOURCE).with_suffix(".gu")
    target.parent.mkdir(parents=True, exist_ok=True)
    if target.exists() and target.stat().st_mtime > path.stat().st_mtime and target.stat().st_size >= 1040:
        return
    with Image.open(path) as source:
        # Iconos de arma: a la mitad (40x40, el tamano en pantalla) caben en un hueco pequeno de la cache.
        encode_gu(source, target, 2 if path.name.startswith("hud_weapon_") else 1)


def swizzle(indexed):
    """GU_PSM_T8: bloques de 16 bytes x 8 filas para la cache del GE."""
    w, h = indexed.size
    return np.asarray(indexed).reshape(h//8, 8, w//16, 16).transpose(0, 2, 1, 3).tobytes()


def encode_gu(source, target, shrink=1):
    w, h = source.size
    tw = max(16, min(512, 1 << (w-1).bit_length()) // shrink)
    th = max(8, min(512, 1 << (h-1).bit_length()) // shrink)
    rgba = source.convert("RGBA")
    if (w, h) != (tw, th):
        rgba = rgba.resize((tw, th), Image.Resampling.LANCZOS)
    indexed = rgba.quantize(256, method=Image.Quantize.FASTOCTREE)
    palette = bytes(indexed.getpalette("RGBA")).ljust(1024, b"\0")
    assert len(palette) == 1024
    tmp = target.with_suffix(".part")
    tmp.write_bytes(struct.pack("<4s4H4x", b"GU01", w, h, tw, th) + palette + swizzle(indexed))
    tmp.replace(target)


def pack_player_hold():
    """Paleta y pixeles de platforms/psp/player_hold.h: solo las filas que usa shared/player_hold_atlas.h."""
    header = (SOURCE.parent / "shared/player_hold_atlas.h").read_text(encoding="utf8")
    rows = int(re.search(r"PLAYER_HOLD_ROWS = (\d+)", header)[1])
    for hero in ("ch", "mm"):
        with Image.open(SOURCE / f"player_hold_{hero}.png") as source:
            rgba = source.convert("RGBA").resize((512, 256), Image.Resampling.LANCZOS)
        indexed = rgba.quantize(256, method=Image.Quantize.FASTOCTREE)
        palette = bytes(indexed.getpalette("RGBA")).ljust(1024, b"\0")
        (OUT / f"player_hold_{hero}.t8").write_bytes(palette + swizzle(indexed)[:512 * rows])


# Boss-exclusive sheets stored in <boss>.bnd/.lz4 (never loaded outside their stage).
BOSS_PACKED = {
    "slime": ("slime_nat_atlas_", "slime_bg_nat_atlas_"),
    "veggies": ("potato_nat_atlas_", "onion_nat_atlas_", "carrot_nat_atlas_", "radish_nat_atlas_", "dirt_nat_atlas_", "veggies_bg_nat_atlas_"),
    "flower": ("flower_nat_atlas_", "flower_puff_nat_atlas_", "flower_bg_nat_atlas_"),
    "frogs": ("frogs_nat_atlas_", "frogs_morph_nat_atlas_", "frogs_bg_nat_atlas_"),
    "blimp": ("blimp_nat_atlas_", "blimp_extra_nat_atlas_", "blimp_bg_nat_atlas_"),
    "forest": ("forest_nat_atlas_", "forest_en_nat_atlas_"),
    "tree": ("tree_nat_atlas_", "tree_en_nat_atlas_"),
    "clown": ("clown_atlas_", "clown_bg_atlas_"),
    "baroness": ("baroness_atlas_", "baroness_bg_atlas_"),
    "grim": ("grim_atlas_", "grim_bg_atlas_"),
    "bee": ("bee_atlas_", "bee_bg_atlas_"),
    "wally": ("wally_atlas_", "wally_bg_atlas_"),
    "pirate": ("pirate_atlas_", "pirate_bg_atlas_"),
    "mouse": ("mouse_atlas_", "mouse_bg_atlas_"),
    "mermaid": ("mermaid_atlas_", "mermaid_bg_atlas_"),
    "robot": ("robot_atlas_", "robot_bg_atlas_"),
    "sally": ("sally_atlas_", "sally_bg_atlas_"),
    "train": ("train_atlas_", "train_bg_atlas_"),
    "circus": ("circus_atlas_",),
    "funhouse": ("funhouse_atlas_",),
    "mountain": ("mountain_atlas_",),
    "harbour": ("harbour_atlas_",),
    "dice_rey": ("dice_rey_atlas_", "dice_rey_bg_atlas_"),
    "dice_booze": ("dice_booze_atlas_", "dice_booze_bg_atlas_"),
    "dice_chips": ("dice_chips_atlas_", "dice_chips_bg_atlas_"),
    "dice_cigar": ("dice_cigar_atlas_", "dice_cigar_bg_atlas_"),
    "dice_domino": ("dice_domino_atlas_", "dice_domino_bg_atlas_"),
    "dice_rabbit": ("dice_rabbit_atlas_", "dice_rabbit_bg_atlas_"),
    "dice_horse": ("dice_horse_atlas_", "dice_horse_bg_atlas_"),
    "dice_memory": ("dice_memory_atlas_", "dice_memory_bg_atlas_"),
    "dice_roulette": ("dice_roulette_atlas_", "dice_roulette_bg_atlas_"),
    "dice_eightball": ("dice_eightball_atlas_", "dice_eightball_bg_atlas_"),
}


def packed_in_banks(out=OUT):
    from pack_bands import fnv
    excluded = set()
    hd = out / "devil_hd.bnd"
    if hd.is_file():
        data = hd.read_bytes()
        if data[:4] == b"HDB1":
            count = struct.unpack_from("<I", data, 4)[0]
            hashes = {h for h, _, _ in struct.iter_unpack("<3I", data[8:8 + 12 * count])}
            for file in out.glob("*.gu"):
                rel = f"assets/{file.name}"
                if fnv(rel.encode()) in hashes:
                    excluded.add(rel)
    for boss, prefixes in BOSS_PACKED.items():
        bank = next((out / f"{boss}.{ext}" for ext in ("bnd", "lz4") if (out / f"{boss}.{ext}").is_file()), None)
        if not bank:
            continue
        data = bank.read_bytes()
        if data[:4] == b"DLZ3":
            count, start = struct.unpack_from("<I", data, 4)[0], 20
        elif data[:4] == b"DLZ1":
            count, start = struct.unpack_from("<I", data, 4)[0], 8
        else:
            continue
        wanted = tuple("assets/" + p for p in prefixes)
        for i in range(count):
            name = data[start + i * 88:start + i * 88 + 64].split(b"\0", 1)[0].decode()
            if name.startswith(wanted):
                excluded.add(name)
    return excluded


def write_index(excluded=None, out=OUT):
    if excluded is None:
        excluded = packed_in_banks(out)
    entries = []
    skipped = 0
    for file in sorted(out.rglob("*.gu"), key=lambda f: f.relative_to(out).as_posix()):
        rel = "assets/" + file.relative_to(out).as_posix()
        if rel in excluded:
            skipped += 1
            continue
        path = rel.encode()
        with file.open("rb") as src:
            header = src.read(16)
        if len(path) >= 64 or len(header) != 16 or header[:4] != b"GU01":
            raise ValueError(file)
        entries.append(path.ljust(64, b"\0") + header)
    idx = out / "gu.idx"
    tmp = idx.with_suffix(".part")
    tmp.write_bytes(struct.pack("<4sI", b"GUI1", len(entries)) + b"".join(entries))
    tmp.replace(idx)
    print(f"gu.idx: {len(entries)} entradas ({skipped} omitidas por estar en .bnd)")
    return len(entries), skipped


def main():
    if OUT.is_symlink() or getattr(OUT, "is_junction", lambda: False)() or OUT.resolve() == SOURCE.resolve():
        raise SystemExit("builds/psp/assets debe ser un directorio independiente")
    (OUT / "audio").mkdir(parents=True, exist_ok=True)
    from pack_native_fonts import build as build_fonts
    build_fonts(OUT / "fonts")
    from pack_hourglass import pack_hourglass
    pack_hourglass(SOURCE, OUT)
    pack_player_hold()
    from pack_player_pose import build as build_player_pose
    build_player_pose(OUT)
    pages = [SOURCE / (name + ".png") for name in SINGLE]
    if (SOURCE / "psp_blue_flash.png").is_file():
        pages.append(SOURCE / "psp_blue_flash.png")
    for group in GROUPS:
        header = SOURCE.parent / "shared" / (group + "_atlas.h")
        count = int(re.search(r'ATLAS_PAGES\s*=\s*(\d+)', header.read_text(encoding="utf8"))[1])
        ext = "qoi" if group.startswith("devil_") or group in ("blimp", "flower") else "png"
        pages.extend(SOURCE / f"{group}_atlas_{i}.{ext}" for i in range(count))
    from pack_map_ui_native import ALL_PACKED_STEMS as MAP_UI_PACKED
    for folder in ("title_menu", "intro_cutscene", "fonts", "map_ui"):
        if folder == "map_ui":
            pages.extend(p for p in (SOURCE / folder).glob("*.png") if p.stem not in MAP_UI_PACKED)
        else:
            pages.extend((SOURCE / folder).glob("*.png"))
    for prefix in ("rg_ui_", "winscreen_", "death_card_", "map_", "end_atlas", "contract_", "equip_", "shop_", "tutorial_",
                   "house_", "mausoleum_", "dice_gate_", "shmup_"):
        pages.extend(p for p in SOURCE.glob(prefix + "*.png") if not p.name.startswith((
            "map_w1_base_", "map_w1_top_", "map_w4_", "equip_atlas_",
            "tutorial_atlas_", "shop_atlas_", "shop_extra_", "mausoleum_atlas_", "mausoleum_rays", "dice_gate_atlas_", "shmup_tut_atlas_",
        )))
    missing = [p.name for p in pages if not p.is_file()]
    if missing:
        raise SystemExit(str(missing))
    with ThreadPoolExecutor(4) as pool:
        list(pool.map(convert, pages))
    from pack_isle1_native import build as build_isle1_native
    build_isle1_native(OUT)
    from pack_plane_bombs import build as build_plane_bombs
    build_plane_bombs(OUT)
    from pack_isle1_bg_native import build as build_isle1_bg_native
    build_isle1_bg_native(OUT)
    from pack_world1_native import build as build_world1_native
    build_world1_native(OUT)
    from pack_world4_native import build as build_world4_native
    build_world4_native(OUT)
    from pack_map_ui_native import build as build_map_ui_native
    build_map_ui_native(OUT)
    from pack_equip_native import build as build_equip_native
    build_equip_native(OUT)
    from pack_menu_native import build as build_menu_native
    build_menu_native(OUT)  # Despues de las letras: el banco del titulo lleva dos.
    from pack_isle1_rooms_native import build as build_isle1_rooms_native
    build_isle1_rooms_native(OUT)
    from pack_shop import build as build_shop
    build_shop(OUT)
    from pack_mausoleum import build as build_mausoleum
    build_mausoleum(OUT)
    if sys.path[0] != str(HERE):
        sys.path.insert(0, str(HERE))
    from pack_isle_cutscenes import build as build_isle_cutscenes
    build_isle_cutscenes(OUT)
    from pack_isle1_rg_native import build as build_isle1_rg_native
    build_isle1_rg_native(OUT)
    if (SOURCE / "super2_fx_0.png").is_file():
        from pack_supers import build as build_supers
        build_supers(OUT)
    if (SOURCE / "clown_atlas_0.png").is_file():
        from pack_clown import build as build_clown
        build_clown(OUT)
    if (SOURCE / "baroness_atlas_0.png").is_file():
        from pack_baroness import build as build_baroness
        build_baroness(OUT)
    if (SOURCE / "djimmi_atlas_0.qoi").is_file():
        from pack_djimmi import build as build_djimmi
        from pack_djimmi_dunes import build as build_dunes
        build_djimmi(OUT)
        build_dunes(OUT)
    if (SOURCE / "grim_atlas_0.png").is_file():
        from pack_grim import build as build_grim
        build_grim(OUT)
    if (SOURCE / "bee_atlas_0.qoi").is_file():
        from pack_bee import build as build_bee
        build_bee(OUT)
    if (SOURCE / "wally_atlas_0.png").is_file():
        from pack_wally import build as build_wally
        build_wally(OUT)
    if (SOURCE / "pirate_atlas_0.qoi").is_file():
        from pack_pirate import build as build_pirate
        build_pirate(OUT)
    if (SOURCE / "mouse_atlas_0.qoi").is_file():
        from pack_mouse import build as build_mouse
        build_mouse(OUT)
    if (SOURCE / "mermaid_atlas_0.qoi").is_file():
        from pack_mermaid import build as build_mermaid
        build_mermaid(OUT)
    if (SOURCE / "robot_atlas_0.qoi").is_file():
        from pack_robot import build as build_robot
        build_robot(OUT)
    if (SOURCE / "sally_atlas_0.qoi").is_file():
        from pack_sally import build as build_sally
        build_sally(OUT)
    if (SOURCE / "train_atlas_0.qoi").is_file():
        from pack_train import build as build_train
        build_train(OUT)
    if (SOURCE / "circus_atlas_0.qoi").is_file():
        from pack_circus import build as build_circus
        build_circus(OUT)
    if (SOURCE / "funhouse_atlas_0.qoi").is_file():
        # Aparte: pack_funhouse.py y pack_mountain.py reutilizan el mismo modulo con sus propios valores.
        subprocess.run([sys.executable, str(HERE / "pack_funhouse.py"), str(OUT)], check=True)
    if (SOURCE / "mountain_atlas_0.qoi").is_file():
        from pack_mountain import build as build_mountain
        build_mountain(OUT)
    if (SOURCE / "harbour_atlas_0.qoi").is_file():
        from pack_harbour import build as build_harbour
        build_harbour(OUT)
    if (SOURCE / "dice_rey_atlas_0.qoi").is_file():
        from pack_dice_rey import build as build_dice_rey
        build_dice_rey(OUT)
    if (SOURCE / "dice_booze_atlas_0.qoi").is_file():
        from pack_dice_booze import build as build_dice_booze
        build_dice_booze(OUT)
    if (SOURCE / "dice_chips_atlas_0.qoi").is_file():
        from pack_dice_chips import build as build_dice_chips
        build_dice_chips(OUT)
    if (SOURCE / "dice_cigar_atlas_0.qoi").is_file():
        from pack_dice_cigar import build as build_dice_cigar
        build_dice_cigar(OUT)
    if (SOURCE / "dice_domino_atlas_0.qoi").is_file():
        from pack_dice_domino import build as build_dice_domino
        build_dice_domino(OUT)
    if (SOURCE / "dice_rabbit_atlas_0.qoi").is_file():
        from pack_dice_rabbit import build as build_dice_rabbit
        build_dice_rabbit(OUT)
    if (SOURCE / "dice_horse_atlas_0.qoi").is_file():
        from pack_dice_horse import build as build_dice_horse
        build_dice_horse(OUT)
    if (SOURCE / "dice_memory_atlas_0.qoi").is_file():
        from pack_dice_memory import build as build_dice_memory
        build_dice_memory(OUT)
    if (SOURCE / "dice_roulette_atlas_0.qoi").is_file():
        from pack_dice_roulette import build as build_dice_roulette
        build_dice_roulette(OUT)
    if (SOURCE / "dice_eightball_atlas_0.qoi").is_file():
        from pack_dice_eightball import build as build_dice_eightball
        build_dice_eightball(OUT)
    from pack_devil_cache import build as build_devil_cache
    build_devil_cache(OUT)
    # Independent row bands of the same pages, so a miss decodes only what is drawn.
    from pack_bands import build as build_bands
    build_bands(OUT, HERE.parents[1] / "builds" / "psp-fast" / "assets")
    # Bundle active Devil HQ detail packs (skip legacy hq_head_v1 superseded by head_v2).
    devil_detail_sources = (
        ("psp-actors-test", "actor_v1_*.gu"),
        ("psp-attack-test", "atk_v1_*.gu"),
        ("psp-cry-test", "cry_v1_*.gu"),
        ("psp-ear-test", "head_v2_*.gu"),
        ("psp-scenes-test", "scene_v1_*.gu"),
    )
    copied_detail = 0
    for folder, pattern in devil_detail_sources:
        src_dir = HERE.parents[1] / "builds" / folder / "assets"
        if not src_dir.is_dir():
            continue
        for src in sorted(src_dir.glob(pattern)):
            dest = OUT / src.name
            if not dest.exists() or dest.stat().st_size != src.stat().st_size or dest.stat().st_mtime < src.stat().st_mtime:
                shutil.copy2(src, dest)
                copied_detail += 1
    from pack_devil_props import build as build_devil_props
    from pack_devil_bg_hq import build as build_devil_bg_hq
    from pack_devil_hd import build as build_devil_hd
    if not (OUT / "devil_props_v1_0.gu").is_file() or not (HERE / "devil_props_tiles.inc").is_file():
        build_devil_props(OUT)
    if not (OUT / "devil_bghq_v1_0.gu").is_file() or not (HERE / "devil_bg_tiles.inc").is_file():
        build_devil_bg_hq(OUT)
    if not (OUT / "devil_hd_v1_0.gu").is_file() or not (HERE / "devil_hd_tiles.inc").is_file():
        build_devil_hd(OUT)
    if copied_detail:
        print(f"PSP Devil detail packs copied: {copied_detail} pages")
    build_banks(SOURCE, OUT)
    from pack_film_grain import build as build_film_grain
    build_film_grain(OUT)
    # Logo del arranque a pantalla completa (film.h). El libro sale de Unity: pack_film.py salida <Assets>.
    if not (OUT / "film_splash_0.bin").is_file():
        try:
            from pack_film import splash, write
            write(OUT, "splash", list(splash(SOURCE)))
        except ImportError as error:
            print(f"Sin film_splash_0.bin ({error}): el logo usa las hojas normales")
    if not (OUT / "film_book_0.bin").is_file():
        print("Falta film_book_*.bin: el libro usa las hojas de baja resolucion")
    # Lighter sheets for the distant scenery. Before cover.bin, which describes them too.
    from pack_far import build as build_far
    build_far(OUT)
    from pack_devil_dragon import build as build_dragon
    if not (OUT / "trans_v1_0.gu").is_file():
        build_dragon(OUT)
    # The Devil's loose sheets in one file: opening each of them took longer than reading it.
    from pack_hd_bank import build as build_hd_bank
    hd_bank = build_hd_bank(OUT)
    if hd_bank:
        (OUT / "devil_hd.bnd").write_bytes(hd_bank)
    write_index()
    # Which parts of those sheets are empty or opaque (occlusion.h). After the loose detail packs.
    from pack_cover import build as build_cover
    (OUT / "cover.bin").write_bytes(build_cover(OUT))
    (OUT / "cover_isle2.bin").write_bytes(build_cover(OUT, 1))
    (OUT / "cover_isle3.bin").write_bytes(build_cover(OUT, 2))
    (OUT / "cover_isle4.bin").write_bytes(build_cover(OUT, 3))
    (OUT / "cover_isle5.bin").write_bytes(build_cover(OUT, 4))
    audio = {f"bgm_{track}.wav" for track in MUSIC}
    bank = (HERE / "sound_bank.cpp").read_text(encoding="utf8")
    for name in re.findall(r'"assets/audio/([^"]+\.wav)"', bank):
        if "%" not in name:
            audio.add(name)
    for count, pattern, start in re.findall(r'load_variant_set\([^,]+, (\d+), "[^"]+", "assets/audio/([^"]+)", (\d+)\)', bank):
        audio.update(pattern % i for i in range(int(start), int(start)+int(count)-1))
    for track in "title title_alt title_inst intro_cutscene world1 world1_piano world2 world2_piano world3 world3_piano world4 world4_piano barbershop house house_piano shop tutorial forest tree mausoleum mausoleum_win dicegate_full dicegate_empty".split():
        audio.add("bgm_" + track + ".wav")
    for module in "title_menu intro_cutscene worldmap house_tutorial shop_scene equip_menu".split():
        code = (SOURCE.parent / "shared" / (module+".cpp")).read_text(encoding="utf8")
        for pattern in re.findall(r'"assets/audio/([^"]+\.wav)"', code):
            matches = list((SOURCE / "audio").glob(re.sub(r"%[0-9]*d", "*", pattern)))
            audio.update(p.name for p in matches)
    for pattern in ("sfx_win_*", "sfx_vinyl_scratch*", "sfx_maus_*", "sfx_dice_*", "vo_results_*", "bgm_winscreen",
                    "sfx_jump_0[23]", "sfx_dash_0[23]", "sfx_parry_02", "sfx_land_02"):
        audio.update(w.name for w in (SOURCE/"audio").glob(pattern+".wav"))
    for name in sorted(audio):
        src = SOURCE / "audio" / name
        with wave.open(str(src)) as f:
            native = f.getparams()[:3] == (2, 2, 22050)
        dest = OUT / "audio" / name
        if not dest.exists() or dest.stat().st_mtime != src.stat().st_mtime:
            if native:
                shutil.copy2(src, dest)
            else:
                subprocess.run(["ffmpeg","-v","error","-y","-i",str(src),"-ac","2","-ar","22050","-c:a","pcm_s16le",str(dest)],check=True)
                shutil.copystat(src,dest)
    print(f"PSP: {len(pages)} texturas GU y {len(audio)} WAV")


if __name__ == "__main__":
    main()

