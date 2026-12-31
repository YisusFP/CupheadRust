#pragma once
#include "dice_memory_art.h"
#include "render_isle2.h"

// Tarjeta de derrota de Mr. Chimes (LevelGameOverGUI): `_bossPortrait` y `_bossQuote` de su escena.
inline void dice_memory_card(SDL_Renderer *r, const Assets &assets, const GameState &, float cx, float cy, float scale,
                             double angle, const char **q1, const char **q2)
{
    *q1 = "\"Monkey see, monkey doom.\"";
    *q2 = "";
    isle2::Art a{r, assets.isle2, dice_memory_art::clips, dice_memory_art::frames, 0};
#ifdef __PSP__
    if (!a.frames) return; // faltan sus hojas
    a.parts = dice_memory_art::parts, a.first = dice_memory_art::first;
#endif
    const SpriteFrame &f = a.frame(dice_memory_art::Portrait, 0, false);
    a.copy(f, {cx + f.ox * scale, cy + f.oy * scale, f.w * scale, f.h * scale}, SDL_FLIP_NONE, float(angle), false,
           {-f.ox * scale, -f.oy * scale});
}
