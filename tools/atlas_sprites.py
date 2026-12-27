"""Sprites del export que viven en un SpriteAtlas (su .asset no trae textura): pagina y recorte salen del bundle atlas_*.

`AtlasArt` es `pack_circus_atlas.Art` con ese camino anadido; el recorte, el pivote y la malla quedan igual.
"""
import json
import math
import os
import pickle
import re
import struct
import zlib
from pathlib import Path

import numpy as np
from PIL import Image, ImageChops, ImageDraw

import unity_bundle
from pack_circus_atlas import Art

Image.MAX_IMAGE_PIXELS = None  # paginas de 4096x4096
TURNS = {1: Image.Transpose.FLIP_LEFT_RIGHT, 2: Image.Transpose.FLIP_TOP_BOTTOM, 3: Image.Transpose.ROTATE_180,
         4: Image.Transpose.ROTATE_270}


def pair(text, key, names='xy'):
    found = re.search(key + r': \{' + ', '.join(n + r': ([-\d.e]+)' for n in names), text)
    return [float(v) for v in found.groups()]


class AtlasArt(Art):
    def __init__(self, assets, bundles, shrink=()):
        """shrink: [(patron, factor)] de lo que se guarda a menos resolucion."""
        super().__init__(assets)
        self.bundles, self.table, self.shrink = bundles, None, shrink
        cache = os.environ.get('META_CACHE')
        self.saved = Path(cache) / 'atlas_pages.json' if cache else None
        self.cuts = Path(cache) / 'cut' if cache else None  # recortes ya hechos: abrir cada pagina cuesta medio segundo
        self.pngs = json.loads(self.saved.read_text()) if self.saved and self.saved.exists() else {}

    def packed(self, key):
        if self.table is None:
            self.table = {}
            for bundle in self.bundles:
                rows, pages = unity_bundle.sprite_atlas(self.assets / 'StreamingAssets/AssetBundles' / f'atlas_{bundle}')
                for k, d in rows.items():
                    name, w, h = pages[d['page']]
                    self.table.setdefault(k, dict(d, page=f"{bundle}:{d['page']}", texture=name, size=(w, h)))
        return self.table[key]

    def png(self, d):
        """El export llama igual a todas las paginas de un atlas (y les pone _0, _1...): la buena es la que no tiene nada
        opaco fuera de los recortes de la pagina."""
        if d['page'] not in self.pngs:
            folder = self.assets / 'Texture2D'
            files = [f for f in os.listdir(folder) if re.fullmatch(re.escape(d['texture']) + r'(_\d+)?\.png', f)]
            if len(files) > 1:
                w, h = d['size']
                used = np.zeros((h // 4, w // 4), bool)
                for o in self.table.values():
                    if o['page'] == d['page']:
                        x, y, rw, rh = o['rect']
                        used[int((h - y - rh) // 4):int((h - y) // 4) + 1, int(x // 4):int((x + rw) // 4) + 1] = True

                def outside(f):
                    alpha = np.asarray(Image.open(folder / f).convert('RGBA').reduce(4))[..., 3] > 8
                    return (alpha & ~used).sum() / max(1, alpha.sum()) if alpha.shape == used.shape else 9
                files.sort(key=outside)
            self.pngs[d['page']] = files[0]
            if self.saved:
                self.saved.write_text(json.dumps(self.pngs))
        return str(self.assets / 'Texture2D' / self.pngs[d['page']])

    def include(self, name, img, left, top, unit):
        """Un dibujo hecho aqui (parches, piezas giradas)."""
        self.items[name] = dict(name=name, img=img, w=img.width, h=img.height, left=left, top=top, unit=unit, zones=0,
                                id=len(self.order))
        self.order.append(name)
        return self.items[name]['id']

    def load(self, guid):
        img, left, top, unit = self.whole(guid)
        k = next((k for pattern, k in self.shrink if re.match(pattern, self.names[guid])), 1)
        if k == 1:
            return img, left, top, unit
        size = math.ceil(img.width * k), math.ceil(img.height * k)
        # caja exacta de k: lo que falta repite el borde, para que las tiras que se repiten no dejen costura
        full = Image.new('RGBA', (math.ceil(size[0] / k), math.ceil(size[1] / k)))
        for x in range(full.width - img.width, -1, -1):
            for y in range(full.height - img.height, -1, -1):
                full.paste(img, (x, y))
        small = full.convert('RGBa').resize(size, Image.Resampling.LANCZOS, (0, 0, size[0] / k, size[1] / k))
        return small.convert('RGBA'), left, top, unit / k

    def whole(self, guid):
        saved = self.cuts and self.cuts / (self.names[guid] + '.pkl')
        if saved and saved.exists():
            mode, size, data, *at = pickle.loads(saved.read_bytes())
            return Image.frombytes(mode, size, zlib.decompress(data)), *at
        out = self.cut_out(guid)
        if saved:
            self.cuts.mkdir(exist_ok=True)
            saved.write_bytes(pickle.dumps((out[0].mode, out[0].size, zlib.compress(out[0].tobytes(), 1), *out[1:])))
        return out

    def cut_out(self, guid):
        text = (self.assets / 'Sprite' / (self.names[guid] + '.asset')).read_text(encoding='utf8')
        if re.search(r'm_RD:.*?texture:\s*\{[^}]*guid', text, re.S):
            return super().load(guid)
        d = self.packed(re.search(r'm_RenderDataKey:\s*(\w{32})', text)[1])
        path = self.png(d)
        if path not in self.sheets:
            if len(self.sheets) > 4:
                self.sheets.clear()
            self.sheets[path] = Image.open(path).convert('RGBA')
        sheet = self.sheets[path]
        x, y, w, h = d['rect']
        x0, y0, w, h = round(x), round(sheet.height - y - h), round(w), round(h)
        img = sheet.crop((x0, y0, x0 + w, y0 + h))
        if d['turn']:
            img = img.transpose(TURNS[d['turn']])
        rect = [float(v) for v in re.search(r'm_Rect:\s+serializedVersion: 2\s+x: (\S+)\s+y: (\S+)\s+width: (\S+)\s+height: (\S+)',
                                            text).groups()]
        ppu = float(re.search(r'm_PixelsToUnits: (\S+)', text)[1])
        pivot = pair(text, 'm_Pivot')
        # pivote en pixeles del recorte, desde abajo a la izquierda
        ox, oy = (pivot[k] * rect[2 + k] - (d['off'][k] - rect[k]) for k in (0, 1))
        index = bytes.fromhex(re.search(r'm_IndexBuffer: (\w+)', text)[1])
        index = struct.unpack(f'<{len(index) // 2}H', index)
        count = int(re.search(r'm_VertexCount: (\d+)', text)[1])
        data = bytes.fromhex(re.search(r'_typelessdata: (\w+)', text)[1])
        verts = [struct.unpack_from('<2f', data, i * (len(data) // count)) for i in range(count)]
        mask = Image.new('L', img.size)
        draw = ImageDraw.Draw(mask)
        for t in range(0, len(index), 3):
            draw.polygon([(verts[i][0] * ppu + ox, h - (verts[i][1] * ppu + oy)) for i in index[t:t + 3]], fill=255)
        img.putalpha(ImageChops.multiply(img.getchannel('A'), mask))
        box = img.getchannel('A').getbbox() or (0, 0, 1, 1)
        return img.crop(box), (box[0] - ox) / ppu, (h - box[1] - oy) / ppu, 1 / ppu
