#include "slime_rays.h"
#include "slime_bg_atlas.h"
#include <stb_image.h>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>

namespace
{
constexpr int DOWN = 4;                 // las mascaras se calculan a 1/4 de resolucion
constexpr float SPEED = 0.03f;          // LightRay.speed de la escena
constexpr float TEX_RATIO = 2.3232484f; // LightRay.cs: textureWidth = 2.3232484 / (ancho / alto)

struct Ray
{
    int anim = 0;             // LIGHT_RAY_MASK_*
    float alpha = 1.0f;       // color.a del SpriteRenderer en la escena
    float offset = 0.0f;      // randomOffset: t inicial = 4 * offset / speed
    int w = 0, h = 0;         // tamano del mapa reducido
    float tex_w = 1.0f;       // textureWidth del shader
    std::vector<uint8_t> mask;
    // Precalculado en load_all (constante por rayo): fila V de las texturas del shader, tramo [x0, x1)
    // de la mascara distinto de 0 en cada fila y coordenada U base de cada columna.
    std::vector<int> row_v;
    std::vector<int> span0, span1;
    std::vector<float> u_col;
    SDL_Texture *tex = nullptr;
    int step = -1;
};

// Parametros de muestreo bilinear de una columna (los mismos calculos que hacia sample() por pixel).
struct ColSample
{
    int x0, x1;
    float t;
};

Ray g_rays[6];
std::vector<ColSample> g_col_a, g_col_b; // reutilizados entre rayos: sin reservas por cuadro
std::vector<uint8_t> g_shadow, g_glow;  // 2048x512 premultiplicadas RGBA
int g_tw = 0, g_th = 0;
bool g_ready = false, g_tried = false;

bool load_premult(const char *path, std::vector<uint8_t> &out)
{
    int w = 0, h = 0, n = 0;
    uint8_t *px = stbi_load(path, &w, &h, &n, 4);
    if (!px)
        return false;
    if (g_tw == 0)
    {
        g_tw = w;
        g_th = h;
    }
    if (w != g_tw || h != g_th)
    {
        stbi_image_free(px);
        return false;
    }
    out.assign(px, px + (size_t)w * h * 4);
    stbi_image_free(px);
    for (size_t i = 0; i < out.size(); i += 4)
        for (int c = 0; c < 3; c++)
            out[i + c] = (uint8_t)((out[i + c] * out[i + 3] + 127) / 255);
    return true;
}

bool load_all(SDL_Renderer *r)
{
    if (!load_premult("assets/light_ray_shadow.png", g_shadow) || !load_premult("assets/light_ray_skyglow.png", g_glow))
        return false;
    // light 1..5 -> mascara y alfa de scene_level_slime.unity; offsets repartidos (randomOffset en el original).
    // light 6: Light_Ray_a de Forest Follies (scene_level_platforming_1_1F: misma mascara, color.a = 1).
    static const int ANIMS[6] = {LIGHT_RAY_MASK_A, LIGHT_RAY_MASK_B, LIGHT_RAY_MASK_C, LIGHT_RAY_MASK_D, LIGHT_RAY_MASK_D,
                                 LIGHT_RAY_MASK_A};
    static const float ALPHA[6] = {0.759f, 0.866f, 0.478f, 0.516f, 0.903f, 1.0f};
    static const float OFFS[6] = {0.13f, 0.47f, 0.71f, 0.29f, 0.88f, 0.5f};
    std::vector<uint8_t> pages[3];
    int pw[3] = {0, 0, 0};
    for (int i = 0; i < 6; i++)
    {
        Ray &ray = g_rays[i];
        ray.anim = ANIMS[i];
        ray.alpha = ALPHA[i];
        ray.offset = OFFS[i];
        const SpriteAnimDef &a = SLIME_BG_ANIMS[ray.anim];
        const SpriteFrame &f = SLIME_BG_FRAMES[a.start];
        if (f.page > 2)
            return false;
        if (pages[f.page].empty())
        {
            char path[64];
            std::snprintf(path, sizeof(path), "assets/slime_bg_atlas_%d.png", f.page);
            int w = 0, h = 0, n = 0;
            uint8_t *px = stbi_load(path, &w, &h, &n, 4);
            if (!px)
                return false;
            pages[f.page].assign(px, px + (size_t)w * h * 4);
            pw[f.page] = w;
            stbi_image_free(px);
        }
        ray.w = (f.w + DOWN - 1) / DOWN;
        ray.h = (f.h + DOWN - 1) / DOWN;
        ray.tex_w = TEX_RATIO / ((float)f.w / (float)f.h);
        ray.mask.assign((size_t)ray.w * ray.h, 0);
        for (int y = 0; y < ray.h; y++)
            for (int x = 0; x < ray.w; x++)
            {
                int sum = 0, cnt = 0;
                for (int dy = 0; dy < DOWN; dy++)
                    for (int dx = 0; dx < DOWN; dx++)
                    {
                        const int sx = x * DOWN + dx, sy = y * DOWN + dy;
                        if (sx >= f.w || sy >= f.h)
                            continue;
                        sum += pages[f.page][((size_t)(f.y + sy) * pw[f.page] + (f.x + sx)) * 4 + 3];
                        cnt++;
                    }
                ray.mask[(size_t)y * ray.w + x] = (uint8_t)(cnt ? sum / cnt : 0);
            }
        ray.row_v.resize(ray.h);
        ray.span0.assign(ray.h, 0);
        ray.span1.assign(ray.h, 0);
        for (int y = 0; y < ray.h; y++)
        {
            ray.row_v[y] = std::min(g_th - 1, (int)(((float)y + 0.5f) / (float)ray.h * (float)g_th));
            const uint8_t *m = &ray.mask[(size_t)y * ray.w];
            int x0 = 0, x1 = ray.w;
            while (x0 < x1 && m[x0] == 0)
                x0++;
            while (x1 > x0 && m[x1 - 1] == 0)
                x1--;
            ray.span0[y] = x0;
            ray.span1[y] = x1;
        }
        ray.u_col.resize(ray.w);
        for (int x = 0; x < ray.w; x++)
            ray.u_col[x] = ((float)x + 0.5f) / (float)ray.w / ray.tex_w;
        if ((int)g_col_a.size() < ray.w)
        {
            g_col_a.resize(ray.w);
            g_col_b.resize(ray.w);
        }
        ray.tex = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, ray.w, ray.h);
        if (!ray.tex)
            return false;
        // salida premultiplicada del shader: One, OneMinusSrcAlpha (el renderer por software no tiene modos
        // compuestos: ahi se suma, que con fondo oscuro se ve casi igual y nunca tapa la escena en negro)
        if (SDL_SetTextureBlendMode(ray.tex, SDL_ComposeCustomBlendMode(
                SDL_BLENDFACTOR_ONE, SDL_BLENDFACTOR_ONE_MINUS_SRC_ALPHA, SDL_BLENDOPERATION_ADD,
                SDL_BLENDFACTOR_ONE, SDL_BLENDFACTOR_ONE_MINUS_SRC_ALPHA, SDL_BLENDOPERATION_ADD)) != 0)
            SDL_SetTextureBlendMode(ray.tex, SDL_BLENDMODE_ADD);
        SDL_SetTextureScaleMode(ray.tex, SDL_ScaleModeLinear);
    }
    return true;
}

