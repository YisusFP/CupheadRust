"""Super Art II (invencible) y III (fantasma): hojas y tablas de PC y, para los dos, los relojes de sus clips.

    python tools/pack_supers.py <Assets de Unity>

Lee los clips anim_super_invincible_* y anim_super_ghost_*, y los dibujos de los atlas `player` y `player_replace`. Escribe
assets/super{2,3}_{fx,ch,mm}_N.png, shared/super_arts_clips.h (que cuadro toca en cada 1/24 s; vale para PC y PSP) y
shared/super_arts_pages.h (donde esta cada cuadro en las hojas de PC). Las hojas de PSP salen de estas:
platforms/psp/pack_supers.py.

Tambien convierte sus sonidos a assets/audio/sfx_super_*.wav (ffmpeg).

Los destellos ocupan hasta tres pantallas y son casi todo papel vacio: cada cuadro se guarda en trozos (`split`).
"""
import json
import os
import re
import subprocess
import sys
from pathlib import Path

import numpy as np
from PIL import Image

from unity_anim import Clip

ROOT = Path(__file__).resolve().parents[1]
PAGE, PAD, FPS = 2048, 2, 24
HEROES = ('ch', 'mm')
# (canal, clip, pieza del prefab, es del personaje). {H}: Cuphead o Mugman; {S}: '' o 'MM'.
CHANNELS = {
    2: [('LINES', 'invincible_start', 'ScreenEffects/B', False),
        ('FX', 'invincible_start', 'FX', False),
        ('DUST', 'invincible_start', 'Dust', False),
        ('CUP', 'invincible_start', '{H}', True),
        ('SHADOW', 'invincible_start', 'ShadowGround{S}', True)],
    3: [('LINES', 'ghost_start', 'ScreenEffectsFull/C', False),
        ('RAYS', 'ghost_start', 'ScreenEffects/B', False),
        ('BODY', 'ghost_start', '{H}', True),
        ('SHADOW', 'ghost_start', '{H}/Super/Bottom', True),
        ('TOP', 'ghost_start', '{H}/Super/Top', True),
        ('SLOW', 'ghost_spin_slow', '{H}/Super_{H}', True),
        ('FAST', 'ghost_spin_fast', '{H}/Super_{H}', True),
        ('BLAST', 'ghost_spin_die', 'ScreenEffects/B', False),
        ('BOLT', 'ghost_spin_die', 'ScreenEffects/A', False),
        ('BORN', 'ghost_spin_die', 'ScreenEffects/C', False),
        ('HEART', 'ghost_heart_spin', '', False)],
}
# Clown_Horseshoe_Yellow_Sparkle: cuatro clips sueltos, uno al azar cada vez (sparkle_cr).
SPARKS = [f'clown_horse_horseshoe_sparkle_{k}_{i:04d}' for k, n in (('a', 7), ('b', 4), ('c', 8), ('d', 4))
          for i in range(1, n + 1)]


class Art:
    """Dibujos por nombre: (imagen, izquierda, arriba, unidades por texel) respecto al pivote. SUPERS_CACHE guarda los
    recortes, que abrir las paginas de 4096 tarda."""

    def __init__(self, assets):
        self.assets = Path(assets)
        cached = ROOT / 'tools/cache/sprite_guid.json'
        self.names = {g: n.removesuffix('.asset') for g, n in json.loads(cached.read_text(encoding='utf8')).items()}
        self.guids = {n: g for g, n in self.names.items()}
        self.cuts = Path(os.environ['SUPERS_CACHE']) if 'SUPERS_CACHE' in os.environ else None
        self.atlas = None

    def load(self, name):
        saved = self.cuts and self.cuts / f'{name}.png'
        if saved and saved.exists():
            img = Image.open(saved)
            return img.convert('RGBA'), *(float(v) for v in img.info['at'].split())
        if self.atlas is None:
            from atlas_sprites import AtlasArt
            self.atlas = AtlasArt.__new__(AtlasArt)
            self.atlas.__dict__.update(assets=self.assets, names=self.names, sheets={}, items={}, order=[], cuts=None,
                                       bundles=['player', 'player_replace'], table=None, shrink=(), saved=None, pngs={})
        img, left, top, unit = self.atlas.cut_out(self.guids[name])
        if saved:
            from PIL.PngImagePlugin import PngInfo
            self.cuts.mkdir(parents=True, exist_ok=True)
            note = PngInfo()
            note.add_text('at', f'{left!r} {top!r} {unit!r}')
            img.save(saved, pnginfo=note)
        return img, left, top, unit

    def clip(self, name):
        return Clip(self.assets / f'AnimationClip/anim_super_{name}.anim')


def timeline(art, clip, path):
    """Nombre del dibujo en cada cuadro de 1/24 s, o None. El ultimo aguanta hasta el final del clip."""
    keys = clip.find('sprite', path, 'm_Sprite')
    keys = keys.keys if keys else clip.find('sprite', path).keys
    count = round(clip.stop * FPS) if clip.stop else 1
    out = []
    for f in range(count):
        past = [k for k in keys if k.t * FPS <= f + 1e-3]
        name = art.names.get(past[-1].v[0]) if past else None
        out.append(None if name == 'img_sprite_white' else name)
    return out


