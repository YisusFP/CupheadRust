#include "house_tutorial.h"
#include "render.h"
#include "render_anim.h"
#include <cmath>
#include <cstdio>

namespace
{
static uint32_t g_intro_sfx_var = 0;

static inline float wx_to_sx(float wx, float cam_x) { return (wx - cam_x) + 640.0f; }
static inline float wy_to_sy(float wy) { return 360.0f - wy; }

static double intro_shot_angle(float vx, float vy)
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

static void play_var(AudioEngine &audio, const SoundClip *set, int count, float vol)
{
    for (int i = 0; i < count; i++)
    {
        int idx = (int)((g_intro_sfx_var + (uint32_t)i) % (uint32_t)count);
        if (set[idx].data)
        {
            g_intro_sfx_var = (uint32_t)(idx + 1);
            audio_play_sfx_unlocked(&audio, &set[idx], vol, 1.0f);
            return;
        }
    }
}

static void dispatch_intro_player_audio(AudioEngine &audio, const SoundBank &bank,
                                        const IntroPlayer &p, bool &prev_shoot)
{
    uint32_t f = p.sfx_flags;
    bool sh_chg = (p.is_shooting != prev_shoot);
    if (!f && !sh_chg)
        return;
    if (audio.dev)
        SDL_LockAudioDevice(audio.dev);
    if (f & SFX_JUMP)       play_var(audio, bank.sfx_jump, 3, 0.50f);
    if (f & SFX_DASH)       play_var(audio, bank.sfx_dash, 3, 0.80f);
    if (f & SFX_PARRY)      play_var(audio, bank.sfx_parry, 2, 1.00f);
    if (f & SFX_PARRY_FULL) audio_play_sfx_unlocked(&audio, &bank.sfx_parry_full, 1.00f, 1.0f);
    if (f & SFX_EX_FIRE)    play_var(audio, bank.sfx_ex_fire, 4, 1.00f);
    if (f & SFX_EX_HIT)     play_var(audio, bank.sfx_ex_hit, 3, 0.60f);
    if (f & SFX_LAND)       play_var(audio, bank.sfx_land, 2, 0.25f);
    if (sh_chg)
    {
        if (p.is_shooting)
            audio_play_sfx_unlocked(&audio, &bank.sfx_shoot, 0.18f, 1.0f);
        audio_set_shoot_loop_unlocked(&audio, &bank.sfx_shoot_loop, p.is_shooting, 0.20f);
        prev_shoot = p.is_shooting;
    }
    if (audio.dev)
        SDL_UnlockAudioDevice(audio.dev);
}

static void draw_intro_film_grain(SDL_Renderer *r, SDL_Texture *grain_tex, float world_time)
{
    // El grano ahora lo dibuja film_grain.cpp una sola vez por cuadro, despues de la aberracion cromatica.
    (void)r; (void)grain_tex;
    return;
    if (!grain_tex)
        return;
    int step = (int)(world_time / 0.025f);
    if (step < 0)
        step = 0;
    const int CYCLE = 7 * 24 + 32;
    int cycle_idx = step / CYCLE;
    int in_cycle = step % CYCLE;
    int loop_idx, frame;
    if (in_cycle < 7 * 24)
    {
        loop_idx = cycle_idx * 8 + (in_cycle / 24);
        frame = in_cycle % 24;
    }
    else
    {
        loop_idx = cycle_idx * 8 + 7;
        frame = in_cycle - 7 * 24;
    }
    uint32_t h = (uint32_t)loop_idx * 2654435761u;
    int flip_bits = 0;
    if (h & 1u) flip_bits |= SDL_FLIP_HORIZONTAL;
    if (h & 2u) flip_bits |= SDL_FLIP_VERTICAL;
    SDL_Rect src = {(frame % 4) * 512, (frame / 4) * 256, 512, 256};
    SDL_FRect dst = {0.0f, 0.0f, 1280.0f, 720.0f};
    SDL_RenderCopyExF(r, grain_tex, &src, &dst, 0.0, nullptr, (SDL_RendererFlip)flip_bits);
}

static void draw_intro_player(SDL_Renderer *r, const IntroPlayer &p, const Sprite cuphead_pages[],
                              float cam_x, float ground_y)
{
    // Sombra en el suelo
    if (!p.grounded || p.dash_timer > 0.0f)
    {
        float dist = p.y - ground_y;
        if (dist >= 0.0f && dist < 250.0f)
        {
            const SpriteAnimDef &sa = CUPHEAD_ANIMS[ANIM_SHADOW];
            int idx = (int)(dist / 250.0f * (float)sa.count);
            if (idx < 0) idx = 0;
            if (idx >= sa.count) idx = sa.count - 1;
            draw_sprite_frame(r, cuphead_pages, CUPHEAD_FRAMES[sa.start + idx],
                              wx_to_sx(p.x, cam_x), wy_to_sy(ground_y), false, false);
        }
    }

    int id = (p.anim_id < ANIM_COUNT) ? p.anim_id : 0;
    const SpriteAnimDef &anim = CUPHEAD_ANIMS[id];
    int local = pick_anim_frame(anim, p.anim_time, id == ANIM_IDLE || id == ANIM_DUCK);
    const SpriteFrame &f = CUPHEAD_FRAMES[anim.start + local];
    draw_sprite_frame(r, cuphead_pages, f, wx_to_sx(p.x, cam_x), wy_to_sy(p.y), p.facing < 0, false);
}

static void draw_intro_bullets(SDL_Renderer *r, const IntroBullet bullets[], const IntroExBullet exs[],
                               float world_time, const Sprite cuphead_pages[], float cam_x)
{
    const SpriteAnimDef &pa = CUPHEAD_ANIMS[ANIM_PEASHOT];
    const SpriteFrame &pf = CUPHEAD_FRAMES[pa.start + pick_anim_frame(pa, world_time, false)];
    for (int i = 0; i < MAX_INTRO_BULLETS; i++)
    {
        if (!bullets[i].active)
            continue;
        draw_rotated_sprite_frame(r, cuphead_pages, pf, wx_to_sx(bullets[i].x, cam_x),
                                  wy_to_sy(bullets[i].y), intro_shot_angle(bullets[i].vx, bullets[i].vy));
    }
    for (int i = 0; i < MAX_INTRO_EX; i++)
    {
        const IntroExBullet &ex = exs[i];
        if (!ex.active)
            continue;
        int aid = ex.dead ? ANIM_PEASHOT_EX_DIE : (ex.anim_time < 0.125f ? ANIM_PEASHOT_EX_INTRO : ANIM_PEASHOT_EX_LOOP);
        float t = (aid == ANIM_PEASHOT_EX_LOOP) ? (ex.anim_time - 0.125f) : ex.anim_time;
        const SpriteAnimDef &ea = CUPHEAD_ANIMS[aid];
        const SpriteFrame &ef = CUPHEAD_FRAMES[ea.start + pick_anim_frame(ea, t, false)];
        draw_rotated_sprite_frame(r, cuphead_pages, ef, wx_to_sx(ex.x, cam_x), wy_to_sy(ex.y),
                                  intro_shot_angle(ex.vx, ex.vy), ex.vx < -1.0f);
    }
}

static void draw_intro_vfx(SDL_Renderer *r, const IntroVfx vfx[], const Sprite cuphead_pages[],
                           const Sprite *explo_pages, float cam_x)
{
    for (int i = 0; i < MAX_INTRO_VFX; i++)
    {
        const IntroVfx &v = vfx[i];
        if (!v.active)
            continue;
        float sx = wx_to_sx(v.x, cam_x);
        float sy = wy_to_sy(v.y);
        if (v.kind == VFX_BOSS_EXPLO && explo_pages)
        {
            const SpriteAnimDef &ea = EXPLO_ANIMS[BOSS_EXPLO];
            int idx = ea.start + pick_anim_frame(ea, v.anim_time, false);
            draw_sprite_frame(r, explo_pages, EXPLO_FRAMES[idx], sx, sy, false, false);
            continue;
        }
        int aid = -1;
        switch (v.kind)
        {
            case VFX_PARRY:          aid = ANIM_PARRY_FX; break;
            case VFX_GROUND_DUST:    aid = ANIM_GROUND_DUST; break;
            case VFX_DASH_DUST:      aid = ANIM_DASH_DUST; break;
            case VFX_RUN_DUST:       aid = ANIM_RUN_DUST; break;
            case VFX_PEASHOT_MUZZLE: aid = ANIM_PEASHOT_MUZZLE; break;
            case VFX_PEASHOT_DIE:    aid = ANIM_PEASHOT_DIE; break;
            case VFX_EX_CHARGE:      aid = ANIM_EX_CHARGE; break;
            case VFX_EX_HIT:         aid = ANIM_PARRY_FX_B; break;
            default: break;
        }
        if (aid >= 0)
        {
            const SpriteAnimDef &a = CUPHEAD_ANIMS[aid];
            int idx = a.start + pick_anim_frame(a, v.anim_time, false);
            draw_sprite_frame(r, cuphead_pages, CUPHEAD_FRAMES[idx], sx, sy, v.facing < 0, false);
        }
    }
}

static void draw_tut_hud(SDL_Renderer *r, const IntroPlayer &p, const Sprite &hud)
{
    if (!hud.tex)
        return;
    const SpriteFrame &hr = HUD_HP_RECTS[HUD_HP_3];
    SDL_Rect src = {hr.x, hr.y, hr.w, hr.h};
    SDL_Rect dst = {21, 668, hr.w, hr.h};
    SDL_RenderCopy(r, hud.tex, &src, &dst);

    const bool full_super = p.super_meter >= 50.0f;
    for (int i = 0; i < 5; i++)
    {
        float fill = (p.super_meter - (float)i * 10.0f) / 10.0f;
        if (fill <= 0.0f)
            continue;
        if (fill > 1.0f)
            fill = 1.0f;
        int cidx = HUD_CARD_1;
        if (full_super)
        {
            static const int SPIN[6] = {HUD_CARD_2, HUD_CARD_4, HUD_CARD_6, HUD_CARD_5, HUD_CARD_3, HUD_CARD_1};
            cidx = SPIN[((int)(p.world_time * 12.0f) + i) % 6];
        }
        else if (fill >= 1.0f)
        {
            cidx = HUD_CARD_6;
        }
        const SpriteFrame &cr = HUD_HP_RECTS[cidx];
        int card_x = 108 + i * 18;
        int vis_h = (fill < 1.0f) ? (int)(cr.h * fill + 0.5f) : cr.h;
        if (vis_h < 1) vis_h = 1;
        SDL_Rect csrc = {cr.x, cr.y, cr.w, vis_h};
        SDL_Rect cdst = {card_x, 701 - vis_h, cr.w, vis_h};
        SDL_RenderCopy(r, hud.tex, &csrc, &cdst);
    }
}
} // namespace

