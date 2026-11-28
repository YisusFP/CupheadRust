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
static const MapDepthRegion MAP_BRIDGE_DEPTH[] = {
    {{1406,  990, 125,  57}, 1043, 1043}, // West bridge, far left
    {{1678,  990, 108,  60}, 1046, 1046}, // West bridge, far right
    {{1405, 1106, 383,  65}, 1165, 1165}, // West bridge, near rail
    {{2245,  847,  66,  54},  895,  895}, // Middle bridge, far left
    {{2366,  846,  96,  65},  896,  896}, // Middle bridge, far right
    {{2242,  968,  44,  59}, 1022, 1022}, // Middle bridge, near left
    {{2426,  974,  42,  51}, 1020, 1020}, // Middle bridge, near right
    {{2874,  359,  34,  59},  413,  413}, // North bridge, near left
    {{3050,  361,  34,  60},  416,  416}, // North bridge, near right
    {{2516,  330, 357, 183},  452,  452}, // North plateau lip (above the secret arch)
    {{2872,  255,  32,  52},  306,  306}, // North bridge, far left post
    {{3050,  257,  32,  52},  308,  308}, // North bridge, far right post
    {{2878,  308, 200,  51},  300,  300}, // North bridge, planks (player walks over them)
    {{2908,  359, 142,  58},  300,  300}, // North bridge, planks below the near posts
    {{2678, 1313,  68,  84}, 1350, 1350}, // Diagonal bridge, far northeast
    {{2570, 1423,  75,  77}, 1483, 1483}, // Diagonal bridge, far southwest
    {{2678, 1397, 156, 184}, 1588, 1434}, // Diagonal bridge, near rail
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
    return {(tile % 2) * MAP_TILE_W, (tile / 2) * MAP_TILE_H, MAP_TILE_W, MAP_TILE_H};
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
