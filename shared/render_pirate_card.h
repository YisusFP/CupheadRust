#pragma once
#include "pirate_art.h"
#include "render_isle2.h"

// Tarjeta de derrota de Captain Brineybeard (LevelGameOverGUI): el capitan o, ya transformado, el barco
// (PirateLevel.BossPortrait y BossQuote; textos QuotePirate* de LocalizationAsset). Devuelve cuantas marcas lleva la
// linea de progreso.
inline int pirate_death_card(SDL_Renderer *r, const Assets &assets, const GameState &state, float cx, float cy,
                             float scale, double angle, const char **q1, const char **q2, float *breaks)
{
    static const char *const QUOTES[2][2] = {
        {"\"Yer skills be like me buried", "treasure...just a myth!\""},
        {"\"HAW-HAW-HAW-HAW-HAW!\"", ""},
    };
    // Dano hecho en cada `Timeline.Event` (LevelProperties.Pirate.CreateTimeline).
    static const struct { int count; float at[6]; } MARKS[3] = {
        {6, {.01f, .18f, .32f, .48f, .62f, .78f}},
        {3, {.13f, .49f, .78f}},
        {3, {.08f, .23f, .68f}},
    };
    // El estado `Boat` empieza al cruzar su umbral de vida (Simple no lo tiene).
    const int mode = state.difficulty < 2 ? state.difficulty : 2;
    const float boat = 1.f - MARKS[mode].at[2];
    const int who = mode && state.enemy.hp < boat * state.enemy.max_hp ? 1 : 0;
    *q1 = QUOTES[who][0];
    *q2 = QUOTES[who][1];

    isle2::Art a{r, assets.isle2, pirate_art::clips, pirate_art::frames, 0};
#ifdef __PSP__
    a.parts = pirate_art::parts, a.first = pirate_art::first;
#endif
    const SpriteFrame &f = pirate_art::frames[pirate_art::clips[pirate_art::Portrait].start + who];
    a.copy(f, {cx + f.ox * scale, cy + f.oy * scale, f.w * scale, f.h * scale}, SDL_FLIP_NONE, float(angle), false,
           {-f.ox * scale, -f.oy * scale});
    const auto &marks = MARKS[mode];
    for (int i = 0; i < marks.count; ++i) breaks[i] = marks.at[i];
    return marks.count;
}
