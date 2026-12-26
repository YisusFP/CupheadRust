"""Build optional, RAM-resident PSP sprite sheets from shared atlas rectangles."""
from pathlib import Path
from functools import lru_cache
import re, struct, sys
import numpy as np
import lz4.block
from PIL import Image
ROOT=Path(__file__).resolve().parents[2]
NAMES='potato onion carrot slime frogs frogs_morph blimp flower blimp_extra'.split()
# Ordered by recurring poses, then attacks, then shorter transitions.
SETS={
0:[('potato',[0,1]),('onion',[0,1,17]),('carrot',[0,1,7,8]),('onion',[10,12,7]),('potato',[4,5,6]),('carrot',[4,5]),('onion',[4,5,6,18,11,19]),('potato',[2,3]),('carrot',[2,3])],
2:[('slime',range(14)),('slime',range(17,25)),('slime',range(38,44)),('slime',range(25,33)),('slime',[16]),('slime',[44,45,46]),('slime',[14,15]),('slime',[33,34,35,36]),('slime',[37,47]),('slime',range(48,55))],
3:[('frogs',[5,35]),('frogs_morph',[2,4,7,9]),('frogs',[7,9,12,13,18,37,42,43]),('frogs',[39,40,41,44,45]),('frogs',[11,14]),('frogs_morph',[13,14,18,19]),('frogs_morph',[0,1]),('frogs_morph',[6,8]),('frogs_morph',[3,5]),('frogs',[6,8,10]),('frogs_morph',[10,11])],
4:[('flower',[1,24]),('flower',range(19,22)),('flower',range(26,30)),('flower',range(13,19)),('flower',range(3,13)),('flower',[0,2]),('flower',[25]),('flower',[22,23])],
# Hilda: every clip seen while she changes shape. Without them the boss went soft for the whole transition.
5:[('blimp',[17,14,16,21,46]),('blimp',[1,2,3,4,5,11,12]),('blimp',[48,49,50,51]),('blimp',[6,7]),('blimp',[22,23,24]),('blimp',[10]),
   ('blimp',[20]),('blimp',[41,42,43]),('blimp',[44]),('blimp',[45]),('blimp',[53]),('blimp',[29]),('blimp',[27,30]),
   ('blimp_extra',[36]),('blimp',[26]),('blimp_extra',[46]),('blimp',[25]),('blimp_extra',[45]),('blimp',[32,34,35,36]),
   ('blimp',[38,39,40]),('blimp',[8,9]),('blimp',[15]),('blimp',[0,18,19])]
}
@lru_cache(None)
def atlas(name):
    s=(ROOT/'shared'/f'{name}_atlas.h').read_text()
    rows=re.findall(r'\{\s*(\d+),\s*(\d+),\s*(\d+),\s*(\d+),\s*(\d+),',s.split('_FRAMES[',1)[1].split('};')[0])
    anim=re.findall(r'\{\s*(\d+),\s*(\d+),\s*[\d.]+f,\s*(?:true|false)\s*\},?\s*// (\w+)',s)
    return [tuple(map(int,r)) for r in rows],anim
@lru_cache(12)
def source(name,p):
    ext='qoi' if name in ('flower','blimp') else 'png'
    with Image.open(ROOT/'assets'/f'{name}_atlas_{p}.{ext}') as im:
        return im.convert('RGBA')
def encode(im):
    q=im.quantize(256,method=Image.Quantize.FASTOCTREE)
    pal=bytes(q.getpalette('RGBA')).ljust(1024,b'\0')
    assert len(pal)==1024
    data=np.asarray(q).reshape(64,8,32,16).transpose(0,2,1,3).tobytes()
    compressed=lz4.block.compress(data,mode='high_compression',compression=12,store_size=False)
    assert lz4.block.decompress(compressed,uncompressed_size=512**2)==data
    return pal+compressed
def tiles(name,ids,seen):
    rows,anim=atlas(name)
    items={}
    for i in ids:
        a,b,_=anim[i]
        for p,x,y,w,h in rows[int(a):int(a)+int(b)]:
            key=((NAMES.index(name)+1)*256+p,x,y,w,h)
            if key in seen or key in items or not w*h:continue
            scale=min(.375,508/max(w,h))
            if scale<=.265:continue
            W,H=max(1,round(w*scale)),max(1,round(h*scale))
            items[key]=(W,H)
    pages=[];shelves=[];coords={}
    for key,(w,h) in sorted(items.items(),key=lambda e:-e[1][1]):
        for line in shelves:
            if h+4<=line[3] and line[1]+w+4<=512:break
        else:
            if not shelves or shelves[-1][2]+shelves[-1][3]+h+4>512:
                pages.append(Image.new('RGBA',(512,512)))
                v=0
            else:v=shelves[-1][2]+shelves[-1][3]
            line=[len(pages)-1,0,v,h+4];shelves.append(line)
        page,u,v,_=line
        coords[key]=(page,u+2,v+2,w,h)
        line[1]+=w+4
    for key,(j,u,v,W,H) in sorted(coords.items()):
        code,x,y,w,h=key
        src=source(name,code%256)
        assert x+w<=src.width and y+h<=src.height and u+W<=510 and v+H<=510
        im=src.crop((x,y,x+w,y+h)).resize((W,H),Image.Resampling.LANCZOS)
        pages[j].paste(Image.fromarray(np.pad(np.asarray(im),((2,2),(2,2),(0,0)),mode='edge')),(u-2,v-2))
    return coords,[encode(im) for im in pages]
# Conservative free space in each stage bank, in KiB. Runtime checks the actual lock.
# Level 5 counts the free partition memory that isle_detail.h takes first.
TAIL_KIB={0:1300,2:2000,3:315,4:1250,5:990}
def build(out):
    out.mkdir(parents=True,exist_ok=True)
    for level,groups in SETS.items():
        mapping={};blocks=[]
        for name,ids in groups:
            coords,data=tiles(name,ids,mapping)
            size=sum(map(len,blocks+data))+20*(len(coords)+len(mapping))+16+4*len(blocks+data)
            accept=size<=6*262144+TAIL_KIB[level]*1024 and len(blocks+data)<=96
            print(level,name,list(ids)[:2],len(coords),len(data),sum(map(len,data)),accept,flush=True)
            if not accept:continue
            for key,(p,*uv) in coords.items():mapping[key]=(p+len(blocks),*uv)
            blocks+=data
        raw=struct.pack('<4sIII',b'IBQ1',level,len(mapping),len(blocks))
        raw+=b''.join(struct.pack('<10H',*key,*uv) for key,uv in sorted(mapping.items()))
        raw+=b''.join(struct.pack('<I',len(d)) for d in blocks)+b''.join(blocks)
        print('FINAL',level,len(mapping),len(blocks),len(raw),flush=True)
        (out/f'isle_detail_{level}.bin').write_bytes(raw)
if __name__=='__main__':build(Path(sys.argv[1]))

