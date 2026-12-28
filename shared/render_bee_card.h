#pragma once
#include "bee_art.h"
#include "render_isle2.h"

// Tarjeta de derrota de Rumor Honeybottoms (LevelGameOverGUI): la cara y la frase de la fase en la que caiste
// (BeeLevel.BossPortrait y BossQuote; textos QuoteBee* de LocalizationAsset). Devuelve cuantas marcas lleva la linea
// de progreso.
inline int bee_death_card(SDL_Renderer *r, const Assets &assets, const GameState &state, float cx, float cy,
                          float scale, double angle, const char **q1, const char **q2, float *breaks)
{
    static const char *const QUOTES[3][2] = {
        {"\"Doggone! We got ourselves a", "good ol' fashioned honey heist.\""},
        {"\"Hey sugar, this honey is off limits.", "Now scram.\""},
        {"\"Dominate and bombinate --", "that's how I bee!\""},
    };
    // Dano hecho al entrar en cada estado (`Props::thresholds` de core/src/levels/bee/props.rs).
    static const float MARKS[3][2] = {{0.25f, 0.55f}, {0.22f, 0.58f}, {0.24f, 0.59f}};
    BeeView v = {};
    const int mode = state.difficulty < 2 ? state.difficulty : 2;
    // Estados de la pelea: la guardia, la reina y, fuera de Simple, el avion.
    int who = 0;
    if (bee_view(&state, &v) && v.phase) who = v.phase >= 2 && mode ? 2 : 1;
    *q1 = QUOTES[who][0];
    *q2 = QUOTES[who][1];

    isle2::Art a{r, assets.isle2, bee_art::clips, bee_art::frames, 0};
#ifdef __PSP__
    a.parts = bee_art::parts, a.first = bee_art::first;
    if (!a.frames)
    {
        breaks[0] = MARKS[mode][0];
        breaks[1] = MARKS[mode][1];
        return 2;
    }
#endif
    const SpriteFrame &f = bee_art::frames[bee_art::clips[bee_art::Portrait].start + who];
    a.copy(f, {cx + f.ox * scale, cy + f.oy * scale, f.w * scale, f.h * scale}, SDL_FLIP_NONE, float(angle), false,
           {-f.ox * scale, -f.oy * scale});
    breaks[0] = MARKS[mode][0];
    breaks[1] = MARKS[mode][1];
    return 2;
}
