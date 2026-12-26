#pragma once
#include "render_isle2.h"
#include "robot_art.h"

// Tarjeta de derrota del Dr. Kahl (LevelGameOverGUI): la cara y la frase de la fase en la que caiste
// (RobotLevel.BossPortrait y BossQuote; textos QuoteRobot* de LocalizationAsset). Devuelve cuantas marcas lleva la
// linea de progreso.
inline int robot_death_card(SDL_Renderer *r, const Assets &assets, const GameState &state, float cx, float cy,
                            float scale, double angle, const char **q1, const char **q2, float *breaks)
{
    static const char *const QUOTES[3][2] = {
        {"\"OBJECTIVE COMPLETE.", "TARGET SCRAPPED.\""},
        {"\"MALFUNCTION.", "MALFUNCTION.\""},
        {"\"I have the perfect equation", "to hinder yer evasion!\""},
    };
    // RobotLevel.Start: las piezas del robot y, desde que cae el corazon, el 10 % de la vida para la cabeza.
    static const float MARKS[3][2] = {{0, 0}, {.3488f, .4212f}, {.3415f, .4146f}};
    RobotView v = {};
    const int stage = robot_view(&state, &v) ? v.stage : 0;
    const int face = stage == ROBOT_INVENTOR ? 2 : stage != ROBOT_GIANT;
    *q1 = QUOTES[face][0];
    *q2 = QUOTES[face][1];
    const int mode = state.difficulty < 2 ? state.difficulty : 2;
    breaks[0] = MARKS[mode][0], breaks[1] = MARKS[mode][1];

    isle2::Art b{r, assets.isle2_bg, robot_bg::clips, robot_bg::frames, 0};
#ifdef __PSP__
    b.parts = robot_bg::parts, b.first = robot_bg::first;
    if (!b.frames) return mode ? 2 : 0;
#endif
    const SpriteFrame &f = b.frames[robot_bg::clips[robot_bg::Portrait].start + face];
    b.copy(f, {cx + f.ox * scale, cy + f.oy * scale, f.w * scale, f.h * scale}, SDL_FLIP_NONE, float(angle), false,
           {-f.ox * scale, -f.oy * scale});
    return mode ? 2 : 0;
}
