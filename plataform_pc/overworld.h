#pragma once
#include <SDL.h>
#include <cstdint>

struct OverworldState
{
    float x, y;
    float facing;
    float walk_distance;
    uint32_t moving;
};
static_assert(sizeof(OverworldState) == 20, "Overworld ABI mismatch");

extern "C"
{
    void overworld_init(OverworldState *state);
    bool overworld_at_level_entry(const OverworldState *state);
    void overworld_step(OverworldState *state, int8_t x_input, int8_t y_input, float dt);
}

void draw_overworld(SDL_Renderer *renderer, const OverworldState &state);
