#pragma once
#include "render.h"
#include "blend_fx.h"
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

// Lo que le queda a la vuelta en curso de `HitFlash.flash_cr` (`boss::flash_again` del core encadena dos).
inline float flash_turn(float left) { return left > .13f ? left - 8 / 60.f : left; }

struct Art
{
    SDL_Renderer *r;
    const Sprite *pages;
    const SpriteAnimDef *clips;
    const SpriteFrame *frames;
    float clock;
    bool hit_tint=false; // el destello azulado de HitFlash (draw_hit_flash) en vez del aditivo
    SDL_Color tint={125,208,255,160}; // su color (`HitFlash.damageColor`)
    float wash=0; // PC: `_Amount` del material del que destella (`mat_boss_screen_NN`); 0 = `draw_hit_flash`
    static constexpr float WASH_OVERLAY=-1, WASH_TINT=-2; // `mat_boss_overlay_100` y el material corriente (solo tine)
    bool overlay=false; // PC: `mat_overlay_blend` contra lo que hay detras
    // Solo en PSP: los trozos de cada cuadro, si el atlas viene cortado.
    const SpritePart *parts=nullptr;
    const uint16_t *first=nullptr;
    int lap=0; // Lo que cada trozo pisa del vecino: al girar, los bordes redondeados dejarian algun pixel sin pintar entre los dos.

    // El mismo pincel con el material de otro renderer.
    Art washed(float amount) const { Art b=*this; b.wash=amount; return b; }
    Art overlaid() const { Art b=*this; b.overlay=true; return b; }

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
                const float x=dst.x+(left-lap)*sx, y=dst.y+(top-lap)*sy;
                piece(pages[p->page].tex, {p->x-lap, p->y-lap, p->w+2*lap, p->h+2*lap},
                      {x, y, dst.x+(left+p->w+lap)*sx-x, dst.y+(top+p->h+lap)*sy-y},
                      mode, angle, flash, {pivot.x-(left-lap)*sx, pivot.y-(top-lap)*sy});
            }
            if (!p->more) return;
        }
    }

    void piece(SDL_Texture *tex, SDL_Rect src, SDL_FRect dst, SDL_RendererFlip mode, float angle,
               bool flash, SDL_FPoint pivot) const
    {
        if (!tex) return;
        if (flash && wash == WASH_TINT)
        {
            SDL_SetTextureColorMod(tex, tint.r, tint.g, tint.b);
            SDL_RenderCopyExF(r, tex, &src, &dst, angle, &pivot, mode);
            SDL_SetTextureColorMod(tex, 255, 255, 255);
            return;
        }
#ifndef __PSP__
        if (overlay && blend_fx::ready(r, src)) return blend_fx::overlay(r, tex, src, dst, angle, &pivot, mode);
        if (flash && wash > 0 && blend_fx::ready(r, src))
            return blend_fx::hit_wash(r, tex, src, dst, angle, &pivot, mode, tint, wash);
        if (flash && wash == WASH_OVERLAY && blend_fx::ready(r, src))
            return blend_fx::hit_overlay(r, tex, src, dst, angle, &pivot, mode, tint);
#endif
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

    // Un trozo de tira que se repite: como `at`, sin la columna de cada orilla, que el filtro mezcla con el vacio de al
    // lado y dejaba una raya vertical en cada union. Los trozos van a `strip_step`, borde con borde. Solo PC.
    void strip(int id, float x, float y, float sx, float sy, float t) const
    {
        SpriteFrame f = frame(id, t, true);
        const int cols = strip_cols(id);
        const float k = std::abs(sx), left = (sx < 0 ? -f.ox-cols-1 : f.ox+1)*k;
        ++f.x, f.w = int16_t(cols);
        draw(f, x+left, y-f.oy*sy, cols*k, f.h*sy, sx<0, 0, false, 0, 0);
    }
    // El cuadro mas angosto manda: algunas olas miden un pixel mas en unos cuadros que en otros.
    int strip_cols(int id) const
    {
        int cols = frames[clips[id].start].w;
        for (int i = 1; i < clips[id].count; ++i) cols = std::min<int>(cols, frames[clips[id].start+i].w);
        return cols-2;
    }
    float strip_step(int id, float scale) const { return strip_cols(id)*scale; }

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
