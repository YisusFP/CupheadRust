from pathlib import Path
from pack import SOURCE,Image,np,struct,re
from pack_devil_cache import ENTRY,lz4
import sys
root=Path('../../builds/bg-trial')
base=root/'original'
out=root/'assets'
psp=Path('E:/PSP/GAME/CupheadRustGU/assets')
def pages(group,prefix):
    s=(SOURCE.parent/'shared'/(group+'_atlas.h')).read_text(encoding='utf8')
    frames=re.findall(r'\{\s*(\d+),',s.split('static const SpriteFrame ')[1].split('};')[0])
    return {group+'_atlas_'+frames[i]+'.gu' for a,n in re.findall(r'\{\s*(\d+),\s*(\d+),.*?// '+prefix,s) for i in range(int(a),int(a)+int(n))}
names=pages('flower','FL_BG_')|pages('blimp','BBG_')
names.update(p.with_suffix('.gu').name for p in SOURCE.glob('*bg*atlas*') if p.stem.startswith(('veggies_bg','slime_bg','frogs_bg','devil_bg')))

import imagequant
def pixels(raw):
    pal=np.frombuffer(raw[:1024],np.uint8).reshape(256,4)
    idx=np.frombuffer(raw[1024:],np.uint8).reshape(64,32,8,16).transpose(0,2,1,3).reshape(512,512)
    rgba=pal[idx].astype(np.float32)
    rgba[:,:,:3]*=rgba[:,:,3:]/255
    return rgba
def improve(name,h,old):
    path=next(SOURCE.glob(Path(name).stem+'.*'))
    im=Image.open(path).convert('RGBA')
    assert struct.unpack('<4s4H4x',h)==(b'GU01',*im.size,512,512)
    im=im.resize((512,512),Image.Resampling.LANCZOS)
    ref=np.asarray(im,dtype=np.float32)
    ref[:,:,:3]*=ref[:,:,3:]/255
    def error(raw):
        diff=pixels(raw)-ref
        return np.mean(diff**2),np.mean(diff[:,:,3]**2)
    before,alpha=error(old[:1024]+lz4.block.decompress(old[1024:],uncompressed_size=512**2))
    for colors in (256,160,96,64,40):
        ix,pal=imagequant.quantize_raw_rgba_bytes(im.tobytes(),512,512,0,colors)
        buf=np.frombuffer(bytes(ix),np.uint8).reshape(64,8,32,16).transpose(0,2,1,3).tobytes()
        pal=bytes(pal).ljust(1024,b'\0')
        block=pal+lz4.block.compress(buf,mode='high_compression',compression=12,store_size=False)
        if len(block)>len(old):continue
        after,a=error(pal+buf)
        if after<before*.97 and a<=alpha*1.1+1:
            assert lz4.block.decompress(block[1024:],uncompressed_size=512**2)==buf
            print(name,colors,round(float(before),2),round(float(after),2),flush=True)
            (out/name).write_bytes(h+pal+buf)
            return block
        break
    print(name,'skip',flush=True)
    return old

def build():
    base.mkdir(parents=True,exist_ok=True)
    out.mkdir(exist_ok=False)
    for boss in 'veggies slime frogs flower blimp devil'.split():
        bank=boss+'.lz4'
        if not (base/bank).exists(): (base/bank).write_bytes((psp/bank).read_bytes())
        d=bytearray((base/bank).read_bytes())
        assert d[:4]==b'DLZ1'
        for i in range(struct.unpack_from('<I',d,4)[0]):
            pos=8+i*ENTRY.size
            x,h,o,z=ENTRY.unpack_from(d,pos)
            name=x.split(b'\0')[0].decode()[7:]
            if name not in names:continue
            old=bytes(d[o:o+z])
            block=improve(name,h,old)
            d[o:o+z]=block.ljust(z,b'\0')
            ENTRY.pack_into(d,pos,x,h,o,len(block))
        (out/bank).write_bytes(d)
if __name__=='__main__':build()

