#include "intro_cutscene.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace
{
static uint32_t next_rng(uint32_t &rng)
{
    rng = rng * 1664525u + 1013904223u;
    return rng;
}

static void draw_sheet_cell(SDL_Renderer *r, const Sprite sheets[], int frame_idx,
                            int cols, int per_sheet, Uint8 alpha = 255)
{
    int sheet = frame_idx / per_sheet;
    int local = frame_idx % per_sheet;
    int col = local % cols;
    int row = local / cols;
    SDL_Texture *tex = sheets[sheet].tex;
    if (!tex)
        return;
    SDL_Rect src = {col * INTRO_CELL_W, row * INTRO_CELL_H, INTRO_CELL_W, INTRO_CELL_H};
    SDL_FRect dst = {0.0f, 0.0f, 1280.0f, 720.0f};
    SDL_SetTextureAlphaMod(tex, alpha);
    SDL_RenderCopyF(r, tex, &src, &dst);
    SDL_SetTextureAlphaMod(tex, 255);
}
// Clip 0: abre el libro. Clip n: pasa de la pagina n a la n+1.
static int clip_key(int clip, float t)
{
    int k = (int)(t * INTRO_FPS + 0.01f);
    if (clip == 0)
        k = std::max(0, k - (INTRO_COVER_HOLD - 1));
    return std::min(INTRO_KEYS[clip] - 1, std::max(0, k));
}

static float clip_length(int clip)
{
    const int hold = clip == 0 ? INTRO_COVER_HOLD - 1 : 0;
    return (float)(INTRO_KEYS[clip] - 1 + hold) / INTRO_FPS;
}

static int state_clip(const IntroCutsceneState &s)
{
    const int clip = s.phase == ICUT_OPENING ? 0 : s.phase == ICUT_TURNING ? s.page + 1 : s.page;
    return std::min(INTRO_CUTSCENE_PAGES - 1, std::max(0, clip));
}
} // namespace

int intro_cutscene_key(const IntroCutsceneState &s)
{
    if (s.phase == ICUT_ENDING || s.phase == ICUT_DONE)
        return s.end_key;
    const int clip = state_clip(s);
    int first = 0;
    for (int i = 0; i < clip; ++i)
        first += INTRO_KEYS[i];
    const bool moving = s.phase == ICUT_OPENING || s.phase == ICUT_TURNING;
    return first + (moving ? clip_key(clip, s.phase_t) : INTRO_KEYS[clip] - 1);
}

void intro_cutscene_load_assets(SDL_Renderer *r, IntroCutsceneAssets &a)
{
    if (a.loaded)
        return;
    char path[96];
    for (int i = 0; i < INTRO_CUTSCENE_PAGES; ++i)
    {
        std::snprintf(path, sizeof(path), "assets/intro_cutscene/page_%02d.png", i + 1);
        a.pages[i] = load_sprite(r, path, SDL_BLENDMODE_NONE);
    }
    for (int i = 0; i < INTRO_OPEN_SHEETS; ++i)
    {
        std::snprintf(path, sizeof(path), "assets/intro_cutscene/open_%d.png", i);
        a.open_sheets[i] = load_sprite(r, path, SDL_BLENDMODE_NONE);
    }
    for (int i = 0; i < 10; ++i)
    {
        std::snprintf(path, sizeof(path), "assets/intro_cutscene/turn_%02d.png", i + 1);
        a.turn_sheets[i] = load_sprite(r, path, SDL_BLENDMODE_NONE);
    }
    a.arrow = load_sprite(r, "assets/map_ui/speech_bubble_arrow.png", SDL_BLENDMODE_BLEND);
    for (int i = 0; i < 3; ++i)
    {
        std::snprintf(path, sizeof(path), "assets/audio/sfx_intro_pageturn_%02d.wav", i + 1);
        a.sfx_pageturn[i] = load_wav(path);
    }
    a.sfx_devil_laugh = load_wav("assets/audio/sfx_intro_devil_laugh.wav");
    a.sfx_dice_roll = load_wav("assets/audio/sfx_intro_dice_roll.wav");
    a.sfx_devil_slam = load_wav("assets/audio/sfx_intro_devil_slam.wav");
    a.sfx_devil_kick = load_wav("assets/audio/sfx_intro_devil_kick.wav");
    a.loaded = true;
}

