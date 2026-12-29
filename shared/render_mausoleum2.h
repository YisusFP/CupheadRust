#pragma once
// Piezas de render_mausoleum.cpp que no lleva la PSP: decorado y urna de los mausoleos II y III, y los adornos comunes a los
// tres (luz de la ventana, sombrero del ondulado y destello del caliz). Hojas de tools/pack_mausoleum2.py.
#include "render_anim.h"
#include "mausoleum2_atlas.h"
#include "mausoleum3_atlas.h"
#include "ffi_core.h"
#include <algorithm>
#include <cstdio>

namespace maus2
{
struct Spot
{
    float x, y;
};

/// Lo que cambia del II al III. Las hojas llevan las mismas piezas en el mismo orden: los MAUS2_* valen para las dos.
struct Stage
{
    const SpriteFrame *frames;
    int pages;
    Spot root; // Background_WORLDn (9, -6) + URN_WORLDn, en scene_level_mausoleum.unity
    Spot urn, lid, sparkles; // desde root
    Spot spark, lid_from, lid_to; // Chalice_UrnPopAndSpark_WorldN, desde root
    float lid_time;
    Spot fg; // en el nivel
};
static_assert((int)MAUS2_MUGSHOT == (int)MAUS3_MUGSHOT && MAUS2_PAGES <= 3 && MAUS3_PAGES <= 3, "hojas del II y el III distintas");

static const Stage STAGES[2] = {
    {MAUS2_FRAMES, MAUS2_PAGES, {-24.7f, -23.8f}, {26.45f, 2.407f}, {26.45f, 2.407f}, {15.6f, 7.5f}, {33.6f, 46.9f},
     {29.9f, 68.7f}, {-0.2f, 488.5f}, 0.9166667f, {-1.0f, 9.0f}},
    {MAUS3_FRAMES, MAUS3_PAGES, {-18.1f, 57.0f}, {19.6f, -79.2f}, {19.6f, -77.687f}, {9.0f, -73.3f}, {25.7f, -23.8f},
     {27.3f, -10.7f}, {27.0f, 414.0f}, 0.5833333f, {2.0f, 7.0f}},
};

Sprite g_pages[3] = {};
Sprite g_extra, g_rays;
uint8_t g_pages_isle = 0; // de que isla son las hojas cargadas
bool g_extra_tried = false;

inline const Stage &stage(const MausoleumView &mv)
{
    return STAGES[mv.isle == 3];
}

inline void ensure(SDL_Renderer *r, uint8_t isle)
{
    if (!g_extra_tried)
    {
        g_extra_tried = true;
        g_extra = load_sprite(r, "assets/mausoleum_extra.png");
        g_rays = load_sprite(r, "assets/mausoleum_rays.png");
        if (g_rays.tex)
            SDL_SetTextureScaleMode(g_rays.tex, SDL_ScaleModeLinear);
    }
    if (isle < 2 || g_pages_isle == isle)
        return;
    g_pages_isle = isle;
    char path[48];
    for (Sprite &page : g_pages)
        free_sprite(page);
    for (int i = 0; i < STAGES[isle == 3].pages; ++i)
    {
        std::snprintf(path, sizeof(path), "assets/mausoleum%d_atlas_%d.png", (int)isle, i);
        g_pages[i] = load_sprite(r, path);
    }
}

inline void draw(SDL_Renderer *r, const Stage &s, int frame, float wx, float wy, bool flash = false)
{
    draw_sprite_frame(r, g_pages, s.frames[frame], to_screen_fx(wx), to_screen_fy(wy), false, flash);
}

/// Una pieza de la urna, en su sitio dentro de URN_WORLDn.
inline void draw_part(SDL_Renderer *r, const Stage &s, int frame, const Spot &at, bool flash = false)
{
    draw(r, s, frame, s.root.x + at.x, s.root.y + at.y, flash);
}

inline void draw_background(SDL_Renderer *r, const MausoleumView &mv)
{
    const Stage &s = stage(mv);
    draw(r, s, MAUS2_BG, 9.0f, -6.0f);
    if (mv.isle == 3)
    {
        draw(r, s, MAUS3_TORCH_BACK, 0.0f, 0.0f);
        draw(r, s, MAUS3_TORCH_FRONT, 0.0f, 0.0f);
    }
}

/// Cuadro de la vibracion de la urna, o -1. Las tres van a 24 por segundo (las de la isla 1, a 12) y ya traen la tapa.
inline int urn_shake(const MausoleumView &mv)
{
    static const int CLIPS[4][2] = {{0, 0}, {MAUS2_URN_SHAKE, 22}, {MAUS2_URN_SMALL, 12}, {MAUS2_URN_BIG, 23}};
    const int *clip = CLIPS[mv.urn_shake_kind & 3];
    const int f = (int)(mv.urn_shake_t * 24.0f);
    return !mv.won && !mv.no_chalice && f < clip[1] ? clip[0] + f : -1;
}

inline void draw_urn_back(SDL_Renderer *r, const MausoleumView &mv, bool popped)
{
    const int shake = urn_shake(mv);
    const Stage &s = stage(mv);
    draw_part(r, s, shake >= 0 ? shake : popped || mv.no_chalice ? MAUS2_URN_BACK_NO_GLOW : MAUS2_URN_BACK, s.urn, mv.urn_state == 2);
}

inline void draw_urn_front(SDL_Renderer *r, const MausoleumView &mv, bool popped)
{
    const Stage &s = stage(mv);
    const bool flash = mv.urn_state == 2;
    const bool dull = popped || mv.no_chalice; // NoGlow: sin brillo y sin tapa si ya se gano
    if (!dull)
        draw_part(r, s, MAUS2_URN_LID, s.lid, flash);
    else if (mv.chalice_state == CHALICE_STATE_LID_POP && mv.chalice_t < s.lid_time)
    {
        // Chalice_UrnPopAndSpark: la tapa sale girando, con arranque y frenada suaves.
        const float u = mv.chalice_t / s.lid_time, k = u * u * (3.0f - 2.0f * u);
        draw_rotated_sprite_frame(r, g_pages, s.frames[MAUS2_URN_LID_NO_GLOW],
                                  to_screen_fx(s.root.x + s.lid_from.x + (s.lid_to.x - s.lid_from.x) * k),
                                  to_screen_fy(s.root.y + s.lid_from.y + (s.lid_to.y - s.lid_from.y) * k), 179.0 * k);
    }
    draw_part(r, s, dull ? MAUS2_URN_NO_GLOW : MAUS2_URN, s.urn, flash);
}

/// mausoleum_mg_window_glow: 120 cuadros a 12 por segundo, delante de los fantasmas y detras del primer plano.
inline void draw_window_light(SDL_Renderer *r, float world_time)
{
    if (!g_rays.tex)
        return;
    const int f = (int)(world_time * 12.0f) % MAUS_RAYS;
    const SDL_Rect src = {f % MAUS_RAY_COLUMNS * MAUS_RAY_STEP_X, f / MAUS_RAY_COLUMNS * MAUS_RAY_STEP_Y, MAUS_RAY_W, MAUS_RAY_H};
    const float k = g_cam_zoom * MAUS_RAY_SCALE;
    const SDL_FRect dst = {to_screen_fx(403.1f + MAUS_RAY_X), to_screen_fy(-9.9f - MAUS_RAY_Y), MAUS_RAY_W * k, MAUS_RAY_H * k};
    SDL_RenderCopyF(r, g_rays.tex, &src, &dst);
}

/// Mausoleum_Sine_Ghost_Hat: `Pick` dura 0.1 s con el primer cuadro del sombrero A, y luego una de las dos vueltas.
inline void draw_hats(SDL_Renderer *r, const MausoleumView &mv)
{
    for (const MausoleumHatView &h : mv.hats)
    {
        if (!h.active)
            continue;
        const int f = (int)(std::max(0.0f, h.t - 0.1f) * 24.0f);
        const int id = h.t < 0.1f || h.variant ? MAUSX_HAT_A + f % 8 : MAUSX_HAT_B + f % 16;
        draw_sprite_frame(r, &g_extra, MAUSX_FRAMES[id], to_screen_fx(h.x), to_screen_fy(h.y), false, false);
    }
}

/// Chalice_Character/Sparkle: el destello con que acaba la magia (Chalice_Magic_Burst_End, de 0.667 a 1.375 s).
inline void draw_sparkle(SDL_Renderer *r, const MausoleumView &mv)
{
    const int f = (int)(mv.power_t * 24.0f) - 16;
    if (mv.power_t >= 0.0f && f >= 0 && f < 17)
        draw_sprite_frame(r, &g_extra, MAUSX_FRAMES[MAUSX_SPARKLE + f], to_screen_fx(mv.chalice_x), to_screen_fy(mv.chalice_y + 231.0f),
                          false, false);
}
} // namespace maus2
