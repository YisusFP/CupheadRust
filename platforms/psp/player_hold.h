#pragma once
// Included by gu_assets.cpp. Cuphead's aiming pose between shots (shared/player_hold_atlas.h), always in RAM like
// hud_trial.h: it alternates with the firing clip in every level, so it neither takes a page nor reads the card.
// The 72 KB live in the heap and not in the module: free RAM outside the heap is what the bosses run out of.
#include "../../shared/player_hold_atlas.h"
namespace player_hold {
constexpr int width=512, bytes=width*PLAYER_HOLD_ROWS; // pack.py keeps only the rows in use
unsigned char* pixels=nullptr;
alignas(64) uint32_t palette[256];
SDL_Texture texture;
int hero=-1;
bool ready=false;
// At boot, before the sound: it stays at the bottom of the heap for the whole session and does not split it.
void reserve(){if(!pixels)pixels=static_cast<unsigned char*>(memalign(64,bytes));}
// Loading screens only.
void load(bool mug){
    if(hero==int(mug) && ready)return;
    ready=false;
    const char* path=mug?"assets/player_hold_mm.t8":"assets/player_hold_ch.t8";
    reserve();
    FILE* f=pixels?fopen(path,"rb"):nullptr;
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
void psp_player_hold_reserve(){player_hold::reserve();}
void psp_player_hold_load(bool mug){player_hold::load(mug);}
// Las demas poses (pose_bank.h). Al cargar un sitio con el jugador a pie, antes de repartir lo que queda del monton.
// `warm`: deja lista ya la primera hoja, donde sobran huecos (la casa y el tutorial).
void psp_player_pose_load(bool mug,bool warm){
    poseBank.open(mug);
    if(warm && poseBank.count)resident(poseBank.sheets[0],false);
}
const SpriteFrame* psp_player_pose(int slot,SDL_Texture*& tex){
    if(slot>=poseBank.slots || !poseBank.at[slot])return nullptr;
    const auto& f=poseBank.frames[poseBank.at[slot]-1];
    tex=&poseBank.sheets[f.page];
    return &f;
}
