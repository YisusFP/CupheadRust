from pathlib import Path
import re,struct,collections,zlib
here=Path(__file__).resolve().parent
header=(here/'menu_tiles.h').read_text()
prefix=re.search('menu_prefix\\[\\]="([^"]+)"',header)[1]
assert prefix=='m%08x_'%(zlib.crc32(header.split('static const char menu_prefix')[0].encode())&0xffffffff)
rows=[tuple(map(int,line.strip('{},').split(','))) for line in header.splitlines() if line.startswith('{')]
assert rows==sorted(rows)
assert len(set(t[:5] for t in rows))==len(rows)
pages=collections.defaultdict(list)
folder=here/'../../builds/psp-menu-trial/assets/ui_detail'
for path,x,y,w,h,l,t,r,b,page,u,v,a,c in rows:
    assert 0<=l<r<=w and 0<=t<b<=h
    assert min(a,c)>0 and min(u,v)>=2 and max(u+a,v+c)<=510
    for i,j,k,m in pages[page]:
        assert u+a<=i or v+c<=j or u>=k or v>=m
    pages[page].append((u,v,u+a,v+c))
assert sorted(pages)==list(range(int(re.search('menu_pages=(\\d+)',header)[1])))
for page in pages:
    data=(folder/f'{prefix}{page}.gu').read_bytes()
    assert len(data)==263184 and struct.unpack_from('<4s4H',data)==(b'GU01',512,512,512,512)
    assert len(set(data[1040:]))>1
print(len(rows),len(pages),collections.Counter(t[0] for t in rows))
