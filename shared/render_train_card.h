#pragma once
#include "render_isle2.h"
#include "train_art.h"

// Tarjeta de derrota del Phantom Express (LevelGameOverGUI): la cara y la frase del jefe que te paro
// (`TrainLevel.BossPortrait` y `BossQuote`; textos QuoteTrain* de LocalizationAsset). Devuelve cuantas marcas lleva la
// linea de progreso.
inline int train_death_card(SDL_Renderer *r, const Assets &assets, const GameState &state, float cx, float cy,
                            float scale, double angle, const char **q1, const char **q2, float *breaks)
{
    static const char *const QUOTES[4][2] = {
        {"\"I can...see...into the future.", "You...will be...counting worms.\""},
        {"\"All aboard!!", "Next stop -- your funeral.\""},
        {"\"Sorry! This train is only for the dead", "...but we can help you with that.\""},
        {"\"What a glorious night", "for me to bring the fright!\""},
    };
    // Vida de cada jefe en la linea (`TrainLevel.Start`); Simple cuenta la locomotora aunque no salga.
    static const float LIFE[2][4] = {{400, 320, 360, 230}, {425, 325, 400, 200}};
    const int who = std::min<int>(state.enemy.phase, 3);
    *q1 = QUOTES[who][0];
    *q2 = QUOTES[who][1];

    isle2::Art a{r, assets.isle2, train_art::clips, train_art::frames, 0};
#ifdef __PSP__
    a.parts = train_art::parts, a.first = train_art::first;
#endif
    const SpriteFrame &f = train_art::frames[train_art::clips[train_art::Portrait].start + who];
    a.copy(f, {cx + f.ox * scale, cy + f.oy * scale, f.w * scale, f.h * scale}, SDL_FLIP_NONE, float(angle), false,
           {-f.ox * scale, -f.oy * scale});
    const float *life = LIFE[state.difficulty ? 1 : 0];
    const float total = life[0] + life[1] + life[2] + life[3];
    float done = 0;
    for (int i = 0; i < 3; ++i) breaks[i] = (done += life[i]) / total;
    return 3;
}
