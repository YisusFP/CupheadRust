"""Build the optional host0 tree scenery sheet from supplied source atlases."""
from pathlib import Path
import struct
import sys

import numpy as np
from PIL import Image

# Source page, crop, fraction of the PSP quarter-size atlas, padded destination.
tiles = [
    (13, (0,1428,1172,482), .50, (304,2)),
    (15, (0,0,1172,482), .50, (304,66)),
    (14, (0,0,910,912), .50, (180,2)),
    (14, (0,0,910,912), .75, (2,2)),
]


def build(source, output):
    sheet = Image.new("RGBA", (512,256))
    used = np.zeros((256,512), dtype=bool)
    for page,(x,y,w,h),scale,(u,v) in tiles:
        size = tuple(int(dim*scale/4+.5) for dim in (w,h))
        with Image.open(source/f"tree_atlas_{page}.png") as im:
            assert im.size == (2048,2048)
            tile = im.crop((x,y,x+w,y+h)).convert("RGBA").resize(size,Image.Resampling.LANCZOS)
        # Two replicated edge pixels isolate adjacent images under bilinear filtering.
        pixels = np.pad(np.asarray(tile), ((2,2),(2,2),(0,0)), mode="edge")
        region = used[v-2:v+size[1]+2,u-2:u+size[0]+2]
        assert region.shape == pixels.shape[:2] and not region.any()
        region[:] = True
        sheet.paste(Image.fromarray(pixels),(u-2,v-2))
        print(page, scale, size, u, v)
    indexed = sheet.quantize(256,method=Image.Quantize.FASTOCTREE)
    palette = bytes(indexed.getpalette("RGBA")).ljust(1024, bytes(1))
    blocks = np.asarray(indexed).reshape(32,8,32,16).transpose(0,2,1,3)
    data = struct.pack("<4s4H4x",b"GU01",512,256,512,256)+palette+blocks.tobytes()
    assert len(data)==132112
    tmp=output.with_suffix(".part")
    tmp.write_bytes(data)
    tmp.replace(output)


if __name__=="__main__":
    build(Path(__file__).resolve().parents[2]/"assets",Path(sys.argv[1]))
