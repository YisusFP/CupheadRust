#pragma once
#include "dice_horse_atlas.h"
#include "render_isle2.h"

// Tarjeta de derrota de Phear Lap (LevelGameOverGUI): `_bossPortrait` y `_bossQuote` de su escena, centrados en (cx, cy).
inline void dice_horse_card(SDL_Renderer *r, const Assets &assets, const GameState &state, float cx, float cy, float scale,
                         double angle, const char **q1, const char **q2)
{
    *q1 = "\"This derby is over and the results";
    *q2 = "are in. Last place...YOU!\"";
    (void)state;
    const isle2::Art a{r, assets.isle2, dice_horse_art::clips, dice_horse_art::frames, 0};
    const SpriteFrame &f = dice_horse_art::frames[dice_horse_art::clips[dice_horse_art::Portrait].start];
    a.copy(f, {cx + f.ox * scale, cy + f.oy * scale, f.w * scale, f.h * scale}, SDL_FLIP_NONE, float(angle), false,
           {-f.ox * scale, -f.oy * scale});
}
