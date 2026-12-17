// Forest Follies (scene_level_platforming_1_1F): decorado con PlatformingLevelParallax, plataformas moviles, rayos de
// luz (LightRay), enemigos, monedas y helices (render_forest_enemies.cpp) y jugador. La logica vive en
// core/src/levels/forest; aqui solo se dibuja lo que devuelven forest_view() y forest_enemy_view().
#include "render.h"
#include "forest_atlas.h"
#include "slime_rays.h"
#include <cmath>

namespace
{
// CupheadLevelCamera: orthographicSize = 360 / zoom (0.811) -> 720 px de pantalla = 887.8 unidades.
const float FOREST_ZOOM = 0.811f;
// Camera.m_BackGroundColor de la escena.
const Uint8 CLEAR_R = 205, CLEAR_G = 225, CLEAR_B = 235;
// Capa de orden del jugador (indice de pack_forest_atlas.py: SortingLayer "Player").
const uint8_t PLAYER_LAYER = 3;

// Light_Ray_a de la escena (LightRay, mascara light_ray_mask_a, escala 1, sin parallax): posicion, giro z, capa
// (0 = Background, 7 = Foreground) y orden. El shader LightRay lo reproduce slime_rays.cpp (light 6).
struct Ray
{
    float x, y, rot;
    uint8_t layer;
    int16_t order;
};
const Ray RAYS[7] = {
    {14254.154f, 531.0692f, 0.0f, 0, -400},   // Background/Light_Ray_a
    {15260.72f, 198.46684f, -8.4f, 0, -610},  // Background/Light_Ray_a (2)
    {16518.266f, 288.7853f, -8.4f, 0, -300},  // Background/Light_Ray_a (1)
    {17139.639f, -210.25f, 0.0f, 0, -500},    // Background/Light_Ray_a (3)
    {25724.3f, 142.34416f, -10.87f, 7, 100},  // Foreground/Light_Ray_a (4)
    {25850.984f, -88.720245f, 0.47f, 7, 500}, // Foreground/Light_Ray_a (2)
    {27719.234f, 8.110962f, -0.84f, 7, 500},  // Foreground/Light_Ray_a (3)
};

// Enemigos, efectos, monedas, helices y rayos del cuadro, ordenados por (capa, orden): se intercalan con el decorado
// igual que en Unity.
ForestEnDraw g_en[176];
int g_en_n = 0, g_en_i = 0;
float g_time = 0.0f;

void draw_ray(SDL_Renderer *r, const Ray &ray)
{
    SDL_Texture *tex = slime_ray_texture(r, 6, g_time);
    if (!tex)
        return;
    const SpriteFrame &f = SLIME_BG_FRAMES[SLIME_BG_ANIMS[LIGHT_RAY_MASK_A].start];
    const float s = g_cam_zoom;
    const SDL_FRect dst = {to_screen_fx(ray.x) + (float)f.ox * s, to_screen_fy(ray.y) + (float)f.oy * s, (float)f.w * s,
                           (float)f.h * s};
    // gira alrededor del pivote del sprite (la posicion del Transform)
    const SDL_FPoint pivot = {-(float)f.ox * s, -(float)f.oy * s};
    SDL_RenderCopyExF(r, tex, nullptr, &dst, -ray.rot, &pivot, SDL_FLIP_NONE);
}

void draw_enemies_before(SDL_Renderer *r, const Assets &a, uint8_t layer, int16_t order)
{
    while (g_en_i < g_en_n && (g_en[g_en_i].layer < layer || (g_en[g_en_i].layer == layer && g_en[g_en_i].order < order)))
    {
        const ForestEnDraw &d = g_en[g_en_i++];
        if (d.ray >= 0)
            draw_ray(r, RAYS[d.ray]);
        else
            draw_forest_enemy(r, a, d);
    }
}

void draw_decor(SDL_Renderer *r, const Assets &a, const ForestView &v, const ForestDecor &d)
{
    const ForestSprite &s = FOREST_SPRITES[d.spr];
    SDL_Texture *tex = a.forest[s.page].tex;
    if (!tex)
        return;
    // PlatformingLevelParallax.UpdatePosition: base + camara * speed (la camara incluye el temblor).
    float wx, wy;
    if (d.mover >= 0)
    {
        wx = v.mover_x[d.mover] + d.x;
        wy = v.mover_y[d.mover] + v.mover_sag[d.mover] + d.y;
    }
    else
    {
        wx = d.x + g_cam_x * d.spx;
        wy = d.y + g_cam_y * d.spy;
    }
    const float z = g_cam_zoom;
    const float asx = std::fabs(d.sx), asy = std::fabs(d.sy);
    const float dw = s.w * asx * z, dh = s.h * asy * z;
    // pivote dentro del rectangulo destino (sin voltear): ox/oy = esquina sup-izq respecto al pivote, y arriba
    float pvx = -s.ox * asx * z, pvy = s.oy * asy * z;
    int flip = SDL_FLIP_NONE;
    if (d.sx < 0.0f)
    {
        pvx = dw - pvx;
        flip |= SDL_FLIP_HORIZONTAL;
    }
    if (d.sy < 0.0f)
    {
        pvy = dh - pvy;
        flip |= SDL_FLIP_VERTICAL;
    }
    const float px = to_screen_fx(wx), py = to_screen_fy(wy);
    const SDL_FRect dst = {px - pvx, py - pvy, dw, dh};
    // descarte rapido (con margen para las rotadas)
    const float m = (d.rot != 0.0f) ? (dw > dh ? dw : dh) : 0.0f;
    if (dst.x > 1280.0f + m || dst.y > 720.0f + m || dst.x + dw < -m || dst.y + dh < -m)
        return;
    const SDL_Rect src = {s.x, s.y, s.w, s.h};
    const SDL_FPoint pivot = {pvx, pvy};
    const bool tint = d.r != 255 || d.g != 255 || d.b != 255;
    if (tint)
        SDL_SetTextureColorMod(tex, d.r, d.g, d.b);
    if (d.a != 255)
        SDL_SetTextureAlphaMod(tex, d.a);
    SDL_RenderCopyExF(r, tex, &src, &dst, -d.rot, &pivot, (SDL_RendererFlip)flip);
    if (tint)
        SDL_SetTextureColorMod(tex, 255, 255, 255);
    if (d.a != 255)
        SDL_SetTextureAlphaMod(tex, 255);
}

} // namespace

