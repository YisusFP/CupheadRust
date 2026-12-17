#include "film_grain.h"
#include <stb_image.h>
#include <array>
#include <cstdint>
#include <cstdio>
#include <vector>

namespace
{
constexpr float FRAME_TIME = 0.025f;   // ChromaticAberrationFilmGrain.FRAME_TIME
constexpr int EARLY_LOOP_POINT = 102;  // earlyLoopPoint del prefab RenderCamera
constexpr int RING_SIZE = 4;

struct Grain
{
    std::vector<std::vector<uint8_t>> frames; // cada cuadro 512x256: [gray, add_c] precalculados
    int w = 0, h = 0;
    SDL_Texture *mul[RING_SIZE] = {};
    SDL_Texture *add[RING_SIZE] = {};
    int ring = 0;
    int cur = 0, uploaded = -1, loops = 10;
    float t = 0.0f;
    uint64_t last = 0;
    bool flip_x = false, flip_y = false;
    uint32_t rng = 2463534242u;
    bool tried = false;
    bool ready = false;
    std::array<uint32_t, 256> lut = {};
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
    const int next_ring = (g.ring + 1) & (RING_SIZE - 1);
    void *mp = nullptr, *ap = nullptr;
    int mpitch = 0, apitch = 0;
    if (SDL_LockTexture(g.mul[next_ring], nullptr, &mp, &mpitch) != 0)
        return;
    if (SDL_LockTexture(g.add[next_ring], nullptr, &ap, &apitch) != 0)
    {
        SDL_UnlockTexture(g.mul[next_ring]);
        return;
    }
    const uint8_t *src = g.frames[idx].data();
    const uint32_t *lut = g.lut.data();
    const int w = g.w;
    for (int y = 0; y < g.h; y++)
    {
        uint32_t *m = (uint32_t *)((uint8_t *)mp + y * mpitch);
        uint32_t *a = (uint32_t *)((uint8_t *)ap + y * apitch);
        const uint8_t *s = src + (size_t)y * w * 2;
        for (int x = 0; x < w; x++)
        {
            m[x] = lut[s[0]];
            a[x] = lut[s[1]];
            s += 2;
        }
    }
    SDL_UnlockTexture(g.add[next_ring]);
    SDL_UnlockTexture(g.mul[next_ring]);
    g.ring = next_ring;
    g.uploaded = idx;
}
} // namespace

bool film_grain_load(SDL_Renderer *r)
{
    if (g.ready)
        return true;
    g.tried = true;
    for (int i = 0; i < 256; i++)
        g.lut[i] = 0xFF000000u | ((uint32_t)i << 16) | ((uint32_t)i << 8) | (uint32_t)i;

    int src_w = 0, src_h = 0;
    for (int i = 0; i < 1000; i++)
    {
        char path[96];
        std::snprintf(path, sizeof(path), "assets/film_grain/%03d.png", i);
        int w = 0, h = 0, n = 0;
        uint8_t *px = stbi_load(path, &w, &h, &n, 2);
        if (!px)
            break;
        if (src_w == 0)
        {
            src_w = w;
            src_h = h;
            g.w = (w >= 2) ? (w / 2) : w;
            g.h = (h >= 2) ? (h / 2) : h;
        }
        if (w != src_w || h != src_h)
        {
            stbi_image_free(px);
            break;
        }
        std::vector<uint8_t> compact((size_t)g.w * g.h * 2);
        if (src_w >= 2 && src_h >= 2)
        {
            for (int y = 0; y < g.h; y++)
            {
                const uint8_t *r0 = px + (size_t)(y * 2) * src_w * 2;
                const uint8_t *r1 = r0 + (size_t)src_w * 2;
                uint8_t *dst = compact.data() + (size_t)y * g.w * 2;
                for (int x = 0; x < g.w; x++)
                {
                    const int i0 = x * 4;
                    const uint32_t gray = ((uint32_t)r0[i0] + r0[i0 + 2] + r1[i0] + r1[i0 + 2] + 2u) >> 2;
                    const uint32_t alpha = ((uint32_t)r0[i0 + 1] + r0[i0 + 3] + r1[i0 + 1] + r1[i0 + 3] + 2u) >> 2;
                    dst[0] = (uint8_t)gray;
                    dst[1] = (uint8_t)((gray * (255u - alpha) + 127u) / 255u);
                    dst += 2;
                }
            }
        }
        else
        {
            for (int k = 0; k < g.w * g.h; k++)
            {
                const uint32_t gray = px[k * 2];
                const uint32_t alpha = px[k * 2 + 1];
                compact[k * 2] = (uint8_t)gray;
                compact[k * 2 + 1] = (uint8_t)((gray * (255u - alpha) + 127u) / 255u);
            }
        }
        stbi_image_free(px);
        g.frames.push_back(std::move(compact));
    }
    if (g.frames.empty())
        return false;
    for (int i = 0; i < RING_SIZE; i++)
    {
        g.mul[i] = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, g.w, g.h);
        g.add[i] = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, g.w, g.h);
        if (!g.mul[i] || !g.add[i])
        {
            film_grain_free();
            return false;
        }
        SDL_SetTextureBlendMode(g.mul[i], SDL_BLENDMODE_MOD);
        SDL_SetTextureBlendMode(g.add[i], SDL_BLENDMODE_ADD);
        SDL_SetTextureScaleMode(g.mul[i], SDL_ScaleModeLinear);
        SDL_SetTextureScaleMode(g.add[i], SDL_ScaleModeLinear);
    }
    g.ring = 0;
    g.loops = 7 + (int)(next_rand() % 8u);
    g.last = SDL_GetPerformanceCounter();
    g.ready = true;
    new_flip();
    upload(0);
    return true;
}

void film_grain_draw(SDL_Renderer *r)
{
    if (!g.ready && !g.tried)
        film_grain_load(r);
    if (!g.ready)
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
    SDL_RenderCopyEx(r, g.mul[g.ring], nullptr, nullptr, 0.0, nullptr, (SDL_RendererFlip)flip);
    SDL_RenderCopyEx(r, g.add[g.ring], nullptr, nullptr, 0.0, nullptr, (SDL_RendererFlip)flip);
}

void film_grain_free()
{
    g.frames.clear();
    for (int i = 0; i < RING_SIZE; i++)
    {
        if (g.mul[i])
        {
            SDL_DestroyTexture(g.mul[i]);
            g.mul[i] = nullptr;
        }
        if (g.add[i])
        {
            SDL_DestroyTexture(g.add[i]);
            g.add[i] = nullptr;
        }
    }
    g.uploaded = -1;
    g.ready = false;
}
