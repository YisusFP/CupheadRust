#pragma once
// One optional IBQ1 bank per fight. It occupies ordinary cache slots before
// any GE commands reference them. The GE sees only normal decoded T8 pages.
bool stale_bank();
struct IsleDetail {
    struct Tile { unsigned short key[5],page,x,y,w,h; };
    struct Page { SDL_Texture tex; const unsigned char* data; unsigned bytes; };
    struct Stats {unsigned bytes,tiles,hits,decodes,errors,us,moved,slots;};
    static_assert(sizeof(Tile)==20);
    Stats stats[6]{};
    Page sheets[96]{};
    const Tile* tiles=nullptr;
    unsigned size=0,level=0;
    bool enabled=true,chunked=false;
    unsigned short tags[704]{};
    void reset(){
        size=0;chunked=false;
        tiles=nullptr;
        for(auto& sheet:sheets)sheet.data=nullptr;
        memset(tags,0,sizeof tags);
    }
    void open(unsigned id,unsigned char* tail,unsigned available){
        if(id>5 || id==1 || tick || packedSlots || !volatileHeld)return;
        const unsigned begin=perf::now();
        char path[64];
        int f=-1;
        if(id==0 || id==3){
            snprintf(path,sizeof path,"assets/isle_chunks_%u.bin",id);
            f=sceIoOpen(path,PSP_O_RDONLY,0);
        }
        if(f<0){
            snprintf(path,sizeof path,"assets/isle_detail_%u.bin",id);
            f=sceIoOpen(path,PSP_O_RDONLY,0);
        }
        if(f<0)return;
        const int len=sceIoLseek32(f,0,PSP_SEEK_END);
        auto* buf=reinterpret_cast<unsigned char*>(&pages);
        bool ok=len>=16 && len<=10*pageBytes && sceIoLseek32(f,0,PSP_SEEK_SET)==0 &&
                sceIoRead(f,buf,len)==len;
        sceIoClose(f);
        if(!ok)return;
        chunked=!memcmp(buf,"IBQ2",4);
        if(!chunked && memcmp(buf,"IBQ1",4))return;
        unsigned h[3];memcpy(h,buf+4,sizeof h);
        const unsigned n=h[1],m=h[2];
        if(h[0]!=id || !n || n>4096 || !m || m>96)return;
        unsigned offset=16+n*sizeof(Tile)+4*m;
        if(offset>unsigned(len))return;
        const auto* rows=reinterpret_cast<const Tile*>(buf+16);
        for(unsigned i=0;i<n;++i){
            const auto& r=rows[i];
            if(r.page>=m || !r.w || !r.h || r.x+r.w>512 || r.y+r.h>512)return;
        }
        for(unsigned i=0;i<m;++i){
            auto& p=sheets[i];
            memcpy(&p.bytes,buf+16+n*sizeof(Tile)+4*i,4);
            if(p.bytes<=1024 || p.bytes>unsigned(len)-offset)return;
            p.data=buf+offset;
            if(chunked){
                if(p.bytes<=1040)return;
                unsigned remaining=p.bytes-1040,sizes[4];
                memcpy(sizes,p.data+1024,16);
                for(unsigned bytes:sizes){
                    if(!bytes || bytes>remaining)return;
                    remaining-=bytes;
                }
                if(remaining)return;
            }
            offset+=p.bytes;
            p.tex={};
            snprintf(p.tex.path,sizeof p.tex.path,"#isle%u_%u",id,i);
            p.tex.w=p.tex.h=p.tex.tw=p.tex.th=512;
            p.tex.slot=-1;
            p.tex.u_scale=p.tex.v_scale=1;
        }
        if(offset!=unsigned(len))return;
        // Keep the index in RAM. Compact blocks before the first draw.
        unsigned ramBytes=16+n*sizeof(Tile)+4*m;
        unsigned moved=0;
        for(unsigned i=0;i<m;++i){
            auto& page=sheets[i];
            if(stale_bank())return;
            if(page.bytes<=available-moved){
                memcpy(tail+moved,page.data,page.bytes);
                page.data=tail+moved;
                moved+=page.bytes;
            }else{
                memmove(buf+ramBytes,page.data,page.bytes);
                page.data=buf+ramBytes;
                ramBytes+=page.bytes;
            }
        }
        if(stale_bank() || ramBytes>6*pageBytes)return;
        packedSlots=(ramBytes+pageBytes-1)/pageBytes;
        stats[id].moved=moved;
        stats[id].slots=packedSlots;
        tiles=rows;size=n;level=id;
        stats[id].bytes=len;
        stats[id].tiles=n;
        stats[id].us=perf::now()-begin;
    }
    // Each chunk refers only to the preceding 64 KiB of this same page.
    bool chunks(SDL_Texture& t,unsigned char* dst,unsigned first,unsigned end){
        auto* p=reinterpret_cast<Page*>(&t);
        if(!size || !chunked || stale_bank() || !p->data || end>4 || first>=end)return false;
        unsigned sizes[4],offset=1040;
        memcpy(sizes,p->data+1024,16);
        constexpr int block=pageBytes/4;
        for(unsigned k=0;k<end;++k){
            if(stale_bank() || !sizes[k] || sizes[k]>p->bytes-offset)return false;
            if(k>=first){
                auto* out=reinterpret_cast<char*>(dst)+block*k;
                auto* src=reinterpret_cast<const char*>(p->data)+offset;
                if(LZ4_decompress_safe_usingDict(src,out,sizes[k],block,k?out-block:nullptr,k?block:0)!=block)return false;
            }
            offset+=sizes[k];
        }
        return !stale_bank();
    }
#ifdef CUPHEAD_LIVE_ME
    bool predictME(SDL_Texture& t){
        auto* p=reinterpret_cast<Page*>(&t);
        return size && enabled && !stale_bank() && tree_me::predict(&t,p->data,p->bytes,pageBytes,
            chunked?tree_me::DetailChunks:tree_me::RawLz4);
    }
#endif
    bool decode(SDL_Texture& t,void* pal,unsigned char* dst,unsigned first=0){
        auto* p=reinterpret_cast<Page*>(&t);
#ifdef CUPHEAD_LIVE_ME
        if(size && !stale_bank() && p->data && tree_me::consume(&t,dst,pageBytes)){
            memcpy(pal,p->data,1024);
            ++stats[level].decodes;
            return true;
        }
#endif
        if(!size || stale_bank() || !p->data || (chunked?!chunks(t,dst,first,4):
           LZ4_decompress_safe((const char*)p->data+1024,(char*)dst,p->bytes-1024,pageBytes)!=pageBytes)){
            ++stats[level].errors;
            reset();
            return false;
        }
        memcpy(pal,p->data,1024);
        ++stats[level].decodes;
        return true;
    }
    SDL_Texture* find(unsigned key,SDL_Rect& src,bool drawing=true){
        if(!size || !enabled || !key || src.x<0 || src.y<0)return nullptr;
        unsigned wanted[]={key,unsigned(src.x),unsigned(src.y),unsigned(src.w),unsigned(src.h)};
        unsigned lo=0,hi=size;
        while(lo<hi){
            unsigned mid=(lo+hi)/2;
            const Tile& t=tiles[mid];
            int j=0;
            while(j<5 && t.key[j]==wanted[j])++j;
            if(j==5){
                src={t.x,t.y,t.w,t.h};
                if(drawing)++stats[level].hits;
                return &sheets[t.page].tex;
            }
            if(t.key[j]<wanted[j])lo=mid+1;else hi=mid;
        }
        return nullptr;
    }
};
static IsleDetail isleDetail;

