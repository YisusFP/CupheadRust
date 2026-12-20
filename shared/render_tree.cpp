// Treetop Trouble (scene_level_platforming_1_2F): decorado (PlatformingLevelParallax, ParallaxLayer, ScrollingSprite y
// plataformas moviles), rayos de luz (LightRay), enemigos, monedas y helices (render_tree_enemies.cpp) y jugador. La
// logica vive en core/src/levels/tree; aqui solo se dibuja lo que devuelven tree_view() y tree_enemy_view().
#include "render.h"
#include "slime_rays.h"
#include "tree_atlas.h"
#include <cmath>

namespace
{
// CupheadLevelCamera: orthographicSize = 360 / zoom (0.811) -> 720 px de pantalla = 887.8 unidades.
const float TREE_ZOOM = 0.811f;
// Capa de orden del jugador (indice de pack_forest_atlas.py: SortingLayer "Player").
const uint8_t PLAYER_LAYER = 3;

// Light_Ray_a/b/c de Level_Art /FG (LightRay, mascara light_ray_mask_a, capa Foreground): posicion, escala y orden.
// El shader LightRay lo reproduce slime_rays.cpp (light 6), como en Forest Follies.
struct Ray
{
    float x, y, sx, sy;
    int16_t order;
};
const Ray RAYS[3] = {
    {-568.0f, 36.7f, -1.0f, 1.0f, 500},              // Level_Art /FG/Light_Ray_a
    {5660.3f, 348.2f, -1.6150744f, 1.6150744f, 1700}, // Level_Art /FG/Light_Ray_b
    {13624.4f, 1733.1f, -1.6214069f, 1.6214068f, 1700}, // Level_Art /FG/Light_Ray_c
};
const uint8_t RAY_LAYER = 7;

ForestEnDraw g_en[256];
int g_en_n = 0, g_en_i = 0;
float g_time = 0.0f;

SDL_Renderer *g_mask_r = nullptr;
SDL_Texture *g_mask_tex = nullptr;
SDL_Texture *g_masked_tex = nullptr;
SDL_BlendMode g_mul_alpha_blend = SDL_BLENDMODE_BLEND;

bool ensure_mask_targets(SDL_Renderer *r)
{
    if (g_mask_r != r)
    {
        if (g_mask_tex)
            SDL_DestroyTexture(g_mask_tex);
        if (g_masked_tex)
            SDL_DestroyTexture(g_masked_tex);
        g_mask_tex = nullptr;
        g_masked_tex = nullptr;
        g_mask_r = r;
    }
    if (!g_mask_tex)
    {
        g_mask_tex = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_TARGET, 1280, 720);
        if (!g_mask_tex)
            return false;
        g_mul_alpha_blend = SDL_ComposeCustomBlendMode(
            SDL_BLENDFACTOR_ZERO, SDL_BLENDFACTOR_ONE, SDL_BLENDOPERATION_ADD,
            SDL_BLENDFACTOR_ZERO, SDL_BLENDFACTOR_SRC_ALPHA, SDL_BLENDOPERATION_ADD);
        SDL_SetTextureBlendMode(g_mask_tex, g_mul_alpha_blend);
    }
    if (!g_masked_tex)
    {
        g_masked_tex = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_TARGET, 1280, 720);
        if (!g_masked_tex)
            return false;
        SDL_SetTextureBlendMode(g_masked_tex, SDL_BLENDMODE_BLEND);
    }
    return true;
}

void draw_ray(SDL_Renderer *r, const Ray &ray)
{
    SDL_Texture *tex = slime_ray_texture(r, 6, g_time);
    if (!tex)
        return;
    const SpriteFrame &f = SLIME_BG_FRAMES[SLIME_BG_ANIMS[LIGHT_RAY_MASK_A].start];
    const float s = g_cam_zoom, ax = std::fabs(ray.sx), ay = std::fabs(ray.sy);
    float pvx = -(float)f.ox * s * ax, pvy = -(float)f.oy * s * ay;
    const float dw = (float)f.w * s * ax, dh = (float)f.h * s * ay;
    int flip = SDL_FLIP_NONE;
    if (ray.sx < 0.0f)
    {
        pvx = dw - pvx;
        flip |= SDL_FLIP_HORIZONTAL;
    }
    const SDL_FRect dst = {to_screen_fx(ray.x) - pvx, to_screen_fy(ray.y) - pvy, dw, dh};
    if (dst.x > 1280.0f || dst.y > 720.0f || dst.x + dw < 0.0f || dst.y + dh < 0.0f)
        return;
    const SDL_FPoint pivot = {pvx, pvy};
    SDL_RenderCopyExF(r, tex, nullptr, &dst, 0.0, &pivot, (SDL_RendererFlip)flip);
}

