#include "render_anim.h"
#include "player_scared_atlas.h"
#include "mugman_atlas.h"
#include "render_weapons.h"
#include "hud_hp_extra.h"
#include "super_fx_atlas.h"
#include "bitmap_font.h"
#include "player_hold_atlas.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

uint8_t g_equipped_charm = CHARM_NONE;

namespace
{
Sprite g_hud_hp_extra = {};
bool g_hud_hp_extra_tried = false;
Sprite g_super_fx[SFX_FX_ATLAS_PAGES] = {};
Sprite g_hud_mm;
Sprite g_super_mm; // Cuerpo de Mugman en la Super Art I y en Whetstone.
bool g_super_fx_tried = false;
bool g_super_fx_mugman = false;
#ifndef __PSP__
Sprite g_hold; // assets/player_hold_ch.png
bool g_hold_tried = false;
#endif

struct SmokePuff
{
    bool active;
    float x, y, t;
    bool flip_x;
    uint8_t variant; // 0 = SMOKE_A, 1 = SMOKE_B
};
constexpr int MAX_SMOKE_PUFFS = 4;
float g_smoke_prev_wt = 0.0f;
float g_smoke_prev_dash = 0.0f;
SmokePuff g_smoke_puffs[MAX_SMOKE_PUFFS] = {};
int g_smoke_next = 0;
bool g_whet_used_air = false;
bool g_whet_hit_cur = false;
float g_whet_prev_parry = 0.0f;

void spawn_smoke_puff(float x, float y, bool flip_x, uint8_t variant)
{
    SmokePuff &p = g_smoke_puffs[g_smoke_next];
    g_smoke_next = (g_smoke_next + 1) % MAX_SMOKE_PUFFS;
    p.active = true;
    p.x = x;
    p.y = y;
    p.t = 0.0f;
    p.flip_x = flip_x;
    p.variant = variant;
}

void ensure_hud_hp_extra(SDL_Renderer *r)
{
    if (!g_hud_hp_extra_tried)
    {
        g_hud_hp_extra_tried = true;
        g_hud_hp_extra = load_sprite(r, "assets/hud_hp_extra.png");
    }
}

void ensure_super_fx(SDL_Renderer *r)
{
    if (!g_super_fx_tried)
    {
        g_super_fx_tried = true;
        char path[64];
        for (int i = 0; i < SFX_FX_ATLAS_PAGES; ++i)
        {
            std::snprintf(path, sizeof(path), "assets/super_fx_atlas_%d.png", i);
            g_super_fx[i] = load_sprite(r, path);
        }
        if (g_super_fx_mugman)
#ifdef __PSP__
            g_super_mm = load_sprite(r, "assets/mug/super_fx_mm.gu"); // Dentro de mm_foot_v1.
#else
            g_super_mm = load_sprite(r, "assets/super_fx_mm.png");
#endif
    }
}

/// Un cuadro del jugador en super_fx: el de Mugman si toca. body cuenta desde SFX_FX_SB_BODY_0001.
void draw_super_body(SDL_Renderer *r, int body, float x, float y, bool flip)
{
    if (g_super_fx_mugman && g_super_mm.tex)
        draw_sprite_frame(r, &g_super_mm, SUPER_FX_MM[MM_BODY + std::min(body, 22)], x, y, flip, false);
    else
        draw_sprite_frame(r, g_super_fx, SFX_FX_FRAMES[SFX_FX_SB_BODY_0001 + body], x, y, flip, false);
}
} // namespace

const SpriteFrame *player_hold_frame(SDL_Renderer *r, int anim_id, float t, SDL_Texture *&tex)
{
    if (anim_id < ANIM_HOLD_FIRST || anim_id > ANIM_HOLD_LAST)
        return nullptr;
    const int clip = anim_id - ANIM_HOLD_FIRST;
#ifdef __PSP__
    extern SDL_Texture *psp_player_hold();
    (void)r;
    tex = psp_player_hold();
    const int hero = g_super_fx_mugman ? 1 : 0;
#else
    if (!g_hold_tried)
    {
        g_hold_tried = true;
        g_hold = load_sprite(r, "assets/player_hold_ch.png", SDL_BLENDMODE_BLEND, g_super_fx_mugman);
    }
    tex = g_hold.tex;
    const int hero = 0; // en PC Mugman es Cuphead repintado
#endif
    if (tex)
        return &PLAYER_HOLD_FRAMES[hero][clip * 3 + (int)(t * 24.0f + 0.001f) % 3];
    // Sin la hoja: el brazo del ultimo cuadro del disparo.
    static const int FIRE[6] = {ANIM_SHOOT_STRAIGHT, ANIM_SHOOT_UP, ANIM_SHOOT_DIAG_UP,
                                ANIM_SHOOT_DOWN, ANIM_SHOOT_DIAG_DOWN, ANIM_DUCK_SHOOT};
    return &CUPHEAD_FRAMES[CUPHEAD_ANIMS[FIRE[clip]].start + 2];
}

