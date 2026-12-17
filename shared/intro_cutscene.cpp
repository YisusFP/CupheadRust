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
} // namespace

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

    // IntroCutscene.cs: skip allowed after 1.0s via Pause button
    if (s.total_t >= 1.0f && pause_pressed && s.phase != ICUT_ENDING)
    {
        s.phase = ICUT_ENDING;
        s.phase_t = 0.0f;
        s.skipped = true;
        audio_play_sfx(audio, bank.sfx_menu_select, 0.70f);
        return false;
    }

    if (s.phase == ICUT_OPENING)
    {
        if (s.phase_t >= INTRO_OPEN_DUR)
        {
            s.phase = ICUT_HOLD;
            s.page = 0;
            s.phase_t = 0.0f;
            s.arrow_visible = false;
            s.arrow_alpha = 0.0f;
        }
        return false;
    }

    if (s.phase == ICUT_HOLD)
    {
        if (s.phase_t >= 1.75f)
        {
            s.arrow_visible = true;
            s.arrow_alpha = 0.35f * std::min(1.0f, (s.phase_t - 1.75f) / 0.25f);
        }
        if (s.arrow_visible && any_btn_pressed)
        {
            s.arrow_visible = false;
            s.arrow_alpha = 0.0f;
            audio_play_sfx(audio, bank.sfx_menu_select, 0.55f);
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
                s.phase = ICUT_ENDING;
                s.phase_t = 0.0f;
            }
            else
            {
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
        float dur = INTRO_TURN_DURS[std::min(9, std::max(0, s.page))];
        if (s.phase_t >= dur)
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

    if (s.phase == ICUT_OPENING)
    {
        int fi = std::min(INTRO_OPEN_FRAMES - 1, std::max(0, (int)(s.phase_t * (float)INTRO_OPEN_FRAMES / INTRO_OPEN_DUR)));
        draw_sheet_cell(r, a.open_sheets, fi, INTRO_OPEN_COLS, INTRO_OPEN_COLS * INTRO_OPEN_ROWS);
        return;
    }

    if (s.phase == ICUT_TURNING)
    {
        int tidx = std::min(9, std::max(0, s.page));
        int cnt = INTRO_TURN_FRAMES[tidx];
        float dur = INTRO_TURN_DURS[tidx];
        int fi = std::min(cnt - 1, std::max(0, (int)(s.phase_t * (float)cnt / dur)));
        draw_sheet_cell(r, &a.turn_sheets[tidx], fi, INTRO_TURN_COLS, cnt);
        return;
    }

    int p = std::min(INTRO_CUTSCENE_PAGES - 1, std::max(0, s.page));
    if (a.pages[p].tex)
        SDL_RenderCopy(r, a.pages[p].tex, nullptr, nullptr);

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
}
