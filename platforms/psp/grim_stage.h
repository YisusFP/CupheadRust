#pragma once
// Grim Matchstick en PSP: carga de sus hojas (pack_grim.py), cuales hay que tener comprimidas en RAM en cada momento
// (sheet_store.h) y cuales conviene descomprimir antes de que salgan. Solo lo incluye gu_world.cpp. El dibujo es el
// mismo de PC, shared/render_grim*.
#include "../../shared/grim_art.h"
#include "stage_sheets.h"
const GrimView& grim_drawn(); // render_grim.cpp
int grim_next_bolt();
bool gu_tight_cache(); // gu_assets.cpp

// Clips que van juntos, de `from` a `to`. Datos y no codigo: el EBOOT comparte memoria con las texturas.
struct GrimClips {bool bg;uint8_t from,to;};
namespace grim_sets {
#define ACTOR(a,b) {false,uint8_t(grim_art::a),uint8_t(grim_art::b)}
#define SET(a,b) {true,uint8_t(grim_bg::a),uint8_t(grim_bg::b)}
static const GrimClips day[]={ACTOR(CloudAUp,CloudCDownTop),SET(SkyA,Near1B)};
static const GrimClips night[]={ACTOR(CloudAUp,CloudCDownTop),SET(NightSkyA,NightSkyB),SET(NightFar4A,NightFar4B),
    SET(NightFar5A,NightFar5B),SET(NightNear3A,NightNear3B),SET(NightNear2A,NightNear2B),SET(NightNear1A,NightNear1B)};
static const GrimClips rain[]={SET(RainBack,RainNear)};
static const GrimClips bolts[]={SET(BoltA,BoltJ)};
static const GrimClips spire[]={SET(SpireA,SpireD)};
static const GrimClips intro[]={ACTOR(Intro,Intro)};
static const GrimClips rest[]={ACTOR(Idle,Idle),ACTOR(Tail,Tail)};
static const GrimClips peashot[]={ACTOR(PeashotIn,PeashotOut),ACTOR(Zinger,EyeSmokeB),ACTOR(Ring,PinkRing)};
static const GrimClips meteor[]={ACTOR(MeteorStart,MeteorOut),ACTOR(Meteor,MeteorSmoke)};
static const GrimClips arrival[]={ACTOR(Dash,Dash),ACTOR(SideFly,SideLand),ACTOR(LandTop,LandTop)};
static const GrimClips march[]={ACTOR(SideMain,SideMain),ACTOR(MainTop,MainTop),ACTOR(TongueIn,JumpLoop)};
static const GrimClips burn[]={ACTOR(SideBurn,SideBurn),ACTOR(BurnTop,BurnBack)};
static const GrimClips grow[]={SET(Grow,Grow)};
static const GrimClips hydra[]={ACTOR(Heads,Heads),ACTOR(HeadTop,HeadLow),ACTOR(Body,Body)};
static const GrimClips orb[]={ACTOR(Spittle,Spark)};
static const GrimClips shots[]={ACTOR(LowShotUp,TopShotDown)};
static const GrimClips torch[]={ACTOR(WarnOneIn,FlameEnd)};
static const GrimClips defeat[]={ACTOR(HeadsBurn,HeadsBurn)};
static const GrimClips face[]={SET(Portrait,Portrait)};
#undef ACTOR
#undef SET
}

struct GrimStage {
    struct Sheets:SheetList {
        template<int N> void operator+=(const GrimClips (&sets)[N]){
            for(const auto& s:sets)clips(s.bg?scenery():actors(),s.from,s.to);
        }
    };
    static AtlasSheets actors(){return {art.isle2,grim_art::clips,grim_art::first,grim_art::parts};}
    static AtlasSheets scenery(){return {art.isle2_bg,grim_bg::clips,grim_bg::first,grim_bg::parts};}

