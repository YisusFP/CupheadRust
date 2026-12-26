#pragma once
// Que hojas tocan unos clips de un atlas cortado en trozos (SpritePart). Solo lo incluye gu_world.cpp.
struct AtlasSheets {
    const Sprite* pages;
    const SpriteAnimDef* clips;
    const uint16_t* first;
    const SpritePart* parts;
};
// Hojas sin repetir, en el orden en que se piden.
struct SheetList {
    static constexpr int most=128;
    SDL_Texture* list[most];
    int count=0;
    void add(const Sprite& page){
        for(int i=0;i<count;++i)if(list[i]==page.tex)return;
        if(page.tex && count<most)list[count++]=page.tex;
    }
    // Los cuadros `from` a `from+n-1` de un clip; si es un bucle, dan la vuelta.
    __attribute__((noinline)) void frames(const AtlasSheets& a,int clip,int from,int n){
        const auto& c=a.clips[clip];
        if(n>c.count)n=c.count;
        int last=-1;
        for(int k=0;k<n;++k){
            const int at=a.first[c.start+((from+k)%c.count+c.count)%c.count];
            if(at==last)continue;
            last=at;
            for(const auto* p=a.parts+at;;++p){
                if(p->w)add(a.pages[p->page]);
                if(!p->more)break;
            }
        }
    }
    void clips(const AtlasSheets& a,int from,int to){for(;from<=to;++from)frames(a,from,0,1<<15);}
};
// Las tablas de cuadros de un jefe, fuera del EBOOT: ocupan memoria solo mientras dura su nivel.
struct StageTable {
    int block=-1;
    const unsigned char* open(const char* path,unsigned bytes){
        const int f=sceIoOpen(path,PSP_O_RDONLY,0);
        if(f<0){io_report("tabla",path,f);return nullptr;}
        block=sceKernelAllocPartitionMemory(PSP_MEMORY_PARTITION_USER,"gu_table",PSP_SMEM_Low,bytes,nullptr);
        auto* data=block>=0?static_cast<unsigned char*>(sceKernelGetBlockHeadAddr(block)):nullptr;
        const int got=data?sceIoRead(f,data,bytes):0;
        const bool read=data && got==int(bytes);
        sceIoClose(f);
        if(!read){io_report("tabla",path,block<0?block:(got<0?got:-1));close();}
        return read?data:nullptr;
    }
    void close(){
        if(block>=0)sceKernelFreePartitionMemory(block);
        block=-1;
    }
};
