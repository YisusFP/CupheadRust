#include "native.h"
#include "boot_log.h"
#include "diagnostic.h"
#include "devil_stream.h"
#include "boss_residency.h"
#include "fight_stream.h"
#include "../../shared/render.h"
#include <cmath>
#include <initializer_list>
#include "../../shared/shmup_tut_atlas.h"
#include "../../shared/mausoleum_atlas.h"
#include "../../shared/dice_gate_atlas.h"
#include <cstdio>
#include <cstring>
#include <pspiofilemgr.h>
#include "pose_hold.h"
#include "devil_detail.h"
#include "attack_detail.h"
void warm_page(Sprite);
#include "devil_extra_detail.h"
#include "scene_detail.h"
#include "actor_detail.h"
static ActorDetail actors;
static SceneDetail scenes;
static AttackDetail attacks;
static DevilExtraDetail devilExtra;
// Decorado lejano con menos detalle (pack_far.py). El plano de juego, los jefes y lo cercano no cambian.
bool far_scenery=true;
void gu_toggle_far(){
    extern void set_far_scenery(bool);
    far_scenery=!far_scenery;
    set_far_scenery(far_scenery);
}
SDL_Texture *psp_devil_bg_detail(bool bg2, int id, SDL_Rect &src) {
    return devilExtra.bg(bg2, id, src);
}
const Sprite* psp_attack_detail(bool first,int id,int local,DevilSpriteFrame& frame){
    if(first)poses.late=false;
    if(!first)if(auto page=actors.demon(id,local,frame))return page;
    // De cada clip, primero la hoja con mas texeles por pixel. Si le toca una que viene en camino no se pide
    // ademas la siguiente: PoseHold cubre esos cuadros.
    if(devilExtra.sharpTiles(first,id))return devilExtra.hd(first,id,local,frame);
    if(!first && id>=DEVIL_P3_EXPLO_INTRO && id<=DEVIL_P3_EXPLO_OUTRO)
        if(auto page=attacks.get(false,id,local,frame))return page;
    if(!first && id==DEVIL_P3_HEAD_DEAD)
        if(auto page=scenes.get(false,id,local,frame))return page;
    if(poses.late)return nullptr;
    if(auto page=devilExtra.hd(first,id,local,frame))return page;
    if(poses.late)return nullptr;
    if(auto page=scenes.get(first,id,local,frame))return page;
    if(poses.late)return nullptr;
    if(auto page=devilExtra.prop(first,id,local,frame))return page;
    if(poses.late)return nullptr;
    return attacks.get(first,id,local,frame);
}
#include "head_detail.h"
#include "cry_detail.h"
#include "gu_hitbox.h"
static CryDetail cry;
const Sprite* psp_cry_detail(int id,float t,DevilSpriteFrame& frame){
    poses.late=false;
    return cry.get(id,t,frame);
}
static HeadDetail heads;
#include "devil_live_detail.h"
const Sprite* psp_devil_pose(bool first,int id,const Sprite* page,DevilSpriteFrame& frame){
    return poses.pose(first,id,page,frame);
}
const Sprite* psp_devil_ear(bool right,int tick,DevilSpriteFrame& frame){
    return heads.foreground(right,tick,frame);
}
static DevilDetail detail;
const Sprite* psp_devil_detail(int id,int local,DevilSpriteFrame& frame){
    if(auto page=heads.get(id,local,frame))return page;
    return detail.get(id,local,frame);
}
void save_devil_detail(){
    unsigned total=0;
    for(int i=0;i<3;++i)total+=detail.hits[i]+detail.fallback[i];
    for(auto& c:attacks.first)total+=c.hits+c.miss;
    for(auto& c:attacks.hell)total+=c.hits+c.miss;
    for(int i=0;i<DEVIL_P3_ANIM_COUNT;++i)total+=heads.hits[i]+heads.miss[i];
    for(auto c:scenes.stats)total+=c.hit+c.miss;
    total+=cry.hits+cry.misses;
    total+=devilExtra.propHits+devilExtra.propMiss+devilExtra.hdHits+devilExtra.hdMiss+devilExtra.bgHits+devilExtra.bgMiss;
    if(!total)return;
    FILE* f=fopen("perf-diablo.csv","w");
    if(!f)return;
    fprintf(f,"clip,detail_frames,base_fallback_frames\n");
    const char* names[]={"bomb_l","bomb_r","spiral"};
    for(int i=0;i<3;++i)fprintf(f,"%s,%u,%u\n",names[i],detail.hits[i],detail.fallback[i]);
    attacks.report(f);
    scenes.report(f);
    actors.report(f);
    fprintf(f,"cry_24hz,%u,%u\n",cry.hits,cry.misses);
    fprintf(f,"devil_props,%u,%u\n",devilExtra.propHits,devilExtra.propMiss);
    fprintf(f,"devil_hd,%u,%u\n",devilExtra.hdHits,devilExtra.hdMiss);
    fprintf(f,"pose_retenida,%u,%u\n",poses.held,poses.normal);
    fprintf(f,"devil_bghq,%u,%u\n",devilExtra.bgHits,devilExtra.bgMiss);
    for(int i=0;i<DEVIL_P3_ANIM_COUNT;++i)if(heads.hits[i] || heads.miss[i])
        fprintf(f,"head_v2_%d,%u,%u\n",i,heads.hits[i],heads.miss[i]);
    fclose(f);
}

float g_cam_x = 0.0f;
float g_cam_y = 0.0f;
float g_cam_zoom = 1.0f;
const GameState *g_prev_game_state = nullptr;
float g_render_alpha = 1.0f;

static void draw_bg_spr(SDL_Renderer *r, SDL_Texture *tex, int id, float wx, float wy)
{
    if (!tex)
        return;
    const BgLayerSprite &s = VEGGIES_BG_SPRITES[id];
    SDL_Rect src = {s.sx, s.sy, s.sw, s.sh};
    SDL_FRect dst = {to_screen_fx(wx) + s.ox, to_screen_fy(wy) + s.oy, s.dw, s.dh};
    SDL_RenderCopyF(r, tex, &src, &dst);
}

void draw_box(SDL_Renderer*r,int x,int y,int w,int h,Uint8 red,Uint8 green,Uint8 blue){
    SDL_SetRenderDrawColor(r,red,green,blue,255);
    SDL_RenderDrawLineF(r,x,y,x+w,y); SDL_RenderDrawLineF(r,x+w,y,x+w,y+h);
    SDL_RenderDrawLineF(r,x+w,y+h,x,y+h); SDL_RenderDrawLineF(r,x,y+h,x,y);
}
void draw_rect(SDL_Renderer *r, int x, int y, int w, int h, Uint8 red, Uint8 green, Uint8 blue)
{
    SDL_SetRenderDrawColor(r, red, green, blue, 255);
    SDL_Rect rect{x, y, w, h};
    SDL_RenderFillRect(r, &rect);
}

