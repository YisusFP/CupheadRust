#pragma once
#include <SDL.h>

// Grano de pelicula del original (ChromaticAberrationFilmGrain): 127 cuadros de 1024x512 en assets/film_grain/.
// Formula del shader original: salida = grano.rgb * (imagen + (1 - grano.a)).
bool film_grain_load(SDL_Renderer *r);
void film_grain_draw(SDL_Renderer *r);
void film_grain_free();
