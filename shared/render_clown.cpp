// Render de Beppi the Clown (LEVEL_CLOWN) en PC con formas de colores desde ClownView.
#include "render.h"
#include <algorithm>
#include <cmath>

namespace
{
constexpr float PI_F = 3.14159265f;
constexpr float CLOWN_FLOOR_Y = -210.0f;
constexpr float CLOWN_TRACK_Y = -156.0f;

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

void outline_circle(SDL_Renderer *r, float wx, float wy, float rad,
                    uint8_t cr, uint8_t cg, uint8_t cb, uint8_t ca = 255)
{
    const float cx = to_screen_fx(wx);
    const float cy = to_screen_fy(wy);
    const float sr = std::max(1.0f, rad * g_cam_zoom);
    constexpr int SEGS = 24;
    SDL_FPoint pts[SEGS + 1];
    for (int i = 0; i <= SEGS; ++i)
    {
        const float a = (float)i * (2.0f * PI_F / (float)SEGS);
        pts[i] = {cx + std::cos(a) * sr, cy + std::sin(a) * sr};
    }
    set_color(r, cr, cg, cb, ca);
    SDL_RenderDrawLinesF(r, pts, SEGS + 1);
}

void draw_fairground_bg(SDL_Renderer *r, const ClownView &v)
{
    set_color(r, 24, 21, 40);
    SDL_RenderClear(r);

    // Franjas de carpa suaves
    for (int i = -6; i <= 6; ++i)
    {
        if (i % 2 == 0)
            continue;
        fill_rect_world(r, (float)i * 120.0f, 80.0f, 60.0f, 340.0f, 34, 28, 56, 170);
    }

    // Riel de la montana rusa (fondo de referencia)
    set_color(r, 70, 62, 92, 160);
    const float track_sy = to_screen_fy(CLOWN_TRACK_Y);
    SDL_RenderDrawLineF(r, 0.0f, track_sy, 1280.0f, track_sy);
    SDL_RenderDrawLineF(r, 0.0f, track_sy + 6.0f, 1280.0f, track_sy + 6.0f);

    // Suelo de scene_level_clown (-210)
    const float floor_sy = to_screen_fy(CLOWN_FLOOR_Y);
    set_color(r, 56, 46, 68);
    SDL_FRect fl{0.0f, floor_sy, 1280.0f, 720.0f - floor_sy + 4.0f};
    SDL_RenderFillRectF(r, &fl);
    set_color(r, 175, 148, 200);
    SDL_RenderDrawLineF(r, 0.0f, floor_sy, 1280.0f, floor_sy);

    // Semaforo de aviso del tren
    const bool blink = ((int)(v.phase_t * 8.0f) & 1) == 0;
    fill_rect_world(r, 580.0f, 255.0f, 18.0f, 36.0f, 36, 36, 44, 230);
    outline_rect_world(r, 580.0f, 255.0f, 18.0f, 36.0f, 150, 150, 175, 220);
    if (v.train_lights)
    {
        fill_circle(r, 580.0f, 272.0f, 10.0f, 255, blink ? 70 : 190, 48, 245);
        fill_circle(r, 580.0f, 238.0f, 10.0f, 255, blink ? 225 : 90, 64, 245);
    }
    else
    {
        fill_circle(r, 580.0f, 272.0f, 9.0f, 70, 34, 34, 200);
        fill_circle(r, 580.0f, 238.0f, 9.0f, 70, 64, 34, 200);
    }
}

void draw_boss_piece(SDL_Renderer *r, const ClownPiece &p, uint8_t stage)
{
    uint8_t cr = 224, cg = 68, cb = 74;    // Fase 0: coche chocon
    if (stage == 1) { cr = 72; cg = 188; cb = 226; }      // Fase 1: globo
    else if (stage == 2) { cr = 182; cg = 104; cb = 228; } // Fase 2: caballo
    else if (stage == 3) { cr = 236; cg = 182; cb = 64; }  // Fase 3: carrusel
    if (p.flash) { cr = 255; cg = 255; cb = 255; }
    const uint8_t alpha = (stage == 1) ? 165 : 210;
    if (p.circle)
    {
        fill_circle(r, p.x, p.y, p.half_w, cr, cg, cb, p.flash ? 230 : alpha);
        outline_circle(r, p.x, p.y, p.half_w, 255, 245, 235, 235);
    }
    else
    {
        fill_rect_world(r, p.x, p.y, p.half_w, p.half_h, cr, cg, cb, p.flash ? 230 : alpha);
        outline_rect_world(r, p.x, p.y, p.half_w, p.half_h, 255, 245, 235, 235);
    }
}

void draw_piece(SDL_Renderer *r, const ClownPiece &p, uint8_t stage)
{
    switch (p.kind)
    {
    case CLOWN_PIECE_BOSS:
        draw_boss_piece(r, p, stage);
        break;
    case CLOWN_PIECE_SEAT:
        fill_rect_world(r, p.x, p.y - 10.0f, p.half_w, 10.0f, 154, 112, 58, 240);
        fill_rect_world(r, p.x, p.y - 2.0f, p.half_w, 3.0f, 250, 214, 96);
        break;
    case CLOWN_PIECE_TRAIN_CAR:
        fill_rect_world(r, p.x, p.y - 16.0f, p.half_w, 16.0f, 68, 86, 128, 235);
        fill_rect_world(r, p.x, p.y - 2.0f, p.half_w, 3.0f, 155, 215, 250);
        break;
    case CLOWN_PIECE_TRAIN_ENGINE:
        fill_rect_world(r, p.x, p.y, p.half_w, p.half_h, 190, 52, 60, 225);
        outline_rect_world(r, p.x, p.y, p.half_w, p.half_h, 255, 210, 120, 240);
        break;
    case CLOWN_PIECE_TRAIN_RIDER:
        fill_rect_world(r, p.x, p.y, p.half_w, p.half_h, 236, 132, 54, 215);
        outline_rect_world(r, p.x, p.y, p.half_w, p.half_h, 255, 230, 180, 235);
        break;
    case CLOWN_PIECE_TRAIN_NOSE:
        fill_rect_world(r, p.x, p.y, p.half_w, p.half_h, 255, 92, 196, 245);
        outline_rect_world(r, p.x, p.y, p.half_w, p.half_h, 255, 240, 250, 255);
        break;
    case CLOWN_PIECE_DUCK:
    case CLOWN_PIECE_DUCK_HEAD:
    {
        const uint8_t alpha = (p.t > 0.0f) ? 95 : 230;
        const uint8_t cr = p.pink ? 255 : 244;
        const uint8_t cg = p.pink ? 96 : 212;
        const uint8_t cb = p.pink ? 196 : 64;
        if (p.circle)
        {
            fill_circle(r, p.x, p.y, p.half_w, cr, cg, cb, alpha);
            outline_circle(r, p.x, p.y, p.half_w, 255, 250, 230, alpha);
        }
        else
        {
            fill_rect_world(r, p.x, p.y, p.half_w, p.half_h, cr, cg, cb, alpha);
            outline_rect_world(r, p.x, p.y, p.half_w, p.half_h, 255, 250, 230, alpha);
        }
        break;
    }
    case CLOWN_PIECE_BULB:
        fill_circle(r, p.x, p.y, std::max(8.0f, p.half_w), 255, 240, 120, 245);
        fill_circle(r, p.x, p.y, std::max(4.0f, p.half_w * 0.45f), 255, 255, 245, 255);
        break;
    case CLOWN_PIECE_DOG:
    {
        uint8_t cr = p.pink ? 255 : 74;
        uint8_t cg = p.pink ? 96 : 216;
        uint8_t cb = p.pink ? 196 : 168;
        if (p.flash) { cr = 255; cg = 255; cb = 255; }
        fill_circle(r, p.x, p.y, p.half_w, cr, cg, cb, 230);
        outline_circle(r, p.x, p.y, p.half_w, 240, 255, 248, 240);
        break;
    }
    case CLOWN_PIECE_PENGUIN:
    {
        uint8_t cr = p.flash ? 255 : 138;
        uint8_t cg = p.flash ? 255 : 112;
        uint8_t cb = p.flash ? 255 : 220;
        fill_rect_world(r, p.x, p.y, p.half_w, p.half_h, cr, cg, cb, 235);
        outline_rect_world(r, p.x, p.y, p.half_w, p.half_h, 240, 235, 255, 240);
        break;
    }
    case CLOWN_PIECE_GREEN_SHOE:
        fill_circle(r, p.x, p.y, p.half_w, 72, 232, 112, 240);
        outline_circle(r, p.x, p.y, p.half_w, 225, 255, 230, 250);
        break;
    case CLOWN_PIECE_GOLD_SHOE:
        fill_circle(r, p.x, p.y, p.half_w, 255, 206, 64, 245);
        outline_circle(r, p.x, p.y, p.half_w, 255, 250, 220, 255);
        break;
    case CLOWN_PIECE_BASEBALL:
        fill_circle(r, p.x, p.y, p.half_w, 248, 248, 248, 250);
        outline_circle(r, p.x, p.y, p.half_w, 228, 68, 68, 255);
        break;
    default:
        break;
    }
}

void draw_clown_bar(SDL_Renderer *r, const ClownView &v)
{
    if (v.max_hp <= 0.0f)
        return;
    const float frac = std::max(0.0f, std::min(1.0f, v.hp / v.max_hp));
    const float w = 440.0f;
    const float h = 14.0f;
    const float x = (1280.0f - w) * 0.5f;
    const float y = 20.0f;
    set_color(r, 18, 16, 28, 225);
    SDL_FRect bg{x - 2.0f, y - 2.0f, w + 4.0f, h + 4.0f};
    SDL_RenderFillRectF(r, &bg);
    if (v.hit_flash > 0.0f)
        set_color(r, 255, 255, 255);
    else if (v.stage == 0)
        set_color(r, 224, 68, 74);
    else if (v.stage == 1)
        set_color(r, 72, 188, 226);
    else if (v.stage == 2)
        set_color(r, 182, 104, 228);
    else
        set_color(r, 236, 182, 64);
    SDL_FRect fg{x, y, w * frac, h};
    SDL_RenderFillRectF(r, &fg);
    set_color(r, 220, 220, 238);
    SDL_RenderDrawRectF(r, &bg);
}
} // namespace

void draw_clown_world(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    g_cam_x = state.cam_x + state.shake_x;
    g_cam_y = state.shake_y;
    g_cam_zoom = 1.0f;

    ClownView v = {};
    if (!clown_view(&state, &v))
    {
        draw_fairground_bg(r, v);
        return;
    }

    draw_fairground_bg(r, v);

    // Silueta tenue durante la transicion cuando no hay piezas Boss
    if (v.transition > 0.0f && !v.dead)
    {
        fill_circle(r, v.x, v.y, 70.0f, 200, 190, 225, 90);
        outline_circle(r, v.x, v.y, 70.0f, 240, 235, 255, 160);
    }

    for (uint16_t i = 0; i < v.n_pieces && i < CLOWN_MAX_PIECES; ++i)
        draw_piece(r, v.pieces[i], v.stage);

    draw_player_shadow(r, state, assets.cuphead);
    draw_vfx(r, state, assets, true);
    draw_player(r, state, assets.cuphead);
    draw_bullets(r, state, assets.cuphead);
    draw_vfx(r, state, assets, false);

    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
    draw_clown_bar(r, v);
}