static void draw_veggies_world(SDL_Renderer* r, const GameState& state, const Assets& assets) {
    // CupheadLevelCamera UpdateModeRelative (Lerp dt*5f en core) + ParallaxLayer exacto de scene_level_veggies
    g_cam_x = state.cam_x + state.shake_x;
    g_cam_y = state.shake_y;
    g_cam_zoom = 1.0f;

    SDL_SetRenderDrawColor(r, 168, 212, 224, 255);
    SDL_RenderClear(r);

    SDL_Texture *bg_tex = assets.veggies_bg.tex;
    float cx = state.cam_x;

    // 1. Cielo (veggie_bg_0012, order -1000)
    draw_bg_spr(r, bg_tex, BG_SPR_VEGGIE_BG_0012, cx * 0.90f, 0.0f);

    // 2. 7 nubes con ScrollingSprite.cs (order -200, velocidades exactas de scene_level_veggies.unity)
    static const float CLOUD_SPEEDS[7] = {20.0f, 30.0f, 22.0f, 40.0f, 23.0f, 25.0f, 33.0f};
    constexpr float CLOUD_WRAP = 1481.0f;
    for (int i = 0; i < 7; i++)
    {
        float scroll = std::fmod(state.world_time * CLOUD_SPEEDS[i], CLOUD_WRAP);
        int sid = BG_SPR_VEGGIE_BG_CLOUDS_0001 + i;
        draw_bg_spr(r, bg_tex, sid, -scroll, 0.0f);
        draw_bg_spr(r, bg_tex, sid, -scroll + CLOUD_WRAP, 0.0f);
    }

    // 3. Mini-zanahorias de fondo (order -110, detras de las colinas lejanas)
    draw_bg_carrots(r, state, assets);

    // 4. Capas de paralaje lejanas (order -80 .. -20) + columpio de llanta animado (order -71, hijo de 0010)
    draw_bg_spr(r, bg_tex, BG_SPR_VEGGIE_BG_0011, cx * 0.45f, 0.0f);

    static const int TIRE_SEQ[24] = {0,1,2,3,4,5,6,7,8,9,10,11,12,11,10,9,8,7,6,5,4,3,2,1};
    int tire_idx = TIRE_SEQ[(int)(state.world_time * (24.0f / 2.3333333f)) % 24];
    draw_bg_spr(r, bg_tex, BG_SPR_VEGGIE_TIRESWING_0001 + tire_idx, cx * 0.40f - 315.2f, 228.5f);

    draw_bg_spr(r, bg_tex, BG_SPR_VEGGIE_BG_0010, cx * 0.40f, 0.0f);
    draw_bg_spr(r, bg_tex, BG_SPR_VEGGIE_BG_0009, cx * 0.35f, 0.0f);
    draw_bg_spr(r, bg_tex, BG_SPR_VEGGIE_BG_0008, cx * 0.30f, 0.0f);
    draw_bg_spr(r, bg_tex, BG_SPR_VEGGIE_BG_0007, cx * 0.25f, 0.0f);
    draw_bg_spr(r, bg_tex, BG_SPR_VEGGIE_BG_0006, cx * 0.20f, 0.0f);
    draw_bg_spr(r, bg_tex, BG_SPR_VEGGIE_BG_0005, cx * 0.15f, 0.0f);

    // 5. Zanahoria (orders -13/-12/-11: entre veggie_bg_0005 [-20] y veggie_bg_0004 [-10])
    if (state.enemy.phase == 2)
        draw_enemy(r, state, assets);

    // 6. Cerca cercana (order -10, parallax 0.10) y suelo de la arena (order 0, parallax 0.0)
    draw_bg_spr(r, bg_tex, BG_SPR_VEGGIE_BG_0004, cx * 0.10f, 0.0f);
    draw_bg_spr(r, bg_tex, BG_SPR_VEGGIE_BG_0003, 0.0f, 0.0f);

    if (state.enemy.phase < 2)
        draw_enemy(r, state, assets);
    draw_radish(r, state, assets);
    draw_player_shadow(r, state, assets.cuphead);
    // Player_Weapon_Peashot_Muzzle.prefab: SortingOrder -100 -> el fogonazo va DETRAS de Cuphead
    draw_vfx(r, state, assets, true);
    draw_player(r, state, assets.cuphead);
    draw_bullets(r, state, assets.cuphead);
    draw_enemy_bullet(r, state, assets);
    draw_vfx(r, state, assets, false);

    // 7. Primer plano (Foreground: parallax -0.30, veggie_bg_0001 en (19,-16) y 0002 en (19,-13))
    if (g_cam_y < 0.0f)
        draw_rect(r, 0, (int)(720.0f + g_cam_y), 1280, (int)(-g_cam_y) + 2, 32, 20, 14);
    draw_bg_spr(r, bg_tex, BG_SPR_VEGGIE_BG_0001, cx * -0.30f + 19.0f, -16.0f);
    draw_bg_spr(r, bg_tex, BG_SPR_VEGGIE_BG_0002, cx * -0.30f + 19.0f, -13.0f);
}

void warm_page(Sprite sprite);
void deprioritize_page(Sprite sprite);
static SDL_Renderer renderer;
static Assets art;
static bool nativeMug=false;
bool mug_select(bool);
void mug_warm(bool,bool,bool);
void psp_player_texture(const Sprite* pages,int index,SDL_Texture*& tex,SDL_Rect& src){
    if(nativeMug || pages!=art.cuphead || unsigned(index)>=sizeof heroTiles/sizeof *heroTiles)return;
    const auto& tile=heroTiles[index];
    if(auto* detailTex=actors.lookup(tile,0)){
        tex=detailTex;
        src={tile.x,tile.y,tile.w,tile.h};
    }
}
static int stage, cursor;
static DevilStream devil_stream;
static FightStream fight_stream;
void gu_fight_retry(bool plane){fight_stream.reset(art,plane);}
void open_stage_bank(const char* path);
bool stage_in_ram();
static SDL_Texture rays[6];
extern bool psp_full_fonts;
static bool mugman;
void hud_trial_character(bool);
void psp_player_hold_load(bool);
void gu_character(bool mug){
    mugman=mug;
    nativeMug=mug_select(mug);
    render_player_set_mugman(mug);
    hud_trial_character(mug);
    psp_player_hold_load(mug);
    if(mug){
        load_sprite(&renderer,"assets/hud_mm_cards.gu");
        load_sprite(&renderer,"assets/mug/super_fx_mm.gu");
    }
}

template<int N>
static void group(Sprite (&pages)[N],const char* name,int warm=0,int count=N) {
    for (int i=0;i<count;i++) {
        char path[64];
        snprintf(path,sizeof path,"assets/%s_atlas_%d.gu",name,i);
        pages[i]=load_sprite(&renderer,path,SDL_BLENDMODE_BLEND,mugman && !strcmp(name,"cuphead"));
        extern void tag_isle_sprite(SDL_Texture*,const char*,int);
        tag_isle_sprite(pages[i].tex,name,i);
        if(i<warm) warm_page(pages[i]);
    }
}

