#include "island.h"
#include "boot_log.h"
#include "world1_native_sheets.h"
#include <pspiofilemgr.h>
#include <pspsysmem.h>
bool protect_map_page(Sprite);
void release_map_pages();
#include "isle_stream.h"
#include ".isle/lang.h"
#include ".isle/shop_atlas.h"
#include "../../shared/isle1_dialogue.h"
#include "../../shared/isle_npc.h"
extern void campaign_play_map_track(const char*,float=.22f);
namespace {
struct W1MapTab {
    int block=-1;
    const unsigned char* open(const char* path,unsigned bytes){
        close();
        const int f=sceIoOpen(path,PSP_O_RDONLY,0);
        if(f<0){boot_log(path);return nullptr;}
        block=sceKernelAllocPartitionMemory(PSP_MEMORY_PARTITION_USER,"w1_tab",PSP_SMEM_Low,bytes,nullptr);
        auto* data=block>=0?static_cast<unsigned char*>(sceKernelGetBlockHeadAddr(block)):nullptr;
        const int got=data?sceIoRead(f,data,bytes):0;
        sceIoClose(f);
        if(!data || got!=int(bytes)){boot_log(path);close();return nullptr;}
        return data;
    }
    void close(){
        if(block>=0)sceKernelFreePartitionMemory(block);
        block=-1;
    }
};
W1MapTab g_w1_tabs[3];
const SpriteFrame* g_w1_ent_f=nullptr;
const SpriteFrame* g_w1_obs_f=nullptr;
const uint16_t* g_w1_wat_starts=nullptr;
const uint16_t* g_w1_wat_counts=nullptr;
const SpriteFrame* g_w1_wat_cells=nullptr;
void w1_tables_open(){
    if(g_w1_ent_f && g_w1_obs_f && g_w1_wat_cells)return;
    g_w1_ent_f=reinterpret_cast<const SpriteFrame*>(g_w1_tabs[0].open("assets/w1_ent_nat.tab",W1_NAT_ENT_TAB_BYTES));
    g_w1_obs_f=reinterpret_cast<const SpriteFrame*>(g_w1_tabs[1].open("assets/w1_obs_nat.tab",W1_NAT_OBS_TAB_BYTES));
    const auto* w=g_w1_tabs[2].open("assets/w1_wat_nat.tab",W1_NAT_WAT_TAB_BYTES);
    if(w){
        g_w1_wat_starts=reinterpret_cast<const uint16_t*>(w);
        g_w1_wat_counts=g_w1_wat_starts+W1_NAT_WAT_FRAMES;
        g_w1_wat_cells=reinterpret_cast<const SpriteFrame*>(w+W1_NAT_WAT_FRAMES*4);
    }
}
void w1_tables_close(){
    for(auto& t:g_w1_tabs)t.close();
    g_w1_ent_f=g_w1_obs_f=g_w1_wat_cells=nullptr;
    g_w1_wat_starts=g_w1_wat_counts=nullptr;
}
char npc_dyn_buf[256];
const char* npc_dyn_ptrs[2];
WorldMapAssets art;
EquipMenuAssets gear;
EquipMenuState equip;
ShopSceneState shop;
MapContractState note;
uint8_t card,npc,page,pages;
float card_t;
uint8_t map_titles; // idioma con el que se cargaron los titulos
MapReady ready;
uint8_t readyWant;  // MapReady::Use que faltan por comprobar.
uint8_t readySpot;  // Entrada o personaje para el que ya se comprobo.
void ready_list(){
    auto& r=island.r;
    ready={};
    // De lo que menos urge a lo que mas: si no caben todas, la cache suelta las primeras.
    ready.add(gear.atlas[0],MapReady::Equip);
    ready.add(title_font(r,art.fonts.tex[BMF_FELIX_REGULAR],"felix_regular"),MapReady::Talk|MapReady::Card);
    ready.add(title_font(r,art.fonts.tex[BMF_MEMPHIS_MEDIUM],"memphis_medium"),MapReady::Card);
    ready.add(art.card_title[art.world==3?10:art.world==2?5:0],MapReady::Card);
    ready.add(art.card_fader,MapReady::Card);
    ready.add(art.card_bg,MapReady::Card);
    readyWant=readySpot=0;
}
const char* speaker;
const char*const* lines;
void talk(uint8_t id){
    auto&i=island;
    auto&p=i.slot();
    npc=id;
    page=0;
    switch(id){
    case MAP_NPC_APPLE:{
        bool got=p.map_flags&MAP_FLAG_MAC_COIN;
        speaker="MAC";lines=got?MAC_W1_GOTCOIN:MAC_W1_NOCOIN;pages=got?4:5;
        break;
    }
    case MAP_NPC_MONEYMAN:{
        bool all=(p.map_flags&MAP_FLAG_HIDDEN_COIN)!=0;
        speaker="QUINT";lines=all?QUINT_W1_COINS:QUINT_W1_STD;pages=all?3:5;
        break;
    }
    case MAP_NPC_AXEMAN:
        speaker="CHIP";lines=isle1_contracts_count(p)>=5?CHIP_W1_DONE:CHIP_W1_STD;pages=4;
        break;
    case MAP_NPC_CANTEEN:
        speaker="CANTEEN HUGHES";
        lines=p.shmup_tut_cleared?CANTEEN_W1_POST:CANTEEN_W1_PRE;
        pages=p.shmup_tut_cleared?7:2;
        if(p.shmup_tut_cleared && !(p.map_flags&MAP_FLAG_CANTEEN_SPOKEN)){
            const auto prev=p;
            p.map_flags|=MAP_FLAG_CANTEEN_SPOKEN;
            i.remember();
            if(i.save_error) p=prev;
        }
        break;
    case MAP_NPC_FISHGIRL:
        speaker="ANGEL";lines=p.mausoleum1_cleared?ANGEL_W1_POST:ANGEL_W1_PRE;
        pages=p.mausoleum1_cleared?4:6;
        break;
    default:{
        int count=0;
        if(isle_npc_open(id,p,speaker,lines,count,npc_dyn_buf,sizeof npc_dyn_buf,npc_dyn_ptrs))
            pages=(uint8_t)count;
        else
            npc=0;
        break;
    }
    }
}
int launch(uint8_t e){
    // Indices in the PSP fight table. House and shop run outside GameState.
    static const int levels[]={-1,0,1,2,4,3,-1,6,7,-1,8,9,10,
        12,13,11,14,16,21,-1,-1,-1,-1,10, // isla 2: Baronesa, Djimmi, Beppi, Grim, Wally, Funfair Fever y King Dice
        15,17,23,18,20,19,24,-1,22,-1,-1,-1,-1}; // isla 3: Rumor, Brineybeard, Sally, Werner, Dr. Kahl, Cala Maria, Phantom Express y Rugged Ridge
    static const int check[]={-1,0,1,4,2,3,-1,5,6}; // ChecklistWorld1Idx, solo la isla 1
    static_assert(sizeof(levels)/sizeof(levels[0])==MAP_ENTRY_COUNT);
    if(!e || e>=sizeof(levels)/sizeof(levels[0])) return FRONT_WAIT;
    auto&i=island;
    i.entry=e;
    card=0;
    float x,y;
    if(map_entry_return_pos(e,&x,&y)) isle_place(&i.map,x,y);
    if(e<sizeof(check)/sizeof(check[0]) && check[e]>=0)record_level_played(i.slot(),check[e]);
    record_isle2_played(i.slot(),map_entry_isle2_level(e));
    record_isle3_played(i.slot(),map_entry_isle3_level(e));
    if(levels[e]>=0)audio_play_sfx(*i.audio,art.sfx_card_confirm,.75f);
    iris_close();
    i.remember();
    if(e==MAP_ENTRY_HOUSE)i.enter(House,kettle_intro_done(i.slot())?2:0);
    else if(map_entry_is_shop(e))i.enter(Shop);
    // MapSceneLoader: la casa del dado de la entrada lleva directo a la isla anterior
    else if(e==MAP_ENTRY_DIE_HOUSE_1){if(i.travel(1))i.enter(World);}
    else if(e==MAP_ENTRY_DIE_HOUSE_3){if(i.travel(2))i.enter(World);}
    else if(levels[e]<0)i.enter(World);
    else {
        i.enter(Playing);
        return levels[e];
    }
    return FRONT_WAIT;
}
}
const SpriteFrame* w1_nat_ent_frames(){return g_w1_ent_f;}
const SpriteFrame* w1_nat_obs_frames(){return g_w1_obs_f;}
const uint16_t* w1_nat_wat_starts(){return g_w1_wat_starts;}
const uint16_t* w1_nat_wat_counts(){return g_w1_wat_counts;}
const SpriteFrame* w1_nat_wat_cells(){return g_w1_wat_cells;}
void w1_nat_set_scale(Sprite* pages,int n){
    for(int i=0;i<n;++i)if(pages[i].tex)pages[i].tex->u_scale=pages[i].tex->v_scale=0.375f;
}
void map_load(){
    auto&i=island;
    auto&p=i.slot();
    // World and shop share the cache without a full scene reset.
    release_map_pages();
    w1_tables_open();
    lang_set(i.menu.language);map_titles=lang_current();
    worldmap_load_assets(&i.r,art,i.save().is_mugman,profile_map_world(p));
    equip_menu_load_assets(&i.r,gear);
    ready_list();
    equip={};card=npc=0;
#ifdef CUPHEAD_LIVE
    extern void live_map_bank();
    live_map_bank();
#endif
    if(i.scene==Shop){
        room_tab_preload(1);
        for(int j=0;j<SHOP_SPR_ATLAS_PAGES;j++){
            char path[48];
            snprintf(path,sizeof path,"assets/shop_nat_atlas_%d.gu",j);
            warm_page(load_sprite(&i.r,path,SDL_BLENDMODE_BLEND));
        }
        preload(art.card_coin);
        shop_scene_open(shop,p.coins,slot_owned_weapons(p),p.owned_charms);
    }else{
        // Antes que el terreno: con Mugman sobra una hoja y se suelta la mas antigua, la del menu de equipo.
        // Si hay contrato sale nada mas llegar y pide las suyas; lo demas entra despues (map_prefetch).
        if(i.pending)preload(art.contract_pages);
        else for(int k=0;k<ready.count;++k)warm_page(ready.list[k]);
        warm_world(i.r,art);
        // Verify the rotating sets while the loading screen is still active.
        // Isla 1 nativa 3/8 usa 4 hojas de agua + 5 entidades + 2 obstaculos + 1 map_ui_common_nat (+ 1 titulos) = 13 hojas fijas.
        const int wanted=art.world!=1?worldmap_isle_pages(art.world):(W1_WAT_PAGES+W1_ENT_PAGES+W1_OBS_ATLAS_PAGES);
        const int first_title=art.world==3?10:art.world==2?5:0;
        int water=0,coins=0,icons=0;
        for(int pass=0;pass<3;++pass){
            water=coins=icons=0;
            if(art.world==1){
                for(auto page:art.wat_pages)water+=protect_map_page(page);
                for(auto page:art.ent_pages)water+=protect_map_page(page);
                for(auto page:art.obs_pages)water+=protect_map_page(page);
            }else{
                for(auto page:art.isle_pages)water+=protect_map_page(page);
            }
            for(auto page:art.card_coin)coins+=protect_map_page(page);
            if(!art.card_title_language) protect_map_page(art.card_title[first_title]);
            for(auto page:{art.glyph_box,art.glyph_tail,art.glyph_circle})
                icons+=protect_map_page(page);
            if(water==wanted && coins==16 && icons==3)break;
            if(pass<2)sceKernelDelayThread(50000);
        }
        char msg[80];
        snprintf(msg,sizeof msg,"map: water=%d coins=%d icons=%d",water,coins,icons);
        boot_log(msg);
        if(i.pending==MAUSOLEUM_NOTE) worldmap_notif_start(note,MAP_NOTIF_SUPER_I);
        else if(i.pending) worldmap_contract_start(note,i.pending-1);
        i.pending=0;
        worldmap_begin_unlock_check(i.obs,i.map,profile_unlocked_gates(p));
    }
}
void release_g_shop_audio();
void map_free(){
    release_g_shop_audio();
    w1_tables_close();
    worldmap_free_assets(art);
    equip_menu_free_assets(gear);
    art={};gear={};equip={};note={};
}
int map_step(const MenuInput&m,const InputState& pad,unsigned edge){
    auto&i=island;
    auto&p=i.slot();
    auto&a=*i.audio;
    if(i.scene==Shop){
        if(shop_scene_update(shop,m,step,a,gear,.85f)){
            const auto prev=p;
            const auto prev_shop=shop.shop;
            p.coins=shop.shop.coins;p.owned_weapons=shop.shop.owned_weapons;
            p.owned_charms=shop.shop.owned_charms;
            i.remember();
            if(i.save_error){
                p=prev;
                shop.shop=prev_shop;
            }
        }
        if(shop.exit_requested
#ifdef CUPHEAD_PSP_DEV
                || (edge&PSP_CTRL_SELECT)
#endif
               )i.enter(World);
        return FRONT_WAIT;
    }
    if(note.active){
        worldmap_contract_update(note,m.confirm,step,a,art);
        if(!note.active)readyWant=MapReady::Card;
        return FRONT_WAIT;
    }
    if(worldmap_step_unlock_anim(i.obs,i.map,a,art,step))return FRONT_WAIT;
    if(equip.open){
        if(equip_menu_update(equip,m,step,a,gear,.85f)==EQUIP_ACT_WEAPONS_CHANGED){
            const auto prev=p;
            slot_set_shots(p,equip.shot_a,equip.shot_b);
            p.equipped_super=equip.super_art;p.equipped_charm=equip.charm;
            i.remember();
            if(i.save_error){
                p=prev;
                equip.shot_a=p.shot_a;equip.shot_b=slot_shot_b(p);
                equip.super_art=p.equipped_super;equip.charm=p.equipped_charm;
            }
        }
        return FRONT_WAIT;
    }
    if(npc){
        if(m.back)npc=0;
        else if(m.confirm && ++page>=pages){
            if(npc==MAP_NPC_APPLE && !(p.map_flags&MAP_FLAG_MAC_COIN)){
                const auto prev=p;
                p.map_flags|=MAP_FLAG_MAC_COIN;p.coins+=3;
                i.remember();
                if(i.save_error) p=prev;
                else worldmap_notif_start(note,MAP_NOTIF_THREE_COINS);
            }else if(npc==MAP_NPC_CANTEEN && p.shmup_tut_cleared && !p.plane_bomb_unlocked){
                const auto prev=p;
                p.map_flags|=MAP_FLAG_CANTEEN_SPOKEN;
                p.plane_bomb_unlocked=true;
                i.remember();
                if(i.save_error) p=prev;
                else worldmap_notif_start(note,MAP_NOTIF_CANTEEN);
            }else if(npc>=MAP_NPC_CIRCUSGIRL){
                const auto prev=p;
                const IsleNpcOutcome o=isle_npc_finish(npc,p);
                if(o.dirty){
                    i.remember();
                    if(i.save_error) p=prev;
                }
                if(!o.dirty || !i.save_error){
                    if(o.dirty) profile_sync_filters(i.menu,i.progress);
                    if(o.play_barbershop) campaign_play_map_track("barbershop",.22f);
                    else if(o.music_changed) campaign_play_map_track(profile_piano_enabled(p)?"world3_piano":"world3",.18f);
                    if(o.notif) worldmap_notif_start(note,o.notif);
                }
            }
            npc=0;
        }
        return FRONT_WAIT;
    }
    if(card){
        card_t+=step;
        if(m.back){card=0; audio_play_sfx(a,art.sfx_card_back,.7f);}
        else if(m.confirm)return launch(card);
        else if(map_entry_has_difficulty(card)){
            auto old=i.difficulty;
            if(m.left && old)i.difficulty--;
            if(m.right && old<(profile_expert_unlocked(p)?2:1))i.difficulty++;
            if(old!=i.difficulty)audio_play_sfx(a,art.sfx_card_move,.7f);
        }
        return FRONT_WAIT;
    }
#ifdef CUPHEAD_PSP_DEV
    // En Casual se sale desde la pausa.
    if(edge&PSP_CTRL_SELECT){i.remember();i.enter(Title,1);return FRONT_WAIT;}
#endif
#ifdef CUPHEAD_PSP_DEV
    // Edicion de pruebas: Cuadrado salta a la isla siguiente (1, 2, 3, 1...) sin pasar por la casa del dado.
    if(edge&PSP_CTRL_SQUARE){if(i.travel(profile_map_world(p)%3+1,true))i.enter(World);return FRONT_WAIT;}
#endif
    if(edge&PSP_CTRL_TRIANGLE){
        preload(gear.atlas);
        equip_menu_open(equip,p.shot_a,slot_shot_b(p),p.equipped_super,p.equipped_charm,
                        slot_owned_weapons(p),p.owned_charms,p.unlocked_supers);
        return FRONT_WAIT;
    }
    MapInput move={pad.move_x,pad.move_y};
    isle_step(&i.map,&move,step,profile_unlocked_gates(p));
    worldmap_play_step_sfx(a,art,i.map);
    if(i.map.world==2 && i.map.hidden && !(p.npc_flags&NPC_FLAG_W2_SHORTCUT)){
        const auto prev=p;
        p.npc_flags|=NPC_FLAG_W2_SHORTCUT;
        i.remember();
        if(i.save_error) p=prev;
    }
    if(!profile_map_coin_taken(p) && map_at_hidden_coin(&i.map)){
        const auto prev=p;
        profile_take_map_coin(p);i.remember();
        if(i.save_error) p=prev;
        else worldmap_notif_start(note,MAP_NOTIF_COIN);
    }else if(m.confirm){
        uint8_t e=worldmap_entry_at(i.map);
        if(!e) talk(map_npc_at(&i.map));
        else {
            if(map_titles!=lang_current()){map_titles=lang_current();worldmap_load_titles(&i.r,art);ready_list();}
            warm_card(art,e);
            card=e;i.difficulty=1;card_t=0;
            audio_play_sfx(a,art.sfx_card_move,.72f);
        }
    }
    return FRONT_WAIT;
}

