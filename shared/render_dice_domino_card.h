#pragma once
#include "dice_domino_art.h"
#include "render_isle2.h"

// Tarjeta de derrota de Pip and Dot (LevelGameOverGUI): `_bossQuote` y `_bossPortrait` de su escena, con el retrato
// centrado en (cx, cy), a `scale` y girado `angle` grados.
inline void dice_domino_card(SDL_Renderer *r, const Assets &assets, const GameState &state, float cx, float cy, float scale,
                         double angle, const char **q1, const char **q2)
{
    *q1 = "\"You set them up,";
    *q2 = "I'll knock them down.\"";
    (void)state;
    namespace art = dice_domino_art;
    isle2::Art a{r, assets.isle2, art::clips, art::frames, 0};
#ifdef __PSP__
    if (!a.frames) return;
    a.parts = art::parts, a.first = art::first;
#endif
    const SpriteFrame &f = art::frames[art::clips[art::Portrait].start];
    a.copy(f, {cx + f.ox * scale, cy + f.oy * scale, f.w * scale, f.h * scale}, SDL_FLIP_NONE, float(angle), false,
           {-f.ox * scale, -f.oy * scale});
}
