#pragma once
#include <cmath>
#include <SDL.h>
#include <cstdint>
#include "chroma_shift.h"
#include "assets.h"
#include "audio.h"
#include "bitmap_font.h"
#include "input.h"
#include "title_menu_atlas.h"

const uint8_t MENU_SCREEN_SPLASH = 0;
const uint8_t MENU_SCREEN_TITLE = 1;
const uint8_t MENU_SCREEN_MAIN = 2;
const uint8_t MENU_SCREEN_SLOTS = 3;
const uint8_t MENU_SCREEN_PLAYER_SELECT = 4;
const uint8_t MENU_SCREEN_CONFIRM_DELETE = 5;
const uint8_t MENU_SCREEN_OPTIONS = 6;
const uint8_t MENU_SCREEN_OPT_AUDIO = 7;
const uint8_t MENU_SCREEN_OPT_VISUAL = 8;
const uint8_t MENU_SCREEN_OPT_CONTROLS = 9;
const uint8_t MENU_SCREEN_OPT_LANGUAGE = 10;
const uint8_t MENU_SCREEN_PAUSE = 11;

const uint8_t MENU_ACT_NONE = 0;
const uint8_t MENU_ACT_START_NEW_GAME = 1;
const uint8_t MENU_ACT_CONTINUE_GAME = 2;
const uint8_t MENU_ACT_QUIT = 3;
const uint8_t MENU_ACT_APPLY_OPTIONS = 4;
const uint8_t MENU_ACT_PAUSE_RESUME = 5;
const uint8_t MENU_ACT_PAUSE_RETRY = 6;
const uint8_t MENU_ACT_PAUSE_EXIT_MAP = 7;
const uint8_t MENU_ACT_PAUSE_EXIT_TITLE = 8;
const uint8_t MENU_ACT_SAVE_SLOTS = 9;

const uint32_t MENU_SFX_MDHR_STING = 1u << 0;
const uint32_t MENU_SFX_START_BGM = 1u << 1;
const uint32_t MENU_SFX_MOVE = 1u << 2;
const uint32_t MENU_SFX_SELECT = 1u << 3;
const uint32_t MENU_SFX_CONFIRM = 1u << 4;
const uint32_t MENU_SFX_BACK = 1u << 5;
const uint32_t MENU_SFX_LEVEL_SELECT = 1u << 6;
const uint32_t MENU_SFX_SLOT_MOVE = 1u << 7;
const uint32_t MENU_SFX_PLAYER_OK = 1u << 8;
const uint32_t MENU_SFX_LOCKED = 1u << 9;
const uint32_t MENU_SFX_ALT_BGM = 1u << 10; // codigo secreto del titulo

const uint8_t PSEL_NONE = 0;
const uint8_t PSEL_ZOOM_IN = 1;
const uint8_t PSEL_ACTIVE = 2;
const uint8_t PSEL_ZOOM_OUT = 3;
const uint8_t PSEL_CONFIRM = 4;
const uint8_t PSEL_LAUNCH = 5;

struct SaveSlot
{
    bool used;
    bool is_mugman;
    uint8_t percent;
    uint8_t world; // 0 = casa, 1..4 = isla
};

struct MenuState
{
    uint8_t screen;
    uint8_t main_cursor;
    uint8_t slot_cursor;
    uint8_t player_cursor;
    uint8_t delete_cursor;
    uint8_t opt_cursor;
    uint8_t sub_cursor;
    uint8_t pause_cursor;
    uint8_t master_vol;
    uint8_t music_vol;
    uint8_t sfx_vol;
    bool vintage_mode;
    uint8_t resolution;
    bool fullscreen;
    bool vsync;
    uint8_t overscan;
    uint8_t brightness;
    uint8_t color_bleed;
    uint8_t filter;
    uint8_t language;
    bool bgm_started;
    bool sting_played;
    bool title_fading;
    bool in_pause;
    bool pause_has_retry;
    bool pause_has_map;
    uint8_t action;
    uint8_t active_slot;
    uint8_t pselect_phase;
    uint8_t konami_idx;
    uint8_t konami_done;
    uint8_t _p2;
    float timer;
    float world_time;
    float title_fade;
    float pselect_timer;
    float slot_noise_timer;
    uint32_t sfx_flags;
    SaveSlot slots[3];
};

