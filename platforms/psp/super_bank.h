#pragma once
// Super Arts II y III: el archivo del super equipado (pack_supers.py), que solo se carga si se lleva uno. Lo incluye
// gu_assets.cpp. Sus tablas y sus hojas comprimidas van en el monton, antes de repartir las hojas LIVE (0,3 MB el II y
// 0,8 el III): en la pelea no se toca la tarjeta.
struct SuperBank {
    static constexpr int most=8;
    // Orden en que se guardan las tablas y bytes de cada elemento.
    static constexpr unsigned sizes[7]={16,14,12,4,6,4,6};
    struct Sheet {unsigned offset,size;uint16_t from,to;}; // Cuadros de 1/24 del reloj en que hace falta.
    int art=0,count=0;
    unsigned char* memory=nullptr; // El archivo sin su cabecera, o solo las tablas.
    bool whole=false;
    char path[32];
    const Sheet* use=nullptr;
    SuperTables tables{};
    SDL_Texture sheets[most];

    // Cuando ninguna hoja suya ocupa ya un sitio (cache_reset).
    void close(){
        free(memory);
        memory=nullptr;
        art=count=0;
        whole=false;
        tables={};
    }
    // Detras de la pantalla de carga.
    bool open(int super_art,bool mug){
        close();
        if(super_art!=SUPER_INVINCIBLE && super_art!=SUPER_GHOST)return true;
        snprintf(path,sizeof path,"assets/super%d_%s.bin",super_art,mug?"mm":"ch");
        const int file=sceIoOpen(path,PSP_O_RDONLY,0);
        unsigned head[9];
        const bool ok=file>=0 && sceIoRead(file,head,sizeof head)==int(sizeof head) && !memcmp(head,"SUP1",4) &&
            head[8] && head[8]<=unsigned(most) && read(file,head);
        if(file>=0)sceIoClose(file);
        if(!ok){close();io_report("super",path,0);return false;}
        art=super_art;
        char msg[96];
        snprintf(msg,sizeof msg,"%s hojas=%d %s heap=%u",path,count,whole?"en RAM":"en la tarjeta",unsigned(mallinfo().uordblks));
        boot_log(msg);
        return true;
    }
    bool read(int file,const unsigned* head){
        unsigned at[8]={0};
        for(int k=0;k<7;++k)at[k+1]=at[k]+((head[k+1]*sizes[k]+3)&~3u);
        const int n=int(head[8]);
        const unsigned index=at[7]+n*sizeof(Sheet),length=unsigned(sceIoLseek32(file,0,PSP_SEEK_END))-36;
        if(length<=index || length>4096*1024)return false;
        whole=live_cache::fits(length+128,mallinfo().uordblks);
        const unsigned bytes=whole?length:index;
        memory=static_cast<unsigned char*>(memalign(64,bytes));
        if(!memory || sceIoLseek32(file,36,PSP_SEEK_SET)!=36 || sceIoRead(file,memory,bytes)!=int(bytes))return false;
        tables={reinterpret_cast<const SuperFrame*>(memory),reinterpret_cast<const SuperPiece*>(memory+at[1]),
                reinterpret_cast<const SuperShape*>(memory+at[2]),reinterpret_cast<const SuperRun*>(memory+at[3]),
                reinterpret_cast<const SuperRow*>(memory+at[4]),reinterpret_cast<const SuperRun*>(memory+at[5]),
                reinterpret_cast<const SuperPoint*>(memory+at[6])};
        use=reinterpret_cast<const Sheet*>(memory+at[7]);
        count=n;
        for(int i=0;i<n;++i){
            if(use[i].offset<36+index || use[i].size>DevilBank::blockBytes || use[i].offset+use[i].size>length+36)return false;
            auto& t=sheets[i];
            t={};
            snprintf(t.path,sizeof t.path,"super/%d",i);
            t.w=t.h=t.tw=t.th=512;t.slot=-1;
            t.u_scale=t.v_scale=1;
            t.crop={0,0,512,512};t.color={255,255,255,255};
            t.mode=SDL_BLENDMODE_BLEND;
        }
        return true;
    }
    int index(const SDL_Texture* t)const{
        const auto at=uintptr_t(t),first=uintptr_t(sheets);
        return at>=first && at<uintptr_t(sheets+count)?int((at-first)/sizeof *sheets):-1;
    }
    const unsigned char* cached(int i)const{return whole?memory+use[i].offset-36:nullptr;}
    // Comprimida en RAM o, si el monton no daba, leida en el acto a `block`.
    const unsigned char* blob(int i,unsigned char* block){
        if(const auto* data=cached(i))return data;
        const int file=sceIoOpen(path,PSP_O_RDONLY,0);
        const bool ok=file>=0 && sceIoLseek32(file,int(use[i].offset),PSP_SEEK_SET)==int(use[i].offset) &&
            sceIoRead(file,block,use[i].size)==int(use[i].size);
        if(file>=0)sceIoClose(file);
        return ok?block:nullptr;
    }
};
SuperBank superBank;
unsigned equippedSuper=0;
