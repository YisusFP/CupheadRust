#pragma once
#include "dice_rabbit_art.h"
#include "render_isle2.h"

// Tarjeta de derrota de Hopus Pocus (LevelGameOverGUI): `_bossPortrait` y `_bossQuote` de su escena, con el retrato centrado
// en (cx, cy).
inline void dice_rabbit_card(SDL_Renderer *r, const Assets &assets, const GameState &state, float cx, float cy, float scale,
                         double angle, const char **q1, const char **q2)
{
    *q1 = "\"...and PRESTO!!";
    *q2 = "The cup has completely disappeared.\"";
    (void)state;
    isle2::Art art{r, assets.isle2, dice_rabbit_art::clips, dice_rabbit_art::frames, 0};
#ifdef __PSP__
    if (!art.frames) return;
    art.parts = dice_rabbit_art::parts, art.first = dice_rabbit_art::first;
#endif
    const SpriteFrame &f = art.frame(dice_rabbit_art::Portrait, 0, false);
    art.copy(f, {cx + f.ox * scale, cy + f.oy * scale, f.w * scale, f.h * scale}, SDL_FLIP_NONE, float(angle), false,
             {-f.ox * scale, -f.oy * scale});
}
