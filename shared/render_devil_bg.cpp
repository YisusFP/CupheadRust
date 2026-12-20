// Fondos de The Devil que no son la sala del trono (datos de level37 / scene_level_devil):
//  - Phase2Background (Fases 2-4): 10 capas a escala 1.25 con ParallaxLayer "Comparative"
//    (posicion = camara * porcentaje) y algunas con ScrollingSprite (bucle de 3 copias a +-tamano).
//    En fancy_ghost, skeletons y ghosts ambos componentes estan en el mismo objeto: el ParallaxLayer
//    (LateUpdate) reescribe la posicion que movio el ScrollingSprite (Update), asi que esas capas no
//    se desplazan; solo las que tienen el ScrollingSprite en un hijo de "_parallax" corren.
//    Todas aparecen con un fundido de 2 s (phase2BackgroundFade_cr) al terminar la subida.
//  - Phase1Transition: la cueva bajo la sala del trono (hijo de Phase1Background, escala 1.2) que se
//    ve al subir todo "Phase1" en la transicion a Fase 2.
#include "render.h"
#include <cmath>

#ifdef __PSP__
extern SDL_Texture *psp_devil_bg_detail(bool, int, SDL_Rect &);
#endif

namespace
{
void draw_bg2(SDL_Renderer *r, const Sprite *pages, int id, float wx, float wy, Uint8 alpha)
{
    const DevilBgSprite &s = DEVIL_BG2_SPRITES[id];
    SDL_Texture *tex = pages[s.page].tex;
    if (alpha == 0)
        return;
    const float z = g_cam_zoom;
    const float x = to_screen_fx(wx) + s.ox * z, y = to_screen_fy(wy) + s.oy * z;
    const float w = s.dw * z, h = s.dh * z;
    if (x > 1280.0f || y > 720.0f || x + w < 0.0f || y + h < 0.0f)
        return; // fuera de pantalla (las copias del bucle casi siempre lo estan)
    SDL_Rect src = {s.sx, s.sy, s.sw, s.sh};
#ifdef __PSP__
    if (SDL_Texture *hq = psp_devil_bg_detail(true, id, src))
        tex = hq;
#endif
    if (!tex)
        return;
    SDL_FRect dst = {x, y, w, h};
    if (alpha != 255)
        SDL_SetTextureAlphaMod(tex, alpha);
    SDL_RenderCopyF(r, tex, &src, &dst);
    if (alpha != 255)
        SDL_SetTextureAlphaMod(tex, 255);
}

enum ScrollAxis : uint8_t { NONE, AXIS_X, AXIS_Y };

struct HellLayer
{
    uint8_t id;
    float pct;       // ParallaxLayer.percentage
    ScrollAxis axis; // ScrollingSprite.axis (NONE = sin bucle efectivo)
    float speed;     // ScrollingSprite.speed (unidades locales/s; el padre escala 1.25)
    bool negative;   // negativeDirection: sube / va a la derecha
    float y;         // posicion local del sprite * 1.25
};

// Orden de dibujo = sortingOrder 200..290.
const HellLayer HELL_LAYERS[] = {
    {DEVIL_BG2_P2_FAR_BACK, 0.90f, NONE, 0.0f, false, 0.0f},
    {DEVIL_BG2_P2_FANCY_GHOST, 0.60f, NONE, 100.0f, true, 0.0f},
    {DEVIL_BG2_P2_SMALL_WHISPS, 0.70f, AXIS_Y, 70.0f, false, 0.0f},
    {DEVIL_BG2_P2_BIG_WHISPS_2, 0.75f, AXIS_Y, 40.0f, true, 0.0f},
    {DEVIL_BG2_P2_SKELETONS, 0.80f, NONE, 120.0f, true, 0.0f},
    {DEVIL_BG2_P2_GHOSTS, 0.85f, NONE, 110.0f, true, 0.0f},
    {DEVIL_BG2_P2_BIG_WHISPS_1, 0.90f, AXIS_Y, 50.0f, false, 0.0f},
    {DEVIL_BG2_P2_SMOKE, 0.95f, AXIS_Y, 80.0f, true, 0.0f},
    {DEVIL_BG2_P2_MIST_1, 1.00f, AXIS_X, 40.0f, false, -42.0f * 1.25f},
    {DEVIL_BG2_P2_MIST_2, 1.00f, AXIS_X, 60.0f, false, -164.0f * 1.25f},
};

struct CavePiece
{
    uint8_t id;
    float x, y; // mundo antes de subir: (3,-1768) + local * 1.2
};

// sortingOrder: cueva -10, top_hider 0, montones y rocas 10, repisa y negro 20.
const CavePiece CAVE_BACK = {DEVIL_BG2_TR_CAVES, 3.0f, -1768.0f};
const CavePiece CAVE_FRONT[] = {
    {DEVIL_BG2_TR_TOP_HIDER, 3.0f - 24.0f * 1.2f, -1768.0f + 1787.0f * 1.2f},
    {DEVIL_BG2_TR_MONEY_1, 3.0f + 465.0f * 1.2f, -1768.0f + 513.0f * 1.2f},
    {DEVIL_BG2_TR_MONEY_2, 3.0f - 457.0f * 1.2f, -1768.0f + 505.0f * 1.2f},
    {DEVIL_BG2_TR_ROCK_1, 3.0f - 474.0f * 1.2f, -1768.0f - 425.0f * 1.2f},
    {DEVIL_BG2_TR_ROCK_2, 3.0f + 469.0f * 1.2f, -1768.0f - 710.0f * 1.2f},
    {DEVIL_BG2_TR_ROCK_SHELF, 3.0f - 12.0f * 1.2f, -1768.0f - 959.0f * 1.2f},
    {DEVIL_BG2_TR_BLACK_FADE, 3.0f - 2.0f * 1.2f, -1768.0f - 1573.0f * 1.2f},
};
} // namespace

