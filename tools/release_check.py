"""Candado anti-regresiones y presupuesto de RAM PSP-1000 para CupheadRust.

Uso:
    python tools/release_check.py [--test] [--bands] [--skip-cover] [--min-free-kb N] [--no-write-manifest]

Verifica:
  1. Higiene del repositorio (VERSION, commit, cero marcadores de conflicto, LF en scripts).
  2. Presupuesto de RAM en PSP-1000 (24 MiB particion de usuario):
       free_kb = 24576 - (ELF text+data+bss + PSP_HEAP_SIZE_KB + PSP_MAIN_THREAD_STACK_SIZE_KB)
     Falla si Casual queda por debajo de 2420 KB (umbral Djimmi all=1 / Grim 0 lecturas)
     o Dev por debajo de 2250 KB (salvo override explicito con --min-free-kb).
  3. Integridad de binarios (PC, PSP Casual, PSP Dev), assets obligatorios (incl. cover_isle4.bin y .tab)
     y vigencia de mascaras cover*.bin (pack_cover.py --revisar).
  4. Pruebas unitarias de Rust (si se pasa --test) y bancos .bnd (si se pasa --bands).
  5. Genera builds/psp/BUILD_INFO.txt y builds/psp-dev/BUILD_INFO.txt con version, commit y RAM libre.
"""
from __future__ import annotations

import argparse
import datetime as dt
import pathlib
import re
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
PSP_USER_RAM_KB = 24 * 1024  # 24,576 KiB en PSP-1000
DEFAULT_MIN_FREE_CASUAL_KB = 2420  # Djimmi all=1 (0 lecturas) y Grim 0 lecturas en Casual
DEFAULT_MIN_FREE_DEV_KB = 2250     # Dev lleva ~148 KB extra de diagnostico/hitboxes

LF_FILES = [
    "platforms/psp/Makefile",
    "platforms/psp/pack.py",
    "tools/psp_ge_sim/run.sh",
]

