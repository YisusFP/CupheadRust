// Partida guardada, banco de sonido, liberacion de assets entre escenas y opciones del menu.
#include "app.h"
#include "isle2_mode.h"
#include <algorithm>
#include <cstdio>
#include <cstring>

const SlotProgress & current_progress(App &app)
{
    return app.active_save >= 0 && app.active_save < 3 ? app.profile_progress.slots[app.active_save] : app.no_progress;
}

bool save_profile(App &app)
{
    if (!title_menu_save_profile(app.menu_state, app.profile_progress))
        return false;
    app.retry_progress_save = false;
    return true;
}

void autosave_progress(App &app)
{
    if (!save_profile(app))
    {
        app.retry_progress_save = true;
        app.next_progress_retry = SDL_GetTicks() + 1000;
    }
}

void ensure_bank(App &app)
{
    if (!app.bank_loaded)
    {
        app.bank = load_sound_bank();
        weapon_sfx_load();
        app.bank_loaded = true;
    }
}

void free_inactive_assets(App &app, AppMode keep)
{
    if (keep != MODE_TITLE)
        title_menu_free_assets(app.menu_assets);
    if (keep != MODE_INTRO_CUTSCENE)
        intro_cutscene_free_assets(app.icut_assets);
    if (keep != MODE_ISLE_CUTSCENE)
        isle_cutscene_free(app.isle_cut_assets);
    if (keep != MODE_HOUSE)
        house_free_assets(app.house_assets);
    if (keep != MODE_TUTORIAL)
        tutorial_free_assets(app.tutorial_assets);
    if (keep != MODE_WORLDMAP && keep != MODE_SHOP)
    {
        worldmap_free_assets(app.map_assets);
        equip_menu_free_assets(app.equip_assets);
        app.equip = {};
        app.map_contract = {};
    }
    bool keep_level = (keep == MODE_LEVEL || keep == MODE_DEVIL || keep == MODE_SLIME || keep == MODE_FROGS || keep == MODE_FLOWER || keep == MODE_BLIMP || keep == MODE_FOREST || keep == MODE_TREE || keep == MODE_MAUSOLEUM || keep == MODE_SHMUP_TUTORIAL || keep == MODE_DICE_GATE || keep == MODE_CUSTOM || keep == MODE_CLOWN || keep == MODE_BARONESS || keep == MODE_DJIMMI || keep == MODE_WALLY || keep == MODE_GRIM || keep == MODE_BEE || keep == MODE_PIRATE || keep == MODE_MOUSE || keep == MODE_ROBOT || keep == MODE_SALLY || keep == MODE_MERMAID || keep == MODE_TRAIN || keep == MODE_CIRCUS || keep == MODE_FUNHOUSE || keep == MODE_MOUNTAIN || keep == MODE_HARBOUR || keep == MODE_PALACE);
    const uint8_t island = isle2_kind(keep, app.custom_flight);
    const bool is_isle3_plane = (keep == MODE_MERMAID);
    const bool is_isle3_ground = (keep == MODE_BEE || keep == MODE_PIRATE || keep == MODE_MOUSE || keep == MODE_TRAIN || keep == MODE_CIRCUS || keep == MODE_FUNHOUSE || keep == MODE_MOUNTAIN || keep == MODE_HARBOUR);
    uint8_t want_kind = island ? island : (keep == MODE_DEVIL) ? 2 : (keep == MODE_SLIME) ? 3 : (keep == MODE_FROGS) ? 4 : (keep == MODE_FLOWER) ? 5 : (keep == MODE_BLIMP || keep == MODE_SHMUP_TUTORIAL || is_isle3_plane) ? 6 : (keep == MODE_FOREST) ? 7 : (keep == MODE_TREE) ? 8 : (keep == MODE_LEVEL || keep == MODE_MAUSOLEUM || keep == MODE_DICE_GATE || keep == MODE_CUSTOM || is_isle3_ground) ? 1 : 0;
    if (app.level_assets_loaded && (!keep_level || app.loaded_level_kind != want_kind))
    {
        free_level_assets(app.assets);
        app.level_assets_loaded = false;
        app.loaded_level_kind = 0;
    }
}

