// Efecto visual opcional para PC estilo Cult of the Lamb / diorama 2.5D:
//   1) Captura del mundo en 1280x720 (antes del HUD) + reduccion GPU a 320x180.
//   2) Contraste filmico local (S-curve): profundiza sombras sin ensuciar luces/blancos.
//   3) Profundidad de campo optica real (tilt-shift): desenfoque gaussiano arriba/abajo,
//      banda de combate 100% nitida en el centro.
//   4) Bloom real por umbral de luminancia + saturacion en 160x90 (irradia desde los
//      pixeles brillantes reales de disparos, fuego, parries y explosiones).
//   5) Brasas flotantes en dos planos de profundidad (lejanas nitidas + bokeh cercano).
#include "diorama_fx.h"
#include "render.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>

namespace
{
constexpr int SCENE_W = 1280;
constexpr int SCENE_H = 720;
constexpr int SMALL_W = 320;
constexpr int SMALL_H = 180;
constexpr int BLOOM_W = 160;
constexpr int BLOOM_H = 90;

struct DioramaPreset
{
    const char *name;
    // Tinte de sombras profundas (solo afecta zonas oscuras, nunca ensucia los blancos)
    float sh_r, sh_g, sh_b;
    float shadow_depth;    // 0..1 cuanto profundiza sombras (S-curve)
    float vig_strength;    // 0..1 oscurecimiento de esquinas/primer plano
    float dof_top;         // 0..1 intensidad del desenfoque superior
    float dof_bot;         // 0..1 intensidad del desenfoque inferior
    float bloom_thresh;    // umbral de luminancia para bloom real
    float bloom_gain;      // intensidad del bloom real
    float haze_r, haze_g, haze_b, haze_a; // neblina atmosferica entre capas
    Uint8 ember_r, ember_g, ember_b;
    float ember_gain;
};

constexpr DioramaPreset PRESETS[] = {
    // 0: Cult Diorama — sombras ciruela-carmesi profundas, bloom calido/neon real, tilt-shift marcado
    {"CULT DIORAMA", 0.56f, 0.38f, 0.64f, 0.54f, 0.44f, 0.84f, 0.78f, 0.58f, 1.30f, 1.00f, 0.44f, 0.24f, 0.17f, 255, 118, 52, 0.85f},
    // 1: Nocturne Ritual — noche indigo profunda, luces frias/doradas y bokeh limpio
    {"NOCTURNE RITUAL", 0.42f, 0.48f, 0.74f, 0.58f, 0.46f, 0.86f, 0.76f, 0.56f, 1.25f, 0.38f, 0.58f, 1.00f, 0.15f, 125, 220, 255, 0.78f},
    // 2: Inferno Bloom — carmesi/ambar intenso con bloom alto (brutal en The Devil / Grim / King Dice)
    {"INFERNO BLOOM", 0.62f, 0.28f, 0.36f, 0.60f, 0.50f, 0.80f, 0.82f, 0.52f, 1.55f, 1.00f, 0.30f, 0.14f, 0.22f, 255, 86, 36, 1.05f},
    // 3: Warm Cinema — mas luminoso y sutil para jugar normal con DoF real y bloom elegante
    {"WARM CINEMA", 0.76f, 0.66f, 0.78f, 0.32f, 0.28f, 0.70f, 0.62f, 0.64f, 0.95f, 1.00f, 0.72f, 0.44f, 0.11f, 255, 195, 105, 0.55f},
};
constexpr int PRESET_COUNT = (int)(sizeof(PRESETS) / sizeof(PRESETS[0]));

struct LightAccent
{
    float sx, sy; // pantalla 1280x720
    float radius;
    Uint8 r, g, b;
    float lift;   // cuanto aclara sombras locales (0..1)
    float glow;   // acento aditivo fino (0..1)
};

struct SavedTarget
{
    SDL_Texture *target = nullptr;
    SDL_Rect vp{};
    SDL_Rect clip{};
    float sx = 1.0f, sy = 1.0f;
    bool clipped = false;
    bool active = false;
};

struct DioramaState
{
    bool enabled = false; // APAGADO por defecto (F6 para activar)
    int preset = 0;
    SDL_Texture *scene_tex = nullptr;  // 1280x720 TARGET
    SDL_Texture *small_tex = nullptr;  // 320x180 TARGET (downsample GPU)
    SDL_Texture *grade_tex = nullptr;  // 320x180 STREAMING (MOD: sombras + contraste + luces locales)
    SDL_Texture *dof_tex = nullptr;    // 320x180 STREAMING (BLEND: tilt-shift optico arriba/abajo)
    SDL_Texture *bloom_tex = nullptr;  // 160x90  STREAMING (ADD: bloom real por luminancia)
    SDL_Texture *bokeh_tex = nullptr;  // 128x128 STATIC (ADD: circulo suave para brasas y acentos)
    SDL_Texture *haze_tex = nullptr;   // 64x64   STATIC (ADD: neblina entre capas)

