#pragma once
// El tablero del Rey Dado y su pelea final en PSP: carga de sus hojas (pack_dice_rey.py), cuales hay que tener comprimidas
// en RAM en cada momento (sheet_store.h) y cuales conviene descomprimir antes de que salgan. Solo lo incluye gu_world.cpp.
// El dibujo es el mismo de PC, shared/render_dice_rey.cpp.
#include "../../shared/dice_rey_art.h"
#include "../../shared/render_palace.h"
#include "stage_sheets.h"

struct DiceReyStage {
    struct Sheets:SheetList {
        void several(int from,int to){clips(actors(),from,to);}
        void scenery(){for(int i=0;i<dice_rey_bg::pages;++i)add(art.isle2_bg[i]);}
        // Los cuadros de `clip` desde el segundo `t`.
        void ahead(int clip,float t,int n=12){frames(actors(),clip,int(std::max(0.f,t)*dice_rey_art::clips[clip].fps),n);}
        // La cabeza y lo que lleva aparte detras.
        void both(int head,int body,float t,int n=12){ahead(head,t,n);ahead(body,t,n);}
    };
    static AtlasSheets actors(){return {art.isle2,dice_rey_art::clips,dice_rey_art::first,dice_rey_art::parts};}

    // Las tablas de cuadros viven solo durante este nivel.
    void close(){
        table.close();
        dice_rey_art::frames=nullptr;
    }
    void load(){
        if(const auto* data=table.open("assets/dice_rey.tab",dice_rey_tab::bytes))dice_rey_tab::use(data);
        else{++cache_errors;return;}
        open_stage_bank("assets/dice_rey.lz4");
        static_assert(dice_rey_art::pages<=int(sizeof(art.isle2)/sizeof(*art.isle2)));
        static_assert(dice_rey_bg::pages<=int(sizeof(art.isle2_bg)/sizeof(*art.isle2_bg)));
        group(art.isle2,"dice_rey",0,dice_rey_art::pages);
        group(art.isle2_bg,"dice_rey_bg",0,dice_rey_bg::pages);
        // 512 texeles son 1365.33 unidades (2730.67 en la vineta, que es suave) y la cabecera solo guarda enteros.
        for(int i=0;i<dice_rey_art::pages;++i)scale(art.isle2[i],.375f);
        for(int i=0;i<dice_rey_bg::pages;++i)scale(art.isle2_bg[i],i<dice_rey_bg::half_pages?.375f:.1875f);
    }
    static void scale(Sprite& page,float k){if(page.tex)page.tex->u_scale=page.tex->v_scale=k;}

    // Antes de levantar el telon, tambien al reintentar y al volver de un minijefe.
    void opening(const GameState* state){
        using namespace dice_rey_art;
        if(!dice_rey_art::frames)return;
        key=moment=-1;
        view={};
        returned=false;
        if(state)king_dice_view(state,&view);
        store(view,false,true);
        Sheets first;
        first.scenery();
        first.several(Marker,MarkerMove);
        first.ahead(Intro,view.king_t,16);
        // Lo ultimo en entrar es lo que seguro queda.
        for(auto page:art.ui)warm_page(page);
        for(auto page:art.cuphead)warm_page(page);
        warm_page(art.hud);
        for(int i=first.count;i--;){Sprite s{};s.tex=first.list[i];warm_page(s);}
    }

    // Que puede salir con el siguiente tiro (look_ahead de platforms/pc/dice_rey_assets.cpp): la casilla se sabe en cuanto
    // cae el dado, asi que mirar uno basta. Nunca son las dos cosas.
    struct Ahead {bool boss,fight;};
    Ahead look(const CourtView& v){
        constexpr int last=13,over=12;
        constexpr unsigned free=1<<3|1<<7|1<<11; // casillas que nacen libres
        if(v.moved==0 && v.cues[dice_rey::cue::StartOver])returned=true;
        if(v.battle || v.moved>last)return {false,true};
        const unsigned safe=v.safe|free;
        const int here=v.moved-1;
        if(here>=0 && here!=over && !(safe>>here&1))return {true,false};
        const bool back=v.moved==last && ((v.cues[dice_rey::cue::StartOver] && !returned) || !(safe>>over&1));
        const int from=back?0:v.moved;
        bool boss=false;
        for(int to=from+1;to<=from+3 && to<=last;++to)boss|=to-1!=over && !(safe>>(to-1)&1);
        return {boss,from+3>last};
    }

