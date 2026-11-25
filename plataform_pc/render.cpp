#include "render.h"
#include "debug_draw.h"

float g_cam_x = 0.0f;
float g_cam_y = 0.0f;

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

void render_game(SDL_Renderer *r, const GameState &state, const Assets &assets, bool show_debug)
{
    // CupheadLevelCamera UpdateModeRelative (Lerp dt*5f en core) + ParallaxLayer por capa
    g_cam_x = state.cam_x + state.shake_x;
    g_cam_y = state.shake_y;

    SDL_SetRenderDrawColor(r, 168, 212, 224, 255);
    SDL_RenderClear(r);

    float shake_sy = g_cam_y;
    // Paralaje real (ParallaxLayer.cs): cielo 90% con camara, far 38%, back 18%, mid 0%, fg -30%
    float sky_x = to_screen_fx(-700.0f + state.cam_x * 0.90f);
    float far_x = to_screen_fx(-700.0f + state.cam_x * 0.38f);
    float back_x = to_screen_fx(-700.0f + state.cam_x * 0.18f);
    float mid_x = to_screen_fx(-700.0f);
    float fg_x = to_screen_fx(-700.0f - state.cam_x * 0.30f);

    if (assets.sky.tex)
    {
        SDL_FRect sky_dst = {sky_x, shake_sy, (float)assets.sky.w, (float)assets.sky.h};
        SDL_RenderCopyF(r, assets.sky.tex, nullptr, &sky_dst);
    }
    if (assets.far_bg.tex)
    {
        SDL_FRect far_dst = {far_x, 720.0f - (float)assets.far_bg.h + shake_sy, (float)assets.far_bg.w, (float)assets.far_bg.h};
        SDL_RenderCopyF(r, assets.far_bg.tex, nullptr, &far_dst);
    }
    if (assets.bg.tex)
    {
        SDL_FRect bg_dst = {back_x, 720.0f - (float)assets.bg.h + shake_sy, (float)assets.bg.w, (float)assets.bg.h};
        SDL_RenderCopyF(r, assets.bg.tex, nullptr, &bg_dst);
    }
    draw_bg_carrots(r, state, assets);
    if (state.enemy.phase == 2)
        draw_enemy(r, state, assets);

    if (assets.mid.tex)
    {
        SDL_FRect mid_dst = {mid_x, 720.0f - (float)assets.mid.h + shake_sy, (float)assets.mid.w, (float)assets.mid.h};
        SDL_RenderCopyF(r, assets.mid.tex, nullptr, &mid_dst);
    }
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

    if (assets.fg.tex)
    {
        float fg_y = 720.0f - (float)assets.fg.h + shake_sy;
        if (shake_sy < 0.0f)
            draw_rect(r, 0, (int)(720.0f + shake_sy), 1280, (int)(-shake_sy) + 2, 32, 20, 14);
        SDL_FRect fg_dst = {fg_x, fg_y, (float)assets.fg.w, (float)assets.fg.h};
        SDL_RenderCopyF(r, assets.fg.tex, nullptr, &fg_dst);
    }
    draw_hud(r, state, assets.hud);
    draw_ui_cards(r, state, assets.ui);

    if (show_debug)
        draw_debug_overlay(r, state);

    SDL_RenderPresent(r);
}