    std::vector<uint32_t> small_px;
    std::vector<uint32_t> blur_a;
    std::vector<uint32_t> blur_b;
    std::vector<uint32_t> grade_px;
    std::vector<uint32_t> bloom_a;
    std::vector<uint32_t> bloom_b;
    SavedTarget saved;
};

DioramaState g_dfx;

inline Uint8 clamp_u8(float v)
{
    if (v <= 0.0f) return 0;
    if (v >= 255.0f) return 255;
    return (Uint8)(v + 0.5f);
}

inline float clamp01(float v)
{
    return (v < 0.0f) ? 0.0f : (v > 1.0f ? 1.0f : v);
}

inline float smoothstep(float e0, float e1, float x)
{
    const float t = clamp01((x - e0) / (e1 - e0));
    return t * t * (3.0f - 2.0f * t);
}

SDL_Texture *create_bokeh_tex(SDL_Renderer *r)
{
    constexpr int SZ = 128;
    SDL_Texture *tex = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STATIC, SZ, SZ);
    if (!tex) return nullptr;
    std::vector<uint32_t> px((size_t)SZ * (size_t)SZ);
    const float half = SZ * 0.5f;
    for (int y = 0; y < SZ; ++y)
    {
        for (int x = 0; x < SZ; ++x)
        {
            const float dx = ((float)x + 0.5f - half) / half;
            const float dy = ((float)y + 0.5f - half) / half;
            const float d = std::sqrt(dx * dx + dy * dy);
            float f = 0.0f;
            if (d < 1.0f)
            {
                const float core = std::exp(-d * d * 9.5f);
                const float disc = (1.0f - smoothstep(0.60f, 1.0f, d)) * 0.35f;
                f = std::min(1.0f, core * 0.85f + disc);
            }
            const Uint8 v = clamp_u8(f * 255.0f);
            px[(size_t)y * (size_t)SZ + (size_t)x] = ((uint32_t)v << 24) | ((uint32_t)v << 16) | ((uint32_t)v << 8) | (uint32_t)v;
        }
    }
    SDL_UpdateTexture(tex, nullptr, px.data(), SZ * 4);
    SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_ADD);
    SDL_SetTextureScaleMode(tex, SDL_ScaleModeLinear);
    return tex;
}

SDL_Texture *create_haze_tex(SDL_Renderer *r)
{
    SDL_Texture *tex = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STATIC, 64, 64);
    if (!tex) return nullptr;
    std::vector<uint32_t> px(64 * 64);
    for (int y = 0; y < 64; ++y)
    {
        const float t = (float)y / 63.0f;
        // Banda atmosferica suave: pico cerca de la parte media-baja y se desvanece arriba/abajo
        const float bell = std::sin(t * 3.14159265f);
        const float f = std::pow(bell, 1.6f);
        const Uint8 a = clamp_u8(f * 255.0f);
        for (int x = 0; x < 64; ++x)
            px[(size_t)y * 64u + (size_t)x] = ((uint32_t)a << 24) | 0x00FFFFFFu;
    }
    SDL_UpdateTexture(tex, nullptr, px.data(), 64 * 4);
    SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_ADD);
    SDL_SetTextureScaleMode(tex, SDL_ScaleModeLinear);
    return tex;
}

