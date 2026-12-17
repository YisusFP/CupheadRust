#pragma once
#include <SDL.h>
#include "ffi_core.h"

struct GreyboxScene
{
    void (*init)(GameState *, uint32_t);
    void (*draw)(SDL_Renderer *, const GameState &, bool);
    void (*update_title)(SDL_Window *, const GameState &, bool);
    bool show_hitboxes;
    bool stop_on_result;
};

int run_greybox(SDL_Window *window, SDL_Renderer *renderer, const GreyboxScene &scene);