    // Las tablas de cuadros viven solo durante este nivel.
    void close(){
        table.close();
        grim_art::frames=nullptr;
        grim_bg::frames=nullptr;
    }
    void load(){
        if(const auto* data=table.open("assets/grim.tab",grim_tab::bytes))grim_tab::use(data);
        else{++cache_errors;return;}
        open_stage_bank("assets/grim.lz4");
        static_assert(grim_art::pages<=int(sizeof(art.isle2)/sizeof(*art.isle2)));
        static_assert(grim_bg::pages<=int(sizeof(art.isle2_bg)/sizeof(*art.isle2_bg)));
        group(art.isle2,"grim",0,grim_art::pages);
        group(art.isle2_bg,"grim_bg",0,grim_bg::pages);
        // 512 texeles son 1365.33 unidades y la cabecera solo guarda enteros.
        for(auto& page:art.isle2)if(page.tex)page.tex->u_scale=page.tex->v_scale=.375f;
        for(auto& page:art.isle2_bg)if(page.tex)page.tex->u_scale=page.tex->v_scale=.375f;
    }

    static bool nearly(const GrimView& v){return v.hp<.12f*v.max_hp;}
    // Antes de levantar el telon, tambien al reintentar.
    void opening(const GameState* state){
        if(!grim_art::frames)return;
        key=moment=-1;
        GrimView v{};
        v.storm=-1;
        if(state)grim_view(state,&v);
        store(v,false,true);
        Sheets first;
        tower(first,v,8);
        first.frames(actors(),grim_art::Intro,0,12);
        first+=grim_sets::day;
        for(int i=0;i<first.count;++i)warm(first.list[i]);
        for(auto page:art.cuphead)warm_page(page);
        for(auto page:art.ui)warm_page(page);
        warm_page(art.explo[0]);
        warm_page(art.hud);
    }
    static void warm(SDL_Texture* t){Sprite s{};s.tex=t;warm_page(s);}

    // La torre gira al reves: sus `n` cuadros siguientes (render_grim.cpp, Scenery::spire).
    static int tower_frame(const GrimView& v){
        const int n=180-int(fmodf(v.scroll*8.4f,180.f));
        return n>179?179:n;
    }
    static void tower(Sheets& s,const GrimView& v,int n){
        for(int k=0;k<n;k+=4)
            for(int band=grim_bg::SpireA;band<=grim_bg::SpireD;++band)s.frames(scenery(),band,tower_frame(v)-k-3,4);
    }

    // Que hojas tener comprimidas en RAM: lo de ahora, lo que sigue y, mientras quepa, lo de despues.
    void store(const GrimView& v,bool lost,bool wait){
        const bool simple=v.difficulty==0,fading=v.storm>=0 && v.storm<6.2f;
        const int act=v.stage==0?v.clip==GRIM_INTRO?0:1:v.clip==GRIM_GROW?4:v.clip==GRIM_SIDE_BURN?3:v.stage==1?2:5;
        // Desde el desfile no cabe la torre entera: los siete segundos que vienen, y cada tres otro trozo.
        const int turn=act<2?0:tower_frame(v)/30;
        const int grown=act==4?int(v.clip_t*24):0; // lo ya visto de las cabezas que nacen deja su sitio
        const bool last=nearly(v);
        const int now=grown/12*10000+turn*1000+last*500+(lost?200:v.dead?100:act*2+fading);
        if(now==moment)return;
        moment=now;
        using namespace grim_sets;
        Sheets s;
        if(lost)s+=face; // la tarjeta de derrota
        if(v.storm<0 || fading)s+=day;
        if(v.storm>=0)s+=night;
        if(act<2)s+=spire;else tower(s,v,64);
        if(v.storm>=0){s+=rain;s+=bolts;}
        if(v.dead){
            if(simple)s+=burn;else s+=defeat;
        }else switch(act){
        case 0:s+=intro;[[fallthrough]];
        case 1:s+=rest;s+=peashot;s+=meteor;s+=arrival;s+=march;s+=burn;break;
        case 2:s+=march;s+=arrival;s+=burn;break;
        case 3:s+=burn;s+=march;break;
        case 4:s.frames(scenery(),grim_bg::Grow,grown,grim_bg::clips[grim_bg::Grow].count-grown);s+=hydra;s+=orb;s+=shots;s+=torch;break;
        case 5:s+=hydra;if(last)s+=defeat;s+=orb;s+=shots;s+=torch;s+=defeat;break;
        }
        if(!v.dead && act<4 && act>1 && !simple){s+=night;s+=rain;s+=grow;s+=hydra;}
        gu_want_sheets(s.list,s.count,v.dead);
        if(wait)gu_fetch_sheets(true);
    }