// =========================================================================
// ELDER KETTLE'S HOUSE
// =========================================================================

void house_load_assets(SDL_Renderer *r, HouseAssets &a, bool mugman_palette)
{
    if (a.loaded)
        return;
    a.bg = load_sprite(r, "assets/house_bg.png", SDL_BLENDMODE_NONE);
    a.fg = load_sprite(r, "assets/house_fg.png", SDL_BLENDMODE_BLEND);
    a.sprites = load_sprite(r, "assets/house_sprites.png", SDL_BLENDMODE_BLEND);
    char path[64];
    for (int i = 0; i < CUPHEAD_ATLAS_PAGES; i++)
    {
        std::snprintf(path, sizeof(path), "assets/cuphead_atlas_%d.png", i);
        a.cuphead[i] = load_sprite(r, path, SDL_BLENDMODE_BLEND, mugman_palette);
    }
    for (int i = 0; i < 4; i++)
    {
        std::snprintf(path, sizeof(path), "assets/audio/sfx_ek_talk_%02d.wav", i + 1);
        a.sfx_ek_talk[i] = load_wav(path);
    }
    a.sfx_potion_poof = load_wav("assets/audio/sfx_potion_poof.wav");
    a.loaded = true;
}

void house_free_assets(HouseAssets &a)
{
    if (!a.loaded)
        return;
    free_sprite(a.bg);
    free_sprite(a.fg);
    free_sprite(a.sprites);
    for (int i = 0; i < CUPHEAD_ATLAS_PAGES; i++)
        free_sprite(a.cuphead[i]);
    for (int i = 0; i < 4; i++)
        free_wav(&a.sfx_ek_talk[i]);
    free_wav(&a.sfx_potion_poof);
    a.loaded = false;
}

