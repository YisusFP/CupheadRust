"""Build read-only DLZ1 sidecars from existing PSP textures; verify lossless roundtrip."""
import re
import struct
from pathlib import Path
import lz4.block as lz
HERE=Path(__file__).resolve().parent
builds=HERE.parents[1]/'builds'
out=builds/'psp-fast/assets'
out.mkdir(parents=True,exist_ok=True)
sources={}
def mug_meta():
    text=(HERE/'mug_tiles.inc').read_text(encoding='utf-8')
    prefix=re.search(r'mugPrefix\[\]="([^"]+)"',text)[1]
    groups=[int(x) for x in re.search(r'mugGroup\[\]=\{([^}]+)\}',text)[1].split(',')]
    return prefix,groups
def hero_count():
    text=(HERE/'actor_tiles.inc').read_text(encoding='utf-8')
    return int(re.search(r'heroCount=(\d+)',text)[1])
def pack(name,files,limit=None):
    payload=bytearray()
    table=[]
    begin=8+88*len(files)
    for f in files:
        key='assets/'+f.relative_to(next(p for p in f.parents if p.name=='assets')).as_posix()
        raw=f.read_bytes()
        assert raw[:4]==b'GU01' and len(raw)==263184 and key not in sources
        sources[key]=f
        compressed=raw[16:1040]+lz.compress(raw[1040:],mode='high_compression',compression=12,store_size=False)
        assert len(compressed)<=144*1024,(key,len(compressed))
        table.append(struct.pack('<64s16sII',key.encode(),raw[:16],begin+len(payload),len(compressed)))
        payload.extend(compressed)
    binary=struct.pack('<4sI',b'DLZ1',len(table))+b''.join(sorted(table))+payload
    if limit:assert len(binary)<=limit*262144,(name,len(binary),limit*262144)
    for i in range(len(table)):
        key,h,start,size=struct.unpack_from('<64s16sII',binary,8+88*i)
        blob=binary[start:start+size]
        assert h+blob[:1024]+lz.decompress(blob[1024:],uncompressed_size=262144)==sources[key.rstrip(b'\0').decode()].read_bytes()
    (out/name).write_bytes(binary)
    print(name,len(files),len(binary),len(files)*263184)
def generate():
    sources.clear()
    prefix,groups=mug_meta()
    m=builds/'psp-mug/assets/mug'
    foot_ids=[i for i,g in enumerate(groups) if g==1]
    plane_ids=[i for i,g in enumerate(groups) if g==2]
    for name,ids,limit in [('foot',foot_ids,2),('plane',plane_ids,2)]:
        files=[m/f'{prefix}{i}.gu' for i in ids]
        if name=='foot':files.append(m/'super_fx_mm.gu') # tools/pack_mugman.py
        pack('mm_'+name+'_v1.lz4',files,limit)
    ui=builds/'psp-menu-trial/assets/ui_detail'
    actors=builds/'psp-actors-test/assets'
    p=builds/'psp/assets'
    files=[p/f'ui_atlas_{i}.gu' for i in range(5)]
    files+=[p/f'rg_ui_atlas_{i}.gu' for i in (0,15,16,1,2,3,4)]
    files+=[ui/f'm8ca045ad_{i}.gu' for i in range(31,46)]
    files+=[p/f'end_atlas_{i}.gu' for i in range(3)]
    files+=[p/f'winscreen_atlas_{i}.gu' for i in range(4)]+[p/'winscreen_bg.gu']
    files+=[actors/f'actor_v1_{i}.gu' for i in range(hero_count())]
    pack('cards_v1.lz4',files)
if __name__=='__main__':generate()
