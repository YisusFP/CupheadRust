#pragma once
#include "dice_memory_atlas.h"
#include "render_isle2.h"

// Tarjeta de derrota de Mr. Chimes (LevelGameOverGUI): `_bossPortrait` y `_bossQuote` de su escena.
inline void dice_memory_card(SDL_Renderer *r, const Assets &assets, const GameState &, float cx, float cy, float scale,
                             double angle, const char **q1, const char **q2)
{
    *q1 = "\"Monkey see, monkey doom.\"";
    *q2 = "";
    const isle2::Art a{r, assets.isle2, dice_memory_art::clips, dice_memory_art::frames, 0};
    const SpriteFrame &f = a.frame(dice_memory_art::Portrait, 0, false);
    a.copy(f, {cx + f.ox * scale, cy + f.oy * scale, f.w * scale, f.h * scale}, SDL_FLIP_NONE, float(angle), false,
           {-f.ox * scale, -f.oy * scale});
}
