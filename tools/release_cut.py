"""Corta y etiqueta una nueva version base inmutable en main (vX.Y.Z).

Uso:
    python tools/release_cut.py 0.2.0 [--dry-run] [--skip-tests]

Pasos:
  1. Verifica que estamos en rama main con arbol limpio.
  2. Verifica que CHANGELOG.md ya tenga la seccion '## [X.Y.Z]'.
  3. Ejecuta tools/release_check.py (con --test salvo --skip-tests).
  4. Actualiza VERSION, hace commit con autor Antigravity/git configurado y crea tag anotado vX.Y.Z.
"""
from __future__ import annotations

import argparse
import pathlib
import re
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]


def run(cmd: list[str], check: bool = False) -> subprocess.CompletedProcess[str]:
    return subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, check=check)


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("version", help="Nueva version SemVer sin 'v', ej. 0.2.0")
    ap.add_argument("--dry-run", action="store_true", help="Validar todo sin escribir ni crear tag")
    ap.add_argument("--skip-tests", action="store_true", help="Omitir cargo test dentro de release_check")
    args = ap.parse_args()

    ver = args.version.strip().lstrip("v")
    if not re.fullmatch(r"\d+\.\d+\.\d+(?:-[0-9A-Za-z.-]+)?", ver):
        print(f"Error: version invalida '{ver}' (usa SemVer, ej. 0.2.0)")
        return 2

    tag = f"v{ver}"
    branch = run(["git", "rev-parse", "--abbrev-ref", "HEAD"]).stdout.strip()
    if branch != "main":
        print(f"Error: solo se cortan versiones desde 'main' (actual: '{branch}')")
        return 1

    if run(["git", "status", "--porcelain"]).stdout.strip():
        print("Error: el arbol de git tiene cambios sin commitear. Commitea o limpia antes de cortar version.")
        return 1

    if run(["git", "rev-parse", "-q", "--verify", f"refs/tags/{tag}"]).returncode == 0:
        print(f"Error: la etiqueta '{tag}' ya existe.")
        return 1

    changelog = (ROOT / "CHANGELOG.md").read_text(encoding="utf-8")
    if f"## [{ver}]" not in changelog:
        print(f"Error: falta la seccion '## [{ver}]' en CHANGELOG.md antes de cortar {tag}.")
        return 1

    chk_cmd = [sys.executable, str(ROOT / "tools/release_check.py")]
    if not args.skip_tests:
        chk_cmd.append("--test")
    res = subprocess.run(chk_cmd, cwd=ROOT)
    if res.returncode != 0:
        print(f"Error: release_check fallo; no se corta {tag}.")
        return res.returncode

    if args.dry_run:
        print(f"[DRY-RUN] Todo en verde. Listo para cortar {tag} en main.")
        return 0

    (ROOT / "VERSION").write_text(ver + "\n", encoding="utf-8")
    run(["git", "add", "VERSION"], check=True)
    if run(["git", "diff", "--cached", "--quiet"]).returncode != 0:
        run(["git", "commit", "-m", f"release: {tag}"], check=True)
    run(["git", "tag", "-a", tag, "-m", f"CupheadRust {tag}"], check=True)

    print(f"Version {tag} etiquetada en main.")
    print("Siguientes pasos:")
    print(f"  git push origin main --tags")
    print(f"  python tools/deploy_psp.py")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
