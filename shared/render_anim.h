#pragma once
#include <SDL.h>
#include "atlas_types.h"
#include "hit_screen.h"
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

inline void draw_rotated_sprite_frame(SDL_Renderer *r, const Sprite *pages, const SpriteFrame &f,
                                      float x, float y, double angle, bool flip_y = false, float scale = 1.0f,
                                      bool flip_x = false)
{
    SDL_Texture *tex = pages[f.page].tex;
    if (!tex)
        return;
    const float z = g_cam_zoom * scale;
    const SDL_Rect src = {f.x, f.y, f.w, f.h};
    const SDL_FPoint pivot = {(flip_x ? (float)(f.w + f.ox) : (float)-f.ox) * z,
                              (flip_y ? (float)(f.h + f.oy) : (float)-f.oy) * z};
    const int flip = (flip_x ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE) | (flip_y ? SDL_FLIP_VERTICAL : SDL_FLIP_NONE);
    const SDL_FRect dst = {x - pivot.x, y - pivot.y, (float)f.w * z, (float)f.h * z};
    SDL_RenderCopyExF(r, tex, &src, &dst, angle, &pivot, (SDL_RendererFlip)flip);
}

inline void draw_hit_flash(SDL_Renderer *r, SDL_Texture *tex, const SDL_Rect &src,
                           const SDL_FRect &dst, double angle, SDL_RendererFlip flip,
                           const SDL_FPoint *pivot = nullptr, SDL_Color tint = {125, 208, 255, 160})
{
    SDL_BlendMode blend;
    Uint8 alpha;
    SDL_GetTextureBlendMode(tex, &blend);
    SDL_GetTextureAlphaMod(tex, &alpha);
    Uint8 red, green, blue;
    SDL_GetTextureColorMod(tex, &red, &green, &blue);
    SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_ADD);
    // Keep the warm channels from clipping before the flash is visible.
    SDL_SetTextureColorMod(tex, (Uint8)(red * tint.r / 255), (Uint8)(green * tint.g / 255), (Uint8)(blue * tint.b / 255));
    SDL_SetTextureAlphaMod(tex, (Uint8)(alpha * tint.a / 255));
    SDL_RenderCopyExF(r, tex, &src, &dst, angle, pivot, flip);
    SDL_SetTextureAlphaMod(tex, alpha);
    SDL_SetTextureColorMod(tex, red, green, blue);
    SDL_SetTextureBlendMode(tex, blend);
}

inline void draw_sprite_frame(SDL_Renderer *r, const Sprite *pages, const SpriteFrame &f,
                              float base_x, float base_y, bool flip_x, bool hit_flash, Uint8 alpha = 255,
                              int screen = 0) // `screen`: el golpe va en modo pantalla a ese % (hit_screen.h)
{
    SDL_Texture *tex = pages[f.page].tex;
    if (!tex)
        return;
    const float z = g_cam_zoom;
    SDL_Rect src = {f.x, f.y, f.w, f.h};
    float fw = (float)f.w * z;
    float fh = (float)f.h * z;
    float fox = (float)f.ox * z;
    float foy = (float)f.oy * z;
    float draw_x = flip_x ? (base_x - fox - fw) : (base_x + fox);
    SDL_FRect dst = {draw_x, base_y + foy, fw, fh};
    SDL_RendererFlip flip = flip_x ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE;
    if (alpha != 255)
        SDL_SetTextureAlphaMod(tex, alpha);
    SDL_RenderCopyExF(r, tex, &src, &dst, 0.0, nullptr, flip);

    if (hit_flash && screen)
        draw_hit_screen(r, tex, src, dst, 0.0, flip, nullptr, screen);
    else if (hit_flash)
        draw_hit_flash(r, tex, src, dst, 0.0, flip);
    if (alpha != 255)
        SDL_SetTextureAlphaMod(tex, 255);
}
