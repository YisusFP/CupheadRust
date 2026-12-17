#pragma once
// Fondo (capa Background) y primer plano (capa Foreground) de Hilda Berg. Ver render_blimp_bg.cpp.
#include "render.h"

void draw_blimp_background(SDL_Renderer *r, const Sprite *pages, const BlimpView &v, float now);
void draw_blimp_foreground(SDL_Renderer *r, const Sprite *pages, const BlimpView &v, float now);
