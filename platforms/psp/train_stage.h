#pragma once
// Phantom Express en PSP: carga de sus hojas (pack_train.py), cuales hay que tener comprimidas en RAM en cada momento
// (sheet_store.h) y cuales conviene descomprimir antes de que salgan. Solo lo incluye gu_world.cpp. El dibujo es el
// mismo de PC, shared/render_train*.
#include "../../shared/train_art.h"
#include "stage_sheets.h"

// Clips que van juntos, de `from` a `to`. Datos y no codigo: el EBOOT comparte memoria con las texturas.
struct TrainClips {uint8_t from,to;};
// En ese estado de una pieza (`PieceKind` de core/src/levels/train/view.rs) se ve `clip` ya, o saldra despues.
struct TrainCue {uint8_t kind,state,clip,later;};
namespace train_sets {
#define SET(a,b) {uint8_t(train_art::a),uint8_t(train_art::b)}
#define ONE(a) SET(a,a)
static const TrainClips always[]={SET(CartTop,BrickDie)};
static const TrainClips cars[]={SET(Car,CarShadow),ONE(CabooseWheels),SET(RiderAA,RiderCB),SET(PlateFront,SignB)};
static const TrainClips caboose[]={ONE(Caboose),ONE(CabooseWindows),ONE(CabooseShadow)};
static const TrainClips broken[]={SET(CarBrokenA,CarBrokenBBack)};
static const TrainClips burst[]={SET(ExplodeA,ExplodeB)};
static const TrainClips specter_in[]={ONE(SpecterIntro)};
static const TrainClips specter[]={SET(SpecterIdle,SpecterAttackEnd),SET(Eye,EyeBounce)};
static const TrainClips specter_out[]={ONE(SpecterDeath),SET(Eye,EyeBounce)};
static const TrainClips skeleton[]={SET(HeadIntro,HeadOut),SET(HandIdle,HandOutTop),SET(SlapFx,SlapFxBack)};
static const TrainClips skeleton_out[]={SET(HeadDeath,HeadDeathLoop),ONE(HandDeath)};
static const TrainClips cannons[]={SET(CarCannons,CarCannonsBack),SET(CannonL,SkullDie)};
static const TrainClips ghouls[]={SET(GhoulIntro,GhoulHeadTop),SET(ZapStart,BurstB)};
static const TrainClips ghouls_out[]={SET(GhoulDieNeck,GhoulDieHead)};
static const TrainClips locomotive[]={SET(CarEngine,CarEngineShadow),SET(CarEngineRage,CarEngineSteam)};
static const TrainClips engine[]={SET(RunDustA,RunDustC),SET(Run,TailOffAttack),SET(DoorOpening,BombRoll)};
static const TrainClips defeat[]={SET(Die,DieBack)};
#undef ONE
#undef SET
enum : uint8_t { SPECTER=1, SKULL=5, HAND, GHOUL, HEART=11 };
#define NOW(k,s,c) {k,s,uint8_t(train_art::c),0}
#define NEXT(k,s,c) {k,s,uint8_t(train_art::c),1}
static const TrainCue cues[]={
    NOW(SPECTER,0,SpecterIntro),NEXT(SPECTER,0,SpecterIdle),
    NOW(SPECTER,1,SpecterIdle),NEXT(SPECTER,1,SpecterAttackStart),NEXT(SPECTER,1,SpecterAttack),
    NOW(SPECTER,2,SpecterAttackStart),NEXT(SPECTER,2,SpecterAttack),
    NOW(SPECTER,3,SpecterAttack),NEXT(SPECTER,3,SpecterAttackEnd),NEXT(SPECTER,3,SpecterIdle),
    NOW(SPECTER,4,SpecterAttackEnd),NEXT(SPECTER,4,SpecterIdle),
    NOW(SPECTER,5,SpecterDeath),
    NOW(SKULL,1,HeadIntro),NOW(SKULL,1,HeadIntroTop),NEXT(SKULL,1,HeadIdle),NEXT(SKULL,1,HeadIdleTop),
    NOW(SKULL,2,HeadIdle),NOW(SKULL,2,HeadIdleTop),NEXT(SKULL,2,HeadOut),
    NOW(SKULL,3,HeadOut),NEXT(SKULL,3,HeadIntro),NEXT(SKULL,3,HeadIntroTop),
    NOW(SKULL,4,HeadDeath),NEXT(SKULL,4,HeadDeathLoop),
    NOW(HAND,1,HandIntro),NEXT(HAND,1,HandIdle),NEXT(HAND,1,HandSlap),NEXT(HAND,1,HandSlapTop),
    NEXT(HAND,2,HandSlap),NEXT(HAND,2,HandSlapTop),NEXT(HAND,2,SlapFx),NEXT(HAND,2,SlapFxBack),NEXT(HAND,2,HandHold),
    NEXT(HAND,2,HandHoldTop),NEXT(HAND,2,HandOut),NEXT(HAND,2,HandOutTop),
    NOW(HAND,3,HandOut),NOW(HAND,3,HandOutTop),NEXT(HAND,3,HandIntro),
    NOW(HAND,4,HandDeath),
    NOW(GHOUL,0,GhoulIntro),NEXT(GHOUL,0,GhoulIdle),NEXT(GHOUL,0,GhoulIdleTop),
    NOW(GHOUL,1,GhoulIdle),NOW(GHOUL,1,GhoulIdleTop),NEXT(GHOUL,1,GhoulStart),NEXT(GHOUL,1,GhoulStartTop),
    NOW(GHOUL,2,GhoulStart),NOW(GHOUL,2,GhoulStartTop),NEXT(GHOUL,2,GhoulCharge),NEXT(GHOUL,2,GhoulRelease),
    NOW(GHOUL,3,GhoulCharge),NEXT(GHOUL,3,GhoulRelease),NEXT(GHOUL,3,GhoulNeck),NEXT(GHOUL,3,GhoulHead),
    NEXT(GHOUL,3,GhoulHeadTop),NEXT(GHOUL,3,ZapStart),NEXT(GHOUL,3,SineStart),NEXT(GHOUL,3,BoltDustStart),
    NEXT(GHOUL,4,GhoulNeck),NEXT(GHOUL,4,GhoulHead),NEXT(GHOUL,4,GhoulHeadTop),NEXT(GHOUL,4,ZapStart),
    NEXT(GHOUL,4,SineStart),NEXT(GHOUL,4,BoltDustStart),
    NOW(GHOUL,5,GhoulNeck),NOW(GHOUL,5,GhoulHead),NOW(GHOUL,5,GhoulHeadTop),NOW(GHOUL,5,ZapLoop),NOW(GHOUL,5,SineLoop),
    NOW(GHOUL,5,BoltDustLoop),NEXT(GHOUL,5,BoltFlame),NEXT(GHOUL,5,BoltSpark),NEXT(GHOUL,5,BurstA),NEXT(GHOUL,5,BurstB),
    NEXT(GHOUL,5,ZapEnd),NEXT(GHOUL,5,SineEnd),NEXT(GHOUL,5,BoltDustEnd),NEXT(GHOUL,5,GhoulEnd),NEXT(GHOUL,5,GhoulEndTop),
    NOW(GHOUL,6,GhoulEnd),NOW(GHOUL,6,GhoulEndTop),NOW(GHOUL,6,BoltDustEnd),NEXT(GHOUL,6,GhoulIdle),
    NOW(GHOUL,7,GhoulDieNeck),NOW(GHOUL,7,GhoulDieHead),
};
#undef NOW
#undef NEXT
}