Assets& gu_art(){return art;}
void ensure_end_assets(SDL_Renderer* r,Assets& assets) {
    if(assets.end_pages[0].tex) return;
    group(assets.end_pages,"end");
    group(assets.winscreen_atlas,"winscreen");
    assets.death_card_extra=load_sprite(r,"assets/death_card_extra.gu");
    assets.winscreen_bg=load_sprite(r,"assets/winscreen_bg.gu",SDL_BLENDMODE_NONE);
}
#ifdef CUPHEAD_PSP_OPT
static Sprite treeWeapons[4];
void warm_tree_weapons(){
    // Resolve handles on load/retry, never open files in the lookahead pass.
    group(treeWeapons,"weapons");
    for(int i:{1,2})warm_page(treeWeapons[i]);
}
#endif
static void warm_scene(const char* prefix,int n){
    for(int k=0;k<n;++k){
        char path[64];
        snprintf(path,sizeof path,"assets/%s_atlas_%d.gu",prefix,k);
        warm_page(load_sprite(&renderer,path));
    }
}
void tree_window_load(const Sprite* pages);
// Called inside the retry loading screen, never during active play.
void gu_devil_retry(){
    devil_stream.valid=false;
    for(auto s:art.devil_p3)deprioritize_page(s);
    for(auto s:art.devil_bg2)deprioritize_page(s);
    for(auto s:art.devil_bg)warm_page(s);
    // Intro poses first. Stream idle frames while the intro is being drawn.
    for(int k:{19,20,0,1})warm_page(art.devil_p1[k]);
    cursor=0;
    stage=1;
    for(int k=0;k<CUPHEAD_ATLAS_PAGES;++k)warm_page(art.cuphead[k]);
    for(auto s:art.ui)warm_page(s);
    warm_page(art.explo[0]);
    warm_page(art.hud);
    scenes.intro();
}
void gu_veggies_retry(){
    reset_veggie_plan();
    for(auto page:art.carrot)deprioritize_page(page);
    for(auto page:art.onion)deprioritize_page(page);
    warm_page(art.veggies_bg);
    for(auto page:art.potato)warm_page(page);
    for(auto page:art.dirt)warm_page(page);
    for(auto page:art.ui)warm_page(page);
    for(auto page:art.cuphead)warm_page(page);
    warm_page(art.hud);
}
void warm_isle_pose(SDL_Texture*,SDL_Rect);
static void warm_pose(const Sprite* pages,const SpriteFrame& f){
    warm_isle_pose(pages[f.page].tex,{f.x,f.y,f.w,f.h});
}

#include "clown_stage.h"
#include "baroness_stage.h"
bool queue_page(Sprite sprite,bool asyncOpen);
#include "djimmi_stage.h"
#include "grim_stage.h"
#include "bee_stage.h"
#include "mermaid_stage.h"
#include "pirate_stage.h"
#include "wally_stage.h"
#include "mouse_stage.h"
#include "robot_stage.h"
#include "sally_stage.h"
#include "train_stage.h"
#include "circus_stage.h"
#include "mountain_stage.h"
// Lo que un nivel deja abierto o en memoria de particion (cache_reset).
void close_loop_film(){dunes.close();wally_stage.close();pirate_stage.close();mouse_stage_psp.close();mermaid_stage.close();robot_stage.close();sally_stage.close();train_stage.close();circus_stage.close();mountain_stage.close();}
void warm_cards(bool);
void advance_cards(const GameState&);
#ifdef CUPHEAD_LIVE
static Sprite devilCommon[3];
static unsigned devilRefresh;
#endif
// La pelea que esta por empezar, para preparar solo lo que va a salir en ella. La pone main.cpp antes de cargar.
static const GameState* upcoming=nullptr;
void gu_upcoming(const GameState* state){upcoming=state;}
void warm_weapon_icons(SDL_Renderer*,const GameState&);
static void warm_opening(unsigned id){
#ifdef CUPHEAD_LIVE
    if(id==LEVEL_DEVIL){
        devilCommon[0]=load_sprite(&renderer,"assets/weapons_atlas_1.gu");
        devilCommon[1]=load_sprite(&renderer,"assets/weapons_atlas_0.gu");
        devilCommon[2]=load_sprite(&renderer,"assets/super_fx_atlas_5.gu");
        for(auto page:devilCommon)warm_page(page);
        for(int k:{15,16})warm_page(art.devil_p1[k]);
        devilRefresh=0;
    }
#endif
    if(!plane_boss(id))mug_warm(id==LEVEL_BLIMP || id==LEVEL_SHMUP_TUTORIAL,id==LEVEL_DEVIL,id==LEVEL_FROGS);
    if(id!=LEVEL_DICE_GATE && id!=LEVEL_SHMUP_TUTORIAL)warm_cards(run_and_gun(id));
    switch(id){
#ifdef CUPHEAD_LIVE
    case LEVEL_DEVIL:
        // Refresh after the title cards, while the loading screen is up.
        if(devilExtra.bgActive)devilExtra.warmThroneBg();
        else for(auto page:art.devil_bg)warm_page(page);
        // Lava at 0 and .72 s, smoke at .20 and .95 s (render_devil.cpp).
        for(int k:{12,14,15,16,1,0,4})warm_page(art.devil_p1[k]);
        warm_page(art.cuphead[0]);
        warm_page(art.hud);
        break;
#endif
    case LEVEL_VEGGIES:
        warm_pose(art.potato,POTATO_FRAMES[POTATO_ANIMS[POTATO_INTRO].start]);
        break;
    case LEVEL_SLIME:
        warm_pose(art.slime,SLIME_FRAMES[SLIME_ANIMS[SLIME_INTRO].start]);
        break;
    case LEVEL_FROGS:
        // Refresh the opening set *after* the ten Ready pages on load and retry.
        warm_scene("weapons",3);
        for(auto bg:art.frogs_bg)warm_page(bg);
        for(int page:{1,2})warm_page(art.cuphead[page]);
        warm_pose(art.frogs,FROGS_FRAMES[FROGS_ANIMS[FS_INTRO_START].start]);
        warm_pose(art.frogs,FROGS_FRAMES[FROGS_ANIMS[FT_INTRO_FULL].start]);
        warm_pose(art.frogs,FROGS_FRAMES[FROGS_ANIMS[FS_INTRO_INIT].start]);
        warm_pose(art.frogs,FROGS_FRAMES[FROGS_ANIMS[FT_INTRO_START].start]);
        break;
    case LEVEL_FLOWER:
        warm_pose(art.flower,FLOWER_FRAMES[FLOWER_ANIMS[FL_MAN_0_INTROSTART].start]);
        break;
    case LEVEL_BLIMP:
        warm_pose(art.blimp,BLIMP_FRAMES[BLIMP_ANIMS[BL_0_INTROSTART].start]);
        break;
    case LEVEL_CLOWN:clown_stage.list=-1;ClownStage::opening();break;
    case LEVEL_BARONESS:baroness_stage.opening(upcoming);break;
    case LEVEL_DJIMMI:djimmi_loader.opening();break;
    case LEVEL_GRIM:grim_stage.opening(upcoming);break;
    case LEVEL_WALLY:wally_stage.opening(upcoming);break;
    case LEVEL_BEE:bee_stage_psp.opening(upcoming);break;
    case LEVEL_PIRATE:pirate_stage.opening(upcoming);break;
    case LEVEL_MOUSE:mouse_stage_psp.opening(upcoming);break;
    case LEVEL_MERMAID:mermaid_stage.opening(upcoming);break;
    case LEVEL_ROBOT:robot_stage.opening(upcoming);break;
    case LEVEL_SALLY:sally_stage.opening(upcoming);break;
    case LEVEL_TRAIN:train_stage.opening(upcoming);break;
    case LEVEL_CIRCUS:circus_stage.opening(upcoming);break;
    case LEVEL_MOUNTAIN:mountain_stage.opening(upcoming);break;
    }
}

