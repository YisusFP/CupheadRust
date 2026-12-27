#include "render_anim.h"
#include <algorithm>
#include <cmath>

static const float DEVIL_PLAT_X[MAX_DEVIL_PLATS] = {-697.0f, -372.0f, 7.0f, 350.0f, 640.0f};

static void draw_devil_bg_spr(SDL_Renderer *r, const Sprite *pages, int id, float wx, float wy,
                              SDL_RendererFlip flip = SDL_FLIP_NONE, Uint8 alpha = 255, bool additive = false)
{
    const DevilBgSprite &s = DEVIL_BG_SPRITES[id];
    SDL_Texture *tex = pages[s.page].tex;
    SDL_Rect src = {s.sx, s.sy, s.sw, s.sh};
#ifdef __PSP__
    extern SDL_Texture *psp_devil_bg_detail(bool, int, SDL_Rect &);
    if (SDL_Texture *hq = psp_devil_bg_detail(false, id, src))
        tex = hq;
#endif
    if (!tex)
        return;
    const float z = g_cam_zoom;
    float ox = ((flip & SDL_FLIP_HORIZONTAL) ? (-s.ox - s.dw) : s.ox) * z;
    float oy = ((flip & SDL_FLIP_VERTICAL) ? (-s.oy - s.dh) : s.oy) * z;
    SDL_FRect dst = {to_screen_fx(wx) + ox, to_screen_fy(wy) + oy, s.dw * z, s.dh * z};
    if (additive)
        SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_ADD);
    if (alpha != 255)
        SDL_SetTextureAlphaMod(tex, alpha);
    SDL_RenderCopyExF(r, tex, &src, &dst, 0.0, nullptr, flip);
    if (alpha != 255)
        SDL_SetTextureAlphaMod(tex, 255);
    if (additive)
        SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
}

void draw_devil_frame(SDL_Renderer *r, const Sprite *pages, const DevilSpriteFrame &f,
                      float base_x, float base_y, bool flip_x, bool hit_flash,
                      float scale, Uint8 cr, Uint8 cg, Uint8 cb, Uint8 alpha,
                      float scale_y)
{
    SDL_Texture *tex = pages[f.page].tex;
    if (!tex)
        return;
    const float sx = scale * g_cam_zoom;
    const float sy = ((scale_y < 0.0f) ? scale : scale_y) * g_cam_zoom;
    SDL_Rect src = {f.x, f.y, f.w, f.h};
    float dw = (float)f.dw * sx;
    float dh = (float)f.dh * sy;
    float ox = (float)f.ox * sx;
    float oy = (float)f.oy * sy;
    float draw_x = flip_x ? (base_x - ox - dw) : (base_x + ox);
    SDL_FRect dst = {draw_x, base_y + oy, dw, dh};
    SDL_RendererFlip flip = flip_x ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE;

    if (cr != 255 || cg != 255 || cb != 255)
        SDL_SetTextureColorMod(tex, cr, cg, cb);
    if (alpha != 255)
        SDL_SetTextureAlphaMod(tex, alpha);

    SDL_RenderCopyExF(r, tex, &src, &dst, 0.0, nullptr, flip);

    if (cr != 255 || cg != 255 || cb != 255)
        SDL_SetTextureColorMod(tex, 255, 255, 255);
    if (hit_flash)
        draw_hit_flash(r, tex, src, dst, 0.0, flip);
    if (alpha != 255)
        SDL_SetTextureAlphaMod(tex, 255);
}

static void draw_devil_anim(SDL_Renderer *r, const Sprite *pages, int aid, float t,
                            float wx, float wy, bool flip_x = false, bool hit_flash = false,
                            float scale = 1.0f, Uint8 cr = 255, Uint8 cg = 255, Uint8 cb = 255,
                            Uint8 alpha = 255, float scale_y = -1.0f)
{
    if (aid < 0 || aid >= DEVIL_P1_ANIM_COUNT)
        return;
    const SpriteAnimDef &anim = DEVIL_P1_ANIMS[aid];
    int local = pick_anim_frame(anim, t, false);
#ifdef __PSP__
    extern const Sprite* psp_attack_detail(bool,int,int,DevilSpriteFrame&);
    DevilSpriteFrame frame=DEVIL_P1_FRAMES[anim.start+local];
    extern const Sprite* psp_devil_pose(bool,int,const Sprite*,DevilSpriteFrame&);
    if(const auto* page=psp_devil_pose(true,aid,psp_attack_detail(true,aid,local,frame),frame)){
        draw_devil_frame(r,page,frame,to_screen_fx(wx),to_screen_fy(wy),
                         flip_x,hit_flash,scale,cr,cg,cb,alpha,scale_y);
        return;
    }
#endif
    draw_devil_frame(r, pages, DEVIL_P1_FRAMES[anim.start + local],
                     to_screen_fx(wx), to_screen_fy(wy), flip_x, hit_flash, scale, cr, cg, cb, alpha, scale_y);
}

