#include "render_end.h"
#include "render_baroness_card.h"
#include "render_bee_card.h"
#include "render_grim_card.h"
#include "render_wally_card.h"
#include "render_robot_card.h"
#include "render_train_card.h"
#include "render_clown_card.h"
#include "render_djimmi_card.h"
#include "render_mermaid_card.h"
#include "render_pirate_card.h"
#include "render_mouse_card.h"
#include "rg_death_cards.h"
#include "render_sally_card.h"
#ifdef __PSP__
#include "render_dice_rey_card.h" // de los minijefes, solo los que ya estan en PSP
#include "render_dice_booze_card.h"
#include "render_dice_chips_card.h"
#include "render_dice_cigar_card.h"
#include "render_dice_domino_card.h"
#include "render_dice_rabbit_card.h"
#include "render_dice_horse_card.h"
#include "render_dice_memory_card.h"
#include "render_dice_roulette_card.h"
#include "render_dice_eightball_card.h"
#else
#include "render_palace_card.h"
#endif
#include "lang.h"
#include "render.h"
#include "render_anim.h"
#include "atlas_text.h"
#include "bitmap_font.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

static const float IRIS_TIME = 0.6666667f;
static const float YOUDIED_LEN = 1.60f;
static const float WIN_SCREEN_START = 6.425f; // KO(1.125) + DeathDelay(2.3) + Fade(3.0)

static const char *GRADE_NAMES[14] = {
    "D-", "D", "D+", "C-", "C", "C+", "B-", "B", "B+", "A-", "A", "A+", "S", "P"
};

