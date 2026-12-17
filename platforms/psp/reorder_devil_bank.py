"""Reorder an installed Devil bank without changing any image or its compression."""
import argparse
import csv
from pathlib import Path
from pack_devil_cache import ENTRY, LIMIT, devil_priority, struct, lz4

CAPACITY = 4 * 1024 * 1024

def inspect_bank(data):
    tag,count=struct.unpack_from('<4sI',data)
    if tag!=b'DLZ1' or not 0<count<=136:
        raise ValueError('invalid bank')
    end=8+ENTRY.size*count
    records=list(ENTRY.iter_unpack(data[8:end]))
    if records!=sorted(records):
        raise ValueError('unsorted index')
    blocks={}
    cached=set()
    for path,header,offset,size in sorted(records,key=lambda row:row[2]):
        name=path.split(b'\0')[0].decode()
        if name in blocks or offset!=end or not 1024<size<=LIMIT:
            raise ValueError(name)
        end=offset+size
        block=data[offset:end]
        tag,_,_,w,h=struct.unpack_from('<4s4H',header)
        if tag!=b'GU01' or len(block)!=size or not 0<w*h<=512*512:
            raise ValueError(name)
        raw=lz4.block.decompress(block[1024:],uncompressed_size=w*h)
        if len(raw)!=w*h:
            raise ValueError(name)
        blocks[name]=(header,block)
        if end<=CAPACITY:
            cached.add(name)
    if end!=len(data):
        raise ValueError('bank length')
    return blocks,cached

def reorder(src,dest,logs):
    if src.resolve()==dest.resolve():
        raise ValueError('use a separate output path')
    data=src.read_bytes()
    blocks,before=inspect_bank(data)
    offset=8+ENTRY.size*len(blocks)
    index=[]
    payload=[]
    for name in sorted(blocks,key=lambda k:(devil_priority(Path(k).name),k)):
        header,block=blocks[name]
        index.append(ENTRY.pack(name.encode(),header,offset,len(block)))
        payload.append(block)
        offset+=len(block)
    result=data[:8]+b''.join(sorted(index)+payload)
    decoded,after=inspect_bank(result)
    if decoded!=blocks:
        raise ValueError('changed payload')
    print(len(blocks),'verified pages, cached',len(before),'->',len(after))
    print('displaced',sorted(before-after))
    names=set()
    for path in logs:
        with path.open(encoding='utf-8-sig') as f:
            rows=[r for r in csv.DictReader(f) if r.get('kind')=='slow' and r.get('level')=='1' and r.get('texture')]
        names.update(r['texture'] for r in rows)
        if path.parent.resolve()==src.parent.resolve():
            for limit in (16666,25000):
                keys=[r['texture'] for r in rows if int(r['max_us'])>limit]
                print(limit,'us:',len(keys),'before',sum(k in before for k in keys),'after',sum(k in after for k in keys))
    print(len(names),'distinct pages logged, missing',sorted(names-after))
    if names-after:
        raise ValueError('review cache priorities')
    dest.parent.mkdir(parents=True,exist_ok=True)
    dest.write_bytes(result)

if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('src',type=Path)
    parser.add_argument('dest',type=Path)
    parser.add_argument('logs',type=Path,nargs='*')
    args=parser.parse_args()
    reorder(args.src,args.dest,args.logs)
