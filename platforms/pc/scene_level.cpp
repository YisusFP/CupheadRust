// Niveles en el bucle principal: reintento, ticks del core, salidas especiales y dibujo.
#include "app.h"
#include "pollen_fx.h"
#include "gold_player.h"
#include "mausoleum_mode.h"
#include "palace.h"
#include "parry_chain.h"
#include <algorithm>
#include <cstdio>
#include <cstring>

// Reintentar el nivel (Retry) desde la pausa o la pantalla de muerte.
void step_retry(App &app)
{
    if (!app.equip.open && (app.frame.retry_pressed || app.end.want_retry) && app.mode != MODE_DICE_GATE)
    {
        if (app.mode == MODE_PALACE)
        {
            palace_retry(app);
            return;
        }
        app.photo_paused = false;
        app.photo_head = 0;
        app.photo_len = 0;
        stop_all_sfx(&app.audio);
        if (app.end.win_bgm_started || app.intro.devil_p3_bgm || app.mode == MODE_MAUSOLEUM)
            music_open_stream(&app.audio,
                (app.mode == MODE_DEVIL) ? "assets/audio/bgm_devil_p1.wav"
                : (app.mode == MODE_SLIME) ? "assets/audio/bgm_slime.wav"
                : (app.mode == MODE_FROGS) ? "assets/audio/bgm_frogs.wav"
                : (app.mode == MODE_FLOWER) ? "assets/audio/bgm_flower.wav"
                : (app.mode == MODE_CLOWN) ? "assets/audio/bgm_clown.wav"
                : (app.mode == MODE_BARONESS) ? "assets/audio/bgm_baroness.wav"
                : (app.mode == MODE_GRIM) ? "assets/audio/bgm_grim.wav"
                : (app.mode == MODE_BEE) ? "assets/audio/bgm_bee.wav"
                : (app.mode == MODE_PIRATE) ? "assets/audio/bgm_pirate.wav"
                : (app.mode == MODE_MOUSE) ? "assets/audio/bgm_mouse.wav"
                : (app.mode == MODE_ROBOT) ? "assets/audio/bgm_robot.wav"
                : (app.mode == MODE_SALLY) ? "assets/audio/bgm_sally.wav"
                : (app.mode == MODE_MERMAID) ? "assets/audio/bgm_mermaid.wav"
                : (app.mode == MODE_TRAIN) ? "assets/audio/bgm_train.wav"
                : (app.mode == MODE_DJIMMI) ? "assets/audio/bgm_djimmi.wav"
                : (app.mode == MODE_WALLY) ? "assets/audio/bgm_wally.wav"
                : (app.mode == MODE_BLIMP) ? "assets/audio/bgm_flying_blimp.wav"
                : (app.mode == MODE_SHMUP_TUTORIAL) ? "assets/audio/bgm_tutorial.wav"
                : (app.mode == MODE_FOREST) ? "assets/audio/bgm_forest.wav"
                : (app.mode == MODE_TREE) ? "assets/audio/bgm_tree.wav"
                : (app.mode == MODE_CIRCUS) ? "assets/audio/bgm_circus.wav"
                : (app.mode == MODE_FUNHOUSE) ? "assets/audio/bgm_funhouse.wav"
                : (app.mode == MODE_HARBOUR) ? "assets/audio/bgm_harbour.wav"
                : (app.mode == MODE_MOUNTAIN) ? "assets/audio/bgm_mountain.wav"
                : (app.mode == MODE_MAUSOLEUM) ? "assets/audio/bgm_mausoleum.wav"
                                       : "assets/audio/bgm_veggies.wav",
                0.22f);
        else
            music_set_pitch(&app.audio, 1.0f);
        end_screen_reset(app.end);
        app.equip = {};
        app.end.return_to_map = app.level_from_map;
        app.end.is_mugman = (app.active_save >= 0 && app.active_save < 3) ? app.menu_state.slots[app.active_save].is_mugman : false;
        app.win_progress_saved = false;
        app.pending_contract_boss = -1;
        reload_retry_assets(app.renderer, app.assets);
        uint32_t retry_seed = (SDL_GetTicks() ^ (uint32_t)SDL_GetPerformanceCounter()) | 1u;
        if (app.mode == MODE_DEVIL)
            game_init_devil(&app.state, retry_seed);
        else if (app.mode == MODE_SLIME)
            game_init_slime(&app.state, retry_seed);
        else if (app.mode == MODE_FROGS)
            game_init_frogs(&app.state, retry_seed);
        else if (app.mode == MODE_FLOWER)
            game_init_flower(&app.state, retry_seed);
        else if (app.mode == MODE_BLIMP)
            game_init_blimp(&app.state, retry_seed);
        else if (app.mode == MODE_MAUSOLEUM)
            init_mausoleum(app, retry_seed);
        else if (app.mode == MODE_SHMUP_TUTORIAL)
            game_init_shmup_tutorial(&app.state, retry_seed);
        else if (app.mode == MODE_FOREST)
        {
            game_init_forest(&app.state, retry_seed);
            forest_enemies_reset();
        }
        else if (app.mode == MODE_TREE)
        {
            game_init_tree(&app.state, retry_seed);
            tree_enemies_reset();
        }
        else if (app.mode == MODE_CLOWN)
            game_init_clown(&app.state, retry_seed);
        else if (app.mode == MODE_BARONESS)
            game_init_baroness(&app.state, retry_seed);
        else if (app.mode == MODE_DJIMMI)
            game_init_djimmi(&app.state, retry_seed);
        else if (app.mode == MODE_WALLY)
            game_init_wally(&app.state, retry_seed);
        else if (app.mode == MODE_GRIM)
            game_init_grim(&app.state, retry_seed);
        else if (app.mode == MODE_BEE)
            game_init_bee(&app.state, retry_seed);
        else if (app.mode == MODE_PIRATE)
            game_init_pirate(&app.state, retry_seed);
        else if (app.mode == MODE_MOUSE)
            game_init_mouse(&app.state, retry_seed);
        else if (app.mode == MODE_ROBOT)
            game_init_robot(&app.state, retry_seed);
        else if (app.mode == MODE_SALLY)
            game_init_sally(&app.state, retry_seed);
        else if (app.mode == MODE_MERMAID)
            game_init_mermaid(&app.state, retry_seed);
        else if (app.mode == MODE_TRAIN)
            game_init_train(&app.state, retry_seed);
        else if (app.mode == MODE_CIRCUS)
        {
            game_init_circus(&app.state, retry_seed);
            circus_fx_reset();
        }
        else if (app.mode == MODE_FUNHOUSE)
            game_init_funhouse(&app.state, retry_seed);
        else if (app.mode == MODE_MOUNTAIN)
        {
            game_init_mountain(&app.state, retry_seed);
            mountain_fx_reset();
        }
        else if (app.mode == MODE_HARBOUR)
        {
            game_init_harbour(&app.state, retry_seed);
            harbour_fx_reset();
        }
        else if (app.mode == MODE_CUSTOM)
        {
            int rc = game_init_custom_bytes(&app.state, app.custom_bytes.empty() ? nullptr : app.custom_bytes.data(), app.custom_bytes.size(), retry_seed);
            if (rc != 0)
                game_init_custom_bytes(&app.state, nullptr, 0, retry_seed);
        }
        else
            game_init(&app.state, retry_seed);
        game_set_difficulty(&app.state, app.level_difficulty);
        // PlayerLoadout del perfil (armas, super, charm y mini-bombas de avion)
        {
            const SlotProgress &lp = current_progress(app);
            const bool on_foot = app.mode != MODE_BLIMP && app.mode != MODE_SHMUP_TUTORIAL && app.mode != MODE_DJIMMI && app.mode != MODE_WALLY && app.mode != MODE_ROBOT && app.mode != MODE_MERMAID && !(app.mode == MODE_CUSTOM && app.custom_flight);
            if (on_foot)
                game_set_weapon(&app.state, lp.shot_a, slot_shot_b(lp));
            game_set_charm(&app.state, lp.equipped_charm);
            game_set_super(&app.state, lp.equipped_super);
            supers_enter_level(app.renderer, app.state, on_foot, render_player_is_mugman());
            // En campana solo al hablar con Canteen Hughes en la Isla 2 (MAP_NPC_CANTEEN_2); en lanzamientos directos sin mapa siguen activas.
            const bool unlock_bomb = lp.plane_bomb_unlocked || (!app.level_from_map && (app.mode == MODE_DJIMMI || app.mode == MODE_WALLY || app.mode == MODE_ROBOT || app.mode == MODE_MERMAID)) || (app.mode == MODE_CUSTOM && app.custom_flight);
            game_set_plane_bomb(&app.state, unlock_bomb ? 1 : 0);
            g_equipped_charm = lp.equipped_charm;
        }
        apply_saved_coins(app);
        if (app.mode == MODE_BLIMP && app.blimp_debug_hp > 0.0f)
            blimp_debug_set_hp(&app.state, 2600.0f * app.blimp_debug_hp);
        app.displayed_super_meter = app.state.super_meter;
        app.accumulator = 0.0;
        app.prev_shoot = false;
        app.prev_cry = false;
        app.ko = {};
        app.intro = {};
        app.tracker.pending_jump = false;
        app.tracker.pending_dash = false;
        app.tracker.pending_ex = false;
        app.tracker.pending_weapon_switch = false;
        app.prev_state = app.state;
        app.did_step = true;
    }
}

