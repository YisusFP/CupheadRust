#include "render_end.h"
#include "render.h"
#include "render_anim.h"
#include "atlas_text.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

static const float IRIS_TIME = 0.6666667f;
static const float YOUDIED_LEN = 1.35f;
static const float WIN_SCREEN_START = 6.425f; // KO(1.125) + DeathDelay(2.3) + Fade(3.0)

static const char *GRADE_NAMES[12] = {
    "D-", "D", "D+", "C-", "C", "C+", "B-", "B", "B+", "A-", "A", "A+"
};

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
    return grade >= 1 && grade <= 12 ? GRADE_NAMES[grade - 1] : "";
}

static int level_grade_index(const GameState &state)
{
    // LevelScoringData.cs + scoring_data.prefab (goalTime=120s Veggies / 180s Devil, weights 0.25 cada uno)
    float goal_time = (state.level_id == LEVEL_DEVIL) ? 180.0f : 120.0f;
    float t_sc = 1.0f - std::max(0.0f, state.fight_time - goal_time) / goal_time;
    t_sc = std::max(0.0f, std::min(1.0f, t_sc));
    float hp_sc = std::max(0.0f, std::min(3.0f, (float)state.hp)) / 3.0f;
    float par_sc = std::min((int)state.parries_count, 3) / 3.0f;
    float sup_sc = std::min((int)state.super_used, 6) / 6.0f;
    float pct = (t_sc + hp_sc + par_sc + sup_sc) * 25.0f;
    static const float THRES[11] = {10, 20, 28, 35, 46, 52, 65, 76, 82, 90, 98};
    for (int i = 0; i < 11; i++)
    {
        if (pct < THRES[i])
            return i;
    }
    return 11;
}

