"""Die House entre las islas 2 y 3 (scene_level_dice_gate.unity con `world2Background`): fondo y dialogo de King Dice.

    python tools/pack_dice_gate2.py [--assets <export de Unity>/Assets]

Escribe assets/dice_gate_w2.png y shared/isle2_dialogue.h. Lo demas de la casa lo hace pack_isle1_extras.py.
"""
import argparse
import json
import re
import subprocess
from pathlib import Path

import unity_bundle

ROOT = Path(__file__).resolve().parents[1]


def lines(text, prefix):
    """Los textos en ingles de LocalizationAsset cuya clave empieza por `prefix`, en orden."""
    out = []
    while True:
        at = text.find(f'    key: {prefix}_Line{len(out) + 1}_B\n')
        if at < 0:
            return out
        found = re.search(r"\n      text: (.*(?:\n        +\S.*)*)\n      fonts:", text[at:at + 4000])[1]
        found = re.sub(r'\n\s+', ' ', found).strip()
        if found[0] == "'":
            found = found[1:-1].replace("''", "'")
        elif found[0] == '"':
            found = json.loads(found)
        # Las etiquetas de TextMeshPro (temblor, espera...) y los saltos no se usan aqui.
        out.append(re.sub(r'\s+', ' ', re.sub(r'<[^>]*>|\{[^}]*\}', '', found)).strip())


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--assets', type=Path)
    args = ap.parse_args()
    if not args.assets:
        root = subprocess.run(['git', 'config', '--get', 'cuphead.unityRoot'], cwd=ROOT, capture_output=True, text=True).stdout
        args.assets = Path(root.strip()) / 'Assets'
    img, x, y, _ = unity_bundle.atlas_drawings(args.assets / 'StreamingAssets/AssetBundles/atlas_dicehouse')['die_house_world2_bg']()
    img.save(ROOT / 'assets/dice_gate_w2.png')
    text = (args.assets / 'Resources/LocalizationAsset.asset').read_text(encoding='utf8')
    out = ['#pragma once', '#include "atlas_types.h"',
           '// Generado por tools/pack_dice_gate2.py desde LocalizationAsset.asset y atlas_dicehouse. No editar a mano.', '',
           f'const SpriteFrame DICE_W2_BG = {{0, 0, 0, {img.width}, {img.height}, {round(x)}, {round(y)}}}; // assets/dice_gate_w2.png']
    for name, prefix in (('KINGDICE_W2_FIRST', 'KingDice_W2_S1_Initial'), ('KINGDICE_W2_DONE', 'KingDice_W2_S2_World2Done')):
        rows = lines(text, prefix)
        assert len(rows) == 4, (prefix, len(rows))  # las paginas que cuenta core/src/levels/dice_gate
        out += ['', f'static const char *const {name}[{len(rows)}] = {{']
        out += ['    ' + json.dumps(row, ensure_ascii=False) + ',' for row in rows] + ['};']
    (ROOT / 'shared/isle2_dialogue.h').write_text('\n'.join(out) + '\n', encoding='utf8', newline='\n')


if __name__ == '__main__':
    main()
