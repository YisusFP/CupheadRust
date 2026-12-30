#include "slime_rays.h"
#include "render_anim.h"
#include <cmath>
#include <cstring>
#ifdef CUPHEAD_PSP_OPT
void forecast_pose(const Sprite*,const SpriteFrame&,unsigned);
#endif
#ifdef __PSP__
extern const SpriteFrame *slime_native_frames();
extern int slime_bg_nat_count(int fidx);
extern const SpriteFrame *slime_bg_nat_parts(int fidx);
extern const Sprite *slime_bg_nat_pages();
static inline const Sprite *slime_pages(const Assets &assets) { return assets.isle2; }
static inline const SpriteFrame *slime_frames() { return slime_native_frames(); }
#else
static inline const Sprite *slime_pages(const Assets &assets) { return assets.slime; }
static inline const SpriteFrame *slime_frames() { return SLIME_FRAMES; }
#endif

// Posiciones exactas de scene_level_slime.unity (capa -> sprite, mundo XY).
struct SlimeBgItem
{
    int anim;      // indice en SLIME_BG_ANIMS
    float x, y;
    int layer;     // SL_BACKGROUND / SL_FOREGROUND (m_SortingLayerID)
    int order;     // m_SortingOrder dentro de su capa
    int light;     // 0 = capa normal; 1..5 = haz de luz a/b/c/d/d(1)
    float angle;   // grados SDL (horario, pantalla Y-abajo) = -angulo Unity de m_LocalRotation
    float par;     // ParallaxLayer.percentage (Comparative): la capa avanza esa parte de lo que avanza la camara
};

// Capas de ordenacion de TagManager.asset usadas por el fondo: Background < Default < ... < Foreground.
// Enemies/Player/Effects quedan entre Default y Foreground y se dibujan aparte en draw_slime_world.
enum
{
    SL_BACKGROUND = 0,
    SL_DEFAULT = 1,
    SL_FOREGROUND = 2
};

enum
{
    SG_FAR_FOREST = 0,
    SG_EVERGREENS,
    SG_FOREST,
    SG_SLIME_1,
    SG_SLIME_2,
    SG_SLIME_3,
    SG_ROCK_1,
    SG_ROCK_2,
    SG_ROCK_3,
    SG_ROCK_4,
    SG_STICK_1,
    SG_STICK_2,
    SG_GROUND,
    SG_MUSHROOMS_L,
    SG_MUSHROOMS_R,
    SG_LEAVES_1,
    SG_LEAVES_2,
    SG_LEFT_BRANCH,
    SG_RIGHT_BRANCH,
    SG_LIGHT_A,  // light_ray_mask_a
    SG_LIGHT_B,  // light_ray_mask_b
    SG_LIGHT_C,  // light_ray_mask_c
    SG_LIGHT_D,  // light_ray_mask_d (se reutiliza para la copia FG)
    SG_STREAM
};
// Mismo orden que SlimeBgAnim (tools/pack_slime_atlas.py): el arroyo va despues de las mascaras.
static_assert(int(SG_RIGHT_BRANCH) == BG_FG_RIGHT_BRANCHES && int(SG_LIGHT_A) == LIGHT_RAY_MASK_A &&
                  int(SG_LIGHT_D) == LIGHT_RAY_MASK_D && int(SG_STREAM) == BG_STREAM,
              "los indices del fondo no son los de slime_bg_atlas.h");

