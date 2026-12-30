#pragma once
// Las poses del jugador que no trae cuphead_atlas (pack_player_pose.py): dash, golpe en el aire, apuntar, parry completo
// y rosa, agacharse y el final de la entrada de Mugman. Lo incluye gu_assets.cpp. Su archivo entero, comprimido, va en el
// monton antes que los Super Arts y las hojas LIVE (96 KB Cuphead, 120 Mugman); al salir una pose se descomprimen solo sus
// franjas, en un hueco de la cache como cualquier hoja. Si no cabe o no vale, el jugador usa el dibujo parecido de siempre.
struct PoseBank {
    static constexpr int most=2;
    struct Head {char magic[4];uint32_t id,slots,frames,pages;};
    struct Sheet {uint32_t offset,size,rows;};
    unsigned char* memory=nullptr; // El archivo tal cual.
    int slots=0,count=0;
    const unsigned char* at=nullptr; // Por dibujo de PLAYER_SEQ: 0, o su cuadro mas uno.
    const SpriteFrame* frames=nullptr;
    const Sheet* use=nullptr;
    SDL_Texture sheets[most];

    // Cuando ninguna hoja suya ocupa ya un sitio (cache_reset).
    void close(){
        free(memory);
        memory=nullptr;
        slots=count=0;
    }
    // Detras de la pantalla de carga.
    void open(bool mug){
        close();
        const char* path=mug?"assets/player_pose_mm.bin":"assets/player_pose_ch.bin";
        const int file=sceIoOpen(path,PSP_O_RDONLY,0);
        const int length=file>=0?sceIoLseek32(file,0,PSP_SEEK_END):0;
        if(length>int(sizeof(Head)) && length<512*1024 && live_cache::fits(length+128,mallinfo().uordblks)){
            memory=static_cast<unsigned char*>(memalign(64,length));
            if(memory && (sceIoLseek32(file,0,PSP_SEEK_SET)!=0 || sceIoRead(file,memory,length)!=length || !parse(length)))close();
        }
        if(file>=0)sceIoClose(file);
        if(!count){io_report("poses",path,0);return;}
        char msg[96];
        snprintf(msg,sizeof msg,"%s hojas=%d heap=%u",path,count,unsigned(mallinfo().uordblks));
        boot_log(msg);
    }
    bool parse(unsigned length){
        const auto& h=*reinterpret_cast<const Head*>(memory);
        const unsigned first=sizeof h+((h.slots+3)&~3u),index=first+((h.frames*sizeof(SpriteFrame)+3)&~3u);
        if(memcmp(h.magic,"POS1",4) || h.id!=player_clips_id() || h.slots>4096 || h.frames>255 || !h.pages ||
           h.pages>unsigned(most) || index+h.pages*sizeof(Sheet)>length)return false;
        at=memory+sizeof h;
        frames=reinterpret_cast<const SpriteFrame*>(memory+first);
        use=reinterpret_cast<const Sheet*>(memory+index);
        for(unsigned i=0;i<h.pages;++i){
            if(use[i].offset>length || use[i].size>length-use[i].offset || use[i].rows>512)return false;
            auto& t=sheets[i];
            t={};
            snprintf(t.path,sizeof t.path,"pose/%u",i);
            t.tw=512;t.th=use[i].rows;
            t.w=1365;t.h=t.th*8/3; // En unidades del juego: 3 texeles son 8.
            t.slot=-1;
            t.u_scale=t.v_scale=.375f;
            t.crop={0,0,t.w,t.h};t.color={255,255,255,255};
            t.mode=SDL_BLENDMODE_BLEND;
        }
        slots=h.slots;
        count=h.pages;
        return true;
    }
    int index(const SDL_Texture* t)const{
        const auto p=uintptr_t(t),first=uintptr_t(sheets);
        return p>=first && p<uintptr_t(sheets+count)?int((p-first)/sizeof *sheets):-1;
    }
    const unsigned char* blob(int i)const{return memory+use[i].offset;}
};
PoseBank poseBank;
