from pathlib import Path
import struct,numpy as np,re
from PIL import Image
root=Path('../../builds')
folder=root/'psp-mug/assets'
def decode(f):
 d=f.read_bytes()
 magic,w,h,a,b=struct.unpack_from('<4s4H',d)
 assert magic==b'GU01' and len(d)==1040+a*b
 pal=np.frombuffer(d[16:1040],np.uint8).reshape(256,4)
 ix=np.frombuffer(d[1040:],np.uint8).reshape(b//8,a//16,8,16).transpose(0,2,1,3).reshape(b,a)
 return Image.fromarray(pal[ix])
def render(im,size):
 a=np.asarray(im.resize(size,Image.Resampling.BILINEAR),float)
 return (a[:,:,:3]-25)*a[:,:,3:]/255
for f in sorted((folder/'map_ui').glob('*.gu')):
 old=root/'psp/assets/map_ui'/f.name
 assert old.read_bytes()[:16]==f.read_bytes()[:16]
 im=Image.open('../../assets/map_ui/'+f.stem+'.png').convert('RGBA')
 size=tuple(round(x*.375) for x in im.size)
 ref=render(im,size)
 a,b=[np.abs(render(decode(x),size)-ref).mean() for x in (old,f)]
 if f.stem.startswith('title') or b>a:print(f.name,round(a,3),round(b,3))
s=Path('mug_tiles.inc').read_text()
prefix=re.search('mugPrefix.*?"(.*?)"',s)[1]
rows=[tuple(map(int,l.strip('{},').split(','))) for l in s.splitlines() if l.startswith('{')]
assert rows==sorted(rows) and len(set(t[:5] for t in rows))==len(rows)
for page in set(t[5] for t in rows):
 im=decode(folder/'mug'/f'{prefix}{page}.gu')
 for row in rows:
  if row[5]!=page:continue
  u,v,a,b=row[6:]
  assert u+a<=510 and v+b<=510 and im.crop((u,v,u+a,v+b)).getbbox()
print(prefix,len(rows))
