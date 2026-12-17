#include "render_anim.h"
#include <cmath>

static uint8_t calc_fade_alpha(float t, float start_t, float end_t) {
    if (t >= end_t) return 0;
    if (t <= start_t) return 255;
    float frac = (end_t - t) / (end_t - start_t);
    int a = (int)(frac * 255.0f);
    return (uint8_t)(a < 0 ? 0 : (a > 255 ? 255 : a));
}

static void draw_onion_streams(const Enemy &e, const Assets &assets) {
    if (e.phase != 1) return;
    int aid = -1;
    float st = 0.0f;
    if (e.anim_id == 1) {
        constexpr float in_dur = 5.0f / 24.0f;
        if (e.anim_time < in_dur) {
            aid = ONION_STREAM_IN;
            st = e.anim_time;
        } else {
            aid = ONION_STREAM;
            st = e.anim_time - in_dur;
        }
    } else if (e.anim_id == 2 && e.anim_time < 7.0f / 24.0f) {
        aid = ONION_STREAM_OUT;
        st = e.anim_time;
    }
    if (aid < 0) return;

    const SpriteAnimDef &sa = ONION_ANIMS[aid];
    const SpriteFrame &f = ONION_FRAMES[sa.start + pick_anim_frame(sa, st, false)];
    draw_sprite_frame(assets.onion, f, to_screen_fx(25.0f), to_screen_fy(52.0f), false, false);
    draw_sprite_frame(assets.onion, f, to_screen_fx(-75.0f), to_screen_fy(56.0f), true, false);
}

static int carrot_in_dirt_index(float t, bool front) {
    static const float T_FRONT[29] = {
        0.0f, 0.0416667f, 0.0833333f, 0.125f, 0.1666667f, 0.25f, 0.2916667f, 0.3333333f, 0.375f,
        0.5f, 0.5416667f, 0.5833333f, 0.625f, 0.6666667f, 0.7083333f, 0.75f, 0.7916667f, 0.8333333f,
        0.875f, 0.9166667f, 0.9583333f, 1.0f, 1.0416667f, 1.0833333f, 1.125f, 1.1666667f, 1.2083333f,
        1.25f, 1.3333333f
    };
    static const uint8_t F_FRONT[29] = {
        1, 2, 3, 4, 5, 4, 3, 2, 1, 2, 4, 3, 5, 4, 6,
        5, 7, 6, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18
    };
    static const float T_BACK[10] = {
        0.9166667f, 0.9583333f, 1.0f, 1.0416667f, 1.0833333f,
        1.125f, 1.1666667f, 1.2083333f, 1.25f, 1.3333333f
    };
    if (front) {
        int idx = 0;
        for (int i = 0; i < 29 && t >= T_FRONT[i]; ++i) idx = F_FRONT[i] - 1;
        return idx;
    }
    if (t < T_BACK[0]) return -1;
    int idx = 9;
    for (int i = 0; i < 10 && t >= T_BACK[i]; ++i) idx = i;
    return idx;
}