// Orden de dibujo por capa y m_SortingOrder (scene_level_slime.unity). Cada lista va ya ordenada:
// los empates conservan el orden de la tabla (Light_Ray_a antes que fg_leaves_1, ambos 100).
// light: 0 = capa normal, 1..5 = haz A/B/C/D/D(1) de LightRay.cs.
// Angulos: m_LocalRotation (padres BG/MG/FG/LevelArt sin rotacion) -> 2*atan2(z, w) en grados Unity
// (antihorario, Y-arriba); SDL_RenderCopyExF gira en horario con Y-abajo, asi que se guarda el negado.
//   Light_Ray_a   z=-0.14030811  w=0.9901079   -> Unity -16.131351  -> SDL +16.131351
//   Light_Ray_c   z=-0.17724988  w=0.98416597  -> Unity -20.419226  -> SDL +20.419226
//   Light_Ray_d   z=-0.18026729  w=0.9836177   -> Unity -20.770657  -> SDL +20.770657
//   Light_Ray_d(1) z=0.036985274 w=0.99931586  -> Unity  +4.2391668 -> SDL  -4.2391668
//   Light_Ray_b   z=0            w=1           -> 0
// (m_LocalEulerAnglesHint trae el signo contrario, pero el editor no lo usa para dibujar.)
static const SlimeBgItem BG_ITEMS[] = {
    // --- Background (m_SortingLayerID 1476054201), -400..15 ---
    {SG_FAR_FOREST, 16.0f, 110.0f, SL_BACKGROUND, -400, 0, 0.0f, 0.0f},
    {SG_EVERGREENS, -11.0f, 198.0f, SL_BACKGROUND, -300, 0, 0.0f, 0.12f},
    {SG_LIGHT_C, 110.0f, 177.0f, SL_BACKGROUND, -210, 3, 20.419226f, 0.25f},
    {SG_FOREST, 0.0f, 185.0f, SL_BACKGROUND, -200, 0, 0.0f, 0.3f},
    {SG_LIGHT_D, -315.0f, 109.0f, SL_BACKGROUND, -100, 4, 20.770657f, 0.08f},
    {SG_LIGHT_B, 114.0f, -100.0f, SL_BACKGROUND, -10, 2, 0.0f, 0.0f},
    {SG_GROUND, 0.0f, 0.0f, SL_BACKGROUND, 0, 0, 0.0f, 0.0f}, // slime_bg_mg_main_ground: debajo de rocas/palos/slimes
    {SG_SLIME_3, -540.0f, 328.0f, SL_BACKGROUND, 10, 0, 0.0f, 0.0f},
    {SG_SLIME_2, 380.0f, 334.0f, SL_BACKGROUND, 10, 0, 0.0f, 0.0f},
    {SG_ROCK_1, -575.1f, -149.2f, SL_BACKGROUND, 12, 0, 0.0f, 0.0f},
    {SG_ROCK_2, 397.2f, -161.2f, SL_BACKGROUND, 10, 0, 0.0f, 0.0f},
    {SG_ROCK_3, 356.0f, -152.8f, SL_BACKGROUND, 10, 0, 0.0f, 0.0f},
    {SG_ROCK_4, 506.1f, -196.6f, SL_BACKGROUND, 10, 0, 0.0f, 0.0f},
    {SG_STICK_1, -579.4f, -137.6f, SL_BACKGROUND, 10, 0, 0.0f, 0.0f},
    {SG_STICK_2, -204.0f, -137.6f, SL_BACKGROUND, 10, 0, 0.0f, 0.0f},
    {SG_SLIME_1, 490.0f, 320.0f, SL_BACKGROUND, 15, 0, 0.0f, 0.0f},
    // --- Default (m_SortingLayerID 0): encima de todo Background, debajo de Enemies ---
    {SG_STREAM, 92.7f, -7.3f, SL_DEFAULT, 0, 0, 0.0f, 0.3f},
    // --- Foreground: por encima de Cuphead y Goopy ---
    {SG_LIGHT_D, 594.0f, -9.0f, SL_FOREGROUND, 0, 5, -4.2391668f, 0.0f}, // Light_Ray_d (1): bajo setas/hojas
    {SG_MUSHROOMS_L, -461.0f, -283.0f, SL_FOREGROUND, 40, 0, 0.0f, -0.1f},
    {SG_MUSHROOMS_R, 333.0f, -268.0f, SL_FOREGROUND, 50, 0, 0.0f, -0.2f},
    {SG_LEAVES_2, 541.0f, 335.0f, SL_FOREGROUND, 90, 0, 0.0f, -0.1f},
    {SG_LIGHT_A, -860.0f, -35.0f, SL_FOREGROUND, 100, 1, 16.131351f, -0.2f},
    {SG_LEAVES_1, 144.0f, 318.0f, SL_FOREGROUND, 100, 0, 0.0f, -0.2f},
    {SG_LEFT_BRANCH, -581.0f, 291.0f, SL_FOREGROUND, 150, 0, 0.0f, -0.4f},
    {SG_RIGHT_BRANCH, 589.0f, 302.0f, SL_FOREGROUND, 200, 0, 0.0f, -0.4f},
};
static constexpr int BG_ITEM_COUNT = (int)(sizeof(BG_ITEMS) / sizeof(BG_ITEMS[0]));

