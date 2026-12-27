#pragma once
struct AttackTile { unsigned short page,x,y,w,h; };
#include "attack_tiles.inc"
static_assert(sizeof tiles1/sizeof *tiles1==sizeof DEVIL_P1_FRAMES/sizeof *DEVIL_P1_FRAMES);
static_assert(sizeof tiles3/sizeof *tiles3==sizeof DEVIL_P3_FRAMES/sizeof *DEVIL_P3_FRAMES);

struct AttackDetail {
    Sprite pages[attackPages]{};
    struct Counter { unsigned hits,miss; };
    Counter first[DEVIL_P1_ANIM_COUNT]{},hell[DEVIL_P3_ANIM_COUNT]{};
    bool wanted[attackPages]{};
    int cursor=0;
    bool active=false;
    void open(){
        *this=AttackDetail{};
        // Fixed-size pages. poll_page validates the GU header before publishing.
        static SDL_Texture textures[attackPages];
        for(int i=0;i<attackPages;++i){
            auto& t=textures[i];
            t={};
            snprintf(t.path,sizeof t.path,"assets/atk_v1_%d.gu",i);
            if(i==0 || i==attackPages-1){
                SceIoStat st{};
                if(sceIoGetstat(t.path,&st)<0 || st.st_size!=263184)return;
            }
            t.w=t.h=t.tw=t.th=512;
            t.slot=-1;
            t.u_scale=t.v_scale=1.f;
            t.crop={0,0,512,512};
            t.color={255,255,255,255};
            t.mode=SDL_BLENDMODE_BLEND;
            pages[i]={&t,512,512};
        }
        active=true;
    }
    void request(int page){
        if(page && pages[page-1].tex->slot<0)wanted[page-1]=true;
    }
    bool pump(){
        for(int step=0;step<attackPages;++step){
            int i=(cursor+step)%attackPages;
            if(wanted[i]){
                wanted[i]=false;
                cursor=(i+1)%attackPages;
                if(queue_page(pages[i],true))return true;
            }
        }
        return false;
    }
    void predict(bool p1,int id,DevilStream& stream){
        if(!active || unsigned(id)>=unsigned(p1?int(DEVIL_P1_ANIM_COUNT):int(DEVIL_P3_ANIM_COUNT)))return;
        const auto& anim=p1?DEVIL_P1_ANIMS[id]:DEVIL_P3_ANIMS[id];
        const auto tiles=(p1?tiles1:tiles3)+anim.start;
        for(int i=0;i<anim.count;++i)if(tiles[i].page){
            stream.add(pages[tiles[i].page-1]);
            break;
        }
    }
    const Sprite* get(bool p1,int id,int local,DevilSpriteFrame& f){
        if(!active)return nullptr;
        const auto& anim=p1?DEVIL_P1_ANIMS[id]:DEVIL_P3_ANIMS[id];
        if(unsigned(local)>=unsigned(anim.count))return nullptr;
        const auto tiles=(p1?tiles1:tiles3)+anim.start;
        const auto& t=tiles[local];
        // Only mark demand during drawing. I/O runs between lists after base pages.
        int queued=0;
        for(int j=local+1;j<anim.count && j<=local+12 && queued<2;++j)
            if(tiles[j].page && tiles[j].page!=t.page){request(tiles[j].page);++queued;}
        if(!t.page)return nullptr;
        auto& stats=p1?first[id]:hell[id];
        const Sprite& s=pages[t.page-1];
        if(s.tex->slot<0){request(t.page);++stats.miss;poses.late=true;return nullptr;}
        ++stats.hits;
        f.page=0; f.x=t.x; f.y=t.y; f.w=t.w; f.h=t.h;
        return &s;
    }
    void report(FILE* file){
        for(int phase:{1,3}){
            const auto counts=phase==1?first:hell;
            const int n=phase==1?int(DEVIL_P1_ANIM_COUNT):int(DEVIL_P3_ANIM_COUNT);
            for(int i=0;i<n;++i)if(counts[i].hits || counts[i].miss)
                fprintf(file,"p%d_%d,%u,%u\n",phase,i,counts[i].hits,counts[i].miss);
        }
    }
};