void intro_cutscene_free_assets(IntroCutsceneAssets &a)
{
    if (!a.loaded)
        return;
    for (int i = 0; i < INTRO_CUTSCENE_PAGES; ++i)
        free_sprite(a.pages[i]);
    for (int i = 0; i < INTRO_OPEN_SHEETS; ++i)
        free_sprite(a.open_sheets[i]);
    for (int i = 0; i < 10; ++i)
        free_sprite(a.turn_sheets[i]);
    free_sprite(a.arrow);
    for (int i = 0; i < 3; ++i)
        free_wav(&a.sfx_pageturn[i]);
    free_wav(&a.sfx_devil_laugh);
    free_wav(&a.sfx_dice_roll);
    free_wav(&a.sfx_devil_slam);
    free_wav(&a.sfx_devil_kick);
    a.loaded = false;
}

void intro_cutscene_init(IntroCutsceneState &s, uint32_t seed)
{
    s = {};
    s.phase = ICUT_OPENING;
    s.page = 0;
    s.rng = seed | 1u;
}

bool intro_cutscene_update(IntroCutsceneState &s, AudioEngine &audio, const SoundBank &bank,
                           const IntroCutsceneAssets &a, bool any_btn_pressed, bool pause_pressed, float dt)
{
    if (s.phase == ICUT_DONE)
        return true;

    s.total_t += dt;
    s.phase_t += dt;
    s.wait_t += dt;

    // IntroCutscene.cs: skip allowed after 1.0s via Pause button
    if (s.total_t >= 1.0f && pause_pressed && s.phase != ICUT_ENDING)
    {
        s.end_key = intro_cutscene_key(s);
        s.phase = ICUT_ENDING;
        s.phase_t = 0.0f;
        s.skipped = true;
        audio_play_sfx(audio, bank.sfx_menu_select, 0.70f);
        return false;
    }

    if (s.phase == ICUT_OPENING)
    {
        if (s.phase_t + 1e-4f >= clip_length(0))
        {
            s.phase = ICUT_HOLD;
            s.page = 0;
            // main_cr espera 6 s antes de la primera pagina; el clip de apertura dura 7.
            s.wait_t = s.phase_t - 6.0f;
            s.phase_t = 0.0f;
            s.arrow_visible = false;
            s.arrow_alpha = 0.0f;
        }
        return false;
    }

    if (s.phase == ICUT_HOLD)
    {
        // main_cr: WaitForSeconds(1.75) corre a la vez que el giro, no despues.
        if (s.wait_t + 1e-4f >= 1.75f)
        {
            s.arrow_visible = true;
            s.arrow_alpha = 0.35f * std::min(1.0f, std::max(0.0f, s.wait_t - 1.75f) / 0.25f);
        }
        if (s.arrow_visible && any_btn_pressed)
        {
            s.arrow_visible = false;
            s.arrow_alpha = 0.0f;
            s.wait_t = 0.0f;
            // IntroCutscene.cs story SFX cues on advancing from pages 2, 4, 5, 8 (0-based)
            const SoundClip *story_clip = nullptr;
            if (s.page == 2)      story_clip = &a.sfx_devil_laugh;
            else if (s.page == 4) story_clip = &a.sfx_dice_roll;
            else if (s.page == 5) story_clip = &a.sfx_devil_slam;
            else if (s.page == 8) story_clip = &a.sfx_devil_kick;
            if (story_clip && story_clip->data)
            {
                if (audio.dev) SDL_LockAudioDevice(audio.dev);
                audio_play_sfx_unlocked(&audio, story_clip, 0.80f);
                if (audio.dev) SDL_UnlockAudioDevice(audio.dev);
            }
            if (s.page + 1 >= INTRO_CUTSCENE_PAGES)
            {
                s.end_key = intro_cutscene_key(s);
                s.phase = ICUT_ENDING;
                s.phase_t = 0.0f;
            }
            else
            {
                audio_play_sfx(audio, bank.sfx_menu_select, 0.55f); // NextPageSFX: no suena al cerrar la ultima.
                int pt = (int)(next_rng(s.rng) % 3u);
                if (a.sfx_pageturn[pt].data)
                {
                    if (audio.dev) SDL_LockAudioDevice(audio.dev);
                    audio_play_sfx_unlocked(&audio, &a.sfx_pageturn[pt], 0.80f);
                    if (audio.dev) SDL_UnlockAudioDevice(audio.dev);
                }
                s.phase = ICUT_TURNING;
                s.phase_t = 0.0f;
            }
        }
        return false;
    }

    if (s.phase == ICUT_TURNING)
    {
        if (s.phase_t + 1e-4f >= clip_length(state_clip(s)))
        {
            s.page = std::min(INTRO_CUTSCENE_PAGES - 1, s.page + 1);
            s.phase = ICUT_HOLD;
            s.phase_t = 0.0f;
            s.arrow_visible = false;
            s.arrow_alpha = 0.0f;
        }
        return false;
    }

    if (s.phase == ICUT_ENDING)
    {
        const float end_dur = s.skipped ? 0.25f : 0.75f;
        float u = std::min(1.0f, s.phase_t / end_dur);
        if (audio.dev) SDL_LockAudioDevice(audio.dev);
        audio.music.vol_q8 = (int32_t)(0.24f * (1.0f - u) * 256.0f);
        if (audio.dev) SDL_UnlockAudioDevice(audio.dev);
        if (s.phase_t >= end_dur)
        {
            s.phase = ICUT_DONE;
            return true;
        }
    }
    return false;
}