// LightRay.cs usa un shader con scroll de UV; aqui se dibujan las mascaras
// aditivas con la escala y el alfa de cada SpriteRenderer de la escena.
static float light_scale(int light)
{
    switch (light)
    {
    case 1: return 1.0030527f;  // a
    case 3: return 0.62485504f; // c
    case 4: return 0.6908834f;  // d
    default: return 1.0f;
    }
}

static void draw_bg_item(SDL_Renderer *r, const Assets &assets, const SlimeBgItem &it, float time)
{
    const SpriteAnimDef &anim = SLIME_BG_ANIMS[it.anim];
#ifndef __PSP__
    if (!assets.slime_bg[0].tex)
        return;
#endif
    int fidx = anim.start;
    if (anim.count > 1)
        fidx += (int)(time * anim.fps) % anim.count;
    const SpriteFrame &f = SLIME_BG_FRAMES[fidx];
    const float sx = to_screen_fx(it.x + g_cam_x * it.par), sy = to_screen_fy(it.y + g_cam_y * it.par);
    if (it.light != 0)
    {
        // Shader LightRay: dos texturas deslizantes recortadas por la mascara (slime_rays.cpp).
        const float s = light_scale(it.light) * g_cam_zoom;
        SDL_FRect dst = {sx + (float)f.ox * s, sy + (float)f.oy * s,
                         (float)f.w * s, (float)f.h * s};
        // Gira alrededor del pivote del sprite (la posicion del Transform), no del centro del rect.
        const SDL_FPoint pivot = {-(float)f.ox * s, -(float)f.oy * s};
#ifdef __PSP__
        slime_ray_draw(r, it.light, time, dst, it.angle, pivot);
#else
        SDL_Texture *tex = slime_ray_texture(r, it.light, time);
        if (!tex)
            return;
        if (it.angle == 0.0f)
        {
            SDL_RenderCopyF(r, tex, nullptr, &dst);
            return;
        }
        SDL_RenderCopyExF(r, tex, nullptr, &dst, (double)it.angle, &pivot, SDL_FLIP_NONE);
#endif
        return;
    }
#ifdef __PSP__
    const int cnt = slime_bg_nat_count(fidx);
    const SpriteFrame *parts = slime_bg_nat_parts(fidx);
    const Sprite *bpages = slime_bg_nat_pages();
    for (int k = 0; k < cnt; ++k)
        draw_sprite_frame(r, bpages, parts[k], sx, sy, false, false);
#else
    draw_sprite_frame(r, assets.slime_bg, f, sx, sy, false, false);
#endif
}

static void draw_bg_layer(SDL_Renderer *r, const Assets &assets, const GameState &state, int layer,
                          int order_min, int order_max)
{
    for (int i = 0; i < BG_ITEM_COUNT; ++i)
    {
        const SlimeBgItem &it = BG_ITEMS[i];
        if (it.layer == layer && it.order >= order_min && it.order <= order_max)
            draw_bg_item(r, assets, it, state.world_time);
    }
}

static void draw_slime_anim(SDL_Renderer *r, const Assets &assets, int anim_id, float time,
                            float x, float y, bool flip, bool hit_flash)
{
    const SpriteFrame *frames = slime_frames();
    if (!frames || anim_id < 0 || anim_id >= SLIME_ANIM_COUNT)
        return;
    const Sprite *pages = slime_pages(assets);
    const SpriteAnimDef &anim = SLIME_ANIMS[anim_id];
    int frame = pick_anim_frame(anim, time, false);
#ifdef CUPHEAD_PSP_OPT
    for(int ahead=1;ahead<=2 && frame+ahead<anim.count;++ahead)
        forecast_pose(pages,frames[anim.start+frame+ahead],3-ahead);
#endif
    draw_sprite_frame(r, pages, frames[anim.start + frame],
                      to_screen_fx(x), to_screen_fy(y), flip, hit_flash, 255, 40); // mat_boss_screen_40
}

