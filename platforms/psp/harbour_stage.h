#pragma once
// Perilous Piers en PSP: carga de sus hojas (pack_harbour.py), cuales hay que tener comprimidas en RAM segun por donde va
// la camara (sheet_store.h) y cuales conviene descomprimir antes de que asomen. Solo lo incluye gu_world.cpp. El dibujo
// es el mismo de PC, shared/render_harbour*.cpp.
#include "../../shared/harbour_art.h"
#include "stage_sheets.h"

struct HarbourStage {
    // Las tablas viven solo durante este nivel.
    StageTable table;
    void close(){table.close();harbour_art::sprites=nullptr;}

    void load(){
        const auto* data=table.open("assets/harbour.tab",harbour_tab::bytes);
        if(!data){++cache_errors;return;}
        harbour_tab::use(data);
        open_stage_bank("assets/harbour.lz4");
        static_assert(harbour_art::pages<=int(sizeof(art.isle2)/sizeof(*art.isle2)));
        group(art.isle2,"harbour",0,harbour_art::pages);
    }
    static int zone(float x){
        const int k=int((x-harbour_art::zone_first)/harbour_art::zone_size);
        return k<0?0:k>=harbour_art::zone_count?harbour_art::zone_count-1:k;
    }
    // Las hojas `from` a `to`-1 que se ven desde la zona `k`.
    static void of_zone(SheetList& s,int k,int from=0,int to=harbour_art::pages){
        if(k<0 || k>=harbour_art::zone_count)return;
        for(int i=from;i<to;++i)if(harbour_art::sheet_zones[i]>>k&1)s.add(art.isle2[i]);
    }
    static void warm(SDL_Texture* t){Sprite s{};s.tex=t;warm_page(s);}

    // Antes de levantar el telon, tambien al reintentar.
    void opening(const GameState* state){
        if(!harbour_art::sprites)return;
        moment=key=-1;
        HarbourView v;
        const bool seen=state && harbour_view(state,&v);
        const float x=seen?v.cam_x:-86.f;
        store(x,false,true,true);
        SheetList first;
        of_zone(first,zone(x),0,harbour_art::water_page);
        for(int k=0;k<harbour_art::water_streams;++k)
            if(harbour_art::sheet_zones[harbour_art::water_sheet[k][0][0]]>>zone(x)&1)
                for(int f=0;f<8;++f)for(int i=harbour_art::water_sheet[k][f][0];i<=harbour_art::water_sheet[k][f][1];++i)first.add(art.isle2[i]);
        for(int i=first.count;i--;)warm(first.list[i]);
        for(auto page:art.cuphead)warm_page(page);
        warm_page(art.explo[0]);
        warm_page(art.hud);
    }

    // Que hojas tener comprimidas en RAM: lo que se ve, lo que viene y, mientras quepa, lo que queda mas lejos. Corriendo
    // y con dash se avanza algo mas de una zona (512) por segundo; una hoja tarda unos 40 ms en llegar de la tarjeta. El
    // mar entero de la zona entra con ella: da la vuelta en 2.9 s y no hay tiempo de traerlo por partes.
    // `cards`: los letreros de la entrada y de la salida.
    void store(float x,bool lost,bool cards,bool wait){
        const int at=zone(x),now=at|lost<<8|cards<<9;
        if(now==moment)return;
        moment=now;
        SheetList s;
        of_zone(s,at);
        if(lost)s.add(art.isle2[harbour_art::mugshot_page]);
        of_zone(s,at+1);
        if(cards)for(const auto& page:art.rg_ui)s.add(page);
        of_zone(s,at+2);
        of_zone(s,at-1); // se puede volver atras
        s.add(art.isle2[harbour_art::mugshot_page]);
        for(int k=3;k<14;++k){
            of_zone(s,at+k);
            if(k==5)of_zone(s,at-2);
        }
        for(int k=0;lost && k<4;++k)of_zone(s,k); // al perder se puede reintentar
        gu_want_sheets(s.list,s.count,at>=harbour_art::zone_count-4);
        if(wait)gu_fetch_sheets(true);
    }

    // El mar cambia de dibujo 24 veces por segundo y de hoja cada tres o cuatro, siempre en el mismo orden: las de los
    // proximos 0.2 s se preparan antes. Asi nunca espera a que otro le deje su turno.
    static bool sea(const HarbourView& v){
        const int at=zone(v.cam_x),frame=int(v.clock*24.f);
        for(int lead=0;lead<6;++lead)for(int k=0;k<harbour_art::water_streams;++k){
            const auto* s=harbour_art::water_sheet[k][(frame+lead)%harbour_art::water_frames];
            if(!(harbour_art::sheet_zones[s[0]]>>at&1))continue;
            for(int i=s[0];i<=s[1];++i){
                Sprite page{};
                page.tex=art.isle2[i].tex;
                if(gu_sheet_ready(page.tex) && queue_page(page,true))return true;
            }
        }
        return false;
    }

    // Despues de dibujar, si sobra tiempo: una hoja por cuadro; page_fill.h la descomprime por franjas.
    void anticipate(const GameState& state,bool spare){
        if(!harbour_art::sprites)return;
        HarbourView v;
        if(!harbour_view(&state,&v))return;
        const bool cards=state.intro_state!=INTRO_STATE_FIGHT || state.fight_time<2.f || v.exit_state!=0 || v.cam_x>28500.f;
        store(v.cam_x,state.hp<=0,cards,false);
        gu_fetch_sheets(false);
        if(!spare || state.hp<=0)return;
        if(sea(v))return;
        // Hacia donde va el jugador, y como mucho una pantalla por delante.
        const int now=zone(v.cam_x+(state.x<v.cam_x-260.f?-700.f:900.f));
        if(now!=key){
            key=now;next=0;soon.count=0;
            of_zone(soon,now,0,harbour_art::water_page);
        }
        for(;next<soon.count;++next){
            Sprite page{};
            page.tex=soon.list[next];
            if(!gu_sheet_ready(page.tex))break; // aun en camino: se vuelve a mirar en el proximo cuadro
            if(queue_page(page,true)){++next;return;}
        }
        // Lo preparado espera su turno: que no lo desaloje el mar, que pide diez hojas por segundo.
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
static HarbourStage harbour_stage;
