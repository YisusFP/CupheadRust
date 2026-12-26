#pragma once
#include "render.h"
#include "render_anim.h"
#include <algorithm>
#include <cmath>

namespace isle2
{
inline void begin(SDL_Renderer *r, const GameState &s)
{
    g_cam_x = s.cam_x + s.shake_x;
    g_cam_y = s.shake_y;
    g_cam_zoom = 1.f;
    SDL_SetRenderDrawColor(r, 48, 54, 75, 255);
    SDL_RenderClear(r);
}

struct Art
{
    SDL_Renderer *r;
    const Sprite *pages;
    const SpriteAnimDef *clips;
    const SpriteFrame *frames;
    float clock;
    bool hit_tint=false; // el destello azulado de HitFlash (draw_hit_flash) en vez del aditivo
    SDL_Color tint={125,208,255,160}; // su color (`HitFlash.damageColor`)
    // Solo en PSP: los trozos de cada cuadro, si el atlas viene cortado.
    const SpritePart *parts=nullptr;
    const uint16_t *first=nullptr;

    const SpriteFrame &frame(int id, float time, bool repeat) const
    {
        const auto &a = clips[id];
        int n = int(std::max(0.f, time) * a.fps);
        return frames[a.start + (repeat || a.loop ? n % a.count : std::min(n, int(a.count)-1))];
    }

    void draw(const SpriteFrame &f, float x, float y, float w, float h, bool flip,
              float angle, bool flash, float cx, float cy) const
    {
        copy(f, {to_screen_fx(x), to_screen_fy(y), w*g_cam_zoom, h*g_cam_zoom},
             flip ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE, angle, flash, {cx*g_cam_zoom, cy*g_cam_zoom});
    }

    // El cuadro entero en `dst` (pantalla).
    void copy(const SpriteFrame &f, SDL_FRect dst, SDL_RendererFlip mode, float angle=0,
              bool flash=false, SDL_FPoint pivot={0,0}) const
    {
        if (!first)
        {
            piece(pages[f.page].tex, {f.x, f.y, f.w, f.h}, dst, mode, angle, flash, pivot);
            return;
        }
        if (!angle && (dst.x>=1280 || dst.y>=720 || dst.x+dst.w<=0 || dst.y+dst.h<=0)) return;
        const float sx=dst.w/f.w, sy=dst.h/f.h;
        for (const SpritePart *p=parts+first[&f-frames];; ++p)
        {
            if (p->w)
            {
                const int left=mode & SDL_FLIP_HORIZONTAL ? f.w-p->dx-p->w : p->dx;
                const int top=mode & SDL_FLIP_VERTICAL ? f.h-p->dy-p->h : p->dy;
                // El borde de un trozo y el del vecino salen de la misma cuenta: ni raya vacia ni fila repetida.
                const float x=dst.x+left*sx, y=dst.y+top*sy;
                piece(pages[p->page].tex, {p->x, p->y, p->w, p->h},
                      {x, y, dst.x+(left+p->w)*sx-x, dst.y+(top+p->h)*sy-y},
                      mode, angle, flash, {pivot.x-left*sx, pivot.y-top*sy});
            }
            if (!p->more) return;
        }
    }

    void piece(SDL_Texture *tex, SDL_Rect src, SDL_FRect dst, SDL_RendererFlip mode, float angle,
               bool flash, SDL_FPoint pivot) const
    {
        if (!tex) return;
        SDL_RenderCopyExF(r, tex, &src, &dst, angle, &pivot, mode);
        if (flash && hit_tint)
            draw_hit_flash(r, tex, src, dst, angle, mode, &pivot, tint);
        else if (flash)
        {
            // Frequent hits should leave the sprite's ink and colours readable.
            Uint8 alpha=255;
            SDL_GetTextureAlphaMod(tex,&alpha);
            SDL_SetTextureAlphaMod(tex,Uint8(alpha*.45f));
            SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_ADD);
            SDL_RenderCopyExF(r, tex, &src, &dst, angle, &pivot, mode);
            SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
            SDL_SetTextureAlphaMod(tex,alpha);
        }
    }

    // Unity pivots, including off-centre children of a multi-sprite actor.
    void at(int id, float x, float y, float sx=1, float t=-1, bool flash=false,
            float angle=0, float sy=0) const
    {
        auto &f = frame(id, t<0 ? clock : t, t<0);
        if (!sy) sy = std::abs(sx);
        float w = f.w*std::abs(sx), h = f.h*sy;
        float dx = f.ox*sx - (sx<0 ? w : 0), dy = f.oy*sy;
        draw(f, x+dx, y-dy, w, h, sx<0, angle, flash, -dx, -dy);
    }

    void glow(int id, float x, float y, float alpha, float angle=0) const
    {
        auto tex=pages[frame(id,clock,true).page].tex;
        if (!tex) return;
        SDL_SetTextureAlphaMod(tex,Uint8(255.f*std::max(0.f,std::min(1.f,alpha))));
        at(id,x,y,1,-1,false,angle);
        SDL_SetTextureAlphaMod(tex,255);
    }

    // SpriteRenderer.color gris: 1 = normal.
    void tinted(int id, float x, float y, float level, float sx=1, float angle=0) const
    {
        auto tex=pages[frame(id,clock,true).page].tex;
        if (!tex) return;
        const Uint8 c=Uint8(255.f*std::max(0.f,std::min(1.f,level)));
        SDL_SetTextureColorMod(tex,c,c,c);
        at(id,x,y,sx,-1,false,angle);
        SDL_SetTextureColorMod(tex,255,255,255);
    }

    // Pieces without a transform in the FFI are anchored to their collision centre.
    void center(int id, float x, float y, float w=0, float h=0, bool flip=false,
                bool flash=false, float angle=0, float t=-1) const
    {
        auto &f = frame(id, t<0 ? clock : t, t<0);
        if (!w && !h) w = float(f.w);
        if (!w) w = h*f.w/f.h;
        if (!h) h = w*f.h/f.w;
        draw(f, x-w/2, y+h/2, w, h, flip, angle, flash, w/2, h/2);
    }
};

inline void ground(SDL_Renderer *r, const GameState &s, const Assets &a)
{
    draw_player_shadow(r, s, a.cuphead);
    draw_vfx(r, s, a, true);
    draw_player(r, s, a.cuphead);
    draw_bullets(r, s, a.cuphead);
    draw_vfx(r, s, a, false);
}
}