// Efecto de la lapida o polvo de aterrizaje: cuadros a tamano real cortados en piezas (tools/slime_fx.py), con el origen de su prefab.
// Uno que ya paso su ultimo cuadro no se dibuja (OnEffectComplete).
static void draw_slime_effect(SDL_Renderer *r, const Assets &assets, int anim_id, float time,
                              float x, float y, bool flip)
{
    const SpriteFrame *frames = slime_frames();
    const SpriteAnimDef &anim = SLIME_ANIMS[anim_id];
    if (!frames || time < 0.0f || (!anim.loop && time * anim.fps >= (float)anim.count))
        return;
    const Sprite *pages = slime_pages(assets);
    const int at = anim.start + pick_anim_frame(anim, time, false);
    if (frames[at].w <= 0)
        return; // Hueco del clip
    const float sx = to_screen_fx(x), sy = to_screen_fy(y);
    draw_sprite_frame(r, pages, frames[at], sx, sy, flip, false);
    for (int i = SLIME_FX_MORE[at - SLIME_FX_FIRST]; i < SLIME_FX_MORE[at - SLIME_FX_FIRST + 1]; ++i)
        draw_sprite_frame(r, pages, frames[i], sx, sy, flip, false);
}

static void draw_slime_shadow(SDL_Renderer *r, const Assets &assets, const GameState &state)
{
    const SlimeState &sl = state.slime;
    const SpriteFrame *frames = slime_frames();
    // Unity: shadow.enabled = false en tierra; solo se ve durante el salto.
    if (!frames || !sl.in_air)
        return;
    if (sl.mode == SLIME_MODE_TOMB && sl.body_exploded)
        return;
    const SpriteAnimDef &anim = SLIME_ANIMS[SLIME_SHADOW];
    float max_y = (sl.mode == SLIME_MODE_BIG) ? 350.0f : 300.0f;
    float norm = ((state.enemy.y - SLIME_BOSS_Y) / max_y);
    if (norm < 0.0f) norm = 0.0f;
    if (norm > 1.0f) norm = 1.0f;
    int frame = (int)(norm * (float)(anim.count - 1) + 0.5f);
    // El hijo 'Shadow' tiene altura fija en la escena (shadowY): su arte queda a ras
    // del suelo aunque el slime suba; los offsets ya incluyen (-129, +187). Se espeja con el jefe (Steam: x +-129).
    draw_sprite_frame(r, slime_pages(assets), frames[anim.start + frame],
                      to_screen_fx(state.enemy.x), to_screen_fy(SLIME_BOSS_Y), sl.facing > 0, false);
}

static void draw_slime_body(SDL_Renderer *r, const Assets &assets, const GameState &state)
{
    const SlimeState &sl = state.slime;
    const Enemy &e = state.enemy;
    if (state.level_won && sl.ko_burst >= 9)
        return;
    // SlimeLevelSlime.cs: transform.SetScale(facing == Right ? -1 : 1)
    bool flip = sl.facing > 0;
    bool flash = e.hit_flash > 0.083f;
    if (sl.mode == SLIME_MODE_TOMB)
    {
        // La lapida aplasta al grande mientras cae: mantiene su Death_Loop.
        if (sl.body_exploded)
            return;
        draw_slime_anim(r, assets, BIG_DEATH_LOOP, sl.death_timer, e.x, e.y, flip, flash);
        return;
    }
    draw_slime_anim(r, assets, sl.anim, sl.anim_time, e.x, e.y, flip, flash);
}

// Signos `?` del morph: el nucleo da el centro (curvas del clip Transform y espejo del jefe), el mismo punto
// que usa el parry. QuestionMarksOn copia la escala del jefe en cada Spiker y anula su espejo: nunca salen volteados.
static void draw_slime_question_marks(SDL_Renderer *r, const Assets &assets, const GameState &state)
{
    const SlimeState &sl = state.slime;
    if (sl.mode == SLIME_MODE_TOMB || sl.sub != SLIME_SUB_MORPH)
        return;
    const float t = sl.morph_timer;
    const bool ending = !sl.qmarks_on && t >= 6.1666665f && t < 6.1666665f + 0.16666667f;
    if (!sl.qmarks_on && !ending)
        return;
    float at_xy[3][2];
    if (slime_qmark_centers(&state, at_xy) != 3)
        return;
    static const int QBASE[3] = {QMARK_A_START, QMARK_B_START, QMARK_C_START};
    for (int i = 0; i < 3; ++i)
    {
        if (sl.qmark_gone & (1u << i))
            continue;
        int anim;
        float at;
        if (ending)
        {
            anim = QBASE[i] + 2; // *_End
            at = t - 6.1666665f;
        }
        else if (sl.qmark_timer < 0.16666667f)
        {
            anim = QBASE[i]; // *_Start
            at = sl.qmark_timer;
        }
        else
        {
            anim = QBASE[i] + 1; // *_Loop
            at = sl.qmark_timer - 0.16666667f;
        }
        draw_slime_anim(r, assets, anim, at, at_xy[i][0], at_xy[i][1], false, false);
    }
}