void draw_enemies_before(SDL_Renderer *r, const Assets &a, uint8_t layer, int16_t order)
{
    while (g_en_i < g_en_n && (g_en[g_en_i].layer < layer || (g_en[g_en_i].layer == layer && g_en[g_en_i].order < order)))
    {
        const ForestEnDraw &d = g_en[g_en_i++];
        if (d.ray >= 0)
            draw_ray(r, RAYS[d.ray]);
        else
            draw_tree_enemy(r, a, d);
    }
}

void blit(SDL_Renderer *r, SDL_Texture *tex, const ForestSprite &s, const TreeDecor &d, float wx, float wy)
{
    const float z = g_cam_zoom;
    const float asx = std::fabs(d.sx), asy = std::fabs(d.sy);
    const float dw = s.w * asx * z, dh = s.h * asy * z;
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
    const SDL_FRect dst = {to_screen_fx(wx) - pvx, to_screen_fy(wy) - pvy, dw, dh};
    const float m = (d.rot != 0.0f) ? (dw > dh ? dw : dh) : 0.0f;
    if (dst.x > 1280.0f + m || dst.y > 720.0f + m || dst.x + dw < -m || dst.y + dh < -m)
        return;
    const SDL_Rect src = {s.x, s.y, s.w, s.h};
    const SDL_FPoint pivot = {pvx, pvy};
    SDL_RenderCopyExF(r, tex, &src, &dst, -d.rot, &pivot, (SDL_RendererFlip)flip);
}

void draw_decor_raw(SDL_Renderer *r, SDL_Texture *tex, const ForestSprite &s, const TreeDecor &d, float wx, float wy)
{
    const bool tint = d.r != 255 || d.g != 255 || d.b != 255;
    if (tint)
        SDL_SetTextureColorMod(tex, d.r, d.g, d.b);
    if (d.a != 255)
        SDL_SetTextureAlphaMod(tex, d.a);
    if (d.copies > 0 && d.wrap > 0.0f)
    {
        // ScrollingSprite (eje X): localPosition.x -= speed * Delta, con vuelta cada `wrap`; copias a +-wrap * (i + 1)
        const float off = -std::fmod(d.scroll * g_time, d.wrap);
        for (int i = -d.copies; i <= d.copies; ++i)
            blit(r, tex, s, d, wx + off + d.wrap * (float)i, wy);
    }
    else
        blit(r, tex, s, d, wx, wy);
    if (tint)
        SDL_SetTextureColorMod(tex, 255, 255, 255);
    if (d.a != 255)
        SDL_SetTextureAlphaMod(tex, 255);
}

void draw_decor(SDL_Renderer *r, const Assets &a, const TreeView &v, const TreeDecor &d)
{
    const ForestSprite &s = TREE_SPRITES[d.spr];
    SDL_Texture *tex = a.tree[s.page].tex;
    if (!tex)
        return;
    float wx, wy;
    if (d.mover >= 0)
    {
        wx = v.mover_x[d.mover] + d.x;
        wy = v.mover_y[d.mover] + v.mover_sag[d.mover] + d.y;
    }
    else
    {
        // PlatformingLevelParallax / ParallaxLayer: base + camara * speed (la camara incluye el temblor)
        wx = d.x + g_cam_x * d.spx;
        wy = d.y + g_cam_y * d.spy;
    }
    if (d.mat == 0)
    {
        draw_decor_raw(r, tex, s, d, wx, wy);
        return;
    }
#ifdef __ANDROID__
    // Cull before switching render targets. Rotated or tiled art needs the full blit path.
    if (d.rot == 0.0f && d.copies == 0)
    {
        const float sx = std::fabs(d.sx), sy = std::fabs(d.sy);
        const float w = s.w * sx * g_cam_zoom, h = s.h * sy * g_cam_zoom;
        const float px = -s.ox * sx * g_cam_zoom, py = s.oy * sy * g_cam_zoom;
        const float x = to_screen_fx(wx) - (d.sx < 0.0f ? w - px : px);
        const float y = to_screen_fy(wy) - (d.sy < 0.0f ? h - py : py);
        if (x > 1280.0f || y > 720.0f || x + w < 0.0f || y + h < 0.0f)
            return;
    }
#endif
    if (!ensure_mask_targets(r))
        return;
    SDL_Texture *prev = SDL_GetRenderTarget(r);
    if (d.mat == 1)
    {
        // Cuphead/Sprites/AlphaMask: acumula alfa en g_mask_tex sin pintar RGB en pantalla.
        SDL_SetRenderTarget(r, g_mask_tex);
        draw_decor_raw(r, tex, s, d, wx, wy);
        SDL_SetRenderTarget(r, prev);
    }
    else
    {
        // Cuphead/Sprites/AlphaMasked: dibuja en g_masked_tex, recorta alfa por g_mask_tex y vuelca al destino.
        SDL_SetRenderTarget(r, g_masked_tex);
        SDL_SetRenderDrawColor(r, 0, 0, 0, 0);
        SDL_RenderClear(r);
        draw_decor_raw(r, tex, s, d, wx, wy);
        SDL_RenderCopy(r, g_mask_tex, nullptr, nullptr);
        SDL_SetRenderTarget(r, prev);
        SDL_RenderCopy(r, g_masked_tex, nullptr, nullptr);
    }
}

} // namespace