static void draw_devil_p3_anim(SDL_Renderer *r, const Sprite *pages, int aid, float t,
                               float wx, float wy, bool flip_x = false, bool hit_flash = false,
                               float scale = 1.0f, Uint8 cr = 255, Uint8 cg = 255, Uint8 cb = 255,
                               Uint8 alpha = 255)
{
    if (aid < 0 || aid >= DEVIL_P3_ANIM_COUNT)
        return;
    const SpriteAnimDef &anim = DEVIL_P3_ANIMS[aid];
    int local = pick_anim_frame(anim, t, false);
#ifdef __PSP__
    {
        extern const Sprite* psp_attack_detail(bool,int,int,DevilSpriteFrame&);
        extern const Sprite* psp_devil_detail(int,int,DevilSpriteFrame&);
        DevilSpriteFrame frame=DEVIL_P3_FRAMES[anim.start+local];
        extern const Sprite* psp_cry_detail(int,float,DevilSpriteFrame&);
        const auto* page=psp_cry_detail(aid,t,frame);
        if(!page)page=psp_devil_detail(aid,local,frame);
        if(!page)page=psp_attack_detail(false,aid,local,frame);
        extern const Sprite* psp_devil_pose(bool,int,const Sprite*,DevilSpriteFrame&);
        page=psp_devil_pose(false,aid,page,frame);
        if(page){
            draw_devil_frame(r,page,frame,to_screen_fx(wx),to_screen_fy(wy),
                             flip_x,hit_flash,scale,cr,cg,cb,alpha);
            return;
        }
    }
#endif
    draw_devil_frame(r, pages, DEVIL_P3_FRAMES[anim.start + local],
                     to_screen_fx(wx), to_screen_fy(wy), flip_x, hit_flash, scale, cr, cg, cb, alpha);
}

static void draw_throne_lava_fx(SDL_Renderer *r, const GameState &state, const Assets &assets, float cx)
{
    // Devil_BG_Lava_Spurts + Smoke_Puffs en el abismo volcanico de la sala del trono
    static const float SPURT_X[4] = {-454.9f, -202.2f, 287.1f, 430.8f};
    static const float SPURT_Y[4] = {88.0f, 126.0f, 146.0f, 152.0f};
    static const float SPURT_PHASE[4] = {0.0f, 0.72f, 1.45f, 2.05f};
    for (int i = 0; i < 4; i++)
    {
        float st = std::fmod(state.world_time + SPURT_PHASE[i], 2.50f);
        if (st < 20.0f / 24.0f)
        {
            draw_devil_anim(r, assets.devil_p1, DEVIL_BG_SPURT, st,
                            cx * 0.30f + SPURT_X[i], SPURT_Y[i], (i & 1) != 0);
        }
    }

    static const float SMOKE_X[4] = {-520.0f, -260.0f, 250.0f, 505.0f};
    static const float SMOKE_Y[4] = {-135.0f, -155.0f, -148.0f, -130.0f};
    static const float SMOKE_PHASE[4] = {0.20f, 0.95f, 1.55f, 2.10f};
    for (int i = 0; i < 4; i++)
    {
        float pt = std::fmod(state.world_time + SMOKE_PHASE[i], 2.20f);
        if (pt < 1.0f)
        {
            Uint8 sa = (pt > 0.75f) ? (Uint8)((1.0f - (pt - 0.75f) / 0.25f) * 185.0f) : 185;
            draw_devil_anim(r, assets.devil_p1, DEVIL_BG_SMOKE_PUFF, pt,
                            cx * 0.22f + SMOKE_X[i], SMOKE_Y[i], (i & 1) != 0, false,
                            1.0f, 255, 255, 255, sa);
        }
    }
}

