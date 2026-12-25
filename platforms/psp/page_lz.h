#pragma once
// Resumable LZ4 block decoder for T8 pages. Same bytes as LZ4_decompress_safe,
// but it can stop once the rows a sprite needs are ready and carry on later.
// Swizzled pages store rows top to bottom, so "enough rows" is a prefix.
#include <stdint.h>
#include <string.h>
namespace page_lz {
typedef unsigned char u8;
struct __attribute__((packed,may_alias)) Word {uint32_t v;};
typedef uint32_t __attribute__((may_alias)) Aligned;
static inline uint32_t get(const u8* p){return reinterpret_cast<const Word*>(p)->v;}
static inline void put(u8* p,uint32_t v){reinterpret_cast<Word*>(p)->v=v;}

struct Cursor {
    const u8 *src=nullptr,*srcEnd=nullptr;
    u8* out=nullptr;
    unsigned offset=0,left=0; // Match interrupted by the row limit.
};

// Copies exactly n bytes of a match. Never touches a byte past dst+n.
static inline void copy_match(u8* dst,unsigned offset,unsigned n){
    const u8* src=dst-offset;
    u8* const end=dst+n;
    if(offset==1){
        // Transparent runs are a fifth of all the output.
        const uint32_t v=*src*0x01010101u;
        while(dst<end && (uintptr_t(dst)&3))*dst++=u8(v);
        for(;end-dst>=32;dst+=32){
            auto* w=reinterpret_cast<Aligned*>(dst);
            w[0]=v;w[1]=v;w[2]=v;w[3]=v;w[4]=v;w[5]=v;w[6]=v;w[7]=v;
        }
        for(;end-dst>=4;dst+=4)*reinterpret_cast<Aligned*>(dst)=v;
        while(dst<end)*dst++=u8(v);
        return;
    }
    if(offset>=4){
        while(dst<end && (uintptr_t(dst)&3))*dst++=*src++;
        if(!(offset&3)){
            if(offset>=16)for(;end-dst>=16;dst+=16,src+=16){
                auto* s=reinterpret_cast<const Aligned*>(src);
                auto* d=reinterpret_cast<Aligned*>(dst);
                const uint32_t a=s[0],b=s[1],c=s[2],e=s[3];
                d[0]=a;d[1]=b;d[2]=c;d[3]=e;
            }
            for(;end-dst>=4;dst+=4,src+=4)
                *reinterpret_cast<Aligned*>(dst)=*reinterpret_cast<const Aligned*>(src);
        }else{
            if(offset>=16)for(;end-dst>=16;dst+=16,src+=16){
                auto* d=reinterpret_cast<Aligned*>(dst);
                const uint32_t a=get(src),b=get(src+4),c=get(src+8),e=get(src+12);
                d[0]=a;d[1]=b;d[2]=c;d[3]=e;
            }
            for(;end-dst>=4;dst+=4,src+=4)*reinterpret_cast<Aligned*>(dst)=get(src);
        }
    }
    while(dst<end)*dst++=*src++;
}

static inline bool length(const u8*& src,const u8* srcEnd,unsigned& n){
    u8 x;
    do{
        if(src>=srcEnd)return false;
        x=*src++;
        n+=x;
    }while(x==255);
    return true;
}

// Decode until out>=stop or the block is exhausted. Output may pass stop
// by a short sequence, never end. Bytes in [out,out+16) are scratch.
__attribute__((noinline)) static bool run(Cursor& c,const u8* history,u8* stop,u8* const end){
    const u8* src=c.src;
    const u8* const srcEnd=c.srcEnd;
    u8* out=c.out;
    if(stop>end)stop=end;
    if(c.left){
        unsigned n=out<stop?unsigned(stop-out):0;
        if(n>c.left)n=c.left;
        copy_match(out,c.offset,n);
        out+=n;
        c.left-=n;
        c.out=out;
        if(c.left)return true;
    }
    // The short path may read 48 bytes ahead and write 48 bytes of scratch.
    const u8* const srcFast=srcEnd-src>48?srcEnd-48:src;
    u8* const outRoom=end-out>64?end-64:out;
    u8* const outFast=stop<outRoom?stop:outRoom;
    while(out<stop && src<srcEnd){
        unsigned token=*src++;
        while(src<srcFast && out<outFast){
            const unsigned lit=token>>4&15;
            unsigned n=token&15;
            if(lit){
                if(__builtin_expect(lit==15,0))break;
                put(out,get(src));
                if(lit>4){
                    const uint32_t a=get(src+4),b=get(src+8);
                    put(out+4,a);put(out+8,b);
                    if(lit>12)put(out+12,get(src+12));
                }
                src+=lit;
                out+=lit;
            }
            // Two offset bytes and, for short matches, the next token.
            const uint32_t ahead=get(src);
            const unsigned offset=ahead&0xffff;
            const u8* from=out-offset;
            if(__builtin_expect(from<history,0))return false;
            if(__builtin_expect(n!=15 && offset>=8,1)){
                const uint32_t a=get(from);
                if(n){
                    const uint32_t b=get(from+4);
                    put(out,a);put(out+4,b);
                    if(n>4){
                        const uint32_t d=get(from+8),e=get(from+12);
                        put(out+8,d);put(out+12,e);
                        if(n>12)put(out+16,get(from+16));
                    }
                }else put(out,a);
                out+=n+4;
                src+=3;
                token=ahead>>16;
                continue;
            }
            src+=2;
            if(!offset || (n==15 && !length(src,srcEnd,n)))return false;
            n+=4;
            if(n>unsigned(end-out))return false;
            // Long transparent areas may span the rest of the page.
            const unsigned part=out<stop?unsigned(stop-out):0;
            if(n>part){
                c.offset=offset;
                c.left=n-part;
                n=part;
            }
            copy_match(out,offset,n);
            out+=n;
            if(c.left || src>=srcEnd){
                c.src=src;
                c.out=out;
                return true;
            }
            token=*src++;
        }
        if(out>=stop){--src;break;}
        unsigned lit=token>>4&15, n=token&15;
        // Block edges and long literals, with exact bounds.
        if(lit==15 && !length(src,srcEnd,lit))return false;
        if(lit>unsigned(srcEnd-src) || lit>unsigned(end-out))return false;
        memcpy(out,src,lit);
        src+=lit;
        out+=lit;
        if(src==srcEnd)break;
        if(srcEnd-src<2)return false;
        const unsigned offset=src[0]|unsigned(src[1])<<8;
        src+=2;
        if(n==15 && !length(src,srcEnd,n))return false;
        n+=4;
        if(!offset || offset>unsigned(out-history) || n>unsigned(end-out))return false;
        copy_match(out,offset,n);
        out+=n;
    }
    c.src=src;
    c.out=out;
    return true;
}

// A page is one block (DLZ1, IBQ1) or a chain of blocks that keep the
// previous rows as history (DLZ2 with 16-bit sizes, IBQ2 with 32-bit sizes).
struct Page {
    Cursor at;
    const u8* sizes=nullptr;
    u8 *begin=nullptr,*end=nullptr;
    const u8* limit=nullptr;
    u8 blocks=0,block=0,sizeBytes=0;
    bool open(const u8* data,unsigned bytes,u8* dst,unsigned output,unsigned nBlocks,unsigned width){
        *this=Page{};
        const unsigned table=nBlocks*width;
        if(!data || !output || !nBlocks || nBlocks>16 || bytes<=table)return false;
        begin=dst;end=dst+output;
        sizes=data;limit=data+bytes;
        blocks=nBlocks;sizeBytes=width;
        at.src=data+table;
        at.out=dst;
        return next();
    }
    bool next(){
        unsigned size=0;
        if(sizeBytes)for(unsigned i=0;i<sizeBytes;++i)size|=unsigned(sizes[block*sizeBytes+i])<<(8*i);
        else size=unsigned(limit-at.src);
        if(!size || size>unsigned(limit-at.src))return false;
        at.srcEnd=at.src+size;
        ++block;
        return true;
    }
    unsigned ready()const{return unsigned(at.out-begin);}
    bool complete()const{return at.out==end;}
    // At least "bytes" of valid output on success.
    bool decode(unsigned bytes){
        const unsigned total=unsigned(end-begin);
        u8* const stop=begin+(bytes<total?bytes:total);
        while(at.out<stop){
            if(at.src==at.srcEnd && !at.left){
                if(block==blocks || !next())return false;
            }
            if(!run(at,begin,stop,end))return false;
        }
        // A finished page must also have consumed its whole input.
        return !complete() || (at.src==at.srcEnd && !at.left && block==blocks && at.srcEnd==limit);
    }
};

// How a compressed page is stored after its 1024-byte palette.
enum class PageFormat : unsigned char {
    Single,  // DLZ1, IBQ1: one block.
    Chain16, // DLZ2: 16 KiB blocks, 16-bit sizes, earlier rows as history.
    Chain32, // IBQ2: 64 KiB blocks, 32-bit sizes, earlier rows as history.
    Bands,   // DLZ3, IBQ3: 16-bit count and sizes, every block independent.
};
struct BandTable {
    static constexpr unsigned most=8;
    unsigned count=0;
    uint32_t start[most]{},size[most]{}; // Offsets from the start of the blob.
    // head holds the palette and the table, total is the size of the blob.
    bool parse(const u8* head,unsigned total){
        const u8* p=head+1024;
        count=p[0]|unsigned(p[1])<<8;
        if(!count || count>most)return false;
        unsigned at=1026;
        if(count>1)at+=2*count;
        if(at>=total)return false;
        if(count==1){start[0]=at;size[0]=total-at;return true;}
        for(unsigned i=0;i<count;++i){
            const unsigned n=p[2+2*i]|unsigned(p[3+2*i])<<8;
            if(!n || n>total-at)return false;
            start[i]=at;size[i]=n;
            at+=n;
        }
        return at==total;
    }
};
static bool decode_block(const u8* src,unsigned size,u8* dst,unsigned bytes){
    Page p;
    return p.open(src,size,dst,bytes,1,0) && p.decode(bytes);
}
static bool open_chain(Page& p,PageFormat format,const u8* blob,unsigned size,u8* dst,unsigned bytes){
    if(size<=1024)return false;
    blob+=1024;size-=1024;
    if(format==PageFormat::Single)return p.open(blob,size,dst,bytes,1,0);
    if(format==PageFormat::Chain16)return p.open(blob,size,dst,bytes,(bytes+16383)/16384,2);
    if(format==PageFormat::Chain32)return p.open(blob,size,dst,bytes,(bytes+65535)/65536,4);
    return false;
}
// The whole page at once.
static inline bool decode_page(PageFormat format,const u8* blob,unsigned size,u8* dst,unsigned bytes){
    if(format!=PageFormat::Bands){
        Page p;
        return open_chain(p,format,blob,size,dst,bytes) && p.decode(bytes);
    }
    BandTable t;
    if(size<1028 || !t.parse(blob,size) || bytes%t.count)return false;
    const unsigned part=bytes/t.count;
    for(unsigned i=0;i<t.count;++i)
        if(!decode_block(blob+t.start[i],t.size[i],dst+i*part,part))return false;
    return true;
}
}
using page_lz::PageFormat;
// Ties a .bnd bank to the exact file it was made from.
static inline unsigned bank_hash(const void* data,unsigned bytes){
    const auto* p=static_cast<const unsigned char*>(data);
    unsigned h=2166136261u;
    for(unsigned i=0;i<bytes;++i)h=(h^p[i])*16777619u;
    return h;
}
