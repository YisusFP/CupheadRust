"""PSP head tiles and foreground ear cutouts. The original green mask supplies alpha only."""
from pack_devil_attacks import HERE, source, Image, re, np, encode_gu
from check_devil_detail import decode, composite, BASE
import struct
OUT=HERE.parents[1]/'builds/psp-ear-test/assets'
text=(HERE.parents[1]/'shared/devil_p3_atlas.h').read_text()
rows=[list(map(int,re.findall(r'-?\d+',r.split('//')[0]))) for r in text.split('_FRAMES[',1)[1].split('};')[0].splitlines() if '//' in r]

def crop(i):
    p,x,y,w,h,*_=rows[i]
    return source(3,p).crop((x,y,x+w,y+h))

def ear(right,tick):
    head=(101 if right else 66)+tick//2
    mask=657+min(11,tick-(38 if right else 35))
    dw,dh,ox,oy=rows[head][-4:]
    mw,mh,mx,my=rows[mask][-4:]
    layer=Image.new('RGBA',(mw,mh))
    layer.paste(crop(head).resize((dw,dh),Image.Resampling.LANCZOS),(ox-mx,oy-my))
    alpha=crop(mask).getchannel('A').resize(layer.size,Image.Resampling.LANCZOS)
    from PIL import ImageChops
    layer.putalpha(ImageChops.multiply(layer.getchannel('A'),alpha))
    return layer

def build():
    OUT.mkdir(exist_ok=True,parents=True)
    pages=[]
    for start,count in [(66,35),(101,35),(136,28),(189,28),(217,13),(230,8),(238,10),(304,33)]:
        for i in range(count):
            if i%4==0: pages.append(Image.new('RGBA',(512,512)))
            tile=crop(start+i).resize((250,250),Image.Resampling.LANCZOS)
            pages[-1].paste(Image.fromarray(np.pad(np.asarray(tile),((3,3),(3,3),(0,0)),mode='edge')),((i%2)*256,(i//2%2)*256))
    assert len(pages)==50
    for right,start,end in [(False,35,50),(True,39,53)]:
        im=Image.new('RGBA',(512,512))
        for tick in range(start,end):
            i=tick-start
            tile=ear(right,tick).resize((122,122),Image.Resampling.LANCZOS)
            assert tile.getchannel('A').getextrema()[1]>128,(tick,right)
            im.paste(tile,(3+i%4*128,3+i//4*128))
        pages.append(im)
    for i,im in enumerate(pages):
        path=OUT/f'head_v2_{i}.gu'
        encode_gu(im,path)
        data=np.asarray(decode(path)).astype(int)
        assert np.abs(data[:,:,3]-np.asarray(im)[:,:,3]).mean()<6
        if i>=50:
            r,g,b,a=data.transpose(2,0,1)
            assert not ((g>r+30)&(g>b+30)&(a>80)).any()
    print('verified',len(pages))
if __name__=='__main__': build()

