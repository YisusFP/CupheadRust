#include "live.h"
#ifdef CUPHEAD_LIVE
#include "live_tape.h"
#endif
#include "island.h"
#include "quick_setup.h"
#include "isle_stream.h"
#include ".isle/render.h"
#include ".isle/bitmap_font.h"
#include ".isle/native_fonts.h"
extern bool psp_full_fonts;
bool queue_page(Sprite,bool);


namespace {
EndScreenState finish;
bool recorded;
int result_cursor;
uint8_t coins;
ChallengeDeath fallen;        // lo que costo la ultima muerte (modo 1 HP)
BitmapFontBank notice_fonts;
uint8_t isle2_level(uint8_t id){
    switch(id){
    case LEVEL_BARONESS:return ISLE2_BARONESS;
    case LEVEL_DJIMMI:return ISLE2_DJIMMI;
    case LEVEL_CLOWN:return ISLE2_CLOWN;
    case LEVEL_GRIM:return ISLE2_GRIM;
    case LEVEL_WALLY:return ISLE2_WALLY;
    case LEVEL_CIRCUS:return ISLE2_CIRCUS;
    case LEVEL_FUNHOUSE:return ISLE2_FUNHOUSE;
    default:return ISLE2_NONE;
    }
}
uint8_t isle3_level(uint8_t id){
    switch(id){
    case LEVEL_BEE:return ISLE3_BEE;
    case LEVEL_PIRATE:return ISLE3_PIRATE;
    case LEVEL_SALLY:return ISLE3_SALLY;
    case LEVEL_MOUSE:return ISLE3_MOUSE;
    case LEVEL_ROBOT:return ISLE3_ROBOT;
    case LEVEL_MERMAID:return ISLE3_MERMAID;
    case LEVEL_TRAIN:return ISLE3_TRAIN;
    case LEVEL_HARBOUR:return ISLE3_HARBOUR;
    case LEVEL_MOUNTAIN:return ISLE3_MOUNTAIN;
    default:return ISLE3_NONE;
    }
}
uint8_t isle4_level(uint8_t id){
    if(profile_map_world(island.slot())!=4)return ISLE4_NONE;
    return id==LEVEL_DEVIL?ISLE4_DEVIL:ISLE4_NONE;
}
void win(const GameState& s){
    auto&i=island;
    if(recorded||i.quick)return;
    auto&p=i.slot();auto&sl=i.save();
    uint8_t grade=finish.target_grade+1;
    uint16_t time=(uint16_t)std::max(1,(int)s.fight_time);
    const bool hard=s.difficulty==2,contract=s.difficulty!=0;
    const unsigned before=p.contracts_mask,before2=p.isle2.contracts,before3=p.isle3.contracts;
    const uint8_t supers=p.unlocked_supers;
    switch(s.level_id){
    case LEVEL_VEGGIES:record_root_pack_win(sl,p,grade,time,hard,contract);break;
    case LEVEL_SLIME:record_slime_win(sl,p,grade,time,hard,contract);break;
    case LEVEL_FROGS:record_frogs_win(sl,p,grade,time,hard,contract);break;
    case LEVEL_FLOWER:record_flower_win(sl,p,grade,time,hard,contract);break;
    case LEVEL_BLIMP:record_blimp_win(sl,p,grade,time,hard,contract);break;
    case LEVEL_TREE: case LEVEL_FOREST:
        record_platforming_win(sl,p,s.level_id==LEVEL_TREE,coins,grade,time);break;
    case LEVEL_MAUSOLEUM:record_mausoleum1_win(sl,p);break;
    case LEVEL_MAUSOLEUM_2: case LEVEL_MAUSOLEUM_3:record_later_mausoleum_win(sl,p,mausoleum_isle(s.level_id));break;
    case LEVEL_SHMUP_TUTORIAL:record_shmup_tut_win(sl,p);break;
    default:
        if(isle2_level(s.level_id)!=ISLE2_NONE)record_isle2_win(sl,p,isle2_level(s.level_id),grade,time,hard,contract,coins);
        else if(isle3_level(s.level_id)!=ISLE3_NONE)record_isle3_win(sl,p,isle3_level(s.level_id),grade,time,hard,contract,coins);
        else if(isle4_level(s.level_id)!=ISLE4_NONE)record_isle4_win(sl,p,isle4_level(s.level_id),grade,time,hard);
        else return;
    }
    const unsigned earned=p.contracts_mask & ~before,earned2=p.isle2.contracts & ~before2,earned3=p.isle3.contracts & ~before3;
    if(earned)i.pending=1+__builtin_ctz(earned);
    if(earned2)i.pending=6+__builtin_ctz(earned2);
    if(earned3)i.pending=11+__builtin_ctz(earned3);
    if(p.unlocked_supers!=supers)i.pending=MAUSOLEUM_NOTE+mausoleum_isle(s.level_id);
    i.remember();
    recorded=true;
}
// Lo que piden result_sounds y ensure_win_ui_assets al abrir la pantalla.
const char* const result_audio[]={
    "assets/audio/sfx_win_time_loop.wav","assets/audio/sfx_win_time_end.wav",
    "assets/audio/sfx_win_tick_01.wav","assets/audio/sfx_win_tick_02.wav",
    "assets/audio/sfx_win_chalk_01.wav","assets/audio/sfx_win_chalk_02.wav",
    "assets/audio/sfx_win_ping_01.wav","assets/audio/sfx_win_ping_02.wav",
    "assets/audio/vo_results_new_record.wav","assets/audio/vo_results_perfect_score.wav",
};
void result_sounds(){
    auto&b=island.clips;
    b.sfx_win_time_loop=load_wav("assets/audio/sfx_win_time_loop.wav");
    b.sfx_win_time_end=load_wav("assets/audio/sfx_win_time_end.wav");
    b.sfx_win_tick[0]=load_wav("assets/audio/sfx_win_tick_01.wav");
    b.sfx_win_tick[1]=load_wav("assets/audio/sfx_win_tick_02.wav");
    b.sfx_win_chalk[0]=load_wav("assets/audio/sfx_win_chalk_01.wav");
    b.sfx_win_chalk[1]=load_wav("assets/audio/sfx_win_chalk_02.wav");
    b.sfx_win_ping[0]=load_wav("assets/audio/sfx_win_ping_01.wav");
    b.sfx_win_ping[1]=load_wav("assets/audio/sfx_win_ping_02.wav");
}
}
void release_win_vox();
void release_g_dice_audio();
void release_g_maus_audio();
void release_results(){
    audio_preload_drop();
    release_win_vox();
    release_g_dice_audio();
    release_g_maus_audio();
    auto&b=island.clips;
    free_wav(&b.sfx_win_time_loop);free_wav(&b.sfx_win_time_end);
    for(int j=0;j<2;j++){
        free_wav(&b.sfx_win_tick[j]);free_wav(&b.sfx_win_ping[j]);free_wav(&b.sfx_win_chalk[j]);
    }
}
static Sprite result_font(int index){
    const auto id=index==0?BMF_MEMPHIS_MEDIUM:BMF_VOGUE_EXTRABOLD;
    Sprite page{};
    if(psp_full_fonts)page=load_sprite(&island.r,native_path[id],SDL_BLENDMODE_BLEND);
    if(!page.tex){
        BitmapFontBank fonts{};
        if(bmf_load(&island.r,fonts,id))page=fonts.tex[id];
    }
    return page;
}
// "YOU DIED" dura 1.6 s y solo usa end_pages. La tarjeta que sigue pide otra hoja y dos fuentes:
// abrirlas de golpe congelaba 0.38 s. Se llama entre listas GU, una hoja por vez.
void anticipate_card(){
    if(finish.mode!=END_YOUDIED || result_cursor>=3)return;
    const int index=result_cursor++;
    const Sprite page=index==0?gu_art().death_card_extra:result_font(index-1);
    if(page.tex)queue_page(page,true);
}
// Called between GU lists, after poll_page. Walk the list just once so a
// late eviction cannot trigger a cycle of speculative reads during the fade.
void anticipate_results(const GameState& s){
    if(finish.mode!=END_NONE || s.win_timer<2.5f || s.win_timer>=6.1f)return;
    auto& a=gu_art();
    constexpr int n=sizeof(a.winscreen_atlas)/sizeof(a.winscreen_atlas[0]);
    if(result_cursor>=n+3)return;
    ensure_end_assets(&island.r,a);
    const int index=result_cursor++;
    Sprite page{};
    if(index<n)page=a.winscreen_atlas[index];
    else if(index==n)page=a.winscreen_bg;
    else page=result_font(index-n-1);
    if(page.tex)queue_page(page,true);
}

