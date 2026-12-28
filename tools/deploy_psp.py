"""Despliegue seguro a PSP por USB (respeta partidas, controles, logs y respalda EBOOT previo).

Uso:
    python tools/deploy_psp.py [--drive E:] [--edition both|dev|casual] [--allow-failing-ram]

Reglas de seguridad:
  - Detecta la unidad removible con PSP\\GAME.
  - Verifica builds/psp/BUILD_INFO.txt; bloquea si CHECK=FAIL salvo --allow-failing-ram.
  - Nunca borra ni toca isla1.dat, isla1.bak, buttons.dat, buttons.bak, 00_LOGS ni *.csv/*.log.
  - Respalda el EBOOT.PBP anterior como EBOOT-pre-<version|fecha>.bak antes de sobrescribir.
  - Copia EBOOT.PBP, BUILD_INFO.txt y sincroniza assets/ con robocopy /E /FFT (sin /MIR).
"""
from __future__ import annotations

import argparse
import datetime as dt
import pathlib
import shutil
import string
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]


def find_psp_drive() -> pathlib.Path | None:
    for letter in string.ascii_uppercase[3:]:
        p = pathlib.Path(f"{letter}:/PSP/GAME")
        if p.is_dir():
            return pathlib.Path(f"{letter}:/")
    return None


def parse_manifest(p: pathlib.Path) -> dict[str, str]:
    out: dict[str, str] = {}
    if not p.is_file():
        return out
    for line in p.read_text(encoding="utf-8", errors="replace").splitlines():
        if "=" in line:
            k, v = line.split("=", 1)
            out[k.strip()] = v.strip()
    return out


def deploy_one(src_dir: pathlib.Path, assets_src: pathlib.Path, dst_dir: pathlib.Path, label: str) -> int:
    dst_dir.mkdir(parents=True, exist_ok=True)
    old_eboot = dst_dir / "EBOOT.PBP"
    if old_eboot.is_file():
        old_info = parse_manifest(dst_dir / "BUILD_INFO.txt")
        stamp = old_info.get("VERSION", dt.datetime.now().strftime("%Y%m%d")).replace("/", "_")
        bak = dst_dir / f"EBOOT-pre-{stamp}.bak"
        shutil.copy2(old_eboot, bak)
        print(f"  [{label}] Respaldo guardado: {bak.name}")

    shutil.copy2(src_dir / "EBOOT.PBP", old_eboot)
    manifest = src_dir / "BUILD_INFO.txt"
    if manifest.is_file():
        shutil.copy2(manifest, dst_dir / "BUILD_INFO.txt")

    print(f"  [{label}] Copiando assets nuevos/modificados -> {dst_dir / 'assets'} ...")
    res = subprocess.run([
        "robocopy", str(assets_src), str(dst_dir / "assets"),
        "/E", "/FFT", "/R:2", "/W:1", "/NFL", "/NDL", "/NP", "/NJH",
    ])
    if res.returncode >= 8:
        print(f"  [{label}] ERROR robocopy (code {res.returncode})")
        return res.returncode
    print(f"  [{label}] OK -> {old_eboot} ({old_eboot.stat().st_size:,} B)")
    return 0


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--drive", help="Unidad de la PSP, ej. E:")
    ap.add_argument("--edition", choices=("both", "dev", "casual"), default="both")
    ap.add_argument("--allow-failing-ram", action="store_true",
                    help="Permitir copia aunque BUILD_INFO.txt tenga CHECK=FAIL (solo pruebas internas)")
    args = ap.parse_args()

    psp = pathlib.Path(args.drive.rstrip("\\/") + "/") if args.drive else find_psp_drive()
    if not psp or not (psp / "PSP/GAME").is_dir():
        print("Error: no se encontro ninguna PSP conectada (sin carpeta PSP/GAME).")
        return 1

    # Actualiza BUILD_INFO.txt antes de comprobar
    subprocess.run([sys.executable, str(ROOT / "tools/release_check.py")], cwd=ROOT)

    targets: list[tuple[str, pathlib.Path, pathlib.Path]] = []
    if args.edition in ("both", "dev"):
        targets.append(("Dev", ROOT / "builds/psp-dev", psp / "PSP/GAME/CupheadRustDev"))
    if args.edition in ("both", "casual"):
        targets.append(("Casual", ROOT / "builds/psp", psp / "PSP/GAME/CupheadRustGU"))

    for label, src_dir, _ in targets:
        if not (src_dir / "EBOOT.PBP").is_file():
            print(f"Error: falta {src_dir / 'EBOOT.PBP'} (corre build_psp.bat both primero).")
            return 1
        info = parse_manifest(src_dir / "BUILD_INFO.txt")
        if info.get("CHECK") != "PASS" and not args.allow_failing_ram:
            print(f"BLOQUEADO [{label}]: BUILD_INFO.txt marca CHECK={info.get('CHECK', '?')}.")
            if "BLOCKERS" in info:
                print(f"  Motivo: {info['BLOCKERS']}")
            print("  Arregla el presupuesto/bloqueador o pasa --allow-failing-ram solo para diagnostico.")
            return 1

    assets_src = ROOT / "builds/psp/assets"
    print(f"Desplegando a PSP en {psp} ...")
    for label, src_dir, dst_dir in targets:
        rc = deploy_one(src_dir, assets_src, dst_dir, label)
        if rc != 0:
            return rc

    print("Despliegue completado sin errores. Ya puedes salir del modo USB de forma segura.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
