#pragma once
#include <lz4.h>
static bool unpack_tree(const unsigned char* src,unsigned size,unsigned char* dst,
                   unsigned bytes,unsigned first,unsigned end){
    constexpr unsigned step=16384;
    const unsigned n=(bytes+step-1)/step;
    if(!n || n>16 || first>=end || end>n || size<1024+2*n)return false;
    unsigned pos=1024+2*n;
    for(unsigned k=0;k<end;++k){
        const auto* len=src+1024+2*k;
        const unsigned part=len[0]+256u*len[1];
        if(!part || part>size-pos)return false;
        if(k>=first){
            const unsigned offset=k*step, remaining=bytes-offset;
            const int want=remaining<step?remaining:step;
            const int history=offset<65536?offset:65536;
            char* out=reinterpret_cast<char*>(dst+offset);
            if(LZ4_decompress_safe_usingDict(reinterpret_cast<const char*>(src+pos),
                out,part,want,history?out-history:nullptr,history)!=want)return false;
        }
        pos+=part;
    }
    return end<n || pos==size;
}