void house_dispatch_audio(AudioEngine &audio, const SoundBank &bank, const HouseAssets &ha,
                          const HouseState &hs, bool &prev_shoot)
{
    dispatch_intro_player_audio(audio, bank, hs.player, prev_shoot);
    if (!hs.house_sfx || !ha.loaded)
        return;
    if (audio.dev)
        SDL_LockAudioDevice(audio.dev);
    if (hs.house_sfx & HOUSE_SFX_TALK)
        play_var(audio, ha.sfx_ek_talk, 4, 0.72f);
    if (hs.house_sfx & HOUSE_SFX_POTION)
        audio_play_sfx_unlocked(&audio, &ha.sfx_potion_poof, 0.80f, 1.0f);
    if (audio.dev)
        SDL_UnlockAudioDevice(audio.dev);
}

static void draw_house_anim(SDL_Renderer *r, const Sprite &sheet, int anim_id, float time,
                            float wx, float wy, Uint8 alpha = 255)
{
    const SpriteAnimDef &a = HOUSE_ANIMS[anim_id];
    int idx = a.start + pick_anim_frame(a, time, false);
    draw_sprite_frame(r, &sheet, HOUSE_FRAMES[idx], wx_to_sx(wx, 0.0f), wy_to_sy(wy), false, false, alpha);
}