    // Despues de dibujar, si sobra tiempo: una hoja por cuadro; page_fill.h la descomprime por franjas.
    void anticipate(const GameState& state,bool spare){
        if(!grim_art::frames)return;
        const GrimView& v=grim_drawn();
        store(v,state.hp<=0,false);
        gu_fetch_sheets(false);
        if(state.hp<=0)return;
        // Lo preparado espera su turno: que no lo desaloje quien llegue despues.
        extern void live_touch(Sprite);
        if(++frame%8==0)for(int i=soon.count;i--;){
            Sprite page{};
            page.tex=soon.list[i];
            live_touch(page);
        }
        if(!spare)return;
        const int now=v.dead*8192+v.stage*2048+v.clip*64+(nearly(v) || (v.stage==1 && v.hp<.42f*v.max_hp))*32+tower_frame(v)/6+grim_next_bolt()*16384+(v.torch?1<<22:0)+(v.shot<<23);
        if(now!=key){
            key=now;next=0;soon.count=0;
            plan(v);
        }
        for(;next<soon.count;++next){
            Sprite page{};
            page.tex=soon.list[next];
            if(gu_sheet_ready(page.tex) && queue_page(page,true)){++next;return;}
        }
    }
    void plan(const GrimView& v){
        using namespace grim_sets;
        tower(soon,v,12);
        const int at=int(v.clip_t*24);
        if(v.dead){
            if(v.difficulty)soon+=defeat;else soon+=burn;
            return;
        }
        switch(v.clip){
        case GRIM_INTRO:soon.frames(actors(),grim_art::Intro,at,50-at>16?16:50-at);soon+=rest;return;
        case GRIM_SIDE_FLY: case GRIM_SIDE_LAND:soon+=arrival;soon+=march;return;
        case GRIM_SIDE_MAIN:
            soon+=march;
            // Al caer se estrenan a la vez el fuego, la tormenta y las cabezas que nacen.
            if(v.hp<.42f*v.max_hp || !v.difficulty){
                soon+=burn;
                if(v.difficulty){soon+=night;soon+=rain;soon.frames(scenery(),grim_bg::Grow,0,8);}
            }
            return;
        case GRIM_SIDE_BURN:
            soon+=burn;
            if(v.difficulty){soon+=night;soon+=rain;soon.frames(scenery(),grim_bg::Grow,0,20);}
            return;
        case GRIM_GROW:
            soon.frames(scenery(),grim_bg::Grow,at,24);
            soon+=night;soon+=rain;
            soon.frames(scenery(),grim_next_bolt(),0,24);
            if(at>12)soon+=hydra;
            return;
        case GRIM_HEADS:
            soon+=hydra;soon+=rain;soon+=night;
            soon.frames(scenery(),grim_next_bolt(),0,24);
            if(nearly(v))soon+=defeat;
            // El soplete avisa 1.7 s antes: hasta entonces no ocupa sitio.
            if(v.torch || v.flame)soon+=torch;else soon.frames(actors(),grim_art::WarnOneIn,0,41);
            if(v.shot)soon.frames(actors(),grim_art::LowShotUp+v.shot-1,0,14);
            soon+=orb;
            if(!gu_tight_cache())soon+=shots;
            return;
        default:
            soon+=rest;
            if(v.stage==0){soon+=peashot;soon+=meteor;}
        }
    }
    int key=-1,moment=-1,next=0;
    StageTable table;
    unsigned frame=0;
    Sheets soon;
};
static GrimStage grim_stage;
