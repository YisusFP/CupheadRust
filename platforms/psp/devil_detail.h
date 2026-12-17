#pragma once
// PSP-only optional detail pages. Mapping mirrors pack_devil_detail.py.
// The base atlas stays intact and is always available as a fallback.
struct DevilDetail {
    Sprite pages[10]{};
    unsigned char slot[3][35]{};
    unsigned hits[3]{}, fallback[3]{};
    bool enabled=false;

    static int clip(int id){
        switch(id){
            case DEVIL_P3_HEAD_BOMB_L:return 0;
            case DEVIL_P3_HEAD_BOMB_R:return 1;
            case DEVIL_P3_HEAD_SPIRAL:return 2;
            default:return -1;
        }
    }
    bool layout(){
        const int ids[]={DEVIL_P3_HEAD_BOMB_L,DEVIL_P3_HEAD_BOMB_R,DEVIL_P3_HEAD_SPIRAL};
        unsigned tail=81;
        for(int k=0;k<3;++k){
            const auto& anim=DEVIL_P3_ANIMS[ids[k]];
            if(anim.count!=(k==2?28:35))return false;
            int rank=0;
            for(int i=0;i<anim.count;++i){
                const auto& f=DEVIL_P3_FRAMES[anim.start+i];
                if(f.page!=12+2*k)continue;
                slot[k][i]=1+(rank<27?27*k+rank:tail++);
                ++rank;
            }
            if(rank!=(k==2?28:30))return false;
        }
        return tail==88;
    }
    void open(SDL_Renderer* r){
        enabled=false;
        if(!layout())return;
        for(int i=0;i<10;++i){
            char path[48];
            snprintf(path,sizeof path,"assets/hq_head_v1_%d.gu",i);
            SceIoStat st{};
            if(sceIoGetstat(path,&st)<0 || st.st_size!=263184)return;
            pages[i]=load_sprite(r,path,SDL_BLENDMODE_BLEND);
            const auto* t=pages[i].tex;
            if(!t || t->w!=512 || t->h!=512 || t->tw!=512 || t->th!=512)return;
        }
        enabled=true;
    }
    const Sprite* get(int id,int local,DevilSpriteFrame& f){
        const int k=clip(id);
        if(!enabled || k<0 || unsigned(local)>=35 || !slot[k][local])return nullptr;
        const int n=slot[k][local]-1;
        const Sprite& page=pages[n/9];
        if(page.tex->slot<0){++fallback[k];return nullptr;}
        ++hits[k];
        f.page=0;
        f.x=3+170*(n%3);
        f.y=3+170*((n/3)%3);
        f.w=f.h=164;
        return &page;
    }
};