void house_render(SDL_Renderer *r, const HouseState &hs, const HouseAssets &ha,
                  SDL_Texture *film_grain, bool show_debug, bool present)
{
    SDL_SetRenderDrawColor(r, 20, 16, 14, 255);
    SDL_RenderClear(r);

    if (ha.bg.tex)
        SDL_RenderCopy(r, ha.bg.tex, nullptr, nullptr);

    // Resplandor animado de la chimenea (suave parpadeo calido)
    float flicker = 0.68f + 0.20f * std::sin(hs.ek_anim_time * 7.5f) + 0.10f * std::sin(hs.ek_anim_time * 13.0f);
    Uint8 glow_a = (Uint8)(flicker * 255.0f);
    draw_house_anim(r, ha.sprites, HOUSE_FIRE_GLOW, 0.0f, 345.8f, -163.7f, glow_a);

    // Notas musicales del fonografo
    draw_house_anim(r, ha.sprites, HOUSE_NOTES, hs.notes_anim_time, -94.7f, 109.3f);

    // Elder Kettle (Idle o Hablando)
    int ek_aid = hs.dialogue_active ? HOUSE_EK_TALK : HOUSE_EK_IDLE;
    draw_house_anim(r, ha.sprites, ek_aid, hs.ek_anim_time, 527.0f, -272.0f);

    // Cuphead, disparos y VFX
    draw_intro_player(r, hs.player, ha.cuphead, 0.0f, -240.0f);
    draw_intro_bullets(r, hs.bullets, hs.ex_bullets, hs.player.world_time, ha.cuphead, 0.0f);
    draw_intro_vfx(r, hs.vfx, ha.cuphead, nullptr, 0.0f);

    // Sillon, sofa y vineta en primer plano
    if (ha.fg.tex)
        SDL_RenderCopy(r, ha.fg.tex, nullptr, nullptr);

    // Burbujas de interaccion o dialogo de Elder Kettle
    float bob = std::sin(hs.player.world_time * 5.0f) * 4.0f;
    if (hs.dialogue_active)
    {
        int dlg_id = HOUSE_DLG_0 + ((hs.dialogue_page <= 2) ? hs.dialogue_page : 2);
        draw_house_anim(r, ha.sprites, dlg_id, 0.0f, 220.0f, 95.0f);
    }
    else if (hs.prompt == HOUSE_ZONE_EXIT)
    {
        draw_house_anim(r, ha.sprites, HOUSE_PROMPT_EXIT, 0.0f, -530.0f, -65.0f + bob);
    }
    else if (hs.prompt == HOUSE_ZONE_TUTORIAL)
    {
        draw_house_anim(r, ha.sprites, HOUSE_PROMPT_TUTORIAL, 0.0f, -60.0f, -55.0f + bob);
    }
    else if (hs.prompt == HOUSE_ZONE_TALK)
    {
        draw_house_anim(r, ha.sprites, HOUSE_PROMPT_TALK, 0.0f, 430.0f, 35.0f + bob);
    }

    draw_intro_film_grain(r, film_grain, hs.player.world_time);

    if (show_debug)
    {
        int px = (int)wx_to_sx(hs.player.x, 0.0f);
        int py = (int)wy_to_sy(hs.player.y + 56.0f);
        draw_box(r, px - 24, py - 56, 48, 112, 80, 255, 80);
    }

    if (present)
        SDL_RenderPresent(r);
}

