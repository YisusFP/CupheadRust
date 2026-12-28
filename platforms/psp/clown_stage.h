#pragma once
// Beppi en PSP: carga de sus hojas (pack_clown.py) y lo que conviene tener listo en cada fase. Solo lo incluye
// gu_world.cpp. El dibujo es el mismo de PC, shared/render_clown*.
#include "../../shared/atlas_types.h"
#include "clown_sheets.h"
#include "../../shared/clown_timing.h"
#include "stage_sheets.h"

struct ClownStage {
    // Las tablas de cuadros viven solo durante este nivel.
    void close(){
        table.close();
        clown_art::frames=nullptr;
        clown_bg::frames=nullptr;
    }
    void load(){
        if(const auto* data=table.open("assets/clown.tab",clown_tab::bytes))clown_tab::use(data);
        else{++cache_errors;return;}
        open_stage_bank("assets/clown.lz4");
        static_assert(clown_art::pages<=int(sizeof(art.isle2)/sizeof(*art.isle2)));
        static_assert(clown_bg::pages<=int(sizeof(art.isle2_bg)/sizeof(*art.isle2_bg)));
        group(art.isle2,"clown",0,clown_art::pages);
        group(art.isle2_bg,"clown_bg",clown_bg::pages,clown_bg::pages);
        for(auto& page:art.isle2)exact(page);
        for(auto& page:art.isle2_bg)exact(page);
    }
    // 512 texeles son 1365.33 unidades y la cabecera solo guarda enteros.
    static void exact(Sprite& page){
        if(!page.tex)return;
        if(page.tex->w==1365)page.tex->u_scale=.375f;
        if(page.tex->h==1365)page.tex->v_scale=.375f;
    }
    // Lo que se ve al abrir el telon, tambien al reintentar.
    void opening(){
        if(!clown_art::frames)return;
        for(int k=0;k<clown_bg::pages;++k)warm_page(art.isle2_bg[k]);
        for(auto page:art.cuphead)warm_page(page);
        for(auto page:art.ui)warm_page(page);
        warm_page(art.explo[0]);
        warm_page(art.hud);
        for(int id:{clown_art::Intro,clown_art::Smile,clown_art::Sheen,clown_art::Ready,clown_art::Drive,clown_art::Reverse})
            warm_clip(id);
    }
    // Despues de dibujar, si sobra tiempo. Una pasada por fase: primero lo que va a salir en ella y, desde que
    // Beppi cae derrotado, lo que abre la siguiente. Una hoja por cuadro; page_fill.h la descomprime por franjas.
    void anticipate(const GameState& s){
        if(!clown_art::frames)return;
        using namespace clown_art;
        static const uint8_t car[]={Drive,Reverse,Wind,Hold,FinalHold,Launch,Rush,Brake,Dust,Duck,Bill,Spin,PinkDuck,PinkBill,PinkSpin,Bulb,FlashDuck,BulbBurst,Crash,Wreck};
        static const uint8_t rising[]={Deflated,Extend,Inflate,Rise,TankBase,TankTop,TankL,TankR,Bottom,Pipes,Body,Head};
        static const uint8_t balloon[]={Body,Head,Bottom,Pipes,PuffA,PuffB,PuffC,TankPuff,DogIntro,PinkIntro,Dog,PinkDog,DogPop,PinkPop,Engine,Cart,Blue,Wheels,Dummy,DummyRear,Chair,Pop};
        static const uint8_t mount[]={Horse,Leg,Rider,Muzzle,Spit,SpitLoop,Gold,SprayA,SprayB};
        static const uint8_t horse[]={Leg,Rider,Green,GreenMuzzle,GreenSpit,GreenLoop,Emerald,Pink,GoldTop,GoldDown,GoldBurst,ShoePuff,Lower,Fall,Tears,LoseHorse,LoseGreen,DropLower,Drop,DropHorse,DropGreen};
        static const uint8_t umbrella[]={Rising,Base,Top,Face,Open,OpenBack};
        static const uint8_t swing[]={Canopy,Back,Face,Rod,Seat,FaceStart,BrowStart,Attack,AttackBrow,Tongue,RollStart,RollGround,Roll,RollEnd,Penguin,Clap,Spark,Ball,BallShoot,BallFx,PenguinPop,FaceEnd,BrowEnd,Death,CanopyDead,BackDead};
        struct List {const uint8_t* clip; int count;};
#define CLOWN_LIST(a) {a,int(sizeof a)}
        static const List lists[]={CLOWN_LIST(car),CLOWN_LIST(rising),CLOWN_LIST(balloon),CLOWN_LIST(mount),
                                   CLOWN_LIST(horse),CLOWN_LIST(umbrella),CLOWN_LIST(swing)};
#undef CLOWN_LIST
        ClownView v;
        if(s.intro_state!=INTRO_STATE_FIGHT || !clown_view(&s,&v))return;
        const int now=v.stage>=beppi::SWING?6:v.stage*2+(v.transition>0);
        if(now!=list){list=now;next=frame=0;}
        for(const auto& l=lists[list];next<l.count;++next,frame=0){
            const auto& clip=clips[l.clip[next]];
            while(frame<clip.count)
                if(queue_page(art.isle2[frames[clip.start+frame++].page],true))return;
        }
    }
    int list=-1,next=0,frame=0;
    StageTable table;
    static void warm_clip(int id){
        const auto& clip=clown_art::clips[id];
        for(int k=0;k<clip.count;++k)warm_page(art.isle2[clown_art::frames[clip.start+k].page]);
    }
};
static ClownStage clown_stage;