#ifdef CUPHEAD_LIVE
unsigned live_config(const GameState& s){
    auto& i=island;
    if(i.quick){
        auto q=practice::active;
        q.difficulty=s.difficulty;q.primary=s.weapon_primary;q.secondary=s.weapon_secondary;
        return q.signature(run_and_gun(s.level_id),practice::oldTape);
    }
    unsigned v=s.difficulty;
    auto add=[&](unsigned n){v=(v^n)*16777619u;};
    add(i.quick);add(s.weapon_primary);add(s.weapon_secondary);
    if(!i.quick){
        auto& p=i.slot();
        add(i.save().is_mugman);add(p.equipped_charm);add(p.equipped_super);
        add(p.plane_bomb_unlocked);
        if(s.level_id==LEVEL_TREE)add(p.tree_coins);
        if(s.level_id==LEVEL_FOREST)add(p.forest_coins);
        if(challenge_one_hp(i.challenge().mode,s.level_id))add(1); // sin el modo, la firma no cambia
    }
    return v;
}
#endif
void campaign_level(GameState&s){
    result_cursor=0;
    fallen=ChallengeDeath::Retry;
    auto&i=island;auto&p=i.slot();
    end_screen_reset(finish);
    finish.return_to_map=true;
    if(!i.quick){
        const uint8_t grades[]={0,p.best_root_pack_grade,p.best_slime_grade,p.best_frogs_grade,
            p.best_blimp_grade,p.best_flower_grade,0,p.best_forest_grade,p.best_tree_grade};
        if(i.entry<sizeof(grades))finish.prev_best_grade=grades[i.entry];
        finish.prev_cleared=finish.prev_best_grade>0;
        if(i.entry>=1 && i.entry<=5)
            finish.prev_has_regular=profile_isle1_contracts_mask(p)&(1u<<(i.entry-1));
        const uint8_t level=isle2_level(s.level_id);
        if(level!=ISLE2_NONE){
            finish.prev_best_grade=p.isle2.grade[level];
            finish.prev_cleared=p.isle2.cleared>>level&1;
            finish.prev_has_regular=p.isle2.contracts>>level&1;
        }
        const uint8_t third=isle3_level(s.level_id);
        if(third!=ISLE3_NONE){
            finish.prev_best_grade=p.isle3.grade[third];
            finish.prev_cleared=p.isle3.cleared>>third&1;
            finish.prev_has_regular=p.isle3.contracts>>third&1;
        }
        const uint8_t fourth=isle4_level(s.level_id);
        if(fourth!=ISLE4_NONE){
            finish.prev_best_grade=p.isle4.grade[fourth];
            finish.prev_cleared=p.isle4.cleared>>fourth&1;
            finish.prev_has_regular=true;
        }
    }
    const bool run=run_and_gun(s.level_id);
    if(i.quick){
        practice::active=practice::settings;
        practice::oldTape=false;
#ifdef CUPHEAD_LIVE
        if(tape::mode==tape::Replay && !tape::steam){
            practice::Setup saved;
            if(practice::recover(tape::data.h.config,s.level_id==LEVEL_BLIMP,run,saved,practice::oldTape))
                practice::active=saved;
            else {tape::mode=tape::Off;tape::report("WRONG_LOADOUT");}
        }
        if(tape::steam)practice::active={};
#endif
    }
    finish.is_mugman=i.quick?practice::active.mug:i.save().is_mugman;
    gu_character(finish.is_mugman);
    coins=0;recorded=false;
    g_equipped_charm=CHARM_NONE;
#ifdef CUPHEAD_LIVE
    if(tape::steam){
        recorded=true; // Never award campaign progress from the imported attempt.
        tape::equipSteam(s);
        g_equipped_charm=CHARM_SMOKE_DASH;
        return;
    }
#endif
    if(i.quick){
        const auto& q=practice::active;
        game_set_difficulty(&s,q.difficulty);
        if(s.level_id!=LEVEL_BLIMP && !plane_boss(s.level_id))game_set_weapon(&s,q.primary,q.secondary);
        game_set_charm(&s,q.charm);
        g_equipped_charm=q.charm;
        game_set_super(&s,q.super);
        game_set_plane_bomb(&s,q.bombs);
        if(s.level_id==LEVEL_CIRCUS)circus_set_saved_coins(&s,q.coins);
        else if(run)platforming_set_saved_coins(&s,q.coins);
        return;
    }
    game_set_difficulty(&s,i.difficulty);
    if(s.level_id!=LEVEL_BLIMP && s.level_id!=LEVEL_SHMUP_TUTORIAL && !plane_boss(s.level_id))
        game_set_weapon(&s,p.shot_a,slot_shot_b(p));
    game_set_charm(&s,p.equipped_charm);
    if(challenge_one_hp(i.challenge().mode,s.level_id))game_set_one_hp(&s);
    g_equipped_charm=p.equipped_charm;
    game_set_super(&s,p.equipped_super);
    // Las mini-bombas solo se desbloquean al hablar con Canteen Hughes en la Isla 2 (MAP_NPC_CANTEEN_2).
    game_set_plane_bomb(&s,p.plane_bomb_unlocked);
    if(s.level_id==LEVEL_CIRCUS)circus_set_saved_coins(&s,p.isle2.coins[0]);
    if(s.level_id==LEVEL_FUNHOUSE)funhouse_set_saved_coins(&s,p.isle2.coins[1]);
    if(s.level_id==LEVEL_HARBOUR)platforming_set_saved_coins(&s,p.isle3.coins[0]);
    if(s.level_id==LEVEL_MOUNTAIN)platforming_set_saved_coins(&s,p.isle3.coins[1]);
    if(s.level_id==LEVEL_FOREST||s.level_id==LEVEL_TREE)
        platforming_set_saved_coins(&s,s.level_id==LEVEL_TREE?p.tree_coins:p.forest_coins);
    if(level_is_mausoleum(s.level_id)){
        mausoleum_set_already_cleared(&s,profile_mausoleum_cleared(p,mausoleum_isle(s.level_id)));
        mausoleum_set_talk(&s,profile_mausoleums_won(p));
    }
    if(s.level_id==LEVEL_DICE_GATE){
        const bool second=profile_map_world(p)==2;
        dice_gate_set_state(&s,second?profile_isle2_dice_mask(p):profile_isle1_cleared_mask(p),
                            profile_dice_visited(p),profile_dice_gone(p)||(!second && p.die_house_cleared));
        dice_gate_set_world(&s,profile_map_world(p));
    }
}
// ScoringData junta el tiempo, los parrys y los supers de todas las visitas al palacio.
void campaign_palace(float time,unsigned parries,unsigned supers,unsigned fights){
    finish.prior_time=time;
    finish.prior_parries=int(parries);
    finish.prior_supers=int(supers);
    finish.goal_time=60.f*float(1+fights); // `goalTime` de cada escena
    finish.prev_has_regular=true; // aqui no sale TRY REGULAR MODE
}
int campaign_result(GameState&s,unsigned edge){
    auto&i=island;
    const bool confirm=edge&PSP_CTRL_CROSS;
    if(s.level_id==LEVEL_DICE_GATE){
        if(confirm)dice_gate_confirm(&s);
        DiceGateView v={};
        dice_gate_tick_audio(*i.audio,s,.75f);
        if(dice_gate_view(&s,&v)){
            auto&p=i.slot();
            const bool dirty=record_dice_gate(p,v.visited,v.king_dice_gone);
            if(dirty || v.action!=DICE_ACT_NONE)i.remember();
            if(v.action==DICE_ACT_NEXT_WORLD){
                const uint8_t to=v.world==2?3:2;
                if(profile_isle_started(p,to))i.travel(to);
                else i.bound_for=to; // la primera vez, con su escena: campaign_return entra a Voyage
            }
            if(v.action!=DICE_ACT_NONE)return EXIT_MAP;
        }
    }else if(s.level_id==LEVEL_SHMUP_TUTORIAL){
        if(confirm)shmup_tutorial_confirm(&s);
        if(s.level_won){win(s);return EXIT_MAP;}
    }else if(level_is_mausoleum(s.level_id)){
        if(confirm)mausoleum_confirm(&s);
        mausoleum_tick_audio(*i.audio,s,.75f);
        MausoleumView v={};
        const bool seen=mausoleum_view(&s,&v);
        // Abrir la musica del caliz cuesta mas de 0.1 s: se hace detras de la ultima ola, como en los jefes.
        if(seen && !v.won && !v.no_chalice && v.wave>=MAUSOLEUM_LAST_WAVE)
            audio_preload(nullptr,0,"assets/audio/bgm_mausoleum_win.wav",.42f);
        if(s.level_won && seen && v.chalice_t>=.5f &&
           (v.chalice_state==CHALICE_STATE_DONE || v.chalice_state==CHALICE_STATE_NO_CHALICE)){
            win(s);return EXIT_MAP;
        }
    }
    if(!s.level_won && s.hp>0)return PLAY_ON;
    if(s.level_won && level_is_palace(s.level_id) && s.level_id!=LEVEL_KING_DICE)return PLAY_ON; // un minijefe no lleva resultados
    if(s.level_won && finish.mode==END_NONE && s.win_timer>0 && s.win_timer<6.1f &&
       s.level_id!=LEVEL_DICE_GATE && !level_is_mausoleum(s.level_id) && s.level_id!=LEVEL_SHMUP_TUTORIAL)
        audio_preload(result_audio,sizeof(result_audio)/sizeof(*result_audio),
                      "assets/audio/bgm_winscreen.wav",.28f);
    if(s.level_won && !finish.result_ready && run_and_gun(s.level_id)){
        if(s.level_id==LEVEL_CIRCUS){CircusView v={};if(circus_view(&s,&v))coins=v.coins;}
        else if(s.level_id==LEVEL_FUNHOUSE){FunhouseView v={};if(funhouse_view(&s,&v))coins=v.coins;}
        else if(s.level_id==LEVEL_HARBOUR){HarbourView v={};if(harbour_view(&s,&v))coins=v.coins;}
        else if(s.level_id==LEVEL_MOUNTAIN){MountainView v={};if(mountain_view(&s,&v))coins=v.coins;}
        else if(s.level_id==LEVEL_FOREST){ForestView v={};if(forest_view(&s,&v))coins=v.coins;}
        else{TreeView v={};if(tree_view(&s,&v))coins=v.coins;}
        finish.rg_coins=__builtin_popcount((unsigned)coins&31);
        finish.rg_pacifist=platforming_is_pacifist(&s)!=0;
    }
    FrameInput f={};
    f.menu_up=edge&PSP_CTRL_UP;f.menu_down=edge&PSP_CTRL_DOWN;
    f.menu_confirm=confirm;f.game.jump_pressed=confirm;
    const auto old=finish.mode;
    end_screen_update(finish,&i.r,gu_art(),*i.audio,i.clips,s,f,step);
    if(finish.mode!=old && (finish.mode==END_WINSCREEN || finish.mode==END_YOUDIED)){
#ifdef CUPHEAD_LIVE
        live::Event transition(live::ResultLoad);
#endif
        auto& assets=gu_art();
        if(finish.mode==END_WINSCREEN){
            // Fallback for evictions, short fades and the Forest scratch slot.
            preload(assets.winscreen_atlas);
            warm_page(assets.winscreen_bg);
            result_sounds();
        }else{
            preload(assets.end_pages);
            result_cursor=0;
            if(!i.quick){
                auto& p=i.slot();
                const auto prev=p;
                if(p.death_count<65535u)++p.death_count;
                // Se guarda ya, con «YOU DIED» en pantalla: apagar la consola no salva la partida.
                fallen=i.fall(s.level_id);
                i.remember();
                if(fallen!=ChallengeDeath::Retry){
                    if(!notice_fonts.tex[BMF_VOGUE_EXTRABOLD].tex)bmf_load(&i.r,notice_fonts,BMF_VOGUE_EXTRABOLD);
                }else if(i.save_error)p=prev;
            }
        }
    }
    if(finish.mode!=old && finish.mode==END_GAMEOVER_CARD && fallen!=ChallengeDeath::Retry)finish.menu_idx=1; // al mapa
    if(s.level_won&&finish.result_ready)win(s);
    // La partida ya retrocedio: no queda pelea que reintentar.
    if(finish.want_retry && fallen!=ChallengeDeath::Retry)return EXIT_MAP;
    return finish.want_retry?RETRY:finish.want_title?EXIT_TITLE:finish.want_quit?EXIT_MAP:PLAY_ON;
}
void campaign_overlay(const GameState&s){
    if(finish.mode!=END_NONE)end_screen_draw(&island.r,finish,gu_art(),s);
    if(finish.mode==END_GAMEOVER_CARD && !finish.closing){
        auto& i=island;
        if(const char* notice=challenge_death_notice(fallen,i.challenge().checkpoint_world,i.menu.language!=0))
            bmf_draw_text(&i.r,notice_fonts,BMF_VOGUE_EXTRABOLD,notice,640,703,28,SDL_Color{251,210,99,255});
    }
}
bool result_active(){return finish.mode!=END_NONE;}
bool show_results(){return finish.mode==END_WINSCREEN;}

#ifdef CUPHEAD_LIVE
unsigned live::result_scene(){
    if(finish.closing)return Fade;
    switch(finish.mode){
    case END_YOUDIED:return Death;
    case END_GAMEOVER_CARD:return Card;
    case END_WINSCREEN:return Results;
    default:return Play;
    }
}
#endif
