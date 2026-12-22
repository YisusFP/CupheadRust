// Render de Baroness von Bon Bon (LEVEL_BARONESS) en PC con formas de colores desde BaronessView.
#include "render.h"
#include <algorithm>
#include <cmath>

namespace
{
constexpr float PI_F = 3.14159265f;
constexpr float BARONESS_FLOOR_Y = -250.0f;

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
    constexpr int SEGS = 20;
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
    constexpr int SEGS = 20;
    SDL_FPoint pts[SEGS + 1];
    for (int i = 0; i <= SEGS; ++i)
    {
        float ang = (2.0f * PI_F * i) / SEGS;
        pts[i] = {cx + std::cos(ang) * sr, cy + std::sin(ang) * sr};
    }
    set_color(r, cr, cg, cb, ca);
    SDL_RenderDrawLinesF(r, pts, SEGS + 1);
}

void draw_sugarland_bg(SDL_Renderer *r, const BaronessView &v)
{
    // Cielo pastel de Sugarland
    set_color(r, 245, 204, 218);
    SDL_RenderClear(r);
    fill_rect_world(r, g_cam_x, 210.0f, 900.0f, 180.0f, 250, 224, 232);

    // Colinas de dulce al fondo
    fill_circle(r, -520.0f, -190.0f, 260.0f, 212, 166, 198);
    fill_circle(r, 0.0f, -210.0f, 240.0f, 226, 178, 206);
    fill_circle(r, 520.0f, -190.0f, 260.0f, 212, 166, 198);

    // Silueta del castillo cuando no esta en persecucion
    if (v.stage < 2)
    {
        fill_rect_world(r, 510.0f, 40.0f, 150.0f, 290.0f, 198, 134, 156);
        fill_rect_world(r, 480.0f, -135.0f, 70.0f, 115.0f, (v.gate == 3) ? 48 : 148, (v.gate == 3) ? 24 : 92, (v.gate == 3) ? 42 : 114);
        outline_rect_world(r, 510.0f, 40.0f, 150.0f, 290.0f, 128, 72, 92);
    }

    // Suelo de Sugarland (-250)
    fill_rect_world(r, 0.0f, BARONESS_FLOOR_Y - 120.0f, 1200.0f, 120.0f, 168, 98, 118);
    fill_rect_world(r, 0.0f, BARONESS_FLOOR_Y - 4.0f, 1200.0f, 4.0f, 246, 218, 228);

    // Limites de la arena (-700 .. 432)
    outline_rect_world(r, -134.0f, 40.0f, 566.0f, 290.0f, 160, 108, 128, 90);
}

void draw_shape(SDL_Renderer *r, const BaronessPiece &p, uint8_t cr, uint8_t cg, uint8_t cb, uint8_t ca = 255)
{
    if (p.circle)
    {
        fill_circle(r, p.x, p.y, p.half_w, cr, cg, cb, ca);
        outline_circle(r, p.x, p.y, p.half_w, p.pink ? 255 : 28, p.pink ? 190 : 18, p.pink ? 245 : 32, 230);
    }
    else
    {
        fill_rect_world(r, p.x, p.y, p.half_w, p.half_h, cr, cg, cb, ca);
        outline_rect_world(r, p.x, p.y, p.half_w, p.half_h, p.pink ? 255 : 28, p.pink ? 190 : 18, p.pink ? 245 : 32, 230);
    }
}

