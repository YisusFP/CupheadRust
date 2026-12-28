#pragma once
#include "assets.h"
#include "atlas_types.h"
#include "ffi_core.h"
#ifdef __PSP__
#include "../platforms/psp/clown_sheets.h"
#else
#include "clown_bg_atlas.h"
#endif

// Tarjeta de derrota de Beppi (LevelGameOverGUI): la cara y la frase de la fase en la que caiste
// (ClownLevel.BossPortrait y BossQuote; textos QuoteClown* de LocalizationAsset). Devuelve cuantas marcas lleva la
// linea de progreso.
inline int clown_death_card(SDL_Renderer *r, const Assets &assets, const GameState &state, float cx, float cy,
                            float scale, double angle, const char **q1, const char **q2, float *breaks)
{
    static const char *const QUOTES[4][2] = {
        {"\"Why'd the clown drive over the cup?", "He wanted to crack him up.\""},
        {"\"What'd the balloon animals think", "of the cup? Quite the gob-let-down!\""},
        {"\"Knock knock. Who's there? Charlie.", "Charlie who? Charlie horse!\""},
        {"\"What do you call a cup that falls", "off a swing? A tumbler!\""},
    };
    // Cuanto dano pide cada cambio de fase: 1 - thresholds de core/src/levels/clown/props.rs.
    static const float MARKS[2][3] = {{.30f, .65f, 0}, {.17f, .37f, .55f}};
    ClownView v = {};
    const int stage = clown_view(&state, &v) && v.stage < 4 ? v.stage : 0;
    *q1 = QUOTES[stage][0];
    *q2 = QUOTES[stage][1];
    const int marks = state.difficulty ? 3 : 2;
    for (int i = 0; i < marks; ++i) breaks[i] = MARKS[state.difficulty ? 1 : 0][i];

#ifdef __PSP__
    if (!clown_bg::frames) return marks;
#endif
    const SpriteFrame &f = clown_bg::frames[clown_bg::clips[clown_bg::Portrait].start + stage];
    SDL_Texture *tex = assets.isle2_bg[f.page].tex;
    if (!tex) return marks;
    const SDL_Rect src = {f.x, f.y, f.w, f.h};
    const SDL_FRect dst = {cx + f.ox * scale, cy + f.oy * scale, f.w * scale, f.h * scale};
    const SDL_FPoint pivot = {-f.ox * scale, -f.oy * scale};
    SDL_RenderCopyExF(r, tex, &src, &dst, angle, &pivot, SDL_FLIP_NONE);
    return marks;
}