// Muestreo bilinear con repeticion en U (wrapU = Repeat) y fila fija en V. U solo depende de la columna,
// asi que los indices y el peso se calculan una vez por columna y cuadro; el resultado es identico al
// muestreo por pixel anterior (mismas operaciones en float, en el mismo orden).
ColSample col_sample(float u)
{
    u -= std::floor(u);
    const float fx = u * (float)g_tw - 0.5f;
    int x0 = (int)std::floor(fx);
    const float t = fx - (float)x0;
    const int x1 = ((x0 + 1) % g_tw + g_tw) % g_tw;
    x0 = (x0 % g_tw + g_tw) % g_tw;
    return {x0, x1, t};
}

inline void lerp_texel(const uint8_t *row, const ColSample &cs, float out[4])
{
    const uint8_t *a = &row[(size_t)cs.x0 * 4];
    const uint8_t *b = &row[(size_t)cs.x1 * 4];
    for (int c = 0; c < 4; c++)
        out[c] = ((float)a[c] * (1.0f - cs.t) + (float)b[c] * cs.t) / 255.0f;
}

void render_ray(Ray &ray, float t)
{
    void *pixels = nullptr;
    int pitch = 0;
    if (SDL_LockTexture(ray.tex, nullptr, &pixels, &pitch) != 0)
        return;
    const float shift_a = t * SPEED;
    const float shift_b = 0.25f * t * SPEED;
    for (int x = 0; x < ray.w; x++)
    {
        g_col_a[x] = col_sample(ray.u_col[x] - shift_a);
        g_col_b[x] = col_sample(ray.u_col[x] + shift_b);
    }
    const size_t row_bytes = (size_t)g_tw * 4;
    for (int y = 0; y < ray.h; y++)
    {
        uint32_t *out = (uint32_t *)((uint8_t *)pixels + y * pitch);
        const int xs = ray.span0[y], xe = ray.span1[y];
        // La textura de streaming no conserva el contenido: fuera del tramo de la mascara todo es 0.
        if (xs > 0)
            std::memset(out, 0, (size_t)xs * 4);
        if (xe < ray.w)
            std::memset(out + xe, 0, (size_t)(ray.w - xe) * 4);
        if (xs >= xe)
            continue;
        const uint8_t *mrow = &ray.mask[(size_t)y * ray.w];
        const uint8_t *row_a = &g_shadow[(size_t)ray.row_v[y] * row_bytes];
        const uint8_t *row_b = &g_glow[(size_t)ray.row_v[y] * row_bytes];
        for (int x = xs; x < xe; x++)
        {
            if (mrow[x] == 0)
            {
                out[x] = 0;
                continue;
            }
            const float m = (float)mrow[x] / 255.0f;
            float A[4], B[4];
            lerp_texel(row_a, g_col_a[x], A);
            lerp_texel(row_b, g_col_b[x], B);
            // P = A * (1 - B.a) + B ; rgb *= mascara * color.a ; a *= mascara * color.a
            const float k = m * ray.alpha;
            float o[4];
            for (int c = 0; c < 4; c++)
                o[c] = (A[c] * (1.0f - B[3]) + B[c]) * k;
            const uint32_t R = (uint32_t)(std::fmin(o[0], 1.0f) * 255.0f + 0.5f);
            const uint32_t G = (uint32_t)(std::fmin(o[1], 1.0f) * 255.0f + 0.5f);
            const uint32_t Bc = (uint32_t)(std::fmin(o[2], 1.0f) * 255.0f + 0.5f);
            const uint32_t Al = (uint32_t)(std::fmin(o[3], 1.0f) * 255.0f + 0.5f);
            out[x] = (Al << 24) | (R << 16) | (G << 8) | Bc;
        }
    }
    SDL_UnlockTexture(ray.tex);
}
} // namespace

SDL_Texture *slime_ray_texture(SDL_Renderer *r, int light, float world_time)
{
    if (light < 1 || light > 6)
        return nullptr;
    if (!g_ready && !g_tried)
    {
        g_tried = true;
        g_ready = load_all(r);
        if (!g_ready)
            slime_rays_free();
    }
    if (!g_ready)
        return nullptr;
    Ray &ray = g_rays[light - 1];
    // LightRay.Update: t avanza en pasos de 1/24 s; t inicial = 4 * offset / speed
    const int step = (int)(world_time * 24.0f);
    if (step != ray.step)
    {
        ray.step = step;
        render_ray(ray, 4.0f * ray.offset / SPEED + (float)step / 24.0f);
    }
    return ray.tex;
}

void slime_rays_free()
{
    for (Ray &ray : g_rays)
    {
        if (ray.tex)
            SDL_DestroyTexture(ray.tex);
        ray = Ray();
    }
    g_shadow.clear();
    g_glow.clear();
    g_col_a.clear();
    g_col_b.clear();
    g_ready = false;
    g_tried = false;
    g_tw = g_th = 0;
}