bool ensure_resources(SDL_Renderer *r)
{
    if (!SDL_RenderTargetSupported(r)) return false;
    if (!g_dfx.scene_tex)
    {
        g_dfx.scene_tex = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_TARGET, SCENE_W, SCENE_H);
        if (!g_dfx.scene_tex) return false;
        SDL_SetTextureBlendMode(g_dfx.scene_tex, SDL_BLENDMODE_NONE);
        SDL_SetTextureScaleMode(g_dfx.scene_tex, SDL_ScaleModeLinear);
    }
    if (!g_dfx.small_tex)
    {
        g_dfx.small_tex = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_TARGET, SMALL_W, SMALL_H);
        if (!g_dfx.small_tex) return false;
        SDL_SetTextureBlendMode(g_dfx.small_tex, SDL_BLENDMODE_NONE);
        SDL_SetTextureScaleMode(g_dfx.small_tex, SDL_ScaleModeLinear);
    }
    if (!g_dfx.grade_tex)
    {
        g_dfx.grade_tex = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, SMALL_W, SMALL_H);
        if (!g_dfx.grade_tex) return false;
        SDL_SetTextureBlendMode(g_dfx.grade_tex, SDL_BLENDMODE_MOD);
        SDL_SetTextureScaleMode(g_dfx.grade_tex, SDL_ScaleModeLinear);
    }
    if (!g_dfx.dof_tex)
    {
        g_dfx.dof_tex = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, SMALL_W, SMALL_H);
        if (!g_dfx.dof_tex) return false;
        SDL_SetTextureBlendMode(g_dfx.dof_tex, SDL_BLENDMODE_BLEND);
        SDL_SetTextureScaleMode(g_dfx.dof_tex, SDL_ScaleModeLinear);
    }
    if (!g_dfx.bloom_tex)
    {
        g_dfx.bloom_tex = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, BLOOM_W, BLOOM_H);
        if (!g_dfx.bloom_tex) return false;
        SDL_SetTextureBlendMode(g_dfx.bloom_tex, SDL_BLENDMODE_ADD);
        SDL_SetTextureScaleMode(g_dfx.bloom_tex, SDL_ScaleModeLinear);
    }
    if (!g_dfx.bokeh_tex)
        g_dfx.bokeh_tex = create_bokeh_tex(r);
    if (!g_dfx.haze_tex)
        g_dfx.haze_tex = create_haze_tex(r);

    if (g_dfx.small_px.size() != (size_t)(SMALL_W * SMALL_H))
    {
        g_dfx.small_px.resize((size_t)(SMALL_W * SMALL_H));
        g_dfx.blur_a.resize((size_t)(SMALL_W * SMALL_H));
        g_dfx.blur_b.resize((size_t)(SMALL_W * SMALL_H));
        g_dfx.grade_px.resize((size_t)(SMALL_W * SMALL_H));
        g_dfx.bloom_a.resize((size_t)(BLOOM_W * BLOOM_H));
        g_dfx.bloom_b.resize((size_t)(BLOOM_W * BLOOM_H));
    }
    return g_dfx.scene_tex && g_dfx.small_tex && g_dfx.grade_tex && g_dfx.dof_tex && g_dfx.bloom_tex;
}

// Desenfoque separable O(W*H) con suma deslizante (rapidisimo en CPU)
void box_blur_rgb(const uint32_t *src, uint32_t *tmp, uint32_t *dst, int w, int h, int rad)
{
    const int diam = rad * 2 + 1;
    // Horizontal: src -> tmp
    for (int y = 0; y < h; ++y)
    {
        const uint32_t *row = src + (size_t)y * (size_t)w;
        uint32_t *out = tmp + (size_t)y * (size_t)w;
        int sr = 0, sg = 0, sb = 0;
        for (int k = -rad; k <= rad; ++k)
        {
            const int sx = std::max(0, std::min(w - 1, k));
            const uint32_t c = row[sx];
            sr += (int)((c >> 16) & 0xFFu);
            sg += (int)((c >> 8) & 0xFFu);
            sb += (int)(c & 0xFFu);
        }
        for (int x = 0; x < w; ++x)
        {
            out[x] = 0xFF000000u | ((uint32_t)(sr / diam) << 16) | ((uint32_t)(sg / diam) << 8) | (uint32_t)(sb / diam);
            const int rem_x = std::max(0, x - rad);
            const int add_x = std::min(w - 1, x + rad + 1);
            const uint32_t cr = row[rem_x];
            const uint32_t ca = row[add_x];
            sr += (int)((ca >> 16) & 0xFFu) - (int)((cr >> 16) & 0xFFu);
            sg += (int)((ca >> 8) & 0xFFu) - (int)((cr >> 8) & 0xFFu);
            sb += (int)(ca & 0xFFu) - (int)(cr & 0xFFu);
        }
    }
    // Vertical: tmp -> dst
    for (int x = 0; x < w; ++x)
    {
        int sr = 0, sg = 0, sb = 0;
        for (int k = -rad; k <= rad; ++k)
        {
            const int sy = std::max(0, std::min(h - 1, k));
            const uint32_t c = tmp[(size_t)sy * (size_t)w + (size_t)x];
            sr += (int)((c >> 16) & 0xFFu);
            sg += (int)((c >> 8) & 0xFFu);
            sb += (int)(c & 0xFFu);
        }
        for (int y = 0; y < h; ++y)
        {
            dst[(size_t)y * (size_t)w + (size_t)x] =
                0xFF000000u | ((uint32_t)(sr / diam) << 16) | ((uint32_t)(sg / diam) << 8) | (uint32_t)(sb / diam);
            const int rem_y = std::max(0, y - rad);
            const int add_y = std::min(h - 1, y + rad + 1);
            const uint32_t cr = tmp[(size_t)rem_y * (size_t)w + (size_t)x];
            const uint32_t ca = tmp[(size_t)add_y * (size_t)w + (size_t)x];
            sr += (int)((ca >> 16) & 0xFFu) - (int)((cr >> 16) & 0xFFu);
            sg += (int)((ca >> 8) & 0xFFu) - (int)((cr >> 8) & 0xFFu);
            sb += (int)(ca & 0xFFu) - (int)(cr & 0xFFu);
        }
    }
}

