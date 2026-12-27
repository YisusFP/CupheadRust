// Casa del Elder Kettle y tutorial de tierra.
#include "app.h"
#include <algorithm>
#include <cstdio>
#include <cstring>

// Casa del Elder Kettle.
LoopStep step_house(App &app)
{
    if (app.mode == MODE_HOUSE)
    {
        InputState step_in = (app.trans.phase == SceneTrans::NONE) ? app.frame.game : InputState{};
        while (app.accumulator >= app.FIXED_DT)
        {
            app.prev_house_state = app.house_state;
            step_in.jump_pressed = app.tracker.pending_jump;
            step_in.dash_pressed = app.tracker.pending_dash;
            step_in.ex_pressed = app.tracker.pending_ex;
            app.tracker.pending_jump = false;
            app.tracker.pending_dash = false;
            app.tracker.pending_ex = false;
            app.tracker.pending_weapon_switch = false;
            if (app.trans.phase == SceneTrans::NONE)
                house_update(&app.house_state, &step_in, app.tracker.pending_confirm, (float)app.FIXED_DT);
            app.tracker.pending_confirm = false;
            house_dispatch_audio(app.audio, app.bank, app.house_assets, app.house_state, app.prev_shoot);
            app.accumulator -= app.FIXED_DT;
            app.did_step = true;
            if (app.house_state.action == HOUSE_ACT_ENTER_TUTORIAL && app.trans.phase == SceneTrans::NONE)
            {
                app.house_state.action = HOUSE_ACT_NONE;
                start_transition(app, MODE_TUTORIAL, 0, 0.6666667f, 1, true);
                break;
            }
            if (app.house_state.action == HOUSE_ACT_EXIT_WORLDMAP && app.trans.phase == SceneTrans::NONE)
            {
                app.house_state.action = HOUSE_ACT_NONE;
                start_transition(app, MODE_WORLDMAP, 0, 0.6666667f, 2, true);
                break;
            }
        }
        if (app.mode != MODE_HOUSE)
            return LOOP_CONTINUE;
        music_refill(&app.audio);
        if (app.did_step || app.first_frame || app.trans.phase != SceneTrans::NONE || app.high_hz_vsync)
        {
            const float ra = app.high_hz_vsync ? std::max(0.0f, std::min(1.0f, (float)(app.accumulator / app.FIXED_DT))) : 1.0f;
            HouseState hr_st = app.house_state;
            if (ra < 0.999f)
            {
                hr_st.player.x = render_lerp_pos(app.prev_house_state.player.x, app.house_state.player.x, ra);
                hr_st.player.y = render_lerp_pos(app.prev_house_state.player.y, app.house_state.player.y, ra);
                hr_st.cam_x = render_lerp_pos(app.prev_house_state.cam_x, app.house_state.cam_x, ra);
                if (app.house_state.player.world_time >= app.prev_house_state.player.world_time)
                    hr_st.player.world_time = app.prev_house_state.player.world_time + (app.house_state.player.world_time - app.prev_house_state.player.world_time) * ra;
                if (app.house_state.ek_anim_time >= app.prev_house_state.ek_anim_time)
                    hr_st.ek_anim_time = app.prev_house_state.ek_anim_time + (app.house_state.ek_anim_time - app.prev_house_state.ek_anim_time) * ra;
                if (app.house_state.notes_anim_time >= app.prev_house_state.notes_anim_time)
                    hr_st.notes_anim_time = app.prev_house_state.notes_anim_time + (app.house_state.notes_anim_time - app.prev_house_state.notes_anim_time) * ra;
                for (int i = 0; i < MAX_INTRO_BULLETS; ++i)
                    if (app.house_state.bullets[i].active && app.prev_house_state.bullets[i].active)
                    {
                        hr_st.bullets[i].x = render_lerp_pos(app.prev_house_state.bullets[i].x, app.house_state.bullets[i].x, ra);
                        hr_st.bullets[i].y = render_lerp_pos(app.prev_house_state.bullets[i].y, app.house_state.bullets[i].y, ra);
                    }
                for (int i = 0; i < MAX_INTRO_EX; ++i)
                    if (app.house_state.ex_bullets[i].active && app.prev_house_state.ex_bullets[i].active)
                    {
                        hr_st.ex_bullets[i].x = render_lerp_pos(app.prev_house_state.ex_bullets[i].x, app.house_state.ex_bullets[i].x, ra);
                        hr_st.ex_bullets[i].y = render_lerp_pos(app.prev_house_state.ex_bullets[i].y, app.house_state.ex_bullets[i].y, ra);
                    }
            }
            present_with_fx(app, [&]() {
                house_render(app.renderer, hr_st, app.house_assets, app.shared_grain.tex, app.show_debug, false);
            }, []() {});
            app.first_frame = false;
        }
        else
        {
            pace_idle_frame(app);
        }
        return LOOP_CONTINUE;
    }
    return LOOP_NEXT;
}

