// Hilda Berg (scene_level_flying_blimp): cielo, jefa/constelaciones, luna y avion. Esbirros, proyectiles y
// OVNIs en render_blimp_objects.cpp. La logica vive en core/src/levels/blimp; aqui solo se dibuja lo que
// devuelve blimp_view().
#include "render_blimp_draw.h"
#include "render_blimp_bg.h"
#include <cmath>
#ifdef CUPHEAD_PSP_OPT
void forecast_pose(const Sprite *, const SpriteFrame &, unsigned);
#endif

namespace
{
int pick(const SpriteAnimDef &a, float t)
{
    if (a.count == 0)
        return 0;
    const int step = (t > 0.0f) ? (int)(t * a.fps) : 0;
    if (a.loop)
        return step % a.count;
    return step < a.count ? step : a.count - 1;
}

uint8_t g_blimp_tint_r = 255;
uint8_t g_blimp_tint_g = 255;
uint8_t g_blimp_tint_b = 255;

void draw_frame(SDL_Renderer *r, const Sprite *pages, const SpriteFrame &f, float sx, float sy, bool flip, double angle,
                Uint8 alpha, int flash, float scale)
{
    SDL_Texture *tex = pages[f.page].tex;
    if (!tex)
        return;
    const float z = g_cam_zoom * scale;
    const float fw = f.w * z, fh = f.h * z, fox = f.ox * z, foy = f.oy * z;
    const SDL_Rect src = {f.x, f.y, f.w, f.h};
    const SDL_FRect dst = flip ? SDL_FRect{sx - fox - fw, sy + foy, fw, fh} : SDL_FRect{sx + fox, sy + foy, fw, fh};
    const SDL_FPoint pivot = {flip ? fw + fox : -fox, -foy};
    const SDL_RendererFlip fl = flip ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE;
    if (alpha != 255)
        SDL_SetTextureAlphaMod(tex, alpha);
    const bool tinted = (g_blimp_tint_r != 255 || g_blimp_tint_g != 255 || g_blimp_tint_b != 255);
    if (tinted)
        SDL_SetTextureColorMod(tex, g_blimp_tint_r, g_blimp_tint_g, g_blimp_tint_b);
    SDL_RenderCopyExF(r, tex, &src, &dst, angle, &pivot, fl);
    if (flash)
        draw_hit_screen(r, tex, src, dst, angle, fl, &pivot, flash);
    if (tinted)
        SDL_SetTextureColorMod(tex, 255, 255, 255);
    if (alpha != 255)
        SDL_SetTextureAlphaMod(tex, 255);
}
}

void blimp_draw_anim(SDL_Renderer *r, const BlimpAtlas &a, int anim, float t, float wx, float wy, bool flip,
                     double angle, Uint8 alpha, int flash, float scale)
{
    if (!a.frames || !a.pages || anim < 0 || anim >= a.count)
        return;
    const SpriteAnimDef &d = a.anims[anim];
    if (d.count == 0)
        return;
    const SpriteFrame &f = a.frames[d.start + pick(d, t)];
    if (f.w == 0) // sprite null en el clip (p. ej. un hijo que ese cuadro no muestra)
        return;
    draw_frame(r, a.pages, f, to_screen_fx(wx), to_screen_fy(wy), flip, angle, alpha, flash, scale);
#ifdef CUPHEAD_PSP_OPT
    // Solo la jefa y sus nubes: sus poses cambian de hoja y se notaba un tiron en cada cambio de fase.
    if (f.w * f.h < 30000)
        return;
    const int now = pick(d, t), next = pick(d, t + 1.0f / d.fps);
    if (next != now)
        forecast_pose(a.pages, a.frames[d.start + next], 2);
    if (a.anims != BLIMP_ANIMS)
        return;
    // Clip que sigue en los animadores de la jefa (BL_BASE_BL) y de la luna (BL_BASE_BM).
    static const uint8_t follow[][2] = {
        {0, 18},  {18, 19}, {19, 17}, {1, 2},   {2, 4},   {4, 5},   {5, 6},   {6, 29},  {8, 9},   {9, 10},  {10, 17}, {11, 12},
        {12, 17}, {20, 17}, {16, 25}, {25, 26}, {41, 42}, {42, 43}, {43, 44}, {44, 45}, {45, 46}, {46, 48}, {48, 49}, {49, 50},
        {50, 51}, {51, 46},
    };
    for (const auto &pair : follow)
        if (pair[0] == anim)
            forecast_pose(a.pages, a.frames[a.anims[pair[1]].start], 1);
#endif
}

