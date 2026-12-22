// Menu de pausa del bucle principal.
#include "app.h"
#include <algorithm>
#include <cstdio>
#include <cstring>

// Abre el menu de pausa (PauseManager) y lo atiende mientras esta abierto.
LoopStep step_pause(App &app)
{
    app.just_paused = false;
    app.in_boss_level = (app.mode == MODE_LEVEL || app.mode == MODE_DEVIL || app.mode == MODE_SLIME || app.mode == MODE_FROGS || app.mode == MODE_FLOWER || app.mode == MODE_BLIMP || app.mode == MODE_FOREST || app.mode == MODE_TREE || app.mode == MODE_MAUSOLEUM || app.mode == MODE_SHMUP_TUTORIAL || app.mode == MODE_DICE_GATE || app.mode == MODE_CUSTOM || app.mode == MODE_CLOWN || app.mode == MODE_BARONESS || app.mode == MODE_DJIMMI || app.mode == MODE_WALLY || app.mode == MODE_GRIM || app.mode == MODE_BEE || app.mode == MODE_PIRATE || app.mode == MODE_MOUSE || app.mode == MODE_ROBOT || app.mode == MODE_SALLY || app.mode == MODE_MERMAID || app.mode == MODE_TRAIN || app.mode == MODE_CIRCUS || app.mode == MODE_FUNHOUSE || app.mode == MODE_MOUNTAIN || app.mode == MODE_HARBOUR);
    if (!app.paused && app.trans.phase == SceneTrans::NONE && app.mode != MODE_TITLE && app.mode != MODE_INTRO_CUTSCENE && app.pause_now && !app.map_card && !app.map_dlg_open && !app.equip.open && app.map_obs_anim.active_gate < 0 && !app.map_contract.active && app.mode != MODE_SHOP && !(app.in_boss_level && app.end.mode != END_NONE))
    {
        app.paused = true;
        app.just_paused = true;
        app.tracker.pause_pressed = false;
        app.tracker.menu = {};
        stop_all_sfx(&app.audio);
        title_menu_load_base(app.renderer, app.menu_assets);
        bool has_retry = (app.mode == MODE_TUTORIAL || (app.in_boss_level && app.mode != MODE_DICE_GATE));
        bool has_map = (app.mode == MODE_HOUSE || app.mode == MODE_TUTORIAL || app.in_boss_level);
        menu_open_pause(&app.menu_state, has_retry, has_map);
        title_menu_dispatch_audio(app.audio, app.menu_assets, app.menu_state, 1.0f);
        app.accumulator = 0.0;
        app.did_step = true;
    }

    if (app.paused)
    {
        app.tracker.pending_jump = false;
        app.tracker.pending_dash = false;
        app.tracker.pending_ex = false;
        app.tracker.pending_weapon_switch = false;
        app.tracker.pending_confirm = false;
        while (app.accumulator >= app.FIXED_DT || app.just_paused)
        {
            app.just_paused = false;
            app.prev_menu_state = app.menu_state;
            const MenuInput cur = app.tracker.menu;
            app.tracker.menu = {};
            menu_update(&app.menu_state, &cur, (float)app.FIXED_DT);
            title_menu_dispatch_audio(app.audio, app.menu_assets, app.menu_state, 1.0f);
            if (app.accumulator >= app.FIXED_DT)
                app.accumulator -= app.FIXED_DT;
            app.did_step = true;
            if (app.menu_state.action == MENU_ACT_APPLY_OPTIONS)
            {
                apply_menu_options(app);
                save_profile(app);
            }
            else if (app.menu_state.action == MENU_ACT_PAUSE_RESUME)
            {
                app.paused = false;
                app.menu_state.in_pause = false;
                app.first_frame = true;
                app.accumulator = 0.0;
                app.prev_ticks = SDL_GetPerformanceCounter();
                break;
            }
            else if (app.menu_state.action == MENU_ACT_PAUSE_RETRY)
            {
                app.paused = false;
                app.menu_state.in_pause = false;
                enter_mode(app, app.mode, 0);
                app.prev_ticks = SDL_GetPerformanceCounter();
                break;
            }
            else if (app.menu_state.action == MENU_ACT_PAUSE_EXIT_MAP)
            {
                const bool to_wm = (app.return_map != MODE_SANDBOX_MAP);
                start_transition(app, app.return_map, 0, to_wm ? 0.6666667f : 0.35f, to_wm ? 2 : 1, to_wm);
                break;
            }
            else if (app.menu_state.action == MENU_ACT_PAUSE_EXIT_TITLE)
            {
                start_transition(app, MODE_TITLE, 1, 0.35f, 1);
                break;
            }
            else if (app.menu_state.action == MENU_ACT_QUIT)
            {
                app.running = false;
                break;
            }
        }
        if (!app.running)
            return LOOP_CONTINUE;
        if (!app.paused && app.trans.phase != SceneTrans::OUT_FADE && app.trans.phase != SceneTrans::OUT_IRIS)
            return LOOP_CONTINUE;
        music_refill(&app.audio);
        if (app.did_step || app.first_frame || app.trans.phase != SceneTrans::NONE || app.high_hz_vsync)
        {
            const float ra = app.high_hz_vsync ? std::max(0.0f, std::min(1.0f, (float)(app.accumulator / app.FIXED_DT))) : 1.0f;
            MenuState menu_render_st = app.menu_state;
            interp_menu(menu_render_st, app.prev_menu_state, app.menu_state, ra);
            present_with_fx(app, [&]() {
                if (app.mode == MODE_HOUSE)
                    house_render(app.renderer, app.house_state, app.house_assets, app.shared_grain.tex, app.show_debug, false);
                else if (app.mode == MODE_TUTORIAL)
                    tutorial_render(app.renderer, app.tutorial_state, app.tutorial_assets, app.shared_grain.tex, app.show_debug, false);
                else if (app.mode == MODE_WORLDMAP)
                {
                    const SlotProgress &sp = current_progress(app);
                    worldmap_render(app.renderer, app.map_state, app.map_assets, app.shared_grain.tex, app.show_debug, false,
                                    sp.root_pack_cleared, sp.slime_cleared,
                                    sp.best_root_pack_grade, sp.best_slime_grade,
                                    sp.frogs_cleared, sp.best_frogs_grade,
                                    sp.blimp_cleared, sp.best_blimp_grade,
                                    sp.flower_cleared, sp.best_flower_grade,
                                    (sp.map_flags & MAP_FLAG_HIDDEN_COIN) != 0,
                                    sp.forest_cleared, sp.tree_cleared,
                                    profile_isle1_unlocked_gates(sp),
                                    sp.best_forest_grade ? sp.best_forest_grade : ((sp.forest_coins == 31u) ? 10 : 1),
                                    sp.best_tree_grade ? sp.best_tree_grade : ((sp.tree_coins == 31u) ? 10 : 1),
                                    &app.map_obs_anim,
                                    sp.contracts_mask, sp.expert_mask,
                                    sp.mausoleum1_cleared,
                                    isle1_contracts_count(sp) >= 5 || sp.die_house_cleared);
                }
                else if (app.mode == MODE_SHOP)
                    shop_scene_render(app.renderer, app.shop_scene, app.equip_assets, app.map_assets);
                else
                {
                    const double rt = (double)(app.now_ticks - app.render_start_ticks) / app.freq;
                    render_game(app.renderer, app.state, app.assets, &app.end, app.show_debug, rt, app.displayed_super_meter, false);
                }
                if (app.paused)
                    title_menu_render_overlay(app.renderer, menu_render_st, app.menu_assets, true);
            }, [&]() {
                if (app.paused)
                    title_menu_render_overlay_labels(app.renderer, menu_render_st, app.menu_assets);
            });
            app.first_frame = false;
        }
        else
        {
            pace_idle_frame(app);
        }
        return LOOP_CONTINUE;
    }
    return LOOP_NEXT;
}
