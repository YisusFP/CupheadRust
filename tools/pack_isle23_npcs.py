"""Extrae los dialogos en ingles de los NPCs de las islas 2 y 3 desde Resources/LocalizationAsset.asset.

    python tools/pack_isle23_npcs.py [--assets <export de Unity>/Assets]

Escribe shared/isle23_npc_dialogue.h (separado de isle2_dialogue.h, que lo regenera pack_dice_gate2.py).
"""
import argparse
import json
import re
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

# (nombre C, prefijo LocalizationAsset)
DIALOGUES = [
    # Isla 2
    ("GINGERBREAD_W2_PRE", "Gingerbread_W2_S1_PathSecret"),
    ("GINGERBREAD_W2_POST", "Gingerbread_W2_S2_PathFound"),
    ("QUARTET_W2_LOST", "Quartet_W2_S1_MemberLost"),
    ("QUARTET_W2_FOUND", "Quartet_W2_S2_MemberFound"),
    ("QUARTET_W2_REPEAT", "Quartet_W2_S3_SongRepeat"),
    ("LOSTBARBER_W2", "LostBarber_W2_S1_MemberLost"),
    ("SCHOLAR_W2_INTRO", "Scholar_W2_S3_PondIntro"),
    ("SCHOLAR_W2_INTERACTED", "Scholar_W2_S3_PondInteracted"),
    ("JUGGLER_W2_PRE", "Juggler_W2_S1_NoParryLimit"),
    ("JUGGLER_W2_HIT", "Juggler_W2_S2_HitParryLimit"),
    ("JUGGLER_W2_DONE", "Juggler_W2_S3_GotJugglerCoin"),
    ("CANTEEN_W2_PRE", "Canteen_W2_S1_PreSwap"),
    ("CANTEEN_W2_POST", "Canteen_W2_S2_PostSwap"),
    # Isla 3
    ("PIRATEGIRL_W3_INIT", "Pirate_W3_S1_Initial"),
    ("WOLFGANG_W3_CHAIN1", "Wolfgang_W3_S1_Chain1"),
    ("LUDWIG_W3_CHAIN2", "Ludwig_W3_S1_Chain2"),
    ("WOLFGANG_W3_CHAIN3", "Wolfgang_W3_S2_Chain3"),
    ("LUDWIG_W3_CHAIN4", "Ludwig_W3_S2_Chain4"),
    ("WOLFGANG_W3_CHAIN5", "Wolfgang_W3_S3_Chain5"),
    ("LUDWIG_W3_CHAIN6", "Ludwig_W3_S3_Chain6"),
    ("WOLFGANG_W3_MINIMALIST", "Wolfgang_W3_S4_MinimalistUnlocked"),
    ("PROFESSIONAL_W3_LT5", "Professional_W3_S1_LessThan5As"),
    ("PROFESSIONAL_W3_LT10", "Professional_W3_S2_LessThan10As"),
    ("PROFESSIONAL_W3_LT15", "Professional_W3_S3_LessThan15As"),
    ("PROFESSIONAL_W3_UNLOCK", "Professional_W3_S4_RetrocolorUnlock"),
    ("PACIFIST_W3_INIT", "Pacifist_W3_S1_Initial"),
    ("PACIFIST_W3_SOME", "Pacifist_W3_S2_SomePacifist"),
    ("PACIFIST_W3_DONE", "Pacifist_W3_S3_PacifistComplete"),
]


def unity_assets():
    out = subprocess.run(["git", "config", "--get", "cuphead.unityRoot"], cwd=ROOT, capture_output=True, text=True).stdout
    return Path(out.strip()) / "Assets"


def clean_line(text, keep_deaths=False):
    text = re.sub(r"\n\s+", " ", text).strip()
    if text.startswith("'") and text.endswith("'"):
        text = text[1:-1].replace("''", "'")
    elif text.startswith('"') and text.endswith('"'):
        text = json.loads(text)
    if keep_deaths:
        text = text.replace("{DEATHS}", " %u ")
    text = text.replace("{[", "")
    text = re.sub(r"<[^>]*>|\{[^}]*\}", "", text)
    return re.sub(r"\s+", " ", text).strip()


def extract_raw(loc, key):
    at = loc.find(f"    key: {key}\n")
    if at < 0:
        return None
    m = re.search(r"\n      text: (.*(?:\n        +\S.*)*)\n      fonts:", loc[at : at + 4000])
    return m[1] if m else None


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--assets", type=Path)
    args = ap.parse_args()
    assets = args.assets or unity_assets()
    loc = (assets / "Resources" / "LocalizationAsset.asset").read_text(encoding="utf-8", errors="replace")

    out = [
        "#pragma once",
        "// Generado por tools/pack_isle23_npcs.py desde Resources/LocalizationAsset.asset (Islas 2 y 3). No editar a mano.",
        "",
    ]

    for name, prefix in DIALOGUES:
        rows = []
        i = 1
        while True:
            raw = extract_raw(loc, f"{prefix}_Line{i}_B")
            if raw is None:
                break
            line = clean_line(raw)
            if line and line != "--":
                rows.append(line)
            i += 1
        assert rows, f"Sin lineas para {prefix}"
        out.append(f"static const char *const {name}[{len(rows)}] = {{")
        out.extend("    " + json.dumps(row, ensure_ascii=False) + "," for row in rows)
        out.append("};")
        out.append("")

    # Quadratus (conteo dinamico de muertes en la linea 2)
    q1 = clean_line(extract_raw(loc, "Quadratus_W2_S1_NotSquare_Line1_B"))
    q2 = clean_line(extract_raw(loc, "Quadratus_W2_S1_NotSquare_Line2_B"), keep_deaths=True)
    out.append(f"static const char *const QUADRATUS_W2_LINE1 = {json.dumps(q1, ensure_ascii=False)};")
    out.append(f"static const char *const QUADRATUS_W2_LINE2_FMT = {json.dumps(q2, ensure_ascii=False)};")
    # La pista con 49, 64, 81... muertes. {BR} es un salto de linea.
    hint = "\n".join(clean_line(part) for part in extract_raw(loc, "Quadratus_W2_S4_DjimmiHint").split("{BR}"))
    out.append(f"static const char *const QUADRATUS_W2_HINT = {json.dumps(hint, ensure_ascii=False)};")
    out.append("")

    dst = ROOT / "shared" / "isle23_npc_dialogue.h"
    dst.write_text("\n".join(out), encoding="utf-8", newline="\n")
    print(f"Generado {dst.name} ({len(DIALOGUES)} dialogos + Quadratus)")


if __name__ == "__main__":
    main()