// Ticks fijos de 60 Hz del core (y retroceso de la foto) con su audio; suaviza la barra del super.
void step_simulation(App &app)
{
    app.step_input = app.frame.game;
    app.sim_active = (app.end.mode == END_NONE || app.end.mode == END_YOUDIED);
    if (app.photo_paused && app.frame.frame_back_pressed && app.photo_len > 0)
    {
        app.photo_head = (app.photo_head + app.photo_hist.size() - 1) % app.photo_hist.size();
        --app.photo_len;
        const PhotoSnap &snap = app.photo_hist[app.photo_head];
        app.state = snap.state;
        app.prev_state = app.state;
        app.ko = snap.ko;
        app.intro = snap.intro;
        app.end = snap.end;
        app.prev_shoot = snap.prev_shoot;
        app.prev_cry = snap.prev_cry;
        app.displayed_super_meter = snap.displayed_super_meter;
        app.frozen_render_time = snap.render_time;
        app.did_step = true;
    }
    while (app.accumulator >= app.FIXED_DT)
    {
        if (app.sim_active)
        {
            app.prev_state = app.state;
            // Cambio Shot-A / Shot-B o Peashot <-> Mini-Bomb en avion (LevelPlayerWeaponManager.SwitchWeapon)
            if (app.tracker.pending_weapon_switch)
            {
                game_switch_weapon(&app.state);
                app.tracker.pending_weapon_switch = false;
            }
            const double snap_rt = app.photo_paused ? (app.frozen_render_time - app.FIXED_DT)
                                                : (double)(app.now_ticks - app.render_start_ticks) / app.freq;
            app.photo_hist[app.photo_head] = {app.state, app.ko, app.intro, app.end, app.prev_shoot, app.prev_cry, app.displayed_super_meter, snap_rt};
            app.photo_head = (app.photo_head + 1) % app.photo_hist.size();
            if (app.photo_len < app.photo_hist.size())
                ++app.photo_len;
            app.step_input.jump_pressed = app.tracker.pending_jump;
            app.step_input.dash_pressed = app.tracker.pending_dash;
            app.step_input.ex_pressed = app.tracker.pending_ex;
            app.tracker.pending_jump = false;
            app.tracker.pending_dash = false;
            app.tracker.pending_ex = false;
            app.tracker.pending_weapon_switch = false;
            if (app.tracker.pending_confirm || app.tracker.menu.confirm)
            {
                if (app.mode == MODE_MAUSOLEUM)
                    mausoleum_confirm(&app.state);
                else if (app.mode == MODE_SHMUP_TUTORIAL)
                    shmup_tutorial_confirm(&app.state);
                else if (app.mode == MODE_DICE_GATE)
                    dice_gate_confirm(&app.state);
            }
            app.tracker.pending_confirm = false;
            app.tracker.menu = {};
            game_update(&app.state, &app.step_input, (float)app.FIXED_DT);
            if (app.level_from_map && app.active_save >= 0 && app.active_save < 3 && app.state.hp > 0 && !app.state.level_won)
            {
                SlotProgress &sp = app.profile_progress.slots[app.active_save];
                if (parry_chain_step(app.state) && !(sp.npc_flags & NPC_FLAG_W2_PARRY4))
                {
                    sp.npc_flags |= NPC_FLAG_W2_PARRY4;
                    autosave_progress(app);
                }
            }
            static pollen::Warble warble; // AudioWarble del polen de Cagney
            if (const float pitch = warble.tick(app.state))
                music_set_pitch(&app.audio, pitch);
            dispatch_tick_audio(app.audio, app.bank, app.state, app.prev_shoot, app.prev_cry, app.ko, app.intro, (float)app.FIXED_DT);
        }
        app.accumulator -= app.FIXED_DT;
        app.did_step = true;
    }

    // Smooth the HUD without changing the meter used by combat.
    app.active_dt = app.photo_paused ? (app.photo_step ? app.FIXED_DT : 0.0) : app.frame_time;
    constexpr float METER_UNITS_PER_SECOND = 90.0f;
    app.meter_step = METER_UNITS_PER_SECOND * (float)app.active_dt;
    app.displayed_super_meter = std::min(app.displayed_super_meter + app.meter_step,
        std::max(app.displayed_super_meter - app.meter_step, app.state.super_meter));
}