void draw_enemy(const GameState &state, const Assets &assets) {
    const Enemy &e = state.enemy;
    if (!e.alive) return;

    float base_x = to_screen_fx(e.phase == 0 ? 245.0f : 0.0f) + (e.phase == 1 ? 7.0f : 0.0f);
    float base_y = to_screen_fy(e.phase == 0 ? -258.8f : (e.phase == 1 ? -282.0f : -212.3f));

    if (e.phase == 2 && e.anim_id == 4) {
        if (assets.carrot_state != ASSET_READY) return;
        float dx = to_screen_fx(0.0f);
        float dy = to_screen_fy(-181.0f);
        int back = carrot_in_dirt_index(e.anim_time, false);
        if (back >= 0) {
            draw_sprite_frame(assets.carrot, CARROT_FRAMES[CARROT_ANIMS[CARROT_DIRT_BACK].start + back],
                              dx, dy, false, false);
        }
        if (e.anim_time >= 0.9166667f) {
            const SpriteAnimDef &anim = CARROT_ANIMS[CARROT_INTRO];
            int f = pick_anim_frame(anim, e.anim_time - 0.9166667f, false);
            draw_sprite_frame(assets.carrot, CARROT_FRAMES[anim.start + f],
                              base_x, base_y, false, e.hit_flash > 0.083f);
        }
        int front = carrot_in_dirt_index(e.anim_time, true);
        draw_sprite_frame(assets.carrot, CARROT_FRAMES[CARROT_ANIMS[CARROT_DIRT_SHAKE].start + front],
                          dx, dy, false, false);
        return;
    }

    float dirt_x = (e.phase == 0) ? to_screen_fx(245.0f) : (e.phase == 1) ? to_screen_fx(-170.0f) : to_screen_fx(0.0f);
    float dirt_y = (e.phase == 0) ? to_screen_fy(-90.0f) : (e.phase == 1) ? to_screen_fy(-103.0f) : to_screen_fy(-181.0f);
    const SpriteAnimDef *danims = (e.phase < 2) ? DIRT_ANIMS : CARROT_ANIMS;
    const SpriteFrame *dframes = (e.phase < 2) ? DIRT_FRAMES : CARROT_FRAMES;
    const Texture2D *dpages = (e.phase < 2) ? assets.dirt : assets.carrot;
    int id_shake = (e.phase < 2) ? (int)DIRT_SHAKE : (int)CARROT_DIRT_SHAKE;
    int id_front = (e.phase < 2) ? (int)DIRT_FRONT : (int)CARROT_DIRT_FRONT;
    int id_back  = (e.phase < 2) ? (int)DIRT_BACK  : (int)CARROT_DIRT_BACK;

    bool use_shake = (e.anim_id == 4 && e.anim_time < 0.20f);
    float dirt_t = (e.anim_id == 4) ? (use_shake ? e.anim_time : (e.anim_time - 0.20f)) : 99.0f;
    uint8_t dirt_alpha = 255;
    if (e.phase == 0 && e.anim_id == 5) dirt_alpha = calc_fade_alpha(e.anim_time, 3.375f, 3.500f);
    else if (e.phase == 1 && e.anim_id == 5) dirt_alpha = calc_fade_alpha(e.anim_time, 2.583f, 3.417f);
    else if (e.phase == 1 && e.anim_id == 7) dirt_alpha = calc_fade_alpha(e.anim_time, 2.000f, 2.833f);

    if (!use_shake && dirt_alpha > 0 && (e.phase < 2 || assets.carrot_state == ASSET_READY)) {
        const SpriteAnimDef &dba = danims[id_back];
        int fidx = dba.start + pick_anim_frame(dba, dirt_t, false);
        draw_sprite_frame(dpages, dframes[fidx], dirt_x, dirt_y, false, false, dirt_alpha);
    }

    bool show_boss = !use_shake;
    if (e.phase == 0 && e.anim_id == 5 && e.anim_time >= 3.333f) show_boss = false;
    else if (e.phase == 1 && e.anim_id == 4 && e.anim_time < 0.9166667f) show_boss = false;
    else if (e.phase == 1 && e.anim_id == 5 && e.anim_time >= 2.583f) show_boss = false;
    else if (e.phase == 1 && e.anim_id == 7 && e.anim_time >= 3.708f) show_boss = false;

    if (show_boss) {
        int aid = 0;
        float anim_t = e.anim_time;
        const SpriteAnimDef *anims = nullptr;
        const SpriteFrame *frames = nullptr;
        const Texture2D *pages = nullptr;

        if (e.phase == 0 && assets.potato_state == ASSET_READY) {
            anims = POTATO_ANIMS; frames = POTATO_FRAMES; pages = assets.potato;
            if (e.anim_id == 5 && e.anim_time >= 1.875f) {
                aid = POTATO_LEAVE; anim_t = e.anim_time - 1.875f;
            } else {
                aid = (e.anim_id < POTATO_ANIM_COUNT) ? e.anim_id : POTATO_IDLE;
                if (e.anim_id == 4) anim_t = e.anim_time - 0.20f;
            }
        } else if (e.phase == 1 && assets.onion_state == ASSET_READY) {
            anims = ONION_ANIMS; frames = ONION_FRAMES; pages = assets.onion;
            if (e.anim_id == 1) aid = ONION_CRY;
            else if (e.anim_id == 2) aid = ONION_CRY_BREAK;
            else if (e.anim_id == 4) {
                aid = ONION_INTRO;
                anim_t = (e.anim_time > 0.9166667f) ? (e.anim_time - 0.9166667f) : 0.0f;
            } else if (e.anim_id == 5) {
                if (e.anim_time >= 1.250f) { aid = ONION_LEAVE; anim_t = e.anim_time - 1.250f; }
                else aid = ONION_DEATH;
            } else if (e.anim_id == 6) aid = ONION_SAD_START;
            else if (e.anim_id == 7) aid = ONION_BASHFUL;
            else aid = ONION_IDLE;
        } else if (e.phase == 2 && assets.carrot_state == ASSET_READY) {
            anims = CARROT_ANIMS; frames = CARROT_FRAMES; pages = assets.carrot;
            if (e.anim_id == 1) aid = CARROT_SHOOT;
            else if (e.anim_id == 3) aid = CARROT_ATTACK_START;
            else if (e.anim_id == 6) aid = CARROT_ATTACK_END;
            else if (e.anim_id == 4) {
                aid = CARROT_INTRO;
                anim_t = (e.anim_time > 0.9166667f) ? (e.anim_time - 0.9166667f) : 0.0f;
            } else if (e.anim_id == 5) aid = CARROT_DEATH;
            else aid = CARROT_IDLE;
        }

        if (pages) {
            const SpriteAnimDef &anim = anims[aid];
            int local_frame = pick_anim_frame(anim, anim_t, aid == 0 && e.phase < 2);
            draw_sprite_frame(pages, frames[anim.start + local_frame], base_x, base_y, false, e.hit_flash > 0.083f);
        }
    }

    if (e.phase == 2 && state.veggies.carrot_spark_timer > 0.0f && assets.carrot_state == ASSET_READY) {
        const SpriteAnimDef &sa = CARROT_ANIMS[CARROT_SPARK];
        int sf = sa.start + pick_anim_frame(sa, 0.75f - state.veggies.carrot_spark_timer, false);
        draw_sprite_frame(assets.carrot, CARROT_FRAMES[sf], to_screen_fx(-9.0f), to_screen_fy(280.3f), false, false);
    }

    if (dirt_alpha > 0 && (e.phase < 2 || assets.carrot_state == ASSET_READY)) {
        const SpriteAnimDef &dfa = danims[use_shake ? id_shake : id_front];
        int fidx = dfa.start + pick_anim_frame(dfa, dirt_t, false);
        draw_sprite_frame(dpages, dframes[fidx], dirt_x, dirt_y, false, false, dirt_alpha);
    }

    if (assets.onion_state == ASSET_READY) {
        draw_onion_streams(e, assets);
    }
}