static void draw_devil_imps(SDL_Renderer *r, const GameState &state, const Assets &assets, bool foreground_pass)
{
    for (int i = 0; i < MAX_DEVIL_IMPS; i++)
    {
        const DevilImp &imp = state.devil.imps[i];
        if (!imp.active || imp.foreground != foreground_pass || imp.state_id == 5)
            continue;

        int aid;
        const int st = imp.state_id >= 10 ? imp.state_id - 10 : imp.state_id; // 10..12: asoma y sale corriendo
        if (st == 0)      aid = DEVIL_IMP_PEEK_A;
        else if (st == 1) aid = DEVIL_IMP_PEEK_B;
        else if (st == 2) aid = DEVIL_IMP_PEEK_C;
        else if (imp.state_id == 3) aid = DEVIL_IMP_JUMP;
        else                        aid = DEVIL_IMP_RUN;

        bool flip_x = foreground_pass ? (imp.dir > 0) : (imp.dir < 0);
        // Devil_Demon.prefab: en primer plano se dibuja a TODO COLOR MORADO (255,255,255);
        // en segundo plano lleva el leve tinte carmesi atmosferico del abismo (sin quedar negro!).
        Uint8 cr = foreground_pass ? 255 : 210;
        Uint8 cg = foreground_pass ? 255 : 132;
        Uint8 cb = foreground_pass ? 255 : 145;
        draw_devil_anim(r, assets.devil_p1, aid, imp.anim_time, imp.x, imp.y,
                        flip_x, imp.hit_flash > 0.083f, imp.scale, cr, cg, cb);
    }
}

static void draw_sitting_devil(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    const DevilState &d = state.devil;
    const bool flash = state.enemy.hit_flash > 0.083f;

    if (d.trident_parts_on)
    {
        draw_devil_anim(r, assets.devil_p1, DEVIL_P1_TRIDENT_BODY, d.trident_timer, 6.0f, 42.0f, false, flash);
    }

    // IntroPupils: el cuerpo sigue en el hervor de BoilStart y el hijo "Pupil" gira (clip sitting_devil_pupil)
    const bool pupils = d.body_anim == DEVIL_P1_INTRO_PUPILS;
    draw_devil_anim(r, assets.devil_p1, pupils ? (int)DEVIL_P1_INTRO_WAIT : (int)d.body_anim, state.enemy.anim_time, 6.0f, 42.0f,
                    false, flash);

    if (pupils)
    {
        draw_devil_anim(r, assets.devil_p1, DEVIL_P1_INTRO_PUPILS, state.enemy.anim_time, -86.6f, -84.0f, false, false);
    }
    else if (d.body_anim == DEVIL_P1_INTRO_WAIT)
    {
        draw_devil_anim(r, assets.devil_p1, DEVIL_P1_INTRO_WAIT_PUP, state.enemy.anim_time, -86.6f, -84.0f, false, false);
    }
    else if (d.body_anim == DEVIL_P1_INTRO)
    {
        draw_devil_anim(r, assets.devil_p1, DEVIL_P1_INTRO_PUP, state.enemy.anim_time, -86.6f, -84.0f, false, false);
    }

    if (d.trident_parts_on)
    {
        draw_devil_anim(r, assets.devil_p1, DEVIL_P1_TRIDENT_ATK, d.trident_timer, 6.0f, 42.0f, false, false);
    }

    // Death_Start (3.875 s): el cuerpo termina a los 2.625 s y el esqueleto (hijo TOP) salta al foso de
    // 2.625 a 3.875 s. DEATH_JUMP esta muestreado sobre todo el clip, asi que se usa el tiempo del clip.
    if (d.boss_state == 6 && !d.hole_open && d.death_timer >= 2.625f)
    {
        draw_devil_anim(r, assets.devil_p1, DEVIL_P1_DEATH_JUMP, d.death_timer, 6.0f, 42.0f, false, false);
    }
}

