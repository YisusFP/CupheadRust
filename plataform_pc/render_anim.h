#pragma once
#include <SDL.h>
#include "atlas_types.h"
#include "render.h"

inline int ping_pong_frame(int step, int count)
{
    if (count <= 1)
        return 0;
    int cycle = (count - 1) * 2;
    int pos = step % cycle;
    return (pos < count) ? pos : (cycle - pos);
}

inline int pick_anim_frame(const SpriteAnimDef &anim, float time, bool ping_pong)
{
    int step = (time > 0.0f) ? (int)(time * anim.fps) : 0;
    if (!anim.loop)
        return (step < anim.count) ? step : (anim.count - 1);
    if (ping_pong)
        return ping_pong_frame(step, anim.count);
    return step % anim.count;
}

inline void draw_sprite_frame(SDL_Renderer *r, const Sprite *pages, const SpriteFrame &f,
                              float base_x, float base_y, bool flip_x, bool hit_flash, Uint8 alpha = 255)
{
    SDL_Texture *tex = pages[f.page].tex;
    if (!tex)
        return;
    SDL_Rect src = {f.x, f.y, f.w, f.h};
    float draw_x = flip_x ? (base_x - (float)f.ox - (float)f.w) : (base_x + (float)f.ox);
    SDL_FRect dst = {draw_x, base_y + (float)f.oy, (float)f.w, (float)f.h};
    SDL_RendererFlip flip = flip_x ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE;
    if (alpha != 255)
        SDL_SetTextureAlphaMod(tex, alpha);
    SDL_RenderCopyExF(r, tex, &src, &dst, 0.0, nullptr, flip);

    if (hit_flash)
    {
        SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_ADD);
        SDL_RenderCopyExF(r, tex, &src, &dst, 0.0, nullptr, flip);
        SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
    }
    if (alpha != 255)
        SDL_SetTextureAlphaMod(tex, 255);
}
