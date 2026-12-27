#pragma once
// Rugged Ridge en PSP: carga de sus hojas (pack_mountain.py), cuales hay que tener comprimidas en RAM segun por donde va
// la camara (sheet_store.h) y cuales conviene descomprimir antes de que asomen. Solo lo incluye gu_world.cpp. El dibujo
// es el mismo de PC, shared/render_mountain*.cpp.
#include "../../shared/mountain_art.h"
#include "stage_sheets.h"

struct MountainStage {
    // Las tablas viven solo durante este nivel.
    StageTable table;
    void close(){table.close();mountain_art::sprites=nullptr;}

    void load(){
        const auto* data=table.open("assets/mountain.tab",mountain_tab::bytes);
        if(!data){++cache_errors;return;}
        mountain_tab::use(data);
        open_stage_bank("assets/mountain.lz4");
        static_assert(mountain_art::pages<=int(sizeof(art.isle2)/sizeof(*art.isle2)));
        group(art.isle2,"mountain",0,mountain_art::pages);
    }
    static float camera(const GameState* s){
        MountainView v;
        return s && mountain_view(s,&v)?v.cam_x:-86.f;
    }
    static int zone(float x){
        const int k=int((x-mountain_art::zone_first)/mountain_art::zone_size);
        return k<0?0:k>=mountain_art::zone_count?mountain_art::zone_count-1:k;
    }
    // Las hojas que se ven desde la zona `k`.
    static void of_zone(SheetList& s,int k){
        if(k<0 || k>=mountain_art::zone_count)return;
        for(int i=0;i<mountain_art::pages;++i)if(mountain_art::sheet_zones[i]>>k&1)s.add(art.isle2[i]);
    }

    // Antes de levantar el telon, tambien al reintentar.
    void opening(const GameState* state){
        if(!mountain_art::sprites)return;
        moment=key=-1;
        const float x=camera(state);
        store(x,false,true,true);
        SheetList first;
        of_zone(first,zone(x));
        for(int i=first.count;i--;)warm(first.list[i]);
        for(auto page:art.cuphead)warm_page(page);
        warm_page(art.explo[0]);
        warm_page(art.hud);
    }
    static void warm(SDL_Texture* t){Sprite s{};s.tex=t;warm_page(s);}

    // Que hojas tener comprimidas en RAM: lo que se ve, lo que viene y, mientras quepa, lo que queda mas lejos. Corriendo
    // y con dash se avanza una zona (576) por segundo; una hoja tarda unos 40 ms en llegar de la tarjeta.
    // `cards`: los letreros de la entrada y de la salida.
    void store(float x,bool lost,bool cards,bool wait){
        const int at=zone(x),now=at|lost<<8|cards<<9;
        if(now==moment)return;
        moment=now;
        SheetList s;
        of_zone(s,at);
        if(lost)s.add(art.isle2[mountain_art::mugshot_page]);
        of_zone(s,at+1);
        if(cards)for(const auto& page:art.rg_ui)s.add(page);
        of_zone(s,at+2);
        of_zone(s,at-1); // se puede volver atras
        s.add(art.isle2[mountain_art::mugshot_page]);
        for(int k=3;k<14;++k){
            of_zone(s,at+k);
            if(k==5)of_zone(s,at-2);
        }
        for(int k=0;lost && k<4;++k)of_zone(s,k); // al perder se puede reintentar
        gu_want_sheets(s.list,s.count,at>=mountain_art::zone_count-4);
        if(wait)gu_fetch_sheets(true);
    }

    // Despues de dibujar, si sobra tiempo: una hoja por cuadro; page_fill.h la descomprime por franjas.
    void anticipate(const GameState& state,bool spare){
        if(!mountain_art::sprites)return;
        MountainView v;
        if(!mountain_view(&state,&v))return;
        const bool cards=state.intro_state!=INTRO_STATE_FIGHT || state.fight_time<2.f || v.exit_state!=0 || v.cam_x>32500.f;
        store(v.cam_x,state.hp<=0,cards,false);
        gu_fetch_sheets(false);
        if(!spare || state.hp<=0)return;
        // Hacia donde va el jugador, y como mucho una pantalla por delante. En el elevador no se va a ninguna parte en 25 s.
        const bool riding=v.lift_phase>=MOUNTAIN_LIFT_UP && v.lift_phase<=MOUNTAIN_LIFT_LOOP;
        const float ahead=v.cam_x+(riding?0.f:state.x<v.cam_x-260.f?-700.f:900.f);
        const int now=zone(ahead);
        if(now!=key){
            key=now;next=0;soon.count=0;
            of_zone(soon,now);
        }
        for(;next<soon.count;++next){
            Sprite page{};
            page.tex=soon.list[next];
            if(!gu_sheet_ready(page.tex))break; // aun en camino: se vuelve a mirar en el proximo cuadro
            if(queue_page(page,true)){++next;return;}
        }
        // Lo preparado espera su turno: que no lo desaloje quien llegue despues.
        extern void live_touch(Sprite);
        if(++frame%8==0)for(int i=next;i--;){
            Sprite page{};
            page.tex=soon.list[i];
            live_touch(page);
        }
        if(frame%8==4)for(auto page:art.cuphead)live_touch(page);
    }
    int moment=-1,key=-1,next=0;
    unsigned frame=0;
    SheetList soon;
};
static MountainStage mountain_stage;
