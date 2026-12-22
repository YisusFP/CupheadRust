// Render de Grim Matchstick (LEVEL_GRIM) en PC con formas de colores desde GrimView.
#include "render.h"
#include <algorithm>
#include <cmath>

namespace
{
constexpr float PI_F = 3.14159265f;

void set_color(SDL_Renderer *r, uint8_t cr, uint8_t cg, uint8_t cb, uint8_t ca = 255)
{
    SDL_SetRenderDrawBlendMode(r, ca < 255 ? SDL_BLENDMODE_BLEND : SDL_BLENDMODE_NONE);
    SDL_SetRenderDrawColor(r, cr, cg, cb, ca);
}

void fill_rect_world(SDL_Renderer *r, float x, float y, float hw, float hh,
                     uint8_t cr, uint8_t cg, uint8_t cb, uint8_t ca = 255)
{
    set_color(r, cr, cg, cb, ca);
    SDL_FRect dst{to_screen_fx(x - hw), to_screen_fy(y + hh), hw * 2.0f * g_cam_zoom, hh * 2.0f * g_cam_zoom};
    SDL_RenderFillRectF(r, &dst);
}

void outline_rect_world(SDL_Renderer *r, float x, float y, float hw, float hh,
                        uint8_t cr, uint8_t cg, uint8_t cb, uint8_t ca = 255)
{
    set_color(r, cr, cg, cb, ca);
    SDL_FRect dst{to_screen_fx(x - hw), to_screen_fy(y + hh), hw * 2.0f * g_cam_zoom, hh * 2.0f * g_cam_zoom};
    SDL_RenderDrawRectF(r, &dst);
}

void fill_circle(SDL_Renderer *r, float wx, float wy, float rad,
                 uint8_t cr, uint8_t cg, uint8_t cb, uint8_t ca = 255)
{
    const float cx = to_screen_fx(wx);
    const float cy = to_screen_fy(wy);
    const float sr = std::max(1.0f, rad * g_cam_zoom);
    constexpr int SEGS = 18;
    SDL_Vertex verts[SEGS + 1];
    SDL_Color col{cr, cg, cb, ca};
    verts[0].position = {cx, cy};
    verts[0].color = col;
    verts[0].tex_coord = {0, 0};
    for (int i = 0; i < SEGS; ++i)
    {
        float ang = (2.0f * PI_F * i) / SEGS;
        verts[i + 1].position = {cx + std::cos(ang) * sr, cy + std::sin(ang) * sr};
        verts[i + 1].color = col;
        verts[i + 1].tex_coord = {0, 0};
    }
    int indices[SEGS * 3];
    for (int i = 0; i < SEGS; ++i)
    {
        indices[i * 3 + 0] = 0;
        indices[i * 3 + 1] = i + 1;
        indices[i * 3 + 2] = (i + 1 < SEGS) ? (i + 2) : 1;
    }
    SDL_SetRenderDrawBlendMode(r, ca < 255 ? SDL_BLENDMODE_BLEND : SDL_BLENDMODE_NONE);
    SDL_RenderGeometry(r, nullptr, verts, SEGS + 1, indices, SEGS * 3);
}

void outline_circle(SDL_Renderer *r, float wx, float wy, float rad,
                    uint8_t cr, uint8_t cg, uint8_t cb, uint8_t ca = 255)
{
    const float cx = to_screen_fx(wx);
    const float cy = to_screen_fy(wy);
    const float sr = std::max(1.0f, rad * g_cam_zoom);
    constexpr int SEGS = 18;
    SDL_FPoint pts[SEGS + 1];
    for (int i = 0; i <= SEGS; ++i)
    {
        float ang = (2.0f * PI_F * i) / SEGS;
        pts[i] = {cx + std::cos(ang) * sr, cy + std::sin(ang) * sr};
    }
    set_color(r, cr, cg, cb, ca);
    SDL_RenderDrawLinesF(r, pts, SEGS + 1);
}

void draw_tower_bg(SDL_Renderer *r, float t)
{
    // Cielo tormentoso y torre girando detras
    set_color(r, 34, 42, 68);
    SDL_RenderClear(r);
    fill_rect_world(r, 0.0f, 180.0f, 800.0f, 200.0f, 48, 56, 88);
    float scroll = std::fmod(t * 45.0f, 160.0f);
    for (int i = -5; i < 6; ++i)
    {
        float x = i * 160.0f - scroll;
        fill_rect_world(r, x, 0.0f, 18.0f, 360.0f, 26, 32, 52, 110);
    }
    // Franja de peligro del foso abajo
    fill_rect_world(r, 0.0f, -345.0f, 800.0f, 25.0f, 130, 32, 42, 120);
}

void draw_piece(SDL_Renderer *r, const GrimPiece &p, bool flash)
{
    const uint8_t wa = p.warning ? 110 : 255;
    switch (p.kind)
    {
    case 1: // Dragon
    {
        uint8_t cr = flash ? 255 : 68, cg = flash ? 255 : 178, cb = flash ? 255 : 108;
        fill_rect_world(r, p.x, p.y, std::max(40.0f, p.half_w), std::max(40.0f, p.half_h), cr, cg, cb, 235);
        outline_rect_world(r, p.x, p.y, std::max(40.0f, p.half_w), std::max(40.0f, p.half_h), 24, 64, 42);
        return;
    }
    case 2: // Cloud
        fill_rect_world(r, p.x, p.y, p.half_w, std::max(14.0f, p.half_h), 244, 246, 252);
        fill_rect_world(r, p.x, p.y + std::max(14.0f, p.half_h) - 5.0f, p.half_w, 5.0f, 200, 224, 255);
        outline_rect_world(r, p.x, p.y, p.half_w, std::max(14.0f, p.half_h), 120, 146, 188);
        return;
    case 3: // Meteor
        fill_circle(r, p.x, p.y, std::max(10.0f, p.half_w), 255, 136, 42);
        outline_circle(r, p.x, p.y, std::max(10.0f, p.half_w), 255, 228, 128);
        return;
    case 4: // Ring (pink parryable!)
        fill_circle(r, p.x, p.y, std::max(10.0f, p.half_w), p.pink ? 255 : 228, p.pink ? 74 : 212, p.pink ? 204 : 92);
        outline_circle(r, p.x, p.y, std::max(10.0f, p.half_w), 255, 235, 248);
        return;
    case 5: // Tail
        fill_rect_world(r, p.x, p.y, p.half_w, p.half_h, p.warning ? 228 : 54, p.warning ? 200 : 148, p.warning ? 84 : 88, wa);
        outline_rect_world(r, p.x, p.y, p.half_w, p.half_h, 255, 255, 255, 180);
        return;
    case 6: // Marcher (0 walk, 1 prep, 2 crouch warn, 3 jump)
    {
        uint8_t cr = (p.state == 2) ? 255 : (p.state == 3) ? 255 : 244;
        uint8_t cg = (p.state == 2) ? 224 : (p.state == 3) ? 84 : 138;
        uint8_t cb = (p.state == 2) ? 68 : (p.state == 3) ? 42 : 48;
        fill_circle(r, p.x, p.y, std::max(12.0f, p.half_w), cr, cg, cb);
        outline_circle(r, p.x, p.y, std::max(12.0f, p.half_w), 255, 244, 196);
        return;
    }
    case 7: // Breath
        fill_rect_world(r, p.x, p.y, p.half_w, p.half_h, 255, 118, 42, wa);
        return;
    case 8: // Fireball (splits in 4)
        fill_circle(r, p.x, p.y, std::max(14.0f, p.half_w), 255, 86, 38);
        outline_circle(r, p.x, p.y, std::max(14.0f, p.half_w), 255, 224, 96);
        return;
    case 9: // Spit
        fill_circle(r, p.x, p.y, std::max(8.0f, p.half_w), 255, 188, 52);
        return;
    case 10: // Torch (flamethrower)
        fill_rect_world(r, p.x, p.y, p.half_w, p.half_h, p.warning ? 255 : 255, p.warning ? 220 : 94, p.warning ? 96 : 36, wa);
        return;
    default:
        return;
    }
}

void draw_grim_bar(SDL_Renderer *r, const GrimView &v)
{
    if (v.max_hp <= 0.0f)
        return;
    const float frac = std::max(0.0f, std::min(1.0f, v.hp / v.max_hp));
    const float w = 440.0f;
    const float h = 14.0f;
    const float x = (1280.0f - w) * 0.5f;
    const float y = 20.0f;
    set_color(r, 14, 18, 28, 225);
    SDL_FRect bg{x - 2.0f, y - 2.0f, w + 4.0f, h + 4.0f};
    SDL_RenderFillRectF(r, &bg);
    if (v.hit_flash > 0.0f)
        set_color(r, 255, 255, 255);
    else if (v.stage == 0)
        set_color(r, 76, 188, 114);
    else if (v.stage == 1)
        set_color(r, 252, 168, 56);
    else
        set_color(r, 232, 74, 58);
    SDL_FRect fg{x, y, w * frac, h};
    SDL_RenderFillRectF(r, &fg);
    set_color(r, 224, 232, 248);
    SDL_RenderDrawRectF(r, &bg);
}
} // namespace

void draw_grim_world(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    g_cam_x = state.shake_x;
    g_cam_y = state.shake_y;
    g_cam_zoom = 1.0f;

    GrimView v = {};
    if (!grim_view(&state, &v))
    {
        draw_tower_bg(r, state.world_time);
        return;
    }

    draw_tower_bg(r, state.world_time);

    const bool flash = v.hit_flash > 0.0f;
    for (uint16_t i = 0; i < v.n_pieces && i < GRIM_MAX_PIECES; ++i)
        draw_piece(r, v.pieces[i], flash);

    draw_player_shadow(r, state, assets.cuphead);
    draw_vfx(r, state, assets, true);
    draw_player(r, state, assets.cuphead);
    draw_bullets(r, state, assets.cuphead);
    draw_vfx(r, state, assets, false);

    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
    draw_grim_bar(r, v);
}
