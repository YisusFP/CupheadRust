#pragma once
namespace {
struct MenuTile { short path,sx,sy,sw,sh,left,top,right,bottom,page,x,y,w,h; };
#include "menu_tiles.h"
#include "iris_tiles.h"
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
        // Las primeras van a la resolucion de la consola. READY y RUN & GUN son las de siempre: los niveles las llevan en sus bancos.
        if(i<menu_native)snprintf(t.path,sizeof t.path,"assets/ui_detail/%s%d.gu",menu_prefix,i);
        else snprintf(t.path,sizeof t.path,"assets/ui_detail/%s%d.gu",menu_old_prefix,i-menu_native+menu_old);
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
    if(hdBank.find(menuSheets[0].path))state=1;
    else{
        FILE* file=fopen(menuSheets[0].path,"rb");
        state=file?1:-1;
        if(file)fclose(file);
    }
    return state>0;
}
}
unsigned char menu_group(const char* path){
    for(unsigned i=0;i<sizeof(ui_paths)/sizeof(*ui_paths);++i)
        if(!strcmp(path,ui_paths[i]))return i+1;
    return 0;
}
// El archivo con todo el titulo y sus menus (pack_menu_native.py) queda abierto mientras dura la escena; cache_reset lo
// cierra. Abrir cada hoja suelta costaba ~70 ms de tarjeta (~140 a 99 MHz) y eran 31, varias al pulsar un boton.
void menu_prepare(){
    hdBank.open("assets/menu_ui.bnd",halfBytes);
    if(!hdBank.count)boot_log("menu_ui.bnd: falta, hojas sueltas");
    menu_ready();
}
// El circulo negro del titulo a 480x272. La hoja solo guarda el borde; lo liso va sin textura.
static const char* const irisPath="assets/ui_detail/iris_nat.gu";
bool iris_native(){
    static int state=0;
    if(!state){
        if(hdBank.find(irisPath))state=1;
        else{FILE* f=fopen(irisPath,"rb");state=f?1:-1;if(f)fclose(f);}
    }
    return state>0;
}
void draw_iris(SDL_Renderer*,const Sprite*,float,bool);
void draw_iris_psp(SDL_Renderer* r,const Sprite* pages,float progress,bool opening){
    if(!iris_native()){draw_iris(r,pages,progress,opening);return;}
    const float p=std::max(0.f,std::min(1.f,progress));
    const int count=UI_ANIMS[UI_ANIM_IRIS].count; // Mismas cuentas que draw_iris (render_ui.cpp).
    int k=opening?int(p*float(count-1)+.001f):count-2-int(p*float(count-1)-.001f);
    k=std::max(0,k);
    if(k>=count-1)return; // El ultimo cuadro esta vacio.
    const Sprite sheet=load_sprite(r,irisPath,SDL_BLENDMODE_BLEND);
    constexpr float w=16*1280/480.f,h=16*720/272.f;
    SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);
    for(int i=iris_start[k];i<iris_start[k+1];++i){
        const auto& q=iris_runs[i];
        const SDL_FRect d={q.column*w,q.row*h,q.count*w,h};
        if(q.tile<0){
            SDL_SetRenderDrawColor(r,0,0,0,Uint8(-1-q.tile));
            SDL_RenderFillRectF(r,&d);
        }else if(sheet.tex){
            const SDL_Rect s={q.tile%32*16,q.tile/32*16,q.count*16,16};
            SDL_RenderCopyF(r,sheet.tex,&s,&d);
        }
    }
}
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
// Al volver al titulo no hay logo detras del que leer: todas las hojas, bajo la pantalla de carga.
bool menu_warm(){
    if(!menu_ready())return false;
    for(int i=0;i<menu_native;++i)warm_page({&menuSheets[i],512,512});
    return true;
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
            if(r.page<menu_native){
                // A su tamano, cada texel en su pixel: medio pixel de desfase ya emborrona las letras.
                constexpr float px=480.f/1280.f,py=272.f/720.f;
                if(fabsf(d.w*px-r.w)<.75f && fabsf(d.h*py-r.h)<.75f)
                    d={roundf(d.x*px)/px,roundf(d.y*py)/py,r.w/px,r.h/py};
            }
            return sheet;
        }
    }
    return nullptr;
}
