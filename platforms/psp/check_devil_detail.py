"""Offline comparison at the phase-two zoom, with bilinear texture sampling."""
from pack_devil_detail import frames, OUT, SOURCE, SIZE
from pack import OUT as BASE
from PIL import Image
import numpy as np
from functools import lru_cache

@lru_cache(maxsize=14)
def decode(path):
    data=path.read_bytes()
    palette=np.frombuffer(data[16:1040],np.uint8).reshape(256,4)
    ids=np.frombuffer(data[1040:],np.uint8).reshape(64,32,8,16).transpose(0,2,1,3).reshape(512,512)
    return Image.fromarray(palette[ids])

def composite(im):
    a=np.asarray(im,dtype=np.float32)
    return 128+(a[:,:,:3]-128)*a[:,:,3:]/255

def check():
    errors={}
    last=None
    for name,local,slot,(p,x,y,w,h,dw,dh,ox,oy) in frames():
        if p!=last:
            source=Image.open(SOURCE/f"devil_p3_atlas_{p}.qoi")
            last=p
        size=(round(dw*480/1280*.811),round(dh*272/720*.811))
        goal=composite(source.crop((x,y,x+w,y+h)).convert("RGBA").resize(size,Image.Resampling.LANCZOS))
        base=decode(BASE/f"devil_p3_atlas_{p}.gu")
        old=base.resize(size,Image.Resampling.BILINEAR,box=(x/8,y/8,(x+w)/8,(y+h)/8))
        u,v=3+slot%3*170,3+(slot//3)%3*170
        page=decode(OUT/f"hq_head_v1_{slot//9}.gu")
        new=page.resize(size,Image.Resampling.BILINEAR,box=(u,v,u+SIZE,v+SIZE))
        errors.setdefault(name,[]).append([float(np.abs(composite(img)-goal).mean()) for img in (old,new)])
    for name,rows in errors.items():
        a,b=np.mean(rows,axis=0)
        print(name,len(rows),round(a,3),round(b,3),round(100*(1-b/a),1),sum(y<x for x,y in rows))
        assert b<a
if __name__=="__main__":
    check()
