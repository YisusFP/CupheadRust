from pack_background_trial import *
import hashlib,shutil
def decode(d):
    result={}
    for i in range(struct.unpack_from('<I',d,4)[0]):
        x,h,o,z=ENTRY.unpack_from(d,8+i*ENTRY.size)
        assert x.startswith(b'assets/') and o+z<=len(d) and 1024<z<=144*1024
        key=x.split(b'\0')[0].decode()[7:]
        result[key]=(o,h+d[o:o+1024]+lz4.block.decompress(d[o+1024:o+z],uncompressed_size=512**2))
    return result
def check():
    changes=set()
    for f in out.glob('*.lz4'):
        old=decode((base/f.name).read_bytes())
        new=decode(f.read_bytes())
        assert old.keys()==new.keys() and f.stat().st_size==(base/f.name).stat().st_size
        for name,(offset,data) in new.items():
            off,original=old[name]
            assert offset==off
            if original!=data:
                assert name in names and (out/name).read_bytes()==data and original[:16]==data[:16]
                changes.add(name)
        print(f.name,len(new),len(changes))
    assert changes=={f.name for f in out.glob('*.gu')}
    print('verified',len(changes))
if __name__=='__main__':check()
