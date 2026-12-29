// Fin de nivel: victoria, resultados, equipo tras morir y guardado.
#include "app.h"
#include "mausoleum_mode.h"
#include "palace.h"
#include <algorithm>
#include <cstdio>
#include <cstring>

// Victoria, pantalla de resultados, equipo desde la tarjeta de muerte, guardado del progreso y salidas.
LoopStep step_results(App &app)
{
    if (palace_skips_results(app))
        return LOOP_NEXT;
    if (!app.end.result_ready && app.state.level_won)
    {
        app.end.is_mugman = (app.active_save >= 0 && app.active_save < 3) ? app.menu_state.slots[app.active_save].is_mugman : false;
        if (app.active_save >= 0 && app.active_save < 3)
        {
            const SlotProgress &sp_pre = app.profile_progress.slots[app.active_save];
            if (app.mode == MODE_LEVEL)       { app.end.prev_cleared = sp_pre.root_pack_cleared; app.end.prev_best_grade = sp_pre.best_root_pack_grade; app.end.prev_has_regular = (sp_pre.contracts_mask & (1u << CHK_LVL_VEGGIES)) != 0; }
            else if (app.mode == MODE_SLIME)  { app.end.prev_cleared = sp_pre.slime_cleared;     app.end.prev_best_grade = sp_pre.best_slime_grade;     app.end.prev_has_regular = (sp_pre.contracts_mask & (1u << CHK_LVL_SLIME)) != 0; }
            else if (app.mode == MODE_FROGS)  { app.end.prev_cleared = sp_pre.frogs_cleared;     app.end.prev_best_grade = sp_pre.best_frogs_grade;     app.end.prev_has_regular = (sp_pre.contracts_mask & (1u << CHK_LVL_FROGS)) != 0; }
            else if (app.mode == MODE_BLIMP)  { app.end.prev_cleared = sp_pre.blimp_cleared;     app.end.prev_best_grade = sp_pre.best_blimp_grade;     app.end.prev_has_regular = (sp_pre.contracts_mask & (1u << CHK_LVL_BLIMP)) != 0; }
            else if (app.mode == MODE_FLOWER) { app.end.prev_cleared = sp_pre.flower_cleared;    app.end.prev_best_grade = sp_pre.best_flower_grade;    app.end.prev_has_regular = (sp_pre.contracts_mask & (1u << CHK_LVL_FLOWER)) != 0; }
            else if (app.mode == MODE_FOREST) { app.end.prev_cleared = sp_pre.forest_cleared;    app.end.prev_best_grade = sp_pre.best_forest_grade; }
            else if (app.mode == MODE_TREE)   { app.end.prev_cleared = sp_pre.tree_cleared;      app.end.prev_best_grade = sp_pre.best_tree_grade; }
            else if (isle2_level_of(app.mode) != ISLE2_NONE)
            {
                const uint8_t level = isle2_level_of(app.mode);
                app.end.prev_cleared = (sp_pre.isle2.cleared >> level & 1) != 0;
                app.end.prev_best_grade = sp_pre.isle2.grade[level];
                app.end.prev_has_regular = (sp_pre.isle2.contracts >> level & 1) != 0;
            }
            else if (isle3_level_of(app.mode) != ISLE3_NONE)
            {
                const uint8_t level = isle3_level_of(app.mode);
                app.end.prev_cleared = (sp_pre.isle3.cleared >> level & 1) != 0;
                app.end.prev_best_grade = sp_pre.isle3.grade[level];
                app.end.prev_has_regular = (sp_pre.isle3.contracts >> level & 1) != 0;
            }
            else if (isle4_level_of(app) != ISLE4_NONE)
            {
                const uint8_t level = isle4_level_of(app);
                app.end.prev_cleared = (sp_pre.isle4.cleared >> level & 1) != 0;
                app.end.prev_best_grade = sp_pre.isle4.grade[level];
                app.end.prev_has_regular = true;
            }
        }
        if (level_is_run_and_gun(app.state.level_id))
        {
            uint8_t cmask = 0;
            if (app.mode == MODE_TREE)
            {
                TreeView tv;
                if (tree_view(&app.state, &tv)) cmask = tv.coins;
            }
            else if (app.mode == MODE_CIRCUS)
            {
                CircusView cv;
                if (circus_view(&app.state, &cv)) cmask = cv.coins;
            }
            else if (app.mode == MODE_FUNHOUSE)
            {
                FunhouseView uv;
                if (funhouse_view(&app.state, &uv)) cmask = uv.coins;
            }
            else if (app.mode == MODE_MOUNTAIN)
            {
                MountainView mv;
                if (mountain_view(&app.state, &mv)) cmask = mv.coins;
            }
            else if (app.mode == MODE_HARBOUR)
            {
                HarbourView hv;
                if (harbour_view(&app.state, &hv)) cmask = hv.coins;
            }
            else
            {
                ForestView fv;
                if (forest_view(&app.state, &fv)) cmask = fv.coins;
            }
            uint8_t cnt = 0;
            for (int b = 0; b < 5; b++)
                if (cmask & (1u << b)) cnt++;
            app.end.rg_coins = cnt;
            app.end.rg_pacifist = (platforming_is_pacifist(&app.state) != 0);
        }
    }
    app.prev_end_mode = app.end.mode;
    app.can_death_equip = (app.end.mode == END_GAMEOVER_CARD && app.end.return_to_map && !app.end.closing && app.trans.phase == SceneTrans::NONE);
    if (app.can_death_equip && app.equip_now && !app.equip.open && app.equip_assets.loaded)
    {
        const SlotProgress &lp = current_progress(app);
        equip_menu_open(app.equip, lp.shot_a, slot_shot_b(lp), lp.equipped_super, lp.equipped_charm,
                        slot_owned_weapons(lp), lp.owned_charms, lp.unlocked_supers);
        app.tracker.menu = {};
    }
    if (!app.can_death_equip && app.equip.open && app.end.mode != END_GAMEOVER_CARD)
        app.equip.open = false;
    if (app.equip.open)
    {
        const MenuInput emi = app.tracker.menu;
        app.tracker.menu = {};
        app.tracker.pending_confirm = false;
        app.tracker.pending_jump = false;
        app.tracker.pending_dash = false;
        app.tracker.pending_ex = false;
        app.tracker.pending_weapon_switch = false;
        const EquipAction ea = equip_menu_update(app.equip, emi, (float)app.active_dt, app.audio, app.equip_assets, 0.85f * sfx_scale(app));
        if (ea == EQUIP_ACT_WEAPONS_CHANGED && app.active_save >= 0 && app.active_save < 3)
        {
            SlotProgress &sp = app.profile_progress.slots[app.active_save];
            slot_set_shots(sp, app.equip.shot_a, app.equip.shot_b);
            sp.equipped_super = app.equip.super_art;
            sp.equipped_charm = app.equip.charm;
            autosave_progress(app);
        }
    }
    else if (!app.photo_paused || app.photo_step)
    {
        end_screen_update(app.end, app.renderer, app.assets, app.audio, app.bank, app.state, app.frame, (float)app.active_dt);
        if (app.end.mode == END_YOUDIED && app.prev_end_mode != END_YOUDIED
            && app.level_from_map && app.active_save >= 0 && app.active_save < 3)
        {
            SlotProgress &sp = app.profile_progress.slots[app.active_save];
            if (sp.death_count < 65535u)
                ++sp.death_count;
            autosave_progress(app);
        }
        if (!app.sim_active || app.end.mode != app.prev_end_mode)
        {
            app.tracker.pending_jump = false;
            app.tracker.pending_dash = false;
            app.tracker.pending_ex = false;
            app.tracker.pending_weapon_switch = false;
            app.tracker.pending_confirm = false;
            app.tracker.menu = {};
        }
    }
    if (app.end.result_ready && !app.win_progress_saved)
    {
        app.win_progress_saved = true;
        const uint16_t clear_time_s = static_cast<uint16_t>(std::max(1, static_cast<int>(app.state.fight_time)));
        const bool is_expert = (app.state.difficulty >= 2);
        const bool award_contract = (app.state.difficulty >= 1);
        if ((app.mode == MODE_BLIMP || app.mode == MODE_FOREST || app.mode == MODE_TREE || app.mode == MODE_MAUSOLEUM) && app.level_from_map && app.active_save >= 0 && app.active_save < 3)
        {
            SaveSlot &sl = app.menu_state.slots[app.active_save];
            SlotProgress &sp = app.profile_progress.slots[app.active_save];
            bool changed;
            if (app.mode == MODE_BLIMP)
            {
                const bool had_contract = (sp.contracts_mask & (1u << CHK_LVL_BLIMP)) != 0;
                changed = record_blimp_win(sl, sp, static_cast<uint8_t>(app.end.target_grade + 1), clear_time_s, is_expert, award_contract);
                if (award_contract && !had_contract)
                    app.pending_contract_boss = CHK_LVL_BLIMP;
            }
            else if (app.mode == MODE_MAUSOLEUM)
                changed = record_mausoleum_win(app, sl, sp);
            else
            {
                // LevelCoin.OnLevelComplete: las monedas recogidas en este intento quedan guardadas
                uint8_t coins = 0;
                if (app.mode == MODE_TREE)
                {
                    TreeView tv;
                    if (tree_view(&app.state, &tv))
                        coins = tv.coins;
                }
                else
                {
                    ForestView fv;
                    if (forest_view(&app.state, &fv))
                        coins = fv.coins;
                }
                const uint8_t rg_grade = static_cast<uint8_t>(app.end.target_grade + 1);
                changed = record_platforming_win(sl, sp, app.mode == MODE_TREE, coins, rg_grade, clear_time_s);
            }
            if (changed)
                autosave_progress(app);
        }
        const uint8_t level2 = isle2_level_of(app.mode);
        if (level2 != ISLE2_NONE && app.level_from_map && app.active_save >= 0 && app.active_save < 3)
        {
            SlotProgress &sp = app.profile_progress.slots[app.active_save];
            const bool had_contract = (sp.isle2.contracts >> level2 & 1) != 0;
            uint8_t coins = 0;
            CircusView cv;
            FunhouseView uv;
            if (level2 == ISLE2_CIRCUS && circus_view(&app.state, &cv))
                coins = cv.coins;
            else if (level2 == ISLE2_FUNHOUSE && funhouse_view(&app.state, &uv))
                coins = uv.coins;
            if (record_isle2_win(app.menu_state.slots[app.active_save], sp, level2, static_cast<uint8_t>(app.end.target_grade + 1),
                                 clear_time_s, is_expert, award_contract, coins))
                autosave_progress(app);
            if (level2 < ISLE2_BOSSES && award_contract && !had_contract)
                app.pending_contract_boss = 5 + level2;
        }
        const uint8_t level4 = isle4_level_of(app);
        if (level4 != ISLE4_NONE && app.active_save >= 0 && app.active_save < 3)
        {
            // Level.ScoringData: el tiempo del Rey Dado es el de todo el palacio.
            const float all = app.state.fight_time + (level4 == ISLE4_DICE ? app.end.prior_time : 0.0f);
            if (record_isle4_win(app.menu_state.slots[app.active_save], app.profile_progress.slots[app.active_save], level4,
                                 static_cast<uint8_t>(app.end.target_grade + 1), static_cast<uint16_t>(std::max(1, static_cast<int>(all))), is_expert))
                autosave_progress(app);
        }
        const uint8_t level3 = isle3_level_of(app.mode);
        if (level3 != ISLE3_NONE && app.level_from_map && app.active_save >= 0 && app.active_save < 3)
        {
            SlotProgress &sp = app.profile_progress.slots[app.active_save];
            const bool had_contract = (sp.isle3.contracts >> level3 & 1) != 0;
            uint8_t coins = 0;
            HarbourView hv;
            MountainView mv;
            if (level3 == ISLE3_HARBOUR && harbour_view(&app.state, &hv))
                coins = hv.coins;
            else if (level3 == ISLE3_MOUNTAIN && mountain_view(&app.state, &mv))
                coins = mv.coins;
            if (record_isle3_win(app.menu_state.slots[app.active_save], sp, level3, static_cast<uint8_t>(app.end.target_grade + 1),
                                 clear_time_s, is_expert, award_contract, coins))
                autosave_progress(app);
            if (level3 < ISLE3_BOSSES && award_contract && !had_contract)
                app.pending_contract_boss = 10 + level3;
        }
        if ((app.mode == MODE_LEVEL || app.mode == MODE_SLIME || app.mode == MODE_FROGS || app.mode == MODE_FLOWER) && app.level_from_map && app.active_save >= 0 && app.active_save < 3)
        {
            SlotProgress &sp = app.profile_progress.slots[app.active_save];
            const uint8_t boss_idx = (app.mode == MODE_FLOWER) ? CHK_LVL_FLOWER
                                   : (app.mode == MODE_FROGS)  ? CHK_LVL_FROGS
                                   : (app.mode == MODE_SLIME)  ? CHK_LVL_SLIME
                                                           : CHK_LVL_VEGGIES;
            const bool had_contract = (sp.contracts_mask & (1u << boss_idx)) != 0;
            const uint8_t grade = static_cast<uint8_t>(app.end.target_grade + 1);
            const bool changed = (app.mode == MODE_FLOWER)
                ? record_flower_win(app.menu_state.slots[app.active_save], sp, grade, clear_time_s, is_expert, award_contract)
                : (app.mode == MODE_FROGS)
                ? record_frogs_win(app.menu_state.slots[app.active_save], sp, grade, clear_time_s, is_expert, award_contract)
                : (app.mode == MODE_SLIME)
                ? record_slime_win(app.menu_state.slots[app.active_save], sp, grade, clear_time_s, is_expert, award_contract)
                : record_root_pack_win(app.menu_state.slots[app.active_save], sp, grade, clear_time_s, is_expert, award_contract);
            if (award_contract && !had_contract)
                app.pending_contract_boss = boss_idx;
            if (changed)
                autosave_progress(app);
        }
    }
    if (app.end.want_title)
    {
        app.end.want_title = false;
        if (app.level_from_map)
        {
            // El iris de cierre en render_end.cpp ya oscurecio la pantalla: pasa directo al reloj de arena.
            start_transition(app, MODE_TITLE, 1, 0.0f, 1);
            app.prev_ticks = SDL_GetPerformanceCounter();
            return LOOP_CONTINUE;
        }
        app.running = false;
    }
    if (app.end.want_quit)
    {
        app.end.want_quit = false;
        if (app.level_from_map)
        {
            // El iris de cierre en render_end.cpp ya oscurecio la pantalla: pasa directo al reloj de arena.
            start_transition(app, app.return_map == MODE_SANDBOX_MAP ? app.return_map : MODE_WORLDMAP, 0, 0.0f,
                             app.return_map == MODE_SANDBOX_MAP ? 1 : 2);
            app.prev_ticks = SDL_GetPerformanceCounter();
            return LOOP_CONTINUE;
        }
        app.running = false;
    }
    return LOOP_NEXT;
}
