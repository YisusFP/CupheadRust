#pragma once
#include "mermaid_art.h"
#include "render_isle2.h"

// Tarjeta de derrota de Cala Maria (LevelGameOverGUI): la sirena, la Medusacabeza o su cabeza suelta
// (FlyingMermaidLevel.BossPortrait y BossQuote; textos QuoteFlyingMermaid* de LocalizationAsset). Devuelve cuantas
// marcas lleva la linea de progreso.
inline int mermaid_death_card(SDL_Renderer *r, const Assets &assets, const GameState &state, float cx, float cy,
                              float scale, double angle, const char **q1, const char **q2, float *breaks)
{
    static const char *const QUOTES[3][2] = {
        {"\"You are a cutie...I am not sure", "if I should catch and release!\""},
        {"\"You dare to gaze?! How 'bout stone", "boots so you can swim with the fishes!\""},
        {"\"Holy mackerel!", "Is that your best effort?\""},
    };
    // Dano hecho en cada `Timeline.Event` (LevelProperties.FlyingMermaid.CreateTimeline).
    static constexpr float MARKS[3][2] = {{.25f, .65f}, {.45f, .70f}, {.40f, .70f}};
    // Estados de `LevelProperties`: Simple va sirena, sirena y Medusacabeza; las otras, una forma por estado.
    static constexpr int FORM[3][3] = {{0, 0, 1}, {0, 1, 2}, {0, 1, 2}};
    static MermaidView v; // 4 KB: fuera de la pila de la PSP
    const int mode = state.difficulty < 2 ? state.difficulty : 2;
    const int who = mermaid_view(&state, &v) ? FORM[mode][v.stage < 2 ? v.stage : 2] : 0;
    *q1 = QUOTES[who][0];
    *q2 = QUOTES[who][1];

    isle2::Art a{r, assets.isle2, mermaid_art::clips, mermaid_art::frames, 0};
#ifdef __PSP__
    a.parts = mermaid_art::parts, a.first = mermaid_art::first;
#endif
    const SpriteFrame &f = mermaid_art::frames[mermaid_art::clips[mermaid_art::Portrait].start + (who > 0)];
    a.copy(f, {cx + f.ox * scale, cy + f.oy * scale, f.w * scale, f.h * scale}, SDL_FLIP_NONE, float(angle), false,
           {-f.ox * scale, -f.oy * scale});
    breaks[0] = MARKS[mode][0], breaks[1] = MARKS[mode][1];
    return 2;
}