void draw_devil_hell_bg(SDL_Renderer *r, const GameState &state, const Assets &assets, const DevilTransView &tv)
{
    if (tv.p2_alpha <= 0.0f)
        return;
    const Uint8 alpha = (Uint8)(tv.p2_alpha * 255.0f + 0.5f);
    const float cam_x = state.cam_x + state.shake_x, cam_y = state.devil.cam_y_off + state.shake_y;
    for (const HellLayer &l : HELL_LAYERS)
    {
        const float bx = cam_x * l.pct, by = cam_y * l.pct + l.y;
        if (l.axis == NONE)
        {
            draw_bg2(r, assets.devil_bg2, l.id, bx, by, alpha);
            continue;
        }
        const DevilBgSprite &s = DEVIL_BG2_SPRITES[l.id];
        const float size = (l.axis == AXIS_Y) ? DEVIL_BG2_RECT_H[l.id] : s.dw; // bounds * 1.25 (offset = 0)
        // pos -= dir * speed * dt, con salto de +-size: sin direccion negativa queda en (-size, 0]
        float p = std::fmod(l.speed * 1.25f * tv.p2_time, size);
        if (!l.negative)
            p = -p;
        for (int k = -1; k <= 1; k++) // original + 2 copias (count = 1)
        {
            const float o = p + k * size;
            if (l.axis == AXIS_Y)
                draw_bg2(r, assets.devil_bg2, l.id, bx, by + o, alpha);
            else
                draw_bg2(r, assets.devil_bg2, l.id, bx + o, by, alpha);
        }
    }
}

void draw_devil_cave(SDL_Renderer *r, const Assets &assets, bool front)
{
    if (!front)
    {
        draw_bg2(r, assets.devil_bg2, CAVE_BACK.id, CAVE_BACK.x, CAVE_BACK.y, 255);
        return;
    }
    for (const CavePiece &c : CAVE_FRONT)
        draw_bg2(r, assets.devil_bg2, c.id, c.x, c.y, 255);
}