// Un cuadro del mapa sin otra lectura en marcha (FrontStream): trae de vuelta lo que falte, de una en una. Solo se mira
// al llegar a una entrada o a un personaje y al cerrar un aviso, para no pelear por la cache con el terreno.
void map_prefetch(){
    const uint8_t entry=worldmap_entry_at(island.map),talker=entry?0:map_npc_at(&island.map);
    const uint8_t spot=entry?entry:talker?talker|0x80:0;
    if(spot!=readySpot){readySpot=spot;readyWant|=entry?MapReady::Card:talker?MapReady::Talk:0;}
    if(!readyWant || note.active)return;
    for(int k=ready.count;k--;)
        if((ready.use[k]&readyWant) && ready.list[k].tex->slot<0 && queue_page(ready.list[k],true))return;
    // Un titulo traducido va suelto: el de la entrada que se tiene delante.
    if(art.card_title_language && entry && map_entry_has_difficulty(entry)){
        const Sprite title=art.card_title[entry>=MAP_ENTRY_BARONESS?map_entry_title(entry):entry-1];
        if(title.tex && title.tex->slot<0 && !title.tex->source && queue_page(title,true))return;
    }
    readyWant=0;
}
bool map_can_pause(){
    return !card && !npc && !note.active && !equip.open && island.obs.active_gate<0;
}
void map_draw(){
    auto&i=island;auto&p=i.slot();auto*r=&i.r;auto&s=i.map;
    if(i.scene==Shop){shop_scene_render(r,shop,gear,art);return;}
    const int contracts=isle1_contracts_count(p);
    if(s.world!=1)worldmap_render_isle(r,s,art,profile_isle_view(p),&i.obs,false,false);
    else worldmap_render(r,s,art,nullptr,false,false,p.root_pack_cleared,p.slime_cleared,
        p.best_root_pack_grade,p.best_slime_grade,p.frogs_cleared,p.best_frogs_grade,
        p.blimp_cleared,p.best_blimp_grade,p.flower_cleared,p.best_flower_grade,
        p.map_flags&MAP_FLAG_HIDDEN_COIN,p.forest_cleared,p.tree_cleared,
        profile_isle1_unlocked_gates(p),p.best_forest_grade,p.best_tree_grade,&i.obs,
        p.contracts_mask,p.expert_mask,p.mausoleum1_cleared,contracts>=5||p.die_house_cleared);
    worldmap_draw_coin_hud(r,art,p.coins,profile_contracts_count(p),s.world_time);
    if(note.active)worldmap_draw_contract(r,note,art,&gear);
    else if(npc)worldmap_draw_dialogue(r,s,art,npc,speaker,lines[page],s.world_time,contracts>=5);
    else if(card)worldmap_draw_difficulty_card(r,art,card,i.difficulty,profile_expert_unlocked(p),
        card_t,map_entry_coins(p,card));
    else if(equip.open)equip_menu_render(r,equip,gear,i.save().is_mugman,&p);
    else worldmap_draw_entry_prompt(r,s,art);
}