static_assert(sizeof(MenuInput) == 8, "FFI MenuInput size mismatch");
static_assert(sizeof(SaveSlot) == 4, "FFI SaveSlot size mismatch");
static_assert(sizeof(MenuState) == 68, "FFI MenuState size mismatch");

extern "C"
{
    void menu_init(MenuState *state, bool skip_splash);
    void menu_open_pause(MenuState *state, bool has_retry, bool has_map);
    void menu_update(MenuState *state, const MenuInput *input, float dt);
    void menu_set_unlocked_filters(uint8_t mask);
}

struct TitleMenuAssets
{
    bool loaded;
    bool title_loaded;
    bool slot_loaded;
    bool iris_loaded;
    int mdhr_cached_page[2];
    Sprite mdhr_cache[2];
    int mdhr_lru_next;

    Sprite title_pages[TITLE_ATLAS_PAGES];
    Sprite slot_page;
    Sprite ui_official;
    Sprite iris_pages[UI_ATLAS_PAGES];
    BitmapFontBank fonts;

    SDL_Texture *postfx_target;
    SDL_Texture *postfx_stream;
    SDL_Texture *vignette_tex;
    uint32_t *postfx_buf;

    SoundClip sfx_mdhr_sting;
    SoundClip sfx_optical_start;
    bool optical_played;
    SoundClip sfx_player_confirm;
    SoundClip sfx_level_select;
    SoundClip sfx_menu_move;
    SoundClip sfx_menu_select;
    SoundClip sfx_menu_confirm;
    SoundClip sfx_menu_back;
    SoundClip sfx_menu_locked;
    SoundClip sfx_slot_move[3];
    uint8_t slot_move_idx;
};

void title_menu_load_base(SDL_Renderer *r, TitleMenuAssets &assets);
void title_menu_sync_stage(SDL_Renderer *r, TitleMenuAssets &assets, uint8_t screen);
void title_menu_free_assets(TitleMenuAssets &assets);
void title_menu_dispatch_audio(AudioEngine &audio, TitleMenuAssets &assets, const MenuState &ms, float sfx_scale);
bool title_menu_needs_postfx(const MenuState &ms, bool in_menu = false);
bool title_menu_begin_postfx(SDL_Renderer *r, const MenuState &ms, TitleMenuAssets &assets, bool in_menu = false);
void title_menu_end_postfx(SDL_Renderer *r, const MenuState &ms, TitleMenuAssets &assets, bool in_menu = false,
                           bool apply_chroma = true, bool apply_tone = true, float chroma_weight = 1.0f,
                           const ChromaShift *shift = nullptr); // `shift`: el de este cuadro en vez del fijo
void title_menu_draw_grain(SDL_Renderer *r, SDL_Texture *film_grain, float world_time);
void title_menu_draw_projector(SDL_Renderer *r, TitleMenuAssets &assets, float world_time, bool strong = false);
void title_menu_render_bg(SDL_Renderer *r, const MenuState &ms, TitleMenuAssets &assets, SDL_Texture *film_grain);
void title_menu_render_labels(SDL_Renderer *r, const MenuState &ms, const TitleMenuAssets &assets);
void title_menu_render(SDL_Renderer *r, const MenuState &ms, TitleMenuAssets &assets, SDL_Texture *film_grain);
void title_menu_render_overlay(SDL_Renderer *r, const MenuState &ms, const TitleMenuAssets &assets, bool bg_only = false);
void title_menu_render_overlay_labels(SDL_Renderer *r, const MenuState &ms, const TitleMenuAssets &assets);
void title_menu_draw_iris(SDL_Renderer *r, TitleMenuAssets &assets, float norm_progress, bool opening);


// OptionsGUI.cs: slider 0..10 -> 0 = silencio, 1..10 = -48..0 dB (ganancia lineal).
inline float menu_slider_gain(uint8_t idx)
{
    if (idx == 0)
        return 0.0f;
    if (idx > 10)
        idx = 10;
    return std::pow(10.0f, (-48.0f + 48.0f * (float)idx / 10.0f) / 20.0f);
}
