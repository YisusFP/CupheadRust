from pathlib import Path
import re,struct,sys,zlib
import numpy as np
from PIL import Image
try:
    import imagequant
except ImportError:
    imagequant=None
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[1]
sys.path.insert(0,str(ROOT/'tools'))
import unity_extract as unity
out=ROOT/'builds/psp-mug/assets'
(out/'mug').mkdir(exist_ok=True,parents=True)
def encode(im,path,orig):
    w,h=im.size
    rgba=im.convert('RGBA')
    if imagequant is not None:
        ix,pal=imagequant.quantize_raw_rgba_bytes(rgba.tobytes(),w,h,0,256)
        arr=np.frombuffer(bytes(ix),np.uint8)
        pal_bytes=bytes(pal).ljust(1024,b'\0')
    else:
        indexed=rgba.quantize(256,method=Image.Quantize.FASTOCTREE)
        arr=np.asarray(indexed,np.uint8)
        pal_bytes=bytes(indexed.getpalette('RGBA')).ljust(1024,b'\0')
    data=arr.reshape(h//8,8,w//16,16).transpose(0,2,1,3).tobytes()
    path.write_bytes(struct.pack('<4s4H4x',b'GU01',*orig,w,h)+pal_bytes+data)
from mug_pose import name_for, generate
def build():
    guid=unity.build_guid_map()
    cache={}
    paths=[];tiles={};sheets=[];groups=[];hot_counts={}
    # Escala nativa PSP 3/8 (0.375) en combate a pie, avion y Devil intro; mapa mantiene .78.
    for group,(atlas,file,scale) in enumerate([('worldmap','map_cuphead_atlas',.78),('cuphead','cuphead_atlas_{}',.375),('blimp','blimp_atlas_{}',.375),('player_scared','player_scared_atlas',.375)]):
        rows=[];seen={}
        for line in (ROOT/'shared'/f'{atlas}_atlas.h').read_text().splitlines():
            if '// ' not in line:continue
            label=line.split('// ')[-1].strip()
            if not label.startswith(('cuphead_','plane_cuphead_','player_ch_scared_')):continue
            p,x,y,w,h=map(int,re.findall(r'\d+',line.split('//')[0].replace('PLAYER_SCARED_PAGE','0'))[:5])
            path='assets/'+file.format(p)+'.gu'
            if path not in paths:paths.append(path)
            entry=(paths.index(path),x,y,w,h)
            key=('player_mm_scared_%04d'%(1+round((int(label[-4:])-1)*1.5))) if group==3 else name_for(label)
            if key not in seen:
                im=unity.load_sprite(key,guid,cache,use_world_scale=False)[0]
                assert im.getbbox(),key
                ratio=min(scale,508/max(w,h))
                a,b=max(1,round(w*ratio)),max(1,round(h*ratio))
                im=im.resize((a,b),Image.Resampling.LANCZOS)
                row=next((q for q in rows if b<=q[3]<=b*1.45 and q[1]+a+2<=512),None)
                if row is None:
                    v=rows[-1][2]+rows[-1][3]+4 if rows else 2
                    if not rows or v+b+2>512:
                        sheets.append(Image.new('RGBA',(512,512)));groups.append(group)
                        v=2
                    row=[len(sheets)-1,2,v,b];rows.append(row)
                i,u,v,_=row
                sheets[i].paste(im,(u,v));row[1]+=a+4
                seen[key]=(i,u,v,a,b)
            if group==1 and label.startswith(('cuphead_idle_','cuphead_run_','cuphead_jump_','cuphead_shoot_straight_','cuphead_run_shoot_')):
                pg=seen[key][0]
                hot_counts[pg]=hot_counts.get(pg,0)+1
            assert tiles.setdefault(entry,seen[key])==seen[key]
        print(atlas,len(seen),groups.count(group),flush=True)
    hot_foot=sorted(hot_counts,key=lambda pg:(-hot_counts[pg],pg))[:4]
    header='static const char* const mugPaths[]={'+','.join('"'+p+'"' for p in paths)+'};\n'
    header+='static const unsigned char mugGroup[]={'+','.join(map(str,groups))+'};\n'
    header+='static const unsigned char mugHotFoot[]={'+','.join(map(str,hot_foot))+'};\nstatic const MugTile mugTiles[]={\n'
    header+=''.join('{'+','.join(map(str,k+v))+'},\n' for k,v in sorted(tiles.items()))+'};\n'
    prefix='v%08x_'%zlib.crc32(header.encode())
    for old in (out/'mug').glob('v????????_*.gu'):
        old.unlink()
    for i,im in enumerate(sheets):encode(im,out/'mug'/f'{prefix}{i}.gu',(512,512))
    (HERE/'mug_tiles.inc').write_text(header+'static const char mugPrefix[]="'+prefix+'";\n')
def cards():
    folder=out/'map_ui';folder.mkdir(exist_ok=True)
    for src in (ROOT/'assets/map_ui').glob('*.png'):
        if not src.stem.startswith(('title_','card_')) or src.stem=='card_fader':continue
        im=Image.open(src).convert('RGBA')
        base=ROOT/'builds/psp/assets/map_ui'/(src.stem+'.gu')
        w,h,tw,th=struct.unpack_from('<4H',base.read_bytes(),4)
        assert im.size==(w,h)
        encode(im.resize((tw,th),Image.Resampling.LANCZOS),folder/base.name,im.size)
if __name__=='__main__':
    build()
    generate()
    cards()