bool render_player_is_mugman() { return g_super_fx_mugman; }

void render_player_set_mugman(bool is_mugman)
{
    if (is_mugman == g_super_fx_mugman)
        return;
    g_super_fx_mugman = is_mugman;
#ifndef __PSP__
    free_sprite(g_hold);
    g_hold_tried = false;
#endif
    for (int i = 0; i < SFX_FX_ATLAS_PAGES; ++i)
        free_sprite(g_super_fx[i]);
    free_sprite(g_super_mm);
    g_super_fx_tried = false;
}

const SpriteFrame &hud_card(SDL_Renderer *r, int card, const Sprite &hud, SDL_Texture *&sheet)
{
    sheet = hud.tex;
    if (!g_super_fx_mugman || card < HUD_CARD_4)
        return HUD_HP_RECTS[card];
    if (!g_hud_mm.tex)
        g_hud_mm = load_sprite(r, "assets/hud_mm_cards.png");
    if (!g_hud_mm.tex)
        return HUD_HP_RECTS[card];
    sheet = g_hud_mm.tex;
    return HUD_MM_FACES[card - HUD_CARD_4];
}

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

void draw_player_shadow_at(SDL_Renderer *r, const GameState &state, const Sprite cuphead_pages[], float gy)
{
    // LevelPlayerShadow.cs: sombra en el suelo solo en el aire o durante dash (maxDistance = 250)
    if ((state.grounded && state.dash_timer <= 0.0f) || state.hp <= 0)
        return;
    if (g_equipped_charm == CHARM_SMOKE_DASH && (state.dash_timer > 0.0f || state.anim_id == ANIM_DASH))
        return;
    if (state.level_id == LEVEL_DEVIL && (state.devil.plunging_hole || (state.devil.hole_open && state.x > -95.0f && state.x < 95.0f)))
        return;
    if (state.level_id == LEVEL_DEVIL && state.devil.underground && gy < -600.0f)
        return;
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

void draw_player_shadow(SDL_Renderer *r, const GameState &state, const Sprite cuphead_pages[])
{
    draw_player_shadow_at(r, state, cuphead_pages, state.ground_y);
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
    float sy = to_screen_fy(state.y - (state.anim_id == ANIM_PLAYER_GHOST ? 0.0f : PLAYER_FOOT_DROP));

    // Smoke Bomb (CHARM_SMOKE_DASH): nubes ancladas en el punto de inicio y reaparicion
    if (state.world_time < 0.08f || state.world_time < g_smoke_prev_wt)
    {
        g_smoke_prev_wt = state.world_time;
        g_smoke_prev_dash = state.dash_timer;
        for (int i = 0; i < MAX_SMOKE_PUFFS; ++i)
            g_smoke_puffs[i].active = false;
        g_smoke_next = 0;
        g_whet_used_air = false;
        g_whet_hit_cur = false;
        g_whet_prev_parry = 0.0f;
    }
    if (state.grounded)
    {
        g_whet_used_air = false;
        g_whet_hit_cur = false;
        g_whet_prev_parry = 0.0f;
    }
    const float smoke_dt = std::max(0.0f, std::min(0.05f, state.world_time - g_smoke_prev_wt));
    g_smoke_prev_wt = state.world_time;
    bool any_smoke_puff = false;
    for (int i = 0; i < MAX_SMOKE_PUFFS; ++i)
    {
        if (!g_smoke_puffs[i].active)
            continue;
        g_smoke_puffs[i].t += smoke_dt;
        if (g_smoke_puffs[i].t >= 16.0f / 24.0f)
            g_smoke_puffs[i].active = false;
        else
            any_smoke_puff = true;
    }
    if (g_equipped_charm == CHARM_SMOKE_DASH)
    {
        if (g_smoke_prev_dash <= 0.0f && state.dash_timer > 0.0f)
        {
            spawn_smoke_puff(state.x, state.y + 46.0f, state.facing < 0, 0);
            any_smoke_puff = true;
        }
        if (g_smoke_prev_dash > 0.0f && state.dash_timer <= 0.0f)
        {
            spawn_smoke_puff(state.x, state.y + 46.0f, state.facing < 0, 1);
            any_smoke_puff = true;
        }
    }
    g_smoke_prev_dash = state.dash_timer;

    auto draw_smoke_puffs = [&]() {
        if (!any_smoke_puff)
            return;
        ensure_super_fx(r);
        for (int i = 0; i < MAX_SMOKE_PUFFS; ++i)
        {
            const SmokePuff &p = g_smoke_puffs[i];
            if (!p.active)
                continue;
            const int fidx = std::min(15, std::max(0, (int)(p.t * 24.0f)));
            const int base_spr = (p.variant == 0) ? SFX_FX_SMOKE_A_0001 : SFX_FX_SMOKE_B_0001;
            const int spr = base_spr + fidx;
            if (g_super_fx[SFX_FX_FRAMES[spr].page].tex)
                draw_sprite_frame(r, g_super_fx, SFX_FX_FRAMES[spr], to_screen_fx(p.x),
                                  to_screen_fy(p.y), p.flip_x, false, 255);
        }
    };

    if (g_equipped_charm == CHARM_SMOKE_DASH && (state.dash_timer > 0.0f || state.anim_id == ANIM_DASH))
    {
        draw_smoke_puffs();
        return;
    }

    // Super Art I: PlayerSuperBeam usa su propia animacion de cuerpo + rayo (oculta cuerpo normal)
    SuperBeamView sb_hide;
    if (game_super_beam_view(&state, &sb_hide))
    {
        draw_smoke_puffs();
        return;
    }

    // Whetstone (CHARM_PARRY_ATTACK): hacha girando reemplaza al cuerpo normal solo en el primer parry en el aire
    if (g_equipped_charm == CHARM_PARRY_ATTACK)
    {
        const bool parry_hit_sfx = (state.sfx_flags & (SFX_PARRY | SFX_PARRY_POWER | SFX_PARRY_FULL)) != 0;
        if (!g_whet_used_air && (state.parry_timer > 0.0f || g_whet_prev_parry > 0.0f) &&
            (parry_hit_sfx || (g_whet_hit_cur && state.hitstop_timer > 0.0f)))
        {
            g_whet_hit_cur = true;
        }
        if (!g_whet_used_air && (state.parry_timer > 0.0f || (g_whet_hit_cur && state.hitstop_timer > 0.0f)))
        {
            const bool struck = g_whet_hit_cur && (state.hitstop_timer > 0.0f || parry_hit_sfx);
            ensure_super_fx(r);
            const float elapsed = state.parry_timer > 0.0f ? std::max(0.0f, 0.22f - state.parry_timer) : 0.22f;
            const int widx = ((int)(elapsed * 30.0f)) % 8;
            const int spr = SFX_FX_WHET_0001 + widx;
            if (g_super_fx[SFX_FX_FRAMES[spr].page].tex)
            {
                const bool mm = g_super_fx_mugman && g_super_mm.tex;
                const Sprite *pages = mm ? &g_super_mm : g_super_fx;
                draw_sprite_frame(r, pages, mm ? SUPER_FX_MM[MM_WHET + widx] : SFX_FX_FRAMES[spr], sx, sy, state.facing < 0, false);
                if (struck)
                {
                    const int sp_idx = ((int)(state.world_time * 30.0f)) % 5;
                    draw_sprite_frame(r, pages, mm ? SUPER_FX_MM[MM_WHET_SPARK + sp_idx] : SFX_FX_FRAMES[SFX_FX_WHET_SPARK_0001 + sp_idx],
                                      sx, to_screen_fy(state.y + 52.0f), state.facing < 0, false);
                }
                draw_smoke_puffs();
                g_whet_prev_parry = state.parry_timer;
                return;
            }
        }
        else if (g_whet_hit_cur && state.parry_timer <= 0.0f && state.hitstop_timer <= 0.0f)
        {
            g_whet_used_air = true;
            g_whet_hit_cur = false;
        }
        g_whet_prev_parry = state.parry_timer;
    }
    SDL_Texture *hold_tex = nullptr;
    const SpriteFrame *fp = player_hold_frame(r, state.anim_id, state.anim_time, hold_tex);
    if (fp)
        ;
    else if (state.anim_id == ANIM_PLAYER_SCARED)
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
    SDL_Texture *tex = hold_tex ? hold_tex : cuphead_pages[f.page].tex;
    if (!tex)
    {
        draw_smoke_puffs();
        return;
    }

    const float z = g_cam_zoom;
    SDL_Rect src = {f.x, f.y, f.w, f.h};
#ifdef __PSP__
    // Scared poses live in a different array. Keep the base geometry and pivot.
    if(!hold_tex && f.page!=PLAYER_SCARED_PAGE){
        extern void psp_player_texture(const Sprite*,int,SDL_Texture*&,SDL_Rect&);
        psp_player_texture(cuphead_pages,int(fp-CUPHEAD_FRAMES),tex,src);
    }
#endif
    float fw = (float)f.w * z;
    float fh = (float)f.h * z;
    float fox = (float)f.ox * z;
    float foy = (float)f.oy * z;
    float draw_x = (state.facing < 0) ? (sx - fox - fw) : (sx + fox);
    SDL_FRect dst = {draw_x, sy + foy, fw, fh};
    SDL_RendererFlip flip = (state.facing < 0) ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE;

    if (alpha != 255)
        SDL_SetTextureAlphaMod(tex, alpha);
    const bool parry_tint = (state.parry_timer > 0.0f && state.hp > 0);
    if (parry_tint)
        SDL_SetTextureColorMod(tex, 255, 165, 225);

    SDL_RenderCopyExF(r, tex, &src, &dst, 0.0, nullptr, flip);

    if (parry_tint)
        SDL_SetTextureColorMod(tex, 255, 255, 255);
    if (alpha != 255)
        SDL_SetTextureAlphaMod(tex, 255);

    draw_smoke_puffs();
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

    // Spread, Chaser, Lobber, Charge y Roundabout (state.weapons)
    draw_weapon_shots(r, state);

    // Super Art I (Energy Beam)
    SuperBeamView bv;
    if (game_super_beam_view(&state, &bv))
    {
        ensure_super_fx(r);
        const float px = to_screen_fx(bv.x);
        const float py = to_screen_fy(bv.y - PLAYER_FOOT_DROP);
        const float bx = to_screen_fx(bv.x + (float)bv.facing * 46.0f);
        const float by = to_screen_fy(bv.y + 76.0f);
        const bool flip = bv.facing < 0;
        const int fstep = (int)(bv.t * 24.0f);
        if (g_super_fx[0].tex)
        {
            if (bv.state == 1)
            {
                // Oscurecimiento + destello radial 1930s durante el freeze del intro (ScreenEffects)
                const float fade_in = std::min(1.0f, bv.t / 0.22f);
                SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
                SDL_SetRenderDrawColor(r, 8, 12, 26, (Uint8)(145.0f * fade_in));
                SDL_Rect dim = {0, 0, 1280, 720};
                SDL_RenderFillRect(r, &dim);
                const float burst_u = std::max(0.0f, (bv.t - 0.15f) / 1.30f);
                if (burst_u > 0.0f)
                {
                    const int rays = 14;
                    const float rot0 = bv.t * 2.4f;
                    const Uint8 ra = (Uint8)(180.0f * std::sin(std::min(1.0f, burst_u) * 3.1415926f));
                    SDL_SetRenderDrawColor(r, 205, 245, 255, ra);
                    for (int k = 0; k < rays; ++k)
                    {
                        const float ang = rot0 + (float)k * (6.2831853f / rays);
                        const float r1 = 36.0f + 24.0f * std::sin(bv.t * 20.0f + k);
                        const float r2 = 220.0f + 540.0f * burst_u;
                        SDL_RenderDrawLineF(r, px + std::cos(ang) * r1, by + std::sin(ang) * r1,
                                            px + std::cos(ang) * r2, by + std::sin(ang) * r2);
                    }
                }
                SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);

                const int bidx = std::min(22, std::max(0, fstep));
                if (bidx >= 12)
                {
                    const int fx_idx = std::min(10, bidx - 12);
                    draw_sprite_frame(r, g_super_fx, SFX_FX_FRAMES[SFX_FX_SB_FXA_0001 + fx_idx], px, by, flip, false);
                }
                if (bv.t >= SUPER_BEAM_INTRO_TIME - 0.25f)
                {
                    const int er = std::min(5, std::max(0, (int)((bv.t - (SUPER_BEAM_INTRO_TIME - 0.25f)) * 24.0f)));
                    draw_sprite_frame(r, g_super_fx, SFX_FX_FRAMES[SFX_FX_SB_BEAM_0001 + er], bx, by, flip, false);
                }
                draw_super_body(r, bidx, px, py, flip);
            }
            else if (bv.state == 2)
            {
                SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
                SDL_SetRenderDrawColor(r, 8, 12, 26, 95);
                SDL_Rect dim = {0, 0, 1280, 720};
                SDL_RenderFillRect(r, &dim);
                SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);

                // anim_super_beam_loop.anim: Cuphead repite exactamente 0021..0023
                const int body_idx = 20 + (fstep % 3);
                const int beam_idx = fstep % 8;
                const int fx_idx = fstep % 11;
                draw_sprite_frame(r, g_super_fx, SFX_FX_FRAMES[SFX_FX_SB_FXA_0001 + fx_idx],
                                  to_screen_fx(bv.x + (float)bv.facing * 60.0f), by, flip, false);
                draw_sprite_frame(r, g_super_fx, SFX_FX_FRAMES[SFX_FX_SB_BEAM_0007 + beam_idx], bx, by, flip, false);
                draw_super_body(r, body_idx, px, py, flip);
            }
            else if (bv.state == 3)
            {
                const int end_idx = std::min(5, std::max(0, fstep));
                draw_sprite_frame(r, g_super_fx, SFX_FX_FRAMES[SFX_FX_SB_BEAM_0015 + end_idx], bx, by, flip, false);
                // El juego no trae cuadros de Mugman para el final en el aire: sigue con los del bucle.
                if (state.grounded || g_super_fx_mugman)
                    draw_super_body(r, 20 + end_idx % 3, px, py, flip);
                else
                    draw_sprite_frame(r, g_super_fx, SFX_FX_FRAMES[SFX_FX_SB_AIR_0001 + end_idx], px, py, flip, false);
            }
        }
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
    // LevelHUDWeapon (weaponRoot = posicion de la tarjeta de vida): sale detras de la tarjeta
#ifdef __PSP__
    extern bool hud_large();
    extern void hud_trial_draw(int,bool,float,bool,float);
    const bool large=hud_large();
    // Grande: tarjeta a 4/3 del original. El icono cae en pixeles enteros (40x40 desde 8,223).
    if(large)draw_weapon_switch_icon(r,state,74.6667f,665.3333f,4.f/3.f);
    else draw_weapon_switch_icon(r,state,21.f+hr.w*.5f,668.f);
    if(large){
        hud_trial_draw(state.hp,idx==HUD_HP_1_FLASH,displayed_super_meter,
                       state.super_meter>=50.f && displayed_super_meter>=50.f,state.world_time);
        return;
    }
#else
    draw_weapon_switch_icon(r, state, 21.0f + hr.w * 0.5f, 668.0f);
#endif
    bool drew_extra = false;
    if (state.hp >= 4)
    {
        ensure_hud_hp_extra(r);
        if (g_hud_hp_extra.tex)
        {
            const int ex_id = std::min(5, std::max(0, state.hp - 4));
            const SpriteFrame &ef = HUD_HP_EX_FRAMES[ex_id];
            SDL_Rect src = {ef.x, ef.y, ef.w, ef.h};
            SDL_Rect dst = {21, 668, ef.w, ef.h};
            SDL_RenderCopy(r, g_hud_hp_extra.tex, &src, &dst);
            drew_extra = true;
        }
    }
    if (!drew_extra)
    {
        SDL_Rect src = {hr.x, hr.y, hr.w, hr.h};
        SDL_Rect dst = {21, 668, hr.w, hr.h};
        SDL_RenderCopy(r, hud.tex, &src, &dst);
    }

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
        SDL_Texture *sheet;
        const SpriteFrame &cr = hud_card(r, cidx, hud, sheet);
        int card_x = 108 + i * 18;
        if (fill < 1.0f)
        {
            int vis_h = (int)(cr.h * fill + 0.5f);
            if (vis_h < 1)
                vis_h = 1;
            SDL_Rect csrc = {cr.x, cr.y, cr.w, vis_h};
            SDL_Rect cdst = {card_x, 701 - vis_h, cr.w, vis_h};
            SDL_RenderCopy(r, sheet, &csrc, &cdst);
        }
        else
        {
            SDL_Rect csrc = {cr.x, cr.y, cr.w, cr.h};
            SDL_Rect cdst = {card_x, 701 - cr.h, cr.w, cr.h};
            SDL_RenderCopy(r, sheet, &csrc, &cdst);
        }
    }
}