REQUIRED_PSP_ASSETS = [
    "gu.idx",
    "cover.bin",
    "cover_isle2.bin",
    "cover_isle3.bin",
    "cover_isle4.bin",
    "cover_isle5.bin",
    "player_pose_ch.bin",
    "player_pose_mm.bin",
    "film_grain.bin",
    "super2_ch.bin",
    "super2_mm.bin",
    "super3_ch.bin",
    "super3_mm.bin",
    "audio/supers.bin",
    "dice_gate_w2.gu",
    "isle_cut_w2.bin",
    "isle_cut_w2_atlas_0.gu",
    "isle_cut_w3.bin",
    "isle_cut_w3_atlas_0.gu",
    "slime_nat.tab",
    "potato_nat.tab",
    "onion_nat.tab",
    "carrot_nat.tab",
    "radish_nat.tab",
    "dirt_nat.tab",
    "flower_nat.tab",
    "flower_puff_nat.tab",
    "frogs_nat.tab",
    "frogs_morph_nat.tab",
    "blimp_nat.tab",
    "blimp_extra_nat.tab",
    "blimp_mug_nat.tab",
    "w1_ent_nat.tab",
    "w1_obs_nat.tab",
    "w1_wat_nat.tab",
    "map_w1_nat_base_0.gu",
    "map_ui_common_nat.gu",
    "equip_card_nat_ch.gu",
    "equip_card_nat_mm.gu",
    "equip_icons_nat.gu",
    "map_ui_fader_nat.gu",
    "map_titles_w1_nat.gu",
    "map_titles_w2_nat.gu",
    "map_titles_w3_nat.gu",
    "map_titles_w4_nat.gu",
    "w4_nat.tab",
    "w4_nat_atlas_0.gu",
    "menu_ui.bnd",
    "ui_detail/iris_nat.gu",
    "film_splash_0.bin",
    "film_book_0.bin",
    "film_book_1.bin",
    "veggies_bg_nat.tab",
    "slime_bg_nat.tab",
    "frogs_bg_nat.tab",
    "flower_bg_nat.tab",
    "blimp_bg_nat.tab",
    "tutorial_nat.tab",
    "shop_nat.tab",
    "mausoleum_nat.tab",
    "mausoleum_nat_atlas_18.gu",
    "dice_gate_nat.tab",
    "shmup_tut_nat.tab",
    "forest_nat.tab",
    "forest_en_nat.tab",
    "tree_nat.tab",
    "tree_en_nat.tab",
    "forest.bnd",
    "tree.bnd",
    "djimmi.bnd",
    "djimmi.tab",
    "djimmi_dunes.bin",
    "djimmi_super.bnd",
    "clown.tab",
    "baroness.tab",
    "grim.tab",
    "wally.tab",
    "bee.tab",
    "pirate.tab",
    "mouse.tab",
    "mermaid.tab",
    "robot.tab",
    "sally.tab",
    "train.tab",
    "circus.tab",
    "funhouse.tab",
    "mountain.tab",
    "harbour.tab",
    "dice_rey.tab",
    "dice_booze.tab",
    "dice_chips.tab",
    "dice_cigar.tab",
    "dice_domino.tab",
    "dice_rabbit.tab",
    "dice_horse.tab",
    "dice_memory.tab",
    "dice_roulette.tab",
    "dice_eightball.tab",
    "sally.lz4",
    "train.lz4",
    "circus.lz4",
    "funhouse.lz4",
    "mountain.lz4",
    "harbour.lz4",
    "dice_rey.lz4",
    "dice_booze.lz4",
    "dice_chips.lz4",
    "dice_cigar.lz4",
    "dice_domino.lz4",
    "dice_rabbit.lz4",
    "dice_horse.lz4",
    "dice_memory.lz4",
    "dice_roulette.lz4",
    "dice_eightball.lz4",
    "audio/bgm_world1.wav",
    "audio/bgm_world2.wav",
    "audio/bgm_world3.wav",
    "audio/bgm_world4.wav",
    "audio/bgm_world1_piano.wav",
    "audio/bgm_world2_piano.wav",
    "audio/bgm_world3_piano.wav",
    "audio/bgm_world4_piano.wav",
    "audio/bgm_house_piano.wav",
    "audio/bgm_barbershop.wav",
    "audio/fight21.bin",
    "audio/fight23.bin",
    "audio/fight24.bin",
    "audio/fight26.bin",
    "audio/fight28.bin",
    "audio/fight29.bin",
    "audio/fight30.bin",
    "audio/fight31.bin",
    "audio/fight32.bin",
    "audio/fight33.bin",
    "audio/fight34.bin",
    "audio/fight35.bin",
    "audio/fight36.bin",
    "audio/fight37.bin",
    "audio/bgm_king_dice.wav",
]


def run(cmd: list[str], cwd: pathlib.Path | None = None) -> subprocess.CompletedProcess[str]:
    return subprocess.run(cmd, cwd=cwd, capture_output=True, text=True)


def read_version() -> str:
    p = ROOT / "VERSION"
    if not p.is_file():
        return "0.0.0-missing"
    return p.read_text(encoding="utf-8").strip()


def git_info() -> tuple[str, bool, str]:
    sha = run(["git", "-C", str(ROOT), "rev-parse", "--short", "HEAD"]).stdout.strip() or "nogit"
    branch = run(["git", "-C", str(ROOT), "rev-parse", "--abbrev-ref", "HEAD"]).stdout.strip() or "?"
    dirty = bool(run(["git", "-C", str(ROOT), "status", "--porcelain"]).stdout.strip())
    return sha, dirty, branch


def parse_psp_heap_stack() -> tuple[int, int]:
    txt = (ROOT / "platforms/psp/main.cpp").read_text(encoding="utf-8", errors="replace")
    m_heap = re.search(r"PSP_HEAP_SIZE_KB\((\d+)\)", txt)
    m_stack = re.search(r"PSP_MAIN_THREAD_STACK_SIZE_KB\((\d+)\)", txt)
    if not m_heap or not m_stack:
        raise RuntimeError("No se encontraron PSP_HEAP_SIZE_KB / PSP_MAIN_THREAD_STACK_SIZE_KB en platforms/psp/main.cpp")
    return int(m_heap.group(1)), int(m_stack.group(1))


