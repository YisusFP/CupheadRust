#pragma once
#include "atlas_types.h"
#include "render.h"
#include <pspgu.h>
#include <cstdint>

struct GuTexVertex {
    float u, v;
    uint32_t color;
    float x, y, z;
};

struct GuColorVertex {
    uint32_t color;
    float x, y, z;
};

void gu_bind_slice(const TextureSlice &slice, int psm);
void gu_draw_quad_uv(const TextureSlice &slice, int psm,
                     float u0, float v0, float u1, float v1,
                     float x, float y, float w, float h,
                     bool flip_x, bool flip_y, uint32_t color);
void gu_draw_quad_rot_center(const TextureSlice &slice, int psm,
                             float u0, float v0, float u1, float v1,
                             float x, float y, float w, float h,
                             float angle_deg, bool flip_x, bool flip_y, uint32_t color);

inline int ping_pong_frame(int step, int count) {
    if (count <= 1) return 0;
    int cycle = (count - 1) * 2;
    int pos = step % cycle;
    return (pos < count) ? pos : (cycle - pos);
}

inline int pick_anim_frame(const SpriteAnimDef &anim, float time, bool ping_pong) {
    int step = (time > 0.0f) ? (int)(time * anim.fps) : 0;
    if (!anim.loop) {
        return (step < (int)anim.count) ? step : ((int)anim.count - 1);
    }
    if (ping_pong) return ping_pong_frame(step, anim.count);
    return step % (int)anim.count;
}

inline void draw_sprite_frame(const Texture2D *pages, const SpriteFrame &f,
                              float base_x, float base_y, bool flip_x, bool hit_flash,
                              uint8_t alpha = 255) {
    const Texture2D &tex = pages[f.page];
    if (!tex.slices[0].pixels) return;

    float dx = flip_x ? (base_x - (float)f.ox - (float)f.w) : (base_x + (float)f.ox);
    float dy = base_y + (float)f.oy;
    uint32_t col = ((uint32_t)alpha << 24) | 0x00FFFFFFu;

    gu_draw_quad_uv(tex.slices[0], tex.psm,
                    (float)f.x, (float)f.y, (float)(f.x + f.w), (float)(f.y + f.h),
                    dx, dy, (float)f.w, (float)f.h, flip_x, false, col);

    if (hit_flash) {
        sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_FIX, 0, 0x00FFFFFFu);
        gu_draw_quad_uv(tex.slices[0], tex.psm,
                        (float)f.x, (float)f.y, (float)(f.x + f.w), (float)(f.y + f.h),
                        dx, dy, (float)f.w, (float)f.h, flip_x, false, col);
        sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_ONE_MINUS_SRC_ALPHA, 0, 0);
    }
}

inline void draw_sprite_frame_ex(const Texture2D *pages, const SpriteFrame &f,
                                 float base_x, float base_y, float angle_deg,
                                 bool flip_x, bool flip_y, bool hit_flash) {
    const Texture2D &tex = pages[f.page];
    if (!tex.slices[0].pixels) return;

    float dx = flip_x ? (base_x - (float)f.ox - (float)f.w) : (base_x + (float)f.ox);
    float dy = base_y + (float)f.oy;
    gu_draw_quad_rot_center(tex.slices[0], tex.psm,
                            (float)f.x, (float)f.y, (float)(f.x + f.w), (float)(f.y + f.h),
                            dx, dy, (float)f.w, (float)f.h,
                            angle_deg, flip_x, flip_y, 0xFFFFFFFFu);

    if (hit_flash) {
        sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_FIX, 0, 0x00FFFFFFu);
        gu_draw_quad_rot_center(tex.slices[0], tex.psm,
                                (float)f.x, (float)f.y, (float)(f.x + f.w), (float)(f.y + f.h),
                                dx, dy, (float)f.w, (float)f.h,
                                angle_deg, flip_x, flip_y, 0xFFFFFFFFu);
        sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_ONE_MINUS_SRC_ALPHA, 0, 0);
    }
}
