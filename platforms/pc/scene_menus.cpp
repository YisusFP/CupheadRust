// Escenas de menu del bucle principal: titulo, cinematica, tienda y observatorio.
#include "app.h"
#include <algorithm>
#include <cstdio>
#include <cstring>

// Observatorio costero (--sandbox-map).
LoopStep step_sandbox_map(App &app)
{
    if (app.mode == MODE_SANDBOX_MAP)
    {
        if (app.tracker.menu.back)
            return LOOP_BREAK;

        const bool can_interact = app.trans.phase == SceneTrans::NONE;
        while (app.accumulator >= app.FIXED_DT)
        {
            const bool confirm = app.tracker.menu.confirm;
            app.tracker.menu = {};
            overworld_step(&app.sandbox_state, can_interact ? app.frame.map_move_x : 0,
                           can_interact ? -app.frame.map_move_y : 0, (float)app.FIXED_DT);
            app.accumulator -= app.FIXED_DT;
            app.did_step = true;
            if (can_interact && confirm && overworld_at_level_entry(&app.sandbox_state))
            {
                app.level_from_map = true;
                app.return_map = MODE_SANDBOX_MAP;
                start_transition(app, MODE_LEVEL, 0, 0.35f, 1);
                break;
            }
        }
        if (app.did_step || app.first_frame)
        {
            present_with_fx(app, [&]() { draw_overworld(app.renderer, app.sandbox_state); }, []() {});
            app.first_frame = false;
        }
        else
            pace_idle_frame(app);
        return LOOP_CONTINUE;
    }
    return LOOP_NEXT;
}