struct TrainStage {
    struct Sheets:SheetList {
        template<int N> void operator+=(const TrainClips (&sets)[N]){for(const auto& s:sets)clips(actors(),s.from,s.to);}
        void scenery(){for(int i=0;i<train_bg::pages;++i)add(art.isle2_bg[i]);}
        // Los cuadros de `clip` desde el segundo `t`.
        void ahead(int clip,float t,int n=12){frames(actors(),clip,int(std::max(0.f,t)*train_art::clips[clip].fps),n);}
        void several(int from,int to,float t,int n=12){for(;from<=to;++from)ahead(from,t,n);}
    };
    static AtlasSheets actors(){return {art.isle2,train_art::clips,train_art::first,train_art::parts};}

    // Las tablas de cuadros viven solo durante este nivel.
    void close(){
        table.close();
        train_art::frames=nullptr;
    }
    void load(){
        if(const auto* data=table.open("assets/train.tab",train_tab::bytes))train_tab::use(data);
        else{++cache_errors;return;}
        open_stage_bank("assets/train.lz4");
        static_assert(train_art::pages<=int(sizeof(art.isle2)/sizeof(*art.isle2)));
        static_assert(train_bg::pages<=int(sizeof(art.isle2_bg)/sizeof(*art.isle2_bg)));
        group(art.isle2,"train",0,train_art::pages);
        group(art.isle2_bg,"train_bg",0,train_bg::pages);
        // 512 texeles son 1365.33 unidades (2730.67 en las suaves) y la cabecera solo guarda enteros.
        for(int i=0;i<train_art::pages;++i)scale(art.isle2[i],.375f);
        for(int i=0;i<train_bg::pages;++i)scale(art.isle2_bg[i],i<train_bg::half_pages?.375f:.1875f);
    }
    static void scale(Sprite& page,float k){if(page.tex)page.tex->u_scale=page.tex->v_scale=k;}

