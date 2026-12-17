#include "render_anim.h"
#include "debug_draw.h"
#include <pspdisplay.h>
#include <pspgu.h>
#include <cmath>
#include <cstdint>

float g_cam_x = 0.0f;
float g_cam_y = 0.0f;

static unsigned int __attribute__((aligned(16))) g_gu_list[65536];
static void *g_fbp0 = nullptr;
static void *g_fbp1 = nullptr;
static const uint16_t *g_bound_pixels = nullptr;
static int g_bound_psm = -1;

void render_init() {
    g_fbp0 = guGetStaticVramBuffer(512, 272, GU_PSM_5650);
    g_fbp1 = guGetStaticVramBuffer(512, 272, GU_PSM_5650);

    sceGuInit();
    sceGuStart(GU_DIRECT, g_gu_list);
    sceGuDrawBuffer(GU_PSM_5650, g_fbp0, 512);
    sceGuDispBuffer(480, 272, g_fbp1, 512);
    sceGuOffset(2048 - 240, 2048 - 136);
    sceGuViewport(2048, 2048, 480, 272);
    sceGuScissor(0, 0, 480, 272);
    sceGuEnable(GU_SCISSOR_TEST);
    sceGuDisable(GU_CULL_FACE);
    sceGuDisable(GU_DEPTH_TEST);
    sceGuDepthMask(GU_TRUE);
    sceGuEnable(GU_TEXTURE_2D);
    sceGuEnable(GU_BLEND);
    sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_ONE_MINUS_SRC_ALPHA, 0, 0);
    sceGuTexFilter(GU_NEAREST, GU_NEAREST);
    sceGuTexWrap(GU_CLAMP, GU_CLAMP);
    sceGuTexFunc(GU_TFX_MODULATE, GU_TCC_RGBA);
    sceGuClearColor(0xFF000000u);
    sceGuClear(GU_COLOR_BUFFER_BIT);
    sceGuFinish();
    sceGuSync(GU_SYNC_FINISH, GU_SYNC_WHAT_DONE);
    sceGuSwapBuffers();

    sceGuStart(GU_DIRECT, g_gu_list);
    sceGuClear(GU_COLOR_BUFFER_BIT);
    sceGuClearColor(0xFFE0D4A8u);
    sceGuFinish();
    sceGuSync(GU_SYNC_FINISH, GU_SYNC_WHAT_DONE);

    sceDisplayWaitVblankStart();
    sceGuDisplay(GU_TRUE);
}

void render_shutdown() {
    sceGuTerm();
}

void gu_bind_slice(const TextureSlice &slice, int psm) {
    if (g_bound_pixels == slice.pixels && g_bound_psm == psm) return;
    g_bound_pixels = slice.pixels;
    g_bound_psm = psm;
    sceGuTexMode(psm, 0, 0, 0);
    sceGuTexImage(0, slice.tw, slice.th, slice.tw, slice.pixels);
    sceGuTexFunc(GU_TFX_MODULATE, GU_TCC_RGBA);
    sceGuTexFilter(GU_NEAREST, GU_NEAREST);
    sceGuTexWrap(GU_CLAMP, GU_CLAMP);
}

void gu_draw_quad_uv(const TextureSlice &slice, int psm,
                     float u0, float v0, float u1, float v1,
                     float x, float y, float w, float h,
                     bool flip_x, bool flip_y, uint32_t color) {
    if (!slice.pixels || w <= 0.0f || h <= 0.0f) return;
    gu_bind_slice(slice, psm);

    if (flip_x) { float tmp = u0; u0 = u1; u1 = tmp; }
    if (flip_y) { float tmp = v0; v0 = v1; v1 = tmp; }

    GuTexVertex *v = (GuTexVertex *)sceGuGetMemory(6 * sizeof(GuTexVertex));
    float x1 = x + w;
    float y1 = y + h;

    v[0] = {u0, v0, color, x,  y,  0.0f};
    v[1] = {u1, v0, color, x1, y,  0.0f};
    v[2] = {u1, v1, color, x1, y1, 0.0f};
    v[3] = {u0, v0, color, x,  y,  0.0f};
    v[4] = {u1, v1, color, x1, y1, 0.0f};
    v[5] = {u0, v1, color, x,  y1, 0.0f};

    sceGuDrawArray(GU_TRIANGLES,
                   GU_TEXTURE_32BITF | GU_COLOR_8888 | GU_VERTEX_32BITF | GU_TRANSFORM_2D,
                   6, nullptr, v);
}

