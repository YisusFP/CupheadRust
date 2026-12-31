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

// Quien tenga letras ya dibujadas a su tamano las pone aqui mientras dibuja (la tienda en PSP). `glyph`: indice en
// BMF_DEFS[id].glyphs; `x`: la pluma; `baseline`: la linea base. Devuelve false si no tiene ese tamano y se usa la hoja comun.
typedef bool (*BmfGlyphHook)(SDL_Renderer *r, BitmapFontId id, float target_size, int glyph, float x, float baseline, SDL_Color col);
extern BmfGlyphHook g_bmf_glyph_hook;

float bmf_measure_line(BitmapFontId id, const char *line_start, const char *line_end, float scale);
// Tamano con el que la linea mas ancha de `text` cabe en max_width. Nunca crece.
float bmf_fit(BitmapFontId id, const char *text, float target_size, float max_width);
// Renglones que usara bmf_draw_text_wrapped.
int bmf_wrapped_lines(BitmapFontId id, const char *text, float target_size, float max_width);
// El ancho mas angosto que no agrega renglones: evita que quede una palabra sola al final.
float bmf_balanced_width(BitmapFontId id, const char *text, float target_size, float max_width);
// Escala con la que las mayusculas miden `cap` pixeles, y texto apoyado en su linea base con esa altura.
float bmf_cap_scale(BitmapFontId id, float cap);
void bmf_draw_baseline(SDL_Renderer *r, const BitmapFontBank &bank, BitmapFontId id, const char *text,
                       float x, float baseline, float cap, SDL_Color col);
void bmf_draw_text(SDL_Renderer *r, const BitmapFontBank &bank, BitmapFontId id,
                   const char *text, float x, float y, float target_size,
                   SDL_Color col, bool centered = true, float line_spacing = 1.05f);
void bmf_draw_text_wrapped(SDL_Renderer *r, const BitmapFontBank &bank, BitmapFontId id,
                           const char *text, float x, float y, float target_size, float max_width,
                           SDL_Color col, bool centered = true, float line_spacing = 1.05f);
void bmf_draw_text_right(SDL_Renderer *r, const BitmapFontBank &bank, BitmapFontId id,
                         const char *text, float right_x, float y, float target_size,
                         SDL_Color col);
