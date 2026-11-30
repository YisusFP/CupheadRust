#include "render.h"
#include "debug_draw.h"
#include "render_end.h"
#include <cmath>

float g_cam_x = 0.0f;
float g_cam_y = 0.0f;
float g_cam_zoom = 1.0f;

static void draw_bg_spr(SDL_Renderer *r, SDL_Texture *tex, int id, float wx, float wy)
{
    if (!tex)
        return;
    const BgLayerSprite &s = VEGGIES_BG_SPRITES[id];
    SDL_Rect src = {s.sx, s.sy, s.sw, s.sh};
    SDL_FRect dst = {to_screen_fx(wx) + s.ox, to_screen_fy(wy) + s.oy, s.dw, s.dh};
    SDL_RenderCopyF(r, tex, &src, &dst);
}

static void draw_film_grain(SDL_Renderer *r, SDL_Texture *grain_tex, double render_time)
{
    // El grano ahora lo dibuja film_grain.cpp una sola vez por cuadro, despues de la aberracion cromatica.
    (void)r; (void)grain_tex;
    return;
    if (!grain_tex)
        return;
    const uint64_t step = (uint64_t)(render_time * 40.0);
    constexpr uint64_t FRAME_COUNT = 32;
    const int frame = (int)(step % FRAME_COUNT);
    uint32_t h = (uint32_t)(step / FRAME_COUNT) * 2654435761u;
    h ^= h >> 16;
    int flip_bits = 0;
    if (h & 1u) flip_bits |= SDL_FLIP_HORIZONTAL;
    if (h & 2u) flip_bits |= SDL_FLIP_VERTICAL;

    SDL_Rect src = {(frame % 4) * 512, (frame / 4) * 256, 512, 256};
    SDL_FRect dst = {0.0f, 0.0f, 1280.0f, 720.0f};
    SDL_RenderCopyExF(r, grain_tex, &src, &dst, 0.0, nullptr, (SDL_RendererFlip)flip_bits);
}

void draw_rect(SDL_Renderer *r, int x, int y, int w, int h, Uint8 red, Uint8 green, Uint8 blue)
{
    SDL_SetRenderDrawColor(r, red, green, blue, 255);
    SDL_Rect rect{x, y, w, h};
    SDL_RenderFillRect(r, &rect);
}

void draw_box(SDL_Renderer *r, int x, int y, int w, int h, Uint8 red, Uint8 green, Uint8 blue)
{
    SDL_SetRenderDrawColor(r, red, green, blue, 255);
    SDL_Rect rect = {x, y, w, h};
    SDL_RenderDrawRect(r, &rect);
}

static void draw_world(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    if (state.level_id == LEVEL_DEVIL)
    {
        draw_devil_world(r, state, assets);
        return;
    }
    if (state.level_id == LEVEL_SLIME)
    {
        draw_slime_world(r, state, assets);
        return;
    }
    if (state.level_id == LEVEL_FROGS)
    {
        draw_frogs_world(r, state, assets);
        return;
    }
    if (state.level_id == LEVEL_FLOWER)
    {
        draw_flower_world(r, state, assets);
        return;
    }
    if (state.level_id == LEVEL_BLIMP)
    {
        draw_blimp_world(r, state, assets);
        return;
    }
    // CupheadLevelCamera UpdateModeRelative (Lerp dt*5f en core) + ParallaxLayer exacto de scene_level_veggies
    g_cam_x = state.cam_x + state.shake_x;
    g_cam_y = state.shake_y;
    g_cam_zoom = 1.0f;

    SDL_SetRenderDrawColor(r, 168, 212, 224, 255);
    SDL_RenderClear(r);

    SDL_Texture *bg_tex = assets.veggies_bg.tex;
    float cx = state.cam_x;

    // 1. Cielo (veggie_bg_0012, order -1000)
    draw_bg_spr(r, bg_tex, BG_SPR_VEGGIE_BG_0012, cx * 0.90f, 0.0f);

    // 2. 7 nubes con ScrollingSprite.cs (order -200, velocidades exactas de scene_level_veggies.unity)
    static const float CLOUD_SPEEDS[7] = {20.0f, 30.0f, 22.0f, 40.0f, 23.0f, 25.0f, 33.0f};
    constexpr float CLOUD_WRAP = 1481.0f;
    for (int i = 0; i < 7; i++)
    {
        float scroll = std::fmod(state.world_time * CLOUD_SPEEDS[i], CLOUD_WRAP);
        int sid = BG_SPR_VEGGIE_BG_CLOUDS_0001 + i;
        draw_bg_spr(r, bg_tex, sid, -scroll, 0.0f);
        draw_bg_spr(r, bg_tex, sid, -scroll + CLOUD_WRAP, 0.0f);
    }

    // 3. Mini-zanahorias de fondo (order -110, detras de las colinas lejanas)
    draw_bg_carrots(r, state, assets);

    // 4. Capas de paralaje lejanas (order -80 .. -20) + columpio de llanta animado (order -71, hijo de 0010)
    draw_bg_spr(r, bg_tex, BG_SPR_VEGGIE_BG_0011, cx * 0.45f, 0.0f);

    static const int TIRE_SEQ[24] = {0,1,2,3,4,5,6,7,8,9,10,11,12,11,10,9,8,7,6,5,4,3,2,1};
    int tire_idx = TIRE_SEQ[(int)(state.world_time * (24.0f / 2.3333333f)) % 24];
    draw_bg_spr(r, bg_tex, BG_SPR_VEGGIE_TIRESWING_0001 + tire_idx, cx * 0.40f - 315.2f, 228.5f);

    draw_bg_spr(r, bg_tex, BG_SPR_VEGGIE_BG_0010, cx * 0.40f, 0.0f);
    draw_bg_spr(r, bg_tex, BG_SPR_VEGGIE_BG_0009, cx * 0.35f, 0.0f);
    draw_bg_spr(r, bg_tex, BG_SPR_VEGGIE_BG_0008, cx * 0.30f, 0.0f);
    draw_bg_spr(r, bg_tex, BG_SPR_VEGGIE_BG_0007, cx * 0.25f, 0.0f);
    draw_bg_spr(r, bg_tex, BG_SPR_VEGGIE_BG_0006, cx * 0.20f, 0.0f);
    draw_bg_spr(r, bg_tex, BG_SPR_VEGGIE_BG_0005, cx * 0.15f, 0.0f);

    // 5. Zanahoria (orders -13/-12/-11: entre veggie_bg_0005 [-20] y veggie_bg_0004 [-10])
    if (state.enemy.phase == 2)
        draw_enemy(r, state, assets);

    // 6. Cerca cercana (order -10, parallax 0.10) y suelo de la arena (order 0, parallax 0.0)
    draw_bg_spr(r, bg_tex, BG_SPR_VEGGIE_BG_0004, cx * 0.10f, 0.0f);
    draw_bg_spr(r, bg_tex, BG_SPR_VEGGIE_BG_0003, 0.0f, 0.0f);

    if (state.enemy.phase < 2)
        draw_enemy(r, state, assets);
    draw_radish(r, state, assets);
    draw_player_shadow(r, state, assets.cuphead);
    // Player_Weapon_Peashot_Muzzle.prefab: SortingOrder -100 -> el fogonazo va DETRAS de Cuphead
    draw_vfx(r, state, assets, true);
    draw_player(r, state, assets.cuphead);
    draw_bullets(r, state, assets.cuphead);
    draw_enemy_bullet(r, state, assets);
    draw_vfx(r, state, assets, false);

    // 7. Primer plano (Foreground: parallax -0.30, veggie_bg_0001 en (19,-16) y 0002 en (19,-13))
    if (g_cam_y < 0.0f)
        draw_rect(r, 0, (int)(720.0f + g_cam_y), 1280, (int)(-g_cam_y) + 2, 32, 20, 14);
    draw_bg_spr(r, bg_tex, BG_SPR_VEGGIE_BG_0001, cx * -0.30f + 19.0f, -16.0f);
    draw_bg_spr(r, bg_tex, BG_SPR_VEGGIE_BG_0002, cx * -0.30f + 19.0f, -13.0f);
}

