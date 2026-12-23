#pragma once
// Piezas de Perilous Piers que comparten el decorado (render_harbour.cpp) y los actores (render_harbour_actors.cpp).
#include "harbour_atlas.h"
#include "render.h"

// Un sprite listo para dibujar, con su capa y orden de la escena.
struct HarbourDraw
{
    float x, y, sx, sy, rot; // pivote en mundo, escala y giro en grados
    int16_t order;
    uint16_t spr;
    uint8_t layer;
    bool flash;
};

const int HARBOUR_DRAWS = 400;
// Vista del cuadro que se dibuja, ya interpolada entre el tick anterior y el actual.
bool harbour_frame_view(const GameState &state, HarbourView &v);
// Actores, efectos y monedas, ordenados por capa y orden. Devuelve cuantos.
int harbour_actor_draws(const GameState &state, const HarbourView &v, HarbourDraw *out);
void harbour_draw_sprite(SDL_Renderer *r, const Sprite *pages, const HarbourDraw &d);