uint8_t isle2_level_of(AppMode mode)
{
    switch (mode)
    {
    case MODE_BARONESS: return ISLE2_BARONESS;
    case MODE_DJIMMI: return ISLE2_DJIMMI;
    case MODE_CLOWN: return ISLE2_CLOWN;
    case MODE_GRIM: return ISLE2_GRIM;
    case MODE_WALLY: return ISLE2_WALLY;
    case MODE_CIRCUS: return ISLE2_CIRCUS;
    case MODE_FUNHOUSE: return ISLE2_FUNHOUSE;
    default: return ISLE2_NONE;
    }
}

uint8_t isle3_level_of(AppMode mode)
{
    switch (mode)
    {
    case MODE_BEE: return ISLE3_BEE;
    case MODE_PIRATE: return ISLE3_PIRATE;
    case MODE_SALLY: return ISLE3_SALLY;
    case MODE_MOUSE: return ISLE3_MOUSE;
    case MODE_ROBOT: return ISLE3_ROBOT;
    case MODE_MERMAID: return ISLE3_MERMAID;
    case MODE_TRAIN: return ISLE3_TRAIN;
    case MODE_HARBOUR: return ISLE3_HARBOUR;
    case MODE_MOUNTAIN: return ISLE3_MOUNTAIN;
    default: return ISLE3_NONE;
    }
}

uint8_t isle4_level_of(App &app)
{
    if (!app.level_from_map || profile_map_world(current_progress(app)) != 4)
        return ISLE4_NONE;
    return app.mode == MODE_PALACE ? ISLE4_DICE : app.mode == MODE_DEVIL ? ISLE4_DEVIL : ISLE4_NONE;
}

void apply_saved_coins(App &app)
{
    const SlotProgress &p = current_progress(app);
    switch (app.mode)
    {
    case MODE_FOREST: platforming_set_saved_coins(&app.state, p.forest_coins); break;
    case MODE_TREE: platforming_set_saved_coins(&app.state, p.tree_coins); break;
    case MODE_CIRCUS: platforming_set_saved_coins(&app.state, p.isle2.coins[0]); break;
    case MODE_FUNHOUSE: platforming_set_saved_coins(&app.state, p.isle2.coins[1]); break;
    case MODE_HARBOUR: platforming_set_saved_coins(&app.state, p.isle3.coins[0]); break;
    case MODE_MOUNTAIN: platforming_set_saved_coins(&app.state, p.isle3.coins[1]); break;
    default: break;
    }
}

float music_scale(App &app)
{
    return menu_slider_gain(app.menu_state.master_vol) * menu_slider_gain(app.menu_state.music_vol);
}

float sfx_scale(App &app)
{
    return menu_slider_gain(app.menu_state.master_vol) * menu_slider_gain(app.menu_state.sfx_vol);
}

void apply_menu_options(App &app)
{
    const bool fullscreen = (SDL_GetWindowFlags(app.window) & SDL_WINDOW_FULLSCREEN) != 0;
    if (fullscreen != app.menu_state.fullscreen &&
        SDL_SetWindowFullscreen(app.window, app.menu_state.fullscreen ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0) != 0)
    {
        std::fprintf(stderr, "Pantalla completa: %s\n", SDL_GetError());
        app.menu_state.fullscreen = fullscreen;
    }
    if (!app.menu_state.fullscreen && app.applied_resolution != app.menu_state.resolution)
    {
        static const int RES_W[3] = {1280, 1600, 1920};
        static const int RES_H[3] = {720, 900, 1080};
        uint8_t ridx = (app.menu_state.resolution < 3) ? app.menu_state.resolution : 0;
        SDL_SetWindowSize(app.window, RES_W[ridx], RES_H[ridx]);
        SDL_SetWindowPosition(app.window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
        app.applied_resolution = ridx;
    }
    if (app.applied_vsync != app.menu_state.vsync)
    {
        SDL_RenderSetVSync(app.renderer, app.menu_state.vsync ? 1 : 0);
        app.applied_vsync = app.menu_state.vsync;
    }
    app.display_hz = query_display_refresh_hz(app.window);
    audio_set_mix(&app.audio, music_scale(app), sfx_scale(app));
    if (app.audio.dev)
        SDL_LockAudioDevice(app.audio.dev);
    app.audio.vintage_enabled = app.menu_state.vintage_mode;
    if (app.audio.dev)
        SDL_UnlockAudioDevice(app.audio.dev);
}
