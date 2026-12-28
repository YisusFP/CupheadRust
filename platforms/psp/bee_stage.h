#pragma once
// Rumor Honeybottoms en PSP: carga de sus hojas (pack_bee.py), cuales hay que tener comprimidas en RAM en cada momento
// (sheet_store.h) y cuales conviene descomprimir antes de que salgan. Solo lo incluye gu_world.cpp. El dibujo es el
// mismo de PC, shared/render_bee*.
#include "../../shared/bee_art.h"
#include "../../shared/bee_timing.h"
#include "stage_sheets.h"
bool gu_tight_cache(); // gu_assets.cpp

// Clips que van juntos, de `from` a `to`. Datos y no codigo: el EBOOT comparte memoria con las texturas.
struct BeeClips {bool bg;uint8_t from,to;};
namespace bee_sets {
#define ACTOR(a,b) {false,uint8_t(bee_art::a),uint8_t(bee_art::b)}
#define SET(a,b) {true,uint8_t(bee_bg::a),uint8_t(bee_bg::b)}
static const BeeClips hive[]={SET(PlatformA,PlatformD),SET(LightA,LightB),ACTOR(Trail,Trail)};
static const BeeClips falls[]={SET(FallAMul,FallB)};
static const BeeClips pool[]={SET(HoneyB,HoneyB),SET(HoneyAMul,HoneyAScr)};
static const BeeClips guard[]={ACTOR(GuardMove,GuardLeave),ACTOR(BombIdle,StingerPinkC)};
static const BeeClips grunts[]={ACTOR(Grunt,CaseB)};
static const BeeClips intro[]={ACTOR(IntroLoop,Intro)};
static const BeeClips casting[]={ACTOR(Warning,CastFx),ACTOR(WandTrail,Spark)};
static const BeeClips magic[]={ACTOR(Triangle,Follower)};
static const BeeClips chain[]={ACTOR(ChainBody,Spit)};
static const BeeClips reading[]={ACTOR(Antic,Toss),ACTOR(Cast,Cast)};
static const BeeClips dive[]={ACTOR(Morph,Puff)};
static const BeeClips flying[]={ACTOR(Plane,Blink)};
static const BeeClips shooting[]={ACTOR(ShootL,ShootRBack),ACTOR(Punch,Punch)};
static const BeeClips saws[]={ACTOR(SawStart,SawEndArm)};
static const BeeClips defeat[]={ACTOR(DeathStart,DeathHead)};
static const BeeClips face[]={ACTOR(Portrait,Portrait)};
#undef ACTOR
#undef SET
}

struct BeeStage {
    struct Sheets:SheetList {
        template<int N> void operator+=(const BeeClips (&sets)[N]){
            for(const auto& s:sets)clips(s.bg?scenery():actors(),s.from,s.to);
        }
    };
    static AtlasSheets actors(){return {art.isle2,bee_art::clips,bee_art::first,bee_art::parts};}
    static AtlasSheets scenery(){return {art.isle2_bg,bee_bg::clips,bee_bg::first,bee_bg::parts};}

    // Las tablas de cuadros viven solo durante este nivel.
    void close(){
        table.close();
        bee_art::frames=nullptr;
        bee_bg::frames=nullptr;
    }
    void load(){
        if(const auto* data=table.open("assets/bee.tab",bee_tab::bytes))bee_tab::use(data);
        else{++cache_errors;return;}
        open_stage_bank("assets/bee.lz4");
        static_assert(bee_art::pages<=int(sizeof(art.isle2)/sizeof(*art.isle2)));
        static_assert(bee_bg::pages<=int(sizeof(art.isle2_bg)/sizeof(*art.isle2_bg)));
        group(art.isle2,"bee",0,bee_art::pages);
        group(art.isle2_bg,"bee_bg",0,bee_bg::pages);
        // 512 texeles son 1365.33 unidades (2730.67 las hojas a la mitad) y la cabecera solo guarda enteros.
        for(auto& page:art.isle2)if(page.tex)page.tex->u_scale=page.tex->v_scale=.375f;
        for(int i=0;i<bee_bg::pages;++i)
            if(SDL_Texture* t=art.isle2_bg[i].tex)t->u_scale=t->v_scale=i<bee_bg::half_pages?.375f:.1875f;
    }