// Tutorial de tierra.
LoopStep step_tutorial(App &app)
{
    if (app.mode == MODE_TUTORIAL)
    {
        InputState step_in = (app.trans.phase == SceneTrans::NONE) ? app.frame.game : InputState{};
        while (app.accumulator >= app.FIXED_DT)
        {
            app.prev_tut_state = app.tutorial_state;
            step_in.jump_pressed = app.tracker.pending_jump;
            step_in.dash_pressed = app.tracker.pending_dash;
            step_in.ex_pressed = app.tracker.pending_ex;
            app.tracker.pending_jump = false;
            app.tracker.pending_dash = false;
            app.tracker.pending_ex = false;
            app.tracker.pending_weapon_switch = false;
            if (app.trans.phase == SceneTrans::NONE)
                tutorial_update(&app.tutorial_state, &step_in, app.tracker.pending_confirm, (float)app.FIXED_DT);
            app.tracker.pending_confirm = false;
            if (app.tutorial_state.coin_collected && !app.prev_tut_coin)
            {
                app.prev_tut_coin = true;
                if (app.active_save >= 0 && app.active_save < 3
                    && record_tutorial_coin(app.menu_state.slots[app.active_save], app.profile_progress.slots[app.active_save]))
                    autosave_progress(app);
            }
            tutorial_dispatch_audio(app.audio, app.bank, app.tutorial_assets, app.tutorial_state, app.prev_shoot);
            app.accumulator -= app.FIXED_DT;
            app.did_step = true;
            if (app.tutorial_state.action == TUT_ACT_EXIT_HOUSE && app.trans.phase == SceneTrans::NONE)
            {
                app.tutorial_state.action = TUT_ACT_NONE;
                if (app.active_save >= 0 && app.active_save < 3)
                {
                    const uint8_t next_pct = compute_completion_percent(app.profile_progress.slots[app.active_save]);
                    if (app.menu_state.slots[app.active_save].percent != next_pct)
                    {
                        app.menu_state.slots[app.active_save].percent = next_pct;
                        autosave_progress(app);
                    }
                }
                start_transition(app, MODE_HOUSE, 1, 0.6666667f, 1, true);
                break;
            }
        }
        if (app.mode != MODE_TUTORIAL)
            return LOOP_CONTINUE;
        music_refill(&app.audio);
        if (app.did_step || app.first_frame || app.trans.phase != SceneTrans::NONE || app.high_hz_vsync)
        {
            const float ra = app.high_hz_vsync ? std::max(0.0f, std::min(1.0f, (float)(app.accumulator / app.FIXED_DT))) : 1.0f;
            TutorialState tr_st = app.tutorial_state;
            if (ra < 0.999f)
            {
                tr_st.player.x = render_lerp_pos(app.prev_tut_state.player.x, app.tutorial_state.player.x, ra);
                tr_st.player.y = render_lerp_pos(app.prev_tut_state.player.y, app.tutorial_state.player.y, ra);
                tr_st.cam_x = render_lerp_pos(app.prev_tut_state.cam_x, app.tutorial_state.cam_x, ra);
                if (app.tutorial_state.player.world_time >= app.prev_tut_state.player.world_time)
                    tr_st.player.world_time = app.prev_tut_state.player.world_time + (app.tutorial_state.player.world_time - app.prev_tut_state.player.world_time) * ra;
                for (int i = 0; i < MAX_INTRO_BULLETS; ++i)
                    if (app.tutorial_state.bullets[i].active && app.prev_tut_state.bullets[i].active)
                    {
                        tr_st.bullets[i].x = render_lerp_pos(app.prev_tut_state.bullets[i].x, app.tutorial_state.bullets[i].x, ra);
                        tr_st.bullets[i].y = render_lerp_pos(app.prev_tut_state.bullets[i].y, app.tutorial_state.bullets[i].y, ra);
                    }
                for (int i = 0; i < MAX_INTRO_EX; ++i)
                    if (app.tutorial_state.ex_bullets[i].active && app.prev_tut_state.ex_bullets[i].active)
                    {
                        tr_st.ex_bullets[i].x = render_lerp_pos(app.prev_tut_state.ex_bullets[i].x, app.tutorial_state.ex_bullets[i].x, ra);
                        tr_st.ex_bullets[i].y = render_lerp_pos(app.prev_tut_state.ex_bullets[i].y, app.tutorial_state.ex_bullets[i].y, ra);
                    }
            }
            present_with_fx(app, [&]() {
                tutorial_render(app.renderer, tr_st, app.tutorial_assets, app.shared_grain.tex, app.show_debug, false);
            }, []() {});
            app.first_frame = false;
        }
        else
        {
            pace_idle_frame(app);
        }
        return LOOP_CONTINUE;
    }
    return LOOP_NEXT;
}
