#pragma once
// Mr. Chimes en PSP, como Phear Lap (dice_horse_stage.h): la vitrina, el mono y el avion caben a la vez en RAM (comprimidos);
// en la cache, casi: `plan` dice que hojas del mono se veran pronto. Solo lo incluye gu_world.cpp. El dibujo es el de PC,
// shared/render_dice_memory.cpp.
#include "../../shared/dice_memory_art.h"
#include "stage_sheets.h"
MemoryView& dice_memory_drawn(); // render_dice_memory.cpp

struct DiceMemoryStage {
    struct Sheets:SheetList {
        // Los cuadros de `clip` desde el segundo `t`, con los de su garra.
        void ahead(int clip,float t,int n=16){
            const int from=int(std::max(0.f,t)*dice_memory_art::clips[clip].fps);
            frames(actors(),clip,from,n);
            frames(actors(),clip+dice_memory_art::ClawIntroLoop,from,n);
        }
        void range(int from,int to){for(;from<to;++from)add(art.isle2[from]);}
        void scenery(){for(int i=0;i<dice_memory_bg::pages;++i)add(art.isle2_bg[i]);}
        // El avion: lo comun y las poses del jugador elegido.
        void plane(){
            namespace p=dice_memory_plane;
            range(p::common,p::cuphead);
            if(mugman)range(p::mugman,p::super);else range(p::cuphead,p::mugman);
        }
        void boom(){range(dice_memory_plane::super,dice_memory_art::pages);}
        // Lo que sale en cualquier momento: cartas, notas, humo y chispas del avion.
        void always(){using namespace dice_memory_art;clips(actors(),CardBack,PuffC);clips(actors(),ExSpark,HitSpark);}
    };
    static AtlasSheets actors(){return {art.isle2,dice_memory_art::clips,dice_memory_art::first,dice_memory_art::parts};}

    // Las tablas de cuadros viven solo durante este nivel.
    void close(){
        table.close();
        dice_memory_art::frames=nullptr;
    }
    void load(){
        if(const auto* data=table.open("assets/dice_memory.tab",dice_memory_tab::bytes))dice_memory_tab::use(data);
        else{++cache_errors;return;}
        open_stage_bank("assets/dice_memory.lz4");
        group(art.isle2,"dice_memory",0,dice_memory_art::pages);
        group(art.isle2_bg,"dice_memory_bg",0,dice_memory_bg::pages);
        // 512 texeles son 1365.33 unidades (el doble en la explosion del super) y la cabecera solo guarda enteros.
        for(int i=0;i<dice_memory_art::pages;++i)scale(art.isle2[i],i<dice_memory_plane::super?.375f:.25f);
        for(int i=0;i<dice_memory_bg::pages;++i)scale(art.isle2_bg[i],.375f);
    }
    static void scale(Sprite& page,float k){if(page.tex)page.tex->u_scale=page.tex->v_scale=k;}

    // Antes de levantar el telon.
    void opening(const GameState* state){
        if(!dice_memory_art::frames)return;
        key=-1;
        dice_memory_drawn()={};
        if(state)dice_memory_view(state,&dice_memory_drawn());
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
        s.range(0,dice_memory_art::boss_pages);
        s.boom();
        gu_want_sheets(s.list,s.count,false);
    }

    // Despues de dibujar, si sobra tiempo: una hoja por cuadro; page_fill.h la descomprime por franjas.
    void anticipate(const GameState& state,bool spare){
        if(!dice_memory_art::frames)return;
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
        const MemoryView& view=dice_memory_drawn();
        const int now=((int(view.t*8)*16+view.clip)*8+view.plane.super_phase)*2+charged;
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

    // Primero lo mas cercano (`Toy::animate` de memory/anim.rs).
    void plan(){
        using namespace dice_memory_art;
        const MemoryView& view=dice_memory_drawn();
        const bool super=view.plane.super_phase!=0;
        if(super)soon.boom();
        soon.ahead(view.clip,view.t);
        switch(view.clip){
        case IntroLoop:soon.ahead(Intro,0);break;
        case Intro:case Closing:soon.ahead(Closed,0);break;
        case Closed:soon.ahead(AttackA,0);soon.ahead(BraceA,0);soon.ahead(Shake,0);break; // acierto o fallo
        case Shake:soon.ahead(Closed,0);break;
        case Open:soon.ahead(AttackB,0);soon.ahead(BraceB,0);soon.ahead(Closing,0);break; // dispara o se cierra
        case Death:break;
        default: // disparando
            soon.ahead(BraceB,0);soon.ahead(Release,0);soon.ahead(Opening,0);soon.ahead(Open,0);
        }
        soon.scenery();
        soon.plane();
        soon.always();
        if(!view.dead && view.hp<60){ // el K.O. entra de golpe, con su letrero
            soon.ahead(Death,0,50);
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
static DiceMemoryStage dice_memory_stage;
