// enter_mode: carga y prepara cada escena (assets, estado del core, musica y dificultad).
#include "app.h"
#include "gold_player.h"
#include "custom_art.h"
#include "isle2_mode.h"
#include "mausoleum_mode.h"
#include "palace.h"
#include <algorithm>
#include <cstdio>
#include <cstring>

void play_map_music(App &app)
{
    char path[64];
    std::snprintf(path, sizeof(path), "assets/audio/bgm_%s.wav", profile_map_track(current_progress(app)));
    music_open_stream(&app.audio, path, 0.18f);
}

void enter_mode(App &app, AppMode next, uint8_t house_spawn_mode)
{
    app.mode = next;
    if (app.mode != MODE_LEVEL && app.mode != MODE_DEVIL && app.mode != MODE_SLIME && app.mode != MODE_FROGS && app.mode != MODE_FLOWER && app.mode != MODE_BLIMP && app.mode != MODE_FOREST && app.mode != MODE_TREE && app.mode != MODE_MAUSOLEUM && app.mode != MODE_SHMUP_TUTORIAL && app.mode != MODE_DICE_GATE && app.mode != MODE_CUSTOM && app.mode != MODE_CLOWN && app.mode != MODE_BARONESS && app.mode != MODE_DJIMMI && app.mode != MODE_WALLY && app.mode != MODE_GRIM && app.mode != MODE_BEE && app.mode != MODE_PIRATE && app.mode != MODE_MOUSE && app.mode != MODE_ROBOT && app.mode != MODE_SALLY && app.mode != MODE_MERMAID && app.mode != MODE_TRAIN && app.mode != MODE_CIRCUS && app.mode != MODE_FUNHOUSE && app.mode != MODE_MOUNTAIN && app.mode != MODE_HARBOUR && app.mode != MODE_PALACE)
    {
        app.level_from_map = false;
        app.level_difficulty = 1;
        app.return_map = MODE_WORLDMAP;
    }
    if (app.sandbox_map && app.mode != MODE_SANDBOX_MAP)
        SDL_SetWindowTitle(app.window, app.return_map == MODE_SANDBOX_MAP ? "Nivel 1" : "cuphead");
    app.paused = false;
    app.photo_paused = false;
    app.photo_head = 0;
    app.photo_len = 0;
    app.win_progress_saved = false;
    stop_all_sfx(&app.audio);
    music_set_pitch(&app.audio, 1.0f);
    app.accumulator = 0.0;
    app.first_frame = true;
    app.prev_shoot = false;
    app.prev_cry = false;
    app.tracker.pending_jump = false;
    app.tracker.pending_dash = false;
    app.tracker.pending_ex = false;
    app.tracker.pending_weapon_switch = false;
    app.tracker.pending_confirm = false;
    app.tracker.menu = {};
    free_inactive_assets(app, app.mode);
    if (app.mode == MODE_LEVEL || app.mode == MODE_DEVIL || app.mode == MODE_SLIME || app.mode == MODE_FROGS || app.mode == MODE_FLOWER || app.mode == MODE_BLIMP || app.mode == MODE_FOREST || app.mode == MODE_TREE || app.mode == MODE_MAUSOLEUM || app.mode == MODE_SHMUP_TUTORIAL || app.mode == MODE_DICE_GATE || app.mode == MODE_CUSTOM || app.mode == MODE_CLOWN || app.mode == MODE_BARONESS || app.mode == MODE_DJIMMI || app.mode == MODE_WALLY || app.mode == MODE_GRIM || app.mode == MODE_BEE || app.mode == MODE_PIRATE || app.mode == MODE_MOUSE || app.mode == MODE_ROBOT || app.mode == MODE_SALLY || app.mode == MODE_MERMAID || app.mode == MODE_TRAIN || app.mode == MODE_CIRCUS || app.mode == MODE_FUNHOUSE || app.mode == MODE_MOUNTAIN || app.mode == MODE_HARBOUR || app.mode == MODE_PALACE || app.mode == MODE_SANDBOX_MAP)
        free_sprite(app.shared_grain);
    else if (!app.shared_grain.tex)
        app.shared_grain = load_sprite(app.renderer, "assets/film_grain_atlas.png", SDL_BLENDMODE_MOD);

    const bool is_mugman = (app.active_save >= 0 && app.active_save < 3) ? app.menu_state.slots[app.active_save].is_mugman : false;
    render_player_set_mugman(is_mugman);
    uint32_t s_seed = (SDL_GetTicks() ^ (uint32_t)SDL_GetPerformanceCounter()) | 1u;
    if (app.mode == MODE_TITLE)
    {
        app.active_save = -1;
        app.pending_contract_boss = -1;
        music_close(&app.audio);
        title_menu_load_base(app.renderer, app.menu_assets);
        bool skip_splash = (house_spawn_mode != 0);
        uint8_t saved_master = app.menu_state.master_vol;
        uint8_t saved_mvol = app.menu_state.music_vol;
        uint8_t saved_svol = app.menu_state.sfx_vol;
        bool saved_vint = app.menu_state.vintage_mode;
        uint8_t saved_res = app.menu_state.resolution;
        bool saved_fs = app.menu_state.fullscreen;
        bool saved_vsync = app.menu_state.vsync;
        uint8_t saved_os = app.menu_state.overscan;
        uint8_t saved_br = app.menu_state.brightness;
        uint8_t saved_cb = app.menu_state.color_bleed;
        uint8_t saved_flt = app.menu_state.filter;
        uint8_t saved_lang = app.menu_state.language;
        SaveSlot saved_slots[3] = {app.menu_state.slots[0], app.menu_state.slots[1], app.menu_state.slots[2]};
        menu_init(&app.menu_state, skip_splash);
        app.menu_state.master_vol = saved_master;
        app.menu_state.music_vol = saved_mvol;
        app.menu_state.sfx_vol = saved_svol;
        app.menu_state.vintage_mode = saved_vint;
        app.menu_state.resolution = saved_res;
        app.menu_state.fullscreen = saved_fs;
        app.menu_state.vsync = saved_vsync;
        app.menu_state.overscan = saved_os;
        app.menu_state.brightness = saved_br;
        app.menu_state.color_bleed = saved_cb;
        app.menu_state.filter = saved_flt;
        app.menu_state.language = saved_lang;
        for (int i = 0; i < 3; i++)
            app.menu_state.slots[i] = saved_slots[i];
        if (skip_splash)
            title_menu_dispatch_audio(app.audio, app.menu_assets, app.menu_state, 1.0f);
    }
    else if (app.mode == MODE_INTRO_CUTSCENE)
    {
        ensure_bank(app);
        intro_cutscene_load_assets(app.renderer, app.icut_assets);
        intro_cutscene_init(app.icut_state, s_seed);
        music_open_stream(&app.audio, "assets/audio/bgm_intro_cutscene.wav", 0.24f);
    }
    else if (app.mode == MODE_ISLE_CUTSCENE)
    {
        ensure_bank(app);
        const uint8_t world = app.pending_island == 3 ? 3 : 2;
        isle_cutscene_init(app.isle_cut_state);
        app.isle_cut_state.done = !isle_cutscene_load(app.renderer, app.isle_cut_assets, world); // sin la escena se sigue al mapa
        // MUS_Tutorial y MUS_DiceGate_Empty
        music_open_stream(&app.audio, world == 3 ? "assets/audio/bgm_dicegate_empty.wav" : "assets/audio/bgm_tutorial.wav", 0.20f);
    }
    else if (app.mode == MODE_HOUSE)
    {
        ensure_bank(app);
        if (app.house_assets.loaded && app.house_is_mugman != is_mugman)
            house_free_assets(app.house_assets);
        house_load_assets(app.renderer, app.house_assets, is_mugman);
        app.house_is_mugman = is_mugman;
        house_init(&app.house_state, s_seed, house_spawn_mode);
        house_set_talk(&app.house_state, profile_kettle_talk(current_progress(app)));
        music_open_stream(&app.audio, profile_piano_enabled(current_progress(app)) ? "assets/audio/bgm_house_piano.wav" : "assets/audio/bgm_house.wav", 0.20f);
    }
    else if (app.mode == MODE_TUTORIAL)
    {
        ensure_bank(app);
        if (app.tutorial_assets.loaded && app.tut_is_mugman != is_mugman)
            tutorial_free_assets(app.tutorial_assets);
        tutorial_load_assets(app.renderer, app.tutorial_assets, is_mugman);
        app.tut_is_mugman = is_mugman;
        tutorial_init(&app.tutorial_state, s_seed);
        app.tutorial_state.coin_collected = (current_progress(app).map_flags & MAP_FLAG_TUT_COIN) != 0;
        app.prev_tut_coin = app.tutorial_state.coin_collected;
        music_open_stream(&app.audio, "assets/audio/bgm_tutorial.wav", 0.20f);
    }
    else if (app.mode == MODE_WORLDMAP)
    {
        const uint8_t world = profile_map_world(current_progress(app));
        worldmap_load_assets(app.renderer, app.map_assets, is_mugman, world);
        equip_menu_load_assets(app.renderer, app.equip_assets);
        app.map_dlg_open = false;
        app.map_song = {};
        play_map_music(app);
    }
    else if (app.mode == MODE_SHOP)
    {
        ensure_bank(app);
        const uint8_t world = profile_map_world(current_progress(app));
        worldmap_load_assets(app.renderer, app.map_assets, is_mugman, world);
        equip_menu_load_assets(app.renderer, app.equip_assets);
        const SlotProgress &sp = current_progress(app);
        shop_scene_open(app.shop_scene, sp.coins, slot_owned_weapons(sp), sp.owned_charms);
        music_open_stream(&app.audio, "assets/audio/bgm_shop.wav", 0.22f);
    }
    else if (app.mode == MODE_SANDBOX_MAP)
    {
        music_close(&app.audio);
        SDL_SetWindowTitle(app.window, "Observatorio costero | Centro: Z o Enter para entrar");
    }
    else
    {
        ensure_bank(app);
        const uint8_t island = isle2_kind(app.mode, app.custom_flight, app.mausoleum_isle);
        const bool is_isle3_plane = (app.mode == MODE_MERMAID);
        uint8_t want_kind = island ? island : (app.mode == MODE_DEVIL) ? 2 : (app.mode == MODE_SLIME) ? 3 : (app.mode == MODE_FROGS) ? 4 : (app.mode == MODE_FLOWER) ? 5 : (app.mode == MODE_BLIMP || app.mode == MODE_SHMUP_TUTORIAL || is_isle3_plane) ? 6 : (app.mode == MODE_FOREST) ? 7 : (app.mode == MODE_TREE) ? 9 : 1; // el 8 es LEVEL_MAUSOLEUM
        if (app.level_assets_loaded && (app.level_is_mugman != is_mugman || app.loaded_level_kind != want_kind))
        {
            free_level_assets(app.assets);
            app.level_assets_loaded = false;
            app.loaded_level_kind = 0;
        }
        if (!app.level_assets_loaded)
        {
            app.assets = (app.mode == MODE_DEVIL)
                ? load_devil_assets(app.renderer, is_mugman)
                : island ? load_isle2_assets(app.renderer, island, is_mugman)
                : (app.mode == MODE_SLIME) ? load_slime_assets(app.renderer, is_mugman)
                : (app.mode == MODE_FROGS) ? load_frogs_assets(app.renderer, is_mugman)
                : (app.mode == MODE_FLOWER) ? load_flower_assets(app.renderer, is_mugman)
                : (app.mode == MODE_BLIMP || app.mode == MODE_SHMUP_TUTORIAL || is_isle3_plane) ? load_blimp_assets(app.renderer, is_mugman)
                : (app.mode == MODE_FOREST) ? load_forest_assets(app.renderer, is_mugman)
                : (app.mode == MODE_TREE) ? load_tree_assets(app.renderer, is_mugman)
                                       : load_level_assets(app.renderer, is_mugman);
            app.level_assets_loaded = true;
            app.loaded_level_kind = want_kind;
            app.level_is_mugman = is_mugman;
        }
        end_screen_reset(app.end);
        app.equip = {};
        app.end.return_to_map = app.level_from_map;
        app.end.is_mugman = is_mugman;
        if (app.mode == MODE_DEVIL)
            game_init_devil(&app.state, s_seed);
        else if (app.mode == MODE_SLIME)
            game_init_slime(&app.state, s_seed);
        else if (app.mode == MODE_FROGS)
            game_init_frogs(&app.state, s_seed);
        else if (app.mode == MODE_FLOWER)
            game_init_flower(&app.state, s_seed);
        else if (app.mode == MODE_BLIMP)
            game_init_blimp(&app.state, s_seed);
        else if (app.mode == MODE_MAUSOLEUM)
            init_mausoleum(app, s_seed);
        else if (app.mode == MODE_SHMUP_TUTORIAL)
            game_init_shmup_tutorial(&app.state, s_seed);
        else if (app.mode == MODE_DICE_GATE)
        {
            game_init_dice_gate(&app.state, s_seed);
            const SlotProgress &dp = current_progress(app);
            const bool second = profile_map_world(dp) == 2;
            const bool gone = profile_dice_gone(dp) || (!second && dp.die_house_cleared);
            dice_gate_set_state(&app.state, second ? profile_isle2_dice_mask(dp) : profile_isle1_cleared_mask(dp), profile_dice_visited(dp), gone);
            dice_gate_set_world(&app.state, profile_map_world(dp));
        }
        else if (app.mode == MODE_FOREST)
        {
            game_init_forest(&app.state, s_seed);
            forest_enemies_reset();
        }
        else if (app.mode == MODE_TREE)
        {
            game_init_tree(&app.state, s_seed);
            tree_enemies_reset();
        }
        else if (app.mode == MODE_CLOWN)
        {
            game_init_clown(&app.state, s_seed);
            SDL_SetWindowTitle(app.window, "Beppi the Clown (Isla 2)");
        }
        else if (app.mode == MODE_BARONESS)
        {
            game_init_baroness(&app.state, s_seed);
            SDL_SetWindowTitle(app.window, "Baroness von Bon Bon (Isla 2)");
        }
        else if (app.mode == MODE_DJIMMI)
        {
            game_init_djimmi(&app.state, s_seed);
            SDL_SetWindowTitle(app.window, "Djimmi the Great (Isla 2)");
        }
        else if (app.mode == MODE_WALLY)
        {
            game_init_wally(&app.state, s_seed);
            SDL_SetWindowTitle(app.window, "Wally Warbles (Isla 2)");
        }
        else if (app.mode == MODE_GRIM)
        {
            game_init_grim(&app.state, s_seed);
            SDL_SetWindowTitle(app.window, "Grim Matchstick (Isla 2)");
        }
        else if (app.mode == MODE_BEE)
        {
            game_init_bee(&app.state, s_seed);
            SDL_SetWindowTitle(app.window, "Rumor Honeybottoms (Isla 3)");
        }
        else if (app.mode == MODE_PIRATE)
        {
            game_init_pirate(&app.state, s_seed);
            load_isle3_boss_audio(app.bank, LEVEL_PIRATE);
            SDL_SetWindowTitle(app.window, "Captain Brineybeard (Isla 3)");
        }
        else if (app.mode == MODE_MOUSE)
        {
            game_init_mouse(&app.state, s_seed);
            load_isle3_boss_audio(app.bank, LEVEL_MOUSE);
            SDL_SetWindowTitle(app.window, "Werner Werman (Isla 3 - cajas)");
        }
        else if (app.mode == MODE_ROBOT)
        {
            game_init_robot(&app.state, s_seed);
            load_isle3_boss_audio(app.bank, LEVEL_ROBOT);
            SDL_SetWindowTitle(app.window, "Dr. Kahl's Robot (Isla 3)");
        }
        else if (app.mode == MODE_SALLY)
        {
            game_init_sally(&app.state, s_seed);
            load_isle3_boss_audio(app.bank, LEVEL_SALLY);
            SDL_SetWindowTitle(app.window, "Sally Stageplay");
        }
        else if (app.mode == MODE_MERMAID)
        {
            game_init_mermaid(&app.state, s_seed);
            load_isle3_boss_audio(app.bank, LEVEL_MERMAID);
            SDL_SetWindowTitle(app.window, "Cala Maria (Isla 3)");
        }
        else if (app.mode == MODE_TRAIN)
        {
            game_init_train(&app.state, s_seed);
            load_isle3_boss_audio(app.bank, LEVEL_TRAIN);
            SDL_SetWindowTitle(app.window, "Phantom Express");
        }
        else if (app.mode == MODE_CIRCUS)
        {
            game_init_circus(&app.state, s_seed);
            circus_fx_reset();
            SDL_SetWindowTitle(app.window, "Funfair Fever");
        }
        else if (app.mode == MODE_FUNHOUSE)
        {
            game_init_funhouse(&app.state, s_seed);
            SDL_SetWindowTitle(app.window, "Funhouse Frazzle (Isla 2)");
        }
        else if (app.mode == MODE_MOUNTAIN)
        {
            game_init_mountain(&app.state, s_seed);
            mountain_fx_reset();
            SDL_SetWindowTitle(app.window, "Rugged Ridge");
        }
        else if (app.mode == MODE_HARBOUR)
        {
            game_init_harbour(&app.state, s_seed);
            harbour_fx_reset();
            SDL_SetWindowTitle(app.window, "Perilous Piers");
        }
        else if (app.mode == MODE_PALACE)
            palace_enter(app, s_seed);
        else if (app.mode == MODE_CUSTOM)
        {
            int rc = game_init_custom_bytes(&app.state, app.custom_bytes.empty() ? nullptr : app.custom_bytes.data(), app.custom_bytes.size(), s_seed);
            if (rc != 0)
            {
                std::fprintf(stderr, "Archivo custom invalido (rc=%d); usando SAMPLE_SPEC.\n", rc);
                game_init_custom_bytes(&app.state, nullptr, 0, s_seed);
            }
            custom_art_close();
            if (rc == 0 && !app.custom_art.empty())
                custom_art_open(app.renderer, app.custom_art);
            if (!app.custom_path.empty() && rc == 0)
            {
                size_t slash = app.custom_path.find_last_of("\\/");
                std::string name = (slash == std::string::npos) ? app.custom_path : app.custom_path.substr(slash + 1);
                std::string title = "Cuphead Custom - " + name;
                SDL_SetWindowTitle(app.window, title.c_str());
            }
            else
            {
                SDL_SetWindowTitle(app.window, "Cuphead Custom (SAMPLE_SPEC)");
            }
        }
        else
            game_init(&app.state, s_seed);
        game_set_difficulty(&app.state, app.level_difficulty);
        if (app.active_save >= 0 && app.active_save < 3)
        {
            uint8_t chk_i = 0xFF;
            if (app.mode == MODE_LEVEL)       chk_i = CHK_LVL_VEGGIES;
            else if (app.mode == MODE_SLIME)  chk_i = CHK_LVL_SLIME;
            else if (app.mode == MODE_BLIMP)  chk_i = CHK_LVL_BLIMP;
            else if (app.mode == MODE_FLOWER) chk_i = CHK_LVL_FLOWER;
            else if (app.mode == MODE_FROGS)  chk_i = CHK_LVL_FROGS;
            else if (app.mode == MODE_FOREST) chk_i = CHK_LVL_FOREST;
            else if (app.mode == MODE_TREE)   chk_i = CHK_LVL_TREE;
            if (chk_i != 0xFF && record_level_played(app.profile_progress.slots[app.active_save], chk_i))
                autosave_progress(app);
            if (app.level_from_map && record_isle2_played(app.profile_progress.slots[app.active_save], isle2_level_of(app.mode)))
                autosave_progress(app);
            if (app.level_from_map && record_isle3_played(app.profile_progress.slots[app.active_save], isle3_level_of(app.mode)))
                autosave_progress(app);
            if (record_isle4_played(app.profile_progress.slots[app.active_save], isle4_level_of(app)))
                autosave_progress(app);
        }
        // PlayerLoadout del perfil (armas, super, charm y mini-bombas de avion)
        {
            const SlotProgress &lp = current_progress(app);
            const bool palace_plane = app.mode == MODE_PALACE && level_is_palace_plane(app.state.level_id);
            const bool on_foot = app.mode != MODE_BLIMP && app.mode != MODE_SHMUP_TUTORIAL && app.mode != MODE_DJIMMI && app.mode != MODE_WALLY && app.mode != MODE_ROBOT && app.mode != MODE_MERMAID && !palace_plane && !(app.mode == MODE_CUSTOM && app.custom_flight);
            if (on_foot)
                game_set_weapon(&app.state, lp.shot_a, slot_shot_b(lp));
            game_set_charm(&app.state, lp.equipped_charm);
            game_set_super(&app.state, lp.equipped_super);
            supers_enter_level(app.renderer, app.state, on_foot, is_mugman);
            // En campana solo al hablar con Canteen Hughes en la Isla 2 (MAP_NPC_CANTEEN_2); en lanzamientos directos sin mapa siguen activas.
            const bool unlock_bomb = lp.plane_bomb_unlocked || (!app.level_from_map && (app.mode == MODE_DJIMMI || app.mode == MODE_WALLY || app.mode == MODE_ROBOT || app.mode == MODE_MERMAID || palace_plane)) || (app.mode == MODE_CUSTOM && app.custom_flight);
            game_set_plane_bomb(&app.state, unlock_bomb ? 1 : 0);
            g_equipped_charm = lp.equipped_charm;
        }
        apply_saved_coins(app);
        if (app.mode == MODE_PALACE)
            dice_hub_enter(&app.state, &app.palace.hub);
        if (app.mode == MODE_BLIMP && app.blimp_debug_hp > 0.0f)
            blimp_debug_set_hp(&app.state, 2600.0f * app.blimp_debug_hp);
        app.displayed_super_meter = app.state.super_meter;
        app.ko = {};
        app.intro = {};
        const SlotProgress &bgm_lp = current_progress(app);
        const bool dice_gone_bgm = profile_dice_gone(bgm_lp) || (profile_map_world(bgm_lp) != 2 && bgm_lp.die_house_cleared);
        if (app.mode == MODE_PALACE)
            palace_music(app);
        else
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
            : (app.mode == MODE_DICE_GATE) ? (dice_gone_bgm ? "assets/audio/bgm_dicegate_empty.wav" : "assets/audio/bgm_dicegate_full.wav")
                                   : "assets/audio/bgm_veggies.wav",
            0.22f);
    }
    app.prev_state = app.state;
    app.prev_map_state = app.map_state;
    app.prev_house_state = app.house_state;
    app.prev_tut_state = app.tutorial_state;
    app.prev_equip = app.equip;
    app.prev_menu_state = app.menu_state;
}
