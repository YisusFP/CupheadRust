// Render de Djimmi the Great (LEVEL_DJIMMI, avion) en PC con formas de colores desde DjimmiView.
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

void draw_desert_bg(SDL_Renderer *r, float t)
{
    set_color(r, 232, 162, 92);
    SDL_RenderClear(r);
    fill_rect_world(r, 0.0f, 180.0f, 800.0f, 200.0f, 246, 198, 128);
    fill_circle(r, 380.0f, 190.0f, 75.0f, 255, 242, 186, 200);
    // Dunas y piramides estilizadas
    float scroll = std::fmod(t * 60.0f, 640.0f);
    for (int i = -1; i < 3; ++i)
    {
        float px = i * 640.0f - scroll;
        fill_rect_world(r, px + 140.0f, -260.0f, 340.0f, 110.0f, 208, 134, 68);
        SDL_Vertex tri[3];
        SDL_Color pc{178, 108, 52, 255};
        tri[0] = {{to_screen_fx(px - 80.0f), to_screen_fy(-220.0f)}, pc, {0, 0}};
        tri[1] = {{to_screen_fx(px + 200.0f), to_screen_fy(-220.0f)}, pc, {0, 0}};
        tri[2] = {{to_screen_fx(px + 60.0f), to_screen_fy(-10.0f)}, pc, {0, 0}};
        int idx[3] = {0, 1, 2};
        SDL_RenderGeometry(r, nullptr, tri, 3, idx, 3);
    }
    fill_rect_world(r, 0.0f, -310.0f, 800.0f, 70.0f, 168, 96, 44);
}

void draw_plane_player(SDL_Renderer *r, const DjimmiView &v, const GameState &state)
{
    if (!v.plane_hidden)
    {
        const bool blink = v.plane_invulnerable && ((((int)(v.stage_t * 16.0f)) & 1) != 0);
        const uint8_t a = blink ? 110 : 255;
        const float sc = v.plane_shrunk ? 0.55f : 1.0f;
        fill_rot_rect(r, v.plane_x, v.plane_y, 34.0f * sc, 15.0f * sc, -v.plane_rotation, 224, 52, 48, a);
        fill_rot_rect(r, v.plane_x - 6.0f * sc, v.plane_y + 12.0f * sc, 14.0f * sc, 10.0f * sc, -v.plane_rotation, 244, 240, 232, a);
        fill_circle(r, v.plane_x + 36.0f * sc, v.plane_y, 7.0f * sc, 255, 220, 96, a);
    }
    // Balas basicas del avion (Peashot / Shrunk) desde state.bullets
    for (int i = 0; i < MAX_BULLETS; ++i)
    {
        const Bullet &b = state.bullets[i];
        if (!b.active)
            continue;
        fill_rect_world(r, b.x, b.y, 16.0f, 5.0f, 110, 236, 255);
    }
}

