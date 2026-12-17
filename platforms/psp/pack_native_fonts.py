"""Repack glyphs at native resolution for PSP. No interpolation or color changes."""
from pathlib import Path
import re, struct

ROOT = Path(__file__).resolve().parents[2]

def layout():
    data = (ROOT/"shared/bitmap_fonts_data.h").read_text()
    for name,body in re.findall(r'BitmapGlyph BMF_GLYPHS_(\w+)\[\] = \{(.*?)\};', data, re.S):
        glyphs = [tuple(map(int,m)) for m in re.findall(r'\{ \d+u, (\d+), (\d+), (\d+), (\d+),', body)]
        assert glyphs
        xy = [(0,0)]*len(glyphs)
        x=y=2
        row=0
        for i in sorted(range(len(glyphs)),key=lambda i:-glyphs[i][3]):
            _,_,w,h=glyphs[i]
            if x+w>510:
                y+=row+3
                x=2
                row=0
            assert y+h<=510
            xy[i]=(x,y)
            x+=w+3
            row=max(row,h)
        yield name.lower(),glyphs,xy

def header():
    rows=[]
    for name,g,xy in layout():
        rows.append('static constexpr unsigned short xy_'+name+'[][2]={'+','.join('{%d,%d}'%p for p in xy)+'};')
    rows.append('static const unsigned short (*const native_xy[])[2]={'+','.join('xy_'+n for n,_,_ in layout())+'};')
    rows.append('static const char* const native_path[]={'+','.join('"assets/fonts/full_'+n+'.gu"' for n,_,_ in layout())+'};')
    return '\n'.join(rows)+'\n'

def build(out):
    from PIL import Image
    import numpy as np
    out.mkdir(exist_ok=True,parents=True)
    for name,g,xy in layout():
        src=np.array(Image.open(ROOT/('assets/fonts/bitmap_'+name+'.png')).convert('RGBA'))
        assert (src[src[:,:,3]>0,:3]==255).all()
        page=np.zeros((512,512),dtype=np.uint8)
        for (u,v,w,h),(x,y) in zip(g,xy):
            page[y:y+h,x:x+w]=src[v:v+h,u:u+w,3]
        pal=b''.join(bytes([255,255,255,a]) for a in range(256))
        data=page.reshape(64,8,32,16).transpose(0,2,1,3).tobytes()
        f=out/('full_'+name+'.gu')
        f.write_bytes(struct.pack('<4s4H4x',b'GU01',512,512,512,512)+pal+data)
        decoded=np.frombuffer(f.read_bytes()[1040:],dtype=np.uint8).reshape(64,32,8,16).transpose(0,2,1,3).reshape(512,512)
        for (u,v,w,h),(x,y) in zip(g,xy):
            assert np.array_equal(decoded[y:y+h,x:x+w],src[v:v+h,u:u+w,3])
        print(name,len(g),'verified')

if __name__=='__main__':
    import sys
    build(Path(sys.argv[1]))