void finish_pending_page();
void gu_boss_retry(unsigned id){
    cache_lazy(false);
    if(id==LEVEL_FOREST || id==LEVEL_TREE){
        finish_pending_page();
        warm_cards(true);
#ifdef CUPHEAD_PSP_OPT
        warm_tree_weapons();
#endif
        return;
    }
    if(id>LEVEL_BLIMP && !isle2_boss(id))return;
    finish_pending_page();
    for(auto& flag:actors.wanted)flag=false;
    actors.phase3=false;
    if(id==LEVEL_DEVIL){
        heads.current=heads.next=heads.ear=-1;
        for(auto& flag:attacks.wanted)flag=false;
        attacks.cursor=0;
        devilExtra.clearWanted();
        for(auto& flag:cry.wanted)flag=false;
        cry.wasFinal=false;
        gu_devil_retry();
    }else if(id==LEVEL_VEGGIES)gu_veggies_retry();
    else if(id==LEVEL_FROGS || id==LEVEL_BLIMP)gu_fight_retry(id==LEVEL_BLIMP);
    warm_opening(id);
}

void open_fast_pages(bool,bool,bool);
bool spend_prediction();
#ifdef CUPHEAD_LIVE
// Host-only A/B controls, sampled once per level. Missing file = full quality.
int liveDevilProfile;
static int devilProfile(){
    int fd=sceIoOpen("host0:/devil_ge.txt",PSP_O_RDONLY,0);
    if(fd<0)return 0;
    char s[2]{};
    int n=sceIoRead(fd,s,sizeof s);
    sceIoClose(fd);
    return n==1 && s[0]>='0' && s[0]<='7'?s[0]-'0':0;
}
#endif
void gu_level(uint8_t id) {
#ifdef CUPHEAD_LIVE
    liveDevilProfile=id==LEVEL_DEVIL?devilProfile():0;
#endif
    cache_reset();
    gu_bake_close();
    // Djimmi, Wally, Cala Maria y el Dr. Kahl traen a Mugman en sus propias hojas.
    open_fast_pages(nativeMug && !plane_boss(id),id==LEVEL_BLIMP || id==LEVEL_SHMUP_TUTORIAL,id==LEVEL_VEGGIES || id==LEVEL_FROGS
#ifdef CUPHEAD_PSP_OPT
        || id==LEVEL_BLIMP || id==LEVEL_FLOWER || id==LEVEL_TREE || id==LEVEL_FOREST || id==LEVEL_SLIME || isle2_boss(id)
#endif
    );
    cache_errors=0;
    game_log_level(int(id),mugman);
    reset_veggie_plan();
    extern void forget_sheets(Sprite*,int);
    forget_sheets(art.isle2,sizeof(art.isle2)/sizeof(*art.isle2));
    forget_sheets(art.isle2_bg,sizeof(art.isle2_bg)/sizeof(*art.isle2_bg));
    art={};
    stage=cursor=0;
    devil_stream.valid=false;
    switch(id) {
    case LEVEL_VEGGIES:
        open_stage_bank("assets/veggies.lz4");
        art.veggies_bg=load_sprite(&renderer,"assets/veggies_bg_atlas.gu");
        warm_page(art.veggies_bg);
        group(art.potato,"potato",5);
        group(art.dirt,"dirt",2);
        group(art.onion,"onion");
        group(art.carrot,"carrot");
        group(art.radish,"radish");
        warm_scene("weapons",4);
        break;
    case LEVEL_SLIME:
        open_stage_bank("assets/slime.lz4");
        group(art.slime_bg,"slime_bg",3);
        group(art.slime,"slime",11);
        break;
    case LEVEL_FROGS:
        open_stage_bank("assets/frogs.lz4");
        group(art.frogs_bg,"frogs_bg");
        group(art.frogs,"frogs");
        group(art.frogs_morph,"frogs_morph");
        art.frogs_slot=load_sprite(&renderer,"assets/frogs_slot.gu");
        art.frogs_slot_flash=load_sprite(&renderer,"assets/frogs_slot_flash.gu");
        break;
    case LEVEL_FLOWER:
        open_stage_bank("assets/flower.lz4");
        group(art.flower,"flower",25);
        group(art.flower_puff,"flower_puff",1);
        break;
    case LEVEL_DICE_GATE:
        warm_scene("dice_gate",DICE_SPR_ATLAS_PAGES);
        {extern int campaign_map_world(); if(campaign_map_world()==2) warm_page(load_sprite(&renderer,"assets/dice_gate_w2.gu"));} // la ventana, solo al pasar de la isla 2 a la 3
        break;
    case LEVEL_MAUSOLEUM:{
        Sprite pages[16];
        for(int k=mausoleum_pages(&renderer,false,pages);k--;)warm_page(pages[k]);
        mausoleum_load_audio();
        break;}
    case LEVEL_SHMUP_TUTORIAL:
        warm_scene("shmup_tut",STUT_ATLAS_PAGES);
        // The pilot and bullet animations are in group 0, before Hilda.
        group(art.blimp,"blimp",BLIMP_GROUP_COUNT[0]);
        group(art.blimp_extra,"blimp_extra",8);
        break;
    case LEVEL_BLIMP:
        open_stage_bank("assets/blimp.lz4");
        group(art.blimp,"blimp");
        group(art.blimp_extra,"blimp_extra");
        break;
    case LEVEL_CLOWN:ClownStage::load();break;
    case LEVEL_BARONESS:BaronessStage::load();break;
    case LEVEL_DJIMMI:DjimmiArt::load();break;
    case LEVEL_GRIM:GrimStage::load();break;
    case LEVEL_WALLY:wally_stage.load();break;
    case LEVEL_BEE:BeeStage::load();break;
    case LEVEL_PIRATE:pirate_stage.load();break;
    case LEVEL_MOUSE:mouse_stage_psp.load();break;
    case LEVEL_MERMAID:mermaid_stage.load();break;
    case LEVEL_ROBOT:robot_stage.load();break;
    case LEVEL_SALLY:sally_stage.load();break;
    case LEVEL_TRAIN:train_stage.load();break;
    case LEVEL_CIRCUS:circus_stage.load();break;
    case LEVEL_MOUNTAIN:mountain_stage.load();break;
    case LEVEL_FOREST:
        open_stage_bank("assets/forest.lz4");
        group(art.forest,"forest");
        group(art.forest_en,"forest_en");
        for(auto s:art.forest)warm_page(s);
        art.slime_bg[1]=load_sprite(&renderer,"assets/slime_bg_atlas_1.gu");
        warm_page(art.slime_bg[1]);
        warm_far_scenery();
#ifdef CUPHEAD_PSP_OPT
        // First wave can already need these five sheets at x=615..811.
        for(int k:{13,12,5,6,11,3,7,9,8,4})warm_page(art.forest_en[k]);
#endif
        break;
    case LEVEL_TREE:
        open_stage_bank("assets/tree.lz4");
        group(art.tree,"tree");
        group(art.tree_en,"tree_en");
        for(auto s:art.tree)warm_page(s);
        art.slime_bg[1]=load_sprite(&renderer,"assets/slime_bg_atlas_1.gu");
        warm_page(art.slime_bg[1]);
        warm_far_scenery();
        tree_window_load(art.tree);
#ifdef CUPHEAD_PSP_OPT
        {
            extern void prepare_tree_bounds();
            prepare_tree_bounds();
            // These sheets are used together at the first group of enemies.
            for(int k:{16,7,9})warm_page(art.tree_en[k]);
        }
#endif
        break;
    case LEVEL_DEVIL:
        open_stage_bank("assets/devil.lz4");
        group(art.devil_bg,"devil_bg",3);
        group(art.devil_bg2,"devil_bg2");
        group(art.devil_p1,"devil_p1",21);
        warm_page(art.devil_p1[DEVIL_P1_GROUP_FIRST[DEVIL_P1_ANIM_GROUP[DEVIL_MUGSHOT_P1]]]);
        group(art.devil_p3,"devil_p3");
        detail.open(&renderer);
        attacks.open();
        poses.reset();poses.held=poses.normal=0;
        devilExtra.open();
#ifdef CUPHEAD_LIVE
        if(liveDevilProfile==1 || liveDevilProfile==4)devilExtra.bgActive=false;
        if(liveDevilProfile==4)devilExtra.hdActive=devilExtra.propsActive=false;
        std::printf("DEVGE profile=%d bg=%d hd=%d props=%d\n",liveDevilProfile,
            devilExtra.bgActive,devilExtra.hdActive,devilExtra.propsActive);
#endif
        devilExtra.warmThroneBg();
        heads.open();
        cry.open(&renderer);
#ifdef CUPHEAD_LIVE
        std::printf("DEVDETAIL cry=%d heads=%d attacks=%d hd=%d\n",
            cry.enabled,heads.enabled,attacks.active,devilExtra.hdActive);
#endif
        scenes.open();
        art.cuphead[CUPHEAD_ATLAS_PAGES]=load_sprite(&renderer,"assets/player_scared_atlas.gu");
        break;
    }
    const bool streamed=id==LEVEL_FROGS || id==LEVEL_BLIMP;
    const bool plane=id==LEVEL_BLIMP || id==LEVEL_SHMUP_TUTORIAL || plane_boss(id);
    if(!plane) group(art.cuphead,"cuphead",streamed?0:5,CUPHEAD_ATLAS_PAGES);
    if(run_and_gun(id)) {
        group(art.rg_ui,"rg_ui");
        warm_page(load_sprite(&renderer,"assets/hud_hp_extra.gu"));
        for(int k:{0,15,16,1,2,3,4})warm_page(art.rg_ui[k]);
    }
    if(!plane)
        warm_page(load_sprite(&renderer,"assets/psp_blue_flash.gu"));
    group(art.ui,"ui",streamed?0:5);
    group(art.explo,"explo",streamed?0:1);
    art.hud=load_sprite(&renderer,"assets/hud_atlas.gu");
    if(streamed)gu_fight_retry(id==LEVEL_BLIMP);
    else warm_page(art.hud);
    if(upcoming)warm_weapon_icons(&renderer,*upcoming);
    if(plane)actors.enabled=false;
    else actors.open(mugman,id==LEVEL_DEVIL);
    warm_opening(id);
    if(id==LEVEL_DEVIL)scenes.intro();
    cover_open(id);
    if(id==LEVEL_FOREST)bake_forest_decor(&renderer,art);
}