float blimp_anim_len(const BlimpAtlas &a, int anim)
{
    if (anim < 0 || anim >= a.count || a.anims[anim].count == 0)
        return 0.0f;
    return a.anims[anim].count / a.anims[anim].fps;
}

void blimp_draw_chain(SDL_Renderer *r, const BlimpAtlas &a, int intro, int loop, float t, float wx, float wy,
                      bool flip, double angle)
{
    const float len = blimp_anim_len(a, intro);
    if (t < len)
        blimp_draw_anim(r, a, intro, t, wx, wy, flip, angle);
    else
        blimp_draw_anim(r, a, loop, t - len, wx, wy, flip, angle);
}

namespace
{
void draw_boss(SDL_Renderer *r, const BlimpAtlas &a, const BlimpAtlas &x, const BlimpView &v)
{
    if (v.lady_state == 10) // S_GONE: la blimp desaparecio al entrar la luna
        return;
    // HitFlash de BlimpLady (lady_flags & 16): tiñe a la jefa y a SagCloudTop/SagCloudBottom/GeminiTop.
    const bool hit = (v.lady_flags & 16) != 0 || v.lady_state == 8;
    const int flash = hit ? 40 : 0, parts = hit ? 80 : 0; // mat_boss_screen_40 y, en sus hijos, mat_boss_screen_80
    const bool gem_front = (v.lady_flags & 128) != 0;
    const bool gem_top_front = (v.lady_flags & 64) != 0;
    auto draw_gemini = [&]() {
        if (!v.gemini_on)
            return;
        blimp_draw_anim(r, a, BL_BASE_BG + v.gemini_anim, v.gemini_t, v.gemini_x, v.gemini_y, false,
                        -(double)v.gemini_rot);
        if (v.gemini_anim == 1)
            blimp_draw_anim(r, a, BL_BASE_BG_L1 + 1, v.gemini_t, v.gemini_x, v.gemini_y, false, -(double)v.gemini_rot,
                            220);
    };
    if (!gem_front)
        draw_gemini();
    // Orden de la escena (m_SortingOrder): SagCloudBottom 0, BlimpLady 1, GeminiTop 3 (o detras segun lady_flags & 64),
    // SagArrow 4, IntroLayer2Clouds 4, SagCloudTop 5.
    blimp_draw_anim(r, a, BL_BASE_BL_L2 + v.l2, v.l2_t, v.lady_x, v.lady_y, false, 0.0, 255, parts);
    if (!gem_top_front)
        blimp_draw_anim(r, x, BLX_BASE_C_GEMTOP + v.lady_anim, v.lady_anim_t, v.lady_x, v.lady_y, false, 0.0, 255, parts);
    blimp_draw_anim(r, a, BL_BASE_BL + v.lady_anim, v.lady_anim_t, v.lady_x, v.lady_y, false, 0.0, 255, flash);
    blimp_draw_anim(r, a, BL_BASE_BL_L3 + v.l3, v.l3_t, v.lady_x, v.lady_y, false, 0.0, 255, flash);
    if (gem_top_front)
        blimp_draw_anim(r, x, BLX_BASE_C_GEMTOP + v.lady_anim, v.lady_anim_t, v.lady_x, v.lady_y, false, 0.0, 255, parts);
    // SagArrow: hijo en (164.2, 1.5)
    blimp_draw_anim(r, x, BLX_BASE_C_SAGARROW + v.lady_anim, v.lady_anim_t, v.lady_x + 164.2f, v.lady_y + 1.5f);
    blimp_draw_anim(r, a, BL_BASE_BL_L1 + v.l1, v.l1_t, v.lady_x, v.lady_y);
    blimp_draw_anim(r, x, BLX_BASE_C_SAGTOP + v.l2, v.l2_t, v.lady_x, v.lady_y, false, 0.0, 255, parts);
    if (gem_front)
        draw_gemini();
}

void draw_moon(SDL_Renderer *r, const BlimpAtlas &a, const BlimpAtlas &x, const BlimpView &v, uint8_t diff)
{
    if (!v.moon_started)
        return;
    // HitFlash de MoonLady (lady_flags & 32): tambien en Morph, aunque la luna ignore el daño.
    const int flash = (v.lady_flags & 32) != 0 || v.moon_state == 4 ? 30 : 0; // mat_boss_screen_30
    // BottomLayer (orden 0, debajo de la luna): hijo que anima Moon_Attack_Loop.
    blimp_draw_anim(r, x, BLX_BASE_C_BOTTOM + v.moon_anim, v.moon_t, v.moon_x, v.moon_y, false, 0.0, 255, flash);
    blimp_draw_anim(r, a, BL_BASE_BM + v.moon_anim, v.moon_t, v.moon_x, v.moon_y, false, 0.0, 255, flash);
    blimp_draw_anim(r, a, BL_BASE_BM_L1 + v.moon_l1, v.moon_l1_t, v.moon_x, v.moon_y);
    draw_blimp_ufos(r, a, v, diff == 2 ? 0.65f : 0.5f);
}

struct BlimpBombFx
{
    int clip;
    float x, y, start, secs, angle;
    bool flip;
};

void draw_plane_secondary(SDL_Renderer *r, const BlimpAtlas &bombs, const PlaneShot *pshots, int pcount, float now)
{
    static BlimpBombFx fx[24] = {};
    static PlaneShot prev[PLANE_MAX_SHOTS] = {};
    static float prev_now = -1.0f;
    static int next_fx = 0;
    static uint32_t seed = 0x2545F491u;
    auto rnd = [&](float lo, float hi) {
        seed ^= seed << 13;
        seed ^= seed >> 17;
        seed ^= seed << 5;
        return lo + (hi - lo) * float(seed >> 8) / 16777216.0f;
    };
    auto add_fx = [&](int clip, float x, float y) {
        const SpriteAnimDef &d = bombs.anims[clip];
        fx[next_fx] = {clip, x, y, now, d.count / d.fps, rnd(0.0f, 360.0f), rnd(0.0f, 1.0f) < 0.5f};
        next_fx = (next_fx + 1) % 24;
    };

    if (now < prev_now || now - prev_now > 0.25f)
    {
        for (BlimpBombFx &e : fx) e.secs = 0.0f;
        for (PlaneShot &p : prev) p = {};
        prev_now = now;
    }
    if (now > prev_now)
    {
        for (int i = 0; i < pcount && i < int(PLANE_MAX_SHOTS); ++i)
        {
            const PlaneShot &cur = pshots[i];
            const PlaneShot &was = prev[i];
            if (was.kind == PLANE_SHOT_BOMB_EX)
            {
                if (cur.kind != was.kind || cur.t < was.t)
                {
                    if (std::abs(was.x) < 640.0f && std::abs(was.y - g_cam_y) < 360.0f)
                        add_fx(PB_MAGNETPOP, was.x, was.y);
                }
                else if (int(cur.t / 0.2f) != int(was.t / 0.2f))
                {
                    const float rad = cur.rot * 0.017453293f;
                    const int pick_t = int(rnd(0.0f, 6.0f));
                    add_fx(PB_MAGNETTRAILA + (pick_t < 6 ? pick_t : 5),
                           cur.x - 19.7f * std::cos(rad) + rnd(-14.0f, 14.0f),
                           cur.y - 19.7f * std::sin(rad) + rnd(-14.0f, 14.0f));
                }
            }
            prev[i] = cur;
        }
        prev_now = now;
    }
    if (!bombs.frames || !bombs.pages)
        return;

    for (int i = 0; i < pcount; ++i)
    {
        const PlaneShot &p = pshots[i];
        if (p.kind == PLANE_SHOT_BOMB_EX)
        {
            blimp_draw_anim(r, bombs, PB_MAGNET, p.t, p.x, p.y, false, -double(p.rot));
            blimp_draw_anim(r, bombs, PB_MAGNETZAP, p.t, p.x, p.y, false, -double(p.rot));
        }
        else if (p.kind == PLANE_SHOT_BOMB)
            blimp_draw_anim(r, bombs, PB_BOMB, p.t, p.x, p.y);
        else if (p.kind == PLANE_SHOT_BOOM)
        {
            blimp_draw_anim(r, bombs, PB_BLASTDUST, p.t, p.x, p.y);
            blimp_draw_anim(r, bombs, PB_BLAST, p.t, p.x, p.y);
        }
    }
    for (const BlimpBombFx &e : fx)
    {
        const float age = now - e.start;
        if (e.secs > 0.0f && age >= 0.0f && age < e.secs)
            blimp_draw_anim(r, bombs, e.clip, age, e.x, e.y, e.flip, e.angle);
    }
}

void draw_plane(SDL_Renderer *r, const GameState &state, const BlimpAtlas &a, const BlimpAtlas &x,
                const BlimpAtlas &bombs, const BlimpView &v, const PlaneShot *pshots, int pcount, float now)
{
    const float night_u = (v.night_t > 0.01f) ? (v.night_t >= 10.0f ? 1.0f : (v.night_t / 10.0f)) : 0.0f;
    g_blimp_tint_r = (Uint8)(255.0f - 55.0f * night_u);
    g_blimp_tint_g = (Uint8)(255.0f - 50.0f * night_u);
    g_blimp_tint_b = (Uint8)(255.0f - 25.0f * night_u);
    if (v.plane_flags & 4)
    {
        // animator_player_plane_death: Start (vacio) -> Plane_Start -> Plane_Idle en bucle
        blimp_draw_chain(r, a, BL_BASE_PD + 1, BL_BASE_PD + 2, v.plane_dead_t, v.plane_x, v.plane_y);
    }
    else if (v.super_phase == 1)
    {
        // AbstractPlaneSuper.StartSuper: SetSpriteVisible(false); el hijo Cuphead de Plane_Super_Bomb hace la
        // intro (anim_super_bomb_start, sprites ch_shmup_super_intro) en la posicion del avion.
        blimp_draw_anim(r, x, BX_SUPER_INTRO, v.super_t, v.super_x, v.super_y);
    }
    else if (!v.plane_hidden)
    {
        // Parpadeo de invulnerabilidad: alterna visible/translucido cada 2 fotogramas a 24 fps.
        const bool blink = (v.plane_flags & 2) && (((int)(now * 12.0f)) & 1);
        // Capa "Bomb" (capa sincronizada 2, anim_player_plane_bomb_*: ch_shmup_super_*) durante la cuenta atras
        // del Super, "Shrunk" (PLS) al encogerse, o base (PL).
        const float sc = (v.plane_scale > 0.1f) ? v.plane_scale : 1.0f;
        if (v.super_phase == 2 && BLIMP_EXTRA_ANIMS[BLX_BASE_C_BOMB + v.plane_anim].count > 0)
            blimp_draw_anim(r, x, BLX_BASE_C_BOMB + v.plane_anim, v.plane_t, v.plane_x, v.plane_y, false, 0.0,
                            blink ? 90 : 255, 0, sc);
        else
        {
            int anim = BL_BASE_PL + v.plane_anim;
            if ((v.plane_flags & 1) && BLIMP_ANIMS[BL_BASE_PLS + v.plane_anim].count > 0)
                anim = BL_BASE_PLS + v.plane_anim;
            blimp_draw_anim(r, a, anim, v.plane_t, v.plane_x, v.plane_y, false, 0.0, blink ? 90 : 255, 0, sc);
        }
        if ((v.plane_flags & 8) && v.super_phase == 0 && !(v.plane_flags & 1))
            blimp_draw_anim(r, a, BSZ_MUZZLE, now, v.plane_x + 54.0f, v.plane_y + 13.0f);
    }
    for (int i = 0; i < MAX_BULLETS; i++)
    {
        const Bullet &b = state.bullets[i];
        if (!b.active)
            continue;
        // Plane_Weapon_Peashot_Shrunk (weaponPshotA/B) con el avion encogido; si no, el peashot basico con su
        // Variant (A, B o C: Random.Range en PlaneWeaponPeashot.fireBasic).
        if ((v.pea_shrunk >> i) & 1u)
            blimp_draw_anim(r, x, (i & 1) ? BX_SHRUNK_B : BX_SHRUNK_A, now + i * 0.04f, b.x, b.y);
        else
        {
            static const int PEA_VARIANT_STATE[3] = {7, 1, 2}; // animator_player_plane_weapon_peashot_basic: A, B, C
            const int var = (int)((v.pea_var_lo >> i) & 1u) | (int)(((v.pea_var_hi >> i) & 1u) << 1);
            blimp_draw_anim(r, a, BL_BASE_PW + PEA_VARIANT_STATE[var % 3], now + i * 0.04f, b.x, b.y);
        }
    }
    for (int i = 0; i < 3; i++)
    {
        const BlimpObj &ex = v.ex_shots[i];
        if (!(ex.flag & 1))
            continue;
        // Plane_Weapon_Peashot_Ex: hijo Fire (capa Fire, orden 99) e hijo Cuphead (capa base, orden 100).
        blimp_draw_chain(r, x, BX_EX_FIRE_INTRO, BX_EX_FIRE_LOOP, ex.age, ex.x, ex.y);
        blimp_draw_chain(r, x, BX_EX_INTRO, BX_EX_LOOP, ex.age, ex.x, ex.y);
    }
    // Mini-Bombs, su explosion y su EX (iman) desde plane_bomb_atlas (mismos sprites que Wally).
    draw_plane_secondary(r, bombs, pshots, pcount, now);
    // Muerte del peashot (anim_player_plane_weapon_peashot_basic_die) al chocar o al agotar su distancia.
    for (int i = 0; i < MAX_VFX; i++)
    {
        const Vfx &fx = state.vfx[i];
        if (fx.active && fx.kind == VFX_PEASHOT_DIE)
            blimp_draw_anim(r, a, BL_BASE_PW + 3, fx.anim_time, fx.x, fx.y);
    }
    if (v.super_phase == 3)
    {
        // anim_super_bomb_explode: hijos Explosion y Boom en (-7.1, 33.8); Boom escalado por boomScale_cr.
        const float bx = v.super_x - 7.1f, by = v.super_y + 33.8f;
        blimp_draw_anim(r, x, BX_SUPER_EXPLODE, v.super_t, bx, by);
        blimp_draw_anim(r, x, BX_SUPER_BOOM, v.super_t, bx, by, false, 0.0, 255, 0,
                        v.super_boom > 0.0f ? v.super_boom : 1.0f);
    }
    g_blimp_tint_r = 255;
    g_blimp_tint_g = 255;
    g_blimp_tint_b = 255;
}
}