void draw_bg_carrots(const GameState &state, const Assets &assets) {
    if (assets.carrot_state != ASSET_READY) return;
    const SpriteAnimDef &anim = CARROT_ANIMS[CARROT_BG];
    int fidx = anim.start + pick_anim_frame(anim, state.world_time, false);
    const SpriteFrame &f = CARROT_FRAMES[fidx];
    const Texture2D &tex = assets.carrot[f.page];
    if (!tex.slices[0].pixels) return;

    for (int i = 0; i < MAX_BG_CARROTS; ++i) {
        const BgCarrot &bg = state.veggies.bg_carrots[i];
        if (!bg.active) continue;
        gu_draw_quad_uv(tex.slices[0], tex.psm,
                        (float)f.x, (float)f.y, (float)(f.x + f.w), (float)(f.y + f.h),
                        to_screen_fx(bg.x) + (float)f.ox, to_screen_fy(bg.y) + (float)f.oy,
                        (float)f.w, (float)f.h, false, false, 0xFFFFFFFFu);
    }
}

void draw_radish(const GameState &state, const Assets &assets) {
    const Radish &rad = state.veggies.radish;
    if (!rad.active) return;
    int aid = (rad.anim_id == 0) ? RADISH_INTRO : (rad.anim_id == 1) ? RADISH_MOVE : RADISH_DEATH;
    const SpriteAnimDef &anim = RADISH_ANIMS[aid];
    int fidx = anim.start + pick_anim_frame(anim, rad.anim_time, false);
    const SpriteFrame &f = RADISH_FRAMES[fidx];
    float sx = to_screen_fx(rad.x);
    float sy = to_screen_fy(rad.y);
    float rot = (rad.anim_id == 1) ? (-(rad.vx / 750.0f) * 3.0f) : 0.0f;
    draw_sprite_frame_ex(assets.radish, f, sx, sy, rot, rad.facing < 0, false, rad.hit_flash > 0.083f);
}

