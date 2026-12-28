// Mapa de la isla en el bucle principal.
#include "app.h"
#include "isle_npc.h"
#include <algorithm>
#include <cstdio>
#include <cstring>

static char s_npc_dyn_buf[256] = {};
static const char *s_npc_dyn_ptrs[2] = {};

// Mapa de la isla actual: movimiento, tarjetas de entrada, equipo, dialogos y contratos.
LoopStep step_worldmap(App &app)
{
    if (app.mode == MODE_WORLDMAP)
    {
        if (app.trans.phase == SceneTrans::NONE && !app.map_dlg_open && !app.map_contract.active && app.map_obs_anim.active_gate < 0)
        {
            worldmap_begin_unlock_check(app.map_obs_anim, app.map_state, profile_unlocked_gates(current_progress(app)));
        }
        if (app.trans.phase == SceneTrans::NONE && !app.map_dlg_open && !app.map_contract.active && app.map_obs_anim.active_gate < 0)
        {
            if (app.pending_contract_boss >= 0)
            {
                worldmap_contract_start(app.map_contract, static_cast<uint8_t>(app.pending_contract_boss));
                app.pending_contract_boss = -1;
            }
            else if (app.pending_map_notif != 0)
            {
                if (app.pending_map_notif == MAP_NOTIF_SUPER_I)
                    play_clip(app.audio, app.map_assets.sfx_mausoleum_destr, 0.85f * sfx_scale(app));
                worldmap_notif_start(app.map_contract, app.pending_map_notif);
                app.pending_map_notif = 0;
            }
        }
        const bool obs_animating = (app.map_obs_anim.active_gate >= 0) || app.map_contract.active;
        const bool can_move = (app.trans.phase == SceneTrans::NONE) && !obs_animating;
        const MapInput minp = can_move ? MapInput{app.frame.map_move_x, app.frame.map_move_y} : MapInput{};
        // MapEquipUI: se abre si el mapa esta libre (CanPause: sin tarjeta, dialogo ni transicion)
        if (app.equip_now && can_move && !app.map_card && !app.map_dlg_open && !app.equip.open && app.equip_assets.loaded)
        {
            const SlotProgress &lp = current_progress(app);
            equip_menu_open(app.equip, lp.shot_a, slot_shot_b(lp), lp.equipped_super, lp.equipped_charm,
                            slot_owned_weapons(lp), lp.owned_charms, lp.unlocked_supers);
            app.prev_equip = app.equip;
            app.tracker.menu = {};
        }
        while (app.accumulator >= app.FIXED_DT)
        {
            app.prev_map_state = app.map_state;
            app.prev_equip = app.equip;
            if (app.map_contract.active)
            {
                const bool c_confirm = app.tracker.menu.confirm || app.tracker.menu.back || app.tracker.pending_confirm
                                    || app.tracker.pending_jump || app.tracker.pending_dash || app.tracker.pending_ex;
                app.tracker.menu = {};
                app.tracker.pending_confirm = false;
                app.tracker.pending_jump = false;
                app.tracker.pending_dash = false;
                app.tracker.pending_ex = false;
                app.tracker.pending_weapon_switch = false;
                app.map_state.world_time += (float)app.FIXED_DT;
                if (app.map_state.world_time >= 3600.0f)
                    app.map_state.world_time -= 3600.0f;
                worldmap_contract_update(app.map_contract, c_confirm, (float)app.FIXED_DT, app.audio, app.map_assets, sfx_scale(app));
                app.accumulator -= app.FIXED_DT;
                app.did_step = true;
                continue;
            }
            if (app.map_obs_anim.active_gate >= 0)
            {
                app.tracker.menu = {};
                app.tracker.pending_confirm = false;
                app.tracker.pending_jump = false;
                app.tracker.pending_dash = false;
                app.tracker.pending_ex = false;
                app.tracker.pending_weapon_switch = false;
                app.map_state.world_time += (float)app.FIXED_DT;
                if (app.map_state.world_time >= 3600.0f)
                    app.map_state.world_time -= 3600.0f;
                worldmap_step_unlock_anim(app.map_obs_anim, app.map_state, app.audio, app.map_assets, (float)app.FIXED_DT, sfx_scale(app));
                app.accumulator -= app.FIXED_DT;
                app.did_step = true;
                continue;
            }
            if (app.equip.open)
            {
                const MenuInput emi = app.tracker.menu;
                app.tracker.menu = {};
                app.tracker.pending_confirm = false;
                app.tracker.pending_jump = false;
                app.tracker.pending_dash = false;
                app.tracker.pending_ex = false;
                app.tracker.pending_weapon_switch = false;
                const EquipAction ea = equip_menu_update(app.equip, emi, (float)app.FIXED_DT, app.audio, app.equip_assets, 0.85f * sfx_scale(app));
                if (ea == EQUIP_ACT_WEAPONS_CHANGED && app.active_save >= 0 && app.active_save < 3)
                {
                    SlotProgress &sp = app.profile_progress.slots[app.active_save];
                    slot_set_shots(sp, app.equip.shot_a, app.equip.shot_b);
                    sp.equipped_super = app.equip.super_art;
                    sp.equipped_charm = app.equip.charm;
                    autosave_progress(app);
                }
                const MapInput frozen = {};
                map_update_gated(&app.map_state, &frozen, (float)app.FIXED_DT, profile_unlocked_gates(current_progress(app)));
                app.accumulator -= app.FIXED_DT;
                app.did_step = true;
                continue;
            }
            const bool confirm = app.tracker.menu.confirm;
            const MenuInput mi = app.tracker.menu;
            app.tracker.menu = {};
            app.tracker.pending_confirm = false;
            app.tracker.pending_jump = false;
            app.tracker.pending_dash = false;
            app.tracker.pending_ex = false;
            app.tracker.pending_weapon_switch = false;
            const MapInput no_move = {};
            map_update_gated(&app.map_state, (app.map_card || app.map_dlg_open) ? &no_move : &minp, (float)app.FIXED_DT,
                             profile_unlocked_gates(current_progress(app)));
            worldmap_play_step_sfx(app.audio, app.map_assets, app.map_state);
            if (can_move && app.active_save >= 0 && app.active_save < 3 && app.map_state.world == 2 && app.map_state.hidden
                && !(app.profile_progress.slots[app.active_save].npc_flags & NPC_FLAG_W2_SHORTCUT))
            {
                app.profile_progress.slots[app.active_save].npc_flags |= NPC_FLAG_W2_SHORTCUT;
                autosave_progress(app);
            }
            if (can_move && app.active_save >= 0 && app.active_save < 3 && !profile_map_coin_taken(app.profile_progress.slots[app.active_save]) && map_at_hidden_coin(&app.map_state))
            {
                SlotProgress &sp = app.profile_progress.slots[app.active_save];
                profile_take_map_coin(sp);
                app.menu_state.slots[app.active_save].percent = compute_completion_percent(sp);
                autosave_progress(app);
                worldmap_notif_start(app.map_contract, MAP_NOTIF_COIN);
            }
            app.accumulator -= app.FIXED_DT;
            app.did_step = true;
            if (app.map_dlg_open && can_move)
            {
                if (mi.back)
                {
                    app.map_dlg_open = false;
                    app.map_dlg_pages = nullptr;
                    app.map_dlg_npc = MAP_NPC_NONE;
                    play_clip(app.audio, app.map_assets.sfx_card_confirm, 0.70f * sfx_scale(app));
                }
                else if (confirm)
                {
                    if (app.map_dlg_pages && app.map_dlg_page + 1 < app.map_dlg_count)
                    {
                        app.map_dlg_page++;
                        std::snprintf(app.map_dlg_body, sizeof(app.map_dlg_body), "%s", app.map_dlg_pages[app.map_dlg_page]);
                        play_clip(app.audio, app.map_assets.sfx_card_move, 0.70f * sfx_scale(app));
                    }
                    else
                    {
                        if (app.map_dlg_npc == MAP_NPC_APPLE && app.active_save >= 0 && app.active_save < 3
                            && (app.profile_progress.slots[app.active_save].map_flags & MAP_FLAG_MAC_COIN) == 0)
                        {
                            SlotProgress &sp = app.profile_progress.slots[app.active_save];
                            sp.map_flags |= MAP_FLAG_MAC_COIN;
                            sp.coins = static_cast<uint16_t>(sp.coins + 3);
                            app.menu_state.slots[app.active_save].percent = compute_completion_percent(sp);
                            autosave_progress(app);
                            worldmap_notif_start(app.map_contract, MAP_NOTIF_THREE_COINS);
                        }
                        else if (app.map_dlg_npc >= MAP_NPC_CIRCUSGIRL && app.active_save >= 0 && app.active_save < 3)
                        {
                            SlotProgress &sp = app.profile_progress.slots[app.active_save];
                            const IsleNpcOutcome o = isle_npc_finish(app.map_dlg_npc, sp);
                            if (o.dirty)
                            {
                                app.menu_state.slots[app.active_save].percent = compute_completion_percent(sp);
                                profile_sync_filters(app.menu_state, app.profile_progress);
                                autosave_progress(app);
                            }
                            if (o.play_barbershop)
                                music_open_stream(&app.audio, "assets/audio/bgm_barbershop.wav", 0.22f);
                            else if (o.music_changed)
                                music_open_stream(&app.audio, profile_piano_enabled(sp) ? "assets/audio/bgm_world3_piano.wav" : "assets/audio/bgm_world3.wav", 0.18f);
                            if (o.notif != 0)
                                worldmap_notif_start(app.map_contract, o.notif);
                        }
                        app.map_dlg_open = false;
                        app.map_dlg_pages = nullptr;
                        app.map_dlg_npc = MAP_NPC_NONE;
                        play_clip(app.audio, app.map_assets.sfx_card_confirm, 0.70f * sfx_scale(app));
                    }
                }
                continue;
            }
            const uint8_t entry_here = (can_move && !app.map_card && confirm) ? worldmap_entry_at(app.map_state) : 0;
            const uint8_t npc_here = (can_move && !app.map_card && entry_here == 0 && confirm) ? map_npc_at(&app.map_state) : 0;
            uint8_t entry = 0;
            if (npc_here != MAP_NPC_NONE)
            {
                play_clip(app.audio, app.map_assets.sfx_card_confirm, 0.80f * sfx_scale(app));
                app.map_dlg_open = true;
                app.map_dlg_page = 0;
                app.map_dlg_npc = npc_here;
                const SlotProgress &sp_ro = current_progress(app);
                if (npc_here == MAP_NPC_APPLE)
                {
                    std::snprintf(app.map_dlg_speaker, sizeof(app.map_dlg_speaker), "MAC");
                    const bool got = (sp_ro.map_flags & MAP_FLAG_MAC_COIN) != 0;
                    app.map_dlg_pages = got ? MAC_W1_GOTCOIN : MAC_W1_NOCOIN;
                    app.map_dlg_count = got ? 4 : 5;
                }
                else if (npc_here == MAP_NPC_CANTEEN)
                {
                    std::snprintf(app.map_dlg_speaker, sizeof(app.map_dlg_speaker), "CANTEEN HUGHES");
                    if (app.active_save >= 0 && app.active_save < 3)
                    {
                        SlotProgress &sp = app.profile_progress.slots[app.active_save];
                        const bool want_bomb = !sp.plane_bomb_unlocked;
                        const bool want_flag = (sp.map_flags & MAP_FLAG_CANTEEN_SPOKEN) == 0;
                        if (want_bomb || want_flag)
                        {
                            if (want_bomb)
                            {
                                sp.plane_bomb_unlocked = true;
                                app.pending_map_notif = MAP_NOTIF_CANTEEN;
                            }
                            sp.map_flags |= MAP_FLAG_CANTEEN_SPOKEN;
                            autosave_progress(app);
                        }
                    }
                    const bool post = sp_ro.shmup_tut_cleared;
                    app.map_dlg_pages = post ? CANTEEN_W1_POST : CANTEEN_W1_PRE;
                    app.map_dlg_count = post ? 7 : 2;
                }
                else if (npc_here == MAP_NPC_MONEYMAN)
                {
                    std::snprintf(app.map_dlg_speaker, sizeof(app.map_dlg_speaker), "QUINT");
                    const bool all_coins = (sp_ro.map_flags & MAP_FLAG_HIDDEN_COIN) != 0;
                    app.map_dlg_pages = all_coins ? QUINT_W1_COINS : QUINT_W1_STD;
                    app.map_dlg_count = all_coins ? 3 : 5;
                }
                else if (npc_here == MAP_NPC_AXEMAN)
                {
                    std::snprintf(app.map_dlg_speaker, sizeof(app.map_dlg_speaker), "CHIP");
                    const bool done = isle1_contracts_count(sp_ro) >= 5;
                    app.map_dlg_pages = done ? CHIP_W1_DONE : CHIP_W1_STD;
                    app.map_dlg_count = 4;
                }
                else if (npc_here == MAP_NPC_FISHGIRL)
                {
                    std::snprintf(app.map_dlg_speaker, sizeof(app.map_dlg_speaker), "ANGEL");
                    const bool post = sp_ro.mausoleum1_cleared;
                    app.map_dlg_pages = post ? ANGEL_W1_POST : ANGEL_W1_PRE;
                    app.map_dlg_count = post ? 4 : 6;
                }
                else
                {
                    const char *spkr = "";
                    const char *const *dlg_lines = nullptr;
                    int dlg_count = 0;
                    if (isle_npc_open(npc_here, sp_ro, spkr, dlg_lines, dlg_count, s_npc_dyn_buf, sizeof(s_npc_dyn_buf), s_npc_dyn_ptrs))
                    {
                        std::snprintf(app.map_dlg_speaker, sizeof(app.map_dlg_speaker), "%s", spkr);
                        app.map_dlg_pages = dlg_lines;
                        app.map_dlg_count = dlg_count;
                    }
                    else
                    {
                        app.map_dlg_open = false;
                        app.map_dlg_npc = MAP_NPC_NONE;
                    }
                }
                if (app.map_dlg_open && app.map_dlg_pages && app.map_dlg_count > 0)
                    std::snprintf(app.map_dlg_body, sizeof(app.map_dlg_body), "%s", app.map_dlg_pages[0]);
            }
            else if (entry_here != 0)
            {
                app.map_card = true;
                app.map_card_entry = entry_here;
                const uint8_t max_d = profile_expert_unlocked(current_progress(app)) ? 2 : 1;
                app.map_card_diff = std::min(app.last_card_diff[entry_here], max_d);
                app.map_card_t = 0.0f;
                play_clip(app.audio, app.map_assets.sfx_card_confirm, 0.85f * sfx_scale(app));
            }
            else if (app.map_card && can_move)
            {
                app.map_card_t += (float)app.FIXED_DT;
                const bool expert_ok = profile_expert_unlocked(current_progress(app));
                if (mi.back)
                {
                    app.map_card = false;
                    play_clip(app.audio, app.map_assets.sfx_card_back, 0.85f * sfx_scale(app));
                }
                else if (map_entry_has_difficulty(app.map_card_entry) && mi.left && app.map_card_diff > 0)
                {
                    app.map_card_diff--;
                    app.last_card_diff[app.map_card_entry] = app.map_card_diff;
                    play_clip(app.audio, app.map_assets.sfx_card_move, 0.85f * sfx_scale(app));
                }
                else if (map_entry_has_difficulty(app.map_card_entry) && mi.right && app.map_card_diff < (expert_ok ? 2 : 1))
                {
                    app.map_card_diff++;
                    app.last_card_diff[app.map_card_entry] = app.map_card_diff;
                    play_clip(app.audio, app.map_assets.sfx_card_move, 0.85f * sfx_scale(app));
                }
                else if (confirm && app.map_card_t > 0.25f)
                {
                    entry = app.map_card_entry;
                    app.level_difficulty = app.map_card_diff;
                    app.map_card = false;
                    play_clip(app.audio, app.map_assets.sfx_card_confirm, 0.85f * sfx_scale(app));
                }
            }
            if (entry != 0)
            {
                start_map_entry(app, entry);
                break;
            }
        }
        music_refill(&app.audio);
        draw_worldmap(app);
        return LOOP_CONTINUE;
    }
    return LOOP_NEXT;
}
