"""Recorta los sprites de LevelCoin del atlas sactx de AssetRipper (level_coin) a un PNG por sprite.

Uso: python3 extract_level_coin.py <ExportedProject/Assets> <dir_salida>

AssetRipper deja los Sprite de level_coin sin textura ni UV del atlas, y CupheadSprites_Isla1 no los trae. En
Texture2D/sactx-1024x1024-BC7-level_coin-*.png si esta el atlas: cada moneda (anim_level_coin_idle) y los cuatro
primeros cuadros de anim_level_coin_death son una mancha de alfa aislada. Se asignan por tamano: el m_Rect de cada
Sprite mide ~3 px mas que su mancha (borde de 1.5 px), y las 16 monedas se ordenan por ancho (el giro es simetrico:
los cuadros gemelos k y 18-k miden casi lo mismo y pueden quedar cruzados, sin diferencia visible). Los cuadros 5-17 de
la muerte son chispas sueltas entrelazadas con otras en el atlas y no se pueden separar: no se exportan.
Cada PNG tiene el tamano del m_Rect con la mancha centrada, asi el m_Pivot del .asset vale tal cual (como en
CupheadSprites_Isla1) para pack_forest_enemies.py.
"""
import glob
import os
import re
import sys
from collections import deque

import numpy as np
from PIL import Image


def rect_size(assets, name):
    txt = open(os.path.join(assets, 'Sprite', name + '.asset'), encoding='utf-8').read()
    block = txt[txt.index('m_Rect:'):]
    w = float(re.search(r'width:\s*([\d.]+)', block).group(1))
    h = float(re.search(r'height:\s*([\d.]+)', block).group(1))
    return w, h


def components(alpha):
    H, W = alpha.shape
    lab = np.zeros((H, W), np.int32)
    out = []
    for y in range(H):
        for x in np.nonzero(alpha[y] & (lab[y] == 0))[0]:
            if lab[y, x]:
                continue
            n = len(out) + 1
            q = deque([(y, x)])
            lab[y, x] = n
            x0 = x1 = x
            y0 = y1 = y
            while q:
                cy, cx = q.popleft()
                x0, x1, y0, y1 = min(x0, cx), max(x1, cx), min(y0, cy), max(y1, cy)
                for yy, xx in ((cy + 1, cx), (cy - 1, cx), (cy, cx + 1), (cy, cx - 1)):
                    if 0 <= yy < H and 0 <= xx < W and alpha[yy, xx] and not lab[yy, xx]:
                        lab[yy, xx] = n
                        q.append((yy, xx))
            out.append((n, int(x0), int(y0), int(x1 - x0 + 1), int(y1 - y0 + 1)))
    return lab, out


def main(assets, out_dir):
    os.makedirs(out_dir, exist_ok=True)
    path, = glob.glob(os.path.join(assets, 'Texture2D', 'sactx-*-level_coin-*.png'))
    img = np.asarray(Image.open(path).convert('RGBA'))
    lab, comps = components(img[:, :, 3] > 0)
    coins = sorted([c for c in comps if 120 <= c[4] <= 145 and c[3] < 110], key=lambda c: (c[3], c[1]))
    idle = sorted(['level_coin_%04d' % i for i in range(1, 17)], key=lambda n: (rect_size(assets, n)[0], n))
    if len(coins) != len(idle):
        raise SystemExit('esperaba %d monedas en el atlas y hay %d' % (len(idle), len(coins)))
    pairs = list(zip(idle, coins))
    for name in ['level_coin_death_%04d' % i for i in range(1, 5)]:
        w, h = rect_size(assets, name)
        best = min(comps, key=lambda c: abs(c[3] + 3 - w) + abs(c[4] + 3 - h))
        if abs(best[3] + 3 - w) + abs(best[4] + 3 - h) > 12:
            raise SystemExit('no encontre %s (%.0fx%.0f) en el atlas' % (name, w, h))
        pairs.append((name, best))
    for name, (n, x, y, w, h) in pairs:
        rw, rh = rect_size(assets, name)
        W, H = int(round(rw)), int(round(rh))
        piece = img[y:y + h, x:x + w].copy()
        piece[lab[y:y + h, x:x + w] != n] = 0
        canvas = Image.new('RGBA', (W, H), (0, 0, 0, 0))
        canvas.paste(Image.fromarray(piece), ((W - w) // 2, (H - h) // 2))
        canvas.save(os.path.join(out_dir, name + '.png'))
    print(len(pairs), 'sprites de moneda en', out_dir)


if __name__ == '__main__':
    main(*sys.argv[1:3])
