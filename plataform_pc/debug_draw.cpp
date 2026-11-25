#include "debug_draw.h"
#include "render.h"
#include <cmath>

static void draw_circle(SDL_Renderer *r, int cx, int cy, float rad_px, Uint8 cr, Uint8 cg, Uint8 cb)
{
    static bool lut_init = false;
    static float cos_lut[29];
    static float sin_lut[29];
    if (!lut_init)
    {
        for (int i = 0; i <= 28; i++)
        {
            float a = (2.0f * 3.14159265f * (float)i) / 28.0f;
            cos_lut[i] = std::cosf(a);
            sin_lut[i] = std::sinf(a);
        }
        lut_init = true;
    }

    SDL_SetRenderDrawColor(r, cr, cg, cb, 255);
    for (int i = 0; i < 28; i++)
    {
        SDL_RenderDrawLine(r, cx + (int)(cos_lut[i] * rad_px), cy + (int)(sin_lut[i] * rad_px),
                           cx + (int)(cos_lut[i + 1] * rad_px), cy + (int)(sin_lut[i + 1] * rad_px));
    }
}

static void draw_rotated_box(SDL_Renderer *r, float cx, float cy, float hw, float hh,
                             float fx, float fy, Uint8 cr, Uint8 cg, Uint8 cb)
{
    float rx = -fy, ry = fx;
    float wx[4] = {cx + fx * hw + rx * hh, cx + fx * hw - rx * hh, cx - fx * hw - rx * hh, cx - fx * hw + rx * hh};
    float wy[4] = {cy + fy * hw + ry * hh, cy + fy * hw - ry * hh, cy - fy * hw - ry * hh, cy - fy * hw + ry * hh};
    SDL_SetRenderDrawColor(r, cr, cg, cb, 255);
    for (int i = 0; i < 4; i++)
    {
        int j = (i + 1) & 3;
        SDL_RenderDrawLine(r, to_screen_x(wx[i]), to_screen_y(wy[i]),
                           to_screen_x(wx[j]), to_screen_y(wy[j]));
    }
}

void draw_debug_overlay(SDL_Renderer *r, const GameState &state)
{
    // Hitbox exacta de Cuphead (verde) y círculo de parry (magenta)
    float pcy, phh;
    if (state.dash_timer > 0.0f || state.ducking)
    {
        pcy = state.y + 25.0f;
        phh = 17.5f;
    }
    else if (!state.grounded)
    {
        pcy = state.y + 57.0f;
        phh = 25.0f;
    }
    else
    {
        pcy = state.y + 62.0f;
        phh = 52.5f;
    }
    int pl = to_screen_x(state.x - 25.0f), pt = to_screen_y(pcy + phh);
    int pw = to_screen_x(state.x + 25.0f) - pl, ph = to_screen_y(pcy - phh) - pt;
    draw_box(r, pl, pt, pw, ph, 80, 255, 80);

    if (state.parry_timer > 0.0f)
    {
        int pcx = to_screen_x(state.x);
        int pcy_px = to_screen_y(pcy);
        float pr_px = (float)(to_screen_x(state.x + 70.0f) - pcx);
        draw_circle(r, pcx, pcy_px, pr_px, 255, 80, 220);
    }

    // Hitbox y barra de vida del jefe (solo visibles en modo debug F1 / H)
    bool boss_vuln = state.enemy.alive && state.enemy.anim_id != 4 && state.enemy.anim_id != 5 && state.enemy.anim_id != 7;
    if (boss_vuln)
    {
        const Enemy &e = state.enemy;
        if (e.phase >= 1)
        {
            float r_px = (float)(to_screen_x(e.x + e.half_w) - to_screen_x(e.x));
            draw_circle(r, to_screen_x(e.x), to_screen_y(e.y), r_px, 255, 255, 0);
        }
        else
        {
            int el = to_screen_x(e.x - e.half_w), et = to_screen_y(e.y + e.half_h);
            int ew = to_screen_x(e.x + e.half_w) - el, eh = to_screen_y(e.y - e.half_h) - et;
            draw_box(r, el, et, ew, eh, 255, 255, 0);
        }

        if (e.hp > 0.0f && e.max_hp > 0.0f)
        {
            int left = to_screen_x(e.x - e.half_w);
            int top = to_screen_y(e.y + e.half_h);
            int w = to_screen_x(e.x + e.half_w) - left;
            draw_rect(r, left, top - 10, w, 5, 40, 40, 40);
            int hp_w = (int)(w * (e.hp / e.max_hp));
            if (hp_w < 0)
                hp_w = 0;
            draw_rect(r, left, top - 10, hp_w, 5, 80, 220, 80);
        }
    }

    if (state.veggies.radish.active && !state.veggies.radish.dead)
    {
        float off_x = (state.veggies.radish.facing < 0) ? -1.3f : 1.3f;
        float rcx = state.veggies.radish.x + off_x;
        float rcy = state.veggies.radish.y - 26.4f;
        int rl = to_screen_x(rcx - 34.2f), rt = to_screen_y(rcy + 58.6f);
        int rw = to_screen_x(rcx + 34.2f) - rl, rh = to_screen_y(rcy - 58.6f) - rt;
        draw_box(r, rl, rt, rw, rh, 255, 200, 0);
    }

    for (int i = 0; i < MAX_ENEMY_BULLETS; i++)
    {
        const EnemyBullet &eb = state.enemy_Bullets[i];
        if (!eb.active || eb.kind == 4)
            continue;
        Uint8 cr = 255, cg = eb.parryable ? 80 : 60, cb = eb.parryable ? 220 : 60;
        if (eb.kind == 2)
        {
            float spd = std::sqrtf(eb.vx * eb.vx + eb.vy * eb.vy);
            float fx = (spd > 1.0f) ? (eb.vx / spd) : 0.0f;
            float fy = (spd > 1.0f) ? (eb.vy / spd) : -1.0f;
            draw_rotated_box(r, eb.x + 15.0f * fx, eb.y + 15.0f * fy, 50.0f, 25.0f, fx, fy, cr, cg, cb);
        }
        else
        {
            bool intro_ring = (eb.kind == 3 && eb.anim_time < 0.25f);
            float cx = (eb.kind == 3 && !intro_ring) ? (eb.x - 5.0f) : eb.x;
            float cy = (eb.kind == 1) ? (eb.y - 13.0f) : (eb.kind == 3 && !intro_ring) ? (eb.y + 3.0f) : eb.y;
            float rad = (eb.kind == 0) ? 50.0f
                      : (eb.kind == 1) ? 20.0f
                                       : (intro_ring ? (10.0f + 120.0f * eb.anim_time) : 60.0f);
            int px = to_screen_x(cx);
            draw_circle(r, px, to_screen_y(cy), (float)(to_screen_x(cx + rad) - px), cr, cg, cb);
        }
    }
}
