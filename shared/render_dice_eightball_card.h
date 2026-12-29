#pragma once
#include "dice_eightball_atlas.h"
#include "render_isle2.h"

// Tarjeta de derrota de Mangosteen (LevelGameOverGUI): `_bossPortrait` y `_bossQuote` de su escena. El retrato va centrado en
// (cx, cy), con `scale` y `angle` en grados.
inline void dice_eightball_card(SDL_Renderer *r, const Assets &assets, const GameState &, float cx, float cy, float scale,
                                double angle, const char **q1, const char **q2)
{
    *q1 = "\"Fault, scratch and choke --";
    *q2 = "are you trying to hustle me?\"";
    const isle2::Art a{r, assets.isle2, dice_eightball_art::clips, dice_eightball_art::frames, 0};
    const SpriteFrame &f = dice_eightball_art::frames[dice_eightball_art::clips[dice_eightball_art::Portrait].start];
    a.copy(f, {cx + f.ox * scale, cy + f.oy * scale, f.w * scale, f.h * scale}, SDL_FLIP_NONE, float(angle), false,
           {-f.ox * scale, -f.oy * scale});
}