    // Antes de levantar el telon, tambien al reintentar.
    void opening(const GameState* state){
        if(!train_art::frames)return;
        key=moment=-1;
        view={};
        if(state)train_view(state,&view);
        store(view,true,false,true);
        Sheets first;
        first.scenery();
        first+=train_sets::always;
        first+=train_sets::cars;
        first+=train_sets::caboose;
        first.ahead(train_art::SpecterIntro,0,10);
        // Lo ultimo en entrar es lo que seguro queda: el paisaje y el tren se ven desde el primer cuadro.
        warm_page(art.explo[0]);
        for(auto page:art.ui)warm_page(page);
        for(auto page:art.cuphead)warm_page(page);
        warm_page(art.hud);
        for(int i=first.count;i--;){Sprite s{};s.tex=first.list[i];warm_page(s);}
    }

    // Que hojas tener comprimidas en RAM: lo de ahora, lo que sigue y, mientras quepa, lo de despues.
    void store(const TrainView& v,bool intro,bool lost,bool wait){
        const bool late=v.between && v.between_t>4; // lo que dejo la fase ya salio de la pantalla
        const int now=v.stage|v.between<<2|late<<3|intro<<4|lost<<5|v.dead<<6;
        if(now==moment)return;
        moment=now;
        using namespace train_sets;
        Sheets s;
        s+=always; // trae tambien las caras de la tarjeta de derrota
        s.scenery();
        if(v.stage<3)s+=cars;
        if(v.stage && v.stage<3)s+=broken;
        switch(v.stage){
        case 0:
            if(!late){
                s+=caboose;
                if(intro)s+=specter_in;
                if(!v.between)s+=specter;
                s+=specter_out;
            }
            s+=broken;s+=burst;
            [[fallthrough]];
        case 1:
            if(!(v.stage && late)){
                if(!(v.stage && v.between))s+=skeleton;
                if(v.stage==1 && !v.between)s+=burst;
                s+=skeleton_out;
            }
            s+=cannons;s+=burst;
            [[fallthrough]];
        case 2:
            if(!(v.stage==2 && late)){
                if(!(v.stage==2 && v.between))s+=ghouls;
                s+=ghouls_out;
            }
            s+=locomotive;
            [[fallthrough]];
        default:
            if(v.dead){s+=defeat;s+=engine;}else{s+=engine;s+=defeat;}
        }
        gu_want_sheets(s.list,s.count,v.dead);
        if(wait)gu_fetch_sheets(true);
    }

    // Despues de dibujar, si sobra tiempo: una hoja por cuadro; page_fill.h la descomprime por franjas.
    void anticipate(const GameState& state,bool spare){
        if(!train_art::frames || !train_view(&state,&view))return;
        store(view,state.intro_state!=INTRO_STATE_FIGHT || view.clock<3,state.hp<=0,false);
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
        const int now=int((view.clock+state.intro_timer+state.win_timer)*8)*8+view.stage*2+view.between;
        if(now!=key){
            key=now;next=0;soon.count=0;
            plan(view);
        }
        for(;next<soon.count;++next){
            Sprite page{};
            page.tex=soon.list[next];
            if(gu_sheet_ready(page.tex) && queue_page(page,true)){++next;return;}
        }
    }