def elf_size_bytes(elf_name: str) -> tuple[int, int, int, int] | None:
    elf_path = ROOT / "platforms/psp" / elf_name
    if not elf_path.is_file():
        return None
    cmd = [
        "wsl", "-d", "Ubuntu-24.04", "-e", "bash", "-lc",
        f'export PATH="/opt/pspdev/bin:$PATH"; psp-size "/mnt/d/CupheadProyecto/Unificado/CupheadRustByYisusFP/platforms/psp/{elf_name}"',
    ]
    res = run(cmd)
    if res.returncode != 0:
        return None
    lines = [l.strip() for l in res.stdout.splitlines() if l.strip()]
    if len(lines) < 2:
        return None
    cols = lines[1].split()
    return int(cols[0]), int(cols[1]), int(cols[2]), int(cols[3])


def check_conflict_markers() -> list[str]:
    bad: list[str] = []
    for pat in ("^<<<<<<< ", "^>>>>>>> "):
        res = run(["git", "-C", str(ROOT), "grep", "-l", pat])
        if res.returncode == 0 and res.stdout.strip():
            bad.extend(res.stdout.strip().splitlines())
    return sorted(set(bad))


def check_lf_files() -> list[str]:
    bad: list[str] = []
    for rel in LF_FILES:
        p = ROOT / rel
        if p.is_file() and b"\r" in p.read_bytes():
            bad.append(rel)
    return bad


def check_psp_assets() -> tuple[list[str], list[str]]:
    base = ROOT / "builds/psp/assets"
    missing = [rel for rel in REQUIRED_PSP_ASSETS if not (base / rel).is_file()]
    # Las hojas del titulo y los menus llevan en el nombre el prefijo de menu_tiles.h: con otras se ven borrosos.
    tiles = (ROOT / "platforms/psp/menu_tiles.h").read_text(encoding="ascii")
    prefix, count = re.search(r'menu_prefix\[\]="([^"]+)"', tiles)[1], int(re.search(r"menu_native=(\d+)", tiles)[1])
    missing += [f"ui_detail/{prefix}{k}.gu" for k in range(count) if not (base / f"ui_detail/{prefix}{k}.gu").is_file()]
    warnings: list[str] = []
    for lang_file in ("text_es_la.bin", "text_es_eu.bin"):
        if not (base / lang_file).is_file():
            warnings.append(f"Falta {lang_file} (textos en espanol aun no generados por pack.py)")
    return missing, warnings


def check_cover_masks() -> tuple[bool, str]:
    res = run([sys.executable, str(ROOT / "platforms/psp/pack_cover.py"), "--revisar"], cwd=ROOT)
    out = (res.stdout + "\n" + res.stderr).strip()
    changed = [l.strip() for l in out.splitlines() if "cambia" in l.lower() or "falta" in l.lower()]
    if res.returncode != 0 or changed:
        detail = "; ".join(changed[:4]) if changed else (out.splitlines()[-1] if out else f"rc={res.returncode}")
        return False, detail
    equal = [l.strip() for l in out.splitlines() if l.strip().endswith("igual")]
    return True, f"{len(equal)}/4 cover*.bin vigentes"


def check_band_banks() -> tuple[bool, str]:
    res = run([sys.executable, str(ROOT / "platforms/psp/pack_bands.py"), "--revisar"], cwd=ROOT)
    out = (res.stdout + "\n" + res.stderr).strip()
    if res.returncode != 0:
        detail = out.splitlines()[-1] if out else f"rc={res.returncode}"
        return False, detail
    totals = re.findall(r"Total\s+(\d+)", out)
    return True, f"{'+'.join(totals)} paginas .bnd identicas" if totals else "OK"


