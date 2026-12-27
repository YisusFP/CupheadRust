// Funhouse Frazzle: como se pone un sprite (espejos, giro y destello de golpe), las mezclas de sus materiales y el
// lienzo auxiliar para mascaras y reflejos.
#include "render_funhouse.h"
#include "render_anim.h"
#include <algorithm>
#include <cmath>

namespace funhouse
{
namespace
{
SDL_BlendMode compose(SDL_BlendFactor src, SDL_BlendFactor dst, SDL_BlendFactor src_a, SDL_BlendFactor dst_a)
{
    return SDL_ComposeCustomBlendMode(src, dst, SDL_BLENDOPERATION_ADD, src_a, dst_a, SDL_BLENDOPERATION_ADD);
}
} // namespace

const SpriteFrame &frame_at(const SpriteAnimDef *clips, const SpriteFrame *frames, int clip, float t)
{
    const SpriteAnimDef &a = clips[clip];
    const int n = int(std::max(0.f, t) * a.fps + 1e-3f);
    return frames[a.start + (a.loop ? n % a.count : std::min(n, a.count - 1))];
}

void draw_quad(SDL_Renderer *r, const Sprite *pages, const Quad &q, bool lit)
{
    const SpriteFrame &f = *q.f;
    SDL_Texture *tex = pages[f.page].tex;
    if (!tex)
        return;
    const float kx = std::fabs(q.sx) * q.scale * g_cam_zoom, ky = std::fabs(q.sy) * q.scale * g_cam_zoom;
    const float w = f.w * kx, h = f.h * ky;
    SDL_FPoint pivot = {-f.ox * kx, -f.oy * ky};
    int flip = SDL_FLIP_NONE;
    if (q.sx < 0)
    {
        pivot.x = w - pivot.x;
        flip |= SDL_FLIP_HORIZONTAL;
    }
    if (q.sy < 0)
    {
        pivot.y = h - pivot.y;
        flip |= SDL_FLIP_VERTICAL;
    }
    const SDL_FRect dst = {to_screen_fx(q.x) - pivot.x, to_screen_fy(q.y) - pivot.y, w, h};
    // girado puede asomar hasta donde llegue su esquina mas lejana
    const float reach = q.rot ? std::hypot(w, h) + std::hypot(pivot.x, pivot.y) : 0;
    if (dst.x - reach > 1280 || dst.y - reach > 720 || dst.x + w + reach < 0 || dst.y + h + reach < 0)
        return;
    const SDL_Rect src = {f.x, f.y, f.w, f.h};
    SDL_RenderCopyExF(r, tex, &src, &dst, -q.rot, &pivot, SDL_RendererFlip(flip));
    if (lit)
        draw_hit_flash(r, tex, src, dst, -q.rot, SDL_RendererFlip(flip), &pivot);
}

SDL_BlendMode screen_blend()
{
    static const SDL_BlendMode mode = compose(SDL_BLENDFACTOR_ONE, SDL_BLENDFACTOR_ONE_MINUS_SRC_COLOR,
                                              SDL_BLENDFACTOR_ZERO, SDL_BLENDFACTOR_ONE);
    return mode;
}

SDL_BlendMode premultiplied_blend()
{
    static const SDL_BlendMode mode = compose(SDL_BLENDFACTOR_ONE, SDL_BLENDFACTOR_ONE_MINUS_SRC_ALPHA,
                                              SDL_BLENDFACTOR_ONE, SDL_BLENDFACTOR_ONE_MINUS_SRC_ALPHA);
    return mode;
}

SDL_BlendMode alpha_multiply_blend()
{
    static const SDL_BlendMode mode = compose(SDL_BLENDFACTOR_ZERO, SDL_BLENDFACTOR_ONE,
                                              SDL_BLENDFACTOR_ZERO, SDL_BLENDFACTOR_SRC_ALPHA);
    return mode;
}

SDL_BlendMode alpha_erase_blend()
{
    static const SDL_BlendMode mode = compose(SDL_BLENDFACTOR_ZERO, SDL_BLENDFACTOR_ONE,
                                              SDL_BLENDFACTOR_ZERO, SDL_BLENDFACTOR_ONE_MINUS_SRC_ALPHA);
    return mode;
}

SDL_Texture *layer_target(SDL_Renderer *r)
{
    static SDL_Renderer *owner = nullptr;
    static SDL_Texture *tex = nullptr;
    if (owner != r)
    {
        tex = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_TARGET, 1280, 720);
        owner = r;
    }
    return tex;
}
} // namespace funhouse
