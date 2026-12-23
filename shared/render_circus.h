#pragma once
// Piezas de Funfair Fever que comparten el decorado (render_circus.cpp) y los actores (render_circus_actors.cpp).
#include "circus_atlas.h"
#include "render.h"

// Un sprite listo para dibujar, con su capa y orden de la escena.
struct CircusDraw
{
    float x, y, sx, sy, rot; // pivote en mundo, escala y giro en grados
    int16_t order;
    uint16_t spr;
    uint8_t layer;
    bool flash;
};

const int CIRCUS_DRAWS = 400;
// Vista del cuadro que se dibuja, ya interpolada entre el tick anterior y el actual.
bool circus_frame_view(const GameState &state, CircusView &v);
// Actores, efectos y monedas, ordenados por capa y orden. Devuelve cuantos.
int circus_actor_draws(const GameState &state, const CircusView &v, CircusDraw *out);
void circus_draw_sprite(SDL_Renderer *r, const Sprite *pages, const CircusDraw &d);
