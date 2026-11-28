#pragma once
#include "assets.h"

int measure_text(const char *text, int font_start);
void draw_text(SDL_Renderer *renderer, const Sprite *pages, const char *text, int font_start,
               float x, float baseline, float scale, SDL_Color color, bool centered = false);
