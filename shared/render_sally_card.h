#pragma once
#include "render_isle2.h"
#include "sally_art.h"

// Tarjeta de derrota de Sally Stageplay (LevelGameOverGUI): la cara y la frase del acto en el que caiste
// (`SallyStagePlayLevel.BossPortrait`; textos QuoteSallyStagePlay* de LocalizationAsset). Devuelve cuantas marcas lleva
// la linea de progreso.
inline int sally_death_card(SDL_Renderer *r, const Assets &assets, const GameState &state, float cx, float cy,
                            float scale, double angle, const char **q1, const char **q2, float *breaks)
{
    static const char *const QUOTES[4][2] = {
        {"\"Break a leg...nah, break two!\"", ""},
        {"\"Stay away from center stage or succumb", "to the power of a starlet's rage!\""},
        {"\"Good riddance -- go away!", "It is time for my soliloquy.\""},
        {"\"Please exit stage left", "during my standing ovation!\""},
    };
    static SallyView v;
    if (!sally_view(&state, &v)) return 0;
    const int act = std::min<int>(v.stage, 3);
    // Unity guarda las caras en este orden: acto 1, casa, angel final y diosa
    static constexpr int FACE[] = {0, 1, 3, 2};
    *q1 = QUOTES[act][0];
    *q2 = QUOTES[act][1];

    isle2::Art a{r, assets.isle2, sally_art::clips, sally_art::frames, 0};
#ifdef __PSP__
    a.parts = sally_art::parts, a.first = sally_art::first;
#endif
    const SpriteFrame &f = sally_art::frames[sally_art::clips[sally_art::Portrait].start + FACE[act]];
    a.copy(f, {cx + f.ox * scale, cy + f.oy * scale, f.w * scale, f.h * scale}, SDL_FLIP_NONE, float(angle), false,
           {-f.ox * scale, -f.oy * scale});
    int marks = 0;
    for (float at : v.thresholds)
        if (at > 0) breaks[marks++] = 1 - at;
    return marks;
}
