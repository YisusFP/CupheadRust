#pragma once
struct ActorTile {unsigned short page,x,y,w,h;};
#include "actor_tiles.inc"
struct ActorDetail {
    Sprite pages[actorCount]{};
    bool wanted[actorCount]{},enabled=false,phase3=false;
    unsigned hits[5]{},misses[5]{};
    void open(bool mug,bool devil){
        *this=ActorDetail{};
        static SDL_Texture textures[actorCount];
        const int count=devil?actorCount:heroCount;
        for(int i=0;i<count;++i){
            auto& t=textures[i];
            t={};
            snprintf(t.path,sizeof t.path,"assets/actor_v1_%d.gu",i);
            if(i==0 || i==count-1){
                SceIoStat st{};
                if(sceIoGetstat(t.path,&st)<0 || st.st_size!=263184)return;
            }
            t.w=t.h=t.tw=t.th=512;
            t.slot=-1;
            t.u_scale=t.v_scale=1.f;
            t.crop={0,0,512,512};
            t.color={255,255,255,255};
            t.mode=SDL_BLENDMODE_BLEND;
            t.mugman=mug && i<heroCount;
            pages[i]={&t,512,512};
        }
        enabled=true;
        if(!mug)for(int i=0;i<commonCount;++i)warm_page(pages[i]);
    }
    void request(const ActorTile& t){
        if(t.page && pages[t.page-1].tex && pages[t.page-1].tex->slot<0)wanted[t.page-1]=true;
    }
    bool pump(bool hands){
        if(!enabled)return false;
        if(hands && !phase3){
            for(auto& tile:releaseTiles)request(tile);
            for(int i=0;i<16;++i)request(fatTiles[i]);
        }
        phase3=hands;
        // Service the release animation before the longer idle loop.
        for(int i=actorCount-1;i>=0;--i)if(wanted[i]){
            wanted[i]=false;
            if(i>=heroCount && !hands)continue;
            if(queue_page(pages[i],true))return true;
        }
        return false;
    }
    SDL_Texture* lookup(const ActorTile& t,int group){
        if(!enabled || !t.page)return nullptr;
        auto* tex=pages[t.page-1].tex;
        if(!tex)return nullptr;
        if(tex->slot<0){++misses[group];request(t);poses.late=true;return nullptr;}
        ++hits[group];
        return tex;
    }
    const Sprite* demon(int id,int local,DevilSpriteFrame& f){
        if(!enabled || !((id>=DEVIL_P3_FAT_IDLE && id<=DEVIL_P3_FAT_DEATH_LOOP) || id==DEVIL_P3_FAT_TRANS))return nullptr;
        const auto& anim=DEVIL_P3_ANIMS[id];
        if(unsigned(local)>=unsigned(anim.count))return nullptr;
        bool release=id==DEVIL_P3_FAT_TRANS;
        int start=anim.start-(release?676:542);
        if(start<0 || start+anim.count>(release?17:42))return nullptr;
        auto tiles=(release?releaseTiles:fatTiles)+start;
        for(int i=1;i<=4 && local+i<anim.count;++i)request(tiles[local+i]);
        // El ataque y la muerte empiezan sin aviso.
        if(id==DEVIL_P3_FAT_IDLE)for(int next:{int(DEVIL_P3_FAT_ATK),int(DEVIL_P3_FAT_DEATH)}){
            const int at=DEVIL_P3_ANIMS[next].start-542;
            if(at>=0 && at<42)request(fatTiles[at]);
        }
        auto& tile=tiles[local];
        if(!lookup(tile,release?4:id==DEVIL_P3_FAT_IDLE?1:id==DEVIL_P3_FAT_ATK?2:3))return nullptr;
        f.page=0; f.x=tile.x; f.y=tile.y; f.w=tile.w; f.h=tile.h;
        return &pages[tile.page-1];
    }
    void report(FILE* file){
        const char* names[]={"player","fat_idle","fat_attack","fat_death","fat_release"};
        for(int i=0;i<5;++i)if(hits[i] || misses[i])
            fprintf(file,"actor_%s,%u,%u\n",names[i],hits[i],misses[i]);
    }
};
