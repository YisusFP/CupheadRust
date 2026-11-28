#include "overworld.h"
#include <cmath>

namespace
{
constexpr SDL_Color WATER = {37, 92, 104, 255};
constexpr SDL_Color RIPPLE = {56, 119, 128, 255};
constexpr SDL_Color INK = {25, 59, 65, 255};
constexpr SDL_Color SHORE = {156, 171, 124, 255};
constexpr SDL_Color FIELD = {73, 116, 93, 255};
constexpr SDL_Color PATH = {197, 178, 124, 255};
constexpr SDL_Color CREAM = {239, 222, 169, 255};
constexpr SDL_Color COPPER = {214, 125, 72, 255};
constexpr SDL_Color GLASS = {83, 156, 156, 255};

void ellipse(SDL_Renderer *r, float x, float y, float rx, float ry, SDL_Color color)
{
    constexpr int POINTS = 48;
    SDL_Vertex vertices[POINTS + 1] = {{{x, y}, color, {}}};
    int triangles[POINTS * 3];
    for (int i = 0; i < POINTS; ++i)
    {
        const float a = 6.283185307f * i / POINTS;
        vertices[i + 1] = {{x + rx * std::cos(a), y + ry * std::sin(a)}, color, {}};
        triangles[i * 3] = 0;
        triangles[i * 3 + 1] = i + 1;
        triangles[i * 3 + 2] = (i + 1) % POINTS + 1;
    }
    SDL_RenderGeometry(r, nullptr, vertices, POINTS + 1, triangles, POINTS * 3);
}

void box(SDL_Renderer *r, float x, float y, float w, float h, SDL_Color color)
{
    SDL_SetRenderDrawColor(r, color.r, color.g, color.b, color.a);
    const SDL_FRect rect = {x, y, w, h};
    SDL_RenderFillRectF(r, &rect);
}

void draw_player(SDL_Renderer *r, const OverworldState &state)
{
    const float gait = state.moving ? std::sin(state.walk_distance * 0.1f) : 0.0f;
    const float x = state.x;
    const float y = state.y;
    const float head = y - 27.0f - std::abs(gait) * 4.0f;
    ellipse(r, x + 4, y, 22, 8, INK);
    ellipse(r, x - 9, y - 4 + gait * 4, 7, 8, CREAM);
    ellipse(r, x + 9, y - 4 - gait * 4, 7, 8, CREAM);
    ellipse(r, x, head, 22, 27, INK);
    ellipse(r, x, head, 18, 23, COPPER);
    ellipse(r, x + state.facing * 4, head - 5, 12, 10, INK);
    ellipse(r, x + state.facing * 5, head - 7, 9, 6, GLASS);
    ellipse(r, x + state.facing * 7, head - 8, 3, 2, CREAM);
    box(r, x - 2, head - 35, 4, 12, INK);
    ellipse(r, x, head - 36, 5, 5, CREAM);
}
}

void draw_overworld(SDL_Renderer *r, const OverworldState &state)
{
    SDL_SetRenderDrawColor(r, WATER.r, WATER.g, WATER.b, WATER.a);
    SDL_RenderClear(r);
    for (int row = 0; row < 16; ++row)
        for (int col = 0; col < 10; ++col)
            box(r, 23.0f + col * 143.0f + (row % 2) * 68.0f, 28.0f + row * 46.0f,
                36.0f + ((row + col) % 4) * 10.0f, 2.0f, RIPPLE);

    ellipse(r, 640, 382, 544, 295, INK);
    ellipse(r, 640, 376, 533, 284, RIPPLE);
    ellipse(r, 640, 374, 518, 274, SHORE);
    ellipse(r, 640, 374, 495, 258, FIELD);
    ellipse(r, 640, 386, 382, 169, PATH);
    ellipse(r, 640, 386, 334, 128, FIELD);

    // These are ground markings. Only the coastline limits walking.
    ellipse(r, 640, 338, 109, 64, INK);
    ellipse(r, 640, 338, 101, 58, CREAM);
    ellipse(r, 640, 338, 84, 45, GLASS);
    ellipse(r, 640, 338, 48, 24, INK);
    ellipse(r, 640, 338, 39, 17, overworld_at_level_entry(&state) ? COPPER : GLASS);
    box(r, 638, 276, 4, 124, CREAM);
    box(r, 536, 336, 208, 4, CREAM);
    for (int i = 0; i < 7; ++i)
    {
        const float y = 280.0f + i * 30.0f;
        ellipse(r, 235 + (i % 2) * 18, y, 12, 6, SHORE);
        ellipse(r, 1045 - (i % 2) * 18, y, 12, 6, SHORE);
    }

    draw_player(r, state);
}