void draw_enemy_bullet(const GameState &state, const Assets &assets) {
    for (int i = 0; i < MAX_ENEMY_BULLETS; ++i) {
        const EnemyBullet &eb = state.enemy_Bullets[i];
        if (!eb.active) continue;

        const SpriteAnimDef *anims = nullptr;
        const SpriteFrame *frames = nullptr;
        const Texture2D *pages = nullptr;
        int aid = 0;

        if (eb.kind == 0 && assets.potato_state == ASSET_READY) {
            anims = POTATO_ANIMS; frames = POTATO_FRAMES; pages = assets.potato;
            aid = eb.parryable ? POTATO_PINK : POTATO_SHOT;
        } else if (eb.kind == 1 && assets.onion_state == ASSET_READY) {
            anims = ONION_ANIMS; frames = ONION_FRAMES; pages = assets.onion;
            aid = eb.parryable ? ONION_PINK : ONION_TEAR;
        } else if (eb.kind >= 2 && assets.carrot_state == ASSET_READY) {
            anims = CARROT_ANIMS; frames = CARROT_FRAMES; pages = assets.carrot;
            aid = (eb.kind == 2) ? CARROT_BOMB : (eb.kind == 4) ? CARROT_BOMB_DEATH : CARROT_RING;
        }
        if (!pages) continue;

        const SpriteAnimDef &anim = anims[aid];
        int s = (eb.anim_time > 0.0f) ? (int)(eb.anim_time * anim.fps) : 0;
        int local_frame;
        if (eb.kind == 3 && anim.count > 6) {
            local_frame = (s < 6) ? s : (6 + ((s - 6) % ((int)anim.count - 6)));
        } else if (!anim.loop) {
            local_frame = (s < (int)anim.count) ? s : ((int)anim.count - 1);
        } else {
            local_frame = s % (int)anim.count;
        }

        const SpriteFrame &f = frames[anim.start + local_frame];
        float angle = (eb.kind == 2) ? (std::atan2(-eb.vy, eb.vx) * (180.0f / 3.14159265f) - 90.0f) : 0.0f;
        draw_sprite_frame_ex(pages, f, to_screen_fx(eb.x), to_screen_fy(eb.y), angle, false, false, false);
    }
}

static void draw_atlas_vfx(const Texture2D *pages, const SpriteAnimDef *anims,
                           const SpriteFrame *frames, int aid, float t,
                           float sx, float sy, bool flip_x = false) {
    const SpriteAnimDef &anim = anims[aid];
    int fidx = anim.start + pick_anim_frame(anim, t, false);
    draw_sprite_frame(pages, frames[fidx], sx, sy, flip_x, false);
}