def split(ink, extra, border=2):
    """Trozos (x0, y0, x1, y1) que cubren la tinta. Corta mientras lo que ahorra pase de `extra` texeles por trozo."""
    def box(part, x, y):
        rows, cols = np.flatnonzero(part.any(1)), np.flatnonzero(part.any(0))
        if not len(rows):
            return None
        return x + cols[0], y + rows[0], x + cols[-1] + 1, y + rows[-1] + 1

    def spans(part):
        """Primera y ultima fila con tinta de las columnas 0..c, para cada c."""
        grown = np.logical_or.accumulate(part, 1)
        return grown.argmax(0), part.shape[0] - grown[::-1].argmax(0), grown.any(0)

    def best(part):
        h, w = part.shape
        if w < 8:
            return None
        cols = part.any(0)
        t0, b0, any0 = spans(part)
        t1, b1, any1 = (v[::-1] for v in spans(part[:, ::-1]))
        at = np.arange(1, w)
        full = np.flatnonzero(cols)
        last = np.maximum.accumulate(np.where(cols, np.arange(w), 0))
        first = np.minimum.accumulate(np.where(cols, np.arange(w), w)[::-1])[::-1]
        left = (last[at - 1] + 1 - full[0] + border) * (b0[at - 1] - t0[at - 1] + border)
        right = (full[-1] + 1 - first[at] + border) * (b1[at] - t1[at] + border)
        total = np.where(any0[at - 1] & any1[at], left + right, 1 << 40)
        k = int(total.argmin())
        return int(total[k]), k + 1

    todo, out = [box(ink, 0, 0)], []
    while todo:
        x0, y0, x1, y1 = todo.pop()
        part = ink[y0:y1, x0:x1]
        area = (x1 - x0 + border) * (y1 - y0 + border)
        cuts = [(c, axis) for c, axis in ((best(part), 0), (best(part.T), 1)) if c]
        cut = min(cuts, default=None)
        if cut and area - cut[0][0] > extra:
            (_, at), axis = cut
            halves = ((x0, y0, x0 + at, y1), (x0 + at, y0, x1, y1)) if axis == 0 else ((x0, y0, x1, y0 + at), (x0, y0 + at, x1, y1))
            todo += [box(ink[b:d, a:c], a, b) for a, b, c, d in halves]
        else:
            out.append((x0, y0, x1, y1))
    return sorted(out, key=lambda r: (r[1], r[0]))


def bled(pixels, piece, pad=1):
    """El trozo con `pad` texeles de lo que lo rodea: el filtro bilineal no ve el corte."""
    x0, y0, x1, y1 = piece
    h, w = pixels.shape[:2]
    out = np.zeros((y1 - y0 + 2 * pad, x1 - x0 + 2 * pad, 4), np.uint8)
    a, b, c, d = max(0, x0 - pad), max(0, y0 - pad), min(w, x1 + pad), min(h, y1 + pad)
    out[b - y0 + pad:d - y0 + pad, a - x0 + pad:c - x0 + pad] = pixels[b:d, a:c]
    return out


def sequences(art):
    """{super: {canal: [linea de ch, linea de mm]}} con los nombres de cada cuadro."""
    clips, out = {}, {}
    for number, rows in CHANNELS.items():
        out[number] = {}
        for channel, clip, path, _own in rows:
            clips.setdefault(clip, art.clip(clip))
            out[number][channel] = [timeline(art, clips[clip], path.format(H=h, S=s)) for h, s in
                                    (('Cuphead', ''), ('Mugman', 'MM'))]
    return out


def frame_names(number, lines):
    """Los cuadros distintos de cada super, primero los comunes: el mismo indice para los dos personajes."""
    shared, own = [], []
    for channel, _clip, _path, is_own in CHANNELS[number]:
        for name in lines[channel][0] + lines[channel][1]:
            if name is None:
                continue
            if is_own and not name.startswith('superII_'):
                name = name.replace('mm_', 'ch_', 1)
                if name not in own:
                    own.append(name)
            elif name not in shared:
                shared.append(name)
    return shared + (SPARKS if number == 2 else []), own


def hero_name(name, hero):
    return name if hero == 'ch' else name.replace('ch_', 'mm_', 1)


def place(cuts):
    """Estantes por altura en paginas de PAGE: cuts [(pixeles)] -> [(pagina, x, y)] y las paginas."""
    order = sorted(range(len(cuts)), key=lambda i: (-cuts[i].shape[0], -cuts[i].shape[1]))
    pages, at = [], [None] * len(cuts)
    x = y = shelf = PAGE
    for i in order:
        h, w = cuts[i].shape[:2]
        if x + w + PAD > PAGE:
            x, y, shelf = PAD, y + shelf + PAD, h
        if y + h + PAD > PAGE:
            pages.append(np.zeros((PAGE, PAGE, 4), np.uint8))
            x, y, shelf = PAD, PAD, h
        pages[-1][y:y + h, x:x + w] = cuts[i]
        at[i] = (len(pages) - 1, x, y)
        x += w + PAD
    trimmed = []
    for p in pages:
        used = int(np.flatnonzero(p[..., 3].any(1))[-1]) + 1 + PAD
        trimmed.append(p[:min(PAGE, used)])
    return at, trimmed