void draw_tree_world(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    TreeView v;
    if (!tree_view(&state, &v))
        return;
    if (g_prev_game_state && g_render_alpha < 0.999f && g_prev_game_state->level_id == state.level_id)
    {
        TreeView pv;
        if (tree_view(g_prev_game_state, &pv))
        {
            v.cam_x = render_lerp_pos(pv.cam_x, v.cam_x, g_render_alpha);
            v.cam_y = render_lerp_pos(pv.cam_y, v.cam_y, g_render_alpha);
            v.down_y = render_lerp_pos(pv.down_y, v.down_y, g_render_alpha);
            for (int i = 0; i < TREE_MOVERS; ++i)
            {
                v.mover_x[i] = render_lerp_pos(pv.mover_x[i], v.mover_x[i], g_render_alpha);
                v.mover_y[i] = render_lerp_pos(pv.mover_y[i], v.mover_y[i], g_render_alpha);
                v.mover_sag[i] = render_lerp_pos(pv.mover_sag[i], v.mover_sag[i], g_render_alpha, 40.0f);
            }
        }
    }
    g_cam_x = v.cam_x + state.shake_x;
    g_cam_y = v.cam_y + state.shake_y;
    g_cam_zoom = TREE_ZOOM;
    if (ensure_mask_targets(r))
    {
        SDL_Texture *prev = SDL_GetRenderTarget(r);
        SDL_SetRenderTarget(r, g_mask_tex);
        SDL_SetRenderDrawColor(r, 0, 0, 0, 0);
        SDL_RenderClear(r);
        SDL_SetRenderTarget(r, prev);
    }
    SDL_SetRenderDrawColor(r, 0, 0, 0, 255);
    SDL_RenderClear(r);

    g_time = state.world_time;
    g_en_n = tree_enemy_draws(state, g_en, 252);
    for (int k = 0; k < 3; ++k)
        if (std::fabs(RAYS[k].x - g_cam_x) < 2600.0f && g_en_n < 256)
        {
            ForestEnDraw &d = g_en[g_en_n++];
            d = {};
            d.order = RAYS[k].order;
            d.layer = RAY_LAYER;
            d.ray = (int8_t)k;
        }
    sort_forest_draws(g_en, g_en_n);
    g_en_i = 0;
    for (int i = 0; i < TREE_DECOR_FRONT; ++i)
    {
        draw_enemies_before(r, assets, TREE_DECOR[i].layer, TREE_DECOR[i].order);
        draw_decor(r, assets, v, TREE_DECOR[i]);
    }
    draw_enemies_before(r, assets, PLAYER_LAYER, 0);

    // LevelPlayerShadow: la sombra cae en el suelo que encontro el raycast del motor (tambien en dash en suelo).
    if ((!state.grounded || state.dash_timer > 0.0f) && state.hp > 0 && v.down_y > -9000.0f)
    {
        static GameState shadow_state;
#ifdef CUPHEAD_PSP_OPT
        // Only fields used by draw_player_shadow for LEVEL_TREE. Avoid a
        // 16 KiB copy per airborne frame on the PSP.
        shadow_state.level_id = state.level_id;
        shadow_state.x = state.x;
        shadow_state.y = state.y;
        shadow_state.hp = state.hp;
        shadow_state.grounded = state.grounded;
        shadow_state.dash_timer = state.dash_timer;
        shadow_state.anim_id = state.anim_id;
#else
        shadow_state = state;
#endif
        shadow_state.ground_y = v.down_y;
        draw_player_shadow(r, shadow_state, assets.cuphead);
    }
    draw_vfx(r, state, assets, true);
    draw_player(r, state, assets.cuphead);
    draw_bullets(r, state, assets.cuphead);
    draw_vfx(r, state, assets, false);

    for (int i = TREE_DECOR_FRONT; i < TREE_DECOR_COUNT; ++i)
    {
        draw_enemies_before(r, assets, TREE_DECOR[i].layer, TREE_DECOR[i].order);
        draw_decor(r, assets, v, TREE_DECOR[i]);
    }
    draw_enemies_before(r, assets, 255, 0x7fff);
}
