#pragma once
// Tipsy Troop en PSP. Todas sus hojas caben a la vez en RAM y en la cache: se preparan detras de la carga y despues solo hay
// que evitar que se desalojen. Solo lo incluye gu_world.cpp. El dibujo es el de PC, shared/render_dice_booze.cpp.
#include "../../shared/dice_booze_art.h"

struct DiceBoozeStage {
    // Las tablas de cuadros viven solo durante este nivel.
    void close(){
        table.close();
        dice_booze_art::frames=nullptr;
    }
    void load(){
        if(const auto* data=table.open("assets/dice_booze.tab",dice_booze_tab::bytes))dice_booze_tab::use(data);
        else{++cache_errors;return;}
        open_stage_bank("assets/dice_booze.lz4");
        group(art.isle2,"dice_booze",0,dice_booze_art::pages);
        group(art.isle2_bg,"dice_booze_bg",0,dice_booze_bg::pages);
        // 512 texeles son 1365.33 unidades y la cabecera solo guarda enteros.
        for(int i=0;i<dice_booze_art::pages;++i)scale(art.isle2[i]);
        for(int i=0;i<dice_booze_bg::pages;++i)scale(art.isle2_bg[i]);
    }
    static void scale(Sprite& page){if(page.tex)page.tex->u_scale=page.tex->v_scale=.375f;}

    // Antes de levantar el telon.
    void opening(){
        if(!dice_booze_art::frames)return;
        SheetList all;
        list(all);
        gu_want_sheets(all.list,all.count,false);
        gu_fetch_sheets(true);
        warm_page(art.explo[0]);
        for(auto page:art.ui)warm_page(page);
        for(auto page:art.cuphead)warm_page(page);
        warm_page(art.hud);
        for(int i=all.count;i--;){Sprite s{};s.tex=all.list[i];warm_page(s);}
    }
    // Las que mas se ven, delante.
    static void list(SheetList& s){
        for(int i=0;i<dice_booze_bg::pages;++i)s.add(art.isle2_bg[i]);
        for(int i=0;i<dice_booze_art::pages;++i)s.add(art.isle2[i]);
    }
    void anticipate(const GameState& state,bool spare){
        if(!dice_booze_art::frames)return;
        gu_fetch_sheets(false);
        if(state.hp<=0)return;
        SheetList all;
        list(all);
        extern void live_touch(Sprite);
        ++frame;
        if(frame%8==0)for(int i=all.count;i--;){Sprite page{};page.tex=all.list[i];live_touch(page);}
        if(!spare)return;
        for(int k=0;k<all.count;++k){
            Sprite page{};
            page.tex=all.list[(frame+k)%all.count];
            if(page.tex->slot<0 && gu_sheet_ready(page.tex) && queue_page(page,true))return;
        }
        if(state.enemy.hp<60){ // el K.O. entra de golpe, con su letrero
            if(queue_page(art.explo[0],true))return;
            for(int k:{1,2,3})if(queue_page(art.ui[k],true))return;
        }
    }

    StageTable table;
    unsigned frame=0;
};
static DiceBoozeStage dice_booze_stage;
