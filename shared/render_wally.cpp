// Render de Wally Warbles (LEVEL_WALLY, avion) en PC con formas de colores desde WallyView.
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

void fill_rot_rect(SDL_Renderer *r, float wx, float wy, float hw, float hh, float ang_rad,
                   uint8_t cr, uint8_t cg, uint8_t cb, uint8_t ca = 255)
{
    const float c = std::cos(ang_rad);
    const float s = std::sin(ang_rad);
    const float lx[4] = {-hw, hw, hw, -hw};
    const float ly[4] = {-hh, -hh, hh, hh};
    SDL_Vertex v[4];
    SDL_Color col{cr, cg, cb, ca};
    for (int i = 0; i < 4; ++i)
    {
        float rx = wx + lx[i] * c - ly[i] * s;
        float ry = wy + lx[i] * s + ly[i] * c;
        v[i].position = {to_screen_fx(rx), to_screen_fy(ry)};
        v[i].color = col;
        v[i].tex_coord = {0, 0};
    }
    int idx[6] = {0, 1, 2, 0, 2, 3};
    SDL_SetRenderDrawBlendMode(r, ca < 255 ? SDL_BLENDMODE_BLEND : SDL_BLENDMODE_NONE);
    SDL_RenderGeometry(r, nullptr, v, 4, idx, 6);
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

void draw_sky_bg(SDL_Renderer *r, float t)
{
    set_color(r, 128, 198, 238);
    SDL_RenderClear(r);
    fill_rect_world(r, 0.0f, -240.0f, 800.0f, 150.0f, 168, 218, 246);
    float scroll = std::fmod(t * 95.0f, 760.0f);
    for (int i = -1; i < 3; ++i)
    {
        float cx = i * 760.0f - scroll;
        fill_circle(r, cx, -190.0f, 90.0f, 248, 250, 255, 210);
        fill_circle(r, cx + 110.0f, -210.0f, 75.0f, 242, 246, 255, 200);
        fill_circle(r, cx + 380.0f, 170.0f, 65.0f, 248, 252, 255, 160);
    }
}

void draw_plane_player(SDL_Renderer *r, const WallyView &v, const GameState &state)
{
    if (!v.plane_hidden)
    {
        const float sc = v.plane_shrunk ? 0.55f : 1.0f;
        fill_rot_rect(r, v.plane_x, v.plane_y, 34.0f * sc, 15.0f * sc, -v.plane_rot, 224, 52, 48);
        fill_rot_rect(r, v.plane_x - 6.0f * sc, v.plane_y + 12.0f * sc, 14.0f * sc, 10.0f * sc, -v.plane_rot, 244, 240, 232);
        fill_circle(r, v.plane_x + 36.0f * sc, v.plane_y, 7.0f * sc, 255, 220, 96);
    }
    for (int i = 0; i < MAX_BULLETS; ++i)
    {
        const Bullet &b = state.bullets[i];
        if (!b.active)
            continue;
        fill_rect_world(r, b.x, b.y, 16.0f, 5.0f, 110, 236, 255);
    }
}

void draw_piece(SDL_Renderer *r, const WallyPiece &p)
{
    const float ang = (p.vx != 0.0f || p.vy != 0.0f) ? std::atan2(p.vy, p.vx) : 0.0f;
    uint8_t cr = 250, cg = 220, cb = 140, ca = 255;
    bool is_rot = false;
    bool is_circle = true;
    switch (p.kind)
    {
    case 32: // P_BIRD
        cr = p.pink ? 255 : 238; cg = p.pink ? 74 : 212; cb = p.pink ? 204 : 68;
        is_circle = false;
        break;
    case 33: // P_ORBIT_EGG
        cr = 252; cg = 246; cb = 226;
        break;
    case 34: cr = 110; cg = 255; cb = 240; break; // P_EX
    case 35: cr = 248; cg = 188; cb = 64; break;  // P_BOMB
    case 36: cr = 255; cg = 128; cb = 40; ca = 180; break; // P_BOOM
    case 37: cr = 255; cg = 244; cb = 96; break;  // P_BOMB_EX
    default: // Enemy shots 1..14
        if (p.pink) { cr = 255; cg = 74; cb = 204; }
        else if (p.kind <= 3) { cr = 246; cg = 238; cb = 212; } // eggs / shell
        else if (p.kind <= 5) { cr = 255; cg = 216; cb = 84; is_rot = true; is_circle = false; } // laser / feather
        else if (p.kind == 6) { cr = 255; cg = 92; cb = 196; is_rot = true; is_circle = false; } // son laser
        else { cr = 214; cg = 92; cb = 92; } // pills / heart shots / garbage
        break;
    }
    if (p.flash)
    {
        cr = 255; cg = 255; cb = 255;
    }
    if (is_rot)
    {
        fill_rot_rect(r, p.x, p.y, std::max(4.0f, p.half_w), std::max(4.0f, p.half_h), ang, cr, cg, cb, ca);
    }
    else if (is_circle)
    {
        float rad = std::max(4.0f, p.half_w);
        fill_circle(r, p.x, p.y, rad, cr, cg, cb, ca);
        outline_circle(r, p.x, p.y, rad, p.pink ? 255 : 32, p.pink ? 200 : 28, p.pink ? 245 : 24, 220);
    }
    else
    {
        fill_rect_world(r, p.x, p.y, std::max(4.0f, p.half_w), std::max(4.0f, p.half_h), cr, cg, cb, ca);
        outline_rect_world(r, p.x, p.y, std::max(4.0f, p.half_w), std::max(4.0f, p.half_h), p.pink ? 255 : 40, p.pink ? 200 : 32, p.pink ? 245 : 20, 220);
    }
}

void draw_wally_bar(SDL_Renderer *r, const WallyView &v)
{
    if (v.max_hp <= 0.0f)
        return;
    const float frac = std::max(0.0f, std::min(1.0f, v.hp / v.max_hp));
    const float w = 440.0f;
    const float h = 14.0f;
    const float x = (1280.0f - w) * 0.5f;
    const float y = 20.0f;
    set_color(r, 14, 24, 34, 225);
    SDL_FRect bg{x - 2.0f, y - 2.0f, w + 4.0f, h + 4.0f};
    SDL_RenderFillRectF(r, &bg);
    if (v.hit_flash > 0.0f)
        set_color(r, 255, 255, 255);
    else if (v.form <= 1)
        set_color(r, 196, 128, 68);
    else if (v.form == 2)
        set_color(r, 246, 212, 72);
    else
        set_color(r, 232, 72, 92);
    SDL_FRect fg{x, y, w * frac, h};
    SDL_RenderFillRectF(r, &fg);
    set_color(r, 226, 238, 250);
    SDL_RenderDrawRectF(r, &bg);
}
} // namespace

