#include "render_anim.h"
#include <cmath>

// Posiciones exactas de scene_level_slime.unity (capa -> sprite, mundo XY).
struct SlimeBgItem
{
    int anim;      // indice en SLIME_BG_ANIMS
    float x, y;
    int order;
    int light;     // 0 = capa normal; 1..5 = haz de luz a/b/c/d/d(1)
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
    SG_STREAM,
    SG_LIGHT_A,  // 20 light_ray_mask_a
    SG_LIGHT_B,  // 21 light_ray_mask_b
    SG_LIGHT_C,  // 22 light_ray_mask_c
    SG_LIGHT_D   // 23 light_ray_mask_d (se reutiliza para la copia FG)
};

// Orden de dibujo por m_SortingOrder (BG -400..-200, MG 0..15, FG 40..200).
// light: 0 = capa normal, 1..5 = haz A/B/C/D/D(1) de LightRay.cs
static const SlimeBgItem BG_ITEMS[] = {
    {SG_FAR_FOREST, 16.0f, 110.0f, -400, 0},
    {SG_EVERGREENS, -11.0f, 198.0f, -300, 0},
    {SG_LIGHT_C, 110.0f, 177.0f, -210, 3},
    {SG_FOREST, 0.0f, 185.0f, -200, 0},
    {SG_STREAM, 92.7f, -7.3f, -199, 0},
    {SG_LIGHT_D, -315.0f, 109.0f, -100, 4},
    {SG_LIGHT_B, 114.0f, -100.0f, -10, 2},
    {SG_SLIME_3, -540.0f, 328.0f, 10, 0},
    {SG_SLIME_2, 380.0f, 334.0f, 10, 0},
    {SG_ROCK_1, -575.1f, -149.2f, 12, 0},
    {SG_ROCK_2, 397.2f, -161.2f, 10, 0},
    {SG_ROCK_3, 356.0f, -152.8f, 10, 0},
    {SG_ROCK_4, 506.1f, -196.6f, 10, 0},
    {SG_STICK_1, -579.4f, -137.6f, 10, 0},
    {SG_STICK_2, -204.0f, -137.6f, 10, 0},
    {SG_SLIME_1, 490.0f, 320.0f, 15, 0},
    {SG_GROUND, 0.0f, 0.0f, 20, 0},
    {SG_MUSHROOMS_L, -461.0f, -283.0f, 40, 0},
    {SG_MUSHROOMS_R, 333.0f, -268.0f, 50, 0},
    {SG_LEAVES_2, 541.0f, 335.0f, 90, 0},
    {SG_LIGHT_D, 594.0f, -9.0f, 95, 5},
    {SG_LIGHT_A, -860.0f, -35.0f, 100, 1},
    {SG_LEAVES_1, 144.0f, 318.0f, 100, 0},
    {SG_LEFT_BRANCH, -581.0f, 291.0f, 150, 0},
    {SG_RIGHT_BRANCH, 589.0f, 302.0f, 200, 0},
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

static Uint8 light_alpha(int light)
{
    // La mascara ya trae el haz en el canal alfa; se modula con el alfa del
    // SpriteRenderer original (0.478..0.903) para que no lave el bosque.
    switch (light)
    {
    case 1: return 118; // a: 0.759 * 0.61
    case 2: return 134; // b: 0.866 * 0.61
    case 3: return 74;  // c: 0.478 * 0.61
    case 4: return 80;  // d: 0.516 * 0.61
    case 5: return 140; // d(1): 0.903 * 0.61
    default: return 120;
    }
}

static void draw_bg_item(SDL_Renderer *r, const Assets &assets, const SlimeBgItem &it, float time)
{
    const SpriteAnimDef &anim = SLIME_BG_ANIMS[it.anim];
    if (!assets.slime_bg[0].tex)
        return;
    int fidx = anim.start;
    if (anim.count > 1)
        fidx += (int)(time * anim.fps) % anim.count;
    const SpriteFrame &f = SLIME_BG_FRAMES[fidx];
    if (it.light != 0)
    {
        // Mascara precocinada a alfa en el atlas (tools/pack_slime_atlas.py): el haz
        // se dibuja con BLEND normal usando el alfa del SpriteRenderer de la escena.
        SDL_Texture *tex = assets.slime_bg[f.page].tex;
        if (!tex)
            return;
        const float s = light_scale(it.light) * g_cam_zoom;
        SDL_Rect src = {f.x, f.y, f.w, f.h};
        SDL_FRect dst = {to_screen_fx(it.x) + (float)f.ox * s, to_screen_fy(it.y) + (float)f.oy * s,
                         (float)f.w * s, (float)f.h * s};
        SDL_SetTextureAlphaMod(tex, light_alpha(it.light));
        SDL_RenderCopyF(r, tex, &src, &dst);
        SDL_SetTextureAlphaMod(tex, 255);
        return;
    }
    draw_sprite_frame(r, assets.slime_bg, f, to_screen_fx(it.x), to_screen_fy(it.y), false, false);
}

static void draw_bg_layer(SDL_Renderer *r, const Assets &assets, const GameState &state,
                          int order_min, int order_max)
{
    for (int i = 0; i < BG_ITEM_COUNT; ++i)
    {
        const SlimeBgItem &it = BG_ITEMS[i];
        if (it.order >= order_min && it.order <= order_max)
            draw_bg_item(r, assets, it, state.world_time);
    }
}

static void draw_slime_anim(SDL_Renderer *r, const Assets &assets, int anim_id, float time,
                            float x, float y, bool flip, bool hit_flash)
{
    if (anim_id < 0 || anim_id >= SLIME_ANIM_COUNT)
        return;
    const SpriteAnimDef &anim = SLIME_ANIMS[anim_id];
    int frame = pick_anim_frame(anim, time, false);
    draw_sprite_frame(r, assets.slime, SLIME_FRAMES[anim.start + frame],
                      to_screen_fx(x), to_screen_fy(y), flip, hit_flash);
}

static void draw_slime_shadow(SDL_Renderer *r, const Assets &assets, const GameState &state)
{
    const SlimeState &sl = state.slime;
    // Unity: shadow.enabled = false en tierra; solo se ve durante el salto.
    if (!sl.in_air)
        return;
    if (sl.mode == SLIME_MODE_TOMB && sl.body_exploded)
        return;
    const SpriteAnimDef &anim = SLIME_ANIMS[SLIME_SHADOW];
    float max_y = (sl.mode == SLIME_MODE_BIG) ? 350.0f : 300.0f;
    float norm = ((state.enemy.y - state.ground_y) / max_y);
    if (norm < 0.0f) norm = 0.0f;
    if (norm > 1.0f) norm = 1.0f;
    int frame = (int)(norm * (float)(anim.count - 1) + 0.5f);
    // El hijo 'Shadow' tiene altura fija en la escena (shadowY): su arte queda a ras
    // del suelo aunque el slime suba; los offsets ya incluyen (-129, +187).
    draw_sprite_frame(r, assets.slime, SLIME_FRAMES[anim.start + frame],
                      to_screen_fx(state.enemy.x), to_screen_fy(state.ground_y), false, false);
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

// SpikerParent del prefab; QuestionMarksOn aplica ademas la escala del jefe.
static void draw_slime_question_marks(SDL_Renderer *r, const Assets &assets, const GameState &state)
{
    const SlimeState &sl = state.slime;
    if (sl.mode == SLIME_MODE_TOMB || sl.sub != SLIME_SUB_MORPH)
        return;
    const float t = sl.morph_timer;
    const bool ending = !sl.qmarks_on && t >= 6.1666665f && t < 6.1666665f + 0.16666667f;
    if (!sl.qmarks_on && !ending)
        return;
    static const float QX[3] = {-209.0f, 0.0f, 209.0f};
    static const float QY[3] = {226.4f, 403.0f, 226.4f};
    static const int QBASE[3] = {QMARK_A_START, QMARK_B_START, QMARK_C_START};
    const bool flip = sl.facing > 0;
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
        draw_slime_anim(r, assets, anim, at, state.enemy.x + QX[i], state.ground_y + QY[i], flip, false);
    }
}

static void draw_slime_fx(SDL_Renderer *r, const Assets &assets, const GameState &state, bool front)
{
    const SlimeState &sl = state.slime;
    if (!front && sl.fx_explode_t > 0.0f)
    {
        // big_lg_slime_explode: el slime grande revienta bajo la lapida.
        draw_slime_anim(r, assets, BIG_EXPLODE, sl.fx_explode_t, state.enemy.x,
                        state.ground_y, false, false);
    }
    if (sl.fx_slam_t > 0.0f)
    {
        // Slam_Dust_Front/_Back (hijos 'Front'/'Dust' de la lapida)
        int anim = front ? TOMB_SLAM_FRONT : TOMB_SLAM_BACK;
        draw_slime_anim(r, assets, anim, sl.fx_slam_t, state.enemy.x, sl.tomb_y, false, false);
    }
    if (front)
        return;
    if (sl.land_puff_t > 0.0f)
    {
        // dustPrefab.Create(position) al tocar el suelo (nube del aterrizaje)
        draw_slime_anim(r, assets, TOMB_DUST_START, sl.land_puff_t, state.enemy.x,
                        sl.tomb_y - 65.0f, false, false);
    }
    if (sl.mode != SLIME_MODE_TOMB)
        return;
    float dirt_y = sl.tomb_y - 70.0f;
    float dust_y = sl.tomb_y - 65.0f;
    // DustDirection(): dirt escala 1 con Right, Dust y Dust2 con Left.
    bool dirt_flip = sl.tomb_dir < 0;
    bool dust_flip = sl.tomb_dir > 0;
    if (sl.tomb_dust == 1 || sl.tomb_dust == 2 || sl.tomb_dust == 4)
    {
        draw_slime_anim(r, assets, TOMB_DIRT, state.world_time, state.enemy.x, dirt_y, dirt_flip, false);
        int anim = TOMB_DUST_LOOP;
        if (sl.tomb_dust == 1)
            anim = (sl.fx_dust_t < 0.25f) ? TOMB_DUST_START : TOMB_DUST_LOOP;
        else if (sl.tomb_dust == 4)
            anim = (sl.fx_dust_t < 0.29166666f) ? TOMB_DUST_START_END : TOMB_DUST_LOOP;
        draw_slime_anim(r, assets, anim, sl.fx_dust_t, state.enemy.x, dust_y, dust_flip, false);
    }
    else if (sl.tomb_dust == 3)
    {
        draw_slime_anim(r, assets, TOMB_DUST_END, sl.fx_dust_t, state.enemy.x, dust_y, false, false);
    }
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
    // Camara fija (CupheadLevelCamera con bounds de una pantalla) + shake.
    g_cam_x = state.cam_x + state.shake_x;
    g_cam_y = state.shake_y;
    g_cam_zoom = 1.0f;

    SDL_SetRenderDrawColor(r, 24, 36, 30, 255);
    SDL_RenderClear(r);

    draw_bg_layer(r, assets, state, -1000, 15); // bosque, haces de luz y props medios
    draw_bg_layer(r, assets, state, 20, 20);    // suelo de la arena

    draw_slime_shadow(r, assets, state);
    draw_slime_fx(r, assets, state, false);
    draw_slime_body(r, assets, state);
    draw_slime_question_marks(r, assets, state);

    draw_player_shadow(r, state, assets.cuphead);
    draw_vfx(r, state, assets, true);
    draw_player(r, state, assets.cuphead);
    draw_bullets(r, state, assets.cuphead);
    draw_vfx(r, state, assets, false);

    draw_bg_layer(r, assets, state, 40, 200); // primer plano (hojas, ramas, setas y haces FG)
    draw_slime_tombstone(r, assets, state);   // m_SortingOrder 1000
    draw_slime_fx(r, assets, state, true);    // polvo del golpe delante de la lapida
}
