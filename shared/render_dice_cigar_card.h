#pragma once
#include "dice_cigar_art.h"
#include "render_isle2.h"

// Tarjeta de derrota de Mr. Wheezy (LevelGameOverGUI): `_bossPortrait` y `_bossQuote` de su escena. El retrato va centrado en
// (cx, cy), con `scale` y `angle` en grados.
inline void dice_cigar_card(SDL_Renderer *r, const Assets &assets, const GameState &, float cx, float cy, float scale,
                            double angle, const char **q1, const char **q2)
{
    *q1 = "\"Looks like you could use";
    *q2 = "some fresh air.\"";
    isle2::Art a{r, assets.isle2, dice_cigar_art::clips, dice_cigar_art::frames, 0};
#ifdef __PSP__
    if (!a.frames) return;
    a.parts = dice_cigar_art::parts, a.first = dice_cigar_art::first;
#endif
    const SpriteFrame &f = a.frame(dice_cigar_art::Portrait, 0, false);
    a.copy(f, {cx + f.ox * scale, cy + f.oy * scale, f.w * scale, f.h * scale}, SDL_FLIP_NONE, float(angle), false,
           {-f.ox * scale, -f.oy * scale});
}
