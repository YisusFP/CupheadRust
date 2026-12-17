"""Build IBQ2 from an installed or staged IBQ1, preserving every palette and pixel."""
import sys,struct
from pathlib import Path
import lz4.block as lz
def build(path,out,level):
    b=path.read_bytes()
    tag,i,n,m=struct.unpack_from('<4sIII',b)
    assert tag==b'IBQ1' and i==level and 0<n<=4096 and 0<m<=96
    table=16+n*20
    cursor=table+m*4
    data=[]
    for size in struct.unpack_from('<%dI'%m,b,table):
        raw=lz.decompress(b[cursor+1024:cursor+size],uncompressed_size=262144)
        assert len(raw)==262144
        blocks=[]
        result=b''
        for j in range(0,262144,65536):
            block=lz.compress(raw[j:j+65536],mode='high_compression',compression=12,store_size=False,dict=raw[max(0,j-65536):j])
            result+=lz.decompress(block,uncompressed_size=65536,dict=result[-65536:])
            blocks.append(block)
        assert raw==result
        data.append(b[cursor:cursor+1024]+struct.pack('<4I',*map(len,blocks))+b''.join(blocks))
        cursor+=size
    assert cursor==len(b)
    buf=b'IBQ2'+b[4:table]+struct.pack('<%dI'%m,*map(len,data))+b''.join(data)
    assert len(buf)<=10*262144
    out.write_bytes(buf)
    print(level,n,m,len(b),len(buf))
if __name__=='__main__':
    folder=Path(__file__).resolve().parents[2]/'builds/psp-opening/assets'
    folder.mkdir(parents=True,exist_ok=True)
    for level in [0,3]:
        build(Path(sys.argv[1])/f'isle_detail_{level}.bin',folder/f'isle_chunks_{level}.bin',level)
