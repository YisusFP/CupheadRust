"""Extrae los retratos de tarjeta de derrota faltantes para Funhouse Frazzle y Perilous Piers como PNG independientes.

    python tools/pack_rg_death_cards.py [--assets <export de Unity>/Assets]

Escribe assets/death_card_funhouse.png, assets/death_card_harbour.png y shared/rg_death_cards.h sin modificar
assets/death_card_extra.png (para no exceder 1024x1024 ni alterar el atlas de Isla 1 en PSP).
"""
import argparse
import re
import subprocess
from pathlib import Path
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
MUG_ATLAS = "sactx-2048x4096-BC7-Mugshots-5adc7df7.png"
CARDS = [
    ("FUNHOUSE", "death_card_mugshot_wall2_2", "death_card_funhouse.png"),
    ("HARBOUR", "death_card_mugshot_lvl3_1", "death_card_harbour.png"),
]


def unity_assets():
    out = subprocess.run(["git", "config", "--get", "cuphead.unityRoot"], cwd=ROOT, capture_output=True, text=True).stdout
    return Path(out.strip()) / "Assets"


def parse_sprite(sprite_dir, sp_name):
    txt = (sprite_dir / f"{sp_name}.asset").read_text(encoding="utf-8", errors="ignore")
    mr = re.search(
        r"m_Rect:\s*\n\s*serializedVersion:\s*\d+\s*\n\s*x:\s*([0-9.eE+-]+)\s*\n\s*y:\s*([0-9.eE+-]+)\s*\n\s*width:\s*([0-9.eE+-]+)\s*\n\s*height:\s*([0-9.eE+-]+)",
        txt,
    )
    tr = re.search(
        r"textureRect:\s*\n\s*serializedVersion:\s*\d+\s*\n\s*x:\s*([0-9.eE+-]+)\s*\n\s*y:\s*([0-9.eE+-]+)\s*\n\s*width:\s*([0-9.eE+-]+)\s*\n\s*height:\s*([0-9.eE+-]+)",
        txt,
    )
    tro = re.search(r"textureRectOffset:\s*\{x:\s*([0-9.eE+-]+),\s*y:\s*([0-9.eE+-]+)\}", txt)
    mw = float(mr.group(3)) if mr else 300.0
    mh = float(mr.group(4)) if mr else 300.0
    rx, ry, rw, rh = [int(round(float(tr.group(k)))) for k in range(1, 5)]
    tx_off = float(tro.group(1)) if tro else 0.0
    ty_off = float(tro.group(2)) if tro else 0.0
    return rx, ry, rw, rh, tx_off, ty_off, mw, mh


def trim_alpha(img, base_ox, base_oy, min_alpha=8):
    mask = img.getchannel("A").point(lambda a: 255 if a > min_alpha else 0)
    bb = mask.getbbox()
    if not bb:
        return img, base_ox, base_oy
    return img.crop(bb), base_ox + bb[0], base_oy + bb[1]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--assets", type=Path)
    args = ap.parse_args()
    assets = args.assets or unity_assets()
    im = Image.open(assets / "Texture2D" / MUG_ATLAS).convert("RGBA")
    sprite_dir = assets / "Sprite"

    lines = [
        "#pragma once",
        '#include "atlas_types.h"',
        "// Auto-generado por tools/pack_rg_death_cards.py desde Mugshots de Cuphead oficial. No editar a mano.",
        "",
    ]
    for tag, sp_name, out_name in CARDS:
        rx, ry, rw, rh, tx_off, ty_off, mw, mh = parse_sprite(sprite_dir, sp_name)
        y0 = im.height - (ry + rh)
        crop = im.crop((rx, y0, rx + rw, y0 + rh))
        ox = int(round(tx_off - mw * 0.5))
        oy = int(round(mh * 0.5 - (ty_off + rh)))
        crop, ox, oy = trim_alpha(crop, ox, oy)
        dst = ROOT / "assets" / out_name
        crop.save(dst)
        lines.append(
            f"static const SpriteFrame DC_RG_{tag} = {{0, 0, 0, {crop.width}, {crop.height}, {ox}, {oy}}}; // assets/{out_name}"
        )
        print(f"{out_name}: {crop.width}x{crop.height} offset=({ox},{oy})")

    hdr = ROOT / "shared" / "rg_death_cards.h"
    hdr.write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")


if __name__ == "__main__":
    main()
