#pragma once
// Piezas de Rugged Ridge que comparten el decorado (render_mountain.cpp) y los actores (render_mountain_actors.cpp).
#include "mountain_art.h"
#include "render.h"

// Un sprite listo para dibujar, con su capa y orden de la escena.
struct MountainDraw
{
    float x, y, sx, sy, rot; // pivote en mundo, escala y giro en grados
    int16_t order;
    uint16_t spr;
    uint8_t layer, alpha;
    bool flash, inside; // inside: solo por los agujeros del castillo (CyclopsPeek)
};

const int MOUNTAIN_DRAWS = 300;
// Vista del cuadro que se dibuja, ya interpolada entre el tick anterior y el actual.
bool mountain_frame_view(const GameState &state, MountainView &v);
// Actores, plataformas, efectos y monedas, ordenados por capa y orden. Devuelve cuantos.
int mountain_actor_draws(const GameState &state, const MountainView &v, MountainDraw *out);