void draw_bokeh(SDL_Renderer *r, float cx, float cy, float radius, Uint8 cr, Uint8 cg, Uint8 cb, float alpha)
{
    if (!g_dfx.bokeh_tex || alpha <= 0.004f || radius <= 0.5f) return;
    const float a = std::min(1.0f, alpha);
    SDL_SetTextureColorMod(g_dfx.bokeh_tex, clamp_u8(cr * a), clamp_u8(cg * a), clamp_u8(cb * a));
    SDL_SetTextureAlphaMod(g_dfx.bokeh_tex, 255);
    SDL_FRect dst = {cx - radius, cy - radius, radius * 2.0f, radius * 2.0f};
    SDL_RenderCopyF(r, g_dfx.bokeh_tex, nullptr, &dst);
}

void draw_depth_embers(SDL_Renderer *r, float t, const DioramaPreset &p)
{
    // Dos capas de brasas: lejanas (chicas, lentas) y primer plano (grandes con bokeh suave)
    constexpr int COUNT = 22;
    for (int i = 0; i < COUNT; ++i)
    {
        const float fi = (float)i;
        const bool fg = (i >= 15);
        const float seed = fi * 1.6180339f + 0.37f;
        const float speed = fg ? (0.14f + std::fmod(seed * 5.3f, 0.09f)) : (0.06f + std::fmod(seed * 4.1f, 0.06f));
        const float phase = std::fmod(t * speed + std::fmod(seed * 3.17f, 1.0f), 1.0f);
        const float bx = std::fmod(seed * 1280.0f * 0.754877f, 1280.0f);
        const float sway = std::sin(t * (fg ? 2.1f : 1.1f) + fi * 2.7f) * (fg ? 46.0f : 18.0f);
        const float sx = bx + sway;
        const float sy = 750.0f - phase * 780.0f;
        const float fade = std::sin(phase * 3.14159265f);
        const float tw = 0.72f + 0.28f * std::sin(t * (4.8f + std::fmod(fi, 4.0f) * 1.7f) + fi * 3.3f);
        const float rad = fg ? (15.0f + std::fmod(fi * 3.7f, 12.0f)) : (4.5f + std::fmod(fi * 1.9f, 4.0f));
        const float a = fade * tw * (fg ? 0.34f : 0.48f) * p.ember_gain;
        const bool gold = (i % 3 == 0);
        draw_bokeh(r, sx, sy, rad, gold ? 255 : p.ember_r, gold ? 215 : p.ember_g, gold ? 115 : p.ember_b, a);
    }
}

void push_world_accent(std::vector<LightAccent> &out, float wx, float wy, float radius,
                       Uint8 r, Uint8 g, Uint8 b, float lift, float glow)
{
    const float sx = to_screen_fx(wx);
    const float sy = to_screen_fy(wy);
    if (sx + radius < -40.0f || sx - radius > 1320.0f || sy + radius < -40.0f || sy - radius > 760.0f)
        return;
    out.push_back({sx, sy, radius * g_cam_zoom, r, g, b, lift, glow});
}

