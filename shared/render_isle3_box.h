// Utilidades de formas de colores para los renders provisionales (cajas) de Isla 3 en PC.
#pragma once
#include "render.h"
#include "render_blimp_draw.h"
#include <algorithm>
#include <cmath>

namespace isle3_box
{
constexpr float PI_F = 3.14159265f;

inline void set_color(SDL_Renderer *r, uint8_t cr, uint8_t cg, uint8_t cb, uint8_t ca = 255)
{
    SDL_SetRenderDrawBlendMode(r, ca < 255 ? SDL_BLENDMODE_BLEND : SDL_BLENDMODE_NONE);
    SDL_SetRenderDrawColor(r, cr, cg, cb, ca);
}

inline void fill_rect(SDL_Renderer *r, float x, float y, float hw, float hh,
                      uint8_t cr, uint8_t cg, uint8_t cb, uint8_t ca = 255)
{
    set_color(r, cr, cg, cb, ca);
    SDL_FRect dst{to_screen_fx(x - hw), to_screen_fy(y + hh), hw * 2.0f * g_cam_zoom, hh * 2.0f * g_cam_zoom};
    SDL_RenderFillRectF(r, &dst);
}

inline void outline_rect(SDL_Renderer *r, float x, float y, float hw, float hh,
                         uint8_t cr, uint8_t cg, uint8_t cb, uint8_t ca = 255)
{
    set_color(r, cr, cg, cb, ca);
    SDL_FRect dst{to_screen_fx(x - hw), to_screen_fy(y + hh), hw * 2.0f * g_cam_zoom, hh * 2.0f * g_cam_zoom};
    SDL_RenderDrawRectF(r, &dst);
}

inline void fill_obb(SDL_Renderer *r, float x, float y, float hw, float hh, float deg,
                     uint8_t cr, uint8_t cg, uint8_t cb, uint8_t ca = 255)
{
    const float rad = deg * (PI_F / 180.0f);
    const float cs = std::cos(rad), sn = std::sin(rad);
    const float ux = cs * hw, uy = sn * hw;
    const float vx = -sn * hh, vy = cs * hh;
    SDL_Color col{cr, cg, cb, ca};
    SDL_Vertex verts[4] = {
        {{to_screen_fx(x - ux - vx), to_screen_fy(y - uy - vy)}, col, {0.0f, 0.0f}},
        {{to_screen_fx(x + ux - vx), to_screen_fy(y + uy - vy)}, col, {0.0f, 0.0f}},
        {{to_screen_fx(x + ux + vx), to_screen_fy(y + uy + vy)}, col, {0.0f, 0.0f}},
        {{to_screen_fx(x - ux + vx), to_screen_fy(y - uy + vy)}, col, {0.0f, 0.0f}},
    };
    const int idx[6] = {0, 1, 2, 0, 2, 3};
    SDL_SetRenderDrawBlendMode(r, ca < 255 ? SDL_BLENDMODE_BLEND : SDL_BLENDMODE_NONE);
    SDL_RenderGeometry(r, nullptr, verts, 4, idx, 6);
}

inline void fill_circle(SDL_Renderer *r, float wx, float wy, float rad,
                        uint8_t cr, uint8_t cg, uint8_t cb, uint8_t ca = 255)
{
    const float cx = to_screen_fx(wx), cy = to_screen_fy(wy);
    const float sr = std::max(1.0f, rad * g_cam_zoom);
    constexpr int SEGS = 18;
    SDL_Vertex verts[SEGS + 1];
    int idx[SEGS * 3];
    SDL_Color col{cr, cg, cb, ca};
    verts[0] = {{cx, cy}, col, {0.0f, 0.0f}};
    for (int i = 0; i < SEGS; ++i)
    {
        const float a = (float)i * (2.0f * PI_F / (float)SEGS);
        verts[i + 1] = {{cx + std::cos(a) * sr, cy + std::sin(a) * sr}, col, {0.0f, 0.0f}};
        idx[i * 3 + 0] = 0;
        idx[i * 3 + 1] = i + 1;
        idx[i * 3 + 2] = (i + 1 < SEGS) ? (i + 2) : 1;
    }
    SDL_SetRenderDrawBlendMode(r, ca < 255 ? SDL_BLENDMODE_BLEND : SDL_BLENDMODE_NONE);
    SDL_RenderGeometry(r, nullptr, verts, SEGS + 1, idx, SEGS * 3);
}

inline void outline_circle(SDL_Renderer *r, float wx, float wy, float rad,
                           uint8_t cr, uint8_t cg, uint8_t cb, uint8_t ca = 255)
{
    const float cx = to_screen_fx(wx), cy = to_screen_fy(wy);
    const float sr = std::max(1.0f, rad * g_cam_zoom);
    constexpr int SEGS = 20;
    SDL_FPoint pts[SEGS + 1];
    for (int i = 0; i <= SEGS; ++i)
    {
        const float a = (float)i * (2.0f * PI_F / (float)SEGS);
        pts[i] = {cx + std::cos(a) * sr, cy + std::sin(a) * sr};
    }
    set_color(r, cr, cg, cb, ca);
    SDL_RenderDrawLinesF(r, pts, SEGS + 1);
}

inline void draw_bar(SDL_Renderer *r, float hp, float max_hp, int phase, float flash,
                     uint8_t br, uint8_t bg, uint8_t bb)
{
    if (max_hp <= 0.0f)
        return;
    const float frac = std::max(0.0f, std::min(1.0f, hp / max_hp));
    const float w = 420.0f, h = 14.0f;
    const float x = (1280.0f - w) * 0.5f, y = 20.0f;
    set_color(r, 16, 18, 24, 220);
    SDL_FRect bg_r{x - 2.0f, y - 2.0f, w + 4.0f, h + 4.0f};
    SDL_RenderFillRectF(r, &bg_r);
    if (flash > 0.0f) set_color(r, 255, 255, 255);
    else set_color(r, br, bg, bb);
    SDL_FRect fg_r{x, y, w * frac, h};
    SDL_RenderFillRectF(r, &fg_r);
    set_color(r, 230, 230, 240);
    SDL_RenderDrawRectF(r, &bg_r);
    // Marcadores de fase arriba a la izquierda de la barra
    for (int i = 0; i < 4; ++i)
    {
        SDL_FRect pip{x + i * 16.0f, y + h + 5.0f, 10.0f, 6.0f};
        set_color(r, i <= phase ? 255 : 70, i <= phase ? 220 : 70, i <= phase ? 90 : 85);
        SDL_RenderFillRectF(r, &pip);
    }
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
}

inline void draw_plane_player(SDL_Renderer *r, const GameState &s, const Assets &assets,
                              float px, float py, uint8_t anim, bool shrunk, bool hidden)
{
    auto a = blimp_main_atlas(assets.blimp, r);
    auto extra = blimp_extra_atlas(assets.blimp_extra, r);
    bool firing = false;
    for (int i = 0; i < MAX_BULLETS; ++i)
    {
        const Bullet &b = s.bullets[i];
        if (!b.active) continue;
        firing |= std::abs(b.x - px) < 140.0f;
        const int variants[] = {7, 1, 2};
        if (shrunk)
            blimp_draw_anim(r, extra, (i & 1) ? BX_SHRUNK_B : BX_SHRUNK_A, s.world_time + i * 0.04f, b.x, b.y);
        else
            blimp_draw_anim(r, a, BL_BASE_PW + variants[i % 3], s.world_time + i * 0.04f, b.x, b.y);
    }
    if (hidden) return;
    const bool blink = s.invuln_timer > 0.0f && ((int)(s.world_time * 12.0f) & 1);
    const int id = anim < 33 ? anim : 0;
    int aid = BL_BASE_PL + id;
    if (shrunk && a.anims[BL_BASE_PLS + id].count) aid = BL_BASE_PLS + id;
    if (!a.anims[aid].count) aid = PL_0_IDLE;
    blimp_draw_anim(r, a, aid, s.world_time, px, py, false, 0, blink ? 95 : 255);
    if (firing && !shrunk)
        blimp_draw_anim(r, a, BSZ_MUZZLE, s.world_time, px + 54.0f, py + 13.0f);
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
}

inline void draw_ground_player_and_fx(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    draw_player_shadow(r, state, assets.cuphead);
    draw_vfx(r, state, assets, true);
    draw_player(r, state, assets.cuphead);
    draw_bullets(r, state, assets.cuphead);
    draw_vfx(r, state, assets, false);
}
} // namespace isle3_box