// =========================================================================
// TUTORIAL LEVEL (scene_level_tutorial.unity)
// =========================================================================

void tutorial_load_assets(SDL_Renderer *r, TutorialAssets &a, bool mugman_palette)
{
    if (a.loaded)
        return;
    a.bg = load_sprite(r, "assets/tutorial_bg.png", SDL_BLENDMODE_NONE);
    a.fg = load_sprite(r, "assets/tutorial_fg.png", SDL_BLENDMODE_BLEND);
    char path[64];
    for (int i = 0; i < TUTORIAL_ATLAS_PAGES; i++)
    {
        std::snprintf(path, sizeof(path), "assets/tutorial_atlas_%d.png", i);
        a.atlas[i] = load_sprite(r, path);
    }
    for (int i = 0; i < CUPHEAD_ATLAS_PAGES; i++)
    {
        std::snprintf(path, sizeof(path), "assets/cuphead_atlas_%d.png", i);
        a.cuphead[i] = load_sprite(r, path, SDL_BLENDMODE_BLEND, mugman_palette);
    }
    for (int i = 0; i < EXPLO_ATLAS_PAGES; i++)
    {
        std::snprintf(path, sizeof(path), "assets/explo_atlas_%d.png", i);
        a.explo[i] = load_sprite(r, path);
    }
    a.hud = load_sprite(r, "assets/hud_atlas.png");
    a.sfx_explode = load_wav("assets/audio/sfx_object_explode.wav");
    a.sfx_coin = load_wav("assets/audio/sfx_coin_pickup.wav");
    a.sfx_revive = load_wav("assets/audio/sfx_player_revive.wav");
    a.loaded = true;
}

void tutorial_free_assets(TutorialAssets &a)
{
    if (!a.loaded)
        return;
    free_sprite(a.bg);
    free_sprite(a.fg);
    for (int i = 0; i < TUTORIAL_ATLAS_PAGES; i++)
        free_sprite(a.atlas[i]);
    for (int i = 0; i < CUPHEAD_ATLAS_PAGES; i++)
        free_sprite(a.cuphead[i]);
    for (int i = 0; i < EXPLO_ATLAS_PAGES; i++)
        free_sprite(a.explo[i]);
    free_sprite(a.hud);
    free_wav(&a.sfx_explode);
    free_wav(&a.sfx_coin);
    free_wav(&a.sfx_revive);
    a.loaded = false;
}

void tutorial_dispatch_audio(AudioEngine &audio, const SoundBank &bank, const TutorialAssets &ta,
                             const TutorialState &ts, bool &prev_shoot)
{
    dispatch_intro_player_audio(audio, bank, ts.player, prev_shoot);
    if (!ts.tut_sfx || !ta.loaded)
        return;
    if (audio.dev)
        SDL_LockAudioDevice(audio.dev);
    if (ts.tut_sfx & TUT_SFX_EXPLODE)
        audio_play_sfx_unlocked(&audio, &ta.sfx_explode, 0.85f, 1.0f);
    if (ts.tut_sfx & TUT_SFX_COIN)
        audio_play_sfx_unlocked(&audio, &ta.sfx_coin, 0.80f, 1.0f);
    if (ts.tut_sfx & TUT_SFX_REVIVE)
        audio_play_sfx_unlocked(&audio, &ta.sfx_revive, 0.85f, 1.0f);
    if (audio.dev)
        SDL_UnlockAudioDevice(audio.dev);
}

