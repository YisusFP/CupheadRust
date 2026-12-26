#pragma once
#include "render_isle2.h"
#include "wally_art.h"

// Tarjeta de derrota de Wally (LevelGameOverGUI): la cara y la frase de la fase en la que caiste
// (FlyingBirdLevel.BossPortrait y BossQuote; textos QuoteFlyingBird* de LocalizationAsset). Devuelve cuantas marcas
// lleva la linea de progreso.
inline int wally_death_card(SDL_Renderer *r, const Assets &assets, const GameState &state, float cx, float cy,
                            float scale, double angle, const char **q1, const char **q2, float *breaks)
{
    static const char *const QUOTES[3][2] = {
        {"\"I own the air --", "I fly where eagles dare!\""},
        {"\"My dad's the brawn and I'm all brains!", "Together, we bring the pain.\""},
        {"\"Even without my feathers,", "you're in for stormy weather!\""},
    };
    // FlyingBird.CreateTimeline: dano hecho al empezar cada estado.
    static const struct { int count; float at[4]; } MARKS[3] = {
        {3, {.15f, .5f, .75f}}, {4, {.1f, .25f, .48f, .71f}}, {3, {.25f, .5f, .69f}}};
    const int mode = state.difficulty < 2 ? state.difficulty : 2;
    WallyView v = {};
    // Los estados van en ese mismo orden; en Simple el hijo es el ultimo.
    const int stage = wally_view(&state, &v) ? v.stage : 0, fall = mode == 2 ? 2 : 3;
    const int face = stage < fall ? 0 : stage == fall ? 1 : 2;
    *q1 = QUOTES[face][0];
    *q2 = QUOTES[face][1];
    for (int i = 0; i < MARKS[mode].count; ++i) breaks[i] = MARKS[mode].at[i];

    isle2::Art b{r, assets.isle2_bg, wally_bg::clips, wally_bg::frames, 0};
#ifdef __PSP__
    b.parts = wally_bg::parts, b.first = wally_bg::first;
    if (!b.frames) return MARKS[mode].count;
#endif
    const SpriteFrame &f = b.frames[wally_bg::clips[wally_bg::Portrait].start + face];
    b.copy(f, {cx + f.ox * scale, cy + f.oy * scale, f.w * scale, f.h * scale}, SDL_FLIP_NONE, float(angle), false,
           {-f.ox * scale, -f.oy * scale});
    return MARKS[mode].count;
}