void draw_forest_world(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    ForestView v;
    if (!forest_view(&state, &v))
        return;
    if (g_prev_game_state && g_render_alpha < 0.999f && g_prev_game_state->level_id == state.level_id)
    {
        ForestView pv;
        if (forest_view(g_prev_game_state, &pv))
        {
            v.cam_x = render_lerp_pos(pv.cam_x, v.cam_x, g_render_alpha);
            v.cam_y = render_lerp_pos(pv.cam_y, v.cam_y, g_render_alpha);
            v.down_y = render_lerp_pos(pv.down_y, v.down_y, g_render_alpha);
            for (int i = 0; i < FOREST_MOVERS; ++i)
            {
                v.mover_x[i] = render_lerp_pos(pv.mover_x[i], v.mover_x[i], g_render_alpha);
                v.mover_y[i] = render_lerp_pos(pv.mover_y[i], v.mover_y[i], g_render_alpha);
                v.mover_sag[i] = render_lerp_pos(pv.mover_sag[i], v.mover_sag[i], g_render_alpha, 40.0f);
            }
        }
    }
    g_cam_x = v.cam_x + state.shake_x;
    g_cam_y = v.cam_y + state.shake_y;
    g_cam_zoom = FOREST_ZOOM;
    SDL_SetRenderDrawColor(r, CLEAR_R, CLEAR_G, CLEAR_B, 255);
    SDL_RenderClear(r);

    g_time = state.world_time;
    g_en_n = forest_enemy_draws(state, g_en, 168);
    for (int k = 0; k < 7; ++k)
        if (std::fabs(RAYS[k].x - g_cam_x) < 2200.0f) // la mascara mide 1163 x 1269
        {
            ForestEnDraw &d = g_en[g_en_n++];
            d = {};
            d.order = RAYS[k].order;
            d.layer = RAYS[k].layer;
            d.ray = (int8_t)k;
        }
    sort_forest_draws(g_en, g_en_n);
    g_en_i = 0;
    for (int i = 0; i < FOREST_DECOR_FRONT; ++i)
    {
        draw_enemies_before(r, assets, FOREST_DECOR[i].layer, FOREST_DECOR[i].order);
        draw_decor(r, assets, v, FOREST_DECOR[i]);
    }
    draw_enemies_before(r, assets, PLAYER_LAYER, 0);

    // LevelPlayerShadow: la sombra cae en el suelo que encontro el raycast del motor.
    if (!state.grounded && state.hp > 0 && v.down_y > -9000.0f)
    {
        static GameState shadow_state;
        shadow_state = state;
        shadow_state.ground_y = v.down_y;
        draw_player_shadow(r, shadow_state, assets.cuphead);
    }
    draw_vfx(r, state, assets, true);
    draw_player(r, state, assets.cuphead);
    draw_bullets(r, state, assets.cuphead);
    draw_vfx(r, state, assets, false);

    for (int i = FOREST_DECOR_FRONT; i < FOREST_DECOR_COUNT; ++i)
    {
        draw_enemies_before(r, assets, FOREST_DECOR[i].layer, FOREST_DECOR[i].order);
        draw_decor(r, assets, v, FOREST_DECOR[i]);
    }
    draw_enemies_before(r, assets, 255, 0x7fff);
}