static void draw_tut_anim(SDL_Renderer *r, const TutorialAssets &ta, int anim_id, float time,
                          float wx, float wy, float cam_x, bool hit_flash = false)
{
    float sx = wx_to_sx(wx, cam_x);
    if (sx < -420.0f || sx > 1700.0f)
        return;
    const SpriteAnimDef &a = TUTORIAL_ANIMS[anim_id];
    int idx = a.start + pick_anim_frame(a, time, false);
    draw_sprite_frame(r, ta.atlas, TUTORIAL_FRAMES[idx], sx, wy_to_sy(wy), false, hit_flash);
}

void tutorial_render(SDL_Renderer *r, const TutorialState &ts, const TutorialAssets &ta,
                     SDL_Texture *film_grain, bool show_debug, bool present)
{
    SDL_SetRenderDrawColor(r, 232, 222, 198, 255);
    SDL_RenderClear(r);

    if (ta.bg.tex)
        SDL_RenderCopy(r, ta.bg.tex, nullptr, nullptr);

    float cx = ts.cam_x;

    // 1. Etiquetas tipograficas y flechas del cuaderno de bocetos (posiciones de scene_level_tutorial.unity)
    draw_tut_anim(r, ta, TUT_SIGN_TITLE,     0.0f, -360.0f,   75.0f, cx);
    draw_tut_anim(r, ta, TUT_SIGN_DUCK,      0.0f,  218.0f,   40.0f, cx);
    draw_tut_anim(r, ta, TUT_ARR_DUCK,       0.0f,  217.8f, -121.4f, cx);
    draw_tut_anim(r, ta, TUT_SIGN_JUMP,      0.0f,  770.0f, -150.0f, cx);
    draw_tut_anim(r, ta, TUT_ARR_JUMP,       0.0f,  841.8f,  -30.1f, cx);
    draw_tut_anim(r, ta, TUT_SIGN_DASH,      0.0f, 1410.0f,  215.0f, cx);
    draw_tut_anim(r, ta, TUT_ARR_DASH,       0.0f, 1588.0f,  278.0f, cx);
    draw_tut_anim(r, ta, TUT_SIGN_DESCEND,   0.0f, 2040.0f, -135.0f, cx);
    draw_tut_anim(r, ta, TUT_SIGN_SHOOT,     0.0f, 2737.0f,   45.0f, cx);
    draw_tut_anim(r, ta, TUT_SIGN_LOCK,      0.0f, 3177.0f,   45.0f, cx);
    draw_tut_anim(r, ta, TUT_ARR_LOCK,       0.0f, 3531.0f,  -17.0f, cx);
    draw_tut_anim(r, ta, TUT_SIGN_PARRY,     0.0f, 4355.0f,  265.0f, cx);
    draw_tut_anim(r, ta, TUT_ARR_P1,         0.0f, 4110.0f,  -49.0f, cx);
    draw_tut_anim(r, ta, TUT_ARR_P2,         0.0f, 4356.0f,  -49.0f, cx);
    draw_tut_anim(r, ta, TUT_ARR_P3,         0.0f, 4602.0f,  -49.0f, cx);
    draw_tut_anim(r, ta, TUT_ARR_PBN,        0.0f, 4733.0f,  175.0f, cx);
    draw_tut_anim(r, ta, TUT_SIGN_RESURRECT, 0.0f, 5510.0f,  220.0f, cx);
    draw_tut_anim(r, ta, TUT_ARR_REV,        0.0f, 5274.8f,  196.2f, cx);
    draw_tut_anim(r, ta, TUT_SIGN_EX,        0.0f, 5960.0f,    5.0f, cx);
    draw_tut_anim(r, ta, TUT_SIGN_COIN,      0.0f, 6755.0f,  200.0f, cx);

    // 2. Obstaculos y plataformas (posiciones exactas de Unity)
    draw_tut_anim(r, ta, TUT_CUBE_1,     0.0f, 1071.1f, -297.3f, cx);
    draw_tut_anim(r, ta, TUT_CYL_PLAT,   0.0f, 2022.0f,  105.0f, cx);
    if (ts.pyramid_alive)
    {
        draw_tut_anim(r, ta, TUT_PLINTH_BEF,  0.0f, 3698.0f, -283.2f, cx);
        draw_tut_anim(r, ta, TUT_PYRAMID_TOP, 0.0f, 3711.3f,   23.1f, cx);
        draw_tut_anim(r, ta, TUT_TARGET, ts.target_anim_time, 3713.0f, 145.0f, cx, ts.target_flash > 0.0f);
    }
    else
    {
        draw_tut_anim(r, ta, TUT_PLINTH_AFT, 0.0f, 3698.0f, -283.2f, cx);
    }

    // 3 Esferas de Parry Slap
    static const float SPH_X[3] = {4115.0f, 4361.0f, 4607.0f};
    static const int SPH_NORM[3] = {TUT_SPHERE_N2, TUT_SPHERE_N1, TUT_SPHERE_N2};
    static const int SPH_PINK[3] = {TUT_SPHERE_P2, TUT_SPHERE_P1, TUT_SPHERE_P2};
    for (int i = 0; i < 3; i++)
    {
        int aid = (ts.active_sphere == (uint8_t)i) ? SPH_PINK[i] : SPH_NORM[i];
        draw_tut_anim(r, ta, aid, 0.0f, SPH_X[i], 70.0f, cx);
    }

    draw_tut_anim(r, ta, TUT_CYLINDER_1, 0.0f, 4896.0f, -284.0f, cx);
    draw_tut_anim(r, ta, TUT_CUBE_2,     0.0f, 5121.0f, -297.3f, cx);

    // Fantasma de resurreccion
    int ghost_aid = ts.ghost_reviving ? TUT_GHOST_REVIVE : TUT_GHOST_IDLE;
    draw_tut_anim(r, ta, ghost_aid, ts.ghost_anim_time, 5154.0f, ts.ghost_y, cx);

    draw_tut_anim(r, ta, TUT_CUBE_2, 0.0f, 6762.0f, -297.3f, cx);
    if (!ts.coin_collected)
        draw_tut_anim(r, ta, TUT_COIN, ts.coin_anim_time, 6774.7f, 27.4f, cx);

    // Puerta de salida
    draw_tut_anim(r, ta, TUT_DOOR, 0.0f, 7502.0f, -275.0f, cx);
    if (ts.prompt_exit)
    {
        float bob = std::sin(ts.player.world_time * 5.0f) * 4.0f;
        draw_tut_anim(r, ta, TUT_PROMPT_EXIT, 0.0f, 7497.0f, 55.0f + bob, cx);
    }

    // 3. Cuphead, proyectiles y VFX
    draw_intro_player(r, ts.player, ta.cuphead, cx, -275.0f);
    draw_intro_bullets(r, ts.bullets, ts.ex_bullets, ts.player.world_time, ta.cuphead, cx);
    draw_intro_vfx(r, ts.vfx, ta.cuphead, ta.explo, cx);

    // 4. Marco superior del cuaderno, HUD y grano de pelicula
    if (ta.fg.tex)
        SDL_RenderCopy(r, ta.fg.tex, nullptr, nullptr);

    draw_tut_hud(r, ts.player, ta.hud);
    draw_intro_film_grain(r, film_grain, ts.player.world_time);

    if (show_debug)
    {
        int px = (int)wx_to_sx(ts.player.x, cx);
        int ph = (ts.player.ducking || ts.player.dash_timer > 0.0f) ? 44 : (!ts.player.grounded ? 82 : 112);
        int py = (int)wy_to_sy(ts.player.y + (float)ph);
        draw_box(r, px - 24, py, 48, ph, 80, 255, 80);
    }

    if (present)
        SDL_RenderPresent(r);
}