// El polvo del golpe se queda donde cayo la lapida, aunque ella arranque antes de que acabe. Hasta entonces espera
// quieta (anim_hold) y despues tomb_from_x es ese mismo punto.
static float slam_x(const GameState &state)
{
    return state.slime.anim_hold > 0.0f ? state.enemy.x : state.slime.tomb_from_x;
}

// Effect.Create(randomMirrorX): cada mitad se espeja o no al azar. Sale de la x del golpe para que no cambie de un
// cuadro a otro ni gaste la RNG del nucleo.
static bool slam_mirror(const GameState &state, bool front)
{
    const float x = slam_x(state);
    uint32_t bits;
    std::memcpy(&bits, &x, sizeof bits);
    bits *= 2654435761u;
    return (bits >> (front ? 30 : 29)) & 1u;
}

// Efectos de la capa Enemies que van detras de la lapida (orden 0 a 900): mitades traseras.
static void draw_slime_fx_behind(SDL_Renderer *r, const Assets &assets, const GameState &state)
{
    const SlimeState &sl = state.slime;
    if (sl.fx_explode_t > 0.0f)
        draw_slime_effect(r, assets, BIG_EXPLODE_BACK, sl.fx_explode_t, state.enemy.x, SLIME_BOSS_Y, false);
    if (sl.fx_slam_t > 0.0f)
        draw_slime_effect(r, assets, TOMB_SLAM_BACK, sl.fx_slam_t, slam_x(state), sl.tomb_y, slam_mirror(state, false));
    if (sl.land_puff_t > 0.0f)
        draw_slime_effect(r, assets, TOMB_LAND_DUST_BACK, sl.land_puff_t, state.enemy.x, sl.tomb_y, false);
}

// Hijos Dust, Dust2 (1001) y Dirt (1002) de la lapida: delante de ella (1000) y detras de Cuphead.
static void draw_slime_ground_dust(SDL_Renderer *r, const Assets &assets, const GameState &state)
{
    const SlimeState &sl = state.slime;
    if (sl.mode != SLIME_MODE_TOMB || !sl.tomb_dust)
        return;
    // DustDirection(): Dust escala 1 con Left; Dust2 y Dirt, con Right.
    const bool right = sl.dust_dir > 0;
    const float x = state.enemy.x, y = sl.tomb_y, t = sl.fx_dust_t;
    if (sl.tomb_dust == 3)
    {
        draw_slime_effect(r, assets, TOMB_DUST_END, t, x, y, right);
        return; // Dirt_Off
    }
    if (sl.tomb_dust == 4)
        draw_slime_effect(r, assets, TOMB_DUST2_START_END, t, x, y, !right);
    const float start = SLIME_ANIMS[TOMB_DUST_START].count / SLIME_ANIMS[TOMB_DUST_START].fps;
    draw_slime_effect(r, assets, sl.tomb_dust == 1 ? TOMB_DUST_START : sl.tomb_dust == 4 ? TOMB_DUST_START_END : TOMB_DUST_LOOP,
                      sl.tomb_dust == 2 ? t - start : t, x, y, right);
    draw_slime_effect(r, assets, TOMB_DIRT, t, x, y, !right);
}