void draw_piece(SDL_Renderer *r, const BaronessPiece &p, bool flash)
{
    if (p.kind == 1) // Platform
    {
        fill_rect_world(r, p.x, p.y, p.half_w, p.half_h, 248, 232, 200);
        fill_rect_world(r, p.x, p.y + p.half_h - 6.0f, p.half_w, 6.0f, 228, 86, 124);
        outline_rect_world(r, p.x, p.y, p.half_w, p.half_h, 118, 64, 78);
        return;
    }
    if (p.kind == 5) // Husk
    {
        fill_circle(r, p.x, p.y, 44.0f, 160, 148, 158, 150);
        outline_circle(r, p.x, p.y, 44.0f, 235, 225, 235, 190);
        return;
    }

    uint8_t cr = 220, cg = 80, cb = 140, ca = 255;
    switch (p.kind)
    {
    case 2: // Baroness asomada
        cr = 232; cg = 72; cb = 118;
        break;
    case 3: // ChaseBaroness
        cr = 236; cg = 58; cb = 108;
        break;
    case 4: // CastleWall
        cr = 186; cg = 112; cb = 136; ca = 210;
        break;
    case 6: // Mini (1..5)
        switch (p.variant)
        {
        case 1: cr = 228; cg = 92; cb = 168; break;  // Gumball
        case 2: cr = 228; cg = 178; cb = 92; break;  // Waffle
        case 3: cr = 250; cg = 174; cb = 46; break;  // Candy Corn
        case 4: cr = 236; cg = 118; cb = 172; break; // Cupcake
        case 5: cr = 68; cg = 158; cb = 226; break;  // Jawbreaker
        default: cr = 210; cg = 90; cb = 130; break;
        }
        break;
    case 7: // MiniJawbreaker
        cr = 92; cg = 186; cb = 248;
        break;
    case 8: // MiniCandyCorn
        cr = 255; cg = 216; cb = 74;
        break;
    case 9: // Jellybean
        cr = p.pink ? 255 : 94; cg = p.pink ? 86 : 212; cb = p.pink ? 204 : 112;
        break;
    case 10: // Bunch
        cr = p.pink ? 255 : 244; cg = p.pink ? 74 : 122; cb = p.pink ? 196 : 158;
        break;
    case 11: // Gumball shot
        cr = p.pink ? 255 : 196; cg = p.pink ? 84 : 74; cb = p.pink ? 204 : 218;
        break;
    case 12: // Splash
        cr = 252; cg = 148; cb = 188;
        break;
    case 13: // TossedHead
        cr = 238; cg = 62; cb = 96;
        break;
    case 14: // Peppermint (parryable)
        cr = 255; cg = 72; cb = 186;
        break;
    default:
        break;
    }
    if (flash && (p.kind == 2 || p.kind == 3 || p.kind == 6))
    {
        cr = 255; cg = 255; cb = 255;
    }
    draw_shape(r, p, cr, cg, cb, ca);
}

void draw_baroness_bar(SDL_Renderer *r, const BaronessView &v)
{
    if (v.max_hp <= 0.0f)
        return;
    const float frac = std::max(0.0f, std::min(1.0f, v.hp / v.max_hp));
    const float w = 440.0f;
    const float h = 14.0f;
    const float x = (1280.0f - w) * 0.5f;
    const float y = 20.0f;
    set_color(r, 24, 14, 24, 225);
    SDL_FRect bg{x - 2.0f, y - 2.0f, w + 4.0f, h + 4.0f};
    SDL_RenderFillRectF(r, &bg);
    if (v.hit_flash > 0.0f)
        set_color(r, 255, 255, 255);
    else if (v.stage == 0)
        set_color(r, 238, 108, 152);
    else if (v.stage == 1)
        set_color(r, 244, 174, 86);
    else
        set_color(r, 214, 58, 92);
    SDL_FRect fg{x, y, w * frac, h};
    SDL_RenderFillRectF(r, &fg);
    set_color(r, 245, 224, 236);
    SDL_RenderDrawRectF(r, &bg);
}
} // namespace

void draw_baroness_world(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    g_cam_x = state.cam_x + state.shake_x;
    g_cam_y = state.shake_y;
    g_cam_zoom = 1.0f;

    BaronessView v = {};
    if (!baroness_view(&state, &v))
    {
        draw_sugarland_bg(r, v);
        return;
    }

    draw_sugarland_bg(r, v);

    const bool flash = v.hit_flash > 0.0f;
    for (uint16_t i = 0; i < v.n_pieces && i < BARONESS_MAX_PIECES; ++i)
        draw_piece(r, v.pieces[i], flash);

    draw_player_shadow(r, state, assets.cuphead);
    draw_vfx(r, state, assets, true);
    draw_player(r, state, assets.cuphead);
    draw_bullets(r, state, assets.cuphead);
    draw_vfx(r, state, assets, false);

    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
    draw_baroness_bar(r, v);
}