static void draw_devil_attacks(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    const DevilState &d = state.devil;
    const bool boss_flash = state.enemy.hit_flash > 0.083f;

    // 1. Brazos de Carnero (Clap)
    if (d.arm_state != 0)
    {
        // Evita el salto de 3 cuadros cuando arm_timer pasa de 0.17..0.20 a 0.0 al entrar a sub_phase=3.
        float at = (d.arm_anim == DEVIL_P1_ARM_CLAP && d.arm_state == 2) ? d.arm_timer : state.world_time;
        if (d.arm_anim == DEVIL_P1_ARM_CLAP && d.arm_state == 1)
            at = 0.0f;
        draw_devil_anim(r, assets.devil_p1, d.arm_anim, at, d.arm_left_x, -194.0f, false, false);
        draw_devil_anim(r, assets.devil_p1, d.arm_anim, at, d.arm_right_x, -194.0f, true, false);
    }

    // 2. Cabeza de Araña (Spider_Head: comparte HitFlash con Sitting_Devil!)
    if (d.spider_active)
    {
        draw_devil_anim(r, assets.devil_p1, d.spider_anim, d.spider_timer,
                        d.spider_x, d.spider_y, false, boss_flash);
    }

    // 3. Cabeza / cuello de Dragon (Dragon_Head: comparte HitFlash con Sitting_Devil!)
    if (d.dragon_state != 0)
    {
        draw_devil_anim(r, assets.devil_p1, DEVIL_P1_DRAGON_ATK, d.dragon_timer,
                        d.dragon_x, d.dragon_y, !d.dragon_left, boss_flash);
    }

    // 4. Llamas del Tridente (animator_level_devil_orb_projectile.controller exacto)
    for (int i = 0; i < MAX_DEVIL_FLAMES; i++)
    {
        const DevilFlame &fl = d.flames[i];
        if (!fl.active || fl.parried_hidden)
            continue;

        if (fl.anim_time < 0.5f)
        {
            int aid = fl.parryable ? DEVIL_FLAME_SPAWN_PINK : DEVIL_FLAME_SPAWN;
            draw_devil_anim(r, assets.devil_p1, aid, fl.anim_time, fl.x, fl.y);
            continue;
        }

        float ft = fl.anim_time - 0.5f;
        if (fl.kind == 1)
        {
            int aid = fl.parryable ? DEVIL_FLAME_DANCER_PINK : DEVIL_FLAME_DANCER;
            draw_devil_anim(r, assets.devil_p1, aid, ft, fl.x, fl.y);
        }
        else if (fl.kind == 2)
        {
            int aid = fl.parryable ? DEVIL_FLAME_SPIRAL_PINK : DEVIL_FLAME_SPIRAL;
            draw_devil_anim(r, assets.devil_p1, aid, ft, fl.x, fl.y);
        }
        else if (fl.anim_time < 1.0f)
        {
            // Estado dormido 0.5..1.0s: nucleo de chispa + rayos electricos alrededor
            int core_aid = fl.parryable ? DEVIL_FLAME_ZAP_CORE_PINK : DEVIL_FLAME_ZAP_CORE;
            int zap_aid = fl.parryable ? DEVIL_FLAME_ZAP_PINK : DEVIL_FLAME_ZAP;
            draw_devil_anim(r, assets.devil_p1, core_aid, ft, fl.x, fl.y);
            draw_devil_anim(r, assets.devil_p1, zap_aid, ft, fl.x, fl.y);
        }
        else
        {
            // FourFlameBouncer (kind 0) y SixFlameRing (kind 3): SIEMPRE visibles con Fire_Orb A/B/C!
            int var = (int)(fl._fpad & 3) % 3;
            int aid = DEVIL_FLAME_ORB + var * 2 + (fl.parryable ? 1 : 0);
            float sx = 1.0f;
            float sy = 1.0f;
            if (fl.bounce_timer > 0.0f)
            {
                uint8_t axis = (fl._fpad >> 2) & 3;
                if (axis == 1)      { sx = 0.68f; sy = 1.32f; } // rebote en pared
                else if (axis == 2) { sx = 1.32f; sy = 0.68f; } // rebote en piso/techo
            }
            draw_devil_anim(r, assets.devil_p1, aid, fl.anim_time - 1.0f, fl.x, fl.y,
                            false, false, sx, 255, 255, 255, 255, sy);
        }
    }
}

