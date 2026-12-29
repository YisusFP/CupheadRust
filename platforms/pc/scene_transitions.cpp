// Transiciones entre escenas del bucle principal: pantalla de carga y fundidos.
#include "app.h"
#include <algorithm>
#include <cstdio>
#include <cstring>

// Pantalla de carga (reloj de arena): LOAD_IN carga la escena siguiente, LOAD_HOLD la sostiene y LOAD_OUT la deja ver.
LoopStep step_loading_screen(App &app)
{
    if (app.trans.phase == SceneTrans::LOAD_IN || app.trans.phase == SceneTrans::LOAD_HOLD || app.trans.phase == SceneTrans::LOAD_OUT)
    {
        app.trans.t += (float)app.frame_time;
        app.trans.load_anim_t += (float)app.frame_time;
        music_refill(&app.audio);

        if (app.trans.phase == SceneTrans::LOAD_IN)
        {
            const float icon_a = (app.trans.dur > 0.0f) ? std::max(0.0f, std::min(1.0f, app.trans.t / app.trans.dur)) : 1.0f;
            draw_hourglass_screen(app, app.trans.load_anim_t, app.trans.plain ? 0.0f : icon_a);
            if (app.trans.t >= app.trans.dur)
            {
                struct LoadCtx
                {
                    App *app;
                    SDL_Window *win;
                    SceneTrans *tr;
                    AudioEngine *aud;
                    bool *run;
                    Uint64 last_ticks;
                    double freq;
                };
                static LoadCtx *s_lctx = nullptr;
                LoadCtx lctx = {&app, app.window, &app.trans, &app.audio, &app.running, SDL_GetPerformanceCounter(), app.freq};
                s_lctx = &lctx;
                g_load_progress_cb = []() {
                    if (!s_lctx)
                        return;
                    const Uint64 cur = SDL_GetPerformanceCounter();
                    const double el = (double)(cur - s_lctx->last_ticks) / s_lctx->freq;
                    if (el < (1.0 / 30.0))
                        return;
                    s_lctx->last_ticks = cur;
                    s_lctx->tr->load_anim_t += (float)el;
                    SDL_Event ev;
                    while (SDL_PollEvent(&ev))
                    {
                        if (ev.type == SDL_QUIT)
                            *s_lctx->run = false;
                    }
                    music_refill(s_lctx->aud);
                    draw_hourglass_screen(*s_lctx->app, s_lctx->tr->load_anim_t, s_lctx->tr->plain ? 0.0f : 1.0f);
                };

                if (app.trans.next_mode == MODE_WORLDMAP)
                    enter_worldmap(app, false);
                else
                    enter_mode(app, app.trans.next_mode, app.trans.next_spawn);

                g_load_progress_cb = nullptr;
                s_lctx = nullptr;
                app.trans.phase = SceneTrans::LOAD_HOLD;
                app.trans.t = 0.0f;
                app.trans.dur = app.trans.plain ? 0.0f : 0.35f;
                app.prev_ticks = SDL_GetPerformanceCounter();
                app.accumulator = 0.0;
                app.first_frame = true;
            }
        }
        else if (app.trans.phase == SceneTrans::LOAD_HOLD)
        {
            draw_hourglass_screen(app, app.trans.load_anim_t, app.trans.plain ? 0.0f : 1.0f);
            if (app.trans.t >= app.trans.dur)
            {
                app.trans.phase = SceneTrans::LOAD_OUT;
                app.trans.t = 0.0f;
                app.trans.dur = 0.60f;
            }
        }
        else // LOAD_OUT
        {
            const float icon_a = (app.trans.dur > 0.0f) ? std::max(0.0f, std::min(1.0f, 1.0f - app.trans.t / app.trans.dur)) : 0.0f;
            draw_hourglass_screen(app, app.trans.load_anim_t, app.trans.plain ? 0.0f : icon_a);
            if (app.trans.t >= app.trans.dur)
            {
                music_set_fade(&app.audio, 1.0f);
                if (app.trans.in_kind == 1)
                {
                    app.trans.phase = SceneTrans::IN_FADE;
                    app.trans.t = 0.0f;
                    app.trans.dur = 0.40f;
                }
                else if (app.trans.in_kind == 2)
                {
                    app.trans.phase = SceneTrans::IN_IRIS;
                    app.trans.t = 0.0f;
                    app.trans.dur = 0.6666667f;
                }
                else
                {
                    app.trans.phase = SceneTrans::NONE;
                }
                app.prev_ticks = SDL_GetPerformanceCounter();
                app.accumulator = 0.0;
                app.first_frame = true;
            }
        }
        return LOOP_CONTINUE;
    }
    return LOOP_NEXT;
}

// Fundido o iris de salida y entrada entre escenas (SceneLoader).
LoopStep step_transition(App &app)
{
    if (app.trans.phase != SceneTrans::NONE)
    {
        app.trans.t += (float)app.frame_time;
        app.first_frame = true;
        if (app.trans.phase == SceneTrans::OUT_FADE || app.trans.phase == SceneTrans::OUT_IRIS)
        {
            const float u = (app.trans.dur > 0.0f) ? std::max(0.0f, std::min(1.0f, app.trans.t / app.trans.dur)) : 1.0f;
            music_set_fade(&app.audio, 1.0f - u);
        }
        if (app.trans.t >= app.trans.dur)
        {
            if (app.trans.phase == SceneTrans::OUT_FADE || app.trans.phase == SceneTrans::OUT_IRIS)
            {
                music_set_fade(&app.audio, 0.0f);
                app.trans.phase = SceneTrans::LOAD_IN;
                app.trans.t = 0.0f;
                app.trans.dur = app.trans.plain ? 0.0f : 0.40f;
                app.trans.load_anim_t = 0.0f;
                draw_hourglass_screen(app, 0.0f, 0.0f);
                app.prev_ticks = SDL_GetPerformanceCounter();
                app.accumulator = 0.0;
                return LOOP_CONTINUE;
            }
            else
            {
                app.trans.phase = SceneTrans::NONE;
            }
        }
    }
    return LOOP_NEXT;
}
