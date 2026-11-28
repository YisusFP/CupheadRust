#include "render_anim.h"
#include "player_scared_atlas.h"
#include <algorithm>

static double peashot_angle(float vx, float vy)
{
    int sx = (vx > 1.0f) ? 1 : (vx < -1.0f) ? -1 : 0;
    int sy = (vy > 1.0f) ? 1 : (vy < -1.0f) ? -1 : 0;
    if (sx > 0 && sy == 0) return 0.0;
    if (sx > 0 && sy > 0)  return -45.0;
    if (sx == 0 && sy > 0) return -90.0;
    if (sx < 0 && sy > 0)  return -135.0;
    if (sx < 0 && sy == 0) return 180.0;
    if (sx < 0 && sy < 0)  return 135.0;
    if (sx == 0 && sy < 0) return 90.0;
    return 45.0;
}

void draw_player_shadow(SDL_Renderer *r, const GameState &state, const Sprite cuphead_pages[])
{
    // LevelPlayerShadow.cs: sombra en el suelo solo en el aire o durante dash (maxDistance = 250)
    if ((state.grounded && state.dash_timer <= 0.0f) || state.hp <= 0)
        return;
    if (state.level_id == LEVEL_DEVIL && (state.devil.plunging_hole || (state.devil.hole_open && state.x > -95.0f && state.x < 95.0f)))
        return;
    if (state.level_id == LEVEL_DEVIL && state.devil.underground && state.ground_y < -600.0f)
        return;
    float gy = state.ground_y;
    float dist = state.y - gy;
    if (dist < 0.0f)
        dist = 0.0f;
    if (dist >= 250.0f)
        return;
    const SpriteAnimDef &anim = CUPHEAD_ANIMS[ANIM_SHADOW];
    int idx = (int)(dist / 250.0f * (float)anim.count);
    if (idx < 0) idx = 0;
    if (idx >= anim.count) idx = anim.count - 1;
    draw_sprite_frame(r, cuphead_pages, CUPHEAD_FRAMES[anim.start + idx], to_screen_fx(state.x), to_screen_fy(gy), false, false);
}

void draw_player(SDL_Renderer *r, const GameState &state, const Sprite cuphead_pages[])
{
    // LevelPlayerAnimationController.cs: tras 0.417s alterna SetAlpha(0.3f) 0.05s / 1.0f 0.20s
    Uint8 alpha = 255;
    if (state.invuln_timer > 0.0f && state.invuln_timer <= 1.583f)
    {
        float blink_t = 1.583f - state.invuln_timer;
        if ((int)(blink_t * 20.0f) % 5 == 0)
            alpha = 76;
    }

    float sx = to_screen_fx(state.x);
    float sy = to_screen_fy(state.y);
    const SpriteFrame *fp;
    if (state.anim_id == ANIM_PLAYER_SCARED)
    {
        // Intro_Scared: cuadros propios + vuelta por cuphead_idle (ver player_scared_atlas.h)
        int k = std::min(44, std::max(0, (int)(state.anim_time * PLAYER_SCARED_FPS)));
        int v = PLAYER_SCARED_SEQ[k];
        fp = (v >= 0) ? &PLAYER_SCARED_FRAMES[v] : &CUPHEAD_FRAMES[CUPHEAD_ANIMS[ANIM_IDLE].start + (-v - 1)];
    }
    else
    {
        int id = (state.anim_id < ANIM_COUNT) ? state.anim_id : 0;
        const SpriteAnimDef &anim = CUPHEAD_ANIMS[id];
        int local_frame = pick_anim_frame(anim, state.anim_time, id == ANIM_IDLE || id == ANIM_DUCK);
        fp = &CUPHEAD_FRAMES[anim.start + local_frame];
    }
    const SpriteFrame &f = *fp;
    SDL_Texture *tex = cuphead_pages[f.page].tex;
    if (!tex)
        return;

    const float z = g_cam_zoom;
    SDL_Rect src = {f.x, f.y, f.w, f.h};
    float fw = (float)f.w * z;
    float fh = (float)f.h * z;
    float fox = (float)f.ox * z;
    float foy = (float)f.oy * z;
    float draw_x = (state.facing < 0) ? (sx - fox - fw) : (sx + fox);
    SDL_FRect dst = {draw_x, sy + foy, fw, fh};
    SDL_RendererFlip flip = (state.facing < 0) ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE;

    if (alpha != 255)
        SDL_SetTextureAlphaMod(tex, alpha);

    SDL_RenderCopyExF(r, tex, &src, &dst, 0.0, nullptr, flip);

    if (alpha != 255)
        SDL_SetTextureAlphaMod(tex, 255);
}

