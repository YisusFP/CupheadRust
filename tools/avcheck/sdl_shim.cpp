// SDL falso para el verificador A/V: implementa solo lo que usan render_blimp*.cpp y guarda cada
// SDL_RenderCopy(Ex)F en una lista (atlas, pagina, rect de origen, destino, pivote, angulo, flip). Los
// destellos de HitFlash (segunda copia en SDL_BLENDMODE_ADD) no cuentan (Unity no los registra como otro
// SpriteRenderer); lo dibujado con alfa 0 si (en Unity el renderer sigue encendido con m_Color.a = 0).
#include <SDL.h>
#include "av.h"

struct SDL_Texture
{
    int atlas, page;
    Uint8 alpha, r, g, b;
    SDL_BlendMode blend;
};

struct SDL_Renderer
{
    int dummy;
};

// render.cpp no se compila: la camara vive aqui.
float g_cam_x = 0.0f;
float g_cam_y = 0.0f;
float g_cam_zoom = 1.0f;

namespace
{
std::vector<AvDraw> g_draws;
bool g_bg = false;
SDL_Texture g_tex[2][64];

void record(SDL_Texture *t, const SDL_Rect *src, const SDL_FRect *dst, double angle, const SDL_FPoint *c,
            SDL_RendererFlip flip)
{
    if (!t || !src || !dst || t->blend == SDL_BLENDMODE_ADD)
        return;
    AvDraw d;
    d.atlas = t->atlas;
    d.page = t->page;
    d.sx = src->x;
    d.sy = src->y;
    d.sw = src->w;
    d.sh = src->h;
    d.dx = dst->x;
    d.dy = dst->y;
    d.dw = dst->w;
    d.dh = dst->h;
    d.has_pivot = c != nullptr;
    d.px = c ? c->x : dst->w * 0.5f;
    d.py = c ? c->y : dst->h * 0.5f;
    d.angle = angle;
    d.flip_h = (flip & SDL_FLIP_HORIZONTAL) != 0;
    d.flip_v = (flip & SDL_FLIP_VERTICAL) != 0;
    d.bg = g_bg;
    g_draws.push_back(d);
}
}

void av_shim_begin()
{
    g_draws.clear();
}

const std::vector<AvDraw> &av_shim_draws()
{
    return g_draws;
}

void av_shim_set_bg(bool bg)
{
    g_bg = bg;
}

SDL_Texture *av_shim_texture(int atlas, int page)
{
    SDL_Texture &t = g_tex[atlas][page];
    t = {atlas, page, 255, 255, 255, 255, SDL_BLENDMODE_BLEND};
    return &t;
}

extern "C"
{
int SDLCALL SDL_RenderCopyExF(SDL_Renderer *, SDL_Texture *t, const SDL_Rect *src, const SDL_FRect *dst,
                              const double angle, const SDL_FPoint *center, const SDL_RendererFlip flip)
{
    record(t, src, dst, angle, center, flip);
    return 0;
}

int SDLCALL SDL_RenderCopyF(SDL_Renderer *, SDL_Texture *t, const SDL_Rect *src, const SDL_FRect *dst)
{
    record(t, src, dst, 0.0, nullptr, SDL_FLIP_NONE);
    return 0;
}

int SDLCALL SDL_SetTextureAlphaMod(SDL_Texture *t, Uint8 a)
{
    if (t)
        t->alpha = a;
    return 0;
}

int SDLCALL SDL_GetTextureAlphaMod(SDL_Texture *t, Uint8 *a)
{
    if (t && a)
        *a = t->alpha;
    return 0;
}

int SDLCALL SDL_SetTextureColorMod(SDL_Texture *t, Uint8 r, Uint8 g, Uint8 b)
{
    if (t)
    {
        t->r = r;
        t->g = g;
        t->b = b;
    }
    return 0;
}

int SDLCALL SDL_GetTextureColorMod(SDL_Texture *t, Uint8 *r, Uint8 *g, Uint8 *b)
{
    if (t)
    {
        if (r)
            *r = t->r;
        if (g)
            *g = t->g;
        if (b)
            *b = t->b;
    }
    return 0;
}

int SDLCALL SDL_SetTextureBlendMode(SDL_Texture *t, SDL_BlendMode m)
{
    if (t)
        t->blend = m;
    return 0;
}

int SDLCALL SDL_GetTextureBlendMode(SDL_Texture *t, SDL_BlendMode *m)
{
    if (t && m)
        *m = t->blend;
    return 0;
}

int SDLCALL SDL_SetRenderDrawColor(SDL_Renderer *, Uint8, Uint8, Uint8, Uint8) { return 0; }
int SDLCALL SDL_SetRenderDrawBlendMode(SDL_Renderer *, SDL_BlendMode) { return 0; }
int SDLCALL SDL_RenderClear(SDL_Renderer *) { return 0; }
int SDLCALL SDL_RenderFillRectF(SDL_Renderer *, const SDL_FRect *) { return 0; }
}
