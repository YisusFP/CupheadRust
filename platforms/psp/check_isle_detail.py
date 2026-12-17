"""Check native PSP detail banks against source images at nominal display scale."""
from pack_isle_detail import ROOT, source, NAMES, atlas, SETS, np, Image, lz4, struct
from check_devil_detail import decode, composite, BASE

def verify(folder):
    for level in SETS:
        buf=(folder/f'isle_detail_{level}.bin').read_bytes()
        magic,idx,n,m=struct.unpack_from('<4sIII',buf)
        assert magic==b'IBQ1' and idx==level and len(buf)<=10*262144 and 0<m<=96
        rows=list(struct.iter_unpack('<10H',buf[16:16+20*n]))
        assert rows==sorted(rows) and len({r[:5] for r in rows})==n
        sizes=struct.unpack_from('<%dI'%m,buf,16+20*n)
        off=16+20*n+4*m
        sheets=[]
        for size in sizes:
            palette=np.frombuffer(buf[off:off+1024],np.uint8).reshape(256,4)
            ids=lz4.block.decompress(buf[off+1024:off+size],uncompressed_size=262144)
            ids=np.frombuffer(ids,np.uint8).reshape(64,32,8,16).transpose(0,2,1,3).reshape(512,512)
            sheets.append(Image.fromarray(palette[ids]))
            off+=size
        assert off==len(buf)
        errors=[]
        for key,x,y,w,h,p,u,v,W,H in rows:
            name=NAMES[key//256-1]
            page=key%256
            assert (page,x,y,w,h) in atlas(name)[0]
            ref=source(name,page).crop((x,y,x+w,y+h))
            size=(max(1,round(w*480/1280)),max(1,round(h*272/720)))
            target=composite(ref.resize(size,Image.Resampling.LANCZOS))
            old=decode(BASE/f'{name}_atlas_{page}.gu').resize(size,Image.Resampling.BILINEAR,box=(x/4,y/4,(x+w)/4,(y+h)/4))
            new=sheets[p].crop((u,v,u+W,v+H)).resize(size,Image.Resampling.BILINEAR)
            errors.append([np.abs(composite(im)-target).mean() for im in (old,new)])
        a,b=np.mean(errors,axis=0)
        print(level,n,m,round(float(a),3),round(float(b),3),round(float(100*(1-b/a)),2),flush=True)
        assert b<a
if __name__=='__main__':verify(ROOT/'builds/psp-isle-detail/assets')