void draw_bullets(SDL_Renderer *r, const GameState &state, const Sprite cuphead_pages[])
{
    const SpriteAnimDef &anim = CUPHEAD_ANIMS[ANIM_PEASHOT];
    int fidx = anim.start + pick_anim_frame(anim, state.world_time, false);
    const SpriteFrame &f = CUPHEAD_FRAMES[fidx];
    for (int i = 0; i < MAX_BULLETS; i++)
    {
        const Bullet &b = state.bullets[i];
        if (!b.active)
            continue;
        draw_rotated_sprite_frame(r, cuphead_pages, f, to_screen_fx(b.x), to_screen_fy(b.y),
                                  peashot_angle(b.vx, b.vy));
    }

    for (int i = 0; i < MAX_EX_BULLETS; i++)
    {
        const ExBullet &ex = state.ex_bullets[i];
        if (!ex.active)
            continue;
        int aid = ex.dead ? ANIM_PEASHOT_EX_DIE : (ex.anim_time < 0.125f ? ANIM_PEASHOT_EX_INTRO : ANIM_PEASHOT_EX_LOOP);
        float t = (aid == ANIM_PEASHOT_EX_LOOP) ? (ex.anim_time - 0.125f) : ex.anim_time;
        const SpriteAnimDef &ea = CUPHEAD_ANIMS[aid];
        int ef_idx = ea.start + pick_anim_frame(ea, t, false);
        const SpriteFrame &ef = CUPHEAD_FRAMES[ef_idx];
        draw_rotated_sprite_frame(r, cuphead_pages, ef, to_screen_fx(ex.x), to_screen_fy(ex.y),
                                  peashot_angle(ex.vx, ex.vy), ex.vx < -1.0f);
    }
}

void draw_hud(SDL_Renderer *r, const GameState &state, const Sprite &hud, float displayed_super_meter)
{
    if (!hud.tex)
        return;
    int idx = HUD_HP_DEAD;
    if (state.hp >= 3)
        idx = HUD_HP_3;
    else if (state.hp == 2)
        idx = HUD_HP_2;
    else if (state.hp == 1)
        idx = ((int)(state.world_time * 5.0f) % 2 == 0) ? HUD_HP_1_FLASH : HUD_HP_1;

    const SpriteFrame &hr = HUD_HP_RECTS[idx];
    SDL_Rect src = {hr.x, hr.y, hr.w, hr.h};
    SDL_Rect dst = {21, 668, hr.w, hr.h};
    SDL_RenderCopy(r, hud.tex, &src, &dst);

    // Level_HUD.prefab + LevelHUDPlayerSuper.cs: 5 cartas, SPACE = 18 px en 1280x720
    const bool full_super = state.super_meter >= 50.0f && displayed_super_meter >= 50.0f;
    for (int i = 0; i < 5; i++)
    {
        float fill = (displayed_super_meter - (float)i * 10.0f) / 10.0f;
        if (fill <= 0.0f)
            continue;
        if (fill > 1.0f)
            fill = 1.0f;

        int cidx = HUD_CARD_1;
        if (full_super)
        {
            static const int SPIN[6] = {HUD_CARD_2, HUD_CARD_4, HUD_CARD_6, HUD_CARD_5, HUD_CARD_3, HUD_CARD_1};
            cidx = SPIN[((int)(state.world_time * 12.0f) + i) % 6];
        }
        else if (fill >= 1.0f)
        {
            cidx = HUD_CARD_6;
        }
        const SpriteFrame &cr = HUD_HP_RECTS[cidx];
        int card_x = 108 + i * 18;
        if (fill < 1.0f)
        {
            int vis_h = (int)(cr.h * fill + 0.5f);
            if (vis_h < 1)
                vis_h = 1;
            SDL_Rect csrc = {cr.x, cr.y, cr.w, vis_h};
            SDL_Rect cdst = {card_x, 701 - vis_h, cr.w, vis_h};
            SDL_RenderCopy(r, hud.tex, &csrc, &cdst);
        }
        else
        {
            SDL_Rect csrc = {cr.x, cr.y, cr.w, cr.h};
            SDL_Rect cdst = {card_x, 701 - cr.h, cr.w, cr.h};
            SDL_RenderCopy(r, hud.tex, &csrc, &cdst);
        }
    }
}