// Pantalla de titulo, menu principal y opciones.
LoopStep step_title(App &app)
{
    if (app.mode == MODE_TITLE)
    {
        while (app.accumulator >= app.FIXED_DT)
        {
            app.prev_menu_state = app.menu_state;
            const MenuInput cur = (app.trans.phase == SceneTrans::OUT_FADE) ? MenuInput{} : app.tracker.menu;
            app.tracker.menu = {};
            const uint8_t slot_index = app.menu_state.slot_cursor;
            const SaveSlot old_slot = app.menu_state.slots[slot_index];
            menu_update(&app.menu_state, &cur, (float)app.FIXED_DT);
            title_menu_dispatch_audio(app.audio, app.menu_assets, app.menu_state, 1.0f);
            app.accumulator -= app.FIXED_DT;
            app.did_step = true;
            if (app.menu_state.action == MENU_ACT_APPLY_OPTIONS)
            {
                apply_menu_options(app);
                save_profile(app);
            }
            else if (app.menu_state.action == MENU_ACT_SAVE_SLOTS)
            {
                const SlotProgress old_progress = app.profile_progress.slots[slot_index];
                app.profile_progress.slots[slot_index] = {};
                if (!save_profile(app))
                {
                    app.menu_state.slots[slot_index] = old_slot;
                    app.profile_progress.slots[slot_index] = old_progress;
                }
                else
                {
                    profile_sync_filters(app.menu_state, app.profile_progress);
                }
            }
            else if (app.menu_state.action == MENU_ACT_START_NEW_GAME || app.menu_state.action == MENU_ACT_CONTINUE_GAME)
            {
                if (!save_profile(app))
                {
                    app.menu_state.slots[slot_index] = old_slot;
                    app.menu_state.pselect_phase = PSEL_ACTIVE;
                    app.menu_state.pselect_timer = 0.0f;
                    continue;
                }
                app.active_save = app.menu_state.active_slot;
                const SaveSlot &slot = app.menu_state.slots[app.active_save];
                map_init(&app.map_state, app.seed);
                restore_map_position(app);
                app.map_obs_anim = {};
                app.map_obs_anim.active_gate = -1;
                app.map_obs_anim.seen_gates = profile_unlocked_gates(current_progress(app));
                if (app.menu_state.action == MENU_ACT_START_NEW_GAME)
                    start_transition(app, MODE_INTRO_CUTSCENE, 0, 0.40f, 1);
                else if (slot.world == 0)
                    start_transition(app, MODE_HOUSE, 0, 0.40f, 1);
                else
                    start_transition(app, MODE_WORLDMAP, 0, 0.40f, 2);
                break;
            }
            else if (app.menu_state.action == MENU_ACT_QUIT)
            {
                app.running = false;
                break;
            }
        }
        if (!app.running || app.mode != MODE_TITLE)
            return LOOP_CONTINUE;
        music_refill(&app.audio);
        if (app.did_step || app.first_frame || app.trans.phase != SceneTrans::NONE || app.high_hz_vsync)
        {
            const float ra = app.high_hz_vsync ? std::max(0.0f, std::min(1.0f, (float)(app.accumulator / app.FIXED_DT))) : 1.0f;
            MenuState title_render_st = app.menu_state;
            interp_menu(title_render_st, app.prev_menu_state, app.menu_state, ra);
            present_with_fx(app, [&]() {
                title_menu_render_bg(app.renderer, title_render_st, app.menu_assets, app.shared_grain.tex);
            }, [&]() {
                title_menu_render_labels(app.renderer, title_render_st, app.menu_assets);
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

// Cinematica del libro del principio.
LoopStep step_intro_cutscene(App &app)
{
    if (app.mode == MODE_INTRO_CUTSCENE)
    {
        const bool any_btn = app.tracker.pending_confirm || app.tracker.pending_jump || app.tracker.pending_dash ||
                             app.tracker.pending_ex || app.tracker.menu.confirm || app.tracker.menu.back || app.tracker.menu.any_key;
        const bool can_act = (app.trans.phase == SceneTrans::NONE);
        bool req_pause = app.pause_now;
        bool req_btn = any_btn;
        while (app.accumulator >= app.FIXED_DT)
        {
            app.tracker.pending_jump = false;
            app.tracker.pending_dash = false;
            app.tracker.pending_ex = false;
            app.tracker.pending_weapon_switch = false;
            app.tracker.pending_confirm = false;
            app.tracker.menu = {};
            if (can_act && intro_cutscene_update(app.icut_state, app.audio, app.bank, app.icut_assets, req_btn, req_pause, (float)app.FIXED_DT))
            {
                start_transition(app, MODE_HOUSE, 0, 0.6666667f, 2, true);
                app.accumulator -= app.FIXED_DT;
                app.did_step = true;
                break;
            }
            req_btn = false;
            req_pause = false;
            app.accumulator -= app.FIXED_DT;
            app.did_step = true;
        }
        if (app.mode != MODE_INTRO_CUTSCENE)
            return LOOP_CONTINUE;
        music_refill(&app.audio);
        if (app.did_step || app.first_frame || app.trans.phase != SceneTrans::NONE)
        {
            present_with_fx(app, [&]() {
                intro_cutscene_render(app.renderer, app.icut_state, app.icut_assets, app.shared_grain.tex);
            }, []() {});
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

// Primera llegada a la isla 2 o 3 (DiceGateLevelToNextWorld: Cutscene.Load). El viaje se aplica al entrar al mapa.
LoopStep step_isle_cutscene(App &app)
{
    if (app.mode != MODE_ISLE_CUTSCENE)
        return LOOP_NEXT;
    const bool can_act = (app.trans.phase == SceneTrans::NONE);
    bool press = can_act && (app.tracker.pending_confirm || app.tracker.pending_jump || app.tracker.pending_dash ||
                             app.tracker.pending_ex || app.tracker.menu.confirm || app.tracker.menu.back || app.tracker.menu.any_key);
    bool pause = can_act && app.pause_now;
    while (app.accumulator >= app.FIXED_DT)
    {
        app.tracker.pending_jump = false;
        app.tracker.pending_dash = false;
        app.tracker.pending_ex = false;
        app.tracker.pending_weapon_switch = false;
        app.tracker.pending_confirm = false;
        app.tracker.menu = {};
        app.accumulator -= app.FIXED_DT;
        app.did_step = true;
        // Cutscene.Start corre mientras se abre el circulo: la animacion no espera a la transicion.
        if (isle_cutscene_update(app.isle_cut_state, app.audio, app.bank, app.isle_cut_assets, press, pause, (float)app.FIXED_DT) && can_act)
        {
            start_transition(app, MODE_WORLDMAP, 0, 0.40f, 2); // Cutscene.OnCutsceneOver: Fade y luego Iris
            break;
        }
        press = pause = false;
    }
    music_refill(&app.audio);
    if (app.did_step || app.first_frame || app.trans.phase != SceneTrans::NONE)
    {
        isle_cutscene_stream(app.renderer, app.isle_cut_assets, app.isle_cut_state);
        present_with_fx(app, [&]() {
            isle_cutscene_render(app.renderer, app.isle_cut_state, app.isle_cut_assets);
        }, []() {});
        app.first_frame = false;
    }
    else
    {
        pace_idle_frame(app);
    }
    return LOOP_CONTINUE;
}

// Tienda de Porkrind.
LoopStep step_shop(App &app)
{
    if (app.mode == MODE_SHOP)
    {
        const bool can_act = (app.trans.phase == SceneTrans::NONE);
        while (app.accumulator >= app.FIXED_DT)
        {
            const MenuInput smi = can_act ? app.tracker.menu : MenuInput{};
            app.tracker.menu = {};
            app.tracker.pending_confirm = false;
            app.tracker.pending_jump = false;
            app.tracker.pending_dash = false;
            app.tracker.pending_ex = false;
            app.tracker.pending_weapon_switch = false;
            if (shop_scene_update(app.shop_scene, smi, (float)app.FIXED_DT, app.audio, app.equip_assets, 0.85f * sfx_scale(app)))
            {
                if (app.active_save >= 0 && app.active_save < 3)
                {
                    SlotProgress &sp = app.profile_progress.slots[app.active_save];
                    sp.coins = app.shop_scene.shop.coins;
                    sp.owned_weapons = app.shop_scene.shop.owned_weapons;
                    sp.owned_charms = app.shop_scene.shop.owned_charms;
                    autosave_progress(app);
                }
            }
            if (app.shop_scene.exit_requested && can_act)
            {
                app.shop_scene.exit_requested = false;
                start_transition(app, MODE_WORLDMAP, 0, 0.6666667f, 2, true);
            }
            app.accumulator -= app.FIXED_DT;
            app.did_step = true;
        }
        music_refill(&app.audio);
        if (app.did_step || app.first_frame || app.trans.phase != SceneTrans::NONE)
        {
            present_with_fx(app, [&]() {
                shop_scene_render(app.renderer, app.shop_scene, app.equip_assets, app.map_assets);
            }, []() {});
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