void finish_and_composite(SDL_Renderer *r, const std::vector<LightAccent> &accents, float t)
{
    if (!g_dfx.saved.active) return;
    const DioramaPreset &p = PRESETS[g_dfx.preset];

    // 1) Reducir scene_tex (1280x720) -> small_tex (320x180) por GPU y leer solo 320x180
    bool have_pixels = false;
    if (SDL_SetRenderTarget(r, g_dfx.small_tex) == 0)
    {
        SDL_RenderSetScale(r, 1.0f, 1.0f);
        SDL_RenderSetViewport(r, nullptr);
        SDL_RenderSetClipRect(r, nullptr);
        SDL_Rect small_dst = {0, 0, SMALL_W, SMALL_H};
        SDL_RenderCopy(r, g_dfx.scene_tex, nullptr, &small_dst);
        have_pixels = (SDL_RenderReadPixels(r, nullptr, SDL_PIXELFORMAT_ARGB8888,
                                            g_dfx.small_px.data(), SMALL_W * 4) == 0);
    }

    // Restaurar target y transformaciones exactas anteriores
    SDL_SetRenderTarget(r, g_dfx.saved.target);
    SDL_RenderSetScale(r, g_dfx.saved.sx, g_dfx.saved.sy);
    SDL_RenderSetViewport(r, &g_dfx.saved.vp);
    SDL_RenderSetClipRect(r, g_dfx.saved.clipped ? &g_dfx.saved.clip : nullptr);
    g_dfx.saved.active = false;

    // 2) Dibujar la escena nitida base
    SDL_FRect full = {0.0f, 0.0f, (float)SCENE_W, (float)SCENE_H};
    SDL_RenderCopyF(r, g_dfx.scene_tex, nullptr, &full);
    if (!have_pixels) return;

    // 3) Construir DoF optico (2 iteraciones de blur = gaussiano suave) en blur_a (320x180)
    box_blur_rgb(g_dfx.small_px.data(), g_dfx.blur_b.data(), g_dfx.blur_a.data(), SMALL_W, SMALL_H, 3);
    box_blur_rgb(g_dfx.blur_a.data(), g_dfx.blur_b.data(), g_dfx.blur_a.data(), SMALL_W, SMALL_H, 2);

    // 4) Construir Bloom real por umbral de luminancia + saturacion en 160x90
    const float th = p.bloom_thresh;
    const float inv_span = 1.0f / std::max(0.08f, 1.0f - th);
    for (int y = 0; y < BLOOM_H; ++y)
    {
        for (int x = 0; x < BLOOM_W; ++x)
        {
            const uint32_t c0 = g_dfx.small_px[(size_t)(y * 2) * SMALL_W + (size_t)(x * 2)];
            const uint32_t c1 = g_dfx.small_px[(size_t)(y * 2) * SMALL_W + (size_t)(x * 2 + 1)];
            const uint32_t c2 = g_dfx.small_px[(size_t)(y * 2 + 1) * SMALL_W + (size_t)(x * 2)];
            const uint32_t c3 = g_dfx.small_px[(size_t)(y * 2 + 1) * SMALL_W + (size_t)(x * 2 + 1)];
            const float rf = (float)(((c0 >> 16) & 0xFFu) + ((c1 >> 16) & 0xFFu) + ((c2 >> 16) & 0xFFu) + ((c3 >> 16) & 0xFFu)) * (1.0f / 1020.0f);
            const float gf = (float)(((c0 >> 8) & 0xFFu) + ((c1 >> 8) & 0xFFu) + ((c2 >> 8) & 0xFFu) + ((c3 >> 8) & 0xFFu)) * (1.0f / 1020.0f);
            const float bf = (float)((c0 & 0xFFu) + (c1 & 0xFFu) + (c2 & 0xFFu) + (c3 & 0xFFu)) * (1.0f / 1020.0f);

            const float maxc = std::max(rf, std::max(gf, bf));
            const float minc = std::min(rf, std::min(gf, bf));
            const float sat = maxc - minc;
            const float luma = 0.299f * rf + 0.587f * gf + 0.114f * bf;
            // Evitar que el cielo azul pastel plano genere bloom; premiar fuego/magia/parry/brillos reales
            const float sky_pen = (bf > rf + 0.08f && sat < 0.34f && y < BLOOM_H / 2) ? 0.45f : 1.0f;
            const float energy = (luma * 0.65f + maxc * 0.35f + sat * 0.28f) * sky_pen;
            float w = clamp01((energy - th) * inv_span);
            w = w * w * p.bloom_gain;
            const Uint8 br = clamp_u8(rf * w * 255.0f);
            const Uint8 bg = clamp_u8(gf * w * 255.0f);
            const Uint8 bb = clamp_u8(bf * w * 255.0f);
            g_dfx.bloom_a[(size_t)y * BLOOM_W + (size_t)x] = 0xFF000000u | ((uint32_t)br << 16) | ((uint32_t)bg << 8) | (uint32_t)bb;
        }
    }
    box_blur_rgb(g_dfx.bloom_a.data(), g_dfx.bloom_b.data(), g_dfx.bloom_a.data(), BLOOM_W, BLOOM_H, 4);
    box_blur_rgb(g_dfx.bloom_a.data(), g_dfx.bloom_b.data(), g_dfx.bloom_a.data(), BLOOM_W, BLOOM_H, 3);
    SDL_UpdateTexture(g_dfx.bloom_tex, nullptr, g_dfx.bloom_a.data(), BLOOM_W * 4);

    // 5) Construir mapa de contraste filmico (S-curve local) + mascara vertical de DoF en 320x180
    //    Solo profundiza las sombras y bordes; las luces/blancos quedan en 1.0 (nitidos, sin ensuciar!).
    const float flicker = 0.94f + 0.06f * std::sin(t * 6.8f);
    for (int y = 0; y < SMALL_H; ++y)
    {
        const float vy = ((float)y + 0.5f) / (float)SMALL_H;
        const float ny = vy * 2.0f - 1.0f;
        // Mascara optica tilt-shift: desenfoque arriba (cielo/techo) y abajo (primer plano), centro 0% blur
        const float top_blur = (1.0f - smoothstep(0.02f, 0.25f, vy)) * p.dof_top;
        const float bot_blur = smoothstep(0.80f, 0.99f, vy) * p.dof_bot;
        const float dof_a = clamp01(std::max(top_blur, bot_blur));
        const float fg_shade = smoothstep(0.82f, 1.0f, vy) * 0.34f; // primer plano mas oscuro como silueta

        for (int x = 0; x < SMALL_W; ++x)
        {
            const size_t idx = (size_t)y * SMALL_W + (size_t)x;
            const float nx = ((float)x + 0.5f) / (float)SMALL_W * 2.0f - 1.0f;
            const float rad = std::sqrt(nx * nx * 0.90f + ny * ny * 1.12f);
            const float vig = smoothstep(0.54f, 1.38f, rad) * p.vig_strength;

            // Luminancia suave local (de blur_a) -> sombras profundas, blancos intactos
            const uint32_t bc = g_dfx.blur_a[idx];
            const float br = (float)((bc >> 16) & 0xFFu) * (1.0f / 255.0f);
            const float bg = (float)((bc >> 8) & 0xFFu) * (1.0f / 255.0f);
            const float bb = (float)(bc & 0xFFu) * (1.0f / 255.0f);
            const float lum = 0.299f * br + 0.587f * bg + 0.114f * bb;

            // Peso de sombra: 1 en zonas oscuras, 0 en zonas brillantes (protege blancos y ataques!)
            const float sh_w = (1.0f - smoothstep(0.18f, 0.72f, lum)) * p.shadow_depth;
            const float edge_w = clamp01(vig + fg_shade);
            const float total_sh = clamp01(sh_w * 0.78f + edge_w);

            float mr = (1.0f - total_sh) + total_sh * p.sh_r;
            float mg = (1.0f - total_sh) + total_sh * p.sh_g;
            float mb = (1.0f - total_sh) + total_sh * p.sh_b;

            // Sutil reflejo calido de velas/suelo en la franja baja media (da sensacion de luz de rebote)
            const float bounce = smoothstep(0.45f, 0.85f, vy) * (1.0f - smoothstep(0.85f, 1.0f, vy)) * 0.16f * flicker;
            mr = std::min(1.0f, mr + bounce * p.haze_r);
            mg = std::min(1.0f, mg + bounce * p.haze_g * 0.7f);
            mb = std::min(1.0f, mb + bounce * p.haze_b * 0.45f);

            g_dfx.grade_px[idx] = 0xFF000000u | ((uint32_t)clamp_u8(mr * 255.0f) << 16)
                                | ((uint32_t)clamp_u8(mg * 255.0f) << 8) | (uint32_t)clamp_u8(mb * 255.0f);

            // Escribir alfa de DoF en blur_a (y oscurecer levemente el primer plano desenfocado)
            const float fg_mul = 1.0f - fg_shade * 0.55f;
            const Uint8 dr = clamp_u8(br * fg_mul * 255.0f);
            const Uint8 dg = clamp_u8(bg * fg_mul * 255.0f);
            const Uint8 db = clamp_u8(bb * fg_mul * 255.0f);
            const Uint8 da = clamp_u8(dof_a * 255.0f);
            g_dfx.blur_a[idx] = ((uint32_t)da << 24) | ((uint32_t)dr << 16) | ((uint32_t)dg << 8) | (uint32_t)db;
        }
    }

    // Aclarar sombras locales alrededor de luces vivas (Cuphead, disparos, fuego, parries)
    const float sx_s = (float)SMALL_W / (float)SCENE_W;
    const float sy_s = (float)SMALL_H / (float)SCENE_H;
    for (const LightAccent &la : accents)
    {
        if (la.lift <= 0.01f) continue;
        const float cx = la.sx * sx_s;
        const float cy = la.sy * sy_s;
        const float rad = std::max(4.0f, la.radius * sx_s);
        const float inv_r2 = 1.0f / (rad * rad);
        const int x0 = std::max(0, (int)(cx - rad));
        const int x1 = std::min(SMALL_W - 1, (int)(cx + rad));
        const int y0 = std::max(0, (int)(cy - rad));
        const int y1 = std::min(SMALL_H - 1, (int)(cy + rad));
        const float lr = (float)la.r * (1.0f / 255.0f);
        const float lg = (float)la.g * (1.0f / 255.0f);
        const float lb = (float)la.b * (1.0f / 255.0f);
        for (int y = y0; y <= y1; ++y)
        {
            const float dy = (float)y + 0.5f - cy;
            const float dy2 = dy * dy;
            for (int x = x0; x <= x1; ++x)
            {
                const float dx = (float)x + 0.5f - cx;
                const float d2 = (dx * dx + dy2) * inv_r2;
                if (d2 >= 1.0f) continue;
                const float f = (1.0f - d2) * (1.0f - d2) * la.lift;
                const size_t idx = (size_t)y * SMALL_W + (size_t)x;
                const uint32_t gp = g_dfx.grade_px[idx];
                const float gr = std::min(1.0f, (float)((gp >> 16) & 0xFFu) * (1.0f / 255.0f) + f * lr);
                const float gg = std::min(1.0f, (float)((gp >> 8) & 0xFFu) * (1.0f / 255.0f) + f * lg);
                const float gb = std::min(1.0f, (float)(gp & 0xFFu) * (1.0f / 255.0f) + f * lb);
                g_dfx.grade_px[idx] = 0xFF000000u | ((uint32_t)clamp_u8(gr * 255.0f) << 16)
                                    | ((uint32_t)clamp_u8(gg * 255.0f) << 8) | (uint32_t)clamp_u8(gb * 255.0f);
            }
        }
    }

    SDL_UpdateTexture(g_dfx.grade_tex, nullptr, g_dfx.grade_px.data(), SMALL_W * 4);
    SDL_UpdateTexture(g_dfx.dof_tex, nullptr, g_dfx.blur_a.data(), SMALL_W * 4);

    // 6) Componer capas opticas en orden:
    //    a) Contraste filmico / sombras teñidas (MOD)
    SDL_RenderCopyF(r, g_dfx.grade_tex, nullptr, &full);
    //    b) Desenfoque optico tilt-shift arriba/abajo (BLEND, centro 100% intacto)
    SDL_RenderCopyF(r, g_dfx.dof_tex, nullptr, &full);
    //    c) Bloom real por luminancia (ADD)
    SDL_RenderCopyF(r, g_dfx.bloom_tex, nullptr, &full);
    //    d) Acentos aditivos finos en ataques/parries/fuego
    for (const LightAccent &la : accents)
    {
        if (la.glow <= 0.005f) continue;
        draw_bokeh(r, la.sx, la.sy, la.radius * 0.42f, la.r, la.g, la.b, la.glow);
    }
    //    e) Brasas en dos planos de profundidad
    draw_depth_embers(r, t, p);
}
} // namespace

