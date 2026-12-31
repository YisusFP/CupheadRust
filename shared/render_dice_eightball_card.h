#pragma once
#include "dice_eightball_art.h"
#include "render_isle2.h"

// Tarjeta de derrota de Mangosteen (LevelGameOverGUI): `_bossPortrait` y `_bossQuote` de su escena. El retrato va centrado en
// (cx, cy), con `scale` y `angle` en grados.
inline void dice_eightball_card(SDL_Renderer *r, const Assets &assets, const GameState &, float cx, float cy, float scale,
                                double angle, const char **q1, const char **q2)
{
    *q1 = "\"Fault, scratch and choke --";
    *q2 = "are you trying to hustle me?\"";
    isle2::Art a{r, assets.isle2, dice_eightball_art::clips, dice_eightball_art::frames, 0};
#ifdef __PSP__
    if (!a.frames) return; // faltan sus hojas
    a.parts = dice_eightball_art::parts, a.first = dice_eightball_art::first;
#endif
    const SpriteFrame &f = a.frame(dice_eightball_art::Portrait, 0, false);
    a.copy(f, {cx + f.ox * scale, cy + f.oy * scale, f.w * scale, f.h * scale}, SDL_FLIP_NONE, float(angle), false,
           {-f.ox * scale, -f.oy * scale});
}
