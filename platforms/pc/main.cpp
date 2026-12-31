#define SDL_MAIN_HANDLED
#include <SDL.h>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <mmsystem.h>
#include <immintrin.h>
#include <direct.h>
#pragma comment(lib, "winmm.lib")
#else
#include <unistd.h>
#endif

#include "app.h"
#include "diorama_fx.h"
#include "gold_player.h"
#include "version.h"

#include "audio_dispatch.h"
#include "randomizer_pc.h"
#include "speedrun_pc.h"

// Las rutas de assets y de la partida guardada son relativas al directorio de trabajo.
// Si se lanza el .exe desde otra carpeta, nos movemos a la carpeta del ejecutable.
static void ensure_executable_working_dir()
{
    std::FILE *probe = std::fopen("assets/hud_atlas.png", "rb");
    if (probe)
    {
        std::fclose(probe);
        return;
    }
    char *base = SDL_GetBasePath();
    if (!base)
        return;
    std::printf("Assets no encontrados en el directorio actual; usando %s\n", base);
#ifdef _WIN32
    _chdir(base);
#else
    chdir(base);
#endif
    SDL_free(base);
}

int main(int argc, char **argv)
{
    // Todo el estado de la aplicacion vive en App (estatico: GameState y las escenas pesan demasiado para la pila).
    static App app_storage;
    App &app = app_storage;
    parse_args(app, argc, argv);
    const int speedrun_exit = speedrun_begin(argc, argv);
    if (speedrun_exit >= 0)
        return speedrun_exit;
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER) != 0)
    {
        std::fprintf(stderr, "SDL_Init fallo: %s\n", SDL_GetError());
        return 1;
    }
    SDL_GameControllerEventState(SDL_ENABLE);
    ensure_executable_working_dir();
    const int randomizer_exit = randomizer_begin(app, argc, argv);
    if (randomizer_exit >= 0)
    {
        SDL_Quit();
        return randomizer_exit;
    }
    WinTimerPeriodGuard timer_period_guard;
    // Sin audio el juego sigue funcionando (audio.dev queda en 0 y todo se omite)
    if (!app.greybox && SDL_InitSubSystem(SDL_INIT_AUDIO) != 0)
        std::fprintf(stderr, "Audio no disponible: %s\n", SDL_GetError());
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1");
    app.window = SDL_CreateWindow(app.sandbox_map ? "Observatorio costero" : "Cuphead Port " CUPHEAD_BUILD_LABEL, SDL_WINDOWPOS_CENTERED,
                                          SDL_WINDOWPOS_CENTERED, 1280, 720,
                                          SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    if (!app.window)
    {
        std::fprintf(stderr, "SDL_CreateWindow fallo: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }
#ifdef _WIN32
    SDL_SetHint(SDL_HINT_RENDER_DRIVER, "direct3d11");
#endif
    app.renderer = SDL_CreateRenderer(
        app.window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
#ifdef _WIN32
    if (!app.renderer)
    {
        SDL_SetHint(SDL_HINT_RENDER_DRIVER, "");
        app.renderer = SDL_CreateRenderer(
            app.window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    }
#endif
    if (!app.renderer)
    {
        std::fprintf(stderr, "Render acelerado no disponible (%s); usando software\n", SDL_GetError());
        app.renderer = SDL_CreateRenderer(app.window, -1, SDL_RENDERER_SOFTWARE);
    }
    if (!app.renderer)
    {
        std::fprintf(stderr, "SDL_CreateRenderer fallo: %s\n", SDL_GetError());
        SDL_DestroyWindow(app.window);
        SDL_Quit();
        return 1;
    }
    SDL_RenderSetLogicalSize(app.renderer, 1280, 720);
    if (app.greybox)
    {
        const int result = run_devil_greybox(app.window, app.renderer);
        SDL_DestroyRenderer(app.renderer);
        SDL_DestroyWindow(app.window);
        SDL_Quit();
        return result;
    }

    audio_start(&app.audio);

    

    menu_init(&app.menu_state, false);
    title_menu_load_profile(app.menu_state, app.profile_progress);
    profile_sync_filters(app.menu_state, app.profile_progress);

    

    
    app.display_hz = query_display_refresh_hz(app.window);

    
    for (int i = 0; i < HGLASS_ATLAS_PAGES; ++i)
    {
        char hpath[64];
        std::snprintf(hpath, sizeof(hpath), "assets/hourglass_atlas_%d.png", i);
        app.hourglass_pages[i] = load_sprite(app.renderer, hpath, SDL_BLENDMODE_BLEND);
    }

    

    

    

    

    app.map_obs_anim.active_gate = -1;

    

    

    

    app.seed = (SDL_GetTicks() ^ (uint32_t)SDL_GetPerformanceCounter()) | 1u;

    house_init(&app.house_state, app.seed, 0);

    tutorial_init(&app.tutorial_state, app.seed);

    map_init_world(&app.map_state, app.seed, app.initial_world);
    app.no_progress.map_world = app.initial_world;
    std::fill(app.last_card_diff, app.last_card_diff + MAP_ENTRY_COUNT, uint8_t(1));

    if (app.sandbox_map)
        overworld_init(&app.sandbox_state);

    game_init(&app.state, app.seed);
    app.prev_state = app.state;

    app.prev_map_state = app.map_state;
    app.prev_house_state = app.house_state;
    app.prev_tut_state = app.tutorial_state;
    app.prev_equip = app.equip;
    app.prev_menu_state = app.menu_state;

    

    end_screen_reset(app.end);
    app.photo_hist = std::vector<PhotoSnap>(360); // ~6 s a 60 Hz para retroceder cuadro a cuadro

    

    app.mode = app.initial_mode;
    app.render_start_ticks = SDL_GetPerformanceCounter();
    app.prev_ticks = app.render_start_ticks;
    app.displayed_super_meter = app.state.super_meter;
    app.freq = (double)SDL_GetPerformanceFrequency();

    

    apply_menu_options(app);
    enter_mode(app, app.mode, 0);
    open_first_gamepad(app.tracker);

    while (app.running)
    {
        while (SDL_PollEvent(&app.event))
        {
            if (app.event.type == SDL_QUIT)
                app.running = false;
            else if (randomizer_event(app, app.event))
                continue;
            else if (app.event.type == SDL_KEYDOWN)
            {
                if (!app.event.key.repeat && app.event.key.keysym.scancode == SDL_SCANCODE_F6)
                {
                    diorama_fx_toggle();
                    char title_buf[160];
                    if (diorama_fx_is_enabled())
                        std::snprintf(title_buf, sizeof(title_buf), "Cuphead Port " CUPHEAD_BUILD_LABEL " [DioramaFX: %s | F6/F7]", diorama_fx_preset_name());
                    else
                        std::snprintf(title_buf, sizeof(title_buf), "%s", app.sandbox_map ? "Observatorio costero" : "Cuphead Port " CUPHEAD_BUILD_LABEL);
                    SDL_SetWindowTitle(app.window, title_buf);
                    app.did_step = true;
                }
                else if (!app.event.key.repeat && app.event.key.keysym.scancode == SDL_SCANCODE_F7)
                {
                    diorama_fx_next_preset();
                    char title_buf[160];
                    std::snprintf(title_buf, sizeof(title_buf), "Cuphead Port " CUPHEAD_BUILD_LABEL " [DioramaFX: %s | F6/F7]", diorama_fx_preset_name());
                    SDL_SetWindowTitle(app.window, title_buf);
                    app.did_step = true;
                }
                else
                {
                    queue_game_button_press(app.tracker, app.event.key);
                }
            }
            else if (app.event.type == SDL_WINDOWEVENT &&
                     (app.event.window.event == SDL_WINDOWEVENT_MOVED ||
                      app.event.window.event == SDL_WINDOWEVENT_DISPLAY_CHANGED ||
                      app.event.window.event == SDL_WINDOWEVENT_SIZE_CHANGED))
                app.display_hz = query_display_refresh_hz(app.window);
            else if (app.event.type == SDL_RENDER_TARGETS_RESET)
            {
                diorama_fx_reset();
                if (app.level_assets_loaded)
                    app.assets.defeat_background_captured = false;
            }
            else
                handle_gamepad_event(app.tracker, app.event);
        }

        if (!app.running)
            break;
        if (app.retry_progress_save && SDL_TICKS_PASSED(SDL_GetTicks(), app.next_progress_retry))
            autosave_progress(app);

        app.keys = SDL_GetKeyboardState(nullptr);
        app.frame = poll_frame_input(app.tracker, app.keys);
        app.pause_now = app.tracker.pause_pressed;
        app.tracker.pause_pressed = false;
        app.equip_now = app.tracker.pending_equip;
        app.tracker.pending_equip = false;
        app.did_step = false;
        speedrun_frame(app);
        if (randomizer_frame(app))
            continue;

        if (app.mode != MODE_SANDBOX_MAP && app.return_map != MODE_SANDBOX_MAP && app.frame.devil_toggled && app.trans.phase == SceneTrans::NONE && app.mode != MODE_DEVIL)
        {
            app.level_from_map = (app.mode == MODE_WORLDMAP);
            app.level_difficulty = 1;
            start_transition(app, MODE_DEVIL, 0, 0.35f, 2);
            app.prev_ticks = SDL_GetPerformanceCounter();
            continue;
        }

        if (app.mode != MODE_SANDBOX_MAP && app.return_map != MODE_SANDBOX_MAP && app.frame.map_toggled && app.active_save < 0 && app.trans.phase == SceneTrans::NONE)
        {
            AppMode next = (app.mode == MODE_TITLE) ? MODE_HOUSE
                         : (app.mode == MODE_HOUSE) ? MODE_TUTORIAL
                         : (app.mode == MODE_TUTORIAL) ? MODE_WORLDMAP
                         : (app.mode == MODE_WORLDMAP) ? MODE_LEVEL
                         : (app.mode == MODE_LEVEL) ? MODE_DEVIL
                         : (app.mode == MODE_DEVIL) ? MODE_SLIME
                         : MODE_TITLE;
            enter_mode(app, next, next == MODE_TITLE ? 1 : 2);
            app.prev_ticks = SDL_GetPerformanceCounter();
            continue;
        }

        if (app.frame.debug_toggled)
        {
            app.show_debug = !app.show_debug;
            app.did_step = true;
        }

        app.now_ticks = SDL_GetPerformanceCounter();
        app.frame_time = (double)(app.now_ticks - app.prev_ticks) / app.freq;
        app.prev_ticks = app.now_ticks;
        if (app.frame_time < 0.0)
            app.frame_time = 0.0;
        if (app.frame_time > 0.1)
            app.frame_time = 0.1;

        app.is_60hz_vsync = app.applied_vsync && (app.display_hz >= 58 && app.display_hz <= 62);
        app.high_hz_vsync = app.applied_vsync && (app.display_hz > 65);
        if (!app.photo_paused && app.is_60hz_vsync)
        {
            // Tyler Glaiel VSync snap: absorbe el jitter de DWM en monitores 59.94/60 Hz.
            if (app.frame_time >= (1.0 / 64.0) && app.frame_time <= (1.0 / 56.0))
                app.frame_time = app.FIXED_DT;
            else if (app.frame_time >= (2.0 / 64.0) && app.frame_time <= (2.0 / 56.0))
                app.frame_time = 2.0 * app.FIXED_DT;
        }

        if (!app.paused && app.mode != MODE_TITLE && app.mode != MODE_INTRO_CUTSCENE && app.mode != MODE_ISLE_CUTSCENE && app.trans.phase == SceneTrans::NONE && app.frame.photo_pause_toggled)
        {
            app.photo_paused = !app.photo_paused;
            if (app.photo_paused)
            {
                stop_all_sfx(&app.audio);
                app.frozen_render_time = (double)(app.now_ticks - app.render_start_ticks) / app.freq;
            }
            app.accumulator = 0.0;
            app.did_step = true;
        }

        app.photo_step = app.photo_paused && app.frame.frame_step_pressed;
        if (app.photo_paused)
        {
            app.accumulator = app.photo_step ? app.FIXED_DT : 0.0;
            if (app.photo_step)
                app.frozen_render_time += app.FIXED_DT;
        }
        else
        {
            app.accumulator += app.frame_time;
            if (app.is_60hz_vsync && app.accumulator >= app.FIXED_DT - 0.0015 && app.accumulator < app.FIXED_DT)
                app.accumulator = app.FIXED_DT;
            if (app.accumulator > 4.0 * app.FIXED_DT)
                app.accumulator = 4.0 * app.FIXED_DT;
        }

        

        

        if (step_loading_screen(app) == LOOP_CONTINUE)
            continue;

        if (step_transition(app) == LOOP_CONTINUE)
            continue;

        {
            const LoopStep step = step_sandbox_map(app);
            if (step == LOOP_BREAK)
                break;
            if (step == LOOP_CONTINUE)
                continue;
        }

        if (step_pause(app) == LOOP_CONTINUE)
            continue;

        if (step_title(app) == LOOP_CONTINUE)
            continue;
        if (app.mode != MODE_WORLDMAP && app.mode != MODE_SHOP && app.mode != MODE_INTRO_CUTSCENE && app.mode != MODE_ISLE_CUTSCENE)
            app.tracker.menu = {};

        if (step_intro_cutscene(app) == LOOP_CONTINUE)
            continue;

        if (step_isle_cutscene(app) == LOOP_CONTINUE)
            continue;

        if (step_house(app) == LOOP_CONTINUE)
            continue;

        if (step_tutorial(app) == LOOP_CONTINUE)
            continue;

        if (step_shop(app) == LOOP_CONTINUE)
            continue;

        if (step_worldmap(app) == LOOP_CONTINUE)
            continue;

        step_retry(app);
        randomizer_gear(app);

        step_simulation(app);

        if (step_special_levels(app) == LOOP_CONTINUE)
            continue;

        if (step_results(app) == LOOP_CONTINUE)
            continue;

        step_level_frame(app);
    }

    if (app.retry_progress_save)
        save_profile(app);
    audio_shutdown(&app.audio);
    title_menu_free_assets(app.menu_assets);
    house_free_assets(app.house_assets);
    tutorial_free_assets(app.tutorial_assets);
    worldmap_free_assets(app.map_assets);
    equip_menu_free_assets(app.equip_assets);
    render_weapons_free();
    free_sprite(app.shared_grain);
    for (int i = 0; i < HGLASS_ATLAS_PAGES; ++i)
        free_sprite(app.hourglass_pages[i]);
    film_grain_free();
    diorama_fx_free();
    if (app.bank_loaded)
    {
        free_sound_bank(app.bank);
        weapon_sfx_free();
    }
    if (app.level_assets_loaded)
        free_level_assets(app.assets);
    close_gamepad(app.tracker);
    supers_shutdown();
    SDL_DestroyRenderer(app.renderer);
    SDL_DestroyWindow(app.window);
    SDL_Quit();
    return 0;
}
