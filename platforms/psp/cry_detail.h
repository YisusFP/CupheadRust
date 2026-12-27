#pragma once
#include "cry_tiles.inc"

// Two 65-key curves at 24 Hz. Both choose a pose from the same 60 Hz clock.
struct CryDetail {
    Sprite pages[cryPages]{};
    bool wanted[cryPages]{},enabled=false,wasFinal=false;
    unsigned hits=0,misses=0;
    void open(SDL_Renderer* r){
        *this=CryDetail{};
        for(int i=0;i<cryPages;++i){
            char path[48];
            snprintf(path,sizeof path,"assets/cry_v1_%d.gu",i);
            SceIoStat st{};
            if(sceIoGetstat(path,&st)<0 || st.st_size!=263184)return;
            pages[i]=load_sprite(r,path,SDL_BLENDMODE_BLEND);
            auto t=pages[i].tex;
            if(!t || t->w!=512 || t->h!=512 || t->tw!=512 || t->th!=512)return;
        }
        enabled=true;
    }
    bool pump(bool finalPhase){
        if(!enabled)return false;
        if(!finalPhase){wasFinal=false;return false;}
        if(!wasFinal){
            for(auto& flag:wanted)flag=true;
            wasFinal=true;
        }
        for(int i=0;i<cryPages;++i)if(wanted[i]){
            wanted[i]=false;
            if(queue_page(pages[i],true))return true;
        }
        return false;
    }
    const Sprite* get(int id,float time,DevilSpriteFrame& f){
        if(!enabled)return nullptr;
        int layer;
        switch(id){
        case DEVIL_P3_HEAD_CRY_START:layer=0;break;
        case DEVIL_P3_HEAD_TEARS_INTRO:layer=1;break;
        case DEVIL_P3_HEAD_CRY:layer=2;break;
        case DEVIL_P3_HEAD_TEARS_LYR:layer=3;break;
        default:return nullptr;
        }
        const unsigned tick=unsigned(time*60.f+.5f);
        unsigned pose=layer<2 ? (tick>=163?64:tick*2/5) : (tick%325)*2%325/5;
        // The next poses, about a sixth of a second ahead. They loop over sixteen sheets.
        for(unsigned j=1;j<=4;++j){
            const unsigned next=layer<2?(pose+j>64?64:pose+j):(pose+j)%65;
            const unsigned page=cryTiles[cryFrames[layer][next]].page;
            if(pages[page].tex->slot<0)wanted[page]=true;
        }
        const auto& tile=cryTiles[cryFrames[layer][pose]];
        auto& page=pages[tile.page];
        if(page.tex->slot<0){wanted[tile.page]=true;++misses;poses.late=true;return nullptr;}
        f=tile;f.page=0;++hits;
        return &page;
    }
};
