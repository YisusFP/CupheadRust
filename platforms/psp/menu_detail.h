#pragma once
namespace {
struct MenuTile { unsigned short path,sx,sy,sw,sh,left,top,right,bottom,page,x,y,w,h; };
#include "menu_tiles.h"
SDL_Texture menuSheets[menu_pages];
enum MenuClass { Title, Selection, Ready, RunGun };
MenuClass category[menu_pages];
int lastUse[menu_pages];
bool openingRG;
int lastStep;
void index_opening(){
    // Build once from the actual frame keys. An atlas can recur after other pages.
    for(auto& n:lastUse)n=-1;
    for(const auto& tile:ui_tiles){
        const bool rg=category[tile.page]==RunGun;
        if(!rg && category[tile.page]!=Ready)continue;
        const auto& clip=UI_ANIMS[UI_ANIM_READY];
        for(int j=0;j<(rg?14:clip.count);++j){
            const auto& f=rg?RG_UI_FRAMES[RG_UI_LEVEL_TEXT_RUNGUN_0000+j]:UI_FRAMES[clip.start+j];
            if(f.x!=tile.sx || f.y!=tile.sy || f.w!=tile.sw || f.h!=tile.sh)continue;
            char name[48];
            snprintf(name,sizeof name,rg?"assets/rg_ui_atlas_%d.gu":"assets/ui_atlas_%d.gu",int(f.page));
            if(strcmp(ui_paths[tile.path],name))continue;
            // Run & Gun alternates 8/9 before the final four sprites.
            int step=rg && j>=8?j+14:j;
            if(step>lastUse[tile.page])lastUse[tile.page]=step;
        }
    }
}
bool menu_ready(){
    static int state=0;
    if(state)return state>0;
    for(int i=0;i<menu_pages;++i){
        auto& t=menuSheets[i];
        snprintf(t.path,sizeof t.path,"assets/ui_detail/%s%d.gu",menu_prefix,i);
        t.slot=-1;
        t.w=t.h=t.tw=t.th=512;
        t.u_scale=t.v_scale=1;
    }
    for(const auto& tile:ui_tiles){
        const char* path=ui_paths[tile.path];
        category[tile.page]=strstr(path,"title_screen")?Title:strstr(path,"rg_ui_atlas")?RunGun:
            strstr(path,"/ui_atlas")?Ready:Selection;
    }
    index_opening();
    FILE* file=fopen(menuSheets[0].path,"rb");
    state=file?1:-1;
    if(file)fclose(file);
    return state>0;
}
}
unsigned char menu_group(const char* path){
    for(unsigned i=0;i<sizeof(ui_paths)/sizeof(*ui_paths);++i)
        if(!strcmp(path,ui_paths[i]))return i+1;
    return 0;
}
void menu_prepare(){menu_ready();}
// La hoja base de estos menus nunca se dibuja si estan sus recortes nitidos: pedirla solo quita sitio.
bool menu_covered(const SDL_Texture* t){
    return t>=textures && t<textures+count && uiKeys[t-textures] && menu_ready();
}
// passes: 1 = hojas del titulo; 2 = tambien las del menu.
bool menu_prefetch(int& cursor,int passes){
    if(!menu_ready())return false;
    while(cursor<passes*menu_pages){
        int pass=cursor/menu_pages, i=cursor++%menu_pages;
        if(category[i]==pass && queue_page({&menuSheets[i],512,512},true))return true;
    }
    return false;
}
void warm_cards(bool rg){
    if(!menu_ready())return;
    openingRG=rg;openingActive=true;lastStep=-1;
    for(int i=0;i<menu_pages;++i){
        if(category[i]!=(rg?RunGun:Ready))continue;
        auto& t=menuSheets[i];
        if(resident(t,false)){
            slots[t.slot].openingPinned=true;
            ++cardWarm;
        }
    }
}
// The GE's inFlight flag continues protecting a released slot until sync.
void advance_cards(const GameState& s){
    if(!openingActive)return;
    int step;
    if(openingRG){
        step=platforming_intro_frame(&s);
        if(step<0 && s.intro_state==INTRO_STATE_BATTLE && s.intro_timer<1.f)return;
        if(step<0)step=28;
    }else{
        float t=s.intro_state==INTRO_STATE_BATTLE?s.intro_timer-INTRO_CARD_START:INTRO_READY_LEN+s.fight_time;
        if(t<0)return;
        step=int(t*UI_ANIMS[UI_ANIM_READY].fps);
    }
    const int end=openingRG?28:UI_ANIMS[UI_ANIM_READY].count;
    if(s.level_won || s.hp<=0)step=end;
    if(step<=lastStep)return;
    lastStep=step;
    for(int i=0;i<menu_pages;++i){
        if(category[i]!=(openingRG?RunGun:Ready))continue;
        int idx=menuSheets[i].slot;
        if(idx<0 || !slots[idx].openingPinned)continue;
        if(step>=end || (lastUse[i]>=0 && step>lastUse[i])){
            slots[idx].openingPinned=false;
            slots[idx].stamp=0;
        }
    }
    if(step>=end)openingActive=false;
}
SDL_Texture* bind_menu_detail(SDL_Texture* base,SDL_Rect& s,SDL_FRect& d){
    if(uintptr_t(base)<uintptr_t(textures)||uintptr_t(base)>=uintptr_t(textures+count))return nullptr;
    int path=int(uiKeys[base-textures])-1;
    if(path<0 || !menu_ready())return nullptr;
    int lo=0,hi=sizeof(ui_tiles)/sizeof(*ui_tiles);
    while(lo<hi){
        int mid=(lo+hi)/2;
        const auto& r=ui_tiles[mid];
        int cmp=path-r.path;
        if(!cmp)cmp=s.x-r.sx;
        if(!cmp)cmp=s.y-r.sy;
        if(!cmp)cmp=s.w-r.sw;
        if(!cmp)cmp=s.h-r.sh;
        if(cmp<0)hi=mid;
        else if(cmp>0)lo=mid+1;
        else {
            auto* sheet=&menuSheets[r.page];
            if(sheet->slot<0 && (category[r.page]==Ready || category[r.page]==RunGun))++cardLate;
            if(!cache_bind(sheet,r.y,r.y+r.h))return nullptr;
            d.x+=d.w*r.left/r.sw;
            d.y+=d.h*r.top/r.sh;
            d.w*=float(r.right-r.left)/r.sw;
            d.h*=float(r.bottom-r.top)/r.sh;
            s={r.x,r.y,r.w,r.h};
            return sheet;
        }
    }
    return nullptr;
}