void draw_piece(SDL_Renderer *r, const DjimmiPiece &p)
{
    if (p.kind == 25) // Beam: origen (x,y), direccion angle, largo half_w, grosor half_h
    {
        const float len = std::max(10.0f, p.half_w);
        const float cx = p.x + std::cos(p.angle) * (len * 0.5f);
        const float cy = p.y + std::sin(p.angle) * (len * 0.5f);
        if (p.variant == 0)
            fill_rot_rect(r, cx, cy, len * 0.5f, std::max(6.0f, p.half_h * 0.5f), p.angle, 255, 238, 120, 110);
        else
            fill_rot_rect(r, cx, cy, len * 0.5f, std::max(12.0f, p.half_h), p.angle, 255, 244, 80, 235);
        return;
    }

    uint8_t cr = 200, cg = 80, cb = 200, ca = 255;
    bool circle = false;
    switch (p.kind)
    {
    case 1: cr = 68; cg = 148; cb = 236; break;   // Genie
    case 2: cr = 186; cg = 146; cb = 64; break;   // Coffin
    case 3: cr = 224; cg = 48; cb = 74; break;    // Heart
    case 4: cr = 238; cg = 198; cb = 142; break;  // Marionette
    case 5: cr = 54; cg = 112; cb = 216; break;   // Giant
    case 6: cr = 210; cg = 224; cb = 238; break;  // Sword
    case 7: case 8: cr = p.pink ? 255 : 244; cg = p.pink ? 78 : 196; cb = p.pink ? 204 : 62; circle = true; break; // Gem
    case 9: case 10: cr = 212; cg = 168; cb = 92; break; // Sphinx
    case 11: cr = 168; cg = 118; cb = 68; circle = true; break; // MiniCat
    case 12: cr = 244; cg = 238; cb = 226; circle = true; break; // Skull
    case 13: cr = 152; cg = 116; cb = 74; break;  // Block
    case 14: cr = 224; cg = 178; cb = 88; break;  // Head (destructible)
    case 15: cr = 255; cg = 148; cb = 48; circle = true; break; // Bouncer
    case 16: cr = 236; cg = 228; cb = 198; break; // Mummy
    case 17: cr = 236; cg = 92; cb = 116; circle = true; break; // HeartShot
    case 18: cr = 196; cg = 58; cb = 72; break;   // Hat
    case 19: case 20: case 21: cr = p.pink ? 255 : 252; cg = p.pink ? 82 : 122; cb = p.pink ? 206 : 72; circle = true; break;
    case 22: cr = 255; cg = 224; cb = 104; break; // Tiny puppet (ruta secreta!)
    case 23: cr = p.pink ? 255 : 248; cg = p.pink ? 80 : 186; cb = p.pink ? 206 : 64; circle = true; break;
    case 24: cr = 228; cg = 176; cb = 64; break;  // Pyramid
    case 26: cr = p.pink ? 255 : 148; cg = p.pink ? 82 : 212; cb = p.pink ? 206 : 255; circle = true; break; // Ring
    case 27: cr = 110; cg = 255; cb = 240; circle = true; break; // PlayerEx
    case 28: cr = 248; cg = 188; cb = 64; circle = true; break;  // PlayerBomb
    case 29: cr = 255; cg = 128; cb = 40; ca = 180; circle = true; break; // PlayerBoom
    case 30: cr = 255; cg = 244; cb = 96; circle = true; break;  // PlayerBombEx
    default: break;
    }
    if (p.pink && !circle)
    {
        cr = 255; cg = 84; cb = 204;
    }
    if (p.flash)
    {
        cr = 255; cg = 255; cb = 255;
    }
    if (circle)
    {
        float rad = std::max(4.0f, p.half_w);
        fill_circle(r, p.x, p.y, rad, cr, cg, cb, ca);
        outline_circle(r, p.x, p.y, rad, p.pink ? 255 : 28, p.pink ? 200 : 18, p.pink ? 245 : 22, 220);
    }
    else
    {
        fill_rot_rect(r, p.x, p.y, std::max(3.0f, p.half_w), std::max(3.0f, p.half_h), p.angle, cr, cg, cb, ca);
    }
}

void draw_djimmi_bar(SDL_Renderer *r, const DjimmiView &v)
{
    if (v.boss_max_hp <= 0.0f)
        return;
    const float frac = std::max(0.0f, std::min(1.0f, v.boss_hp / v.boss_max_hp));
    const float w = 440.0f;
    const float h = 14.0f;
    const float x = (1280.0f - w) * 0.5f;
    const float y = 20.0f;
    set_color(r, 24, 16, 10, 225);
    SDL_FRect bg{x - 2.0f, y - 2.0f, w + 4.0f, h + 4.0f};
    SDL_RenderFillRectF(r, &bg);
    if (v.phase == 0)
        set_color(r, 68, 152, 238);
    else if (v.phase == 1)
        set_color(r, 214, 166, 72);
    else if (v.phase == 2)
        set_color(r, 236, 118, 92);
    else
        set_color(r, 178, 104, 238);
    SDL_FRect fg{x, y, w * frac, h};
    SDL_RenderFillRectF(r, &fg);
    set_color(r, 245, 228, 198);
    SDL_RenderDrawRectF(r, &bg);
}
} // namespace

void draw_djimmi_world(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    g_cam_x = state.shake_x;
    g_cam_y = state.shake_y;
    g_cam_zoom = 1.0f;

    DjimmiView v = {};
    if (!djimmi_view(&state, &v))
    {
        draw_desert_bg(r, state.world_time);
        return;
    }

    draw_desert_bg(r, state.world_time);

    for (uint16_t i = 0; i < v.n_pieces && i < DJIMMI_MAX_PIECES; ++i)
        draw_piece(r, v.pieces[i]);

    draw_plane_player(r, v, state);
    draw_vfx(r, state, assets, false);

    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
    draw_djimmi_bar(r, v);
}