bool diorama_fx_is_enabled() { return g_dfx.enabled; }

void diorama_fx_toggle()
{
    g_dfx.enabled = !g_dfx.enabled;
    std::printf("[DioramaFX] %s (%s)\n", g_dfx.enabled ? "ACTIVADO" : "DESACTIVADO", PRESETS[g_dfx.preset].name);
}

void diorama_fx_next_preset()
{
    g_dfx.preset = (g_dfx.preset + 1) % PRESET_COUNT;
    g_dfx.enabled = true;
    std::printf("[DioramaFX] Preset: %s\n", PRESETS[g_dfx.preset].name);
}

const char *diorama_fx_preset_name()
{
    return g_dfx.enabled ? PRESETS[g_dfx.preset].name : "OFF";
}

bool diorama_fx_begin_scene(SDL_Renderer *r)
{
    if (!g_dfx.enabled || g_dfx.saved.active) return false;
    if (!ensure_resources(r)) return false;

    g_dfx.saved.target = SDL_GetRenderTarget(r);
    g_dfx.saved.clipped = (SDL_RenderIsClipEnabled(r) == SDL_TRUE);
    SDL_RenderGetViewport(r, &g_dfx.saved.vp);
    SDL_RenderGetClipRect(r, &g_dfx.saved.clip);
    SDL_RenderGetScale(r, &g_dfx.saved.sx, &g_dfx.saved.sy);

    if (SDL_SetRenderTarget(r, g_dfx.scene_tex) != 0)
        return false;
    SDL_RenderSetScale(r, 1.0f, 1.0f);
    SDL_RenderSetViewport(r, nullptr);
    SDL_RenderSetClipRect(r, nullptr);
    g_dfx.saved.active = true;
    return true;
}

