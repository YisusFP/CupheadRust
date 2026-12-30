// Cagney Carnation (scene_level_flower.unity): jefe, plantas, proyectiles, plataformas y fondo con paralaje.
// La logica vive en core/src/levels/flower; aqui solo se dibuja lo que devuelve flower_view().
#include "render_anim.h"
#include <algorithm>
#include <cmath>
#ifdef CUPHEAD_PSP_OPT
void forecast_pose(const Sprite*,const SpriteFrame&,unsigned);
#endif
#ifdef __PSP__
extern const SpriteFrame *flower_nat_frames();
extern const SpriteFrame *flower_nat_puff_frames();
extern const Sprite *flower_nat_pages();
extern const Sprite *flower_nat_puff_pages();
extern int flower_bg_nat_count(int fidx);
extern const SpriteFrame *flower_bg_nat_parts(int fidx);
extern const Sprite *flower_bg_nat_pages();
static inline const SpriteFrame *fl_frames() { return flower_nat_frames(); }
static inline const SpriteFrame *fl_puff_frames() { return flower_nat_puff_frames(); }
static inline const Sprite *fl_pages(const Assets &) { return flower_nat_pages(); }
static inline const Sprite *fl_puff_pages(const Assets &) { return flower_nat_puff_pages(); }
#else
static inline const SpriteFrame *fl_frames() { return FLOWER_FRAMES; }
static inline const SpriteFrame *fl_puff_frames() { return FLOWER_PUFF_FRAMES; }
static inline const Sprite *fl_pages(const Assets &a) { return a.flower; }
static inline const Sprite *fl_puff_pages(const Assets &a) { return a.flower_puff; }
#endif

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
#ifdef __PSP__
using FlowerAngle = float;
#else
using FlowerAngle = double;
#endif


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
            FlowerAngle angle = 0, Uint8 alpha = 255, int flash = 0)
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
        draw_hit_screen(r, tex, src, dst, angle, SDL_FLIP_NONE, &pivot, flash); // mat_boss_screen_NN
    if (alpha != 255)
        SDL_SetTextureAlphaMod(tex, 255);
}

// Dibuja el clip `anim` (indice de FlowerAnim) en el tiempo t; el bucle sale de la definicion del clip.
void draw_a(SDL_Renderer *r, const Assets &a, int anim, float t, float wx, float wy, FlowerAngle angle = 0, int flash = 0)
{
    if (anim < 0 || anim >= FLOWER_ANIM_COUNT)
        return;
    const SpriteAnimDef &d = FLOWER_ANIMS[anim];
    if (d.count == 0)
        return;
#ifdef __PSP__
    if (anim >= FL_BG_0 && anim <= FL_BG_8)
    {
        const int fidx = d.start + pick(d, t);
        const int cnt = flower_bg_nat_count(fidx);
        const SpriteFrame *parts = flower_bg_nat_parts(fidx);
        const Sprite *bpages = flower_bg_nat_pages();
        for (int k = 0; k < cnt; ++k)
            draw_f(r, bpages, parts[k], wx, wy, 1.0f, angle, 255, flash);
        return;
    }
#endif
    const SpriteFrame *ff = fl_frames();
    const Sprite *fp = fl_pages(a);
    if (!ff)
        return;
#ifdef CUPHEAD_PSP_OPT
    if(anim>=FL_BASE_MAN && anim<FL_BASE_MAN_L2 && d.count>1 && d.fps>0){
        const int next=pick(d,t+1.f/d.fps);
        if(next!=pick(d,t))forecast_pose(fp,ff[d.start+next],2);
    }
#endif
    draw_f(r, fp, ff[d.start + pick(d, t)], wx, wy, 1.0f, angle, 255, flash);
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
    const SpriteFrame *ff = fl_frames();
    if (!d.count || !ff)
        return;
    const float size = (float)ff[d.start].w;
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

#include "render_flower_objects.h"
} // namespace

template <int N>
void lerp_flower_objs(FlowerObj (&cur)[N], const FlowerObj (&prev)[N], float t)
{
    for (int i = 0; i < N; ++i)
    {
        if (cur[i].alive && prev[i].alive && cur[i].kind == prev[i].kind && cur[i].age >= prev[i].age)
        {
            cur[i].x = render_lerp_pos(prev[i].x, cur[i].x, t);
            cur[i].y = render_lerp_pos(prev[i].y, cur[i].y, t);
            cur[i].extra = render_lerp_pos(prev[i].extra, cur[i].extra, t, 1.0f);
        }
    }
}

