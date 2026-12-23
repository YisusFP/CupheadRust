"""El desierto de Djimmi: anim_level_flying_genie_background, 288 cuadros de pantalla completa a 24 por segundo.

Como textura serian 50 paginas, asi que van en JPEG uno detras de otro y shared/jpeg_loop.cpp los decodifica mientras
se juega. Un JPEG no tiene transparencia: debajo de cada cuadro va, en gris, el alfa de sus primeras filas (el
horizonte), que es lo unico que no es opaco.

assets/djimmi_dunes.jpgs: 'JPGS', y en uint32 cuadros, ancho, alto, filas de alfa y el inicio de cada JPEG (y el fin).
"""
import io
import re
import struct
import numpy as np
from PIL import Image
from pack_isle2 import ROOT, UNITY
from unity_extract import build_guid_map, load_sprite

FRAMES = 288
LEFT, TOP, WIDTH, HEIGHT, SOFT = -656, 240, 1312, 576, 172  # caja comun de todos los cuadros, desde su pivote

textures, sheets, blobs = build_guid_map(), {}, []
assert len(re.findall('fileID: 21300000', (
    UNITY / 'AnimationClip/anim_level_flying_genie_background.anim').read_text())) >= FRAMES
for i in range(1, FRAMES + 1):
    if len(sheets) > 4:
        sheets.clear()
    art, x, _, _, top = load_sprite(f'genie_bg_{i:04}', textures, sheets)
    frame = Image.new('RGBA', (WIDTH, HEIGHT))
    frame.paste(art, (round(x) - LEFT, TOP - round(top)))
    rgba = np.array(frame)
    alpha = rgba[..., 3]
    assert (alpha[SOFT:HEIGHT - 16, 24:-24] > 245).all(), i
    # bajo lo transparente sigue el color del borde, para que el JPEG no lo manche de negro
    first = np.argmax(alpha > 200, axis=0)
    rows = np.maximum(np.arange(HEIGHT)[:, None], first[None])
    color = np.take_along_axis(rgba[..., :3], rows[..., None], 0)
    sheet = np.concatenate([color, np.repeat(alpha[:SOFT, :, None], 3, 2)])
    out = io.BytesIO()
    Image.fromarray(sheet).save(out, 'JPEG', quality=86, subsampling=0, optimize=True)
    blobs.append(out.getvalue())
starts = np.cumsum([20 + 4 * (FRAMES + 1)] + [len(b) for b in blobs]).tolist()
path = ROOT / 'assets/djimmi_dunes.jpgs'
path.write_bytes(b'JPGS' + struct.pack(f'<4I{FRAMES + 1}I', FRAMES, WIDTH, HEIGHT, SOFT, *starts) + b''.join(blobs))
print(path.name, FRAMES, 'cuadros', path.stat().st_size >> 20, 'MB')
