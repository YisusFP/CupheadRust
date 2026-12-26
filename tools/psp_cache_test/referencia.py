"""Unpack the banks into reference pages for sim.cpp."""
import struct,glob,lz4.block as L,os,sys
O=sys.argv[1].rstrip('/')+'/';R=sys.argv[2].rstrip('/')+'/';os.makedirs(R+'assets/ui_detail',exist_ok=True);os.makedirs(R+'assets/mug',exist_ok=True);os.makedirs(R+'ref',exist_ok=True)
for f in sorted(glob.glob(O+'*.lz4')):
    b=open(f,'rb').read();n=struct.unpack_from('<I',b,4)[0]
    for i in range(n):
        k,h,o,s=struct.unpack_from('<64s16sII',b,8+i*88);k=k.rstrip(b'\0').decode();_,w,hh,tw,th=struct.unpack_from('<4s4H',h)
        d=h+b[o:o+1024]+L.decompress(b[o+1024:o+s],uncompressed_size=tw*th)
        p=R+k
        if os.path.exists(p): assert open(p,'rb').read()==d,(f,k)
        open(p,'wb').write(d)
for f in sorted(glob.glob(O+'isle_detail_*.bin')):
    b=open(f,'rb').read();_,l,n,m=struct.unpack_from('<4sIII',b);t=16+20*n;s=struct.unpack_from('<%dI'%m,b,t);a=t+4*m
    for i,z in enumerate(s):
        open(R+f'ref/isle{l}_{i}.gu','wb').write(b'GU01'+struct.pack('<4H4x',512,512,512,512)+b[a:a+1024]+L.decompress(b[a+1024:a+z],uncompressed_size=262144));a+=z
