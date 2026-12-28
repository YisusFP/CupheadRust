#pragma once
#include "grim_art.h"
#include "render_isle2.h"

// Tarjeta de derrota de Grim (LevelGameOverGUI): la cara y la frase de la fase en la que caiste (DragonLevel.BossPortrait
// y BossQuote; textos QuoteDragon* de LocalizationAsset). Devuelve cuantas marcas lleva la linea de progreso.
inline int grim_death_card(SDL_Renderer *r, const Assets &assets, const GameState &state, float cx, float cy,
                           float scale, double angle, const char **q1, const char **q2, float *breaks)
{
    static const char *const QUOTES[3][2] = {
        {"\"Don't m-m-m-misunderstand my flames", "-- I just meant fun and games.\""},
        {"\"Sorry, I didn't mean to", "put you in the h-h-h-hot seat...\""},
        {"\"One..two..three!", "You'd b-b-b-etter flee !\""},
    };
    // Dano hecho al empezar el desfile y al salir las tres cabezas (core/src/levels/grim/props.rs).
    static const float MARKS[3][2] = {{0.55f, 0}, {0.37f, 0.67f}, {0.36f, 0.65f}};
    GrimView v = {};
    const int stage = grim_view(&state, &v) && v.stage < 3 ? v.stage : 0;
    *q1 = QUOTES[stage][0];
    *q2 = QUOTES[stage][1];

    isle2::Art b{r, assets.isle2_bg, grim_bg::clips, grim_bg::frames, 0};
#ifdef __PSP__
    b.parts = grim_bg::parts, b.first = grim_bg::first;
    const int mode0 = state.difficulty < 2 ? state.difficulty : 2;
    breaks[0] = MARKS[mode0][0];
    breaks[1] = MARKS[mode0][1];
    if (!b.frames) return mode0 ? 2 : 1;
#endif
    const SpriteFrame &f = grim_bg::frames[grim_bg::clips[grim_bg::Portrait].start + stage];
    b.copy(f, {cx + f.ox * scale, cy + f.oy * scale, f.w * scale, f.h * scale}, SDL_FLIP_NONE, float(angle), false,
           {-f.ox * scale, -f.oy * scale});
    const int mode = state.difficulty < 2 ? state.difficulty : 2;
    breaks[0] = MARKS[mode][0];
    breaks[1] = MARKS[mode][1];
    return mode ? 2 : 1;
}
