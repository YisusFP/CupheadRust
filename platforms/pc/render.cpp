#include "render.h"
#include "diorama_fx.h"
#include "debug_draw.h"
#include "render_end.h"
#include "render_palace.h"
#include <cmath>

float g_cam_x = 0.0f;
float g_cam_y = 0.0f;
float g_cam_zoom = 1.0f;
const GameState *g_prev_game_state = nullptr;
float g_render_alpha = 1.0f;

void render_set_interp(const GameState *prev, float alpha)
{
    g_prev_game_state = (prev && alpha < 0.999f) ? prev : nullptr;
    g_render_alpha = alpha;
}

void render_interpolate_gamestate(GameState &dst, const GameState &prev, const GameState &curr, float alpha)
{
    dst = curr;
    if (alpha >= 0.999f || prev.level_id != curr.level_id)
        return;
    const float t = (alpha < 0.0f) ? 0.0f : alpha;
    dst.x = render_lerp_pos(prev.x, curr.x, t);
    dst.y = render_lerp_pos(prev.y, curr.y, t);
    dst.cam_x = render_lerp_pos(prev.cam_x, curr.cam_x, t);
    dst.shake_x = render_lerp_pos(prev.shake_x, curr.shake_x, t);
    dst.shake_y = render_lerp_pos(prev.shake_y, curr.shake_y, t);
    if (curr.world_time >= prev.world_time && (curr.world_time - prev.world_time) < 0.1f)
        dst.world_time = prev.world_time + (curr.world_time - prev.world_time) * t;
    if (prev.enemy.phase == curr.enemy.phase && prev.enemy.alive == curr.enemy.alive)
    {
        dst.enemy.x = render_lerp_pos(prev.enemy.x, curr.enemy.x, t);
        dst.enemy.y = render_lerp_pos(prev.enemy.y, curr.enemy.y, t);
    }
    for (int i = 0; i < MAX_BULLETS; ++i)
    {
        if (curr.bullets[i].active && prev.bullets[i].active)
        {
            dst.bullets[i].x = render_lerp_pos(prev.bullets[i].x, curr.bullets[i].x, t);
            dst.bullets[i].y = render_lerp_pos(prev.bullets[i].y, curr.bullets[i].y, t);
        }
    }
    for (int i = 0; i < MAX_EX_BULLETS; ++i)
    {
        if (curr.ex_bullets[i].active && prev.ex_bullets[i].active)
        {
            dst.ex_bullets[i].x = render_lerp_pos(prev.ex_bullets[i].x, curr.ex_bullets[i].x, t);
            dst.ex_bullets[i].y = render_lerp_pos(prev.ex_bullets[i].y, curr.ex_bullets[i].y, t);
        }
    }
    for (int i = 0; i < MAX_ENEMY_BULLETS; ++i)
    {
        if (curr.enemy_Bullets[i].active && prev.enemy_Bullets[i].active && prev.enemy_Bullets[i].kind == curr.enemy_Bullets[i].kind)
        {
            dst.enemy_Bullets[i].x = render_lerp_pos(prev.enemy_Bullets[i].x, curr.enemy_Bullets[i].x, t);
            dst.enemy_Bullets[i].y = render_lerp_pos(prev.enemy_Bullets[i].y, curr.enemy_Bullets[i].y, t);
        }
    }
    for (int i = 0; i < MAX_VFX; ++i)
    {
        if (curr.vfx[i].active && prev.vfx[i].active && prev.vfx[i].kind == curr.vfx[i].kind)
        {
            dst.vfx[i].x = render_lerp_pos(prev.vfx[i].x, curr.vfx[i].x, t);
            dst.vfx[i].y = render_lerp_pos(prev.vfx[i].y, curr.vfx[i].y, t);
            dst.vfx[i].rot = render_lerp_pos(prev.vfx[i].rot, curr.vfx[i].rot, t, 3.0f);
        }
    }
    if (curr.level_id == LEVEL_VEGGIES)
    {
        if (curr.veggies.radish.active && prev.veggies.radish.active)
        {
            dst.veggies.radish.x = render_lerp_pos(prev.veggies.radish.x, curr.veggies.radish.x, t);
            dst.veggies.radish.y = render_lerp_pos(prev.veggies.radish.y, curr.veggies.radish.y, t);
            dst.veggies.radish.rot = render_lerp_pos(prev.veggies.radish.rot, curr.veggies.radish.rot, t, 1.0f);
        }
        for (int i = 0; i < MAX_BG_CARROTS; ++i)
        {
            if (curr.veggies.bg_carrots[i].active && prev.veggies.bg_carrots[i].active)
            {
                dst.veggies.bg_carrots[i].x = render_lerp_pos(prev.veggies.bg_carrots[i].x, curr.veggies.bg_carrots[i].x, t);
                dst.veggies.bg_carrots[i].y = render_lerp_pos(prev.veggies.bg_carrots[i].y, curr.veggies.bg_carrots[i].y, t);
            }
        }
    }
    else if (curr.level_id == LEVEL_SLIME)
    {
        dst.slime.tomb_y = render_lerp_pos(prev.slime.tomb_y, curr.slime.tomb_y, t);
    }
    else if (curr.level_id == LEVEL_DEVIL)
    {
        dst.devil.arm_left_x = render_lerp_pos(prev.devil.arm_left_x, curr.devil.arm_left_x, t);
        dst.devil.arm_right_x = render_lerp_pos(prev.devil.arm_right_x, curr.devil.arm_right_x, t);
        dst.devil.spider_x = render_lerp_pos(prev.devil.spider_x, curr.devil.spider_x, t);
        dst.devil.spider_y = render_lerp_pos(prev.devil.spider_y, curr.devil.spider_y, t);
        dst.devil.dragon_x = render_lerp_pos(prev.devil.dragon_x, curr.devil.dragon_x, t);
        dst.devil.dragon_y = render_lerp_pos(prev.devil.dragon_y, curr.devil.dragon_y, t);
        dst.devil.firewall_left_x = render_lerp_pos(prev.devil.firewall_left_x, curr.devil.firewall_left_x, t);
        dst.devil.firewall_right_x = render_lerp_pos(prev.devil.firewall_right_x, curr.devil.firewall_right_x, t);
        dst.devil.cam_zoom = render_lerp_pos(prev.devil.cam_zoom, curr.devil.cam_zoom, t, 0.5f);
        dst.devil.cam_y_off = render_lerp_pos(prev.devil.cam_y_off, curr.devil.cam_y_off, t);
        if (prev.devil.sub_phase == curr.devil.sub_phase && curr.devil.trans_timer >= prev.devil.trans_timer)
            dst.devil.trans_timer = prev.devil.trans_timer + (curr.devil.trans_timer - prev.devil.trans_timer) * t;
        for (int i = 0; i < MAX_DEVIL_IMPS; ++i)
            if (curr.devil.imps[i].active && prev.devil.imps[i].active)
            {
                dst.devil.imps[i].x = render_lerp_pos(prev.devil.imps[i].x, curr.devil.imps[i].x, t);
                dst.devil.imps[i].y = render_lerp_pos(prev.devil.imps[i].y, curr.devil.imps[i].y, t);
            }
        for (int i = 0; i < MAX_DEVIL_FLAMES; ++i)
            if (curr.devil.flames[i].active && prev.devil.flames[i].active)
            {
                dst.devil.flames[i].x = render_lerp_pos(prev.devil.flames[i].x, curr.devil.flames[i].x, t);
                dst.devil.flames[i].y = render_lerp_pos(prev.devil.flames[i].y, curr.devil.flames[i].y, t);
            }
        for (int i = 0; i < MAX_DEVIL_PLATS; ++i)
            dst.devil.plats[i].y = render_lerp_pos(prev.devil.plats[i].y, curr.devil.plats[i].y, t);
        for (int i = 0; i < MAX_DEVIL_HAZARDS; ++i)
            if (curr.devil.hazards[i].active && prev.devil.hazards[i].active)
            {
                dst.devil.hazards[i].x = render_lerp_pos(prev.devil.hazards[i].x, curr.devil.hazards[i].x, t);
                dst.devil.hazards[i].y = render_lerp_pos(prev.devil.hazards[i].y, curr.devil.hazards[i].y, t);
            }
        for (int i = 0; i < MAX_DEVIL_HANDS; ++i)
        {
            dst.devil.hands[i].hand_y = render_lerp_pos(prev.devil.hands[i].hand_y, curr.devil.hands[i].hand_y, t);
            dst.devil.hands[i].demon_y = render_lerp_pos(prev.devil.hands[i].demon_y, curr.devil.hands[i].demon_y, t);
        }
        for (int i = 0; i < MAX_DEVIL_SWOOPERS; ++i)
            if (curr.devil.swoopers[i].active && prev.devil.swoopers[i].active)
            {
                dst.devil.swoopers[i].x = render_lerp_pos(prev.devil.swoopers[i].x, curr.devil.swoopers[i].x, t);
                dst.devil.swoopers[i].y = render_lerp_pos(prev.devil.swoopers[i].y, curr.devil.swoopers[i].y, t);
            }
    }
}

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
    if (state.level_id == LEVEL_FOREST)
    {
        draw_forest_world(r, state, assets);
        return;
    }
    if (state.level_id == LEVEL_TREE)
    {
        draw_tree_world(r, state, assets);
        return;
    }
    if (level_is_mausoleum(state.level_id))
    {
        draw_mausoleum_world(r, state, assets);
        return;
    }
    if (state.level_id == LEVEL_SHMUP_TUTORIAL)
    {
        draw_shmup_tutorial_world(r, state, assets);
        return;
    }
    if (state.level_id == LEVEL_DICE_GATE)
    {
        draw_dice_gate_world(r, state, assets);
        return;
    }
    if (state.level_id == LEVEL_CUSTOM)
    {
        draw_custom_world(r, state, assets);
        return;
    }
    if (state.level_id == LEVEL_CLOWN)
    {
        draw_clown_world(r, state, assets);
        return;
    }
    if (state.level_id == LEVEL_BARONESS)
    {
        draw_baroness_world(r, state, assets);
        return;
    }
    if (state.level_id == LEVEL_DJIMMI)
    {
        draw_djimmi_world(r, state, assets);
        return;
    }
    if (state.level_id == LEVEL_WALLY)
    {
        draw_wally_world(r, state, assets);
        return;
    }
    if (state.level_id == LEVEL_GRIM)
    {
        draw_grim_world(r, state, assets);
        return;
    }
    if (state.level_id == LEVEL_BEE)
    {
        draw_bee_world(r, state, assets);
        return;
    }
    if (state.level_id == LEVEL_PIRATE)
    {
        draw_pirate_world(r, state, assets);
        return;
    }
    if (state.level_id == LEVEL_MOUSE)
    {
        draw_mouse_world(r, state, assets);
        return;
    }
    if (state.level_id == LEVEL_ROBOT)
    {
        draw_robot_world(r, state, assets);
        return;
    }
    if (state.level_id == LEVEL_SALLY)
    {
        draw_sally_world(r, state, assets);
        return;
    }
    if (state.level_id == LEVEL_MERMAID)
    {
        draw_mermaid_world(r, state, assets);
        return;
    }
    if (state.level_id == LEVEL_TRAIN)
    {
        draw_train_world(r, state, assets);
        return;
    }
    if (state.level_id == LEVEL_CIRCUS)
    {
        draw_circus_world(r, state, assets);
        return;
    }
    if (state.level_id == LEVEL_FUNHOUSE)
    {
        draw_funhouse_world(r, state, assets);
        return;
    }
    if (state.level_id == LEVEL_MOUNTAIN)
    {
        draw_mountain_world(r, state, assets);
        return;
    }
    if (state.level_id == LEVEL_HARBOUR)
    {
        draw_harbour_world(r, state, assets);
        return;
    }
    if (level_is_palace(state.level_id))
    {
        draw_palace_world(r, state, assets);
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

    // 1. Cielo (veggie_bg_0012, order -1000): sin ParallaxLayer, quieto en el mundo
    draw_bg_spr(r, bg_tex, BG_SPR_VEGGIE_BG_0012, 0.0f, 0.0f);

    // 2. 7 nubes con ScrollingSprite.cs (order -200, velocidades exactas de scene_level_veggies.unity)
    static const float CLOUD_SPEEDS[7] = {20.0f, 30.0f, 22.0f, 40.0f, 23.0f, 25.0f, 33.0f};
    constexpr float CLOUD_WRAP = 1481.0f;
    for (int i = 0; i < 7; i++)
    {
        float scroll = std::fmod(state.world_time * CLOUD_SPEEDS[i], CLOUD_WRAP);
        int sid = BG_SPR_VEGGIE_BG_CLOUDS_0001 + i;
        // Clouds es un ParallaxLayer MinMax con sus dos esquinas en 0: va pegado a la camara
        draw_bg_spr(r, bg_tex, sid, g_cam_x - scroll, g_cam_y);
        draw_bg_spr(r, bg_tex, sid, g_cam_x - scroll + CLOUD_WRAP, g_cam_y);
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
    diorama_fx_draw_mid_haze(r, state.world_time);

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
        const bool dfx = diorama_fx_begin_scene(r);
        draw_world(r, state, assets);
        if (dfx)
            diorama_fx_end_level(r, state, render_time);
    }

    const float world_zoom = g_cam_zoom;
    g_cam_zoom = 1.0f;

    draw_hud(r, state, assets.hud, displayed_super_meter);
    if (state.level_id == LEVEL_KING_DICE) draw_dice_rey_top(r, state, assets);
    draw_ui_cards(r, state, assets);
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
