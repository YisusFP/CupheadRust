#pragma once
#include "dice_booze_art.h"
#include "render_isle2.h"

// Tarjeta de derrota de Tipsy Troop (LevelGameOverGUI): `_bossPortrait` y `_bossQuote` de su escena. El retrato va centrado en
// (cx, cy), con `scale` y `angle` en grados.
inline void dice_booze_card(SDL_Renderer *r, const Assets &assets, const GameState &, float cx, float cy, float scale,
                         double angle, const char **q1, const char **q2)
{
    *q1 = "\"Go sleep *hic* it off...";
    *q2 = "you look a little *hic* rough!\"";
    isle2::Art a{r, assets.isle2, dice_booze_art::clips, dice_booze_art::frames, 0};
#ifdef __PSP__
    if (!a.frames) return;
    a.parts = dice_booze_art::parts, a.first = dice_booze_art::first;
#endif
    const SpriteFrame &f = dice_booze_art::frames[dice_booze_art::clips[dice_booze_art::Portrait].start];
    a.copy(f, {cx + f.ox * scale, cy + f.oy * scale, f.w * scale, f.h * scale}, SDL_FLIP_NONE, float(angle), false,
           {-f.ox * scale, -f.oy * scale});
}
