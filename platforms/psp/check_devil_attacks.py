"""Verify page bounds and sample the decoded PSP textures against source poses."""
from pack_devil_attacks import HERE, OUT, source, re, np, Image
from check_devil_detail import BASE, decode, composite

def check():
    header=(HERE/"attack_tiles.inc").read_text()
    seen=set()
    for phase in (1,3):
        atlas=(HERE.parents[1]/f"shared/devil_p{phase}_atlas.h").read_text()
        frames=[list(map(int,re.findall(r"-?\d+",r.split("//")[0])))
                for r in atlas.split("_FRAMES[",1)[1].split("};")[0].splitlines() if "//" in r]
        tiles=[list(map(int,re.findall(r"\d+",r))) for r in
               header.split(f"tiles{phase}[]=",1)[1].split("};")[0].splitlines()[1:]]
        assert len(tiles)==len(frames)
        errors=[]
        for a,b,name in re.findall(r"{\s*(\d+),\s*(\d+),[^\n]+// DEVIL_(\w+)",atlas):
            selected=[]
            for i in range(int(a),int(a)+int(b)):
                page,x,y,w,h=tiles[i]
                if not page: continue
                assert 'IDLE' not in name and x>=3 and y>=3 and x+w<=509 and y+h<=509
                assert (OUT/f"atk_v1_{page-1}.gu").stat().st_size==263184
                selected.append(i)
                seen.add(page)
            if not selected: continue
            i=selected[len(selected)//2]
            page,x,y,w,h=tiles[i]
            p,u,v,W,H,dw,dh,_,_=frames[i]
            im=source(phase,p)
            scale=.375*(1 if phase==1 else .811)
            size=max(1,round(dw*scale)),max(1,round(dh*scale))
            goal=composite(im.crop((u,v,u+W,v+H)).resize(size,Image.Resampling.LANCZOS))
            rx,ry=512/im.width,512/im.height
            old=decode(BASE/f"devil_p{phase}_atlas_{p}.gu").resize(size,Image.Resampling.BILINEAR,
                box=(u*rx,v*ry,(u+W)*rx,(v+H)*ry))
            new=decode(OUT/f"atk_v1_{page-1}.gu").resize(size,Image.Resampling.BILINEAR,box=(x,y,x+w,y+h))
            errors.append([float(np.abs(composite(img)-goal).mean()) for img in (old,new)])
        a,b=np.mean(errors,axis=0)
        print(phase,len(errors),sum(x>y for x,y in errors),a,b)
        assert b<a
    print(len(seen),"pages used")

if __name__=="__main__":
    check()
