#include "live.h"
#include "island.h"
#include "boot_log.h"
#include ".isle/lang.h"

namespace {
TitleMenuAssets art;
int last_x,last_y;

bool can_pause(const GameState& state,bool menu,bool quick){
    if(!menu) return !state.level_won && state.hp>0 && !result_active();
    if(quick) return false;
    return island.scene==House || island.scene==Tutorial ||
           (island.scene==World && map_can_pause());
}

int pause_action(bool menu){
    auto&i=island;
    switch(i.menu.action){
    case MENU_ACT_QUIT: return QUIT_NOW;
    case MENU_ACT_PAUSE_RESUME: return RESUMED;
    case MENU_ACT_PAUSE_RETRY:
        if(!menu) return RETRY;
        i.enter(Tutorial);
        return RESUMED;
    case MENU_ACT_PAUSE_EXIT_MAP:
        if(!menu) return EXIT_MAP;
        i.remember();
        i.enter(World);
        return RESUMED;
    case MENU_ACT_PAUSE_EXIT_TITLE:
        if(!menu) return EXIT_TITLE;
        if(i.scene==World) i.remember();
        i.enter(Title,1);
        return RESUMED;
    case MENU_ACT_APPLY_OPTIONS: i.store(); break;
    }
    return PAUSED;
}
}

void cancel_pause_after_sleep(){
    auto& m=island.menu;
    m.in_pause=false;
    m.action={};
    m.sfx_flags=0;
    last_x=last_y=0;
}

int pause_step(const GameState& state,bool menu,bool quick,unsigned edge,unsigned char lx,unsigned char ly){
    auto&i=island;
    auto&m=i.menu;
    int x=lx<86?-1:lx>170?1:0;
    int y=ly<86?-1:ly>170?1:0;
    if(!m.in_pause){
        if(!(edge&PSP_CTRL_START) || !can_pause(state,menu,quick))return PLAY_ON;
        audio_stop_sfx(i.audio);
        // Reuse the UI texture and font without loading title music or animations.
        if(!art.ui_official.tex)
            art.ui_official=load_sprite(&i.r,"assets/title_menu/menu_ui_official.png",SDL_BLENDMODE_BLEND);
        if(!art.fonts.tex[BMF_VOGUE_EXTRABOLD].tex)
            bmf_load(&i.r,art.fonts,BMF_VOGUE_EXTRABOLD);
        const bool allow_map = !quick && i.scene!=World
            && !((i.scene==House || i.scene==Tutorial) && !kettle_intro_done(i.slot()));
        menu_open_pause(&m,i.scene==Tutorial || (!menu && state.level_id!=LEVEL_DICE_GATE), allow_map);
    }else{
        MenuInput input={
            !!(edge&PSP_CTRL_UP) || (y<0 && last_y>=0),
            !!(edge&PSP_CTRL_DOWN) || (y>0 && last_y<=0),
            !!(edge&PSP_CTRL_LEFT) || (x<0 && last_x>=0),
            !!(edge&PSP_CTRL_RIGHT) || (x>0 && last_x<=0),
            !!(edge&PSP_CTRL_CROSS),!!(edge&(PSP_CTRL_CIRCLE|PSP_CTRL_START)),false,edge!=0};
        menu_step_psp(m,input,edge);
        apply_menu_volume();
        lang_set(m.language);
    }
    last_x=x;last_y=y;
    if(m.sfx_flags&MENU_SFX_MOVE)audio_play_sfx(*i.audio,i.clips.sfx_menu_move,.7f);
    else if(m.sfx_flags)audio_play_sfx(*i.audio,i.clips.sfx_menu_select,.7f);
    const int action=pause_action(menu);
    if(action!=PAUSED)return action;
    music_refill(i.audio);
    gu_begin();
    if(menu)campaign_draw_scene();
    else gu_draw(state);
    title_menu_render_overlay(&i.r,m,art,false);
#ifdef CUPHEAD_PSP_DEV
    if(m.screen==MENU_SCREEN_PAUSE)
        bmf_draw_text(&i.r,art.fonts,BMF_VOGUE_EXTRABOLD,m.language?"L + R + START   AJUSTES PSP":"L + R + START   PSP SETTINGS",
                      640,610,31,SDL_Color{255,241,205,255});
#endif
    extern void hud_pause_frame(bool);
    hud_pause_frame(!menu && m.screen==MENU_SCREEN_PAUSE);
    static char notice[64];
    const char* msg=nullptr;
    if(i.save_error){
        snprintf(notice,sizeof notice,"No se pudo guardar (%s)",game_log_notice());
        msg=notice;
    }else if(game_log_has_error()){
        snprintf(notice,sizeof notice,"Error en %s",game_log_notice());
        msg=notice;
    }
    gu_present(nullptr,msg);
#ifdef CUPHEAD_LIVE
    live::frame(live::Pause,live::level,live::phase,true);
#endif
    return PAUSED;
}

bool psp_paused(){return island.menu.in_pause;}
