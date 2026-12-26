#pragma once
#include "assets.h"
#include "atlas_types.h"
#include "ffi_core.h"
#ifdef __PSP__
#include "../platforms/psp/djimmi_sheets.h"
#else
#include "djimmi_bg_atlas.h"
#endif

// Tarjeta de derrota de Djimmi (LevelGameOverGUI): la cara y la frase de la fase en la que caiste
// (FlyingGenieLevel.BossPortrait y BossQuote; textos QuoteGenie* de LocalizationAsset). Devuelve cuantas marcas lleva
// la linea de progreso.
inline int djimmi_death_card(SDL_Renderer *r, const Assets &assets, const GameState &state, float cx, float cy,
                             float scale, double angle, const char **q1, const char **q2, float *breaks)
{
    static const char *const QUOTES[5][2] = {
        {"\"You look the fool, falling for the", "first trick I learnt at genie school.\""},
        {"\"You really didn't stack up.\"", ""},
        {"\"Do you need to borrow", "my sarcophagus?\""},
        {"\"That beating was for free --", "no strings attached!\""},
        {"\"I need a new volunteer...", "this one collapsed in fear!\""},
    };
    DjimmiView v = {};
    const int stage = djimmi_view(&state, &v) ? v.stage : 0;
    const int phase = stage < DJIMMI_PILLARS ? 0 : stage == DJIMMI_PILLARS ? 1 : stage < DJIMMI_MORPH ? 2
                      : stage < DJIMMI_PUPPET_LEAVE ? 3 : 4;
    *q1 = QUOTES[phase][0];
    *q2 = QUOTES[phase][1];
    int marks = 0;
    for (float left : v.thresholds)
        if (left > 0) breaks[marks++] = 1 - left;

    const SpriteFrame &f = djimmi_bg::frames[djimmi_bg::clips[djimmi_bg::Portrait].start + phase];
#ifdef __PSP__
    SDL_Texture *tex = assets.isle2[f.page].tex;
#else
    SDL_Texture *tex = assets.isle2_bg[f.page].tex;
#endif
    if (!tex) return marks;
    const SDL_Rect src = {f.x, f.y, f.w, f.h};
    const SDL_FRect dst = {cx + f.ox * scale, cy + f.oy * scale, f.w * scale, f.h * scale};
    const SDL_FPoint pivot = {-f.ox * scale, -f.oy * scale};
    SDL_RenderCopyExF(r, tex, &src, &dst, angle, &pivot, SDL_FLIP_NONE);
    return marks;
}