void draw_wally_world(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    g_cam_x = state.shake_x;
    g_cam_y = state.shake_y;
    g_cam_zoom = 1.0f;

    WallyView v = {};
    if (!wally_view(&state, &v))
    {
        draw_sky_bg(r, state.world_time);
        return;
    }

    draw_sky_bg(r, state.world_time);

    const bool flash = v.hit_flash > 0.0f;
    // Wally: casa (form <= 1) o camilla (form >= 3)
    if (v.form <= 1)
    {
        uint8_t cr = flash ? 255 : 186, cg = flash ? 255 : 112, cb = flash ? 255 : 64;
        fill_rect_world(r, v.x, v.y, 120.0f, 150.0f, cr, cg, cb, v.dead ? 140 : 255);
        fill_circle(r, v.x - 45.0f, v.y + 10.0f, 82.0f, flash ? 255 : 214, flash ? 255 : 68, flash ? 255 : 58, v.dead ? 140 : 255);
        outline_rect_world(r, v.x, v.y, 120.0f, 150.0f, 64, 34, 18);
    }
    else if (v.form >= 3)
    {
        uint8_t cr = flash ? 255 : 228, cg = flash ? 255 : 232, cb = flash ? 255 : 238;
        fill_rect_world(r, v.x, v.y, 210.0f, 70.0f, cr, cg, cb, v.dead ? 140 : 255);
        fill_circle(r, v.x - 140.0f, v.y + 40.0f, 65.0f, flash ? 255 : 214, flash ? 255 : 68, flash ? 255 : 58);
        outline_rect_world(r, v.x, v.y, 210.0f, 70.0f, 64, 72, 86);
    }

    // Hijo de Wally
    if (v.son > 0)
    {
        fill_circle(r, v.son_x, v.son_y, 44.0f, flash ? 255 : 246, flash ? 255 : 216, flash ? 255 : 88);
        outline_circle(r, v.son_x, v.son_y, 44.0f, 68, 48, 12);
    }

    // Corazon en fase camilla
    if (v.heart_on)
    {
        float rad = std::max(18.0f, 38.0f * v.heart_scale);
        fill_circle(r, v.heart_x, v.heart_y, rad, flash ? 255 : 255, flash ? 255 : 58, flash ? 255 : 92);
        outline_circle(r, v.heart_x, v.heart_y, rad, 255, 224, 232);
    }

    for (uint8_t i = 0; i < v.n_pieces && i < WALLY_MAX_PIECES; ++i)
        draw_piece(r, v.pieces[i]);

    draw_plane_player(r, v, state);
    draw_vfx(r, state, assets, false);

    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
    draw_wally_bar(r, v);
}