static void draw_devil_underground(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    const DevilState &d = state.devil;
    g_cam_x = state.cam_x + state.shake_x;
    g_cam_y = d.cam_y_off + state.shake_y;
    g_cam_zoom = d.cam_zoom;

    DevilTransView tv = {};
    devil_transition_view(&state, &tv);
    SDL_SetRenderDrawColor(r, 0, 0, 0, 255);
    SDL_RenderClear(r);

    const float wt = state.world_time;

    // 1. Fin de la subida: la cueva (con su negro de abajo) sigue subiendo con Phase1 hasta t=4.3
    //    y el infierno (orders 200..290) aparece encima en 2 s.
    if (tv.phase1_on)
    {
        const float cam_y = g_cam_y;
        g_cam_y = cam_y - tv.scroll;
        draw_devil_cave(r, assets, false);
        draw_devil_cave(r, assets, true);
        g_cam_y = cam_y;
    }
    draw_devil_hell_bg(r, state, assets, tv);

    // 2. Background: Lines (1001), Bottom/Cuello (1900), Cabeza Gigante (2000), TearsLayer (2010)
    const bool head_flash = (state.enemy.hit_flash > 0.083f) && !state.level_won;
    if ((d.p3_head_anim == DEVIL_P3_HEAD_TRANS_A && state.enemy.anim_time < 7.0f / 24.0f) ||
        (d.p3_head_anim == DEVIL_P3_HEAD_TRANS_B && state.enemy.anim_time < 10.0f / 24.0f))
    {
        draw_devil_p3_anim(r, assets.devil_p3, DEVIL_P3_HEAD_LINES, state.enemy.anim_time,
                           d.p3_head_x, 1.0f + tv.head_dy);
    }

    // (la cabeza va dentro de Phase1 hasta el final del scroll: head_dy)
    draw_devil_p3_anim(r, assets.devil_p3, DEVIL_P3_HEAD_BODY, wt, -35.0f, 1.0f + tv.head_dy, false, head_flash);
    const bool head_flip = (d.p3_head_anim == DEVIL_P3_HEAD_BOMB_R &&
                            state.enemy.anim_time >= 2.0f / 24.0f && state.enemy.anim_time < 67.0f / 24.0f);
    draw_devil_p3_anim(r, assets.devil_p3, d.p3_head_anim, state.enemy.anim_time, d.p3_head_x, 1.0f + tv.head_dy,
                       head_flip, head_flash);

    if (d.p3_head_anim == DEVIL_P3_HEAD_CRY_START)
    {
        draw_devil_p3_anim(r, assets.devil_p3, DEVIL_P3_HEAD_TEARS_INTRO, state.enemy.anim_time,
                           d.p3_head_x + 35.0f, 165.0f + tv.head_dy);
    }
    else if (d.p3_head_anim == DEVIL_P3_HEAD_CRY)
    {
        // TearsLayer: hijo de la cabeza en (35, 164) segun la escena (la cabeza esta en y=1).
        draw_devil_p3_anim(r, assets.devil_p3, DEVIL_P3_HEAD_TEARS_LYR, state.enemy.anim_time,
                           d.p3_head_x + 35.0f, 165.0f + tv.head_dy);
    }

    // 3. Default layer: 5 Plataformas moviles de fichas de poker (A..E)
    for (int p = 0; p < MAX_DEVIL_PLATS; p++)
    {
        const DevilPlatform &pl = d.plats[p];
        if (pl.state_id == 5)
            continue;
        draw_devil_p3_anim(r, assets.devil_p3, DEVIL_P3_PLAT_A + p, wt + p * 0.19f, DEVIL_PLAT_X[p], pl.y);
    }

    // 4. Enemies layer: Manos Gigantes (order 0) + Demonios Morados (order 1) + Swoopers + Bomba + Mask de oreja
    for (int i = 0; i < MAX_DEVIL_HANDS; i++)
    {
        const DevilHand &hd = d.hands[i];
        if (hd.state_id == 0 || hd.state_id == 5)
            continue;
        const bool right_side = (i == 1);
        const bool d_flash = hd.hit_flash > 0.083f;
        const float demon_x = hd.x + (right_side ? 146.0f : -146.0f);
        if (hd.state_id == 1 || hd.state_id == 2)
        {
            float ht = (hd.hand_anim == DEVIL_P3_HAND_REL_START) ? hd.timer : wt;
            draw_devil_p3_anim(r, assets.devil_p3, hd.hand_anim, ht, hd.x, hd.hand_y, right_side, false);
        }
        if (hd.state_id >= 2)
            draw_devil_p3_anim(r, assets.devil_p3, hd.demon_anim, hd.anim_time, demon_x, hd.demon_y, right_side, d_flash);
    }

    for (int i = 0; i < MAX_DEVIL_SWOOPERS; i++)
    {
        const DevilSwooper &sw = d.swoopers[i];
        if (!sw.active)
            continue;
        int said;
        float sat = sw.anim_time;
        if (sw.state_id == 0)
        {
            said = DEVIL_P3_SWOOP_SPAWN;
        }
        else if (sw.state_id == 3)
        {
            said = DEVIL_P3_SWOOP_IDLE;
        }
        else if (sw.state_id == 4)
        {
            said = DEVIL_P3_SWOOP_TURN;
        }
        else if (sw.state_id == 5)
        {
            if (sw.anim_time < 7.0f / 24.0f)
            {
                said = DEVIL_P3_SWOOP_SPIN_START;
            }
            else
            {
                said = DEVIL_P3_SWOOP_SPIN;
                sat = sw.anim_time - (7.0f / 24.0f);
            }
        }
        else if (sw.state_id == 7 && sw.anim_time >= (1.5f - 8.0f / 24.0f))
        {
            said = DEVIL_P3_SWOOP_SPIN_END;
            sat = sw.anim_time - (1.5f - 8.0f / 24.0f);
        }
        else if (sw.state_id == 6 || sw.state_id == 7)
        {
            said = DEVIL_P3_SWOOP_SPIN;
        }
        else
        {
            said = DEVIL_P3_SWOOP_FLY;
        }
        draw_devil_p3_anim(r, assets.devil_p3, said, sat, sw.x, sw.y,
                           sw.facing_right, sw.hit_flash > 0.083f);
    }

    for (int i = 0; i < MAX_DEVIL_HAZARDS; i++)
    {
        const DevilP3Hazard &h = d.hazards[i];
        if (!h.active)
            continue;
        if (h.kind == 2) // HAZ_BOMB
        {
            constexpr float shadow_fade_seconds = 1.0f;
            const float shadow_opacity = ((h.sub_state & 0x01) == 0) ? 1.0f : std::max(0.0f, 1.0f - h.timer / shadow_fade_seconds);
            if (shadow_opacity > 0.0f)
                draw_devil_p3_anim(r, assets.devil_p3, DEVIL_P3_BOMB_SHADOW, h.anim_time, h.x, h.y,
                                   false, false, 1.0f, 255, 255, 255, static_cast<Uint8>(255 * shadow_opacity));
            draw_devil_p3_anim(r, assets.devil_p3, DEVIL_P3_BOMB, h.anim_time, h.x, h.y);
        }
        else if (h.kind == 3) // HAZ_BOMB_EXPLO
        {
            if (h.sub_state == 0)
                draw_devil_p3_anim(r, assets.devil_p3, DEVIL_P3_EXPLO_INTRO, h.timer, h.x, h.y);
            else if (h.sub_state == 1)
                draw_devil_p3_anim(r, assets.devil_p3, DEVIL_P3_EXPLO_LOOP, h.timer, h.x, h.y);
            else
                draw_devil_p3_anim(r, assets.devil_p3, DEVIL_P3_EXPLO_OUTRO, h.timer, h.x, h.y);
        }
    }

#ifdef __PSP__
    // Only the alpha of the green source mask belongs on screen.
    if(d.p3_head_anim==DEVIL_P3_HEAD_BOMB_L || d.p3_head_anim==DEVIL_P3_HEAD_BOMB_R){
        extern const Sprite* psp_devil_ear(bool,int,DevilSpriteFrame&);
        DevilSpriteFrame ear{};
        if(auto page=psp_devil_ear(head_flip,int(state.enemy.anim_time*24.f),ear))
            draw_devil_frame(r,page,ear,to_screen_fx(d.p3_head_x),to_screen_fy(1.f+tv.head_dy),
                             head_flip,head_flash,1.f,255,255,255,255);
    }
#else
    // Mask de oreja encima de HAZ_BOMB mientras sale de la oreja
    if (d.p3_head_anim == DEVIL_P3_HEAD_BOMB_L &&
        state.enemy.anim_time >= 35.0f / 24.0f && state.enemy.anim_time < 50.0f / 24.0f)
    {
        draw_devil_p3_anim(r, assets.devil_p3, DEVIL_P3_HEAD_BOMB_MASK,
                           state.enemy.anim_time - 35.0f / 24.0f,
                           d.p3_head_x, 1.0f + tv.head_dy, false, head_flash);
    }
    else if (d.p3_head_anim == DEVIL_P3_HEAD_BOMB_R &&
             state.enemy.anim_time >= 39.0f / 24.0f && state.enemy.anim_time < 53.0f / 24.0f)
    {
        draw_devil_p3_anim(r, assets.devil_p3, DEVIL_P3_HEAD_BOMB_MASK,
                           (state.enemy.anim_time - 39.0f / 24.0f) + 1.0f / 24.0f,
                           d.p3_head_x, 1.0f + tv.head_dy, true, head_flash);
    }

#endif
    // 5. Player layer: Jugador y disparos
    draw_player_shadow(r, state, assets.cuphead);
    draw_vfx(r, state, assets, true);
    draw_player(r, state, assets.cuphead);
    draw_bullets(r, state, assets.cuphead);

    // 6. Projectiles layer: Chips, Pedazos, Hacha Dorada, Calaveras, Lagrimas
    static const int CHIP_PIECE_ANIMS[4] = {
        DEVIL_P3_CHIP_PIECE_A, DEVIL_P3_CHIP_PIECE_B, DEVIL_P3_CHIP_PIECE_C, DEVIL_P3_CHIP_PIECE_D
    };
    static const int TEAR_ANIMS[6] = {
        DEVIL_P3_TEAR_A, DEVIL_P3_TEAR_B, DEVIL_P3_TEAR_C, DEVIL_P3_TEAR_D, DEVIL_P3_TEAR_E, DEVIL_P3_TEAR_F
    };
    for (int i = 0; i < MAX_DEVIL_HAZARDS; i++)
    {
        const DevilP3Hazard &h = d.hazards[i];
        if (!h.active)
            continue;
        switch (h.kind)
        {
        case 0: // HAZ_CHIP (Ficha order 0, llama Top order 1, escala 1.1)
            draw_devil_p3_anim(r, assets.devil_p3, DEVIL_P3_CHIP_FLAME, h.anim_time, h.x, h.y, false, false, 1.1f);
            draw_devil_p3_anim(r, assets.devil_p3, DEVIL_P3_CHIP_TOP, h.anim_time, h.x, h.y, false, false, 1.1f);
            break;
        case 1: // HAZ_CHIP_PIECE
            draw_devil_p3_anim(r, assets.devil_p3, CHIP_PIECE_ANIMS[h.sub_state & 3], h.anim_time, h.x, h.y);
            break;
        case 2: // HAZ_BOMB (dibujada en capa Enemies)
        case 3: // HAZ_BOMB_EXPLO (dibujada en capa Enemies)
            break;
        case 4: // HAZ_AXE (Hacha dorada en espiral)
            if (h.sub_state == 0)
                draw_devil_p3_anim(r, assets.devil_p3, DEVIL_P3_AXE_START, h.anim_time, h.x, h.y);
            else
                draw_devil_p3_anim(r, assets.devil_p3, DEVIL_P3_AXE_LOOP, h.anim_time - (13.0f / 24.0f), h.x, h.y);
            break;
        case 5: // HAZ_SKULL (Calaveras naranjas y rosas parreables)
        {
            bool start_f = h.anim_time < (4.0f / 24.0f);
            int kaid = h.parryable
                ? (start_f ? DEVIL_P3_SKULL_PINK_S : DEVIL_P3_SKULL_PINK_L)
                : (start_f ? DEVIL_P3_SKULL_START : DEVIL_P3_SKULL_LOOP);
            float kt = start_f ? h.anim_time : (h.anim_time - 4.0f / 24.0f);
            draw_devil_p3_anim(r, assets.devil_p3, kaid, kt, h.x, h.y, h.vx < 0.0f);
            break;
        }
        default: // HAZ_TEAR (Lagrimas rosas parreables de Fase 4, 6 variantes)
            draw_devil_p3_anim(r, assets.devil_p3, TEAR_ANIMS[h.sub_state % 6], h.anim_time, h.x, h.y);
            break;
        }
    }

    // 7. Effects layer
    draw_vfx(r, state, assets, false);

}

