#pragma once
// Phear Lap en PSP. La pista, el jefe y el avion caben a la vez en RAM (comprimidos); en la cache, casi: `plan` dice que hojas
// del jefe se veran en el proximo medio segundo, y la explosion del super se pide al acercarse la barra. Solo lo incluye
// gu_world.cpp. El dibujo es el de PC, shared/render_dice_horse.cpp.
#include "../../shared/dice_horse_art.h"
#include "stage_sheets.h"
HorseView& dice_horse_drawn(); // render_dice_horse.cpp

struct DiceHorseStage {
    struct Sheets:SheetList {
        void several(int from,int to){clips(actors(),from,to);}
        // Los cuadros de `clip` desde el segundo `t`.
        void ahead(int clip,float t,int n=12){frames(actors(),clip,int(std::max(0.f,t)*dice_horse_art::clips[clip].fps),n);}
        void range(int from,int to){for(;from<to;++from)add(art.isle2[from]);}
        void scenery(){for(int i=0;i<dice_horse_bg::pages;++i)add(art.isle2_bg[i]);}
        // El avion: lo comun y las poses del jugador elegido.
        void plane(){
            namespace p=dice_horse_plane;
            range(p::common,p::cuphead);
            if(mugman)range(p::mugman,p::super);else range(p::cuphead,p::mugman);
        }
        void boom(){range(dice_horse_plane::super,dice_horse_art::pages);}
        // Lo que sale en cualquier momento: jinetes, regalos, herraduras, humo y chispas del avion.
        void always(){
            using namespace dice_horse_art;
            several(Gift,Gift);several(ShoeA,Spring);several(PuffA,ParrySpark);
        }
    };
    static AtlasSheets actors(){return {art.isle2,dice_horse_art::clips,dice_horse_art::first,dice_horse_art::parts};}

    // Las tablas de cuadros viven solo durante este nivel.
    void close(){
        table.close();
        dice_horse_art::frames=nullptr;
    }
    void load(){
        if(const auto* data=table.open("assets/dice_horse.tab",dice_horse_tab::bytes))dice_horse_tab::use(data);
        else{++cache_errors;return;}
        open_stage_bank("assets/dice_horse.lz4");
        group(art.isle2,"dice_horse",0,dice_horse_art::pages);
        group(art.isle2_bg,"dice_horse_bg",0,dice_horse_bg::pages);
        // 512 texeles son 1365.33 unidades (el doble en lo desenfocado) y la cabecera solo guarda enteros.
        for(int i=0;i<dice_horse_art::pages;++i)scale(art.isle2[i],i<dice_horse_plane::super?.375f:.25f);
        for(int i=0;i<dice_horse_bg::pages;++i)scale(art.isle2_bg[i],i<dice_horse_bg::half_pages?.375f:.1875f);
    }
    static void scale(Sprite& page,float k){if(page.tex)page.tex->u_scale=page.tex->v_scale=k;}

    // Antes de levantar el telon.
    void opening(const GameState* state){
        if(!dice_horse_art::frames)return;
        key=-1;
        dice_horse_drawn()={};
        if(state)dice_horse_view(state,&dice_horse_drawn());
        store();
        gu_fetch_sheets(true);
        // Lo ultimo en entrar es lo que seguro queda.
        warm_page(art.explo[0]);
        for(auto page:art.ui)warm_page(page);
        warm_page(art.hud);
        soon.count=0;
        plan();
        for(int i=soon.count;i--;){Sprite s{};s.tex=soon.list[i];warm_page(s);}
    }
    // Todo, por orden de urgencia: si algo no cupiera, seria la explosion del super.
    static void store(){
        Sheets s;
        s.scenery();
        s.plane();
        s.range(0,dice_horse_art::boss_pages);
        s.boom();
        gu_want_sheets(s.list,s.count,false);
    }

    // Despues de dibujar, si sobra tiempo: una hoja por cuadro; page_fill.h la descomprime por franjas.
    void anticipate(const GameState& state,bool spare){
        if(!dice_horse_art::frames)return;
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
        charged=state.super_meter>=40.f;
        const HorseView& view=dice_horse_drawn();
        const auto& boss=view.pieces[0];
        const int now=(int(boss.t*8)*8+boss.state)*32+view.plane.super_phase*2+charged;
        if(now!=key){
            key=now;next=0;soon.count=0;
            plan();
        }
        for(;next<soon.count;++next){
            Sprite page{};
            page.tex=soon.list[next];
            if(gu_sheet_ready(page.tex) && queue_page(page,true)){++next;return;}
        }
    }

    // Primero lo mas cercano (`Boss::animate_boss` de horse/gifts.rs).
    void plan(){
        using namespace dice_horse_art;
        namespace act=dice_horse::boss;
        const HorseView& view=dice_horse_drawn();
        const auto& boss=view.pieces[0];
        const bool super=view.plane.super_phase!=0;
        if(super)soon.boom();
        switch(boss.state){
        case act::HIDDEN:soon.several(Hidden,Hidden);soon.ahead(Intro,0,28);soon.ahead(IntroBody,0);break;
        case act::INTRO:soon.ahead(Intro,boss.t,28);soon.ahead(IntroBody,boss.t);soon.ahead(Idle,0,14);break;
        case act::IDLE:soon.ahead(Idle,boss.t,14);soon.ahead(Attack,0,14);break; // de aqui puede atacar
        case act::ATTACK:soon.ahead(Attack,boss.t,14);soon.ahead(Idle,0,14);break;
        default:soon.several(Death,Death);
        }
        soon.scenery();
        soon.plane();
        soon.always();
        soon.several(GiftBurst,GiftBurst);
        if(!view.dead && view.hp<60){ // el K.O. entra de golpe, con su letrero
            soon.several(Death,Death);
            soon.add(art.explo[0]);
            for(int k:{1,2,3})soon.add(art.ui[k]);
        }
        if(charged && !super)soon.boom();
    }

    StageTable table;
    int key=-1,next=0;
    unsigned frame=0;
    bool charged=false;
    Sheets soon;
};
static DiceHorseStage dice_horse_stage;
