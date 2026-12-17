// Partida guardada, banco de sonido, liberacion de assets entre escenas y opciones del menu.
#include "app.h"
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
    if (FILE* marker = std::fopen("build/mobile-pacing", "ab")) std::fclose(marker);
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
    bool keep_level = (keep == MODE_LEVEL || keep == MODE_DEVIL || keep == MODE_SLIME || keep == MODE_FROGS || keep == MODE_FLOWER || keep == MODE_BLIMP || keep == MODE_FOREST || keep == MODE_TREE || keep == MODE_MAUSOLEUM || keep == MODE_SHMUP_TUTORIAL || keep == MODE_DICE_GATE);
    uint8_t want_kind = (keep == MODE_DEVIL) ? 2 : (keep == MODE_SLIME) ? 3 : (keep == MODE_FROGS) ? 4 : (keep == MODE_FLOWER) ? 5 : (keep == MODE_BLIMP || keep == MODE_SHMUP_TUTORIAL) ? 6 : (keep == MODE_FOREST) ? 7 : (keep == MODE_TREE) ? 8 : (keep == MODE_LEVEL || keep == MODE_MAUSOLEUM || keep == MODE_DICE_GATE) ? 1 : 0;
    if (app.level_assets_loaded && (!keep_level || app.loaded_level_kind != want_kind))
    {
        free_level_assets(app.assets);
        app.level_assets_loaded = false;
        app.loaded_level_kind = 0;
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
    // Android owns the display resolution and the immersive window.
    app.menu_state.fullscreen = true;
    if (app.applied_vsync != app.menu_state.vsync)
    {
        if (SDL_RenderSetVSync(app.renderer, app.menu_state.vsync ? 1 : 0) == 0)
            app.applied_vsync = app.menu_state.vsync;
        else
            SDL_LogWarn(SDL_LOG_CATEGORY_RENDER, "VSync: %s", SDL_GetError());
    }
    app.display_hz = query_display_refresh_hz(app.window);
    audio_set_mix(&app.audio, music_scale(app), sfx_scale(app));
    if (app.audio.dev)
        SDL_LockAudioDevice(app.audio.dev);
    app.audio.vintage_enabled = app.menu_state.vintage_mode;
    if (app.audio.dev)
        SDL_UnlockAudioDevice(app.audio.dev);
}