// Reutiliza las mascaras del bosque. El GE modula el alfa sin recrear texturas por cuadro.
SDL_Texture* slime_ray_texture(SDL_Renderer*,int light,float time) {
    if(light<1 || light>6) return nullptr;
    static constexpr float opacity[]={.759f,.866f,.478f,.516f,.903f,1.0f};
    int i=light-1;
    const int anim=(i==5)?LIGHT_RAY_MASK_A:(LIGHT_RAY_MASK_A+(i==4?3:i));
    const auto& f=SLIME_BG_FRAMES[SLIME_BG_ANIMS[anim].start];
    auto* base=art.slime_bg[f.page].tex;
    if(!base) return nullptr;
    auto& ray=rays[i];
    ray=*base;
    ray.source=base;
    ray.crop={f.x,f.y,f.w,f.h};
    const Uint8 lightness=(Uint8)(opacity[i]*(32.f+6.f*sinf(time+i)));
    ray.color={lightness,lightness,(Uint8)(lightness*0.85f),255};
    ray.mode=SDL_BLENDMODE_ADD;
    return &ray;
}

bool poll_page();
bool queue_page(Sprite sprite);
bool queue_page(Sprite sprite,bool asyncOpen);

// Mismos avisos de la simulacion que phase_assets.cpp y devil_assets.cpp.
// No se descarta una textura por cambiar de fase: las salidas pueden seguir dibujandola.
static void anticipate(const GameState& state) {
#ifdef CUPHEAD_LIVE
    // Refresh only resident pages. Never force an upload or pin a GE slot.
    if(!state.level_won && state.hp>0){
        if(state.level_id==LEVEL_TREE && state.x>=7600 && state.x<11800){
            live_touch(art.tree_en[3]);
            if(state.x<10300)live_touch(art.tree_en[15]);
            if(state.x>=9400 && state.y<3300){
                live_touch(art.cuphead[0]);
                live_touch(art.cuphead[2]);
            }
        }else if(state.level_id==LEVEL_FLOWER){
            live_touch(art.cuphead[0]);
            live_touch(art.cuphead[1]);
        }else if(state.level_id==LEVEL_FROGS)live_touch(art.frogs[1]);
        else if(state.level_id==LEVEL_BLIMP)live_touch(art.blimp[22]);
    }
    if(state.level_id==LEVEL_DEVIL && (devilRefresh++ & 7u)==0 && !state.level_won && state.hp>0){
        const int phase=state.devil.boss_state;
        if(phase==9){
            // The compressed bank is in RAM, but a miss still costs a full
            // LZ4 decode. Refresh shared body, hand and demon pages instead
            // of the giant's idle loop. Never pin a GE slot.
            for(int k:{0,21,22,23,35})live_touch(art.devil_p3[k]);
        }else{
            for(auto page:devilCommon)live_touch(page);
            if(phase==10){
                for(int k:{0,1,2,32})live_touch(art.devil_p3[k]);
                live_touch(art.cuphead[3]);
            }
            if(phase==8)for(int k:{0,16,21,22})live_touch(art.devil_p3[k]);
            if(!state.devil.underground && phase<=6){
                // Smoke, fire and the throne transition share these sheets.
                for(int k:{10,12,14,15,16,28})live_touch(art.devil_p1[k]);
            }else if(phase==7 || phase==8){
                for(int k:{6,7})live_touch(art.devil_p3[k]);
            }
        }
    }
#endif
    const bool inRam=stage_in_ram();
    if(!poll_page()) return;
#ifdef CUPHEAD_LIVE_ME
    extern bool live_finish_boss_page();
    if(live_finish_boss_page())return;
#endif
    if(state.level_won && state.win_timer>=2.5f && state.level_id!=LEVEL_DICE_GATE &&
       state.level_id!=LEVEL_MAUSOLEUM && state.level_id!=LEVEL_SHMUP_TUTORIAL){
        extern void anticipate_results(const GameState&);
        anticipate_results(state);
        return;
    }
    if(state.hp<=0 && !state.level_won){
        extern void anticipate_card();
        anticipate_card();
    }
    if(actors.pump(state.level_id==LEVEL_DEVIL && state.devil.boss_state>=9))return;
    if(state.level_id==LEVEL_MAUSOLEUM){
        // La escena final se lee durante los destellos de la urna: junto con la pelea no cabe en la cache.
        MausoleumView v;
        if(!mausoleum_view(&state,&v) || !v.won)return;
        const Sprite text=load_sprite(&renderer,psp_full_fonts?"assets/fonts/full_felix_regular.gu":"assets/fonts/bitmap_felix_regular.gu");
        Sprite pages[17];
        int n=mausoleum_pages(&renderer,true,pages);
        pages[n++]=text;
        for(int k=0;k<n;++k)if(queue_page(pages[k],true))return;
        return;
    }
    if(state.level_id==LEVEL_VEGGIES){
        // Predictions run after visible draws so misses take priority.
        return;
    }
    if(state.level_id==LEVEL_FOREST || state.level_id==LEVEL_TREE){
        // Only retire the opening card once its last frame has finished.
        const bool tree=state.level_id==LEVEL_TREE;
        auto* enemies=tree?art.tree_en:art.forest_en;
        const int n=tree?TREE_EN_ATLAS_PAGES:FOREST_EN_ATLAS_PAGES;
        // draw_iris ends at 40/60 s. Reuse only its five pages until the
        // title has finished. On Retry rebuild the same opening working set.
        if(state.intro_state==INTRO_STATE_BATTLE && state.intro_timer<40.f/60.f){
            if(stage){
                stage=cursor=0;
                // Keep the stage, HUD and player resident across Retry.
                for(int i=0;i<n;++i)deprioritize_page(enemies[i]);
                for(int k:{0,15,16,1,2,3,4})warm_page(art.rg_ui[k]);
                for(auto s:art.ui)warm_page(s);
            }
            return;
        }
        if(!stage){
            for(auto s:art.ui)deprioritize_page(s);
            stage=1;
        }
        if(stage==1 && state.intro_state!=INTRO_STATE_BATTLE && platforming_intro_frame(&state)<0){
            for(auto s:art.rg_ui)deprioritize_page(s);
            stage=2;
        }
        // A RAM hit only needs decoding. Raw asynchronous reads here would
        // evict visible pages and compete with audio on the Memory Stick.
        if(inRam)return;
        // The first ladybugs and woodpeckers share pages 16, 8 and 15.
        static constexpr int order[]={16,8,15,9,10,0,1,4,7,5,3,13,11,12,14,6,2};
        static_assert(sizeof(order)/sizeof(*order)==TREE_EN_ATLAS_PAGES);
        while(cursor<(stage==1?5:n)){
            int idx=tree?order[cursor]:(cursor+9)%n;
            ++cursor;
            if(queue_page(enemies[idx],true))return;
        }

    } else if(state.level_id==LEVEL_BLIMP) {
#ifndef CUPHEAD_PSP_OPT
        BlimpView v;
        if(state.hp>0 && !state.level_won && blimp_view(&state,&v))fight_stream.blimp(art,state,v);
#endif
    } else if(state.level_id==LEVEL_DEVIL) {
        if(scenes.pump(state))return;
        // Hasta aqui estaba solo en la version de PSPLink: la normal pedia las poses cuando ya hacian falta.
        if(devil_live::lead(state,art))return;
        if(cry.pump(state.devil.boss_state==10 && !state.level_won))return;
        if(stage==1){
            const auto& idle=DEVIL_P1_ANIMS[DEVIL_P1_IDLE];
            while(cursor<idle.count){
                int page=DEVIL_P1_FRAMES[idle.start+cursor++].page;
                if(queue_page(art.devil_p1[page],true))return;
            }
            stage=0;
        }
        // Deja que los fondos y las primeras poses entren en uso antes de reciclar paginas.
        if(state.world_time<1.f) return;
        DevilUpcoming up={};
        if(!devil_upcoming(&state,&up)) return;
#ifdef CUPHEAD_LIVE
        // In the giant phase the HQ background replaces the base sheets.
        // Avoid refreshing both sets on every frame. Keep shared platforms hot.
        if(state.devil.boss_state==8 && devilExtra.bgActive){
            for(int k:{0,1,2,3})live_touch(art.devil_p3[k]);
            live_touch(art.devil_p3[35]);
        }else
#endif
        if(retain_devil_transition(art,state.devil.boss_state,devilExtra.far()))return;
        const bool changing=state.devil.boss_state==6 || state.devil.boss_state==7;
        devil_stream.plan(art,up,changing,devilExtra.bgActive);
        devilExtra.requestBg(state.devil.underground || (changing && devilExtra.far()),state.devil.hole_open);
        if(scenes.enabled && devil_stream.next==0 && devil_stream.count){
            for(int i=0;i<up.n1 && i<4;++i)
                if(up.p1[i]==DEVIL_P1_DEATH_START)devil_stream.add(scenes.pages[scene_DEATH_START[0].page]);
        }
        // Schedule optional pages only after the mandatory set. The shared
        // tail page covers the last poses of all three clips.
        if(heads.enabled && devil_stream.next==0 && devil_stream.count){
            for(int i=0;i<up.n3 && i<4;++i)heads.predict(up.p3[i],devil_stream);
        }else if(detail.enabled && devil_stream.next==0 && devil_stream.count){
            for(int i=0;i<up.n3 && i<4;++i){
                const int k=DevilDetail::clip(up.p3[i]);
                if(k<0)continue;
                for(int n=0;n<3;++n)devil_stream.add(detail.pages[k*3+n]);
                devil_stream.add(detail.pages[9]);
            }
        }
        if(devil_stream.next==0 && devil_stream.count){
            for(int i=0;i<up.n1 && i<4;++i){
                if(!devilExtra.sharpTiles(true,up.p1[i]))attacks.predict(true,up.p1[i],devil_stream);
                devilExtra.predictProp(true,up.p1[i],devil_stream);
                devilExtra.predictHd(true,up.p1[i],devil_stream);
            }
            for(int i=0;i<up.n3 && i<4;++i){
                attacks.predict(false,up.p3[i],devil_stream);
                devilExtra.predictProp(false,up.p3[i],devil_stream);
                devilExtra.predictHd(false,up.p3[i],devil_stream);
            }
        }
        while(devil_stream.next<devil_stream.count){
            const Sprite& page=*devil_stream.pages[devil_stream.next++];
            if(queue_page(page,true))return;
        }
        if(!heads.pump()){
            if(changing){
                devilExtra.pump(true);
            }else{
                static bool preferAtk=false;
                const bool queued=preferAtk?(attacks.pump() || devilExtra.pump(true))
                                           :(devilExtra.pump(true) || attacks.pump());
                if(queued)preferAtk=!preferAtk;
            }
        }
    }
}