void gu_draw_quad_rot_center(const TextureSlice &slice, int psm,
                             float u0, float v0, float u1, float v1,
                             float x, float y, float w, float h,
                             float angle_deg, bool flip_x, bool flip_y, uint32_t color) {
    if (!slice.pixels || w <= 0.0f || h <= 0.0f) return;
    gu_bind_slice(slice, psm);

    if (flip_x) { float tmp = u0; u0 = u1; u1 = tmp; }
    if (flip_y) { float tmp = v0; v0 = v1; v1 = tmp; }

    float cx = x + w * 0.5f;
    float cy = y + h * 0.5f;
    float rad = angle_deg * 0.0174532925f;
    float c = std::cos(rad);
    float s = std::sin(rad);

    auto rx = [&](float px, float py) { return cx + (px - cx) * c - (py - cy) * s; };
    auto ry = [&](float px, float py) { return cy + (px - cx) * s + (py - cy) * c; };

    float x0 = x, y0 = y, x1 = x + w, y1 = y + h;
    GuTexVertex *v = (GuTexVertex *)sceGuGetMemory(6 * sizeof(GuTexVertex));
    v[0] = {u0, v0, color, rx(x0, y0), ry(x0, y0), 0.0f};
    v[1] = {u1, v0, color, rx(x1, y0), ry(x1, y0), 0.0f};
    v[2] = {u1, v1, color, rx(x1, y1), ry(x1, y1), 0.0f};
    v[3] = {u0, v0, color, rx(x0, y0), ry(x0, y0), 0.0f};
    v[4] = {u1, v1, color, rx(x1, y1), ry(x1, y1), 0.0f};
    v[5] = {u0, v1, color, rx(x0, y1), ry(x0, y1), 0.0f};

    sceGuDrawArray(GU_TRIANGLES,
                   GU_TEXTURE_32BITF | GU_COLOR_8888 | GU_VERTEX_32BITF | GU_TRANSFORM_2D,
                   6, nullptr, v);
}

void draw_rect(float x, float y, float w, float h, uint32_t abgr) {
    sceGuDisable(GU_TEXTURE_2D);
    GuColorVertex *v = (GuColorVertex *)sceGuGetMemory(6 * sizeof(GuColorVertex));
    v[0] = {abgr, x,     y,     0.0f};
    v[1] = {abgr, x + w, y,     0.0f};
    v[2] = {abgr, x + w, y + h, 0.0f};
    v[3] = {abgr, x,     y,     0.0f};
    v[4] = {abgr, x + w, y + h, 0.0f};
    v[5] = {abgr, x,     y + h, 0.0f};
    sceGuDrawArray(GU_TRIANGLES, GU_COLOR_8888 | GU_VERTEX_32BITF | GU_TRANSFORM_2D, 6, nullptr, v);
    sceGuEnable(GU_TEXTURE_2D);
}

void draw_box(float x, float y, float w, float h, uint32_t abgr) {
    sceGuDisable(GU_TEXTURE_2D);
    GuColorVertex *v = (GuColorVertex *)sceGuGetMemory(8 * sizeof(GuColorVertex));
    float x1 = x + w, y1 = y + h;
    v[0] = {abgr, x,  y,  0.0f}; v[1] = {abgr, x1, y,  0.0f};
    v[2] = {abgr, x1, y,  0.0f}; v[3] = {abgr, x1, y1, 0.0f};
    v[4] = {abgr, x1, y1, 0.0f}; v[5] = {abgr, x,  y1, 0.0f};
    v[6] = {abgr, x,  y1, 0.0f}; v[7] = {abgr, x,  y,  0.0f};
    sceGuDrawArray(GU_LINES, GU_COLOR_8888 | GU_VERTEX_32BITF | GU_TRANSFORM_2D, 8, nullptr, v);
    sceGuEnable(GU_TEXTURE_2D);
}

