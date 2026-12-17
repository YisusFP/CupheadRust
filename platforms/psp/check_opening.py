"""Validate the two bank formats with liblz4, including every possible resume point."""
import ctypes as c, sys,struct,re
from pathlib import Path
lib=c.CDLL('liblz4.so.1')
decode=lib.LZ4_decompress_safe_usingDict
decode.argtypes=[c.c_void_p,c.c_void_p,c.c_int,c.c_int,c.c_void_p,c.c_int]
base=Path(__file__).resolve().parents[2]
def contents(path,magic):
    b=path.read_bytes()
    tag,level,n,m=struct.unpack_from('<4sIII',b)
    assert tag==magic
    i=16+n*20
    keys=b[4:i]
    sizes=struct.unpack_from('<%dI'%m,b,i)
    i+=4*m
    pages=[]
    for k in sizes:
        pages.append(b[i:i+k])
        i+=k
    assert i==len(b)
    return keys,pages
for level in (0,3):
    original,a=contents(Path(sys.argv[1])/f'isle_detail_{level}.bin',b'IBQ1')
    new,b=contents(base/'builds/psp-opening/assets'/f'isle_chunks_{level}.bin',b'IBQ2')
    assert original==new and len(a)==len(b)
    for src,dst in zip(a,b):
        assert src[:1024]==dst[:1024]
        want=c.create_string_buffer(262144)
        assert decode(src[1024:],want,len(src)-1024,262144,None,0)==262144
        sizes=struct.unpack_from('<4I',dst,1024)
        assert sum(sizes)+1040==len(dst)
        for first in range(4):
            out=c.create_string_buffer(262144)
            if first:c.memmove(out,want,65536*first)
            i=1040+sum(sizes[:first])
            for j in range(first,4):
                off=c.addressof(out)+65536*j
                assert decode(dst[i:i+sizes[j]],off,sizes[j],65536,off-65536 if j else None,65536 if j else 0)==65536
                i+=sizes[j]
            assert out.raw==want.raw
    print(level,len(b),'pages verified at 4 resume offsets')
header=Path('menu_tiles.h').read_text()
paths=re.findall(r'"(assets/[^"]+)"',header)
mapping={}
for line in header.splitlines():
    if not line.startswith('{'):continue
    v=list(map(int,line.strip('{},').split(',')))
    mapping[(paths[v[0]],*v[1:5])]=v[9]
for prefix,seq in [('ui',list(range(50))),('rg_ui',list(range(8))+[8,9]*8+[10,11,12,13])]:
    body=(base/'shared'/(prefix+'_atlas.h')).read_text().split(prefix.upper()+'_FRAMES[')[1].split('};')[0]
    ids=[]
    for line in body.splitlines():
        if not line.strip().startswith('{'):continue
        p,x,y,w,h=map(int,re.findall('[0-9]+',line)[:5])
        ids.append(mapping.get((f'assets/{prefix}_atlas_{p}.gu',x,y,w,h)))
    active=set(ids[i] for i in seq)
    assert None not in active
    print(prefix,len(active),'pages',len(seq),'frames')
    for step,j in enumerate(seq):
        assert ids[j] in active
        if ids[j] not in [ids[i] for i in seq[step+1:]]:active.remove(ids[j])
    assert not active