    // Antes de levantar el telon, tambien al reintentar.
    void opening(const GameState* state){
        if(!bee_art::frames)return;
        key=moment=-1;
        BeeView v{};
        if(state)bee_view(state,&v);
        store(v,state && state->difficulty,false,true,state?drips_near(*state):0);
        Sheets first;
        row(first,v);
        first.frames(actors(),bee_art::IntroLoop,0,16);
        first+=bee_sets::hive;
        first.frames(scenery(),bee_bg::HoneyAMul,0,12);
        first.frames(scenery(),bee_bg::HoneyAScr,0,12);
        for(int i=0;i<first.count;++i)warm(first.list[i]);
        for(auto page:art.cuphead)warm_page(page);
        for(auto page:art.ui)warm_page(page);
        warm_page(art.explo[0]);
        warm_page(art.hud);
    }
    static void warm(SDL_Texture* t){Sprite s{};s.tex=t;warm_page(s);}

    // La columna y los cuatro panales visibles ahora; las 4 columnas (3 hojas) siempre residentes para evitar lecturas al bajar.
    static void row(Sheets& s,const BeeView& v){
        s.frames(scenery(),bee_bg::HiveBack,0,1);
        s.clips(scenery(),bee_bg::ColumnA,bee_bg::ColumnD);
        for(int g=0;g<int(BEE_HIVE_GROUPS);++g){
            const int hive=v.hive[g]%9;
            s.frames(scenery(),bee_bg::Back1A+hive,0,1);
            s.frames(scenery(),bee_bg::Front1A+hive,0,1);
        }
    }
    static void all_hives(Sheets& s){
        s.clips(scenery(),bee_bg::Back1A,bee_bg::Front4B);
    }

    static bool morphing(const BeeView& v){return v.queen_act==bee_cast::MORPH;}
    // La transformacion no cabe entera: antes del hechizo, hasta que se vuelve avion y despues.
    static int morph_part(const BeeView& v){return !morphing(v)?0:v.queen_t<bee_cast::CAST_AT?0:v.queen_t<bee_cast::MORPH_AT?1:2;}
    // Las goteras salen de la hora (bee_timing.h): un bit por variante que cae ahora o en los proximos 3 s.
    static unsigned drips_near(const GameState& state){
        unsigned kinds=0;
        bee_stage::drips(state.world_time,1.2f,3.f,1e9f,[&](const bee_stage::Drip& d){kinds|=1u<<d.kind;});
        return kinds;
    }
    // Que hojas tener comprimidas en RAM: lo de ahora, lo que sigue y, mientras quepa, lo de despues.
    void store(const BeeView& v,bool airplane,bool lost,bool wait,unsigned drips){
        const bool flight=v.plane_flight!=0;
        const bool guarding=v.guard_step<bee_cast::GUARD_GONE;
        const int act=flight?3:morphing(v)?2:v.phase?1:0;
        unsigned rows=v.mid&3;
        for(int g=0;g<int(BEE_HIVE_GROUPS);++g)rows=rows*11+v.hive[g]%9;
        const int part=morph_part(v);
        if(flight)drips=0; // en el avion no caen
        const int now=int(((rows*64+act*8+(lost?1:0)+(v.dead?2:0)+(guarding?4:0))*4+part)*64+drips);
        if(now==moment)return;
        moment=now;
        using namespace bee_sets;
        Sheets s;
        if(lost)s+=face; // la tarjeta de derrota
        s+=hive;
        row(s,v);
        for(int k=0;k<6;++k)
            if(drips>>k&1)s.clips(scenery(),bee_bg::Drip1AMul+k*3,bee_bg::Drip1B+k*3);
        // Primero lo que se ve ya, luego la miel (siempre en pantalla) y al final lo que viene y panales restantes.
        auto honey_pool=[&]{s+=falls;s+=pool;}; // las cascadas se ven tambien desde el avion
        if(v.dead){
            if(flight)s+=defeat;
            honey_pool();
        }else switch(act){
        case 0:
            if(v.guard_step<bee_cast::LEAVE)s+=intro;
            s+=guard;s+=grunts;honey_pool();s+=casting;s+=magic;all_hives(s);
            break;
        case 1:
            if(guarding)s+=guard;
            s+=grunts;s+=casting;s+=magic;s+=chain;honey_pool();
            if(airplane){s+=reading;s+=dive;}
            all_hives(s);
            break;
        case 2:
            s+=grunts;
            if(part==0){s+=casting;honey_pool();s+=reading;s+=dive;all_hives(s);}
            else if(part==1){s+=reading;honey_pool();s+=dive;s+=flying;all_hives(s);}
            else{s+=dive;s+=flying;honey_pool();s+=shooting;all_hives(s);}
            break;
        case 3:s+=flying;s+=shooting;honey_pool();s+=saws;s+=defeat;all_hives(s);break;
        }
        gu_want_sheets(s.list,s.count,v.dead);
        if(wait)gu_fetch_sheets(true);
    }

