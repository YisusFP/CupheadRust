#pragma once
// One optional HD bank per fight (IBQ1, IBQ2 or IBQ3 with independent rows). Levels 6 and 7 use the same format for
// lighter copies of the distant scenery (pack_far.py). It occupies ordinary cache slots before
// any GE commands reference them. The GE sees only normal decoded T8 pages.
bool stale_bank();
struct IsleDetail {
    struct Tile { unsigned short key[5],page,x,y,w,h; };
    struct Page { SDL_Texture tex; const unsigned char* data; unsigned bytes; };
    struct Stats {unsigned bytes,tiles,hits,decodes,errors,us,moved,slots;};
    static_assert(sizeof(Tile)==20);
    Stats stats[8]{};
    Page sheets[96]{};
    const Tile* tiles=nullptr;
    unsigned size=0,level=0;
    bool enabled=true;
    bool farScenery=true; // Bosque y arbol: decorado lejano con menos detalle.
    static constexpr unsigned farTiles=48;
    Tile farIndex[farTiles];
    bool active()const{return size && (level>5?farScenery:enabled);}
    PageFormat format=PageFormat::Single;
    unsigned short tags[maxTextures]{};
    int extraId=-1; // Memoria de particion, sin uso en combate.
    void reset(){
        if(extraId>=0)sceKernelFreePartitionMemory(extraId);
        extraId=-1;
        size=0;format=PageFormat::Single;
        tiles=nullptr;
        for(auto& sheet:sheets)sheet.data=nullptr;
        memset(tags,0,sizeof tags);
    }
    void open(unsigned id,unsigned char* tail,unsigned available){
        if(id>7 || id==1 || tick || packedSlots || !volatileHeld)return;
        const unsigned begin=perf::now();
        char path[64];
        int f=openBands(id);
        if(f<0 && (id==0 || id==3)){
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
        bool ok=len>=16 && len<=12*pageBytes && sceIoLseek32(f,0,PSP_SEEK_SET)==0 &&
                sceIoRead(f,buf,len)==len;
        sceIoClose(f);
        if(!ok)return;
        if(!memcmp(buf,"IBQ3",4))format=PageFormat::Bands;
        else if(!memcmp(buf,"IBQ2",4))format=PageFormat::Chain32;
        else if(!memcmp(buf,"IBQ1",4))format=PageFormat::Single;
        else return;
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
            if(format==PageFormat::Chain32){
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
        // IBQ3 ends with the eight bytes that identify its source.
        if(offset+(format==PageFormat::Bands?8:0)!=unsigned(len))return;
        if(id>5){
            // Small enough for the space behind the level: it must never cost a cache slot.
            unsigned total=0;
            for(unsigned i=0;i<m;++i)total+=sheets[i].bytes;
            if(n>farTiles || stale_bank())return;
            const unsigned moved=total<=available?total:0;
            if(!moved){
                // Con bandas mas grandes el nivel llena la memoria volatil: 120 KB de la libre, dejando 1 MB.
                if(sceKernelMaxFreeMemSize()<total+1184*1024)return;
                extraId=sceKernelAllocPartitionMemory(PSP_MEMORY_PARTITION_USER,"gu_far",PSP_SMEM_Low,total,nullptr);
                tail=extraId>=0?static_cast<unsigned char*>(sceKernelGetBlockHeadAddr(extraId)):nullptr;
                if(!tail)return;
            }
            memcpy(farIndex,rows,n*sizeof(Tile));
            for(unsigned i=0,at=0;i<m;++i){
                memcpy(tail+at,sheets[i].data,sheets[i].bytes);
                sheets[i].data=tail+at;
                at+=sheets[i].bytes;
            }
            if(stale_bank())return;
            tiles=farIndex;size=n;level=id;
            stats[id]={unsigned(len),n,0,0,0,perf::now()-begin,moved,0};
            return;
        }
        // Keep the index in RAM. Compact blocks before the first draw.
        unsigned ramBytes=16+n*sizeof(Tile)+4*m;
        unsigned moved=0;
        // Lo que no cabe tras el nivel va a memoria libre antes que a huecos de cache. Quedan 1 MB
        // para el sistema y el sitio de cover.bin.
        unsigned char* extra=nullptr;
        unsigned extraSize=0,extraUsed=0,wanted=0;
        for(unsigned i=0;i<m;++i)wanted+=sheets[i].bytes;
        const unsigned free=sceKernelMaxFreeMemSize(),keep=1184*1024;
        if(wanted>available && free>keep+65536){
            extraSize=wanted<free-keep?wanted:free-keep;
            extraId=sceKernelAllocPartitionMemory(PSP_MEMORY_PARTITION_USER,"gu_detail",PSP_SMEM_Low,extraSize,nullptr);
            if(extraId>=0)extra=static_cast<unsigned char*>(sceKernelGetBlockHeadAddr(extraId));
            if(!extra)extraSize=0;
        }
        for(unsigned i=0;i<m;++i){
            auto& page=sheets[i];
            if(stale_bank())return;
            if(page.bytes<=available-moved){
                memcpy(tail+moved,page.data,page.bytes);
                page.data=tail+moved;
                moved+=page.bytes;
            }else if(page.bytes<=extraSize-extraUsed){
                memcpy(extra+extraUsed,page.data,page.bytes);
                page.data=extra+extraUsed;
                extraUsed+=page.bytes;
            }else if(ramBytes+page.bytes>7*pageBytes){
                page.data=nullptr; // Sin sitio: ese clip usa la hoja normal. Van al final los menos vistos.
            }else{
                memmove(buf+ramBytes,page.data,page.bytes);
                page.data=buf+ramBytes;
                ramBytes+=page.bytes;
            }
        }
        if(stale_bank())return;
        packedSlots=(ramBytes+pageBytes-1)/pageBytes;
        stats[id].moved=moved;
        stats[id].slots=packedSlots;
        tiles=rows;size=n;level=id;
        stats[id].bytes=len;
        stats[id].tiles=n;
        stats[id].us=perf::now()-begin;
    }
    // Rows decode on demand from here. Null once the bank is gone.
    const unsigned char* blob(const SDL_Texture& t,unsigned& bytes)const{
        const auto& p=reinterpret_cast<const Page&>(t);
        if(!size || !p.data || stale_bank())return nullptr;
        bytes=p.bytes;
        return p.data;
    }
    // IBQ3 sits beside the bank it was made from: same byte count and hash.
    static int openBands(unsigned id){
        char path[64];
        snprintf(path,sizeof path,"assets/isle_detail_%u.bnd",id);
        const int f=sceIoOpen(path,PSP_O_RDONLY,0);
        if(f<0)return -1;
        snprintf(path,sizeof path,"assets/isle_detail_%u.bin",id);
        const int source=sceIoOpen(path,PSP_O_RDONLY,0);
        unsigned tail[2]={},head[4]={};
        bool ok=false;
        if(source>=0){
            const int length=sceIoLseek32(source,0,PSP_SEEK_END);
            // The page sizes of the source are enough to tell two builds apart.
            if(sceIoLseek32(source,0,PSP_SEEK_SET)==0 && sceIoRead(source,head,16)==16 &&
               head[2]<=4096 && head[3]<=96){
                unsigned sizes[96];
                const unsigned bytes=4*head[3], at=16+head[2]*sizeof(Tile);
                ok=sceIoLseek32(source,int(at),PSP_SEEK_SET)==int(at) &&
                   sceIoRead(source,sizes,bytes)==int(bytes) &&
                   sceIoLseek32(f,-8,PSP_SEEK_END)>=0 && sceIoRead(f,tail,8)==8 &&
                   tail[0]==unsigned(length) && tail[1]==bank_hash(sizes,bytes);
            }
            sceIoClose(source);
        }
        if(ok)return f;
        sceIoClose(f);
        return -1;
    }
#ifdef CUPHEAD_LIVE_ME
    bool predictME(SDL_Texture& t){
        auto* p=reinterpret_cast<Page*>(&t);
        return size && enabled && !stale_bank() && tree_me::predict(&t,p->data,p->bytes,pageBytes,format);
    }
#endif
    SDL_Texture* find(unsigned key,SDL_Rect& src,bool drawing=true){
        if(!active() || !key || src.x<0 || src.y<0)return nullptr;
        unsigned wanted[]={key,unsigned(src.x),unsigned(src.y),unsigned(src.w),unsigned(src.h)};
        unsigned lo=0,hi=size;
        while(lo<hi){
            unsigned mid=(lo+hi)/2;
            const Tile& t=tiles[mid];
            int j=0;
            while(j<5 && t.key[j]==wanted[j])++j;
            if(j==5){
                if(!sheets[t.page].data)return nullptr;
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