static void handle_menu_nav(EndScreenState &end, AudioEngine &audio, const SoundBank &bank,
                            const FrameInput &in, bool play_card_down)
{
    if (in.menu_up || in.menu_down)
    {
        end.menu_idx = 1 - end.menu_idx;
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
    bool skip = in.game.jump_pressed || in.menu_confirm;

    if (end.win_step == 0)
    {
        if (end.step_t >= 0.65f)
        {
            end.win_step = 1;
            end.step_t = 0.0f;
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
        if (end.win_step == 1)      tgt = (int)state.fight_time;
        else if (end.win_step == 2) tgt = std::max(0, std::min(3, (int)state.hp));
        else if (end.win_step == 3) tgt = std::min(3, (int)state.parries_count);
        else if (end.win_step == 4) tgt = std::min(6, (int)state.super_used);
        else                        tgt = 2; // Normal mode = 2 estrellas

        if (skip)
            end.disp_val = tgt;
        end.ticker_t += dt;
        float rate = (end.win_step == 1) ? 0.015f : (end.win_step == 5) ? 0.28f : 0.07f;
        if (end.disp_val < tgt && end.ticker_t >= rate)
        {
            end.ticker_t = 0.0f;
            end.disp_val++;
            if (end.win_step > 1)
                audio_play_sfx(audio, bank.sfx_win_tick[end.disp_val & 1], 0.60f);
        }
        if (end.disp_val >= tgt)
        {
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
            if (end.step_t >= (tgt == 0 ? 0.12f : 0.32f))
            {
                end.win_step++;
                end.step_t = 0.0f;
                end.ticker_t = 0.0f;
                end.disp_val = 0;
            }
        }
        return;
    }
    if (end.win_step == 6 && (end.step_t >= 0.45f || skip))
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
        if (end.disp_grade < end.target_grade && end.ticker_t >= 0.03f)
        {
            end.ticker_t = 0.0f;
            end.disp_grade++;
            audio_play_sfx(audio, bank.sfx_win_tick[end.disp_grade & 1], 0.55f);
        }
        if (end.disp_grade >= end.target_grade)
        {
            end.win_step = 8;
            end.step_t = 0.0f;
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
        end.bg_speed = std::min(150.0f, end.bg_speed + 200.0f * dt);
        if (end.step_t >= 0.35f)
            handle_menu_nav(end, audio, bank, in, false);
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
            if (end.menu_idx == 0) end.want_retry = true;
            else                   end.want_quit = true;
        }
        return;
    }

    if (end.mode == END_NONE)
    {
        if (state.level_won)
        {
            if (!end.result_ready)
            {
                end.target_grade = level_grade_index(state);
                end.result_ready = true;
            }
            if (state.win_timer < WIN_SCREEN_START)
                return;

            ensure_end_assets(r, assets);
            audio_stop_sfx(&audio);
            music_open_stream(&audio, "assets/audio/bgm_winscreen.wav", 0.28f);
            end.mode = END_WINSCREEN;
            end.timer = 0.0f;
            end.win_step = 0;
            end.menu_idx = end.return_to_map ? 1 : 0;
            end.bg_speed = 50.0f;
            end.win_bgm_started = true;
        }
        else if (state.hp <= 0)
        {
            ensure_end_assets(r, assets);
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
            handle_menu_nav(end, audio, bank, in, true);
    }
    else if (end.mode == END_WINSCREEN)
    {
        end.bg_accum += dt;
        while (end.bg_accum >= 1.0f / 24.0f)
        {
            end.bg_accum -= 1.0f / 24.0f;
            end.bg_angle += end.bg_speed * (1.0f / 24.0f);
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

    float u = std::min(1.0f, end.timer / 0.30f);
    float ease = 1.0f - (1.0f - u) * (1.0f - u) * (1.0f - u);
    float scale = 0.72f + 0.28f * ease;
    double angle = 18.0 - 21.5 * ease;

    const char *blimp_q1 = nullptr;
    const char *blimp_q2 = nullptr;
    int card_spr = state.death_secret ? END_SPR_DEATH_CARD_SECRET : END_SPR_DEATH_CARD;
    draw_end_frame(r, assets.end_pages, card_spr, 640.0f, 355.0f, scale, angle);

    if (state.level_id == LEVEL_DEVIL)
    {
        int mug_aid = (state.enemy.phase >= 1) ? DEVIL_MUGSHOT_P3 : DEVIL_MUGSHOT_P1;
        const DevilSpriteFrame &mf = DEVIL_P1_FRAMES[DEVIL_P1_ANIMS[mug_aid].start];
        SDL_Texture *mtex = assets.devil_p1[mf.page].tex;
        if (mtex)
        {
            float ms = scale * 0.90f;
            SDL_Rect src = {mf.x, mf.y, mf.w, mf.h};
            SDL_FRect dst = {640.0f + mf.ox * ms, 208.0f + mf.oy * ms, mf.dw * ms, mf.dh * ms};
            SDL_RenderCopyExF(r, mtex, &src, &dst, angle * 0.4, nullptr, SDL_FLIP_NONE);
        }
    }
    else if (blimp_death_card(r, assets, state, 640.0f, 208.0f, scale * 0.90f, angle * 0.4, &blimp_q1, &blimp_q2))
    {
    }
    else
    {
        int mug = (state.enemy.phase == 0) ? END_SPR_MUG_POTATO
                : (state.enemy.phase == 1) ? END_SPR_MUG_ONION
                                           : END_SPR_MUG_CARROT;
        draw_end_frame(r, assets.end_pages, mug, 640.0f, 208.0f, scale * 0.90f, angle * 0.4);
    }

    if (u >= 0.95f)
    {
        const char *q1;
        const char *q2;
        if (state.level_id == LEVEL_DEVIL)
        {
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
        }
        else if (blimp_q1)
        {
            q1 = blimp_q1;
            q2 = blimp_q2;
        }
        else
        {
            q1 = (state.enemy.phase == 0) ? "\"Buttered, smashed, and mashed."
               : (state.enemy.phase == 1) ? "\"Hey little guy, it's O.K."
                                          : "\"I'm lean, mean, and full of";
            q2 = (state.enemy.phase == 0) ? "It's over for you.\""
               : (state.enemy.phase == 1) ? "if you have to cry!\""
                                          : "beta-carotene.\"";
        }
        SDL_Color ink = {44, 34, 28, 255};
        draw_text(r, assets.end_pages, q1, FONT_VOGUE_START, 640.0f, 352.0f, 0.78f, ink, true);
        draw_text(r, assets.end_pages, q2, FONT_VOGUE_START, 640.0f, 380.0f, 0.78f, ink, true);

        if (!state.death_secret)
        {
            constexpr int BAR_X = 470;
            constexpr int BAR_Y = 444;
            constexpr int BAR_WIDTH = 340;
            constexpr float MARKER_TRAVEL_TIME = 2.0f;
            const float t = std::min(1.0f, std::max(0.0f, end.timer - 0.30f) / MARKER_TRAVEL_TIME);
            const float distance = BAR_WIDTH * std::sin(t * 1.5707963f) * state.death_progress;
            draw_rect(r, BAR_X, BAR_Y, BAR_WIDTH, 6, 82, 68, 56);
            draw_rect(r, BAR_X, BAR_Y, (int)distance, 6, 198, 46, 36);
            if (state.level_id == LEVEL_DEVIL)
            {
                constexpr float DEVIL_BREAKS[] = {0.35f, 0.65f, 0.90f};
                for (float pb : DEVIL_BREAKS)
                {
                    const int x = BAR_X + (int)(BAR_WIDTH * pb);
                    draw_rect(r, x - 1, BAR_Y - 3, 2, 12, 237, 207, 158);
                }
            }
            else if (state.level_id == LEVEL_BLIMP)
            {
                // LevelProperties.FlyingBlimp timeline (Taurus 0.95, Generic 0.77, SagOrGem 0.64, Generic 0.46,
                // Moon 0.34): Lerp(end, start, percentage) -> la linea queda a (1 - percentage) del inicio.
                constexpr float BLIMP_BREAKS[] = {0.05f, 0.23f, 0.36f, 0.54f, 0.66f};
                for (float pb : BLIMP_BREAKS)
                {
                    const int x = BAR_X + (int)(BAR_WIDTH * pb);
                    draw_rect(r, x - 1, BAR_Y - 3, 2, 12, 237, 207, 158);
                }
            }
            else
            {
                constexpr float PHASE_BREAKS[] = {360.0f / 1235.0f, 760.0f / 1235.0f};
                for (float phase_break : PHASE_BREAKS)
                {
                    const int x = BAR_X + (int)(BAR_WIDTH * phase_break);
                    draw_rect(r, x - 1, BAR_Y - 3, 2, 12, 237, 207, 158);
                }
            }
            draw_end_frame(r, assets.end_pages, END_SPR_MARKER, BAR_X + distance, BAR_Y - 2.0f, 0.85f);
        }

        SDL_Color active = {196, 36, 32, 255};
        SDL_Color idle = {58, 48, 40, 255};
        draw_text(r, assets.end_pages, "RETRY", FONT_VOGUE_START, 640.0f, 520.0f, 1.05f,
                  end.menu_idx == 0 ? active : idle, true);
        draw_text(r, assets.end_pages, end.return_to_map ? "MAP" : "QUIT", FONT_VOGUE_START, 640.0f, 565.0f, 1.05f,
                  end.menu_idx == 1 ? active : idle, true);
    }
}

static void draw_winscreen(SDL_Renderer *r, const EndScreenState &end,
                           const Assets &assets, const GameState &state)
{
    if (assets.winscreen_bg.tex)
    {
        SDL_FRect dst = {652.0f - assets.winscreen_bg.w * 0.5f, 345.0f - assets.winscreen_bg.h * 0.5f,
                         (float)assets.winscreen_bg.w, (float)assets.winscreen_bg.h};
        SDL_RenderCopyExF(r, assets.winscreen_bg.tex, nullptr, &dst, end.bg_angle, nullptr, SDL_FLIP_NONE);
    }

    SDL_Color gold = {252, 201, 61, 255};
    SDL_Color cream = {239, 227, 194, 255};
    draw_text(r, assets.end_pages, "THE RESULTS!", FONT_FELIX_START, 342.0f, 118.0f, 1.0f, gold, true);

    const SpriteAnimDef &ca = END_ANIMS[END_ANIM_CH_WIN];
    int cf = ca.start + pick_anim_frame(ca, end.timer, false);
    draw_end_frame(r, assets.end_pages, cf, 342.0f, 430.0f, 0.96f);

    draw_end_frame(r, assets.end_pages, END_SPR_BOARD, 835.0f, 365.0f, 1.08f);

    char buf[32];
    float bx = 610.0f;
    float vx = 1045.0f;
    float rows_y[5] = {215.0f, 265.0f, 315.0f, 365.0f, 415.0f};
    const char *labels[5] = {"TIME", "HP BONUS", "PARRY", "SUPER METER", "SKILL LEVEL"};

    for (int i = 0; i < 5; i++)
    {
        draw_text(r, assets.end_pages, labels[i], FONT_VOGUE_START, bx, rows_y[i], 0.92f, cream);
        int val = (end.win_step < i + 1) ? 0
                : (end.win_step == i + 1) ? end.disp_val
                : (i == 0 ? (int)state.fight_time
                 : i == 1 ? std::max(0, std::min(3, (int)state.hp))
                 : i == 2 ? std::min(3, (int)state.parries_count)
                 : i == 3 ? std::min(6, (int)state.super_used) : 2);
        int goal_sec = (state.level_id == LEVEL_DEVIL) ? 180 : 120;
        bool perfect = (end.win_step > i + 1)
                    && ((i == 0 && val <= goal_sec) || (i == 1 && val == 3) || (i == 2 && val == 3)
                     || (i == 3 && val == 6) || (i == 4 && val == 2));
        if (i == 0)      std::snprintf(buf, sizeof(buf), "%02d:%02d", val / 60, val % 60);
        else if (i == 1) std::snprintf(buf, sizeof(buf), "%d/3", val);
        else if (i == 2) std::snprintf(buf, sizeof(buf), "%d/3", val);
        else if (i == 3) std::snprintf(buf, sizeof(buf), "%d/6", val);
        else             std::snprintf(buf, sizeof(buf), val >= 2 ? "**" : "*");
        SDL_Color vc = perfect ? gold : cream;
        draw_text(r, assets.end_pages, buf, FONT_VOGUE_START, vx - measure_text(buf, FONT_VOGUE_START) * 0.92f,
                  rows_y[i], 0.92f, vc);
    }

    draw_end_frame(r, assets.end_pages, END_SPR_LINE, 835.0f, 444.0f, 1.15f);
    draw_text(r, assets.end_pages, "GRADE", FONT_VOGUE_START, bx, 512.0f, 1.0f, cream);

    if (end.win_step >= 7)
    {
        const char *gtxt = level_grade_name(static_cast<uint8_t>(1 + (end.win_step == 7 ? end.disp_grade : end.target_grade)));
        SDL_Color gc = (end.win_step >= 8 && end.target_grade == 11) ? gold : cream;
        draw_text(r, assets.end_pages, gtxt, FONT_FELIX_START, 960.0f, 520.0f, 1.0f, gc, true);
    }
    if (end.win_step >= 8)
    {
        const SpriteAnimDef &ga = END_ANIMS[END_ANIM_CIRCLE];
        int gf = ga.start + pick_anim_frame(ga, end.step_t, false);
        draw_end_frame(r, assets.end_pages, gf, 960.0f, 495.0f, 1.15f);

        if (end.step_t >= 0.35f)
        {
            draw_text(r, assets.end_pages, "RETRY", FONT_VOGUE_START, 735.0f, 648.0f, 0.95f,
                      end.menu_idx == 0 ? gold : cream, true);
            draw_text(r, assets.end_pages, end.return_to_map ? "MAP" : "QUIT", FONT_VOGUE_START, 935.0f, 648.0f, 0.95f,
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