    // Que hojas tener comprimidas en RAM: lo de ahora, lo que sigue y, mientras quepa, lo de despues.
    void store(const CourtView& v,bool lost,bool wait){
        using namespace dice_rey_art;
        namespace king=dice_rey::king;
        const Ahead next=look(v);
        const bool intro=v.king==king::INTRO,eats=v.king==king::EAT || v.king==king::EAT_END;
        const bool eager=v.king>king::IDLE && v.king<king::EAT; // al empezar la pelea aun acaba su animacion del tablero
        const bool weak=v.battle && v.hp<v.max_hp*.3f;
        const int now=next.boss|next.fight<<1|intro<<2|eats<<3|eager<<4|weak<<5|v.dead<<6|lost<<7|v.battle<<8|v.king_left<<9;
        if(now==moment)return;
        moment=now;
        Sheets s;
        s.several(Marker,Portrait); // trae tambien el retrato de la tarjeta de derrota
        s.scenery();
        if(v.dead)s.several(Death,Death);
        if(eats)s.several(Eat,Eat);
        if(intro)s.several(Intro,Intro);
        s.several(Idle,Idle);
        if(!v.battle || eager)s.several(EagerStart,EagerToRevealBody);
        if(!v.battle){
            s.several(Reveal,Reveal2);
            s.several(Spin1,Heart);
            if(next.boss)s.several(Eat,Eat);
        }
        if(v.battle || next.fight){
            s.several(ClubIn,PinkWalk);
            const auto side=[&](bool left){
                s.several(left?AttackLeft:AttackRight,left?EndLeft:EndRight);
                s.several(left?AttackLeftBody:AttackRightBody,left?LoopLeftBody:LoopRightBody);
            };
            side(v.king_left);
            if(weak)s.several(Death,Death);
            side(!v.king_left);
            s.several(Death,Death);
        }
        else s.several(Eat,Eat);
        gu_want_sheets(s.list,s.count,v.dead);
        if(wait)gu_fetch_sheets(true);
    }

    // Despues de dibujar, si sobra tiempo: una hoja por cuadro; page_fill.h la descomprime por franjas.
    void anticipate(const GameState& state,bool spare){
        if(!dice_rey_art::frames || !king_dice_view(&state,&view))return;
        store(view,state.hp<=0,false);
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
        const int now=int(view.king_t*8)*32+view.king+view.attacking*16;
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

    // Lo que se vera en el proximo medio segundo, primero lo mas cercano (`King::step` de court/king.rs).
    void plan(const CourtView& v){
        using namespace dice_rey_art;
        namespace king=dice_rey::king;
        const float t=v.king_t;
        const Ahead next=look(v);
        switch(v.king){
        case king::INTRO:soon.ahead(Intro,t);if(t>1.5f)soon.ahead(Idle,0);break;
        case king::IDLE:
            soon.ahead(Idle,t,8);
            if(v.battle){
                if(v.attacking || v.battle_t<2)for(int k=0;k<2;++k)sides(!k,0,8);
                else{soon.ahead(Idle,t+.3f);for(int k=0;k<2;++k)sides(!k,0,5);}
            }
            else if(v.die==dice_rey::die::HIDDEN)soon.ahead(Reveal,0);
            else{soon.ahead(EagerStart,0);soon.both(EagerLeft,EagerLeftBody,0,4);if(next.boss)soon.ahead(Eat,0,8);}
            break;
        case king::REVEAL:soon.ahead(Reveal,t);soon.ahead(Reveal2,0,t>.5f?12:4);soon.several(Spin1,Heart);break;
        case king::REVEAL_2:soon.ahead(Reveal2,t);if(t>1.8f)soon.ahead(Idle,0);break;
        case king::EAGER_START:soon.ahead(EagerStart,t);soon.both(EagerLeft,EagerLeftBody,0);if(next.boss)soon.ahead(Eat,0);break;
        case king::EAGER_LEFT:soon.both(EagerLeft,EagerLeftBody,t);soon.both(ToRight,ToRightBody,0);if(next.boss)soon.ahead(Eat,0,16);break;
        case king::TO_RIGHT:soon.both(EagerRight,EagerRightBody,0);break;
        case king::EAGER_RIGHT:soon.both(EagerRight,EagerRightBody,t);soon.both(ToLeft,ToLeftBody,0);break;
        case king::TO_LEFT:soon.both(ToLeft,ToLeftBody,t);soon.both(EagerToReveal,EagerToRevealBody,0);soon.both(EagerLeft,EagerLeftBody,0,6);break;
        case king::EAGER_TO_REVEAL:soon.both(EagerToReveal,EagerToRevealBody,t);soon.ahead(Reveal,0);break;
        case king::EAT:case king::EAT_END:soon.ahead(Eat,t,20);break;
        case king::ATTACK:
            soon.both(v.king_left?AttackLeft:AttackRight,v.king_left?AttackLeftBody:AttackRightBody,t);
            soon.both(v.king_left?LoopLeft:LoopRight,v.king_left?LoopLeftBody:LoopRightBody,0,t>.5f?12:4);
            break;
        case king::ATTACK_LOOP:
            soon.both(v.king_left?LoopLeft:LoopRight,v.king_left?LoopLeftBody:LoopRightBody,t,14);
            if(!v.attacking)soon.ahead(v.king_left?EndLeft:EndRight,0);
            break;
        case king::ATTACK_END:soon.ahead(v.king_left?EndLeft:EndRight,t);soon.ahead(Idle,0);break;
        default:soon.ahead(Death,t);
        }
        if(v.battle)soon.several(ClubIn,PinkWalk);
        else soon.several(Marker,MarkerMove);
        soon.scenery();
        if(v.battle && !v.dead && v.hp<60){ // el K.O. entra de golpe, con su letrero
            soon.ahead(Death,0);
            soon.add(art.explo[0]);
            for(int k:{1,2,3})soon.add(art.ui[k]);
        }
    }
    void sides(bool left,float t,int n){
        using namespace dice_rey_art;
        soon.both(left?AttackLeft:AttackRight,left?AttackLeftBody:AttackRightBody,t,n);
    }

    StageTable table;
    int key=-1,moment=-1,next=0;
    unsigned frame=0;
    bool returned=false; // START OVER ya dejo la ficha en la salida
    CourtView view;
    Sheets soon;
};
static DiceReyStage dice_rey_stage;