void draw_vfx(const GameState &state, const Assets &assets, bool behind_player) {
    for (int i = 0; i < MAX_VFX; ++i) {
        const Vfx &v = state.vfx[i];
        if (!v.active) continue;
        if ((v.kind == VFX_PEASHOT_MUZZLE) != behind_player) continue;

        float sx = to_screen_fx(v.x);
        float sy = to_screen_fy(v.y);
        if (v.kind == VFX_PARRY) {
            int step = (v.anim_time > 0.0f) ? (int)(v.anim_time * 24.0f) : 0;
            int aid = (step % 2 == 0) ? ANIM_PARRY_FX_B : ANIM_PARRY_FX;
            draw_sprite_frame(assets.cuphead, CUPHEAD_FRAMES[CUPHEAD_ANIMS[aid].start], sx, sy, false, false);
        } else if (v.kind == VFX_POTATO_SPIT && assets.potato_state == ASSET_READY) {
            draw_atlas_vfx(assets.potato, POTATO_ANIMS, POTATO_FRAMES, POTATO_SPIT_FX, v.anim_time, sx, sy);
        } else if (v.kind == VFX_POTATO_SHOT_DIE && assets.potato_state == ASSET_READY) {
            draw_atlas_vfx(assets.potato, POTATO_ANIMS, POTATO_FRAMES, POTATO_SHOT_DIE, v.anim_time, sx, sy);
        } else if (v.kind == VFX_POTATO_PINK_DIE && assets.potato_state == ASSET_READY) {
            draw_atlas_vfx(assets.potato, POTATO_ANIMS, POTATO_FRAMES, POTATO_PINK_DIE, v.anim_time, sx, sy);
        } else if (v.kind == VFX_ONION_TEAR_DIE && assets.onion_state == ASSET_READY) {
            draw_atlas_vfx(assets.onion, ONION_ANIMS, ONION_FRAMES, ONION_TEAR_DIE, v.anim_time, sx, sy);
        } else if (v.kind == VFX_ONION_PINK_DIE && assets.onion_state == ASSET_READY) {
            draw_atlas_vfx(assets.onion, ONION_ANIMS, ONION_FRAMES, ONION_PINK_DIE, v.anim_time, sx, sy);
        } else if (v.kind == VFX_BOSS_EXPLO) {
            draw_atlas_vfx(assets.explo, EXPLO_ANIMS, EXPLO_FRAMES, BOSS_EXPLO, v.anim_time, sx, sy);
        } else if (v.kind == VFX_RADISH_POOF) {
            draw_atlas_vfx(assets.radish, RADISH_ANIMS, RADISH_FRAMES, RADISH_POOF, v.anim_time, sx, sy);
        } else if (v.kind == VFX_RADISH_BIT) {
            const SpriteAnimDef &anim = RADISH_ANIMS[RADISH_BIT_A + (v.variant & 3)];
            const SpriteFrame &f = RADISH_FRAMES[anim.start + pick_anim_frame(anim, v.anim_time, false)];
            draw_sprite_frame_ex(assets.radish, f, sx, sy, v.rot, false, false, false);
        } else {
            int aid = -1;
            if (v.kind == VFX_EX_HIT) aid = ANIM_PEASHOT_EX_DIE;
            else if (v.kind == VFX_GROUND_DUST) aid = ANIM_GROUND_DUST;
            else if (v.kind == VFX_DASH_DUST) aid = ANIM_DASH_DUST;
            else if (v.kind == VFX_RUN_DUST) aid = ANIM_RUN_DUST;
            else if (v.kind == VFX_PEASHOT_MUZZLE) aid = ANIM_PEASHOT_MUZZLE;
            else if (v.kind == VFX_PEASHOT_DIE) aid = ANIM_PEASHOT_DIE;
            if (aid >= 0) {
                draw_atlas_vfx(assets.cuphead, CUPHEAD_ANIMS, CUPHEAD_FRAMES, aid, v.anim_time, sx, sy, v.facing < 0);
            }
        }
    }
}
