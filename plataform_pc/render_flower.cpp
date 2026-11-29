// Cagney Carnation (scene_level_flower.unity): jefe, plantas, proyectiles, plataformas y fondo con paralaje.
// La logica vive en core/src/levels/flower; aqui solo se dibuja lo que devuelve flower_view().
#include "render_anim.h"
#include <cmath>

namespace
{
// Posiciones del mundo de Unity (la arena no esta centrada en 0).
const float FLOWER_X = 358.0f, FLOWER_Y = -208.0f;
const float VINE_X = 247.0f, VINE_Y = -204.0f;
const float FX_X = 224.0f, FX_Y = 56.0f;
const float GROUND = -200.0f;
const float HAND_Y = -270.0f;
const float PLAT_X[3] = {-530.0f, -265.0f, 0.0f}; // B, C, A (orden del core)
const float CAM_START = -51.8f;                   // LevelCamera de la escena (ParallaxLayer Comparative)
const float PI_F = 3.14159265f;


int pick(const SpriteAnimDef &a, float t)
{
    if (a.count == 0)
        return 0;
    int step = (t > 0.0f) ? (int)(t * a.fps) : 0;
    if (a.loop)
        return step % a.count;
    return step < a.count ? step : a.count - 1;
}

void draw_f(SDL_Renderer *r, const Sprite *pages, const SpriteFrame &f, float wx, float wy, float scale = 1.0f,
            double angle = 0.0, Uint8 alpha = 255, bool flash = false)
{
    SDL_Texture *tex = pages[f.page].tex;
    if (!tex)
        return;
    const float z = g_cam_zoom * scale;
    const float x = to_screen_fx(wx), y = to_screen_fy(wy);
    const float fw = f.w * z, fh = f.h * z, fox = f.ox * z, foy = f.oy * z;
    const SDL_Rect src = {f.x, f.y, f.w, f.h};
    const SDL_FRect dst = {x + fox, y + foy, fw, fh};
    const SDL_FPoint pivot = {-fox, -foy};
    if (alpha != 255)
        SDL_SetTextureAlphaMod(tex, alpha);
    SDL_RenderCopyExF(r, tex, &src, &dst, angle, &pivot, SDL_FLIP_NONE);
    if (flash)
        draw_hit_flash(r, tex, src, dst, angle, SDL_FLIP_NONE);
    if (alpha != 255)
        SDL_SetTextureAlphaMod(tex, 255);
}

// Dibuja el clip `anim` (indice de FlowerAnim) en el tiempo t; el bucle sale de la definicion del clip.
void draw_a(SDL_Renderer *r, const Assets &a, int anim, float t, float wx, float wy, double angle = 0.0, bool flash = false)
{
    if (anim < 0 || anim >= FLOWER_ANIM_COUNT)
        return;
    const SpriteAnimDef &d = FLOWER_ANIMS[anim];
    if (d.count == 0)
        return;
    draw_f(r, a.flower, FLOWER_FRAMES[d.start + pick(d, t)], wx, wy, 1.0f, angle, 255, flash);
}

float clip_len(int anim)
{
    const SpriteAnimDef &d = FLOWER_ANIMS[anim];
    return d.count ? d.count / d.fps : 0.0f;
}

// ParallaxLayer Comparative: x = x0 - camara_inicial + camara * porcentaje.
float para(float x0, float cam, float pct)
{
    return x0 - CAM_START + cam * pct;
}

void draw_scroll(SDL_Renderer *r, const Assets &a, int anim, float x0, float y0, float speed, float t)
{
    const SpriteAnimDef &d = FLOWER_ANIMS[anim];
    if (!d.count)
        return;
    const float size = (float)FLOWER_FRAMES[d.start].w;
    const float dx = std::fmod(t * speed, size);
    for (int k = -1; k <= 1; ++k)
        draw_a(r, a, anim, 0.0f, x0 + dx + k * size, y0);
}

void draw_bg_back(SDL_Renderer *r, const Assets &a, float cam, float t)
{
    draw_a(r, a, FL_BG_0, 0, para(-99.0f, cam, 0.5f), 164.0f); // Sky_sea (padre 0.5)
    draw_a(r, a, FL_BG_1, 0, para(-290.0f, cam, 0.05f), 300.0f);                          // sol
    draw_scroll(r, a, FL_BG_2, -100.0f, 211.0f, 25.0f, t);                                // nubes b
    draw_scroll(r, a, FL_BG_3, -92.0f, 89.0f, 40.0f, t);                                  // nubes a
    draw_a(r, a, FL_BG_5, 0, para(-39.9f, cam, 0.05f), -15.8f);                           // mar
    draw_a(r, a, FL_BG_TWINKLE, t, para(-156.7f, cam, 0.5f), 16.9f);
    draw_a(r, a, FL_BG_TWINKLE, t + 0.4f, para(-271.9f, cam, 0.5f), -22.5f);
    draw_a(r, a, FL_BG_4, 0, para(-80.0f, cam, 0.2f), 164.0f);                            // colinas
    draw_a(r, a, FL_BG_6, 0, -32.0f, 37.0f);                                              // fondo principal
}

void draw_bg_front(SDL_Renderer *r, const Assets &a, float cam)
{
    draw_a(r, a, FL_BG_8, 0, para(430.0f, cam, -0.2f), 47.0f);   // arbusto (orden 20)
    draw_a(r, a, FL_BG_7, 0, para(-111.0f, cam, -0.5f), -284.0f); // primer plano (orden 50)
}

void draw_platforms(SDL_Renderer *r, const Assets &a, const FlowerView &v, float t)
{
    const int plat_clip[3] = {FL_X_PLAT_B, FL_X_PLAT_C, FL_X_PLAT_A};
    for (int i = 0; i < 3; ++i)
    {
        const float y = v.plat_y[i];
        draw_a(r, a, FL_X_PLAT_SHADOW, t, PLAT_X[i], GROUND); // FlowerLevelPlatform: la sombra se suelta y queda en Level.Ground
        draw_a(r, a, FL_X_PLAT_PROP, t, PLAT_X[i], y);
        draw_a(r, a, plat_clip[i], t, PLAT_X[i], y);
    }
}

void draw_hands(SDL_Renderer *r, const Assets &a, const FlowerView &v, bool back)
{
    static const int FRONT[5] = {FL_X_HAND_F_START, FL_X_HAND_F_FIRST, FL_X_HAND_F_GROW, FL_X_HAND_F_SECOND, FL_X_HAND_F_RETRACT};
    static const int BACK[5] = {FL_X_HAND_B_START, FL_X_HAND_B_FIRST, FL_X_HAND_B_GROW, FL_X_HAND_B_SECOND, FL_X_HAND_B_RETRACT};
    for (int i = 0; i < FLOWER_MAX_HANDS; ++i)
    {
        const FlowerObj &o = v.hands[i];
        if (!o.alive || o.kind > 4)
            continue;
        draw_a(r, a, (back ? BACK : FRONT)[o.kind], o.age, o.x, HAND_Y);
    }
}

void draw_plants(SDL_Renderer *r, const Assets &a, const FlowerView &v)
{
    for (int i = 0; i < FLOWER_MAX_SPROUTS; ++i)
    {
        const FlowerObj &o = v.sprouts[i];
        if (o.alive)
            draw_a(r, a, o.kind == 2 ? FL_X_SPROUT_C : FL_X_SPROUT_A, o.age, o.x, GROUND);
    }
    for (int i = 0; i < FLOWER_MAX_SEEDS; ++i)
    {
        const FlowerObj &o = v.seeds[i];
        if (!o.alive)
            continue;
        // kind 0 A venus, 1 B chomper, 2 C mini flor, 3 venus sin parry
        static const int FALL[4] = {FL_SEED_4_VENUSFALLINGONE, FL_SEED_7_CHOMPERFALLINGONE, FL_SEED_10_MINIFLOWERFALLINGONE, FL_SEED_4_VENUSFALLINGONE};
        static const int LAND[4] = {FL_SEED_17_VENUSLANDING, FL_SEED_16_CHOMPERLANDING, FL_SEED_18_MINIFLOWERLAND, FL_SEED_17_VENUSLANDING};
        if (!o.flag)
            draw_a(r, a, FALL[o.kind & 3], o.age, o.x, o.y);
        else
        {
            draw_a(r, a, LAND[o.kind & 3], o.extra, o.x, o.y);
            if (o.kind != 1 && o.extra >= 0.4167f)
                draw_a(r, a, FL_SEED_2_GROUNDBURSTSTART, o.extra - 0.4167f, o.x, GROUND);
        }
    }
    for (int i = 0; i < FLOWER_MAX_CHOMPS; ++i)
    {
        const FlowerObj &o = v.chomps[i];
        if (!o.alive)
            continue;
        if (o.kind)
        {
            draw_a(r, a, FL_CHOMP_L1_5_DEATH, o.age, o.x, o.y);
            draw_a(r, a, FL_X_CHOMP_DEATH_EXPLO, o.age, o.x, o.y);
        }
        else if (o.age < clip_len(FL_CHOMP_0_SPROUTSTART))
            draw_a(r, a, FL_CHOMP_0_SPROUTSTART, o.age, o.x, o.y);
        else
            draw_a(r, a, FL_CHOMP_L1_2_IDLE1, o.age, o.x, o.y);
    }
    for (int i = 0; i < FLOWER_MAX_VENUS; ++i)
    {
        const FlowerObj &o = v.venus[i];
        if (!o.alive)
            continue;
        const double ang = -(o.extra + PI_F) * 180.0 / PI_F; // transform.right apunta contra el avance
        if (o.kind)
            draw_a(r, a, FL_VENUS_5_DEATH, o.age, o.x, o.y, ang);
        else if (o.age < clip_len(FL_VENUS_0_SPAWN))
            draw_a(r, a, FL_VENUS_0_SPAWN, o.age, o.x, o.y);
        else
            draw_a(r, a, FL_VENUS_3_PATHACHOMP1, o.age, o.x, o.y, ang);
    }
    if (v.mini_alive)
    {
        draw_a(r, a, FL_BASE_MINI + v.mini_state, v.mini_t, v.mini_x, v.mini_y);
        if (v.mini_state == 6) // FL_MINI_6_DEATH
            draw_a(r, a, FL_X_MINI_DEATH_EXPLO, v.mini_t, v.mini_x, v.mini_y);
    }
}

void draw_shots(SDL_Renderer *r, const Assets &a, const FlowerView &v)
{
    for (int i = 0; i < FLOWER_MAX_BOOMS; ++i)
        if (v.booms[i].alive)
        {
            if (v.booms[i].kind != 2)
                draw_a(r, a, FL_X_BOOM_SHADOW, v.booms[i].age, v.booms[i].x, GROUND);
            draw_a(r, a, FL_BOOM_0_IDLE, v.booms[i].age, v.booms[i].x, v.booms[i].y);
        }
    for (int i = 0; i < FLOWER_MAX_BULS; ++i)
    {
        const FlowerObj &o = v.buls[i];
        if (o.alive)
            draw_a(r, a, o.flag ? FL_BUL_0_SPIN : FL_BUL_1_IDLE, o.age, o.x, o.y, o.flag ? -(o.extra + PI_F) * 180.0 / PI_F : 0.0);
    }
    for (int i = 0; i < FLOWER_MAX_CLOUDS; ++i)
    {
        const FlowerObj &o = v.clouds[i];
        if (o.alive)
            draw_a(r, a, o.kind ? FL_CLOUD_1_EXPLODING : FL_CLOUD_0_IDLE, o.age, o.x, o.y);
    }
    for (int i = 0; i < FLOWER_MAX_POLLEN; ++i)
    {
        const FlowerObj &o = v.pollen[i];
        if (!o.alive)
            continue;
        // giro de 420 grados/s a 24 fotogramas por segundo
        const double ang = std::floor(o.age * 24.0f) * (420.0 / 24.0);
        draw_a(r, a, o.kind ? FL_POLLEN_1_PINKIDLE : FL_POLLEN_0_IDLE, o.age, o.x, o.y, ang);
    }
    for (int i = 0; i < FLOWER_MAX_MBULS; ++i)
    {
        const FlowerObj &o = v.mbuls[i];
        if (o.alive)
            draw_a(r, a, FL_MBUL_0_IDLE, o.age, o.x, o.y, -o.extra * 180.0 / PI_F - 90.0);
    }
}
} // namespace

