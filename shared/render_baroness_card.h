#pragma once
#include "baroness_art.h"
#include "render_isle2.h"

// Tarjeta de derrota de la Baronesa (LevelGameOverGUI): la cara y la frase de quien te gano (BaronessLevel.BossPortrait
// y BossQuote; textos QuoteBaroness* de LocalizationAsset). Las marcas caen donde muere cada minijefe. Devuelve cuantas.
inline int baroness_death_card(SDL_Renderer *r, const Assets &assets, const GameState &state, float cx, float cy,
                               float scale, double angle, const char **q1, const char **q2, float *breaks)
{
    static const char *const QUOTES[6][2] = {
        {"\"I won't sugarcoat it...", "you never stood a chance!\""},
        {"\"I chew 'em up and spit 'em out.\"", ""},
        {"\"Straight off the iron", "and too hot to handle!\""},
        {"\"For me, a sweet tooth", "is fiendishly uncouth!\""},
        {"\"Delicious and vicious,", "while maliciously nutritious.\""},
        {"\"How's the jaw, ol' chum?\"", ""},
    };
    BaronessView v = {};
    const bool ok = baroness_view(&state, &v) != 0;
    const int who = ok && v.boss_id < 6 ? v.boss_id : 0;
    *q1 = QUOTES[who][0];
    *q2 = QUOTES[who][1];

    isle2::Art b{r, assets.isle2_bg, baroness_bg::clips, baroness_bg::frames, 0};
#ifdef __PSP__
    b.parts = baroness_bg::parts, b.first = baroness_bg::first;
    if (!b.frames)
    {
        if (!ok) return 0;
        for (int i = 0; i < 3; ++i) breaks[i] = v.marks[i];
        return 3;
    }
#endif
    const SpriteFrame &f = baroness_bg::frames[baroness_bg::clips[baroness_bg::Portrait].start + who];
    b.copy(f, {cx + f.ox * scale, cy + f.oy * scale, f.w * scale, f.h * scale}, SDL_FLIP_NONE, float(angle), false,
           {-f.ox * scale, -f.oy * scale});
    if (!ok) return 0;
    for (int i = 0; i < 3; ++i) breaks[i] = v.marks[i];
    return 3;
}
