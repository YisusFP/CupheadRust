#include "mug_pose.h"
#pragma once
namespace {
struct MugTile { unsigned short path,x,y,w,h,page,u,v,a,b; };
struct BlimpMugMap { unsigned short page,x,y,w,h,mug_idx; };
#include "mug_tiles.inc"
#include "mug_poses.inc"
static_assert(sizeof mugPoses/sizeof *mugPoses==sizeof mugTiles/sizeof *mugTiles);
SDL_Texture mugSheets[sizeof mugGroup];
unsigned char mugKeys[maxTextures];
const BlimpMugMap* blimpMugMap=nullptr;
unsigned blimpMugCount=0;
bool mugActive=false;
bool mug_ready(){
    static int status=0;
    if(status)return status>0;
    for(unsigned i=0;i<sizeof mugGroup;++i){
        auto& t=mugSheets[i];
        snprintf(t.path,sizeof t.path,"assets/mug/%s%u.gu",mugPrefix,i);
        t.tw=t.th=t.w=t.h=512;
        t.u_scale=t.v_scale=1;
        t.slot=-1;
        SceIoStat st{};
        if(sceIoGetstat(t.path,&st)<0 || st.st_size!=263184){status=-1;return false;}
    }
    status=1;
    return true;
}
}
void mug_set_blimp_nat(const void* data,unsigned count){
    blimpMugMap=static_cast<const BlimpMugMap*>(data);
    blimpMugCount=count;
}
void mug_tag(int idx,const char* path){
    mugKeys[idx]=0;
    if(!strncmp(path,"assets/blimp_nat_atlas_",23)){
        int p=atoi(path+23);
        if(p>=0 && p<128)mugKeys[idx]=static_cast<unsigned char>(128+p);
        return;
    }
    for(unsigned i=0;i<sizeof(mugPaths)/sizeof(*mugPaths);++i)
        if(!strcmp(path,mugPaths[i])){mugKeys[idx]=i+1;break;}
}
bool mug_native(){return mug_ready();}
bool mug_select(bool active){
    mugActive=active && mug_ready();
    return mugActive;
}
void mug_warm(bool plane,bool devil,bool frogs){
    if(!mugActive)return;
    // The opening and first shots use these two pages in the v7a31bd70 bank.
    if(frogs && playerSlots && !strcmp(mugPrefix,"v7a31bd70_")){
        resident(mugSheets[12],false);
        resident(mugSheets[4],false);
    }
    for(unsigned i=0;i<sizeof mugGroup;++i)
        // Other poses decode on demand from RAM. Keep the working set small.
        if((mugGroup[i]==(plane?2:1) && (!playerSlots || i==0 || mugGroup[i-1]!=mugGroup[i])) ||
           (devil && mugGroup[i]==3))
            resident(mugSheets[i],false);
}
// Mugman en el mapa: sus hojas entran detras de la pantalla de carga, no en los primeros pasos.
void mug_warm_map(){
    if(!mugActive)return;
    for(unsigned i=0;i<sizeof mugGroup;++i)if(mugGroup[i]==0)resident(mugSheets[i],false);
}
SDL_Texture* bind_mug(SDL_Texture* base,SDL_Rect& s, const MugPose*& pose){
    if(uintptr_t(base)<uintptr_t(textures)||uintptr_t(base)>=uintptr_t(textures+count))return nullptr;
    const unsigned key=mugKeys[base-textures];
    if(key>=128){
        if(!mugActive || !mug_ready() || !blimpMugMap || !blimpMugCount)return nullptr;
        const int page=int(key-128);
        unsigned lo=0,hi=blimpMugCount;
        while(lo<hi){
            unsigned mid=(lo+hi)/2;
            const auto& m=blimpMugMap[mid];
            int cmp=page-int(m.page);
            if(!cmp)cmp=s.x-int(m.x);
            if(!cmp)cmp=s.y-int(m.y);
            if(!cmp)cmp=s.w-int(m.w);
            if(!cmp)cmp=s.h-int(m.h);
            if(cmp<0)hi=mid;
            else if(cmp>0)lo=mid+1;
            else {
                const auto& t=mugTiles[m.mug_idx];
                auto* sheet=&mugSheets[t.page];
                if(!cache_bind(sheet,t.v,t.v+t.b))return nullptr;
                pose=&mugPoses[m.mug_idx];
                s={t.u,t.v,t.a,t.b};
                return sheet;
            }
        }
        return nullptr;
    }
    const int path=int(key)-1;
    if(path<0 || !(path==0?base->mugman:mugActive) || !mug_ready())return nullptr;
    int lo=0,hi=sizeof(mugTiles)/sizeof(*mugTiles);
    while(lo<hi){
        int mid=(lo+hi)/2;
        const auto& t=mugTiles[mid];
        int cmp=path-t.path;
        if(!cmp)cmp=s.x-t.x;
        if(!cmp)cmp=s.y-t.y;
        if(!cmp)cmp=s.w-t.w;
        if(!cmp)cmp=s.h-t.h;
        if(cmp<0)hi=mid;
        else if(cmp>0)lo=mid+1;
        else {
            auto* sheet=&mugSheets[t.page];
            gu_repaint(sheet,base->tone,base->tone_level);
            if(!cache_bind(sheet,t.v,t.v+t.b))return nullptr;
            pose=&mugPoses[mid];
            s={t.u,t.v,t.a,t.b};
            return sheet;
        }
    }
    return nullptr;
}