    // Despues de dibujar, si sobra tiempo: una hoja por cuadro; page_fill.h la descomprime por franjas.
    void anticipate(const GameState& state,bool spare){
        if(!bee_art::frames)return;
        BeeView v{};
        if(!bee_view(&state,&v))return;
        store(v,state.difficulty!=0,state.hp<=0,false,drips_near(state));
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
        const int now=v.queen_act+v.plane_flight*32+v.guard_step*1024+v.head_clip*8192+(int(state.world_time)<<16);
        if(now!=key){
            key=now;next=0;soon.count=0;
            plan(v,state);
        }
        for(;next<soon.count;++next){
            Sprite page{};
            page.tex=soon.list[next];
            if(gu_sheet_ready(page.tex) && queue_page(page,true)){++next;return;}
        }
    }
    // La miel avanza sola: el siguiente tercio de segundo.
    void honey(const GameState& state){
        const int at=int(state.world_time*24);
        soon.clips(scenery(),bee_bg::FallAMul,bee_bg::FallB); // las cascadas dan la vuelta en 2/3 s
        soon.frames(scenery(),bee_bg::HoneyAMul,at/2,6);
        soon.frames(scenery(),bee_bg::HoneyAScr,at/2,6);
        soon.frames(scenery(),bee_bg::HoneyB,at/2,6);
    }
    void plan(const BeeView& v,const GameState& state){
        using namespace bee_sets;
        // Primero el ataque activo del jefe (si no, miel+goteras copan la cola antes de llegar al jefe).
        if(v.dead){soon+=defeat;honey(state);return;}
        if(state.intro_state!=INTRO_STATE_FIGHT){soon+=intro;soon+=guard;honey(state);return;}
        const int at=v.queen_t*24/60;
        switch(v.queen_act){
        case bee_cast::MORPH:
            if(v.queen_t<bee_cast::CAST_AT){soon+=casting;soon+=reading;}
            else if(v.queen_t<bee_cast::MORPH_AT){soon.frames(actors(),bee_art::Cast,(v.queen_t-bee_cast::CAST_AT)*24/60,24);soon+=dive;}
            else{soon+=dive;soon+=flying;}
            honey(state);
            return;
        case bee_cast::CHAIN:soon+=chain;break;
        case bee_cast::WARNING:soon+=casting;soon+=magic;break;
        default:
            switch(v.plane_flight){
            case bee_cast::AWAY:
                if(v.guard_step<bee_cast::GUARD_GONE){
                    soon.frames(actors(),bee_art::GuardMove+(v.guard_step==bee_cast::ATTACK?2:v.guard_step==bee_cast::TURN),at,12);
                    soon+=guard;
                }
                if(v.queen_act){soon+=casting;soon+=magic;}
                soon+=grunts;
                break;
            case bee_cast::SAW_START: case bee_cast::SAW_MOVE: case bee_cast::SAW_WARN: case bee_cast::SWIPE:
            case bee_cast::SWIPE_HOLD: case bee_cast::SAW_END:soon+=saws;soon+=flying;break;
            default:soon+=flying;soon+=shooting;break;
            }
            break;
        }
        honey(state);
        if(!v.plane_flight){ // la gotera que esta por caer
            bee_stage::drips(state.world_time,1.2f,.7f,1e9f,[&](const bee_stage::Drip& d){
                const int clip=bee_bg::Drip1AMul+d.kind*3;
                for(int layer=0;layer<3;++layer)soon.frames(scenery(),clip+layer,d.t<0?0:int(d.t*24),10);
            });
        }
    }
    int key=-1,moment=-1,next=0;
    StageTable table;
    unsigned frame=0;
    Sheets soon;
};
static BeeStage bee_stage_psp;
