#pragma once
#include <SDL.h>
#include "assets.h"
#include "audio.h"
#include "ffi_core.h"
#include "input.h"

enum EndScreenMode
{
    END_NONE = 0,
    END_YOUDIED = 1,
    END_GAMEOVER_CARD = 2,
    END_WINSCREEN = 3,
};

struct EndScreenState
{
    EndScreenMode mode;
    float timer;
    int menu_idx;
    bool closing;
    float close_t;
    bool want_retry;
    bool want_quit;
    bool return_to_map;
    bool result_ready;
    float bg_angle;
    float bg_accum;
    float bg_speed;
    int win_step;
    float step_t;
    float ticker_t;
    int disp_val;
    int target_grade;
    int disp_grade;
    bool card_sfx_played;
    bool win_bgm_started;
    bool time_loop_active;
    bool grade_chalk_played;
};

void end_screen_reset(EndScreenState &end);
const char *level_grade_name(uint8_t grade);
void end_screen_update(EndScreenState &end, SDL_Renderer *r, Assets &assets,
                       AudioEngine &audio, const SoundBank &bank,
                       const GameState &state, const FrameInput &in, float dt);
void end_screen_draw(SDL_Renderer *r, const EndScreenState &end,
                     const Assets &assets, const GameState &state);

// render_end_blimp.cpp: retrato y frase de Hilda Berg en la tarjeta de derrota (false si no es su nivel).
bool blimp_death_card(SDL_Renderer *r, const Assets &assets, const GameState &state, float cx, float cy, float scale,
                      double angle, const char **q1, const char **q2);