extern bool psp_sync;
void gu_draw(const GameState& state) {
    cache_lazy(true);
#ifdef CUPHEAD_PSP_OPT
    extern void live_tree_position(int);
    if(state.level_id==LEVEL_TREE)live_tree_position(int(state.x));
#endif
    if(state.level_id==LEVEL_DJIMMI)djimmi_loader.pump(state);
    {PERF_PROF(PROF_PREP);advance_cards(state);anticipate(state);}
    auto* r=&renderer;
    r->mode=SDL_BLENDMODE_BLEND;
    {PERF_PROF(PROF_WORLD);
    gu_world_begin(state.level_id==LEVEL_FOREST || state.level_id==LEVEL_TREE);
    switch(state.level_id) {
    case LEVEL_SLIME: draw_slime_world(r,state,art); break;
    case LEVEL_FROGS: draw_frogs_world(r,state,art); break;
    case LEVEL_FLOWER: draw_flower_world(r,state,art); break;
    case LEVEL_BLIMP: draw_blimp_world(r,state,art); break;
    case LEVEL_FOREST: draw_forest_world(r,state,art); break;
    case LEVEL_TREE: draw_tree_world(r,state,art); break;
    case LEVEL_MAUSOLEUM: draw_mausoleum_world(r,state,art); break;
    case LEVEL_DICE_GATE: draw_dice_gate_world(r,state,art); break;
    case LEVEL_SHMUP_TUTORIAL: draw_shmup_tutorial_world(r,state,art); break;
    case LEVEL_DEVIL: draw_devil_world(r,state,art); break;
    case LEVEL_CLOWN: draw_clown_world(r,state,art); break;
    case LEVEL_BARONESS: draw_baroness_world(r,state,art); break;
    case LEVEL_DJIMMI: if(djimmi_art::frames)draw_djimmi_world(r,state,art); break;
    case LEVEL_GRIM: draw_grim_world(r,state,art); break;
    case LEVEL_WALLY: if(wally_art::frames)draw_wally_world(r,state,art); break;
    case LEVEL_BEE: draw_bee_world(r,state,art); break;
    case LEVEL_PIRATE: if(pirate_art::frames)draw_pirate_world(r,state,art); break;
    case LEVEL_MOUSE: if(mouse_art::frames)draw_mouse_world(r,state,art); break;
    case LEVEL_MERMAID: if(mermaid_art::frames)draw_mermaid_world(r,state,art); break;
    case LEVEL_ROBOT: if(robot_art::frames)draw_robot_world(r,state,art); break;
    case LEVEL_SALLY: if(sally_art::frames)draw_sally_world(r,state,art); break;
    case LEVEL_TRAIN: if(train_art::frames)draw_train_world(r,state,art); break;
    case LEVEL_CIRCUS: if(circus_art::sprites)draw_circus_world(r,state,art); break;
    case LEVEL_MOUNTAIN: if(mountain_art::sprites)draw_mountain_world(r,state,art); break;
    default: draw_veggies_world(r,state,art); break;
    }
    gu_world_end();
    }
#ifdef CUPHEAD_PSP_DEV
    hitbox::draw(r,state);
#endif
    g_cam_zoom=1;
    {PERF_PROF(PROF_HUD);
    draw_hud(r,state,art.hud,state.super_meter);
    draw_ui_cards(r,state,art);
    }
#ifdef CUPHEAD_PSP_OPT
    {PERF_PROF(PROF_TAIL);
    if(state.level_id==LEVEL_BARONESS)baroness_stage.anticipate(state,spend_prediction());
    if(state.level_id==LEVEL_GRIM)grim_stage.anticipate(state,spend_prediction());
    if(state.level_id==LEVEL_WALLY)wally_stage.anticipate(state,spend_prediction());
    if(state.level_id==LEVEL_BEE)bee_stage_psp.anticipate(state,spend_prediction());
    if(state.level_id==LEVEL_PIRATE)pirate_stage.anticipate(state,spend_prediction());
    if(state.level_id==LEVEL_MOUSE)mouse_stage_psp.anticipate(state,spend_prediction());
    if(state.level_id==LEVEL_MERMAID)mermaid_stage.anticipate(state,spend_prediction());
    if(state.level_id==LEVEL_ROBOT)robot_stage.anticipate(state,spend_prediction());
    if(state.level_id==LEVEL_SALLY)sally_stage.anticipate(state,spend_prediction());
    if(state.level_id==LEVEL_TRAIN)train_stage.anticipate(state,spend_prediction());
    if(state.level_id==LEVEL_CIRCUS)circus_stage.anticipate(state,spend_prediction());
    if(state.level_id==LEVEL_MOUNTAIN)mountain_stage.anticipate(state,spend_prediction());
    if(state.hp>0 && !state.level_won){
        if(state.level_id==LEVEL_BLIMP && spend_prediction()){
            BlimpView v;
            if(blimp_view(&state,&v))fight_stream.blimp(art,state,v);
        }else if(state.level_id==LEVEL_CLOWN){
            if(spend_prediction())clown_stage.anticipate(state);
        }else if(state.level_id==LEVEL_DJIMMI){
            if(spend_prediction())djimmi_loader.anticipate(state);
        }else if(state.level_id==LEVEL_FLOWER || state.level_id==LEVEL_SLIME){
            spend_prediction();
        }else if(state.level_id==LEVEL_FOREST && stage==2 && stage_in_ram()){
            extern bool live_warm_cached(Sprite);
            extern void live_touch(Sprite);
            if(state.x<900)for(int k:{13,12,5,6,11})live_touch(art.forest_en[k]);
            // Forest Follies has its own atlas numbering and a longer approach to the goal.
            static const struct {float x; const Sprite& page;} forestLead[]={
                {-460,art.forest_en[13]},{-400,art.forest_en[12]},{-320,art.forest[3]},
                {-200,art.forest_en[5]},{-100,art.forest_en[6]},{0,art.forest_en[11]},
                {50,art.forest_en[3]},{110,art.forest_en[7]},{170,art.forest_en[9]},
                {230,art.forest_en[8]},{290,art.forest_en[4]},{410,art.forest[10]},
                {1300,art.forest[7]},{1500,art.forest_en[5]},
                {1650,art.forest_en[8]},{1760,art.forest_en[3]},{1900,art.forest_en[0]},
                {2050,art.forest_en[10]},{2200,art.forest_en[14]},{2400,art.forest_en[1]},
                {2950,art.forest[0]},{3250,art.forest_en[6]},{3410,art.forest_en[11]},
                {3550,art.forest[12]},{3730,art.forest_en[4]},{3920,art.forest_en[7]},
                {4160,art.forest[14]},{4550,art.forest[11]},{4700,art.forest_en[2]},
                {17900,treeWeapons[0]},{18100,treeWeapons[1]},{18300,treeWeapons[2]},
                {22400,art.rg_ui[4]},{22550,art.rg_ui[5]},{22700,art.rg_ui[6]},
                {22850,art.rg_ui[7]},{23000,art.rg_ui[8]},{23150,art.rg_ui[9]},
                {23250,art.rg_ui[10]},{23350,art.rg_ui[11]},{23450,art.rg_ui[12]},
                {23550,art.rg_ui[13]},{23650,art.rg_ui[14]},
                {23750,art.rg_ui[15]},{23850,art.rg_ui[16]}};
            constexpr int count=int(sizeof(forestLead)/sizeof(*forestLead));
            while(cursor<count && state.x>forestLead[cursor].x+1550.f)++cursor;
            if(cursor<count && state.x>=forestLead[cursor].x &&
               live_warm_cached(forestLead[cursor].page))++cursor;
        }else if(state.level_id==LEVEL_TREE && stage==2 && stage_in_ram()){
            extern bool live_warm_cached(Sprite);
            // Keep the two opening sheets until their next use without
            // decoding a whole page on the critical approach to the climb.
            extern void live_touch(Sprite);
            if(state.x<1700){
                live_touch(art.tree_en[3]);
                live_touch(art.tree_en[0]);
            }
            if(state.x>=17300 && state.x<20060)live_touch(art.rg_ui[10]);
            if(state.x<6150)live_touch(art.tree[3]);
            if(state.x<7700)live_touch(art.tree[9]);
            if(state.x>=6350 && state.x<8650)live_touch(art.tree[10]);
            if(state.x>=6750 && state.x<9100)live_touch(art.tree[1]);
            if(state.x>=7300 && state.x<9580)live_touch(art.tree[6]);
            if(state.x>=7750 && state.x<9160)live_touch(art.tree_en[13]);
            if(state.x>=8050 && state.x<9100)live_touch(art.tree_en[5]);
            if(state.x>=8700 && state.x<10400)live_touch(art.tree_en[7]);
            if(state.x>=9260 && state.x<10500 && state.y<1600){
                live_touch(art.tree_en[12]);
                live_touch(art.tree_en[10]);
            }
            if(state.x>=9670 && state.x<10480 && state.y<1600)
                live_touch(art.tree_en[14]);
            // Refresh the recurring sheet, not every predicted page: the
            // latter displaced both player poses during the first ascent.
            if(state.x>=9800 && state.x<10750 && state.y<1800)
                live_touch(art.tree_en[1]);
            // Keep recurring sheets warm only during the climb.
            if(state.x>=10100 && state.x<11350 && state.y<5500){
                if(state.y<2450)for(int k:{0,3,9})live_touch(art.tree_en[k]);
                else if(state.y<3250)for(int k:{7,12})live_touch(art.tree_en[k]);
            }
            // One forward pass per attempt, only pages already in compressed RAM.
            static const struct {float x; const Sprite& page;} lead[]={
                {-400,art.tree_en[16]},{-100,art.tree_en[7]},{-50,art.tree_en[9]},
                {0,art.tree_en[3]},{0,art.tree_en[0]},
                {60,art.tree_en[8]},{120,art.tree_en[10]},
                {260,art.tree_en[12]},{420,art.tree_en[1]},{580,art.tree_en[15]},
                {710,art.tree_en[4]},{850,art.tree_en[5]},{960,art.tree_en[3]},
                {1100,art.tree_en[13]},
                {3200,art.tree_en[6]},{3400,art.tree_en[2]},{3700,art.tree_en[14]},
                {5200,art.tree[3]},{5900,art.tree[9]},
                // Allow several frames per sheet before the climb.
                {6350,art.tree[10]},{6750,art.tree[1]},{7300,art.tree[6]},
                {7750,art.tree_en[13]},{8050,art.tree_en[5]},
                // Recheck the terrain after enemy uploads have rotated the cache.
                {8250,art.tree[1]},{8500,art.tree[6]},{8700,art.tree_en[7]},
                {8770,art.tree[1]},{9020,art.tree_en[2]},{9120,art.tree_en[15]},
                {9200,art.tree_en[9]},{9260,art.tree_en[12]},{9400,art.tree_en[10]},
                {9540,art.tree_en[11]},{9670,art.tree_en[14]},{9750,art.tree_en[6]},
                {9850,art.tree_en[7]},{9960,art.tree_en[12]},
                {10050,art.tree_en[3]},{10100,art.tree_en[0]},
                // Two enemy pairs appear together as the camera starts scrolling up.
                {10110,art.tree_en[1]},{10120,art.tree_en[2]},{10140,art.tree_en[16]},
                {10160,art.tree_en[8]},{10180,art.tree_en[5]},
                // Last encounter first uses several weapon sheets around x=18500.
                {16000,art.tree[9]},{17300,art.rg_ui[10]},
                {17800,treeWeapons[1]},{17950,treeWeapons[2]},
                {18100,treeWeapons[0]},{18250,treeWeapons[3]},
                {18700,art.rg_ui[10]},{19000,art.rg_ui[8]},
                {19200,art.rg_ui[9]},{19400,art.rg_ui[11]}};
            constexpr int limit=int(sizeof(lead)/sizeof(*lead));
            // Do not decode expired predictions if the player outruns the queue.
            while(cursor+1<limit && state.x>lead[cursor].x+1300.f)++cursor;
            // Recheck the whole group until visible. A slow frame can skip
            // a one-shot prediction, and each group is drawn in a single tick.
            bool groupReady=true;
            if(state.x>=7350 && state.x<9050){
                groupReady=live_warm_cached(art.tree[1]) &&
                           live_warm_cached(art.tree[0]);
            }else if(state.x>=9050 && state.x<10500 && state.y<1600){
                groupReady=live_warm_cached(art.tree_en[13]) &&
                           live_warm_cached(art.tree_en[6]) &&
                           live_warm_cached(art.tree_en[14]);
            }
            if(groupReady && cursor<limit && state.x>=lead[cursor].x &&
               live_warm_cached(lead[cursor].page))++cursor;
        }
    }
    }
#endif
    if((state.level_id==LEVEL_VEGGIES || state.level_id==LEVEL_FROGS) &&
       state.hp>0 && !state.level_won && spend_prediction()){
        if(state.level_id==LEVEL_VEGGIES)anticipate_veggies(art,state);
        else {
            FrogsView v;
            if(frogs_view(&state,&v))fight_stream.frogs(art,state,v);
        }
    }
    cache_idle(psp_sync);
    if(state.level_id==LEVEL_FLOWER && !state.level_won && state.hp>0){
        const auto* fx=flower_pollen_fx(&state);
        if(fx && fx->remaining>0.f)gu_pollen_effect(fx->remaining);
    }
}