void diorama_fx_draw_mid_haze(SDL_Renderer *r, float time_sec)
{
    if (!g_dfx.enabled || !g_dfx.haze_tex) return;
    const DioramaPreset &p = PRESETS[g_dfx.preset];
    const float pulse = p.haze_a * (0.90f + 0.10f * std::sin(time_sec * 1.9f));
    SDL_SetTextureColorMod(g_dfx.haze_tex, clamp_u8(p.haze_r * pulse * 255.0f),
                           clamp_u8(p.haze_g * pulse * 255.0f), clamp_u8(p.haze_b * pulse * 255.0f));
    SDL_SetTextureAlphaMod(g_dfx.haze_tex, 255);
    SDL_FRect dst = {0.0f, 220.0f, (float)SCENE_W, 430.0f};
    SDL_RenderCopyF(r, g_dfx.haze_tex, nullptr, &dst);
}

void diorama_fx_end_level(SDL_Renderer *r, const GameState &state, double time_sec)
{
    if (!g_dfx.saved.active) return;
    std::vector<LightAccent> accents;
    accents.reserve(64);

    // Luz suave centrada en Cuphead (revela sombras cercanas sin blanquear el cielo)
    push_world_accent(accents, state.x, state.y + 55.0f, 240.0f, 255, 228, 178, 0.42f, 0.0f);
    if (state.parry_timer > 0.0f)
        push_world_accent(accents, state.x, state.y + 55.0f, 220.0f, 255, 85, 215, 0.55f, 0.36f);

    // Disparos del jugador y EX
    for (int i = 0; i < MAX_BULLETS; ++i)
    {
        if (!state.bullets[i].active) continue;
        push_world_accent(accents, state.bullets[i].x, state.bullets[i].y, 92.0f, 95, 235, 255, 0.34f, 0.22f);
    }
    for (int i = 0; i < MAX_EX_BULLETS; ++i)
    {
        if (!state.ex_bullets[i].active) continue;
        push_world_accent(accents, state.ex_bullets[i].x, state.ex_bullets[i].y, 195.0f, 115, 248, 255, 0.65f, 0.44f);
    }
    // Proyectiles enemigos genericos
    for (int i = 0; i < MAX_ENEMY_BULLETS; ++i)
    {
        const EnemyBullet &eb = state.enemy_Bullets[i];
        if (!eb.active) continue;
        if (eb.parryable)
            push_world_accent(accents, eb.x, eb.y, 120.0f, 255, 78, 215, 0.52f, 0.34f);
        else
            push_world_accent(accents, eb.x, eb.y, 105.0f, 255, 115, 42, 0.38f, 0.22f);
    }
    // Llamas de The Devil
    if (state.level_id == LEVEL_DEVIL)
    {
        for (int i = 0; i < MAX_DEVIL_FLAMES; ++i)
        {
            const DevilFlame &fl = state.devil.flames[i];
            if (!fl.active || fl.parried_hidden) continue;
            push_world_accent(accents, fl.x, fl.y, 165.0f,
                              255, fl.parryable ? 75 : 85, fl.parryable ? 215 : 30, 0.60f, 0.40f);
        }
        for (int i = 0; i < MAX_DEVIL_HAZARDS; ++i)
        {
            const DevilP3Hazard &hz = state.devil.hazards[i];
            if (!hz.active) continue;
            push_world_accent(accents, hz.x, hz.y, 150.0f,
                              255, hz.parryable ? 80 : 95, hz.parryable ? 215 : 36, 0.55f, 0.35f);
        }
    }
    // VFX clave (explosiones, parries, fogonazo)
    for (int i = 0; i < MAX_VFX; ++i)
    {
        const Vfx &v = state.vfx[i];
        if (!v.active) continue;
        if (v.kind == VFX_PARRY)
            push_world_accent(accents, v.x, v.y, 230.0f, 255, 82, 225, 0.72f, 0.54f);
        else if (v.kind == VFX_EX_HIT || v.kind == VFX_BOSS_EXPLO)
            push_world_accent(accents, v.x, v.y, 260.0f, 255, 115, 48, 0.78f, 0.56f);
        else if (v.kind == VFX_PEASHOT_MUZZLE)
            push_world_accent(accents, v.x, v.y, 110.0f, 125, 240, 255, 0.40f, 0.26f);
    }

    finish_and_composite(r, accents, (float)time_sec);
}

