#pragma once
// Mr. Wheezy en PSP. Sus hojas caben todas en RAM (2,3 MB comprimidas), pero no a la vez en la cache: `plan` dice cuales se
// veran en el proximo medio segundo. Solo lo incluye gu_world.cpp. El dibujo es el de PC, shared/render_dice_cigar.cpp.
#include "../../shared/dice_cigar_art.h"
#include "stage_sheets.h"

struct DiceCigarStage {
    struct Sheets:SheetList {
        void several(int from,int to){clips(actors(),from,to);}
        // Los cuadros de `clip` desde el segundo `t`.
        void ahead(int clip,float t,int n=12){frames(actors(),clip,int(std::max(0.f,t)*dice_cigar_art::clips[clip].fps),n);}
        // El jefe y la ceniza que se mueve con el.
        void both(int clip,int top,float t,int n=12){ahead(clip,t,n);ahead(top,t,n);ahead(top+1,t,n);}
        // Fuegos, ceniceros y pared: siempre estan. El humo de arriba, por donde va cada una de sus dos capas.
        void scenery(float clock,int n){
            const AtlasSheets bg{art.isle2_bg,dice_cigar_bg::clips,dice_cigar_bg::first,dice_cigar_bg::parts};
            for(int i=0;i<dice_cigar_bg::half_pages;++i)add(art.isle2_bg[i]);
            const int at=int(clock*dice_cigar_bg::clips[dice_cigar_bg::SmokeTopL].fps);
            for(int k:{0,35})frames(bg,dice_cigar_bg::SmokeTopL,at+k,n);
        }
    };
    static AtlasSheets actors(){return {art.isle2,dice_cigar_art::clips,dice_cigar_art::first,dice_cigar_art::parts};}

    // Las tablas de cuadros viven solo durante este nivel.
    void close(){
        table.close();
        dice_cigar_art::frames=nullptr;
    }
    void load(){
        if(const auto* data=table.open("assets/dice_cigar.tab",dice_cigar_tab::bytes))dice_cigar_tab::use(data);
        else{++cache_errors;return;}
        open_stage_bank("assets/dice_cigar.lz4");
        group(art.isle2,"dice_cigar",0,dice_cigar_art::pages);
        group(art.isle2_bg,"dice_cigar_bg",0,dice_cigar_bg::pages);
        // 512 texeles son 1365.33 unidades (2730.67 en el humo de arriba) y la cabecera solo guarda enteros.
        for(int i=0;i<dice_cigar_art::pages;++i)scale(art.isle2[i],.375f);
        for(int i=0;i<dice_cigar_bg::pages;++i)scale(art.isle2_bg[i],i<dice_cigar_bg::half_pages?.375f:.1875f);
    }
    static void scale(Sprite& page,float k){if(page.tex)page.tex->u_scale=page.tex->v_scale=k;}

    // Antes de levantar el telon.
    void opening(const GameState* state){
        if(!dice_cigar_art::frames)return;
        key=-1;
        view={};
        if(state)dice_cigar_view(state,&view);
        SheetList all;
        for(int i=0;i<dice_cigar_bg::pages;++i)all.add(art.isle2_bg[i]);
        for(int i=0;i<dice_cigar_art::pages;++i)all.add(art.isle2[i]);
        gu_want_sheets(all.list,all.count,false);
        gu_fetch_sheets(true);
        // Lo ultimo en entrar es lo que seguro queda.
        for(auto page:art.ui)warm_page(page);
        for(auto page:art.cuphead)warm_page(page);
        warm_page(art.hud);
        soon.count=0;
        plan(view,state?state->world_time:0);
        for(int i=soon.count;i--;){Sprite s{};s.tex=soon.list[i];warm_page(s);}
    }

    // Despues de dibujar, si sobra tiempo: una hoja por cuadro; page_fill.h la descomprime por franjas.
    void anticipate(const GameState& state,bool spare){
        if(!dice_cigar_art::frames || !dice_cigar_view(&state,&view))return;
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
        const int now=int(state.world_time*8)*16+view.clip;
        if(now!=key){
            key=now;next=0;soon.count=0;
            plan(view,state.world_time);
        }
        for(;next<soon.count;++next){
            Sprite page{};
            page.tex=soon.list[next];
            if(gu_sheet_ready(page.tex) && queue_page(page,true)){++next;return;}
        }
    }

    // Primero lo mas cercano (`Smoker::animate` de cigar/smoker.rs).
    void plan(const CigarView& v,float clock){
        using namespace dice_cigar_art;
        namespace boss=dice_cigar::boss;
        const float t=v.t;
        switch(v.clip){
        case boss::INTRO:soon.several(Intro,Intro);soon.several(IntroArm,IntroFlame);wake(0);break;
        case boss::WAKE:wake(t);soon.ahead(Idle,0);break;
        case boss::IDLE: // de aqui ataca o se va
            soon.ahead(Idle,t);
            soon.ahead(Attack,0);
            soon.both(Vanish,VanishTop,0);
            break;
        case boss::ATTACK:soon.ahead(Attack,t);soon.ahead(Idle,0);break;
        case boss::VANISH:soon.both(Vanish,VanishTop,t);if(t>1)soon.both(Appear,AppearTop,0);break;
        case boss::HIDDEN:soon.both(Appear,AppearTop,0,20);break;
        case boss::APPEAR:soon.both(Appear,AppearTop,t);soon.ahead(Idle,0);break;
        default:soon.several(Death,DeathLoop);
        }
        soon.several(RestTop,RestBottom);
        soon.several(LeftoverTop,SmokeBBack);
        soon.scenery(clock+.68f,12);
        if(!v.dead && v.hp<60){ // el K.O. entra de golpe, con su letrero
            soon.several(Death,Death);
            soon.add(art.explo[0]);
            for(int k:{1,2,3})soon.add(art.ui[k]);
        }
    }
    void wake(float t){
        using namespace dice_cigar_art;
        soon.ahead(Wake,t);soon.ahead(WakeArm,t);soon.ahead(WakeFlame,t);
    }

    StageTable table;
    int key=-1,next=0;
    unsigned frame=0;
    CigarView view;
    Sheets soon;
};
static DiceCigarStage dice_cigar_stage;
