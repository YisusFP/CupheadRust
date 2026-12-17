from pathlib import Path
import sys,struct,lz4.block
folder=Path(__file__).resolve().parents[2]/'builds/psp-fast/assets'
game=Path(sys.argv[1])
for name,count,limit in [('mm_foot_v1',11,4),('mm_plane_v1',6,2),('cards_v1',35,0)]:
    b=(folder/(name+'.lz4')).read_bytes()
    assert struct.unpack_from('<4sI',b)==(b'DLZ1',count)
    assert not limit or len(b)<=limit*262144
    previous=''
    for i in range(count):
        key,h,start,size=struct.unpack_from('<64s16sII',b,8+i*88)
        key=key.rstrip(b'\0').decode()
        assert key>previous and start>=8+count*88 and 1024<size<=144*1024 and start+size<=len(b)
        previous=key
        decoded=h+b[start:start+1024]+lz4.block.decompress(b[start+1024:start+size],uncompressed_size=262144)
        assert decoded==(game/key).read_bytes(),key
    print(name,count,'OK')
