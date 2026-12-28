from pathlib import Path
import re,sys,struct,lz4.block
HERE=Path(__file__).resolve().parent
folder=HERE.parents[1]/'builds/psp-fast/assets'
game=Path(sys.argv[1])
mug=re.search(r'mugGroup\[\]=\{([^}]+)\}',(HERE/'mug_tiles.inc').read_text())[1]
groups=[int(x) for x in mug.split(',')]
hero=int(re.search(r'heroCount=(\d+)',(HERE/'actor_tiles.inc').read_text())[1])
for name,count,limit in [('mm_foot_v1',groups.count(1)+1,2),('mm_plane_v1',groups.count(2),2),('cards_v1',35+hero,0)]:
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
