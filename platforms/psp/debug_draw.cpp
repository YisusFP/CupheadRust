#include "debug_draw.h"
#include "render_anim.h"
#include <pspgu.h>
#include <cmath>
#include <cstdint>

static void gu_line(float x0, float y0, float x1, float y1, uint32_t abgr) {
    sceGuDisable(GU_TEXTURE_2D);
    GuColorVertex *v = (GuColorVertex *)sceGuGetMemory(2 * sizeof(GuColorVertex));
    v[0] = {abgr, x0, y0, 0.0f};
    v[1] = {abgr, x1, y1, 0.0f};
    sceGuDrawArray(GU_LINES, GU_COLOR_8888 | GU_VERTEX_32BITF | GU_TRANSFORM_2D, 2, nullptr, v);
    sceGuEnable(GU_TEXTURE_2D);
}

static void draw_circle_px(float cx, float cy, float rad_px, uint32_t abgr) {
    static bool lut_init = false;
    static float cos_lut[29];
    static float sin_lut[29];
    if (!lut_init) {
        for (int i = 0; i <= 28; ++i) {
            float a = (2.0f * 3.14159265f * (float)i) / 28.0f;
            cos_lut[i] = std::cos(a);
            sin_lut[i] = std::sin(a);
        }
        lut_init = true;
    }

    sceGuDisable(GU_TEXTURE_2D);
    GuColorVertex *v = (GuColorVertex *)sceGuGetMemory(56 * sizeof(GuColorVertex));
    for (int i = 0; i < 28; ++i) {
        v[i * 2 + 0] = {abgr, cx + cos_lut[i] * rad_px,     cy + sin_lut[i] * rad_px,     0.0f};
        v[i * 2 + 1] = {abgr, cx + cos_lut[i + 1] * rad_px, cy + sin_lut[i + 1] * rad_px, 0.0f};
    }
    sceGuDrawArray(GU_LINES, GU_COLOR_8888 | GU_VERTEX_32BITF | GU_TRANSFORM_2D, 56, nullptr, v);
    sceGuEnable(GU_TEXTURE_2D);
}

static void draw_rotated_box(float cx, float cy, float hw, float hh,
                             float fx, float fy, uint32_t abgr) {
    float rx = -fy, ry = fx;
    float wx[4] = {cx + fx * hw + rx * hh, cx + fx * hw - rx * hh,
                   cx - fx * hw - rx * hh, cx - fx * hw + rx * hh};
    float wy[4] = {cy + fy * hw + ry * hh, cy + fy * hw - ry * hh,
                   cy - fy * hw - ry * hh, cy - fy * hw + ry * hh};
    for (int i = 0; i < 4; ++i) {
        int j = (i + 1) & 3;
        gu_line(to_screen_fx(wx[i]), to_screen_fy(wy[i]),
                to_screen_fx(wx[j]), to_screen_fy(wy[j]), abgr);
    }
}

void draw_debug_overlay(const GameState &state) {
    float pcy, phh;
    if (state.dash_timer > 0.0f || state.ducking) {
        pcy = state.y + 25.0f;
        phh = 17.5f;
    } else if (!state.grounded) {
        pcy = state.y + 57.0f;
        phh = 25.0f;
    } else {
        pcy = state.y + 62.0f;
        phh = 52.5f;
    }
    float pl = to_screen_fx(state.x - 25.0f);
    float pt = to_screen_fy(pcy + phh);
    float pw = to_screen_fx(state.x + 25.0f) - pl;
    float ph = to_screen_fy(pcy - phh) - pt;
    draw_box(pl, pt, pw, ph, 0xFF50FF50u);

    if (state.parry_timer > 0.0f) {
        float pcx = to_screen_fx(state.x);
        float pcy_px = to_screen_fy(pcy);
        float pr_px = to_screen_fx(state.x + 70.0f) - pcx;
        draw_circle_px(pcx, pcy_px, pr_px, 0xFFDC50FFu);
    }

    bool boss_vuln = state.enemy.alive && state.enemy.anim_id != 4 &&
                     state.enemy.anim_id != 5 && state.enemy.anim_id != 7;
    if (boss_vuln) {
        const Enemy &e = state.enemy;
        if (e.phase >= 1) {
            float r_px = to_screen_fx(e.x + e.half_w) - to_screen_fx(e.x);
            draw_circle_px(to_screen_fx(e.x), to_screen_fy(e.y), r_px, 0xFF00FFFFu);
        } else {
            float el = to_screen_fx(e.x - e.half_w);
            float et = to_screen_fy(e.y + e.half_h);
            float ew = to_screen_fx(e.x + e.half_w) - el;
            float eh = to_screen_fy(e.y - e.half_h) - et;
            draw_box(el, et, ew, eh, 0xFF00FFFFu);
        }

        if (e.hp > 0.0f && e.max_hp > 0.0f) {
            float left = to_screen_fx(e.x - e.half_w);
            float top = to_screen_fy(e.y + e.half_h);
            float w = to_screen_fx(e.x + e.half_w) - left;
            draw_rect(left, top - 10.0f, w, 5.0f, 0xFF282828u);
            float hp_w = w * (e.hp / e.max_hp);
            if (hp_w < 0.0f) hp_w = 0.0f;
            draw_rect(left, top - 10.0f, hp_w, 5.0f, 0xFF50DC50u);
        }
    }

    if (state.veggies.radish.active && !state.veggies.radish.dead) {
        float off_x = (state.veggies.radish.facing < 0) ? -1.3f : 1.3f;
        float rcx = state.veggies.radish.x + off_x;
        float rcy = state.veggies.radish.y - 26.4f;
        float rl = to_screen_fx(rcx - 34.2f);
        float rt = to_screen_fy(rcy + 58.6f);
        float rw = to_screen_fx(rcx + 34.2f) - rl;
        float rh = to_screen_fy(rcy - 58.6f) - rt;
        draw_box(rl, rt, rw, rh, 0xFF00C8FFu);
    }

    for (int i = 0; i < MAX_ENEMY_BULLETS; ++i) {
        const EnemyBullet &eb = state.enemy_Bullets[i];
        if (!eb.active || eb.kind == 4) continue;
        uint32_t abgr = eb.parryable ? 0xFFDC50FFu : 0xFF3C3CFFu;
        if (eb.kind == 2) {
            float spd = std::sqrt(eb.vx * eb.vx + eb.vy * eb.vy);
            float fx = (spd > 1.0f) ? (eb.vx / spd) : 0.0f;
            float fy = (spd > 1.0f) ? (eb.vy / spd) : -1.0f;
            draw_rotated_box(eb.x + 15.0f * fx, eb.y + 15.0f * fy, 50.0f, 25.0f, fx, fy, abgr);
        } else {
            bool intro_ring = (eb.kind == 3 && eb.anim_time < 0.25f);
            float cx = (eb.kind == 3 && !intro_ring) ? (eb.x - 5.0f) : eb.x;
            float cy = (eb.kind == 1) ? (eb.y - 13.0f) : (eb.kind == 3 && !intro_ring) ? (eb.y + 3.0f) : eb.y;
            float rad = (eb.kind == 0) ? 50.0f : (eb.kind == 1) ? 20.0f
                                                                 : (intro_ring ? (10.0f + 120.0f * eb.anim_time) : 60.0f);
            float px = to_screen_fx(cx);
            draw_circle_px(px, to_screen_fy(cy), to_screen_fx(cx + rad) - px, abgr);
        }
    }
}
