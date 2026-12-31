#pragma once
// cover.bin (pack_cover.py): zonas vacias y opacas de las hojas del nivel. Solo lo incluye gu_assets.cpp.
// Va en memoria de particion y no en el monton: el banco de audio del Diablo necesita 5 MB seguidos.
struct CoverStore {
    struct Key {unsigned path,palette;};
    int block=-1;
    unsigned count=0;
    const Key* keys=nullptr;
    const Cover* covers=nullptr;
    static unsigned hash(const void* data,unsigned n){
        unsigned h=2166136261u;
        for(auto* p=static_cast<const unsigned char*>(data);n--;)h=(h^*p++)*16777619u;
        return h;
    }
    void close(){
        if(block>=0)sceKernelFreePartitionMemory(block);
        block=-1;count=0;keys=nullptr;covers=nullptr;
    }
    void open(unsigned level){
        close();
        // Ocho niveles por archivo: del 8 al 23, los jefes de las Islas 2 y 3; hasta el 31, sus run and gun y el Rey Dado; hasta
        // el 37, los demas minijefes. Los mausoleos II y III (38 y 39) no traen datos: ni se abre.
        if(level>LEVEL_DICE_ROULETTE)return;
        static const char* const files[]={"assets/cover.bin","assets/cover_isle2.bin","assets/cover_isle3.bin","assets/cover_isle4.bin","assets/cover_isle5.bin"};
        const int f=sceIoOpen(files[level/8],PSP_O_RDONLY,0);
        level&=7;
        if(f<0)return;
        unsigned h[17];
        const bool ok=sceIoRead(f,h,sizeof h)==int(sizeof h) && !memcmp(h,"CVR1",4);
        const unsigned n=ok?h[2+2*level]:0,bytes=n*(sizeof(Key)+sizeof(Cover));
        static_assert(sizeof(Cover)==1024);
        // Dejar sitio de sobra: sin estos datos solo se pierde velocidad.
        if(n && n<=512 && sceKernelMaxFreeMemSize()>=bytes+(n<=64?512:1024)*1024 &&
           sceIoLseek32(f,h[1+2*level],PSP_SEEK_SET)==int(h[1+2*level])){
            block=sceKernelAllocPartitionMemory(PSP_MEMORY_PARTITION_USER,"gu_cover",PSP_SMEM_Low,bytes,nullptr);
            auto* data=block>=0?static_cast<unsigned char*>(sceKernelGetBlockHeadAddr(block)):nullptr;
            if(data && sceIoRead(f,data,bytes)==int(bytes)){
                keys=reinterpret_cast<const Key*>(data);
                covers=reinterpret_cast<const Cover*>(data+n*sizeof(Key));
                count=n;
            }else close();
        }
        sceIoClose(f);
    }
    // La paleta confirma que la hoja instalada es la misma de la que salio el dato.
    const Cover* find(const char* path,const uint32_t* palette)const{
        if(!count)return nullptr;
        const unsigned a=hash(path,strlen(path));
        unsigned lo=0,hi=count;
        while(lo<hi){const unsigned mid=(lo+hi)/2;if(keys[mid].path<a)lo=mid+1;else hi=mid;}
        if(lo==count || keys[lo].path!=a)return nullptr;
        const unsigned b=hash(palette,1024);
        for(;lo<count && keys[lo].path==a;++lo)if(keys[lo].palette==b)return covers+lo;
        return nullptr;
    }
};
CoverStore coverStore;