void diorama_fx_end_ambient(SDL_Renderer *r, float time_sec)
{
    if (!g_dfx.saved.active) return;
    std::vector<LightAccent> accents;
    accents.push_back({640.0f, 360.0f, 440.0f, 255, 226, 182, 0.36f, 0.0f});
    finish_and_composite(r, accents, time_sec);
}

void diorama_fx_reset()
{
    if (g_dfx.scene_tex) { SDL_DestroyTexture(g_dfx.scene_tex); g_dfx.scene_tex = nullptr; }
    if (g_dfx.small_tex) { SDL_DestroyTexture(g_dfx.small_tex); g_dfx.small_tex = nullptr; }
    if (g_dfx.grade_tex) { SDL_DestroyTexture(g_dfx.grade_tex); g_dfx.grade_tex = nullptr; }
    if (g_dfx.dof_tex) { SDL_DestroyTexture(g_dfx.dof_tex); g_dfx.dof_tex = nullptr; }
    if (g_dfx.bloom_tex) { SDL_DestroyTexture(g_dfx.bloom_tex); g_dfx.bloom_tex = nullptr; }
    if (g_dfx.bokeh_tex) { SDL_DestroyTexture(g_dfx.bokeh_tex); g_dfx.bokeh_tex = nullptr; }
    if (g_dfx.haze_tex) { SDL_DestroyTexture(g_dfx.haze_tex); g_dfx.haze_tex = nullptr; }
    g_dfx.saved.active = false;
}

void diorama_fx_free()
{
    diorama_fx_reset();
    g_dfx.small_px.clear();
    g_dfx.blur_a.clear();
    g_dfx.blur_b.clear();
    g_dfx.grade_px.clear();
    g_dfx.bloom_a.clear();
    g_dfx.bloom_b.clear();
}
