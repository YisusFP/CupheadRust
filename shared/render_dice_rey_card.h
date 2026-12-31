#pragma once
#include "dice_rey_art.h"
#include "render_isle2.h"

// Tarjeta de derrota de King Dice (LevelGameOverGUI): `_bossPortrait` y `_bossQuote` de su escena. El retrato va centrado en
// (cx, cy), con `scale` y `angle` en grados.
inline void dice_rey_card(SDL_Renderer *r, const Assets &assets, const GameState &, float cx, float cy, float scale,
                         double angle, const char **q1, const char **q2)
{
    *q1 = "\"So clever, so dapper, ya betta' believe";
    *q2 = "this dice is loaded. Hi-de-ho!\"";
    isle2::Art art{r, assets.isle2, dice_rey_art::clips, dice_rey_art::frames, 0};
#ifdef __PSP__
    if (!art.frames) return;
    art.parts = dice_rey_art::parts, art.first = dice_rey_art::first;
#endif
    const SpriteFrame &f = art.frame(dice_rey_art::Portrait, 0, false);
    art.copy(f, {cx + f.ox * scale, cy + f.oy * scale, f.w * scale, f.h * scale}, SDL_FLIP_NONE, float(angle), false,
             {-f.ox * scale, -f.oy * scale});
}
