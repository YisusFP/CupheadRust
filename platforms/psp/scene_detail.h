#pragma once
struct SceneTile { unsigned short page,x,y,w,h; };
#include "scene_tiles.inc"
struct SceneDetail {
    Sprite pages[sceneCount]{};
    struct Counts { unsigned hit,miss; } stats[10]{};
    bool requested[sceneCount]{}, enabled=false;
    int phase=-1;
    void open(){
        *this=SceneDetail{};
        static SDL_Texture textures[sceneCount];
        for(int i=0;i<sceneCount;++i){
            auto& t=textures[i];
            t={};
            snprintf(t.path,sizeof t.path,"assets/scene_v1_%d.gu",i);
            if(i==0 || i==sceneCount-1){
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
        enabled=true;
    }
    void intro(){
        if(!enabled)return;
        phase=-1;
        for(auto& flag:requested)flag=false;
        warm_page(pages[scene_INTRO_WAIT[0].page]);
        warm_page(pages[scene_INTRO_WAIT_PUP[0].page]);
    }
    void request(const SceneTile& tile){
        if(pages[tile.page].tex->slot<0)requested[tile.page]=true;
    }
    bool pump(const GameState& state){
        if(!enabled)return false;
        const int now=state.devil.boss_state;
        if(phase!=now){
            phase=now;
            if(now==0){
                request(scene_INTRO_WAIT[2]);
                request(scene_INTRO_PUPILS[0]);
                request(scene_INTRO[0]);
                request(scene_INTRO_PUP[0]);
            }
            if(now==6)request(scene_DEATH_START[0]);
            if(now==7)request(scene_HEAD_INTRO[0]);
            if(now==10)request(scene_HEAD_DEAD[0]);
        }
        if(now==6 && state.devil.death_timer>2.25f && state.devil.death_timer<2.65f){
            request(scene_DEATH_JUMP[0]);
            request(scene_DEATH_SKIN[0]);
        }
        for(int i=0;i<sceneCount;++i)if(requested[i]){
            requested[i]=false;
            if(queue_page(pages[i],true))return true;
        }
        return false;
    }
    template<unsigned N>
    const Sprite* lookup(const SceneTile (&clip)[N],int local,int k,DevilSpriteFrame& f){
        if(unsigned(local)>=N)return nullptr;
        const auto& tile=clip[local];
        for(unsigned j=local+1;j<N && j<=unsigned(local)+8;++j)
            if(clip[j].page!=tile.page){request(clip[j]);break;}
        if(k==4)request(scene_INTRO[0]);
        auto& page=pages[tile.page];
        if(page.tex->slot<0){request(tile);++stats[k].miss;poses.late=true;return nullptr;}
        ++stats[k].hit;
        f.page=0; f.x=tile.x; f.y=tile.y; f.w=tile.w; f.h=tile.h;
        return &page;
    }
    const Sprite* get(bool first,int id,int local,DevilSpriteFrame& f){
        if(!enabled)return nullptr;
        if(first)switch(id){
            case DEVIL_P1_INTRO_WAIT:return lookup(scene_INTRO_WAIT,local,0,f);
            case DEVIL_P1_INTRO:return lookup(scene_INTRO,local,1,f);
            case DEVIL_P1_INTRO_WAIT_PUP:return lookup(scene_INTRO_WAIT_PUP,local,2,f);
            case DEVIL_P1_INTRO_PUP:return lookup(scene_INTRO_PUP,local,3,f);
            case DEVIL_P1_INTRO_PUPILS:return lookup(scene_INTRO_PUPILS,local,4,f);
            case DEVIL_P1_DEATH_START:return lookup(scene_DEATH_START,local,5,f);
            case DEVIL_P1_DEATH_JUMP:return lookup(scene_DEATH_JUMP,local-63,6,f);
            case DEVIL_P1_DEATH_SKIN:return lookup(scene_DEATH_SKIN,local,7,f);
        }else{
            if(id==DEVIL_P3_HEAD_INTRO)return lookup(scene_HEAD_INTRO,local,8,f);
            if(id==DEVIL_P3_HEAD_DEAD)return lookup(scene_HEAD_DEAD,local,9,f);
        }
        return nullptr;
    }
    void report(FILE* file){
        const char* names[]={"wait","intro","pup_wait","pup_intro","pupils","skin_off","jump","skin","hell_intro","knockout"};
        for(int i=0;i<10;++i)if(stats[i].hit || stats[i].miss)
            fprintf(file,"scene_%s,%u,%u\n",names[i],stats[i].hit,stats[i].miss);
    }
};