void draw_flower_world(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    g_cam_x = state.cam_x + state.shake_x;
    g_cam_y = state.shake_y;
    g_cam_zoom = 1.0f;
    SDL_SetRenderDrawColor(r, 120, 190, 220, 255);
    SDL_RenderClear(r);

    FlowerView v;
    if (!flower_view(&state, &v) || !assets.flower[0].tex)
        return;
    const float t = state.world_time;
    const float cam = state.cam_x;

    draw_bg_back(r, assets, cam, t);
    draw_platforms(r, assets, v, t);
    draw_hands(r, assets, v, true);
    if (v.vine_state != 0)
        draw_a(r, assets, FL_BASE_MAN_L1 + v.vine_state, v.vine_t, VINE_X, VINE_Y);
    draw_a(r, assets, FL_BASE_MAN + v.man_state, v.man_t, FLOWER_X, FLOWER_Y, 0.0, state.enemy.hit_flash > 0.083f);
    if (v.man_state == FL_MAN_20_GATTLINGGUNLOOP)
        draw_a(r, assets, FL_X_GAT_FX, v.man_t, 237.0f, 178.0f); // gattlingFX en topProjectileSpawnPoint
    if (v.man_state == FL_MAN_15_POTHANDSOPEN || v.man_state == FL_MAN_16_POTHANDSOPENHOLD)
        draw_a(r, assets, FL_X_POD_FX, v.man_t, 237.0f, 53.0f);
    if (v.twinkle_state != 0)
        draw_a(r, assets, FL_BASE_MAN_L2 + v.twinkle_state, v.twinkle_t, FX_X, FX_Y);
    draw_plants(r, assets, v);

    draw_player_shadow(r, state, assets.cuphead);
    draw_vfx(r, state, assets, true);
    draw_player(r, state, assets.cuphead);
    draw_hands(r, assets, v, false);
    draw_bullets(r, state, assets.cuphead);
    draw_shots(r, assets, v);
    draw_vfx(r, state, assets, false);
    draw_bg_front(r, assets, cam);
}