void draw_flower_world(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    g_cam_x = state.cam_x + state.shake_x;
    g_cam_y = state.shake_y;
    g_cam_zoom = 1.0f;
    SDL_SetRenderDrawColor(r, 120, 190, 220, 255);
    SDL_RenderClear(r);

    FlowerView v;
    if (!flower_view(&state, &v) || !fl_frames() || !fl_pages(assets)[0].tex)
        return;
    if (g_prev_game_state && g_render_alpha < 0.999f && g_prev_game_state->level_id == state.level_id)
    {
        FlowerView pv;
        if (flower_view(g_prev_game_state, &pv))
        {
            const float t = g_render_alpha;
            if (v.mini_alive && pv.mini_alive)
            {
                v.mini_x = render_lerp_pos(pv.mini_x, v.mini_x, t);
                v.mini_y = render_lerp_pos(pv.mini_y, v.mini_y, t);
                v.mini_rot = render_lerp_pos(pv.mini_rot, v.mini_rot, t, 30.0f);
            }
            for (int i = 0; i < 3; ++i)
                v.plat_y[i] = render_lerp_pos(pv.plat_y[i], v.plat_y[i], t, 60.0f);
            lerp_flower_objs(v.seeds, pv.seeds, t);
            lerp_flower_objs(v.booms, pv.booms, t);
            lerp_flower_objs(v.buls, pv.buls, t);
            lerp_flower_objs(v.clouds, pv.clouds, t);
            lerp_flower_objs(v.pollen, pv.pollen, t);
            lerp_flower_objs(v.mbuls, pv.mbuls, t);
            lerp_flower_objs(v.venus, pv.venus, t);
            lerp_flower_objs(v.chomps, pv.chomps, t);
            lerp_flower_objs(v.hands, pv.hands, t);
            lerp_flower_objs(v.sprouts, pv.sprouts, t);
            lerp_flower_objs(v.puffs, pv.puffs, t);
        }
    }
    const float t = state.world_time;
    const float cam = state.cam_x;

    // Orden de scene_level_flower.unity: todo lo de Default (-1 manos de atras, 0, 1, 4, 5, 6) va detras de Cagney.
    draw_bg_back(r, assets, cam, t);
    draw_hands(r, assets, v, true);
    draw_platforms(r, assets, v, t);
    if (v.vine_state != 0)
        draw_a(r, assets, FL_BASE_MAN_L1 + v.vine_state, v.vine_t, VINE_X, VINE_Y);
    draw_chompers(r, assets, v);
    for (int i = 0; i < FLOWER_MAX_CLOUDS; ++i)
        if (v.clouds[i].alive)
            draw_a(r, assets, v.clouds[i].kind ? FL_CLOUD_1_EXPLODING : FL_CLOUD_0_IDLE, v.clouds[i].age, v.clouds[i].x, v.clouds[i].y);
    if (v.man_state == FL_MAN_20_GATTLINGGUNLOOP)
        draw_a(r, assets, FL_X_GAT_FX, v.man_t, 383.8f, 244.0f); // Flower_Gattling_FX en Steam (_av: centro 383.8, 384.5; pivote abajo-centro de 180x281)
    draw_acorns(r, assets, v);
    draw_hands(r, assets, v, false);
    draw_seeds(r, assets, v);
    for (int i = 0; i < FLOWER_MAX_MBULS; ++i)
        if (v.mbuls[i].alive)
            draw_a(r, assets, FL_MBUL_0_IDLE, v.mbuls[i].age, v.mbuls[i].x, v.mbuls[i].y, -v.mbuls[i].extra * FlowerAngle(180) / PI_F - 90);
    draw_petals(r, assets, state, true);

    // Enemies:10 y 11
    draw_a(r, assets, FL_BASE_MAN + v.man_state, v.man_t, FLOWER_X, FLOWER_Y, 0.0, state.enemy.hit_flash > 0.083f ? 30 : 0);
    if (v.man_state == FL_MAN_15_POTHANDSOPEN || v.man_state == FL_MAN_16_POTHANDSOPENHOLD)
        draw_a(r, assets, FL_X_POD_FX, v.man_t, 237.0f, 53.0f);
    if (v.twinkle_state != 0)
        draw_a(r, assets, FL_BASE_MAN_L2 + v.twinkle_state, v.twinkle_t, FX_X, FX_Y);

    draw_player_shadow(r, state, assets.cuphead);
    draw_vfx(r, state, assets, true);
    draw_player(r, state, assets.cuphead);
    draw_sprouts(r, assets, v);
    draw_projectiles(r, assets, v);
    draw_bullets(r, state, assets.cuphead);
    draw_puffs(r, assets, v);
    draw_petals(r, assets, state, false);
    draw_vfx(r, state, assets, false);
    draw_bg_front(r, assets, cam);
}