def build_set(art, names):
    frames, cuts, pieces = [], [], []
    for name in names:
        img, left, top, unit = art.load(name)
        pixels = np.array(img)
        pixels[pixels[..., 3] < 3] = 0
        first = len(pieces)
        for piece in split(pixels[..., 3] > 0, 4096):
            cuts.append(bled(pixels, piece))
            pieces.append(piece)
        assert len(pieces) - first <= 64, name  # MAX_PIECES de render_supers.cpp
        frames.append((left, top, unit, first, len(pieces) - first))
    at, pages = place(cuts)
    rows = [(p, x + 1, y + 1, x1 - x0, y1 - y0, x0, y0) for (p, x, y), (x0, y0, x1, y1) in zip(at, pieces)]
    return frames, rows, pages


def number_rows(values, per=20):
    return '\n'.join('    ' + ', '.join(map(str, values[i:i + per])) + ',' for i in range(0, len(values), per))


def sounds(assets):
    """player_super_invincibility, player_super_ghost y las cuatro tomas de player_super_ghost_voice."""
    names = [('invincibility', 'invincibility'), ('ghost_base', 'ghost')] + [(f'ghost_voice_{i:02d}',) * 2 for i in range(1, 5)]
    for clip, name in names:
        subprocess.run(['ffmpeg', '-y', '-loglevel', 'error', '-i', str(Path(assets, 'AudioClip', f'sfx_player_super_{clip}.ogg')),
                        '-ar', '22050', '-ac', '2', '-c:a', 'pcm_s16le', str(ROOT / f'assets/audio/sfx_super_{name}.wav')], check=True)


def main():
    art = Art(sys.argv[1])
    sounds(sys.argv[1])
    lines = sequences(art)
    clips = ['#pragma once', '// Generado por tools/pack_supers.py: que cuadro toca en cada 1/24 s de los clips de los Super Arts II y III.',
             '// [0] Cuphead, [1] Mugman. -1: nada.', '#include "atlas_types.h"', '#include "super_arts_types.h"', '', f'const float SUPER_FPS = {FPS}.0f;']
    pages_h = ['#pragma once', '// Generado por tools/pack_supers.py: hojas de PC de los Super Arts II y III.',
               '#include "super_arts_clips.h"', '']
    for old in (ROOT / 'assets').glob('super[23]_*_*.png'):
        old.unlink()
    for number in CHANNELS:
        shared, own = frame_names(number, lines[number])
        index = {n: i for i, n in enumerate(shared + own)}
        clips += ['', f'const int SUPER{number}_FRAMES = {len(index)}; // comunes: 0 a {len(shared) - 1}']
        if number == 2:
            clips.append(f'const int SUPER2_SPARK = {index[SPARKS[0]]}; // cuatro destellos seguidos, de 7, 4, 8 y 4 cuadros')
        for channel, *_ in CHANNELS[number]:
            rows = [[-1 if n is None else index[n.replace('mm_', 'ch_', 1) if n not in index else n] for n in line]
                    for line in lines[number][channel]]
            name = f'SUPER{number}_{channel}'
            if rows[0] == rows[1]:
                clips.append(f'CH_RODATA int16_t {name}[{len(rows[0])}] = {{\n{number_rows(rows[0])}\n}};')
            else:
                clips.append(f'CH_RODATA int16_t {name}[2][{len(rows[0])}] = {{{{\n{number_rows(rows[0])}\n}}, {{\n{number_rows(rows[1])}\n}}}};')
        sets = {'fx': build_set(art, shared)} | {h: build_set(art, [hero_name(n, h) for n in own]) for h in HEROES}
        for key, (frames, rows, pages) in sets.items():
            for i, p in enumerate(pages):
                Image.fromarray(p).save(ROOT / f'assets/super{number}_{key}_{i}.png', optimize=True)
            tag = f'SUPER{number}_{key.upper()}'
            pages_h += [f'const int {tag}_PAGES = {len(pages)};',
                        f'static const SuperFrame {tag}_FRAMES[{len(frames)}] = {{']
            pages_h += ['    {%sf, %sf, %sf, %d, %d},' % (*(round(float(v), 4) for v in f[:3]), *f[3:]) for f in frames]
            pages_h += ['};', f'static const SuperPiece {tag}_PIECES[{len(rows)}] = {{']
            pages_h += ['    {%d, %d, %d, %d, %d, %d, %d},' % r for r in rows] + ['};']
            print(tag, len(frames), 'cuadros', len(rows), 'trozos', [p.shape[:2] for p in pages])
    (ROOT / 'shared/super_arts_clips.h').write_text('\n'.join(clips) + '\n', encoding='utf8', newline='\n')
    (ROOT / 'shared/super_arts_pages.h').write_text('\n'.join(pages_h) + '\n', encoding='utf8', newline='\n')


if __name__ == '__main__':
    main()