    // Lo que se vera en el proximo medio segundo, primero lo mas cercano.
    void plan(const TrainView& v){
        using namespace train_art;
        for(int later=0;later<2;++later)
            for(int i=0;i<v.n_pieces;++i){
                const TrainPiece& p=v.pieces[i];
                for(const auto& c:train_sets::cues)
                    if(c.kind==p.kind && c.state==p.state && c.later==later)soon.ahead(c.clip,later?0:p.t,later?7:14);
                if(!later && p.kind==train_sets::HAND && p.vx>=0 && p.state!=4){
                    soon.several(HandSlap,HandSlapTop,p.vx,14);
                    soon.several(SlapFx,SlapFxBack,p.vx-.54f,10);
                }
                if(!later && p.kind==train_sets::HEART && !v.dead)running(v,p);
            }
        soon+=train_sets::always;
        soon.scenery();
        if(v.stage<3)soon+=train_sets::cars;
        if(v.stage && v.stage<3)soon+=train_sets::broken;
        if(v.stage==0)soon.several(Eye,EyeBounce,0);
        if(v.stage==2)soon+=train_sets::cannons;
        // El K.O. de cada jefe entra de golpe
        const bool weak=left(v)<40;
        if(weak)soon.add(art.explo[0]);
        if(v.between)coming(v);
        else if(v.stage==0){if(weak)soon.ahead(SpecterDeath,0);}
        else if(v.stage==1){if(weak){soon.ahead(HeadDeath,0);soon.ahead(HandDeath,0);}}
        else if(v.stage==2)soon.several(GhoulDieNeck,GhoulDieHead,0,5);
        else if(weak){soon.several(Die,DieBack,0);for(int k:{1,2,3})soon.add(art.ui[k]);} // con su letrero
    }
    // Lo que le queda al jefe de la fase (`life` de core/src/levels/train/props.rs, sumada fase a fase).
    static float left(const TrainView& v){
        static const short until[2][4]={{400,720,1080,1310},{425,750,1150,1350}};
        return until[v.difficulty>0][v.stage&3]-(v.max_hp-v.hp);
    }
    // El tren corre: el jefe de la fase que viene.
    void coming(const TrainView& v){
        using namespace train_art;
        if(v.stage==0 && v.between_t>4){soon+=train_sets::broken;soon.several(ExplodeA,ExplodeB,0,16);soon.several(HeadIntro,HeadIntroTop,0);soon.ahead(HandIntro,0);}
        if(v.stage==1 && v.between_t>4){soon+=train_sets::cannons;soon.several(ExplodeA,ExplodeB,0,16);soon.ahead(GhoulIntro,0);}
        if(v.stage==2){
            if(v.between_t<7)soon+=train_sets::locomotive;
            if(v.between_t>6){soon.several(Run,Run,0,16);soon.ahead(RunBack,0,16);soon.ahead(RunCover,0,16);soon.ahead(TailOff,0,16);soon.ahead(DoorClosed,0,16);}
        }
    }
    // La locomotora: `run` es un bucle corto y se ve entero; el ataque avisa con `attack_t`.
    void running(const TrainView& v,const TrainPiece& heart){
        using namespace train_art;
        const bool attack=v.attack_t>=0;
        if(attack || v.attack_t>-.8f){
            const float t=attack?v.attack_t:0;
            for(int clip:{RunAttack,RunBackAttack,RunCoverAttack,TailOffAttack})soon.ahead(clip,t,16);
            soon.several(NoseSmoke,NoseSmoke,t);soon.several(Bomb,BombRoll,0);
        }
        for(int clip:{Run,RunBack,RunCover,TailOff})soon.ahead(clip,attack?0:heart.t,16);
        switch(heart.state){
        case 0:soon.ahead(DoorClosed,heart.t,16);soon.ahead(DoorOpening,0,16);soon.ahead(TailOn,heart.t,16);break;
        case 1:soon.ahead(DoorOpening,heart.vx,16);soon.ahead(DoorOpen,0,16);soon.ahead(FireSmall,0,16);soon.ahead(FireLarge,0,16);break;
        case 2:soon.ahead(DoorOpen,heart.t,16);soon.ahead(FireSmall,0,16);soon.ahead(FireLarge,0,16);soon.ahead(DoorClosing,0,8);break;
        default:soon.ahead(DoorClosing,heart.vx,16);soon.ahead(DoorClosed,0,16);
        }
        soon.several(RunDustA,RunDustC,0);
        soon.several(FireSpawn,FireTrailB,0,18);
    }

    StageTable table;
    int key=-1,moment=-1,next=0;
    unsigned frame=0;
    TrainView view;
    Sheets soon;
};
static TrainStage train_stage;
