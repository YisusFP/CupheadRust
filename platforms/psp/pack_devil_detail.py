"""Build optional PSP detail pages using only this checkout's packed QOI frames."""
from pathlib import Path
import argparse
import re
import struct
from PIL import Image
import numpy as np

from pack import HERE, SOURCE, encode_gu

OUT = HERE.parents[1] / "builds" / "psp-devil-test" / "assets"
CLIPS = (("BOMB_L",12,30), ("BOMB_R",14,30), ("SPIRAL",16,28))
SIZE = 164

def frames():
    text = (HERE.parents[1]/"shared/devil_p3_atlas.h").read_text()
    body = text.split("DEVIL_P3_FRAMES[",1)[1].split("};",1)[0]
    table = [tuple(map(int,re.findall(r"-?\d+",row.split("//")[0])))
             for row in body.splitlines() if "//" in row]
    tail = 81
    for clip,(name,src,expected) in enumerate(CLIPS):
        match = re.search(r"\{\s*(\d+),\s*(\d+),[^\n]*// DEVIL_P3_HEAD_"+name+r"\b",text)
        start,count = map(int,match.groups())
        rank = 0
        for local,row in enumerate(table[start:start+count]):
            if row[0] != src:
                continue
            slot = clip*27+rank if rank<27 else tail
            if rank>=27:
                tail += 1
            rank += 1
            yield name,local,slot,row
        if rank!=expected:
            raise ValueError(f"Unexpected {name} layout. Check devil_detail.h before rebuilding.")

def build(out):
    out.mkdir(parents=True,exist_ok=True)
    pages = [Image.new("RGBA",(512,512)) for _ in range(10)]
    seen=set()
    source=None
    last=None
    sizes=[]
    for name,local,slot,(p,x,y,w,h,dw,dh,ox,oy) in frames():
        if slot in seen or not 0<=slot<90:
            raise ValueError(slot)
        seen.add(slot)
        if p!=last:
            with Image.open(SOURCE/f"devil_p3_atlas_{p}.qoi") as im:
                source=im.convert("RGBA")
            last=p
        assert source.size==(4096,4096) and x+w<=4096 and y+h<=4096
        assert w/8<SIZE and h/8<SIZE
        sizes.append((w/8,h/8))
        # Sample only this sprite. Padded edges prevent the GU linear filter
        # from picking up colours from the neighbouring pose.
        tile=source.crop((x,y,x+w,y+h)).resize((SIZE,SIZE),Image.Resampling.LANCZOS)
        padded=Image.fromarray(np.pad(np.asarray(tile),((3,3),(3,3),(0,0)),mode="edge"))
        pages[slot//9].paste(padded,((slot%3)*170,((slot//3)%3)*170))
    assert seen==set(range(88))
    for i,im in enumerate(pages):
        path=out/f"hq_head_v1_{i}.gu"
        encode_gu(im,path)
        data=path.read_bytes()
        assert len(data)==263184 and struct.unpack_from("<4s4H",data)==(b"GU01",512,512,512,512)
        # Read back the actual swizzled PSP texture and check every pose.
        rgba=np.frombuffer(data[16:1040],np.uint8).reshape(256,4)
        ids=np.frombuffer(data[1040:],np.uint8).reshape(64,32,8,16).transpose(0,2,1,3).reshape(512,512)
        alpha=rgba[ids,3]
        for k in range(9):
            if 9*i+k not in seen:
                continue
            x,y=(k%3)*170+3,(k//3)*170+3
            before=np.asarray(im)[y:y+SIZE,x:x+SIZE,3].astype(float)
            after=alpha[y:y+SIZE,x:x+SIZE]
            assert after.max()>128 and np.mean(abs(before-after))<6
    print(len(seen),"poses verified, previous widths",min(w for w,h in sizes),max(w for w,h in sizes),
          "mean",sum(w for w,h in sizes)/len(sizes),"new width",SIZE)

if __name__=="__main__":
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--out",type=Path,default=OUT)
    build(parser.parse_args().out)