namespace
{
BitmapFontBank g_win_fonts = {};
bool g_win_fonts_loaded = false;
SoundClip g_vo_new_record = {};
SoundClip g_vo_perfect = {};
bool g_win_vox_loaded = false;

void ensure_win_ui_assets(SDL_Renderer *r, bool vox = true)
{
    if (!g_win_fonts_loaded)
    {
        const bool a = bmf_load(r, g_win_fonts, BMF_VOGUE_EXTRABOLD);
        const bool b = bmf_load(r, g_win_fonts, BMF_MEMPHIS_MEDIUM);
        g_win_fonts_loaded = a && b;
    }
    if (vox && !g_win_vox_loaded)
    {
        if (!g_vo_new_record.data) g_vo_new_record = load_wav("assets/audio/vo_results_new_record.wav");
        if (!g_vo_perfect.data) g_vo_perfect = load_wav("assets/audio/vo_results_perfect_score.wav");
        g_win_vox_loaded = g_vo_new_record.data && g_vo_perfect.data;
    }
}

// Titulo amarillo con contorno, para los idiomas que no usan el dibujo en ingles.
void draw_results_title(SDL_Renderer *r, const char *text, float cx, float cy)
{
    const float size = bmf_fit(BMF_VOGUE_EXTRABOLD, text, 96.0f, 760.0f);
    const SDL_Color ink = {22, 20, 24, 255};
    static const float RING[8][2] = {{-5, 0}, {5, 0}, {0, -5}, {0, 7}, {-4, -4}, {4, -4}, {-4, 6}, {4, 6}};
    for (const auto &o : RING)
        bmf_draw_text(r, g_win_fonts, BMF_VOGUE_EXTRABOLD, text, cx + o[0], cy + o[1], size, ink, true);
    bmf_draw_text(r, g_win_fonts, BMF_VOGUE_EXTRABOLD, text, cx, cy, size, SDL_Color{252, 201, 61, 255}, true);
}

// Liston blanco que se abre desde el centro (open 0..1) con el texto cuando ya cabe.
void draw_ribbon(SDL_Renderer *r, const char *text, float cx, float cy, float size, float open, Uint8 alpha = 255)
{
    const float scale = size / (float)BMF_DEFS[BMF_VOGUE_EXTRABOLD].size;
    const float full = bmf_measure_line(BMF_VOGUE_EXTRABOLD, text, text + std::strlen(text), scale) * 0.5f + size * 1.1f;
    const float w = full * open, h = size * 0.92f, tail = size * 1.1f * open;
    static const int QUAD[6] = {0, 1, 2, 0, 2, 3};
    for (int pass = 0; pass < 2; ++pass)
    {
        const float e = pass ? 0.0f : 3.0f; // Primero el contorno.
        const SDL_Color c = pass ? SDL_Color{248, 246, 238, alpha} : SDL_Color{22, 20, 24, alpha};
        const SDL_Color d = pass ? SDL_Color{206, 202, 190, alpha} : c;
        const SDL_Vertex v[12] = {
            {{cx - w - tail - e, cy - h + 12.0f - e}, d, {}}, {{cx - w + 10.0f + e, cy - h + 12.0f - e}, d, {}},
            {{cx - w + 10.0f + e, cy + h + 12.0f + e}, d, {}}, {{cx - w - tail * 0.6f - e, cy + h + 12.0f + e}, d, {}},
            {{cx + w - 10.0f - e, cy - h + 12.0f - e}, d, {}}, {{cx + w + tail + e, cy - h + 12.0f - e}, d, {}},
            {{cx + w + tail * 0.6f + e, cy + h + 12.0f + e}, d, {}}, {{cx + w - 10.0f - e, cy + h + 12.0f + e}, d, {}},
            {{cx - w - e, cy - h - e}, c, {}}, {{cx + w + e, cy - h - e}, c, {}},
            {{cx + w + e, cy + h + e}, c, {}}, {{cx - w - e, cy + h + e}, c, {}}};
        SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
        for (int part = 0; part < 12; part += 4) // Dos puntas y el centro.
            SDL_RenderGeometry(r, nullptr, v + part, 4, QUAD, 6);
    }
    if (open > 0.95f)
        bmf_draw_text(r, g_win_fonts, BMF_VOGUE_EXTRABOLD, text, cx, cy, size, SDL_Color{22, 20, 24, alpha}, true);
}

void draw_win_spr(SDL_Renderer *r, const Sprite *pages, int frame_idx, float cx, float cy,
                  float scale = 1.0f, bool flip_x = false, Uint8 alpha = 255)
{
    if (!pages || frame_idx < 0 || frame_idx >= WIN_SPR_COUNT)
        return;
    const SpriteFrame &f = WINSCREEN_FRAMES[frame_idx];
    SDL_Texture *tex = pages[f.page].tex;
    if (!tex)
        return;
    SDL_Rect src = {f.x, f.y, f.w, f.h};
    float draw_x = flip_x ? (cx - (float)(f.ox + f.w) * scale) : (cx + (float)f.ox * scale);
    SDL_FRect dst = {draw_x, cy + (float)f.oy * scale, (float)f.w * scale, (float)f.h * scale};
    SDL_SetTextureAlphaMod(tex, alpha);
    SDL_RenderCopyExF(r, tex, &src, &dst, 0.0, nullptr, flip_x ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
    SDL_SetTextureAlphaMod(tex, 255);
}

void draw_slash_glyph(SDL_Renderer *r, float left_x, float cy, float target_size, SDL_Color col)
{
    const float sc = target_size / 34.0f;
    const SDL_Vertex vertices[] = {
        {{left_x + 1.0f * sc, cy + 12.0f * sc}, col, {}},
        {{left_x + 3.5f * sc, cy + 12.0f * sc}, col, {}},
        {{left_x + 13.5f * sc, cy - 12.0f * sc}, col, {}},
        {{left_x + 11.0f * sc, cy - 12.0f * sc}, col, {}},
    };
    constexpr int indices[] = {0, 1, 2, 0, 2, 3};
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    SDL_RenderGeometry(r, nullptr, vertices, 4, indices, 6);
}

float measure_slash_value_width(int left_val, int right_val, float target_size)
{
    char lb[16], rb[16];
    std::snprintf(lb, sizeof(lb), "%d", left_val);
    std::snprintf(rb, sizeof(rb), "%d", right_val);
    const float sc = target_size / (float)BMF_DEFS[BMF_MEMPHIS_MEDIUM].size;
    const float lw = bmf_measure_line(BMF_MEMPHIS_MEDIUM, lb, lb + std::strlen(lb), sc);
    const float rw = bmf_measure_line(BMF_MEMPHIS_MEDIUM, rb, rb + std::strlen(rb), sc);
    const float sw = 15.0f * (target_size / 34.0f);
    return lw + sw + rw;
}

void draw_slash_value_right(SDL_Renderer *r, int left_val, int right_val, float right_x, float cy,
                            float target_size, SDL_Color col)
{
    char lb[16], rb[16];
    std::snprintf(lb, sizeof(lb), "%d", left_val);
    std::snprintf(rb, sizeof(rb), "%d", right_val);
    const float sc = target_size / (float)BMF_DEFS[BMF_MEMPHIS_MEDIUM].size;
    const float lw = bmf_measure_line(BMF_MEMPHIS_MEDIUM, lb, lb + std::strlen(lb), sc);
    const float rw = bmf_measure_line(BMF_MEMPHIS_MEDIUM, rb, rb + std::strlen(rb), sc);
    const float sw = 15.0f * (target_size / 34.0f);
    const float total_w = lw + sw + rw;
    const float start_x = right_x - total_w;
    bmf_draw_text(r, g_win_fonts, BMF_MEMPHIS_MEDIUM, lb, start_x, cy, target_size, col, false);
    draw_slash_glyph(r, start_x + lw + 1.0f, cy, target_size, col);
    bmf_draw_text(r, g_win_fonts, BMF_MEMPHIS_MEDIUM, rb, right_x - rw, cy, target_size, col, false);
}

void draw_leader_dots(SDL_Renderer *r, float x0, float x1, float cy, SDL_Color col = SDL_Color{239, 227, 194, 215})
{
    if (x1 - x0 < 18.0f)
        return;
    const float sz = 24.0f;
    for (float x = x0 + 6.0f; x + 6.0f < x1; x += 13.0f)
        bmf_draw_text(r, g_win_fonts, BMF_MEMPHIS_MEDIUM, ".", x, cy + 3.0f, sz, col, false);
}
} // namespace

static void draw_end_frame(SDL_Renderer *r, const Sprite *pages, int frame_idx, float cx, float cy,
                           float scale = 1.0f, double angle = 0.0, Uint8 alpha = 255)
{
    const SpriteFrame &f = END_FRAMES[frame_idx];
    if (!pages || !pages[f.page].tex)
        return;
    SDL_Texture *tex = pages[f.page].tex;
    SDL_Rect src = {f.x, f.y, f.w, f.h};
    SDL_FRect dst = {cx + f.ox * scale, cy + f.oy * scale, f.w * scale, f.h * scale};
    SDL_SetTextureAlphaMod(tex, alpha);
    SDL_RenderCopyExF(r, tex, &src, &dst, angle, nullptr, SDL_FLIP_NONE);
    SDL_SetTextureAlphaMod(tex, 255);
}

const char *level_grade_name(uint8_t grade)
{
    return grade >= 1 && grade <= 14 ? GRADE_NAMES[grade - 1] : "";
}

static float goal_seconds(const GameState &state, const EndScreenState &end)
{
    if (end.goal_time > 0.0f)
        return end.goal_time;
    return (state.level_id == LEVEL_DEVIL) ? 180.0f : 120.0f;
}

static float run_seconds(const GameState &state, const EndScreenState &end) { return end.prior_time + state.fight_time; }
static int run_parries(const GameState &state, const EndScreenState &end) { return end.prior_parries + (int)state.parries_count; }
static int run_supers(const GameState &state, const EndScreenState &end) { return end.prior_supers + (int)state.super_used; }

static int level_grade_index(const GameState &state, const EndScreenState &end)
{
    const bool is_rg = level_is_run_and_gun(state.level_id);
    if (is_rg && end.rg_pacifist)
        return 13; // P
    // LevelScoringData.cs + scoring_data.prefab (goalTime=120s Veggies / 180s Devil, weights 0.25 cada uno)
    const float goal_time = goal_seconds(state, end);
    float t_sc = 1.0f - std::max(0.0f, run_seconds(state, end) - goal_time) / goal_time;
    t_sc = std::max(0.0f, std::min(1.0f, t_sc));
    float hp_sc = std::max(0.0f, std::min(3.0f, (float)state.hp)) / 3.0f;
    float par_sc = std::min(run_parries(state, end), 3) / 3.0f;
    float sup_sc = is_rg ? (std::min((int)end.rg_coins, 5) / 5.0f) : (std::min(run_supers(state, end), 6) / 6.0f);
    float pct = (t_sc + hp_sc + par_sc + sup_sc) * 25.0f;
    if (!is_rg && state.difficulty == 0)
    {
        static const float EASY_THRES[8] = {10, 46, 52, 65, 70, 76, 80, 95};
        for (int i = 0; i < 8; i++)
            if (pct < EASY_THRES[i])
                return i;
        return 8; // B+
    }
    if (!is_rg && state.difficulty == 2)
    {
        static const float HARD_THRES[12] = {10, 20, 28, 35, 46, 52, 65, 76, 82, 90, 95, 98};
        for (int i = 0; i < 12; i++)
            if (pct < HARD_THRES[i])
                return i;
        return 12; // S
    }
    static const float MED_THRES[11] = {10, 20, 28, 35, 46, 52, 65, 76, 82, 90, 98};
    for (int i = 0; i < 11; i++)
        if (pct < MED_THRES[i])
            return i;
    return 11; // A+
}

static void draw_rg_mugshot(SDL_Renderer *r, const char *path, const SpriteFrame &f,
                            Sprite &slot, bool &tried, float cx, float cy,
                            float scale = 1.0f, double angle = 0.0)
{
    if (!tried)
    {
        tried = true;
        slot = load_sprite(r, path);
    }
    if (!slot.tex)
        return;
    SDL_Rect src = {f.x, f.y, f.w, f.h};
    SDL_FRect dst = {cx + f.ox * scale, cy + f.oy * scale, f.w * scale, f.h * scale};
    SDL_FPoint pivot = {-f.ox * scale, -f.oy * scale};
    SDL_RenderCopyExF(r, slot.tex, &src, &dst, angle, &pivot, SDL_FLIP_NONE);
}

static void draw_dc_frame(SDL_Renderer *r, const Sprite &sheet, int frame_idx, float cx, float cy,
                          float scale = 1.0f, double angle = 0.0, Uint8 alpha = 255)
{
    if (!sheet.tex || frame_idx < 0 || frame_idx >= DC_SPR_COUNT)
        return;
    const SpriteFrame &f = DC_FRAMES[frame_idx];
    SDL_Rect src = {f.x, f.y, f.w, f.h};
    SDL_FRect dst = {cx + f.ox * scale, cy + f.oy * scale, f.w * scale, f.h * scale};
    SDL_FPoint pivot = {-f.ox * scale, -f.oy * scale};
    SDL_SetTextureAlphaMod(sheet.tex, alpha);
    SDL_RenderCopyExF(r, sheet.tex, &src, &dst, angle, &pivot, SDL_FLIP_NONE);
    SDL_SetTextureAlphaMod(sheet.tex, 255);
}

static void handle_menu_nav(EndScreenState &end, AudioEngine &audio, const SoundBank &bank,
                            const FrameInput &in, bool play_card_down, int item_count = 2)
{
    if (item_count < 2) item_count = 2;
    if (in.menu_up)
    {
        end.menu_idx = (end.menu_idx - 1 + item_count) % item_count;
        audio_play_sfx(audio, bank.sfx_menu_move, 0.70f);
    }
    else if (in.menu_down)
    {
        end.menu_idx = (end.menu_idx + 1) % item_count;
        audio_play_sfx(audio, bank.sfx_menu_move, 0.70f);
    }
    if (in.menu_confirm)
    {
        audio_play_sfx(audio, bank.sfx_menu_select, 0.75f);
        if (play_card_down)
            audio_play_sfx(audio, bank.sfx_menu_card_down, 0.75f);
        end.closing = true;
        end.close_t = 0.0f;
    }
}

void end_screen_reset(EndScreenState &end)
{
    end = {};
    end.bg_speed = 50.0f;
}

static void update_win_tickers(EndScreenState &end, AudioEngine &audio, const SoundBank &bank,
                               const GameState &state, const FrameInput &in, float dt)
{
    end.step_t += dt;
    end.blink_t += dt;
    for (int i = 0; i < 5; i++)
    {
        if (end.tally_pop_t[i] > 0.0f)
            end.tally_pop_t[i] = std::max(0.0f, end.tally_pop_t[i] - dt);
    }
    if (end.grade_pop_t > 0.0f)
        end.grade_pop_t = std::max(0.0f, end.grade_pop_t - dt);
    for (int i = 0; i < 3; i++)
    {
        if (end.star_anim_t[i] >= 0.0f && end.star_anim_t[i] < 1.0f)
            end.star_anim_t[i] += dt;
    }

    const bool is_rg = level_is_run_and_gun(state.level_id);
    const bool skip = in.game.jump_pressed || in.menu_confirm;

    if (end.win_step == 0)
    {
        if (end.step_t >= 1.40f)
        {
            end.win_step = 1;
            end.step_t = 0.0f;
            end.ticker_t = 0.0f;
            end.disp_val = 0;
            if (audio.dev)
                SDL_LockAudioDevice(audio.dev);
            audio_play_sfx_loop_unlocked(&audio, &bank.sfx_win_time_loop, 0.55f);
            if (audio.dev)
                SDL_UnlockAudioDevice(audio.dev);
            end.time_loop_active = true;
        }
        return;
    }
    if (end.win_step >= 1 && end.win_step <= 5)
    {
        int tgt = 0;
        if (end.win_step == 1)      tgt = (int)run_seconds(state, end);
        else if (end.win_step == 2) tgt = std::max(0, std::min(3, (int)state.hp));
        else if (end.win_step == 3) tgt = std::min(3, run_parries(state, end));
        else if (end.win_step == 4) tgt = is_rg ? std::min(5, (int)end.rg_coins) : std::min(6, run_supers(state, end));
        else                        tgt = (state.difficulty == 0) ? 1 : (state.difficulty == 2) ? 3 : 2;

        if (end.disp_val < tgt)
        {
            if (skip)
            {
                end.disp_val = tgt;
                if (end.win_step == 5)
                {
                    for (int k = 0; k < tgt && k < 3; k++)
                        if (end.star_anim_t[k] < 0.0f)
                            end.star_anim_t[k] = 0.0f;
                }
            }
            else
            {
                end.ticker_t += dt;
                // WinScreenTicker.cs: TIME=0.03s/s, HP/PARRY/SUPER=0.08s/tick, STARS=0.50s/estrella
                const float rate = (end.win_step == 1) ? 0.03f : (end.win_step == 5) ? 0.50f : 0.08f;
                while (end.disp_val < tgt && end.ticker_t >= rate)
                {
                    end.ticker_t -= rate;
                    end.disp_val++;
                    if (end.win_step == 5 && end.disp_val >= 1 && end.disp_val <= 3)
                        end.star_anim_t[end.disp_val - 1] = 0.0f;
                    if (end.win_step > 1)
                        audio_play_sfx(audio, bank.sfx_win_tick[end.disp_val & 1], 0.60f);
                }
            }
            // No empieza la pausa entre filas hasta que termina de contar esta fila
            end.step_t = 0.0f;
            if (end.disp_val >= tgt)
            {
                end.tally_pop_t[end.win_step - 1] = 0.16f;
                if (end.win_step == 1 && end.time_loop_active)
                {
                    if (audio.dev)
                        SDL_LockAudioDevice(audio.dev);
                    audio_stop_clip(&audio, &bank.sfx_win_time_loop);
                    audio_play_sfx_unlocked(&audio, &bank.sfx_win_time_end, 0.65f);
                    if (audio.dev)
                        SDL_UnlockAudioDevice(audio.dev);
                    end.time_loop_active = false;
                }
            }
            return;
        }
        // Ya termino de contar: pausa de talliesDelay (0.50s) antes de pasar a la siguiente fila
        if (end.win_step == 1 && end.time_loop_active)
        {
            if (audio.dev)
                SDL_LockAudioDevice(audio.dev);
            audio_stop_clip(&audio, &bank.sfx_win_time_loop);
            audio_play_sfx_unlocked(&audio, &bank.sfx_win_time_end, 0.65f);
            if (audio.dev)
                SDL_UnlockAudioDevice(audio.dev);
            end.time_loop_active = false;
        }
        const float row_delay = (tgt == 0) ? 0.18f : 0.50f;
        if (end.step_t >= row_delay || (skip && end.step_t >= 0.05f))
        {
            end.win_step++;
            end.step_t = 0.0f;
            end.ticker_t = 0.0f;
            end.disp_val = 0;
        }
        return;
    }
    if (end.win_step == 6 && (end.step_t >= 1.00f || skip))
    {
        end.win_step = 7;
        end.step_t = 0.0f;
        end.ticker_t = 0.0f;
        end.disp_grade = 0;
    }
    else if (end.win_step == 7)
    {
        if (skip)
            end.disp_grade = end.target_grade;
        end.ticker_t += dt;
        if (end.disp_grade < end.target_grade && end.ticker_t >= 0.045f)
        {
            end.ticker_t = 0.0f;
            end.disp_grade++;
            if (is_rg && end.disp_grade == 12 && end.target_grade == 13)
                end.disp_grade = 13;
            audio_play_sfx(audio, bank.sfx_win_tick[end.disp_grade & 1], 0.55f);
        }
        if (end.disp_grade >= end.target_grade)
        {
            end.win_step = 8;
            end.step_t = 0.0f;
            end.grade_pop_t = 0.20f;
            const int perfect_grade = is_rg ? 11 : ((state.difficulty == 2) ? 12 : 11);
            const int cur_grade_1_based = end.target_grade + 1;
            if (end.target_grade >= perfect_grade)
                end.banner_kind = 2; // Golly! A Perfect Score!
            else if (!end.prev_cleared || cur_grade_1_based > (int)end.prev_best_grade)
                end.banner_kind = 1; // A Brand New Record!
            else
                end.banner_kind = 0;
            end.banner_t = 0.0f;
            if (!end.grade_chalk_played)
            {
                end.grade_chalk_played = true;
                audio_play_sfx(audio, bank.sfx_win_chalk[end.target_grade & 1], 0.70f);
                audio_play_sfx(audio, bank.sfx_win_ping[end.target_grade & 1], 0.70f);
            }
        }
    }
    else if (end.win_step == 8)
    {
        if (end.banner_kind > 0)
        {
            end.banner_t += dt;
            if (end.banner_t >= 0.16f && !end.vo_played)
            {
                end.vo_played = true;
                const SoundClip &vo = (end.banner_kind == 2) ? g_vo_perfect : g_vo_new_record;
                if (vo.data)
                {
                    if (audio.dev)
                        SDL_LockAudioDevice(audio.dev);
                    audio_play_sfx_unlocked(&audio, &vo, 0.78f);
                    if (audio.dev)
                        SDL_UnlockAudioDevice(audio.dev);
                }
            }
            end.bg_speed = std::min(150.0f, end.bg_speed + 200.0f * dt);
        }
        if (end.step_t >= 0.55f)
        {
            if (end.return_to_map)
            {
                if (skip || end.step_t >= 10.0f)
                {
                    audio_play_sfx(audio, bank.sfx_menu_select, 0.75f);
                    end.closing = true;
                    end.close_t = 0.0f;
                }
            }
            else
            {
                handle_menu_nav(end, audio, bank, in, false);
            }
        }
    }
}

void end_screen_update(EndScreenState &end, SDL_Renderer *r, Assets &assets,
                       AudioEngine &audio, const SoundBank &bank,
                       const GameState &state, const FrameInput &in, float dt)
{
    if (end.closing)
    {
        end.close_t += dt;
        if (end.close_t >= IRIS_TIME + 0.15f)
        {
            if (end.mode == END_GAMEOVER_CARD)
            {
                if (end.menu_idx == 0)
                    end.want_retry = true;
                else if (end.return_to_map && end.menu_idx == 1)
                    end.want_quit = true;
                else
                    end.want_title = true;
            }
            else
            {
                if (end.menu_idx == 0) end.want_retry = true;
                else                   end.want_quit = true;
            }
        }
        return;
    }

    if (end.mode == END_NONE)
    {
        if (state.level_won && !level_is_mausoleum(state.level_id) && state.level_id != LEVEL_SHMUP_TUTORIAL
            && state.level_id != LEVEL_DICE_GATE)
        {
            if (!end.result_ready)
            {
                end.target_grade = level_grade_index(state, end);
                end.result_ready = true;
            }
            if (state.win_timer < WIN_SCREEN_START)
                return;

            ensure_end_assets(r, assets);
            ensure_win_ui_assets(r);
            audio_stop_sfx(&audio);
            music_open_stream(&audio, "assets/audio/bgm_winscreen.wav", 0.28f);
            end.mode = END_WINSCREEN;
            end.timer = 0.0f;
            end.win_step = 0;
            end.menu_idx = end.return_to_map ? 1 : 0;
            end.bg_speed = 50.0f;
            end.win_bgm_started = true;
            end.banner_kind = 0;
            end.banner_t = 0.0f;
            end.vo_played = false;
            end.star_anim_t[0] = end.star_anim_t[1] = end.star_anim_t[2] = -1.0f;
        }
        else if (state.hp <= 0)
        {
            ensure_end_assets(r, assets);
            ensure_win_ui_assets(r, false); // Las voces solo suenan en resultados.
            end.mode = END_YOUDIED;
            end.timer = 0.0f;
        }
        return;
    }

    end.timer += dt;
    if (end.mode == END_YOUDIED)
    {
        if (end.timer >= YOUDIED_LEN)
        {
            end.mode = END_GAMEOVER_CARD;
            end.timer = 0.0f;
            end.menu_idx = 0;
            if (SDL_RenderTargetSupported(r))
            {
                constexpr int WIDTH = 320;
                constexpr int HEIGHT = 180;
                SDL_Texture *texture = SDL_CreateTexture(r, SDL_PIXELFORMAT_RGBA8888,
                    SDL_TEXTUREACCESS_TARGET, WIDTH, HEIGHT);
                if (texture)
                {
                    SDL_SetTextureScaleMode(texture, SDL_ScaleModeLinear);
                    assets.defeat_background = {texture, WIDTH, HEIGHT};
                }
            }
            music_ramp_pitch(&audio, 0.70f, 6.0f);
            audio_play_sfx(audio, bank.sfx_vinyl_scratch[state.rng & 1], 0.45f);
            audio_play_sfx(audio, bank.sfx_menu_card_up, 0.75f);
        }
    }
    else if (end.mode == END_GAMEOVER_CARD)
    {
        if (end.timer >= 0.35f)
            handle_menu_nav(end, audio, bank, in, true, end.return_to_map ? 3 : 2);
    }
    else if (end.mode == END_WINSCREEN)
    {
        end.bg_accum += dt;
        while (end.bg_accum >= 1.0f / 24.0f)
        {
            end.bg_accum -= 1.0f / 24.0f;
            end.bg_angle -= end.bg_speed * (1.0f / 60.0f);
            if (end.bg_angle <= -360.0f)
                end.bg_angle += 360.0f;
        }
        update_win_tickers(end, audio, bank, state, in, dt);
    }
}

static void draw_gameover_card(SDL_Renderer *r, const EndScreenState &end,
                               const Assets &assets, const GameState &state)
{
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(r, 0, 0, 0, 178);
    SDL_Rect scr = {0, 0, 1280, 720};
    SDL_RenderFillRect(r, &scr);

    const float u = std::min(1.0f, end.timer / 0.30f);
    const float ease = 1.0f - (1.0f - u) * (1.0f - u) * (1.0f - u);
    const float scale = 0.72f + 0.28f * ease;
    const double angle = 30.0 - 26.0 * ease; // Asienta a 4 grados (rotacion 1:1 de LevelGameOverGUI)
    const float card_cx = 640.0f;
    const float card_cy = 355.0f;

    const double rad = angle * (3.14159265358979323846 / 180.0);
    const float ca = (float)std::cos(rad);
    const float sa = (float)std::sin(rad);
    auto card_pt = [&](float lx, float ly, float &ox_s, float &oy_s) {
        ox_s = card_cx + (lx * ca - ly * sa) * scale;
        oy_s = card_cy + (lx * sa + ly * ca) * scale;
    };

    const int card_spr = state.death_secret ? END_SPR_DEATH_CARD_SECRET : END_SPR_DEATH_CARD;
    draw_end_frame(r, assets.end_pages, card_spr, card_cx, card_cy, scale, angle);

    if (!state.death_secret)
        draw_dc_frame(r, assets.death_card_extra, DC_ROYAL_LINE, card_cx, card_cy, scale, angle);

    const char *q1 = "\"Buttered, smashed, and mashed.";
    const char *q2 = "It's over for you.\"";
    float breaks[8] = {};
    int break_count = 0;

    float pot_x = 0.0f, pot_y = 0.0f;
    card_pt(0.0f, -147.0f, pot_x, pot_y);
    const float mug_sc = scale * 0.90f;

    if (state.level_id == LEVEL_DEVIL)
    {
        int mug_aid = (state.enemy.phase >= 1) ? DEVIL_MUGSHOT_P3 : DEVIL_MUGSHOT_P1;
        const DevilSpriteFrame &mf = DEVIL_P1_FRAMES[DEVIL_P1_ANIMS[mug_aid].start];
        SDL_Texture *mtex = assets.devil_p1[mf.page].tex;
        if (mtex)
        {
            SDL_Rect src = {mf.x, mf.y, mf.w, mf.h};
            SDL_FRect dst = {pot_x + mf.ox * mug_sc, pot_y + mf.oy * mug_sc, mf.dw * mug_sc, mf.dh * mug_sc};
            SDL_FPoint piv = {-mf.ox * mug_sc, -mf.oy * mug_sc};
            SDL_RenderCopyExF(r, mtex, &src, &dst, angle, &piv, SDL_FLIP_NONE);
        }
        if (state.enemy.phase == 0)
        {
            q1 = "\"Anyone who opposes me";
            q2 = "will be destroyed!\"";
        }
        else if (state.enemy.phase == 1)
        {
            q1 = "\"You little pipsqueak --";
            q2 = "prepare to meet your doom!\"";
        }
        else
        {
            q1 = "\"Oooh, I'll make you";
            q2 = "pay for that!\"";
        }
        breaks[0] = 0.35f; breaks[1] = 0.65f; breaks[2] = 0.90f;
        break_count = 3;
    }
    else if (blimp_death_card(r, assets, state, pot_x, pot_y, mug_sc, angle, &q1, &q2))
    {
        if (state.difficulty == 0)
        {
            breaks[0] = 0.10f; breaks[1] = 0.35f; breaks[2] = 0.55f; breaks[3] = 0.80f;
            break_count = 4;
        }
        else if (state.difficulty == 2)
        {
            breaks[0] = 0.05f; breaks[1] = 0.20f; breaks[2] = 0.33f; breaks[3] = 0.49f; breaks[4] = 0.61f;
            break_count = 5;
        }
        else
        {
            breaks[0] = 0.05f; breaks[1] = 0.23f; breaks[2] = 0.36f; breaks[3] = 0.54f; breaks[4] = 0.66f;
            break_count = 5;
        }
    }
    else if (state.level_id == LEVEL_SLIME)
    {
        const uint8_t m = state.slime.mode;
        int mug = (m == 0) ? DC_MUG_SLIME1 : (m == 1) ? DC_MUG_SLIME2 : DC_MUG_SLIME3;
        draw_dc_frame(r, assets.death_card_extra, mug, pot_x, pot_y, mug_sc, angle);
        if (m == 0)
        {
            q1 = "\"With a face like mine is it a crime";
            q2 = "to be bouncing all the time?\"";
        }
        else if (m == 1)
        {
            q1 = "\"I'm a handsome slime bringing";
            q2 = "pain -- one bounce at a time!\"";
        }
        else
        {
            q1 = "\"I'm very smashing...";
            q2 = "even in grave situations!\"";
        }
        if (state.difficulty == 0)
        {
            breaks[0] = 0.20f; breaks[1] = 0.44f; break_count = 2;
        }
        else if (state.difficulty == 2)
        {
            breaks[0] = 0.24f; breaks[1] = 0.64f; break_count = 2;
        }
        else
        {
            breaks[0] = 0.24f; breaks[1] = 0.69f; break_count = 2;
        }
    }
    else if (state.level_id == LEVEL_FROGS)
    {
        FrogsView fv = {};
        uint8_t fst = frogs_view(&state, &fv) ? fv.state : 0;
        int mug = (fst == 0) ? DC_MUG_FROGS1 : (fst == 1) ? DC_MUG_FROGS2 : DC_MUG_FROGS3;
        draw_dc_frame(r, assets.death_card_extra, mug, pot_x, pot_y, mug_sc, angle);
        if (fst == 0)
        {
            q1 = "\"We've had fightin' souls since";
            q2 = "we've been tiny tadpoles.\"";
        }
        else if (fst == 1)
        {
            q1 = "\"Crude and bad, 'cause we're from";
            q2 = "the wrong side of the lily pad.\"";
        }
        else
        {
            q1 = "\"You went for broke and";
            q2 = "now you're croaked!\"";
        }
        if (state.difficulty == 0)
        {
            breaks[0] = 0.39f; break_count = 1;
        }
        else if (state.difficulty == 2)
        {
            breaks[0] = 0.26f; breaks[1] = 0.65f; break_count = 2;
        }
        else
        {
            breaks[0] = 0.24f; breaks[1] = 0.66f; break_count = 2;
        }
    }
    else if (state.level_id == LEVEL_FLOWER)
    {
        FlowerView wv = {};
        bool p2 = flower_view(&state, &wv) && wv.phase2 != 0;
        draw_dc_frame(r, assets.death_card_extra, p2 ? DC_MUG_FLOWER2 : DC_MUG_FLOWER1, pot_x, pot_y, mug_sc, angle);
        if (!p2)
        {
            q1 = "\"Fools who attempt to fight this";
            q2 = "will leave with allergic rhinitis!\"";
        }
        else
        {
            q1 = "\"Extreme pollination";
            q2 = "and total domination!\"";
        }
        if (state.difficulty == 0)
        {
            breaks[0] = 0.10f; breaks[1] = 0.35f; breaks[2] = 0.60f; break_count = 3;
        }
        else if (state.difficulty == 2)
        {
            breaks[0] = 0.27f; breaks[1] = 0.54f; break_count = 2;
        }
        else
        {
            breaks[0] = 0.11f; breaks[1] = 0.32f; breaks[2] = 0.54f; break_count = 3;
        }
    }
    else if (state.level_id == LEVEL_FOREST)
    {
        draw_dc_frame(r, assets.death_card_extra, DC_MUG_FOREST, pot_x, pot_y, mug_sc, angle);
        q1 = "\"Nowhere to run, nowhere to go --";
        q2 = "this forest is yer foe!\"";
        break_count = 0;
    }
    else if (state.level_id == LEVEL_TREE)
    {
        draw_dc_frame(r, assets.death_card_extra, DC_MUG_TREE, pot_x, pot_y, mug_sc, angle);
        q1 = "\"Who invited you into our tree?";
        q2 = "Only members are welcome, ya see?\"";
        break_count = 0;
    }
    else if (state.level_id == LEVEL_CIRCUS)
    {
        draw_circus_mugshot(r, assets, pot_x, pot_y, mug_sc, angle);
        q1 = "\"You did look foolish today,";
        q2 = "but clown tryouts are next week.\"";
        break_count = 0;
    }
    else if (state.level_id == LEVEL_MOUNTAIN)
    {
        draw_mountain_mugshot(r, assets, pot_x, pot_y, mug_sc, angle);
        q1 = "\"You'll never best a bluff, persevere a peak,";
        q2 = "or curb a cliff -- just give up now!\"";
        break_count = 0;
    }
    else if (state.level_id == LEVEL_FUNHOUSE)
    {
#ifdef __PSP__
        draw_funhouse_mugshot(r, assets, pot_x, pot_y, mug_sc, angle); // va en sus hojas: sin leer un archivo suelto al perder
#else
        static Sprite funhouse_mug = {};
        static bool funhouse_mug_tried = false;
        draw_rg_mugshot(r, "assets/death_card_funhouse.png", DC_RG_FUNHOUSE, funhouse_mug, funhouse_mug_tried, pot_x, pot_y, mug_sc, angle);
#endif
        q1 = "\"We ain't toyin' around with you,";
        q2 = "now scram!\"";
        break_count = 0;
    }
    else if (state.level_id == LEVEL_HARBOUR)
    {
        draw_harbour_mugshot(r, assets, pot_x, pot_y, mug_sc, angle);
        q1 = "\"The Fish Federation and the Crustacean Nation";
        q2 = "are victorious once again!\"";
        break_count = 0;
    }
    else if (state.level_id == LEVEL_MAUSOLEUM)
    {
        draw_dc_frame(r, assets.death_card_extra, DC_MUG_MAUSOLEUM, pot_x, pot_y, mug_sc, angle);
        q1 = "\"Get lost! You hear me? This tomb";
        q2 = "is only for the eerie!\"";
        breaks[0] = 1.0f / 3.0f; breaks[1] = 2.0f / 3.0f;
        break_count = 2;
    }
    else if (state.level_id == LEVEL_MAUSOLEUM_2)
    {
        draw_mausoleum_mugshot(r, 2, pot_x, pot_y, mug_sc, angle);
        q1 = "\"Yet another spooktacular performance";
        q2 = "from the Spectre Syndicate.\"";
        breaks[0] = 1.0f / 3.0f; breaks[1] = 2.0f / 3.0f;
        break_count = 2;
    }
    else if (state.level_id == LEVEL_MAUSOLEUM_3)
    {
        draw_mausoleum_mugshot(r, 3, pot_x, pot_y, mug_sc, angle);
        q1 = "\"Is success achievable?";
        q2 = "Not when we are this un-boo-lievable!\"";
        breaks[0] = 1.0f / 3.0f; breaks[1] = 2.0f / 3.0f;
        break_count = 2;
    }
    else if (state.level_id == LEVEL_CUSTOM)
    {
        q1 = "\"Custom boss fight!\"";
        q2 = "\"Adjust your .chlvl and try again!\"";
        break_count = 0;
    }
    else if (state.level_id == LEVEL_CLOWN)
        break_count = clown_death_card(r, assets, state, pot_x, pot_y, mug_sc, angle, &q1, &q2, breaks);
    else if (state.level_id == LEVEL_BARONESS)
        break_count = baroness_death_card(r, assets, state, pot_x, pot_y, mug_sc, angle, &q1, &q2, breaks);
    else if (state.level_id == LEVEL_DJIMMI)
        break_count = djimmi_death_card(r, assets, state, pot_x, pot_y, mug_sc, angle, &q1, &q2, breaks);
    else if (state.level_id == LEVEL_WALLY)
        break_count = wally_death_card(r, assets, state, pot_x, pot_y, mug_sc, angle, &q1, &q2, breaks);
    else if (state.level_id == LEVEL_GRIM)
        break_count = grim_death_card(r, assets, state, pot_x, pot_y, mug_sc, angle, &q1, &q2, breaks);
    else if (state.level_id == LEVEL_BEE)
        break_count = bee_death_card(r, assets, state, pot_x, pot_y, mug_sc, angle, &q1, &q2, breaks);
    else if (state.level_id == LEVEL_PIRATE)
        break_count = pirate_death_card(r, assets, state, pot_x, pot_y, mug_sc, angle, &q1, &q2, breaks);
    else if (state.level_id == LEVEL_MOUSE)
        break_count = mouse_death_card(r, assets, state, pot_x, pot_y, mug_sc, angle, &q1, &q2, breaks);
    else if (state.level_id == LEVEL_ROBOT)
        break_count = robot_death_card(r, assets, state, pot_x, pot_y, mug_sc, angle, &q1, &q2, breaks);
    else if (state.level_id == LEVEL_SALLY)
        break_count = sally_death_card(r, assets, state, pot_x, pot_y, mug_sc, angle, &q1, &q2, breaks);
    else if (state.level_id == LEVEL_MERMAID)
        break_count = mermaid_death_card(r, assets, state, pot_x, pot_y, mug_sc, angle, &q1, &q2, breaks);
    else if (state.level_id == LEVEL_TRAIN)
        break_count = train_death_card(r, assets, state, pot_x, pot_y, mug_sc, angle, &q1, &q2, breaks);
#ifdef __PSP__
    else if (state.level_id == LEVEL_KING_DICE)
        break_count = 0, dice_rey_card(r, assets, state, pot_x, pot_y, mug_sc, angle, &q1, &q2);
    else if (state.level_id == LEVEL_DICE_BOOZE)
        break_count = 0, dice_booze_card(r, assets, state, pot_x, pot_y, mug_sc, angle, &q1, &q2);
    else if (state.level_id == LEVEL_DICE_CHIPS)
        break_count = 0, dice_chips_card(r, assets, state, pot_x, pot_y, mug_sc, angle, &q1, &q2);
    else if (state.level_id == LEVEL_DICE_CIGAR)
        break_count = 0, dice_cigar_card(r, assets, state, pot_x, pot_y, mug_sc, angle, &q1, &q2);
    else if (state.level_id == LEVEL_DICE_DOMINO)
        break_count = 0, dice_domino_card(r, assets, state, pot_x, pot_y, mug_sc, angle, &q1, &q2);
    else if (state.level_id == LEVEL_DICE_RABBIT)
        break_count = 0, dice_rabbit_card(r, assets, state, pot_x, pot_y, mug_sc, angle, &q1, &q2);
    else if (state.level_id == LEVEL_DICE_HORSE)
        break_count = 0, dice_horse_card(r, assets, state, pot_x, pot_y, mug_sc, angle, &q1, &q2);
    else if (state.level_id == LEVEL_DICE_MEMORY)
        break_count = 0, dice_memory_card(r, assets, state, pot_x, pot_y, mug_sc, angle, &q1, &q2);
    else if (state.level_id == LEVEL_DICE_ROULETTE)
        break_count = 0, dice_roulette_card(r, assets, state, pot_x, pot_y, mug_sc, angle, &q1, &q2);
    else if (state.level_id == LEVEL_DICE_EIGHT_BALL)
        break_count = 0, dice_eightball_card(r, assets, state, pot_x, pot_y, mug_sc, angle, &q1, &q2);
#else
    else if (level_is_palace(state.level_id))
        break_count = palace_death_card(r, assets, state, pot_x, pot_y, mug_sc, angle, &q1, &q2);
#endif
    else
    {
        int mug = (state.enemy.phase == 0) ? DC_MUG_POTATO
                : (state.enemy.phase == 1) ? DC_MUG_ONION
                                           : DC_MUG_CARROT;
        draw_dc_frame(r, assets.death_card_extra, mug, pot_x, pot_y, mug_sc, angle);
        q1 = (state.enemy.phase == 0) ? "\"Buttered, smashed, and mashed."
           : (state.enemy.phase == 1) ? "\"Hey little guy, it's O.K."
                                      : "\"I'm lean, mean, and full of";
        q2 = (state.enemy.phase == 0) ? "It's over for you.\""
           : (state.enemy.phase == 1) ? "if you have to cry!\""
                                      : "beta-carotene.\"";
        if (state.difficulty == 0)
        {
            breaks[0] = 0.50f;
            break_count = 1;
        }
        else if (state.difficulty == 2)
        {
            breaks[0] = 425.0f / 1300.0f; breaks[1] = 825.0f / 1300.0f;
            break_count = 2;
        }
        else
        {
            breaks[0] = 360.0f / 1235.0f; breaks[1] = 760.0f / 1235.0f;
            break_count = 2;
        }
    }

    if (u >= 0.95f)
    {
        const BitmapFontId qfont = g_win_fonts.tex[BMF_MEMPHIS_MEDIUM].tex ? BMF_MEMPHIS_MEDIUM : BMF_VOGUE_BOLD;
        const SDL_Color ink = {44, 34, 28, 255};
        const char *quote = tr(q1); // La traduccion de la primera linea trae la frase completa.
        if (quote != q1)
        {
            bmf_draw_text(r, g_win_fonts, qfont, quote, 640.0f, 362.0f, bmf_fit(qfont, quote, 24.0f, 440.0f), ink, true,
                          0.85f);
        }
        else
        {
            const float size = std::min(bmf_fit(qfont, q1, 24.0f, 440.0f), bmf_fit(qfont, q2, 24.0f, 440.0f));
            bmf_draw_text(r, g_win_fonts, qfont, q1, 640.0f, *q2 ? 348.0f : 362.0f, size, ink, true);
            if (*q2) bmf_draw_text(r, g_win_fonts, qfont, q2, 640.0f, 376.0f, size, ink, true);
        }

        if (!state.death_secret)
        {
            constexpr float TRACK_START_X = -215.0f;
            constexpr float TRACK_END_X = 210.0f;
            constexpr float TRACK_Y = 66.0f;
            constexpr float MARKER_TRAVEL_TIME = 2.0f;

            for (int i = 0; i < break_count; ++i)
            {
                float lx = TRACK_START_X + (TRACK_END_X - TRACK_START_X) * breaks[i];
                float mx = 0.0f, my = 0.0f;
                card_pt(lx, TRACK_Y, mx, my);
                draw_dc_frame(r, assets.death_card_extra, (i & 1) ? DC_MARKER_2 : DC_MARKER_1,
                              mx, my, scale, angle);
            }

            const float travel_u = std::min(1.0f, std::max(0.0f, end.timer - 0.30f) / MARKER_TRAVEL_TIME);
            const float ease_u = std::sin(travel_u * 1.5707963f);
            const float prog = std::max(0.0f, std::min(1.0f, state.death_progress));
            const float cur_lx = TRACK_START_X + (TRACK_END_X - TRACK_START_X) * prog * ease_u;
            const float fade = std::min(1.0f, std::max(0.0f, (end.timer - 0.30f) / 0.25f));
            const Uint8 run_alpha = (Uint8)(fade * 255.0f);
            float rx = 0.0f, ry = 0.0f;
            card_pt(cur_lx, TRACK_Y - 12.0f, rx, ry);

            const int rf = ((int)(end.timer * 24.0f)) % 16;
            const int base_run = end.is_mugman ? DC_MM_RUN_0001 : DC_CH_RUN_0001;
            draw_dc_frame(r, assets.death_card_extra, base_run + rf, rx, ry, scale, angle, run_alpha);
        }

        const BitmapFontId mfont = g_win_fonts.tex[BMF_VOGUE_EXTRABOLD].tex ? BMF_VOGUE_EXTRABOLD : BMF_MEMPHIS_MEDIUM;
        const SDL_Color active = {196, 36, 32, 255};
        const SDL_Color idle = {58, 48, 40, 255};
        if (end.return_to_map)
        {
            bmf_draw_text(r, g_win_fonts, mfont, tr("RETRY"), 640.0f, 502.0f, 34.0f,
                          end.menu_idx == 0 ? active : idle, true);
            bmf_draw_text(r, g_win_fonts, mfont, tr("EXIT TO MAP"), 640.0f, 540.0f, 34.0f,
                          end.menu_idx == 1 ? active : idle, true);
            bmf_draw_text(r, g_win_fonts, mfont, tr("QUIT GAME"), 640.0f, 578.0f, 34.0f,
                          end.menu_idx == 2 ? active : idle, true);
            const SDL_Color sh = {18, 14, 12, 200};
            const SDL_Color eq = {235, 224, 198, 230};
            bmf_draw_text_right(r, g_win_fonts, BMF_MEMPHIS_MEDIUM, tr("SHIFT : EQUIP"), 1247.0f, 687.0f, 22.0f, sh);
            bmf_draw_text_right(r, g_win_fonts, BMF_MEMPHIS_MEDIUM, tr("SHIFT : EQUIP"), 1246.0f, 686.0f, 22.0f, eq);
        }
        else
        {
            bmf_draw_text(r, g_win_fonts, mfont, tr("RETRY"), 640.0f, 518.0f, 34.0f,
                          end.menu_idx == 0 ? active : idle, true);
            bmf_draw_text(r, g_win_fonts, mfont, tr("QUIT GAME"), 640.0f, 562.0f, 34.0f,
                          end.menu_idx == 1 ? active : idle, true);
        }
    }
}

static void draw_winscreen(SDL_Renderer *r, const EndScreenState &end,
                           const Assets &assets, const GameState &state)
{
    if (assets.winscreen_bg.tex)
    {
        const float sc = 1.10f;
        const float w = assets.winscreen_bg.w * sc;
        const float h = assets.winscreen_bg.h * sc;
        SDL_FRect dst = {652.0f - w * 0.5f, 345.0f - h * 0.5f, w, h};
        SDL_RenderCopyExF(r, assets.winscreen_bg.tex, nullptr, &dst, end.bg_angle, nullptr, SDL_FLIP_NONE);
    }

    const Sprite *wa = assets.winscreen_atlas;
    SDL_Color gold = {252, 201, 61, 255};
    SDL_Color cream = {239, 227, 194, 255};

    // "THE RESULTS!" + "Starring CUPHEAD & MUGMAN" centrados arriba de la pantalla sin tocar el pizarron
    {
        const int tf = ((int)(end.timer * 12.0f)) % 3;
        const char *english = "THE RESULTS!";
        const char *title = tr(english);
        if (title != english)
            draw_results_title(r, title, 640.0f, 84.0f);
        else
            draw_win_spr(r, wa, WIN_SPR_WINSCREEN_RESULTS_TITLE_A_0001 + tf, 626.0f, 80.0f, 1.0f);
        draw_win_spr(r, wa, WIN_SPR_WINSCREEN_MDHR_TITLE, 638.0f, 158.0f, 1.0f);
    }

    // Cuphead o Mugman a la izquierda + placa de nombre (scene_win.unity 1P exacto)
    {
        const int ch_seq = ((int)(end.timer * 12.0f)) % 7;
        const bool blinking = std::fmod(end.blink_t, 3.4f) < 0.28f && ch_seq >= 3;
        if (end.is_mugman)
        {
            int sp = WIN_SPR_WINSCREEN_MM_0001 + ch_seq;
            draw_win_spr(r, wa, sp, 337.0f, 405.0f, 1.0f, true);
            if (blinking)
            {
                static const int MM_BLINK[4] = {
                    WIN_SPR_WINSCREEN_MM_BLINK_0004, WIN_SPR_WINSCREEN_MM_BLINK_0005,
                    WIN_SPR_WINSCREEN_MM_BLINK_0006, WIN_SPR_WINSCREEN_MM_BLINK_0007
                };
                draw_win_spr(r, wa, MM_BLINK[std::min(3, ch_seq - 3)], 337.0f, 405.0f, 1.0f, true);
            }
            draw_win_spr(r, wa, WIN_SPR_WINSCREEN_MM_TITLE, 296.0f, 653.0f, 1.0f);
        }
        else
        {
            int sp = WIN_SPR_WINSCREEN_CH_0001 + ch_seq;
            draw_win_spr(r, wa, sp, 336.0f, 402.0f, 1.0f, false);
            if (blinking)
            {
                static const int CH_BLINK[4] = {
                    WIN_SPR_WINSCREEN_CH_BLINK_0004, WIN_SPR_WINSCREEN_CH_BLINK_0005,
                    WIN_SPR_WINSCREEN_CH_BLINK_0006, WIN_SPR_WINSCREEN_CH_BLINK_0007
                };
                draw_win_spr(r, wa, CH_BLINK[std::min(3, ch_seq - 3)], 336.0f, 402.0f, 1.0f, false);
            }
            draw_win_spr(r, wa, WIN_SPR_WINSCREEN_CH_TITLE, 338.0f, 657.0f, 1.0f);
        }
    }

    // Pizarron de resultados (scene_win.unity 1Player-Cuphead/Board -> screen (775, 421))
    draw_win_spr(r, wa, WIN_SPR_WINSCREEN_BOARD, 775.0f, 421.0f, 1.0f);

    const bool is_rg = level_is_run_and_gun(state.level_id);
    const float bx = 574.0f;
    const float vx = 978.0f;
    const float rows_y[5] = {254.0f, 299.0f, 344.0f, 389.0f, 434.0f};
    const char *labels[5] = {
        tr("TIME"), tr("HP BONUS"), tr("PARRY"), tr(is_rg ? "COINS" : "SUPER METER"), tr("SKILL LEVEL")
    };
    const float label_sz = 34.0f;
    const float label_sc = label_sz / (float)BMF_DEFS[BMF_MEMPHIS_MEDIUM].size;

    for (int i = 0; i < 5; i++)
    {
        bmf_draw_text(r, g_win_fonts, BMF_MEMPHIS_MEDIUM, labels[i], bx, rows_y[i], label_sz, cream, false);
        const int skill_stars = (state.difficulty == 0) ? 1 : (state.difficulty == 2) ? 3 : 2;
        const int target_v = (i == 0) ? (int)run_seconds(state, end)
                           : (i == 1) ? std::max(0, std::min(3, (int)state.hp))
                           : (i == 2) ? std::min(3, run_parries(state, end))
                           : (i == 3) ? (is_rg ? std::min(5, (int)end.rg_coins) : std::min(6, run_supers(state, end)))
                                      : skill_stars;
        const int val = (end.win_step < i + 1) ? 0
                      : (end.win_step == i + 1) ? end.disp_val
                      : target_v;
        const int goal_sec = (int)goal_seconds(state, end);
        const bool perfect = (end.win_step > i + 1 || (end.win_step == i + 1 && end.disp_val >= target_v))
                          && ((i == 0 && val <= goal_sec)
                           || (i == 1 && val == 3)
                           || (i == 2 && val == 3)
                           || (i == 3 && val == (is_rg ? 5 : 6))
                           || (i == 4 && val == 3));
        const float lw = bmf_measure_line(BMF_MEMPHIS_MEDIUM, labels[i], labels[i] + std::strlen(labels[i]), label_sc);
        const float pop = (end.tally_pop_t[i] > 0.0f) ? (1.0f + 0.16f * std::sin(end.tally_pop_t[i] / 0.16f * 3.1415926f)) : 1.0f;
        const SDL_Color vc = perfect ? gold : cream;

        if (i == 4)
        {
            static const int GREY_STARS[3] = {
                WIN_SPR_WINSCREEN_GREY_STAR_A, WIN_SPR_WINSCREEN_GREY_STAR_B, WIN_SPR_WINSCREEN_GREY_STAR_C
            };
            static const int GOLD_STARS[3] = {
                WIN_SPR_WINSCREEN_MAIN_STAR_A, WIN_SPR_WINSCREEN_MAIN_STAR_B, WIN_SPR_WINSCREEN_MAIN_STAR_C
            };
            const float star_xs[3] = {908.0f, 940.0f, 972.0f};
            const int first_slot = (skill_stars == 3) ? 0 : 1;
            draw_leader_dots(r, bx + lw, star_xs[first_slot] - 20.0f, rows_y[i]);
            for (int slot = first_slot; slot < 3; slot++)
            {
                const int star_idx = slot - first_slot;
                const bool lit = (end.win_step > 5 || (end.win_step == 5 && star_idx < val)) && star_idx < skill_stars;
                if (!lit)
                {
                    draw_win_spr(r, wa, GREY_STARS[slot], star_xs[slot], rows_y[i] - 1.0f, 1.0f);
                }
                else
                {
                    float at = end.star_anim_t[star_idx];
                    if (at >= 0.0f && at < 8.0f / 24.0f)
                    {
                        int af = std::min(7, (int)(at * 24.0f));
                        draw_win_spr(r, wa, WIN_SPR_WINSCREEN_STAR_APPEAR_0001 + af, star_xs[slot], rows_y[i] - 1.0f, 1.0f);
                    }
                    else
                    {
                        draw_win_spr(r, wa, GOLD_STARS[slot], star_xs[slot], rows_y[i] - 1.0f, 1.0f);
                    }
                }
            }
        }
        else if (i == 0)
        {
            char buf[16];
            std::snprintf(buf, sizeof(buf), "%02d:%02d", val / 60, val % 60);
            const float val_sz = label_sz * pop;
            const float vw = bmf_measure_line(BMF_MEMPHIS_MEDIUM, buf, buf + std::strlen(buf),
                                              val_sz / (float)BMF_DEFS[BMF_MEMPHIS_MEDIUM].size);
            draw_leader_dots(r, bx + lw, vx - vw - 6.0f, rows_y[i]);
            bmf_draw_text_right(r, g_win_fonts, BMF_MEMPHIS_MEDIUM, buf, vx, rows_y[i], val_sz, vc);
        }
        else
        {
            const int max_v = (i == 3) ? (is_rg ? 5 : 6) : 3;
            const float val_sz = label_sz * pop;
            const float vw = measure_slash_value_width(val, max_v, val_sz);
            draw_leader_dots(r, bx + lw, vx - vw - 6.0f, rows_y[i]);
            draw_slash_value_right(r, val, max_v, vx, rows_y[i], val_sz, vc);
        }
    }

    // Linea horizontal debajo de SKILL LEVEL
    if (wa && WINSCREEN_FRAMES[WIN_SPR_WINSCREEN_LINE].page < 4)
    {
        const SpriteFrame &lf = WINSCREEN_FRAMES[WIN_SPR_WINSCREEN_LINE];
        SDL_Texture *ltex = wa[lf.page].tex;
        if (ltex)
        {
            const SDL_Rect lsrc = {lf.x, lf.y, lf.w, lf.h};
            const SDL_FRect ldst = {572.0f, 468.0f, 408.0f, 4.0f};
            SDL_SetTextureColorMod(ltex, 239, 227, 194);
            SDL_SetTextureAlphaMod(ltex, 245);
            SDL_RenderCopyF(r, ltex, &lsrc, &ldst);
            SDL_SetTextureColorMod(ltex, 255, 255, 255);
            SDL_SetTextureAlphaMod(ltex, 255);
        }
    }

    // GRADE + Circulo de tiza
    {
        const float gy = 524.0f;
        const float gx = 610.0f;
        const float g_sz = 44.0f;
        const float g_sc = g_sz / (float)BMF_DEFS[BMF_MEMPHIS_MEDIUM].size;
        const char *grade = tr("GRADE");
        const float gw = bmf_measure_line(BMF_MEMPHIS_MEDIUM, grade, grade + std::strlen(grade), g_sc);
        bmf_draw_text(r, g_win_fonts, BMF_MEMPHIS_MEDIUM, grade, gx, gy, g_sz, gold, false);
        draw_leader_dots(r, gx + gw, 864.0f, gy + 2.0f, SDL_Color{252, 201, 61, 230});

        const SDL_Color grade_cream = {245, 240, 224, 255};
        if (end.win_step < 7)
        {
            bmf_draw_text(r, g_win_fonts, BMF_MEMPHIS_MEDIUM, "?", 902.0f, gy - 2.0f, 46.0f, grade_cream, true);
        }
        else
        {
            const int shown_idx = (end.win_step == 7) ? end.disp_grade : end.target_grade;
            const char *gtxt = level_grade_name(static_cast<uint8_t>(1 + shown_idx));
            const int perfect_grade = is_rg ? 11 : ((state.difficulty == 2) ? 12 : 11);
            const SDL_Color gc = (end.win_step >= 8 && end.target_grade >= perfect_grade) ? gold : grade_cream;
            const float pop = (end.grade_pop_t > 0.0f) ? (1.0f + 0.24f * std::sin(end.grade_pop_t / 0.20f * 3.1415926f)) : 1.0f;
            bmf_draw_text(r, g_win_fonts, BMF_MEMPHIS_MEDIUM, gtxt, 902.0f, gy - 2.0f, 46.0f * pop, gc, true);
        }
        if (end.win_step >= 8)
        {
            const int gf = std::min(11, (int)(end.step_t * 24.0f));
            draw_win_spr(r, wa, WIN_SPR_WINSCREEN_CIRCLE_0001 + gf, 902.0f, gy - 2.0f, 1.0f);
        }
    }

    // TOP-GRADE previo / TRY REGULAR (se desvanecen al aparecer el banner de celebracion)
    float sub_alpha_f = 1.0f;
    if (end.win_step >= 8 && end.banner_kind > 0 && end.banner_t > 0.0f)
        sub_alpha_f = std::max(0.0f, 1.0f - end.banner_t / 0.29f);
    const Uint8 sub_alpha = (Uint8)(sub_alpha_f * 255.0f);

    if (end.prev_cleared && end.prev_best_grade >= 1 && end.prev_best_grade <= 14 && sub_alpha > 4)
    {
        char tbuf[32];
        std::snprintf(tbuf, sizeof(tbuf), tr("TOP-GRADE: %s"), level_grade_name(end.prev_best_grade));
        SDL_Color tc = {239, 227, 194, sub_alpha};
        bmf_draw_text(r, g_win_fonts, BMF_MEMPHIS_MEDIUM, tbuf, 775.0f, 570.0f, 21.0f, tc, true);
    }
    if (state.difficulty == 0 && !is_rg && !end.prev_has_regular && sub_alpha > 4)
    {
        const float tr_x = 775.0f;
        const float tr_y = 608.0f;
        const char *hint = "TRY REGULAR MODE";
        const char *shown = tr(hint);
        if (shown != hint)
            draw_ribbon(r, shown, tr_x, tr_y, 19.0f, 1.0f, sub_alpha);
        else
        { // Dibujo en ingles
        draw_win_spr(r, wa, WIN_SPR_RESULTS_TRY_REGULAR_BG, tr_x, tr_y, 0.86f, false, sub_alpha);
        const int rf = ((int)(end.timer * 12.0f)) % 3;
        draw_win_spr(r, wa, WIN_SPR_RESULTS_TRY_REGULAR_0001 + rf, tr_x, tr_y, 0.86f, false, sub_alpha);
        const float sheen_mod = std::fmod(end.timer, 2.2f);
        if (sheen_mod < 9.0f / 24.0f)
        {
            const int sf = std::min(8, (int)(sheen_mod * 24.0f));
            draw_win_spr(r, wa, WIN_SPR_RESULTS_TRY_REGULAR_SHEEN_0001 + sf, tr_x, tr_y, 0.86f, false, sub_alpha);
        }
        }
    }

    // Banner animado "A BRAND NEW RECORD!" / "GOLLY! A PERFECT SCORE!" + puff + stars
    if (end.win_step >= 8 && end.banner_kind > 0 && end.banner_t >= 0.16f)
    {
        const float bt = end.banner_t - 0.16f;
        const int bf = std::min(20, (int)(bt * 24.0f));
        const float bx_ban = 776.0f;
        const float by_ban = 592.0f;
        const int base_spr = (end.banner_kind == 2) ? WIN_SPR_RESULTS_BANNER_GOLLY_0001
                                                    : WIN_SPR_RESULTS_BANNER_NEW_RECORD_0001;
        const char *phrase = (end.banner_kind == 2) ? "GOLLY! A PERFECT SCORE!" : "A BRAND NEW RECORD!";
        const char *shown = tr(phrase);
        if (shown != phrase)
        {
            draw_ribbon(r, shown, bx_ban, by_ban, bmf_fit(BMF_VOGUE_EXTRABOLD, shown, 34.0f, 430.0f), std::min(1.0f, bt / 0.45f));
        }
        else
            draw_win_spr(r, wa, base_spr + bf, bx_ban, by_ban, 1.0f);
        if (shown == phrase && bt >= 0.40f && bt < 1.05f && (((int)(bt * 12.0f)) & 1) == 0)
        {
            const int flash_spr = (end.banner_kind == 2) ? WIN_SPR_RESULTS_GOLLY_RED_FLASH
                                                         : WIN_SPR_RESULTS_NEW_RECORD_RED_FLASH;
            draw_win_spr(r, wa, flash_spr, bx_ban, by_ban, 1.0f, false, 180);
        }
        if (bt < 16.0f / 24.0f)
        {
            const int pf = std::min(15, (int)(bt * 24.0f));
            draw_win_spr(r, wa, WIN_SPR_RESULTS_FX_PUFF_0001 + pf, bx_ban, by_ban - 24.0f, 1.0f);
        }
        if (bt >= 0.25f && bt < 0.25f + 26.0f / 24.0f)
        {
            const int sf = std::min(25, (int)((bt - 0.25f) * 24.0f));
            draw_win_spr(r, wa, WIN_SPR_RESULTS_FX_STARS_0001 + sf, bx_ban, by_ban, 1.0f);
        }
    }

    // Prompt o menu fuera de mapa sin encimar sobre el pizarron
    if (end.win_step >= 8 && end.step_t >= 0.55f)
    {
        if (end.return_to_map)
        {
            const float pulse = 0.70f + 0.30f * std::sin(end.step_t * 4.0f);
            const SDL_Color pcol = {cream.r, cream.g, cream.b, (Uint8)(pulse * 255.0f)};
            bmf_draw_text_right(r, g_win_fonts, BMF_MEMPHIS_MEDIUM, tr("PRESS Z TO CONTINUE"),
                                1242.0f, 688.0f, 20.0f, pcol);
        }
        else
        {
            bmf_draw_text(r, g_win_fonts, BMF_MEMPHIS_MEDIUM, tr("RETRY"), 700.0f, 688.0f, 24.0f,
                          end.menu_idx == 0 ? gold : cream, true);
            bmf_draw_text(r, g_win_fonts, BMF_MEMPHIS_MEDIUM, tr("QUIT"), 880.0f, 688.0f, 24.0f,
                          end.menu_idx == 1 ? gold : cream, true);
        }
    }
}

void end_screen_draw(SDL_Renderer *r, const EndScreenState &end,
                     const Assets &assets, const GameState &state)
{
    if (end.mode == END_YOUDIED)
    {
        float alpha = std::min(1.0f, end.timer / 0.05f);
        if (end.timer > 1.05f)
            alpha *= std::max(0.0f, 1.0f - (end.timer - 1.05f) / 0.25f);
        const SpriteAnimDef &yd = END_ANIMS[END_ANIM_YOUDIED];
        int yf = yd.start + pick_anim_frame(yd, end.timer, false);
        draw_end_frame(r, assets.end_pages, yf, 640.0f, 360.0f, 1.06f, 0.0, (Uint8)(alpha * 255.0f));
    }
    else if (end.mode == END_GAMEOVER_CARD)
    {
        draw_gameover_card(r, end, assets, state);
    }
    else if (end.mode == END_WINSCREEN)
    {
        draw_winscreen(r, end, assets, state);
        if (end.timer < IRIS_TIME)
            draw_iris(r, assets.ui, end.timer / IRIS_TIME, true);
    }

    if (end.closing)
        draw_iris(r, assets.ui, end.close_t / IRIS_TIME, false);
}