void render_game(SDL_Renderer *r, const GameState &state, Assets &assets,
                 const EndScreenState *end, bool show_debug, double render_time, float displayed_super_meter,
                 bool present)
{
    if (end && end->mode == END_WINSCREEN)
    {
        g_cam_zoom = 1.0f;
        SDL_SetRenderDrawColor(r, 0, 0, 0, 255);
        SDL_RenderClear(r);
        end_screen_draw(r, *end, assets, state);
        draw_film_grain(r, assets.film_grain.tex, render_time);
        if (present)
            SDL_RenderPresent(r);
        return;
    }

    const Sprite &defeat_background = assets.defeat_background;
    const bool soften_background = end && end->mode == END_GAMEOVER_CARD && defeat_background.tex;
    if (soften_background && !assets.defeat_background_captured)
    {
        SDL_Texture *previous_target = SDL_GetRenderTarget(r);
        SDL_Rect viewport;
        SDL_Rect clip;
        float scale_x, scale_y;
        SDL_RenderGetViewport(r, &viewport);
        SDL_RenderGetClipRect(r, &clip);
        SDL_RenderGetScale(r, &scale_x, &scale_y);
        const bool clipped = SDL_RenderIsClipEnabled(r) == SDL_TRUE;
        if (SDL_SetRenderTarget(r, defeat_background.tex) == 0)
        {
            SDL_RenderSetScale(r, defeat_background.w / 1280.0f, defeat_background.h / 720.0f);
            SDL_RenderSetViewport(r, nullptr);
            SDL_RenderSetClipRect(r, nullptr);
            draw_world(r, state, assets);
            SDL_SetRenderTarget(r, previous_target);
            SDL_RenderSetScale(r, scale_x, scale_y);
            SDL_RenderSetViewport(r, &viewport);
            SDL_RenderSetClipRect(r, clipped ? &clip : nullptr);
            assets.defeat_background_captured = true;
        }
    }
    if (soften_background && assets.defeat_background_captured)
    {
        SDL_SetRenderDrawColor(r, 168, 212, 224, 255);
        SDL_RenderClear(r);
        SDL_RenderCopy(r, defeat_background.tex, nullptr, nullptr);
    }
    else
    {
        draw_world(r, state, assets);
    }

    const float world_zoom = g_cam_zoom;
    g_cam_zoom = 1.0f;

    draw_hud(r, state, assets.hud, displayed_super_meter);
    draw_ui_cards(r, state, assets.ui);
    if (end && end->mode != END_NONE)
        end_screen_draw(r, *end, assets, state);

    draw_film_grain(r, assets.film_grain.tex, render_time);

    if (show_debug)
    {
        g_cam_zoom = world_zoom;
        draw_debug_overlay(r, state);
        g_cam_zoom = 1.0f;
    }

    if (present)
        SDL_RenderPresent(r);
}