// ConstellationHandler: objeto raiz en (0, 0) de la escena, capa Top (encima de todo).
void draw_constellation(SDL_Renderer *r, const Sprite *pages, const BlimpView &v)
{
    // El SpriteRenderer sigue encendido con alfa 0 cuando la constelacion se desvanece (final_fade_cr solo
    // baja m_Color.a): se dibuja igual, transparente, mientras el estado no sea Off.
    blimp_draw_anim(r, blimp_main_atlas(pages), BL_BASE_BC + v.cst, v.cst_t, 0.0f, 0.0f, false, 0.0,
                    (Uint8)(v.cst_alpha * 255));
}

template <int N>
void lerp_blimp_objs(BlimpObj (&cur)[N], const BlimpObj (&prev)[N], float t)
{
    for (int i = 0; i < N; ++i)
    {
        if (cur[i].kind != 0 && prev[i].kind == cur[i].kind && cur[i].variant == prev[i].variant)
        {
            cur[i].x = render_lerp_pos(prev[i].x, cur[i].x, t);
            cur[i].y = render_lerp_pos(prev[i].y, cur[i].y, t);
        }
    }
}

void draw_blimp_world(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    BlimpView v;
    if (!blimp_view(&state, &v))
        return;
    PlaneShot pshots[PLANE_MAX_SHOTS] = {};
    const int pcount = blimp_plane_shots(&state, pshots, int32_t(PLANE_MAX_SHOTS));
    if (g_prev_game_state && g_render_alpha < 0.999f && g_prev_game_state->level_id == state.level_id)
    {
        PlaneShot prev_ps[PLANE_MAX_SHOTS] = {};
        const int prev_pn = blimp_plane_shots(g_prev_game_state, prev_ps, int32_t(PLANE_MAX_SHOTS));
        for (int i = 0; i < pcount && i < prev_pn; ++i)
        {
            if (pshots[i].kind != 0 && pshots[i].kind == prev_ps[i].kind && pshots[i].t >= prev_ps[i].t)
            {
                pshots[i].x = render_lerp_pos(prev_ps[i].x, pshots[i].x, g_render_alpha);
                pshots[i].y = render_lerp_pos(prev_ps[i].y, pshots[i].y, g_render_alpha);
            }
        }
        BlimpView pv;
        if (blimp_view(g_prev_game_state, &pv))
        {
            const float t = g_render_alpha;
            v.lady_x = render_lerp_pos(pv.lady_x, v.lady_x, t);
            v.lady_y = render_lerp_pos(pv.lady_y, v.lady_y, t);
            v.moon_x = render_lerp_pos(pv.moon_x, v.moon_x, t);
            v.moon_y = render_lerp_pos(pv.moon_y, v.moon_y, t);
            v.gemini_x = render_lerp_pos(pv.gemini_x, v.gemini_x, t);
            v.gemini_y = render_lerp_pos(pv.gemini_y, v.gemini_y, t);
            v.gemini_rot = render_lerp_pos(pv.gemini_rot, v.gemini_rot, t, 20.0f);
            v.tornado_x = render_lerp_pos(pv.tornado_x, v.tornado_x, t);
            v.tornado_y = render_lerp_pos(pv.tornado_y, v.tornado_y, t);
            if (v.night_t >= pv.night_t && (v.night_t - pv.night_t) < 0.1f)
                v.night_t = pv.night_t + (v.night_t - pv.night_t) * t;
            v.plane_x = render_lerp_pos(pv.plane_x, v.plane_x, t);
            v.plane_y = render_lerp_pos(pv.plane_y, v.plane_y, t);
            v.cam_y = render_lerp_pos(pv.cam_y, v.cam_y, t);
            v.plane_scale = render_lerp_pos(pv.plane_scale, v.plane_scale, t, 0.5f);
            if (v.super_phase == pv.super_phase)
            {
                v.super_x = render_lerp_pos(pv.super_x, v.super_x, t);
                v.super_y = render_lerp_pos(pv.super_y, v.super_y, t);
            }
            lerp_blimp_objs(v.enemies, pv.enemies, t);
            lerp_blimp_objs(v.shots, pv.shots, t);
            lerp_blimp_objs(v.stars, pv.stars, t);
            lerp_blimp_objs(v.arrows, pv.arrows, t);
            lerp_blimp_objs(v.ufos, pv.ufos, t);
            lerp_blimp_objs(v.clouds, pv.clouds, t);
            lerp_blimp_objs(v.ex_shots, pv.ex_shots, t);
        }
    }
    g_cam_x = state.shake_x;
    g_cam_y = v.cam_y + state.shake_y;
    g_cam_zoom = 1.0f;
    SDL_SetRenderDrawColor(r, 26, 22, 58, 255);
    SDL_RenderClear(r);
    const float now = state.world_time;
    const BlimpAtlas atlas = blimp_main_atlas(assets.blimp, r);
    const BlimpAtlas extra = blimp_extra_atlas(assets.blimp_extra, r);
#ifdef __PSP__
    const BlimpAtlas bombs = blimp_bomb_atlas(nullptr);
#else
    const BlimpAtlas bombs = blimp_bomb_atlas(&assets.plane_bomb);
#endif
    draw_blimp_background(r, atlas.pages, v, now);
    if (v.dim > 0.001f)
    {
        // BlackDim: capa Background, orden 9 -> oscurece solo el fondo, no a la jefa ni al avion.
        SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(r, 0, 0, 0, (Uint8)(v.dim * 255.0f));
        SDL_FRect all = {0.0f, 0.0f, 1280.0f, 720.0f};
        SDL_RenderFillRectF(r, &all);
        SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
    }
    // Pedazos de los canoneros (FlyingBlimpLevelEnemyDeathPart, Default:0): giran y caen detras de la jefa.
    for (const Vfx &fx : state.vfx)
        if (fx.active && fx.kind == VFX_BLIMP_PIECE)
            blimp_draw_anim(r, atlas, BL_X_PIECE_A_A + fx.variant, fx.anim_time, fx.x, fx.y);
    draw_boss(r, atlas, extra, v);
    draw_moon(r, atlas, extra, v, state.difficulty);
    // Explosiones de K.O. (VFX_BOSS_EXPLO) generadas por knockout()
    for (int i = 0; i < MAX_VFX; i++)
    {
        const Vfx &fx = state.vfx[i];
        if (!fx.active || fx.kind != VFX_BOSS_EXPLO)
            continue;
        const SpriteAnimDef &ea = EXPLO_ANIMS[BOSS_EXPLO];
        const SpriteFrame &ef = EXPLO_FRAMES[ea.start + pick_anim_frame(ea, fx.anim_time, false)];
        SDL_Texture *etex = assets.explo[ef.page].tex;
        if (!etex)
            continue;
        const float es = (fx.variant == 1 ? 0.55f : 1.0f) * g_cam_zoom;
        const SDL_Rect esrc = {ef.x, ef.y, ef.w, ef.h};
        const SDL_FRect edst = {to_screen_fx(fx.x) + ef.ox * es, to_screen_fy(fx.y) + ef.oy * es, ef.w * es, ef.h * es};
        SDL_RenderCopyF(r, etex, &esrc, &edst);
    }
    draw_blimp_objects(r, atlas, extra, v, now);
    draw_plane(r, state, atlas, extra, bombs, v, pshots, pcount, now);
    draw_blimp_foreground(r, atlas.pages, v, now);
    draw_constellation(r, atlas.pages, v);
}
