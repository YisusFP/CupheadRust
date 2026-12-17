#pragma once
#include <SDL.h>
#include "assets.h"
#include "bitmap_fonts_data.h"

struct BitmapFontBank
{
    Sprite tex[BMF_COUNT];
};

bool bmf_load(SDL_Renderer *r, BitmapFontBank &bank, BitmapFontId id);
void bmf_free_all(BitmapFontBank &bank);

float bmf_measure_line(BitmapFontId id, const char *line_start, const char *line_end, float scale);
void bmf_draw_text(SDL_Renderer *r, const BitmapFontBank &bank, BitmapFontId id,
                   const char *text, float x, float y, float target_size,
                   SDL_Color col, bool centered = true, float line_spacing = 1.05f);
void bmf_draw_text_wrapped(SDL_Renderer *r, const BitmapFontBank &bank, BitmapFontId id,
                           const char *text, float x, float y, float target_size, float max_width,
                           SDL_Color col, bool centered = true, float line_spacing = 1.05f);
void bmf_draw_text_right(SDL_Renderer *r, const BitmapFontBank &bank, BitmapFontId id,
                         const char *text, float right_x, float y, float target_size,
                         SDL_Color col);
