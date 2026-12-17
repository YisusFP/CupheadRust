#include "render_anim.h"

static float peashot_angle(float vx, float vy) {
    int sx = (vx > 1.0f) ? 1 : (vx < -1.0f) ? -1 : 0;
    int sy = (vy > 1.0f) ? 1 : (vy < -1.0f) ? -1 : 0;
    if (sx > 0 && sy == 0) return 0.0f;
    if (sx > 0 && sy > 0)  return -45.0f;
    if (sx == 0 && sy > 0) return -90.0f;
    if (sx < 0 && sy > 0)  return -135.0f;
    if (sx < 0 && sy == 0) return 180.0f;
    if (sx < 0 && sy < 0)  return 135.0f;
    if (sx == 0 && sy < 0) return 90.0f;
    return 45.0f;
}

void draw_player_shadow(const GameState &state, const Texture2D cuphead_pages[]) {
    if ((state.grounded && state.dash_timer <= 0.0f) || state.hp <= 0) return;
    float dist = state.y - (-250.0f);
    if (dist < 0.0f) dist = 0.0f;
    if (dist >= 250.0f) return;
    const SpriteAnimDef &anim = CUPHEAD_ANIMS[ANIM_SHADOW];
    int idx = (int)(dist / 250.0f * (float)anim.count);
    if (idx < 0) idx = 0;
    if (idx >= (int)anim.count) idx = (int)anim.count - 1;
    draw_sprite_frame(cuphead_pages, CUPHEAD_FRAMES[anim.start + idx],
                      to_screen_fx(state.x), to_screen_fy(-250.0f), false, false);
}

void draw_player(const GameState &state, const Texture2D cuphead_pages[]) {
    uint8_t alpha = 255;
    if (state.invuln_timer > 0.0f && state.invuln_timer <= 1.583f) {
        float blink_t = 1.583f - state.invuln_timer;
        if ((int)(blink_t * 20.0f) % 5 == 0) alpha = 76;
    }

    float sx = to_screen_fx(state.x);
    float sy = to_screen_fy(state.y);
    int id = (state.anim_id < ANIM_COUNT) ? state.anim_id : 0;
    const SpriteAnimDef &anim = CUPHEAD_ANIMS[id];
    int local_frame = pick_anim_frame(anim, state.anim_time, id == ANIM_IDLE || id == ANIM_DUCK);
    const SpriteFrame &f = CUPHEAD_FRAMES[anim.start + local_frame];
    draw_sprite_frame(cuphead_pages, f, sx, sy, state.facing < 0, false, alpha);
}

void draw_bullets(const GameState &state, const Texture2D cuphead_pages[]) {
    const SpriteAnimDef &anim = CUPHEAD_ANIMS[ANIM_PEASHOT];
    int fidx = anim.start + pick_anim_frame(anim, state.world_time, false);
    const SpriteFrame &f = CUPHEAD_FRAMES[fidx];

    for (int i = 0; i < MAX_BULLETS; ++i) {
        const Bullet &b = state.bullets[i];
        if (!b.active) continue;
        draw_sprite_frame_ex(cuphead_pages, f, to_screen_fx(b.x), to_screen_fy(b.y),
                             peashot_angle(b.vx, b.vy), false, false, false);
    }

    for (int i = 0; i < MAX_EX_BULLETS; ++i) {
        const ExBullet &ex = state.ex_bullets[i];
        if (!ex.active) continue;
        int aid = ex.dead ? ANIM_PEASHOT_EX_DIE
                          : (ex.anim_time < 0.125f ? ANIM_PEASHOT_EX_INTRO : ANIM_PEASHOT_EX_LOOP);
        float t = (aid == ANIM_PEASHOT_EX_LOOP) ? (ex.anim_time - 0.125f) : ex.anim_time;
        const SpriteAnimDef &ea = CUPHEAD_ANIMS[aid];
        const SpriteFrame &ef = CUPHEAD_FRAMES[ea.start + pick_anim_frame(ea, t, false)];
        bool flip_y = (ex.vx < -1.0f);
        draw_sprite_frame_ex(cuphead_pages, ef, to_screen_fx(ex.x), to_screen_fy(ex.y),
                             peashot_angle(ex.vx, ex.vy), false, flip_y, false);
    }
}

void draw_hud(const GameState &state, const Texture2D &hud) {
    if (!hud.slices[0].pixels) return;
    int idx = HUD_HP_DEAD;
    if (state.hp >= 3) idx = HUD_HP_3;
    else if (state.hp == 2) idx = HUD_HP_2;
    else if (state.hp == 1) {
        idx = ((int)(state.world_time * 5.0f) % 2 == 0) ? HUD_HP_1_FLASH : HUD_HP_1;
    }

    const SpriteFrame &hr = HUD_HP_RECTS[idx];
    gu_draw_quad_uv(hud.slices[0], hud.psm,
                    (float)hr.x, (float)hr.y, (float)(hr.x + hr.w), (float)(hr.y + hr.h),
                    10.0f, 248.0f, (float)hr.w, (float)hr.h, false, false, 0xFFFFFFFFu);

    bool full_super = (state.super_meter >= 50.0f);
    for (int i = 0; i < 5; ++i) {
        float fill = (state.super_meter - (float)i * 10.0f) / 10.0f;
        if (fill <= 0.0f) continue;
        if (fill > 1.0f) fill = 1.0f;

        int cidx = HUD_CARD_1;
        if (full_super) {
            static const int SPIN[6] = {HUD_CARD_2, HUD_CARD_4, HUD_CARD_6, HUD_CARD_5, HUD_CARD_3, HUD_CARD_1};
            cidx = SPIN[((int)(state.world_time * 12.0f) + i) % 6];
        } else if (fill >= 1.0f) {
            cidx = HUD_CARD_6;
        }

        const SpriteFrame &cr = HUD_HP_RECTS[cidx];
        float card_x = 54.0f + (float)(i * 10);
        if (fill < 1.0f) {
            int vis_h = (int)(cr.h * fill + 0.5f);
            if (vis_h < 1) vis_h = 1;
            gu_draw_quad_uv(hud.slices[0], hud.psm,
                            (float)cr.x, (float)cr.y, (float)(cr.x + cr.w), (float)(cr.y + vis_h),
                            card_x, (float)(264 - vis_h), (float)cr.w, (float)vis_h,
                            false, false, 0xFFFFFFFFu);
        } else {
            gu_draw_quad_uv(hud.slices[0], hud.psm,
                            (float)cr.x, (float)cr.y, (float)(cr.x + cr.w), (float)(cr.y + cr.h),
                            card_x, 248.0f, (float)cr.w, (float)cr.h,
                            false, false, 0xFFFFFFFFu);
        }
    }
}
