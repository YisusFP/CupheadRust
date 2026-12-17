"""Adapt the shared hourglass frames to the PSP 565 display on a black background."""
import re
from pathlib import Path
import numpy as np
from PIL import Image


def pack_hourglass(source, out):
    data = (source.parent / 'shared/hourglass_atlas.h').read_text()
    frames = [list(map(int, m.split(','))) for m in
              re.findall(r'\{([0-9, \t-]+)\},\s*// HOURGLASS_NEW_', data)]
    assert len(frames) == 53
    with Image.open(source / 'hourglass_atlas_0.png') as image:
        atlas = image.convert('RGBA')
    strip = Image.new('RGB', (76, 124 * len(frames)))
    for i, (page, x, y, w, h, ox, oy) in enumerate(frames):
        assert page == 0
        # Same Scene_Loader anchor and scale as platforms/pc/app_transitions.cpp.
        left = round((1156.8 + ox * .99766123) * 480 / 1280) - 396
        top = round((525.3 + oy * .99766123) * 272 / 720) - 136
        size = round(w * .99766123 * 480 / 1280), round(h * .99766123 * 272 / 720)
        assert 0 <= left <= 76-size[0] and 0 <= top <= 124-size[1], (i,left,top,size)
        sprite = atlas.crop((x,y,x+w,y+h)).resize(size, Image.Resampling.LANCZOS)
        strip.paste(sprite, (left, top + 124*i), sprite)
    indexed = strip.quantize(16, dither=Image.Dither.NONE)
    r,g,b = np.array(indexed.getpalette()[:48], dtype=np.uint16).reshape(16,3).T
    pal = ((r >> 3) | ((g >> 2) << 5) | ((b >> 3) << 11)).astype('<u2')
    idx = np.asarray(indexed).flatten()
    pal[idx[0]] = 0
    blob = b'HG13' + pal.tobytes() + (idx[::2] | (idx[1::2] << 4)).tobytes()
    assert len(blob) <= 262144
    (out / 'hourglass.bin').write_bytes(blob)