// Efectos de la capa Effects: delante de Cuphead (1005 y 1100).
static void draw_slime_fx_front(SDL_Renderer *r, const Assets &assets, const GameState &state)
{
    const SlimeState &sl = state.slime;
    if (sl.fx_explode_t > 0.0f)
        draw_slime_effect(r, assets, BIG_EXPLODE, sl.fx_explode_t, state.enemy.x, SLIME_BOSS_Y, false);
    if (sl.land_puff_t > 0.0f)
        draw_slime_effect(r, assets, TOMB_LAND_DUST_FRONT, sl.land_puff_t, state.enemy.x, sl.tomb_y, false);
    if (sl.fx_slam_t > 0.0f)
        draw_slime_effect(r, assets, TOMB_SLAM_FRONT, sl.fx_slam_t, slam_x(state), sl.tomb_y, slam_mirror(state, true));
}

// Slime_Small_Dust y Slime_Big_Dust: uno por aterrizaje, en la capa Effects (orden 0). El nucleo sortea clip y espejo.
static void draw_slime_dust(SDL_Renderer *r, const Assets &assets, const GameState &state)
{
    static const int CLIP[4] = {SLIME_DUST_A, SLIME_DUST_B, BIG_DUST_A, BIG_DUST_B};
    for (const Vfx &v : state.vfx)
        if (v.active && v.kind == VFX_SLIME_DUST)
            draw_slime_effect(r, assets, CLIP[v.variant & 3], v.anim_time, v.x, v.y, v.facing < 0);
}

static bool tombstone_in_front(const SlimeState &sl)
{
    if (sl.mode != SLIME_MODE_TOMB || sl.tomb_smash_timer <= 0.0f)
        return false;
    // Tombstone/Front (slime_tomb_smash_0009..0011) ocupa los indices 9..14 del clip TOMB_SMASH.
    int frame = pick_anim_frame(SLIME_ANIMS[TOMB_SMASH], sl.tomb_smash_timer, false);
    return frame >= 9 && frame <= 14;
}

static void draw_slime_tombstone(SDL_Renderer *r, const Assets &assets, const GameState &state)
{
    const SlimeState &sl = state.slime;
    if (sl.mode != SLIME_MODE_TOMB)
        return;
    // El clip del golpe manda aunque la lapida ya se desplace (StartMove en Smash).
    int anim = sl.anim;
    float at = sl.anim_time;
    if (sl.tomb_smash_timer > 0.0f)
    {
        anim = TOMB_SMASH;
        at = sl.tomb_smash_timer;
    }
    draw_slime_anim(r, assets, anim, at, state.enemy.x, sl.tomb_y, false,
                    state.enemy.hit_flash > 0.083f);
}

void draw_slime_world(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    // CupheadLevelCamera sigue a Cuphead +-40 (slime::camera_target); el paralaje va en cada capa (BG_ITEMS).
    g_cam_x = state.cam_x + state.shake_x;
    g_cam_y = state.shake_y;
    g_cam_zoom = 1.0f;

    SDL_SetRenderDrawColor(r, 24, 36, 30, 255);
    SDL_RenderClear(r);

    draw_bg_layer(r, assets, state, SL_BACKGROUND, -1000, 1000); // bosque, haces c/d/b, suelo (0) y props (10..15)
    draw_bg_layer(r, assets, state, SL_DEFAULT, -1000, 1000);    // slime_bg_stream

    draw_slime_question_marks(r, assets, state); // Spiker: capa Default, detras del slime (Enemies)
    draw_slime_shadow(r, assets, state);
    draw_slime_body(r, assets, state);
    draw_slime_fx_behind(r, assets, state);
    if (!tombstone_in_front(state.slime))
        draw_slime_tombstone(r, assets, state); // Enemies: detras de Cuphead
    draw_slime_ground_dust(r, assets, state);

    draw_player_shadow(r, state, assets.cuphead);
    draw_vfx(r, state, assets, true);
    draw_player(r, state, assets.cuphead);
    draw_bullets(r, state, assets.cuphead);
    draw_vfx(r, state, assets, false);

    if (tombstone_in_front(state.slime))
        draw_slime_tombstone(r, assets, state); // Effects: delante de Cuphead solo en los cuadros de aplaste
    draw_slime_dust(r, assets, state);
    draw_slime_fx_front(r, assets, state);
    // Foreground (orden 0..200): Light_Ray_d (1) (0), setas (40/50), hojas (90/100), Light_Ray_a (100), ramas
    draw_bg_layer(r, assets, state, SL_FOREGROUND, -1000, 1000);
}
