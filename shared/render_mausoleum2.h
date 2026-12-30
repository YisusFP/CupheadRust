#pragma once
// Piezas de render_mausoleum.cpp: como se pinta un dibujo de las hojas, el decorado y la urna de los mausoleos II y III, y los adornos
// de los tres (luz de la ventana, sombrero del ondulado y destello del caliz).
#include "render_anim.h"
#include "mausoleum_atlas.h"
#ifdef __PSP__
#include "mausoleum_native_sheets.h"
#endif
#include "ffi_core.h"
#include <algorithm>
#include <cmath>

namespace maus
{
struct Spot
{
    float x, y;
};

/// Lo que cambia del II al III.
struct Stage
{
    Spot root; // Background_WORLDn (9, -6) + URN_WORLDn, en scene_level_mausoleum.unity
    Spot urn, lid, sparkles; // desde root
    Spot spark, lid_from, lid_to; // Chalice_UrnPopAndSpark_WorldN, desde root
    float lid_time;
    Spot fg; // en el nivel
};

static const Stage STAGES[2] = {
    {{-24.7f, -23.8f}, {26.45f, 2.407f}, {26.45f, 2.407f}, {15.6f, 7.5f}, {33.6f, 46.9f},
     {29.9f, 68.7f}, {-0.2f, 488.5f}, 0.9166667f, {-1.0f, 9.0f}},
    {{-18.1f, 57.0f}, {19.6f, -79.2f}, {19.6f, -77.687f}, {9.0f, -73.3f}, {25.7f, -23.8f},
     {27.3f, -10.7f}, {27.0f, 414.0f}, 0.5833333f, {2.0f, 7.0f}},
};

const Sprite *g_sheets = nullptr; // en PC, las de mausoleum_assets.cpp
Sprite g_rays;                    // solo en PC: en la PSP son una hoja mas
uint8_t g_isle = 1;

inline int piece(MausIslePiece p, int frame = 0)
{
    return MAUS_ISLE[g_isle - 1] + p + frame;
}

inline const Stage &stage()
{
    return STAGES[g_isle == 3];
}

/// El caliz ya salio de la urna. Al volver a un mausoleo ganado no sale nadie.
inline bool popped(const MausoleumView &mv)
{
    return mv.won && !mv.no_chalice && mv.chalice_state >= CHALICE_STATE_LID_POP;
}

/// Los trozos de un dibujo. En la PSP van a un texel por pixel (pack_mausoleum.py): `zoom` pasa de unidades a texeles.
inline int parts(int frame, const SpriteFrame *&first, float &zoom)
{
#ifdef __PSP__
    first = room_tab_parts(ROOM_MAUSOLEUM, frame);
    zoom /= frame < MAUS_FRAME_COUNT ? MAUS_NAT_DENSITY : MAUS_NAT_RAY_DENSITY;
    return room_tab_count(ROOM_MAUSOLEUM, frame);
#else
    (void)zoom;
    first = &MAUS_FRAMES[frame];
    return 1;
#endif
}

/// Con el pivote en (sx, sy) de la pantalla, sin girar.
inline void draw_at(SDL_Renderer *r, int frame, float sx, float sy, bool flash = false)
{
    const float saved = g_cam_zoom;
    const SpriteFrame *f = nullptr;
    const int n = parts(frame, f, g_cam_zoom);
    for (int i = 0; i < n; ++i)
        draw_sprite_frame(r, g_sheets, f[i], sx, sy, false, flash);
    g_cam_zoom = saved;
}

inline void draw_turned(SDL_Renderer *r, int frame, float sx, float sy, float angle, bool flip_y = false, float scale = 1.0f,
                        bool flip_x = false)
{
    const float saved = g_cam_zoom;
    const SpriteFrame *f = nullptr;
    const int n = parts(frame, f, g_cam_zoom);
    for (int i = 0; i < n; ++i)
        draw_rotated_sprite_frame(r, g_sheets, f[i], sx, sy, angle, flip_y, scale, flip_x);
    g_cam_zoom = saved;
}

/// En un punto del nivel. En la PSP cae en un pixel entero: con un texel por pixel, a medio camino se emborrona. La camara y el
/// punto se redondean por separado para que la urna y el decorado no bailen entre si.
inline void draw(SDL_Renderer *r, int frame, float wx, float wy, bool flash = false)
{
#ifdef __PSP__
    const auto whole = [](float v) { return std::floor(v + 0.5f); };
    const float kx = g_cam_zoom * 480.0f / 1280.0f, ky = g_cam_zoom * 272.0f / 720.0f;
    draw_at(r, frame, (240.0f + whole(wx * kx) - whole(g_cam_x * kx)) * 1280.0f / 480.0f,
            (136.0f - whole(wy * ky) + whole(g_cam_y * ky)) * 720.0f / 272.0f, flash);
#else
    draw_at(r, frame, to_screen_fx(wx), to_screen_fy(wy), flash);
#endif
}

/// Una pieza de la urna, en su sitio dentro de URN_WORLDn.
inline void draw_part(SDL_Renderer *r, MausIslePiece p, const Spot &at, bool flash = false)
{
    const Spot &root = stage().root;
    draw(r, piece(p), root.x + at.x, root.y + at.y, flash);
}

/// Cuadro de la vibracion de la urna, o -1. Las tres van a 24 por segundo (las de la isla 1, a 12) y ya traen la tapa.
inline int urn_shake(const MausoleumView &mv)
{
    static const int CLIPS[4][2] = {{0, 0}, {MAUS_URN_SHAKE, 22}, {MAUS_URN_SMALL, 12}, {MAUS_URN_BIG, 23}};
    const int *clip = CLIPS[mv.urn_shake_kind & 3];
    const int f = (int)(mv.urn_shake_t * 24.0f);
    return !mv.won && !mv.no_chalice && f < clip[1] ? clip[0] + f : -1;
}

inline void draw_urn_back(SDL_Renderer *r, const MausoleumView &mv, bool popped)
{
    const int shake = urn_shake(mv);
    draw_part(r, shake >= 0 ? (MausIslePiece)shake : popped || mv.no_chalice ? MAUS_URN_BACK_NO_GLOW : MAUS_URN_BACK, stage().urn,
              mv.urn_state == 2);
}

inline void draw_urn_front(SDL_Renderer *r, const MausoleumView &mv, bool popped)
{
    const Stage &s = stage();
    const bool flash = mv.urn_state == 2;
    const bool dull = popped || mv.no_chalice; // NoGlow: sin brillo y sin tapa si ya se gano
    if (!dull)
        draw_part(r, MAUS_URN_LID, s.lid, flash);
    else if (mv.chalice_state == CHALICE_STATE_LID_POP && mv.chalice_t < s.lid_time)
    {
        // Chalice_UrnPopAndSpark: la tapa sale girando, con arranque y frenada suaves.
        const float u = mv.chalice_t / s.lid_time, k = u * u * (3.0f - 2.0f * u);
        draw_turned(r, piece(MAUS_URN_LID_NO_GLOW), to_screen_fx(s.root.x + s.lid_from.x + (s.lid_to.x - s.lid_from.x) * k),
                    to_screen_fy(s.root.y + s.lid_from.y + (s.lid_to.y - s.lid_from.y) * k), 179.0f * k);
    }
    draw_part(r, dull ? MAUS_URN_NO_GLOW : MAUS_URN, s.urn, flash);
}

/// mausoleum_mg_window_glow: 120 cuadros a 12 por segundo, delante de los fantasmas y detras del primer plano.
inline void draw_window_light(SDL_Renderer *r, float world_time)
{
    const int f = (int)(world_time * 12.0f) % MAUS_RAYS;
#ifdef __PSP__
    draw(r, MAUS_FRAME_COUNT + f, 403.1f, -9.9f);
#else
    if (!g_rays.tex)
        return;
    const SDL_Rect src = {f % MAUS_RAY_COLUMNS * MAUS_RAY_STEP_X, f / MAUS_RAY_COLUMNS * MAUS_RAY_STEP_Y, MAUS_RAY_W, MAUS_RAY_H};
    const float k = g_cam_zoom * MAUS_RAY_SCALE;
    const SDL_FRect dst = {to_screen_fx(403.1f + MAUS_RAY_X), to_screen_fy(-9.9f - MAUS_RAY_Y), MAUS_RAY_W * k, MAUS_RAY_H * k};
    SDL_RenderCopyF(r, g_rays.tex, &src, &dst);
#endif
}

/// Mausoleum_Sine_Ghost_Hat: `Pick` dura 0.1 s con el primer cuadro del sombrero A, y luego una de las dos vueltas.
inline void draw_hats(SDL_Renderer *r, const MausoleumView &mv)
{
    for (const MausoleumHatView &h : mv.hats)
    {
        if (!h.active)
            continue;
        const int f = (int)(std::max(0.0f, h.t - 0.1f) * 24.0f);
        draw(r, h.t < 0.1f || h.variant ? MAUS_HAT_A + f % 8 : MAUS_HAT_B + f % 16, h.x, h.y);
    }
}

/// Chalice_Character/Sparkle: el destello con que acaba la magia (Chalice_Magic_Burst_End, de 0.667 a 1.375 s).
inline void draw_sparkle(SDL_Renderer *r, const MausoleumView &mv)
{
    const int f = (int)(mv.power_t * 24.0f) - 16;
    if (mv.power_t >= 0.0f && f >= 0 && f < 17)
        draw(r, MAUS_SPARKLE + f, mv.chalice_x, mv.chalice_y + 231.0f);
}
} // namespace maus
