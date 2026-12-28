#pragma once
#include <SDL.h>
#include <algorithm>
#include <vector>
#include "worldmap_atlas.h"

struct MapDepthRegion
{
    SDL_Rect map_rect;
    float left_depth;
    float right_depth;

    float depth_at(float map_x) const
    {
        const float x = std::max(0.0f, std::min(1.0f, (map_x - map_rect.x) / map_rect.w));
        return left_depth + (right_depth - left_depth) * x;
    }
};

// Coordinates in the stitched top tiles. Depth follows the base of the posts.
// (Bridge 2, Bridge 3 y Stairs 1..5 ya no se recortan del top tile; se dibujan dinamicamente al desbloquearse.)
static const MapDepthRegion MAP_BRIDGE_DEPTH[] = {
    {{1405,  990, 383, 181},    0,    0}, // West bridge, planks (player walks over them)
    {{1406,  990, 125,  57}, 1043, 1043}, // West bridge, far left
    {{1678,  990, 108,  60}, 1046, 1046}, // West bridge, far right
    {{1405, 1106, 383,  65}, 1165, 1165}, // West bridge, near rail
    {{2516,  330, 357, 183},    0,    0}, // North plateau lip (above the secret arch; raised when inside arch)
};

// The base tiles already contain this terrain. The top patch also contains baked
// copies of the two sprites rendered separately on the north plateau (they end near
// y=330). Only that upper part is skipped; the plateau edge and the arch below it
// stay in the foreground so the player walks behind them (secret under the bridge).
static const SDL_Rect MAP_NORTH_PLATEAU_PATCH = {2516, 168, 357, 162};

// Lower part of the plateau patch: the grass lip over the "secret" arch. It is sorted by
// depth so the player walks over the plateau top but behind the lip when he is in the arch.
static const SDL_Rect MAP_NORTH_PLATEAU_LIP = {2516, 330, 357, 183};

static SDL_Rect map_tile_rect(int tile)
{
#ifdef __PSP__
    static const int X0[3] = {0, 1366, 2731};
    static const int W[3]  = {1366, 1365, 1365};
    return {X0[tile % 3], (tile / 3) * MAP_TILE_H, W[tile % 3], MAP_TILE_H};
#else
    return {(tile % 2) * MAP_TILE_W, (tile / 2) * MAP_TILE_H, MAP_TILE_W, MAP_TILE_H};
#endif
}

static void subtract_map_rect(std::vector<SDL_Rect> &pieces, const SDL_Rect &cut)
{
    std::vector<SDL_Rect> remainder;
    for (const SDL_Rect &piece : pieces)
    {
        SDL_Rect overlap;
        if (!SDL_IntersectRect(&piece, &cut, &overlap))
        {
            remainder.push_back(piece);
            continue;
        }

        const int right = overlap.x + overlap.w;
        const int bottom = overlap.y + overlap.h;
        const SDL_Rect sides[] = {
            {piece.x, piece.y, piece.w, overlap.y - piece.y},
            {piece.x, bottom, piece.w, piece.y + piece.h - bottom},
            {piece.x, overlap.y, overlap.x - piece.x, overlap.h},
            {right, overlap.y, piece.x + piece.w - right, overlap.h},
        };
        for (const SDL_Rect &side : sides)
            if (!SDL_RectEmpty(&side))
                remainder.push_back(side);
    }
    pieces.swap(remainder);
}
