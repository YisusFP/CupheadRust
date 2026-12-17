#pragma once
#include <SDL.h>
#include "ffi_core.h"

void draw_debug_overlay(SDL_Renderer *r, const GameState &state);
int run_devil_greybox(SDL_Window *window, SDL_Renderer *renderer);