// Salidas de la Mausoleum, la puerta del dado y el tutorial de avion.
LoopStep step_special_levels(App &app)
{
    if (app.mode == MODE_PALACE)
        return step_palace(app);
    if (app.mode == MODE_MAUSOLEUM && app.state.level_won && app.trans.phase == SceneTrans::NONE)
    {
        MausoleumView mv;
        if (mausoleum_view(&app.state, &mv)
            && (mv.chalice_state == CHALICE_STATE_DONE || mv.chalice_state == CHALICE_STATE_NO_CHALICE)
            && mv.chalice_t >= 0.5f)
        {
            if (!app.win_progress_saved && app.level_from_map && app.active_save >= 0 && app.active_save < 3)
            {
                app.win_progress_saved = true;
                if (record_mausoleum_win(app, app.menu_state.slots[app.active_save], app.profile_progress.slots[app.active_save]))
                {
                    autosave_progress(app);
                    app.pending_map_notif = mausoleum_notif(app.mausoleum_isle);
                }
            }
            start_transition(app, app.level_from_map ? app.return_map : MODE_WORLDMAP, 0,
                             app.level_from_map && app.return_map != MODE_SANDBOX_MAP ? 0.6666667f : 0.45f,
                             2, app.level_from_map && app.return_map != MODE_SANDBOX_MAP);
            app.prev_ticks = SDL_GetPerformanceCounter();
            return LOOP_CONTINUE;
        }
    }
    if (app.mode == MODE_DICE_GATE && app.trans.phase == SceneTrans::NONE)
    {
        DiceGateView dv;
        if (dice_gate_view(&app.state, &dv) && dv.action != DICE_ACT_NONE)
        {
            if (app.active_save >= 0 && app.active_save < 3)
            {
                SlotProgress &sp = app.profile_progress.slots[app.active_save];
                record_dice_gate(sp, dv.visited, dv.king_dice_gone);
                app.menu_state.slots[app.active_save].percent = compute_completion_percent(sp);
                autosave_progress(app);
            }
            if (dv.action == DICE_ACT_NEXT_WORLD)
            {
                app.pending_island = dv.world == 2 ? 3 : 2;
                // DiceGateLevelToNextWorld.go_cr: la primera vez, la escena; en ella entra y sale el circulo negro.
                if (!profile_isle_started(current_progress(app), app.pending_island))
                {
                    start_transition(app, MODE_ISLE_CUTSCENE, 0, 0.6666667f, 2, true);
                    app.prev_ticks = SDL_GetPerformanceCounter();
                    return LOOP_CONTINUE;
                }
            }
            start_transition(app, app.level_from_map ? app.return_map : MODE_WORLDMAP, 0,
                             (!app.level_from_map || app.return_map != MODE_SANDBOX_MAP) ? 0.6666667f : 0.35f,
                             2, !app.level_from_map || app.return_map != MODE_SANDBOX_MAP);
            app.prev_ticks = SDL_GetPerformanceCounter();
            return LOOP_CONTINUE;
        }
    }

    if (app.mode == MODE_SHMUP_TUTORIAL && app.state.level_won && app.trans.phase == SceneTrans::NONE)
    {
        if (app.level_from_map && app.active_save >= 0 && app.active_save < 3
            && record_shmup_tut_win(app.menu_state.slots[app.active_save], app.profile_progress.slots[app.active_save]))
            autosave_progress(app);
        start_transition(app, app.level_from_map ? app.return_map : MODE_WORLDMAP, 0,
                         (!app.level_from_map || app.return_map != MODE_SANDBOX_MAP) ? 0.6666667f : 0.35f,
                         2, !app.level_from_map || app.return_map != MODE_SANDBOX_MAP);
        app.prev_ticks = SDL_GetPerformanceCounter();
        return LOOP_CONTINUE;
    }
    return LOOP_NEXT;
}