void draw_devil_world(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    if (state.devil.underground)
    {
        draw_devil_underground(r, state, assets);
        return;
    }

    g_cam_x = state.cam_x + state.shake_x;
    const float cam_y = state.devil.cam_y_off + state.shake_y;
    g_cam_zoom = state.devil.cam_zoom > 0.1f ? state.devil.cam_zoom : 1.0f;

    // Transicion a Fase 2: todo "Phase1" (sala, cueva, Diablo, diablillos y la cabeza gigante) sube
    // tv.scroll; se dibuja moviendo la camara hacia abajo. El jugador y sus disparos no van en Phase1.
    DevilTransView tv = {};
    devil_transition_view(&state, &tv);
    const bool rising = state.devil.boss_state == 7;
    g_cam_y = cam_y - tv.scroll;

    SDL_SetRenderDrawColor(r, 34, 10, 14, 255);
    SDL_RenderClear(r);
    if (rising)
        draw_devil_cave(r, assets, false); // sortingOrder -10, bajo la sala

    float cx = state.cam_x;
    int lava_step = ((int)(state.world_time * 6.0f)) & 7;

    // 1. Volcanes lejanos, cataratas de lava, surtidores (Spurts) y humo de azufre
    draw_devil_bg_spr(r, assets.devil_bg, DEVIL_BG_VOLCANOS, cx * 0.30f + 3.0f, 2.0f);
    draw_devil_bg_spr(r, assets.devil_bg, DEVIL_BG_VOLCANOS, cx * 0.30f + 3.0f, 763.0f, SDL_FLIP_VERTICAL);

    draw_devil_bg_spr(r, assets.devil_bg, DEVIL_BG_LAVA_1_01 + lava_step, cx * 0.30f - 454.9f, 41.8f);
    draw_devil_bg_spr(r, assets.devil_bg, DEVIL_BG_LAVA_1_01 + ((lava_step + 3) & 7), cx * 0.30f - 594.7f, 139.2f, SDL_FLIP_NONE);
    draw_devil_bg_spr(r, assets.devil_bg, DEVIL_BG_LAVA_1_01 + ((lava_step + 5) & 7), cx * 0.30f - 202.2f, 83.8f);
    draw_devil_bg_spr(r, assets.devil_bg, DEVIL_BG_LAVA_2_01 + lava_step, cx * 0.30f + 430.8f, 116.0f);
    draw_devil_bg_spr(r, assets.devil_bg, DEVIL_BG_LAVA_2_01 + ((lava_step + 4) & 7), cx * 0.30f + 287.1f, 108.3f);
    draw_throne_lava_fx(r, state, assets, cx);

    // 2. El suelo queda debajo de los personajes del fondo.
    draw_devil_bg_spr(r, assets.devil_bg, DEVIL_BG_FOREGROUND, 0.0f, 0.0f, SDL_FLIP_NONE,
                      (Uint8)(tv.fg_alpha * 255.0f + 0.5f)); // phase1Foreground: se apaga en 0.5 s

    // 3. Columnas y gran trono del Diablo
    draw_devil_bg_spr(r, assets.devil_bg, DEVIL_BG_PILLARS, cx * 0.08f, -48.0f);
    draw_devil_bg_spr(r, assets.devil_bg, DEVIL_BG_PILLARS_TOP, cx * 0.08f, -27.0f);
    draw_devil_bg_spr(r, assets.devil_bg, DEVIL_BG_CHAIR, cx * 0.04f + 3.0f, 93.0f);

    // 4. Carrera y avisos sobre el decorado, detras del Diablo.
    draw_devil_imps(r, state, assets, false);
    draw_sitting_devil(r, state, assets);

    // 5. Foso al infierno en el cierre de Fase 1
    if (state.devil.hole_open || state.devil.boss_state == 7)
    {
        draw_devil_bg_spr(r, assets.devil_bg, DEVIL_BG_HOLE_MASK, 10.1f, -325.1f);
        draw_devil_anim(r, assets.devil_p1, DEVIL_P1_HOLE_BACK, state.world_time, -24.4f, -481.6f);
    }

    if (rising)
    {
        draw_devil_cave(r, assets, true);
        // La cabeza gigante sube en Idle desde y=-3684 (hija de Phase1 hasta el final del scroll).
        draw_devil_p3_anim(r, assets.devil_p3, DEVIL_P3_HEAD_BODY, state.world_time, -35.0f, 1.0f - 3685.0f);
        draw_devil_p3_anim(r, assets.devil_p3, state.devil.p3_head_anim, state.enemy.anim_time,
                           state.devil.p3_head_x, 1.0f - 3685.0f);
    }

    // 6. Jugador, proyectiles, ataques e imps morados de primer plano
    g_cam_y = cam_y;
    draw_player_shadow(r, state, assets.cuphead);
    draw_vfx(r, state, assets, true);
    draw_player(r, state, assets.cuphead);
    g_cam_y = cam_y - tv.scroll;
    if (state.devil.hole_open || state.devil.boss_state == 7)
    {
        draw_devil_anim(r, assets.devil_p1, DEVIL_P1_HOLE_FRONT, state.world_time, -24.4f, -481.6f);
        if (state.devil.go_sign_on)
            draw_devil_anim(r, assets.devil_p1, DEVIL_P1_GO_SIGN, state.world_time, -4.4f, -217.6f);
    }
    g_cam_y = cam_y;
    draw_bullets(r, state, assets.cuphead);
    g_cam_y = cam_y - tv.scroll;
    draw_devil_imps(r, state, assets, true);
    draw_devil_attacks(r, state, assets);
    g_cam_y = cam_y;
    draw_vfx(r, state, assets, false);
    g_cam_y = cam_y - tv.scroll;

    // 7. Muros de fuego cerrando la arena al abrirse el foso
    if (state.devil.hole_open)
    {
        int fw_step = ((int)(state.world_time * 12.0f)) & 7;
        float lx = state.devil.firewall_left_x;
        float rx = state.devil.firewall_right_x;
        SDL_RendererFlip rflip = (SDL_RendererFlip)(SDL_FLIP_HORIZONTAL | SDL_FLIP_VERTICAL);

        draw_devil_bg_spr(r, assets.devil_bg, DEVIL_BG_FIREWALL_A_01 + ((fw_step + 5) & 7), lx - 315.0f, -1.7f);
        draw_devil_bg_spr(r, assets.devil_bg, DEVIL_BG_FIREWALL_A_01 + ((fw_step + 2) & 7), lx - 151.0f, -1.7f);
        draw_devil_bg_spr(r, assets.devil_bg, DEVIL_BG_FIREWALL_A_01 + fw_step, lx, -1.7f);

        draw_devil_bg_spr(r, assets.devil_bg, DEVIL_BG_FIREWALL_A_01 + ((fw_step + 1) & 7), rx + 315.0f, -1.7f, rflip);
        draw_devil_bg_spr(r, assets.devil_bg, DEVIL_BG_FIREWALL_A_01 + ((fw_step + 6) & 7), rx + 151.0f, -1.7f, rflip);
        draw_devil_bg_spr(r, assets.devil_bg, DEVIL_BG_FIREWALL_A_01 + ((fw_step + 4) & 7), rx, -1.7f, rflip);
    }

    g_cam_y = cam_y;
    if (!rising && g_cam_y < 0.0f)
    {
        draw_rect(r, 0, (int)(720.0f + g_cam_y), 1280, (int)(-g_cam_y) + 2, 18, 6, 10);
    }
}
