#pragma once
// Que hojas de los Super Arts II y III (super_bank.h) conviene tener descomprimidas, segun por donde va el super. Lo
// incluye gu_assets.cpp.
namespace super_turn {
constexpr int lead=8; // cuadros de 1/24 de ventaja: unos 20 de pantalla para las ocho franjas de cada hoja
// Reloj de pack_supers.py: la entrada desde 0, el fantasma desde 64 y 107, su explosion desde 200 y el corazon desde 222.
int clock(const SuperArtsView& v){
    const auto at=[](float t){return int(t*24+.01f);};
    if(v.ghost==SUPER_GHOST_SLOW)return 64+std::min(at(v.ghost_t),42);
    if(v.ghost==SUPER_GHOST_FAST)return 107+std::min(at(v.ghost_t),92);
    if(v.ghost==SUPER_GHOST_DIE)return 200+std::min(at(v.ghost_t),25);
    if(v.heart)return 222+std::min(at(v.heart_t),39);
    if(v.clip)return at(v.clip_t);
    return v.fx_t>0?100:-1;
}
}
// Cada cuadro. `charged`: el medidor esta lleno y el super puede salir en cualquier momento.
void gu_super_turn(const SuperArtsView& v,bool charged){
    auto& b=superBank;
    if(!b.whole || stale_bank())return;
    const int now=super_turn::clock(v);
    if(now<0 && (!charged || gu_tight_cache()))return;
    const int from=now<0?0:now,to=now<0?0:now+super_turn::lead;
    for(int i=0;i<b.count;++i){
        if(b.use[i].from>to || b.use[i].to<from)continue;
        auto& t=b.sheets[i];
        if(t.slot>=0)slots[t.slot].stamp=++tick;
        else if(fd<0){resident(t,false);return;} // Una por cuadro; pump_fills la descomprime.
    }
}
// Al cargar un nivel a pie, con el sonido ya en el monton y antes de live_expand_level.
void gu_open_super(int super_art,bool mug){superBank.open(super_art,mug);}
// El rayo es el unico que usa las cuatro primeras hojas de super_fx (119 KB): si no se lleva, no se piden.
void gu_loadout(int super_art){equippedSuper=super_art;}
const SuperTables& psp_super_tables(){return superBank.tables;}
const SuperBankView* psp_super_bank(int super_art){
    static SuperBankView view;
    if(!super_art || superBank.art!=super_art)return nullptr;
    view={superBank.tables.frames,superBank.tables.pieces,superBank.sheets};
    return &view;
}