void draw_layer(const Texture2D &tex, float x, float y, float w, float h) {
    if (tex.slice_count <= 0 || !tex.slices[0].pixels || tex.w <= 0 || tex.h <= 0) return;
    int nx = (tex.w > 512) ? 2 : 1;
    int ny = tex.slice_count / nx;
    int idx = 0;
    float y_cur = y;
    for (int sy_i = 0; sy_i < ny; ++sy_i) {
        float dh = (sy_i == ny - 1) ? (y + h - y_cur) : (h * ((float)tex.slices[idx].h / (float)tex.h));
        float x_cur = x;
        for (int sx_i = 0; sx_i < nx; ++sx_i) {
            const TextureSlice &sl = tex.slices[idx++];
            float dw = (sx_i == nx - 1) ? (x + w - x_cur) : (w * ((float)sl.w / (float)tex.w));
            gu_draw_quad_uv(sl, tex.psm,
                            0.0f, 0.0f, (float)sl.w, (float)sl.h,
                            x_cur, y_cur, dw, dh, false, false, 0xFFFFFFFFu);
            x_cur += dw;
        }
        y_cur += dh;
    }
}

void render_frame(const GameState &state, const Assets &assets, bool show_debug) {
    g_cam_x = state.cam_x + state.shake_x;
    g_cam_y = state.shake_y;
    g_bound_pixels = nullptr;
    g_bound_psm = -1;

    sceGuStart(GU_DIRECT, g_gu_list);
    sceGuEnable(GU_TEXTURE_2D);
    sceGuEnable(GU_BLEND);
    sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_ONE_MINUS_SRC_ALPHA, 0, 0);
    sceGuClear(GU_COLOR_BUFFER_BIT);

    float shake_sy = g_cam_y * 0.375f;
    float sky_x  = to_screen_fx(-700.0f + state.cam_x * 0.90f);
    float far_x  = to_screen_fx(-700.0f + state.cam_x * 0.38f);
    float back_x = to_screen_fx(-700.0f + state.cam_x * 0.18f);
    float mid_x  = to_screen_fx(-700.0f);
    float fg_x   = to_screen_fx(-700.0f - state.cam_x * 0.30f);

    draw_layer(assets.sky, sky_x, shake_sy, (float)assets.sky.w, (float)assets.sky.h);
    draw_layer(assets.far, far_x, 272.0f - (float)assets.far.h + shake_sy,
               (float)assets.far.w, (float)assets.far.h);
    draw_layer(assets.bg, back_x, 272.0f - (float)assets.bg.h + shake_sy,
               (float)assets.bg.w, (float)assets.bg.h);

    draw_bg_carrots(state, assets);
    if (state.enemy.phase == 2) {
        draw_enemy(state, assets);
    }

    draw_layer(assets.mid, mid_x, 272.0f - (float)assets.mid.h + shake_sy,
               (float)assets.mid.w, (float)assets.mid.h);

    if (state.enemy.phase < 2) {
        draw_enemy(state, assets);
    }
    draw_radish(state, assets);
    draw_player_shadow(state, assets.cuphead);
    draw_vfx(state, assets, true);
    draw_player(state, assets.cuphead);
    draw_bullets(state, assets.cuphead);
    draw_enemy_bullet(state, assets);
    draw_vfx(state, assets, false);

    float fg_y = 272.0f - (float)assets.fg.h + shake_sy;
    if (shake_sy < 0.0f) {
        draw_rect(0.0f, 272.0f + shake_sy, 480.0f, -shake_sy + 2.0f, 0xFF0E1420u);
    }
    draw_layer(assets.fg, fg_x, fg_y, (float)assets.fg.w, (float)assets.fg.h);

    draw_hud(state, assets.hud);
    if (show_debug) {
        draw_debug_overlay(state);
    }

    sceGuFinish();
    sceGuSync(GU_SYNC_FINISH, GU_SYNC_WHAT_DONE);
    sceDisplayWaitVblankStart();
    sceGuSwapBuffers();
}
