#pragma once
// Included by gu_assets.cpp. Cuphead's aiming pose between shots (shared/player_hold_atlas.h), in fixed RAM like
// hud_trial.h: it alternates with the firing clip in every level, so it neither takes a page nor reads the card.
#include "../../shared/player_hold_atlas.h"
namespace player_hold {
constexpr int width=512, bytes=width*PLAYER_HOLD_ROWS; // pack.py keeps only the rows in use
alignas(64) unsigned char pixels[bytes];
alignas(64) uint32_t palette[256];
SDL_Texture texture;
int hero=-1;
bool ready=false;
// Loading screens only.
void load(bool mug){
    if(hero==int(mug) && ready)return;
    ready=false;
    const char* path=mug?"assets/player_hold_mm.t8":"assets/player_hold_ch.t8";
    FILE* f=fopen(path,"rb");
    if(!f){io_report("hoja",path);return;}
    const bool ok=fread(palette,1,sizeof palette,f)==sizeof palette && fread(pixels,1,bytes,f)==unsigned(bytes);
    fclose(f);
    if(!ok){io_report("hoja_incompleta",path);return;}
    hero=mug;
    ready=true;
    sceKernelDcacheWritebackRange(palette,sizeof palette);
    sceKernelDcacheWritebackRange(pixels,bytes);
    auto& t=texture;
    t={};
    snprintf(t.path,sizeof t.path,"player_hold");
    t.w=PLAYER_HOLD_W;t.h=PLAYER_HOLD_H;
    t.tw=width;t.th=256;
    t.slot=-1;
    t.u_scale=float(t.tw)/t.w;t.v_scale=float(t.th)/t.h;
    t.crop={0,0,t.w,t.h};
    t.color={255,255,255,255};
    t.mode=SDL_BLENDMODE_BLEND;
}
}
SDL_Texture* psp_player_hold(){return player_hold::ready?&player_hold::texture:nullptr;}
void psp_player_hold_load(bool mug){player_hold::load(mug);}
