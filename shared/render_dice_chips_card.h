#pragma once
#include "dice_chips_atlas.h"
#include "render_isle2.h"

// Tarjeta de derrota de Chips Bettigan (LevelGameOverGUI): `_bossPortrait` y `_bossQuote` de su escena.
inline void dice_chips_card(SDL_Renderer *r, const Assets &assets, const GameState &, float cx, float cy, float scale,
                            double angle, const char **q1, const char **q2)
{
    *q1 = "\"Hey short stack! This ain't a place";
    *q2 = "you wanna be hanging 'round.\"";
    const isle2::Art a{r, assets.isle2, dice_chips_art::clips, dice_chips_art::frames, 0};
    const SpriteFrame &f = a.frame(dice_chips_art::Portrait, 0, false);
    a.copy(f, {cx + f.ox * scale, cy + f.oy * scale, f.w * scale, f.h * scale}, SDL_FLIP_NONE, float(angle), false,
           {-f.ox * scale, -f.oy * scale});
}