void intro_cutscene_render(SDL_Renderer *r, const IntroCutsceneState &s, const IntroCutsceneAssets &a,
                           SDL_Texture * /*film_grain*/)
{
    SDL_SetRenderDrawColor(r, 8, 6, 6, 255);
    SDL_RenderClear(r);

    // Las hojas de PC llevan uno de cada dos cuadros del clip; el ultimo del clip es la pagina completa.
    int clip = 0;
    int key = intro_cutscene_key(s);
    while (clip < INTRO_CUTSCENE_PAGES - 1 && key >= INTRO_KEYS[clip])
        key -= INTRO_KEYS[clip++];
    const bool moving = key < INTRO_KEYS[clip] - 1;
    if (moving && clip == 0)
        draw_sheet_cell(r, a.open_sheets, std::min(INTRO_OPEN_FRAMES - 1, key / 2), INTRO_OPEN_COLS,
                        INTRO_OPEN_COLS * INTRO_OPEN_ROWS);
    else if (moving)
        draw_sheet_cell(r, &a.turn_sheets[clip - 1], std::min(INTRO_TURN_FRAMES[clip - 1] - 1, key / 2),
                        INTRO_TURN_COLS, INTRO_TURN_FRAMES[clip - 1]);
    else if (a.pages[clip].tex)
        SDL_RenderCopy(r, a.pages[clip].tex, nullptr, nullptr);

    intro_cutscene_render_overlay(r, s, a);
}

void intro_cutscene_render_overlay(SDL_Renderer *r, const IntroCutsceneState &s, const IntroCutsceneAssets &a)
{
    if (s.phase == ICUT_HOLD && s.arrow_visible && a.arrow.tex && s.arrow_alpha > 0.01f)
    {
        Uint8 alpha = (Uint8)std::min(255.0f, std::max(0.0f, s.arrow_alpha * 255.0f));
        const float aw = (float)a.arrow.w * 1.15f;
        const float ah = (float)a.arrow.h * 1.15f;
        const SDL_FRect dst = {1188.0f - aw, 668.0f - ah, aw, ah};
        SDL_SetTextureAlphaMod(a.arrow.tex, alpha);
        SDL_RenderCopyF(r, a.arrow.tex, nullptr, &dst);
        SDL_SetTextureAlphaMod(a.arrow.tex, 255);
    }

    // anim_cutscene_intro_12: "Fade" cubre la ultima pagina de negro en 0.75 s.
    if (s.phase == ICUT_ENDING || s.phase == ICUT_DONE)
    {
        const float u = std::min(1.0f, s.phase_t / (s.skipped ? 0.25f : 0.75f));
        const SDL_FRect all = {0.0f, 0.0f, 1280.0f, 720.0f};
        SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(r, 0, 0, 0, (Uint8)(u * 255.0f));
        SDL_RenderFillRectF(r, &all);
    }
}
