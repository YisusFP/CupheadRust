// Presentacion del cuadro con los filtros del menu y ritmo de cuadros ocioso.
#include "app.h"
#include "diorama_fx.h"
#include "pollen_fx.h"
#ifdef _WIN32
#include <immintrin.h>
#endif
#include <algorithm>
#include <cstdio>
#include <cstring>

void present_with_fx(App &app, const std::function<void()> &draw_bg_fn, const std::function<void()> &draw_ui_fn)
{
    const bool in_menu = (app.mode == MODE_TITLE || app.paused);
    const bool tone_needed = (app.menu_state.filter != 0) || (app.menu_state.brightness != 5) || (app.menu_state.overscan != 0);
    const bool game_bleed = !in_menu && (app.menu_state.color_bleed > 0);

    const int bleed = app.menu_state.color_bleed;
    ChromaShift haze; // polen de Cagney; con la aberracion apagada se ve al minimo del juego
    const bool dizzy = !in_menu && app.mode == MODE_FLOWER &&
                       pollen::shift(app.state, bleed ? 1.0f + (bleed - 5) * (bleed < 5 ? 0.125f : 0.1f) : 0.5f, haze);

    const bool splash_wait = (app.mode == MODE_TITLE && app.menu_state.screen == MENU_SCREEN_SPLASH && app.menu_state.timer < 1.0f);
    const bool in_non_level = (app.mode == MODE_TITLE || app.mode == MODE_HOUSE || app.mode == MODE_TUTORIAL
                               || app.mode == MODE_WORLDMAP || app.mode == MODE_SHOP || app.mode == MODE_SANDBOX_MAP);
    const float fx_t = in_menu
        ? app.menu_state.world_time
        : (float)((double)(SDL_GetPerformanceCounter() - app.render_start_ticks) / app.freq);
    auto draw_bg_with_diorama = [&]() {
        const bool use_dfx = in_non_level && !splash_wait && diorama_fx_begin_scene(app.renderer);
        draw_bg_fn();
        if (use_dfx)
            diorama_fx_end_ambient(app.renderer, fx_t);
    };
    if (in_menu && app.menu_state.color_bleed > 0)
    {
        // Igual que el original: fondo + letras + grano pasan juntos por la aberracion cromatica (RenderCamera.prefab)
        if (title_menu_begin_postfx(app.renderer, app.menu_state, app.menu_assets, true))
        {
            draw_bg_with_diorama();
            draw_ui_fn();
            if (!splash_wait)
                title_menu_draw_grain(app.renderer, app.shared_grain.tex, app.menu_state.world_time);
            title_menu_end_postfx(app.renderer, app.menu_state, app.menu_assets, true, true, tone_needed, 1.0f);
        }
        else
        {
            draw_bg_with_diorama();
            draw_ui_fn();
            if (!splash_wait)
                title_menu_draw_grain(app.renderer, app.shared_grain.tex, app.menu_state.world_time);
        }
    }
    else if (tone_needed || game_bleed || dizzy)
    {
        const bool fx = title_menu_begin_postfx(app.renderer, app.menu_state, app.menu_assets, in_menu || dizzy);
        draw_bg_with_diorama();
        draw_ui_fn();
        if (in_menu && !splash_wait)
            title_menu_draw_grain(app.renderer, app.shared_grain.tex, app.menu_state.world_time);
        if (fx)
            title_menu_end_postfx(app.renderer, app.menu_state, app.menu_assets, in_menu, game_bleed, tone_needed, 1.0f,
                                  dizzy ? &haze : nullptr);
    }
    else
    {
        draw_bg_with_diorama();
        draw_ui_fn();
        if (in_menu && !splash_wait)
            title_menu_draw_grain(app.renderer, app.shared_grain.tex, app.menu_state.world_time);
    }

    if (!splash_wait)
        film_grain_draw(app.renderer);

    const float proj_t = in_menu
        ? app.menu_state.world_time
        : (float)((double)(SDL_GetPerformanceCounter() - app.render_start_ticks) / app.freq);
    title_menu_draw_projector(app.renderer, app.menu_assets, proj_t, in_menu);
    if (app.trans.phase == SceneTrans::OUT_FADE || app.trans.phase == SceneTrans::IN_FADE)
    {
        float u = (app.trans.dur > 0.0f) ? (app.trans.t / app.trans.dur) : 1.0f;
        if (u > 1.0f) u = 1.0f;
        float a = (app.trans.phase == SceneTrans::OUT_FADE) ? u : (1.0f - u);
        SDL_SetRenderDrawBlendMode(app.renderer, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(app.renderer, 0, 0, 0, (Uint8)(a * 255.0f));
        SDL_Rect scr = {0, 0, 1280, 720};
        SDL_RenderFillRect(app.renderer, &scr);
    }
    else if (app.trans.phase == SceneTrans::OUT_IRIS || app.trans.phase == SceneTrans::IN_IRIS)
    {
        float u = (app.trans.dur > 0.0f) ? (app.trans.t / app.trans.dur) : 1.0f;
        title_menu_draw_iris(app.renderer, app.menu_assets, u, app.trans.phase == SceneTrans::IN_IRIS);
    }
    SDL_RenderPresent(app.renderer);
}

void pace_idle_frame(App &app)
{
    if (app.photo_paused)
    {
        SDL_Delay(4);
        return;
    }
    const double remaining = app.FIXED_DT - app.accumulator;
    if (remaining <= 0.0)
        return;
    const Uint64 target_ticks = app.prev_ticks + (Uint64)(remaining * app.freq);
    for (;;)
    {
        const Uint64 cur = SDL_GetPerformanceCounter();
        if (cur >= target_ticks)
            break;
        const double left = (double)(target_ticks - cur) / app.freq;
        if (left > 0.0025)
            SDL_Delay(1);
        else
        {
#if defined(_MSC_VER) || defined(__x86_64__) || defined(_M_X64) || defined(_M_IX86)
            _mm_pause();
#endif
        }
    }
}

void interp_menu(MenuState &dst, const MenuState &prev, const MenuState &cur, float a)
{
    dst = cur;
    if (a >= 0.999f || prev.screen != cur.screen)
        return;
    if (cur.world_time >= prev.world_time && (cur.world_time - prev.world_time) < 0.1f)
        dst.world_time = prev.world_time + (cur.world_time - prev.world_time) * a;
    if (cur.timer >= prev.timer && (cur.timer - prev.timer) < 0.1f)
        dst.timer = prev.timer + (cur.timer - prev.timer) * a;
    if (prev.pselect_phase == cur.pselect_phase && cur.pselect_timer >= prev.pselect_timer && (cur.pselect_timer - prev.pselect_timer) < 0.1f)
        dst.pselect_timer = prev.pselect_timer + (cur.pselect_timer - prev.pselect_timer) * a;
}