// Musica, carga por fases y dibujo del nivel.
void step_level_frame(App &app)
{
    music_update_ramp(&app.audio, (float)app.frame_time);
    music_refill(&app.audio);
    if (app.sim_active)
        step_level_phase_assets(app.renderer, app.assets, app.state);
    if (app.sim_active && app.mode == MODE_FROGS)
        step_frogs_assets(app.renderer, app.assets, app.state);
    if (app.did_step || app.first_frame || (!app.photo_paused && (app.high_hz_vsync || app.end.mode != END_NONE || app.end.closing || app.equip.open || app.trans.phase != SceneTrans::NONE)))
    {
        const double render_time = app.photo_paused ? app.frozen_render_time
                                                : (double)(app.now_ticks - app.render_start_ticks) / app.freq;
        const float ra = (app.high_hz_vsync && !app.photo_paused && app.sim_active)
                             ? std::max(0.0f, std::min(1.0f, (float)(app.accumulator / app.FIXED_DT)))
                             : 1.0f;
        if (ra < 0.999f)
        {
            render_interpolate_gamestate(app.interp_state, app.prev_state, app.state, ra);
            render_set_interp(&app.prev_state, ra);
        }
        else
        {
            render_set_interp(nullptr, 1.0f);
        }
        const GameState &draw_st = (ra < 0.999f) ? app.interp_state : app.state;
        present_with_fx(app, [&]() {
            render_game(app.renderer, draw_st, app.assets, &app.end, app.show_debug, render_time, app.displayed_super_meter, false);
        }, [&]() {
            if (app.equip.open)
            {
                const SlotProgress &cp = current_progress(app);
                const bool is_mug = (app.active_save >= 0 && app.active_save < 3 && app.menu_state.slots[app.active_save].is_mugman);
                equip_menu_render(app.renderer, app.equip, app.equip_assets, is_mug, &cp);
            }
        });
        render_set_interp(nullptr, 1.0f);
        app.first_frame = false;
    }
    else
    {
        pace_idle_frame(app);
    }
}
