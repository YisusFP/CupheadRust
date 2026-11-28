#include "film_grain.h"
#include <stb_image.h>
#include <cstdint>
#include <cstdio>
#include <vector>

namespace
{
constexpr float FRAME_TIME = 0.025f;   // ChromaticAberrationFilmGrain.FRAME_TIME
constexpr int EARLY_LOOP_POINT = 102;  // earlyLoopPoint del prefab RenderCamera

struct Grain
{
    std::vector<uint8_t *> frames;     // cada cuadro: gris + alfa (2 bytes por pixel)
    int w = 0, h = 0;
    SDL_Texture *mul = nullptr;        // grano.rgb
    SDL_Texture *add = nullptr;        // grano.rgb * (1 - grano.a)
    int cur = 0, uploaded = -1, loops = 10;
    float t = 0.0f;
    uint64_t last = 0;
    bool flip_x = false, flip_y = false;
    uint32_t rng = 2463534242u;
    bool tried = false;
};
Grain g;

uint32_t next_rand()
{
    g.rng ^= g.rng << 13;
    g.rng ^= g.rng >> 17;
    g.rng ^= g.rng << 5;
    return g.rng;
}

void new_flip()
{
    g.flip_x = (next_rand() & 1u) != 0;
    g.flip_y = (next_rand() & 1u) != 0;
}

void advance(float dt)
{
    g.t += dt;
    while (g.t > FRAME_TIME)
    {
        g.t -= FRAME_TIME;
        g.cur++;
        if (g.loops > 0)
        {
            if (g.cur >= EARLY_LOOP_POINT)
            {
                g.cur = 0;
                g.loops--;
                new_flip();
            }
        }
        else if (g.cur >= (int)g.frames.size())
        {
            g.cur = 0;
            g.loops = 7 + (int)(next_rand() % 8u);
            new_flip();
        }
    }
}

void upload(int idx)
{
    void *mp = nullptr, *ap = nullptr;
    int mpitch = 0, apitch = 0;
    if (SDL_LockTexture(g.mul, nullptr, &mp, &mpitch) != 0)
        return;
    if (SDL_LockTexture(g.add, nullptr, &ap, &apitch) != 0)
    {
        SDL_UnlockTexture(g.mul);
        return;
    }
    const uint8_t *src = g.frames[idx];
    for (int y = 0; y < g.h; y++)
    {
        uint32_t *m = (uint32_t *)((uint8_t *)mp + y * mpitch);
        uint32_t *a = (uint32_t *)((uint8_t *)ap + y * apitch);
        const uint8_t *s = src + (size_t)y * g.w * 2;
        for (int x = 0; x < g.w; x++)
        {
            const uint32_t gray = s[x * 2];
            const uint32_t c = (gray * (uint32_t)(255 - s[x * 2 + 1]) + 127u) / 255u;
            m[x] = 0xFF000000u | (gray << 16) | (gray << 8) | gray;
            a[x] = 0xFF000000u | (c << 16) | (c << 8) | c;
        }
    }
    SDL_UnlockTexture(g.add);
    SDL_UnlockTexture(g.mul);
    g.uploaded = idx;
}
} // namespace

bool film_grain_load(SDL_Renderer *r)
{
    if (g.mul)
        return true;
    g.tried = true;
    for (int i = 0; i < 1000; i++)
    {
        char path[96];
        std::snprintf(path, sizeof(path), "assets/film_grain/%03d.png", i);
        int w = 0, h = 0, n = 0;
        uint8_t *px = stbi_load(path, &w, &h, &n, 2);
        if (!px)
            break;
        if (g.w == 0)
        {
            g.w = w;
            g.h = h;
        }
        if (w != g.w || h != g.h)
        {
            stbi_image_free(px);
            break;
        }
        g.frames.push_back(px);
    }
    if (g.frames.empty())
        return false;
    g.mul = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, g.w, g.h);
    g.add = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, g.w, g.h);
    if (!g.mul || !g.add)
    {
        film_grain_free();
        return false;
    }
    SDL_SetTextureBlendMode(g.mul, SDL_BLENDMODE_MOD);
    SDL_SetTextureBlendMode(g.add, SDL_BLENDMODE_ADD);
    SDL_SetTextureScaleMode(g.mul, SDL_ScaleModeLinear);
    SDL_SetTextureScaleMode(g.add, SDL_ScaleModeLinear);
    g.loops = 7 + (int)(next_rand() % 8u);
    g.last = SDL_GetPerformanceCounter();
    new_flip();
    return true;
}

void film_grain_draw(SDL_Renderer *r)
{
    if (!g.mul && !g.tried)
        film_grain_load(r);
    if (!g.mul)
        return;
    const uint64_t now = SDL_GetPerformanceCounter();
    float dt = (float)((double)(now - g.last) / (double)SDL_GetPerformanceFrequency());
    g.last = now;
    if (dt > 0.25f)
        dt = 0.25f;
    advance(dt);
    if (g.uploaded != g.cur)
        upload(g.cur);
    const int flip = (g.flip_x ? SDL_FLIP_HORIZONTAL : 0) | (g.flip_y ? SDL_FLIP_VERTICAL : 0);
    SDL_RenderCopyEx(r, g.mul, nullptr, nullptr, 0.0, nullptr, (SDL_RendererFlip)flip);
    SDL_RenderCopyEx(r, g.add, nullptr, nullptr, 0.0, nullptr, (SDL_RendererFlip)flip);
}

void film_grain_free()
{
    for (uint8_t *f : g.frames)
        stbi_image_free(f);
    g.frames.clear();
    if (g.mul)
        SDL_DestroyTexture(g.mul);
    if (g.add)
        SDL_DestroyTexture(g.add);
    g.mul = g.add = nullptr;
    g.uploaded = -1;
}
