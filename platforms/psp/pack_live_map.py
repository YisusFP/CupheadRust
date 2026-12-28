"""Lossless, optional PSPLink map cache. Never writes to the Memory Stick."""
from pathlib import Path
import struct
import sys
import lz4.block

ENTRY = struct.Struct('<64s16sII')
LIMIT = 264*1024
CAP = 3584*1024
ROOT = Path(__file__).resolve().parents[2]/'builds'


def build(out):
    base = ROOT/'psp/assets'
    mug = ROOT/'psp-mug/assets'
    files = {}
    for pattern in ('map_ui/card*.gu','map_ui/title*.gu','map_ui/glyph*.gu',
                    'map_w1_*.gu','world1_sprites/*.gu','world1_obstacles*.gu',
                    'map_cuphead_atlas.gu','end_atlas_0.gu','fonts/*.gu','shop_nat_atlas_*.gu'):
        for p in sorted(base.glob(pattern)):
            name=p.relative_to(base)
            alt=mug/name
            files[name]=alt if alt.is_file() else p
    import re as _re
    _mug_prefix=_re.search(r'mugPrefix\[\]="([^"]+)"',(Path(__file__).with_name('mug_tiles.inc')).read_text())[1]
    for i in range(3):
        p=mug/'mug'/f'{_mug_prefix}{i}.gu'
        if p.is_file():
            files[p.relative_to(mug)]=p
    if not files or not base.is_dir():
        raise FileNotFoundError(base)
    entries=[]
    original={}
    total=8
    for name,p in files.items():
        key=('assets/'+name.as_posix()).encode('ascii')
        raw=p.read_bytes()
        w,h=struct.unpack_from('<HH',raw,8)
        if raw[:4]!=b'GU01' or len(raw)!=1040+w*h or len(key)>=64:
            raise ValueError(p)
        data=raw[16:1040]+lz4.block.compress(raw[1040:],mode='high_compression',compression=9,store_size=False)
        if len(data)>LIMIT or len(entries)>=136 or total+ENTRY.size+len(data)>CAP:
            continue
        entries.append((key,raw[:16],data))
        original[key]=raw
        total+=ENTRY.size+len(data)
    buf=bytearray(struct.pack('<4sI',b'DLZ1',len(entries)))
    pos=8+ENTRY.size*len(entries)
    for key,header,data in sorted(entries):
        buf.extend(ENTRY.pack(key,header,pos,len(data)))
        pos+=len(data)
    for _,_,data in sorted(entries):
        buf.extend(data)
    for i in range(len(entries)):
        key,header,start,size=ENTRY.unpack_from(buf,8+i*ENTRY.size)
        raw=original[key.rstrip(b'\0')]
        decoded=lz4.block.decompress(bytes(buf[start+1024:start+size]),uncompressed_size=len(raw)-1040)
        if header+buf[start:start+1024]+decoded!=raw:
            raise ValueError(key)
    print(len(entries),'of',len(files),'pages,',sum(map(len,original.values())),'->',len(buf))
    temp=out.with_suffix('.tmp')
    temp.write_bytes(buf)
    temp.replace(out)


if __name__=='__main__':
    build(Path(sys.argv[1]))