def run_rust_tests() -> tuple[bool, str]:
    res = run([
        "cargo", "test", "--offline", "--release",
        "--manifest-path", str(ROOT / "core/Cargo.toml"), "--lib",
    ])
    out = res.stdout + "\n" + res.stderr
    m = re.findall(r"test result:.*", out)
    summary = m[-1] if m else "(sin resumen)"
    ok = ("0 failed" in summary) and ("ok." in summary)
    return ok, summary


def write_manifest(dest: pathlib.Path, version: str, sha: str, dirty: bool, branch: str,
                   edition: str, elf_stats: tuple[int, int, int, int] | None,
                   heap_kb: int, stack_kb: int, free_kb: int | None,
                   passed: bool, blockers: list[str]) -> None:
    if not dest.parent.is_dir():
        return
    now = dt.datetime.now().strftime("%Y-%m-%d %H:%M:%S")
    lines = [
        f"VERSION={version}",
        f"GIT_SHA={sha}{'-dirty' if dirty else ''}",
        f"BRANCH={branch}",
        f"EDITION={edition}",
        f"TIMESTAMP={now}",
        f"CHECK={'PASS' if passed else 'FAIL'}",
    ]
    if elf_stats:
        t, d, b, tot = elf_stats
        lines.append(f"ELF_TEXT_B={t}")
        lines.append(f"ELF_DATA_B={d}")
        lines.append(f"ELF_BSS_B={b}")
        lines.append(f"ELF_TOTAL_KB={tot // 1024}")
        lines.append(f"PSP_HEAP_KB={heap_kb}")
        lines.append(f"PSP_STACK_KB={stack_kb}")
        lines.append(f"PSP1000_EST_FREE_KB={free_kb}")
    if blockers:
        lines.append("BLOCKERS=" + " | ".join(blockers))
    dest.write_text("\n".join(lines) + "\n", encoding="utf-8")


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--test", action="store_true", help="Ejecutar suite completa de cargo test --release")
    ap.add_argument("--bands", action="store_true", help="Verificar integridad bit a bit de todos los .bnd (pack_bands.py --revisar)")
    ap.add_argument("--skip-cover", action="store_true", help="Omitir pack_cover.py --revisar")
    ap.add_argument("--min-free-kb", type=int, default=None,
                    help=f"Anula el minimo de RAM libre para ambas ediciones (por defecto Casual={DEFAULT_MIN_FREE_CASUAL_KB} KB, Dev={DEFAULT_MIN_FREE_DEV_KB} KB)")
    ap.add_argument("--no-write-manifest", action="store_true", help="No escribir BUILD_INFO.txt en builds/psp*")
    args = ap.parse_args()

    version = read_version()
    sha, dirty, branch = git_info()
    heap_kb, stack_kb = parse_psp_heap_stack()

    blockers: list[str] = []
    warnings: list[str] = []

    print(f"=== CupheadRust Release Check: v{version} ({sha}{'-dirty' if dirty else ''}, rama {branch}) ===")
    if dirty:
        warnings.append("Arbol de git con cambios sin commitear (dirty)")

    bad_conflicts = check_conflict_markers()
    if bad_conflicts:
        blockers.append(f"Marcadores de conflicto en: {', '.join(bad_conflicts)}")

    bad_lf = check_lf_files()
    if bad_lf:
        blockers.append(f"Finales CRLF prohibidos en: {', '.join(bad_lf)}")

    # Presupuesto RAM PSP-1000 (umbrales por edicion: Casual >= 2420 KB para Djimmi all=1 y Grim; Dev >= 2250 KB)
    elf_results: dict[str, tuple[tuple[int, int, int, int] | None, int | None]] = {}
    editions = (
        ("PSP-Casual", "CupheadRustPSP.elf", args.min_free_kb if args.min_free_kb is not None else DEFAULT_MIN_FREE_CASUAL_KB),
        ("PSP-Dev", "CupheadRustDev.elf", args.min_free_kb if args.min_free_kb is not None else DEFAULT_MIN_FREE_DEV_KB),
    )
    for edition, elf_name, min_kb in editions:
        stats = elf_size_bytes(elf_name)
        if not stats:
            warnings.append(f"No se encontro {elf_name} (compila build_psp.bat both para medir RAM)")
            elf_results[edition] = (None, None)
            continue
        t, d, b, tot = stats
        tot_kb = (tot + 1023) // 1024
        used_kb = tot_kb + heap_kb + stack_kb
        free_kb = PSP_USER_RAM_KB - used_kb
        elf_results[edition] = (stats, free_kb)
        status = "OK" if free_kb >= min_kb else "FAIL"
        print(f"  [{status}] {edition}: ELF={tot_kb} KB (text={t//1024} data={d//1024} bss={b//1024}) "
              f"+ heap={heap_kb} KB + stack={stack_kb} KB = {used_kb} / {PSP_USER_RAM_KB} KB "
              f"-> {free_kb} KB libres (minimo {min_kb} KB)")
        if free_kb < min_kb:
            blockers.append(f"{edition} solo deja {free_kb} KB libres en PSP-1000 (minimo {min_kb} KB)")

    # Binarios
    for label, rel in (
        ("PC exe", "builds/pc/cuphead_demake.exe"),
        ("PSP Casual EBOOT", "builds/psp/EBOOT.PBP"),
        ("PSP Dev EBOOT", "builds/psp-dev/EBOOT.PBP"),
    ):
        p = ROOT / rel
        if p.is_file():
            print(f"  [OK] {label}: {p.stat().st_size:,} B")
        else:
            warnings.append(f"Falta binario {rel}")

    # Assets PSP
    missing_assets, asset_warns = check_psp_assets()
    warnings.extend(asset_warns)
    if missing_assets:
        blockers.append(f"Faltan {len(missing_assets)} assets PSP: {', '.join(missing_assets[:8])}")
    else:
        print(f"  [OK] Assets PSP obligatorios: {len(REQUIRED_PSP_ASSETS)}/{len(REQUIRED_PSP_ASSETS)}")

    # Vigencia de mascaras cover*.bin
    if not args.skip_cover:
        cov_ok, cov_msg = check_cover_masks()
        print(f"  [{'OK' if cov_ok else 'FAIL'}] Mascaras cover*.bin: {cov_msg}")
        if not cov_ok:
            blockers.append(f"cover*.bin desactualizados ({cov_msg}) — regenera con python platforms/psp/pack_cover.py")

    # Integridad de bancos .bnd (opcional con --bands)
    if args.bands:
        bnd_ok, bnd_msg = check_band_banks()
        print(f"  [{'OK' if bnd_ok else 'FAIL'}] Bancos .bnd: {bnd_msg}")
        if not bnd_ok:
            blockers.append(f"Bancos .bnd desincronizados ({bnd_msg}) — regenera con python platforms/psp/pack_bands.py")

    # Rust tests
    if args.test:
        print("  [...] Ejecutando cargo test --offline --release --lib ...")
        ok, summary = run_rust_tests()
        print(f"  [{'OK' if ok else 'FAIL'}] Rust tests: {summary}")
        if not ok:
            blockers.append(f"Pruebas Rust fallaron: {summary}")

    passed = len(blockers) == 0

    if not args.no_write_manifest:
        write_manifest(ROOT / "builds/psp/BUILD_INFO.txt", version, sha, dirty, branch,
                       "PSP-Casual", elf_results["PSP-Casual"][0], heap_kb, stack_kb,
                       elf_results["PSP-Casual"][1], passed, blockers)
        write_manifest(ROOT / "builds/psp-dev/BUILD_INFO.txt", version, sha, dirty, branch,
                       "PSP-Dev", elf_results["PSP-Dev"][0], heap_kb, stack_kb,
                       elf_results["PSP-Dev"][1], passed, blockers)

    if warnings:
        print("\nAvisos:")
        for w in warnings:
            print(f"  - {w}")
    if blockers:
        print("\nBLOQUEADORES (release_check FALLO):")
        for bl in blockers:
            print(f"  ! {bl}")
        return 1

    print("\nRESULTADO: PASS (lista para desplegar/etiquetar).")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
