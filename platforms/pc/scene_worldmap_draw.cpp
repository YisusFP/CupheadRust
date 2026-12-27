// Mapa de la isla: dibujo del cuadro y entrada a la escena elegida.
#include "app.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

// MapLevelLoader.Activate: guarda la posicion de regreso y lanza la transicion a la escena de la entrada.
void start_map_entry(App &app, uint8_t entry)
{
    // MapLevelLoader.Activate: guarda la posicion de regreso (loader + returnPositions)
    float rx = 0.0f, ry = 0.0f;
    if (app.active_save >= 0 && app.active_save < 3 && map_entry_return_pos(entry, &rx, &ry))
    {
        profile_set_map_position(app.profile_progress.slots[app.active_save], rx, ry);
        autosave_progress(app);
    }
    if (entry == MAP_ENTRY_HOUSE)
    {
        start_transition(app, MODE_HOUSE, 2, 0.6666667f, 2, true);
        return;
    }
    if (map_entry_is_shop(entry))
    {
        start_transition(app, MODE_SHOP, 0, 0.6666667f, 2, true);
        return;
    }
    if (entry == MAP_ENTRY_DIE_HOUSE_1)
    {
        // MapSceneLoader: la casa del dado de la isla 2 lleva directo a la isla 1, sin pasar por King Dice.
        app.pending_island = 1;
        start_transition(app, MODE_WORLDMAP, 0, 0.6666667f, 2, true);
        return;
    }
    app.level_from_map = true;
    AppMode target_mode = (entry == MAP_ENTRY_SLIME)     ? MODE_SLIME
                        : (entry == MAP_ENTRY_FROGS)     ? MODE_FROGS
                        : (entry == MAP_ENTRY_BLIMP)     ? MODE_BLIMP
                        : (entry == MAP_ENTRY_FLOWER)    ? MODE_FLOWER
                        : (entry == MAP_ENTRY_FOREST)    ? MODE_FOREST
                        : (entry == MAP_ENTRY_TREE)      ? MODE_TREE
                        : (entry == MAP_ENTRY_MAUSOLEUM) ? MODE_MAUSOLEUM
                        : (entry == MAP_ENTRY_SHMUP_TUT) ? MODE_SHMUP_TUTORIAL
                        : (entry == MAP_ENTRY_DIE_HOUSE) ? MODE_DICE_GATE
                        : (entry == MAP_ENTRY_BARONESS)  ? MODE_BARONESS
                        : (entry == MAP_ENTRY_DJIMMI)    ? MODE_DJIMMI
                        : (entry == MAP_ENTRY_CLOWN)     ? MODE_CLOWN
                        : (entry == MAP_ENTRY_GRIM)      ? MODE_GRIM
                        : (entry == MAP_ENTRY_WALLY)     ? MODE_WALLY
                        : (entry == MAP_ENTRY_CIRCUS)    ? MODE_CIRCUS
                        : (entry == MAP_ENTRY_FUNHOUSE)  ? MODE_FUNHOUSE
                                                         : MODE_LEVEL;
    start_transition(app, target_mode, 0, 0.6666667f, 2, true);
    return;
}

void render_island(App &app, const MapState &ms)
{
    const SlotProgress &progress = current_progress(app);
    if (ms.world == 2)
    {
        const Isle2Progress &q = progress.isle2;
        const MapWorld2View view = {q.cleared, q.contracts, q.expert, q.grade, q.hidden_coin, false};
        worldmap_render_world2(app.renderer, ms, app.map_assets, view, &app.map_obs_anim, app.show_debug, false);
        return;
    }
    worldmap_render(app.renderer, ms, app.map_assets, app.shared_grain.tex, app.show_debug, false,
                    progress.root_pack_cleared, progress.slime_cleared,
                    progress.best_root_pack_grade, progress.best_slime_grade,
                    progress.frogs_cleared, progress.best_frogs_grade,
                    progress.blimp_cleared, progress.best_blimp_grade,
                    progress.flower_cleared, progress.best_flower_grade,
                    (progress.map_flags & MAP_FLAG_HIDDEN_COIN) != 0,
                    progress.forest_cleared, progress.tree_cleared,
                    profile_isle1_unlocked_gates(progress),
                    progress.best_forest_grade ? progress.best_forest_grade : ((progress.forest_coins == 31u) ? 10 : 1),
                    progress.best_tree_grade ? progress.best_tree_grade : ((progress.tree_coins == 31u) ? 10 : 1),
                    &app.map_obs_anim,
                    progress.contracts_mask, progress.expert_mask,
                    progress.mausoleum1_cleared,
                    isle1_contracts_count(progress) >= 5 || progress.die_house_cleared);
}

// Dibujo del mapa (interpolado entre ticks) con la tarjeta, el equipo, los dialogos y los contratos encima.
void draw_worldmap(App &app)
{
    if (app.did_step || app.first_frame || app.trans.phase != SceneTrans::NONE || app.high_hz_vsync)
    {
        const float ra = app.high_hz_vsync ? std::max(0.0f, std::min(1.0f, (float)(app.accumulator / app.FIXED_DT))) : 1.0f;
        MapState map_render_st = app.map_state;
        EquipMenuState equip_render_st = app.equip;
        if (ra < 0.999f)
        {
            map_render_st.x = render_lerp_pos(app.prev_map_state.x, app.map_state.x, ra, 2.0f);
            map_render_st.y = render_lerp_pos(app.prev_map_state.y, app.map_state.y, ra, 2.0f);
            map_render_st.cam_x = render_lerp_pos(app.prev_map_state.cam_x, app.map_state.cam_x, ra, 2.0f);
            map_render_st.cam_y = render_lerp_pos(app.prev_map_state.cam_y, app.map_state.cam_y, ra, 2.0f);
            if (app.map_state.world_time >= app.prev_map_state.world_time)
                map_render_st.world_time = app.prev_map_state.world_time + (app.map_state.world_time - app.prev_map_state.world_time) * ra;
            for (int i = 0; i < MAX_MAP_DUST; ++i)
            {
                if (app.map_state.dust[i].active && app.prev_map_state.dust[i].active)
                {
                    map_render_st.dust[i].x = render_lerp_pos(app.prev_map_state.dust[i].x, app.map_state.dust[i].x, ra, 2.0f);
                    map_render_st.dust[i].y = render_lerp_pos(app.prev_map_state.dust[i].y, app.map_state.dust[i].y, ra, 2.0f);
                    map_render_st.dust[i].anim_time = app.prev_map_state.dust[i].anim_time + (app.map_state.dust[i].anim_time - app.prev_map_state.dust[i].anim_time) * ra;
                    map_render_st.dust[i].scale = app.prev_map_state.dust[i].scale + (app.map_state.dust[i].scale - app.prev_map_state.dust[i].scale) * ra;
                    map_render_st.dust[i].alpha = app.prev_map_state.dust[i].alpha + (app.map_state.dust[i].alpha - app.prev_map_state.dust[i].alpha) * ra;
                }
            }
            if (app.equip.open && app.prev_equip.open)
            {
                equip_render_st.pos_y = app.prev_equip.pos_y + (app.equip.pos_y - app.prev_equip.pos_y) * ra;
                equip_render_st.roll = app.prev_equip.roll + (app.equip.roll - app.prev_equip.roll) * ra;
                equip_render_st.rot = app.prev_equip.rot + (app.equip.rot - app.prev_equip.rot) * ra;
                if (app.equip.anim_t >= app.prev_equip.anim_t)
                    equip_render_st.anim_t = app.prev_equip.anim_t + (app.equip.anim_t - app.prev_equip.anim_t) * ra;
            }
        }
        const SlotProgress &progress = current_progress(app);
        present_with_fx(app, [&]() {
            render_island(app, map_render_st);
        }, [&]() {
            worldmap_draw_coin_hud(app.renderer, app.map_assets, progress.coins,
                                   map_render_st.world == 2 ? isle2_contracts_count(progress) : isle1_contracts_count(progress),
                                   map_render_st.world_time);
            if (app.map_dlg_open)
                worldmap_draw_dialogue(app.renderer, map_render_st, app.map_assets, app.map_dlg_npc, app.map_dlg_speaker, app.map_dlg_body, map_render_st.world_time,
                                       isle1_contracts_count(progress) >= 5 || progress.die_house_cleared);
            else if (app.map_card)
            {
                const SlotProgress &cp = current_progress(app);
                const uint8_t card_coins = app.map_card_entry == MAP_ENTRY_FOREST ? cp.forest_coins
                                         : app.map_card_entry == MAP_ENTRY_TREE   ? cp.tree_coins
                                         : app.map_card_entry == MAP_ENTRY_CIRCUS ? cp.isle2.coins[0]
                                         : app.map_card_entry == MAP_ENTRY_FUNHOUSE ? cp.isle2.coins[1]
                                                                              : 0;
                worldmap_draw_difficulty_card(app.renderer, app.map_assets, app.map_card_entry, app.map_card_diff, profile_expert_unlocked(cp), app.map_card_t, card_coins);
            }
            else if (app.trans.phase != SceneTrans::OUT_FADE && app.trans.phase != SceneTrans::OUT_IRIS && !equip_render_st.open && !app.map_contract.active)
                worldmap_draw_entry_prompt(app.renderer, map_render_st, app.map_assets);
            if (equip_render_st.open)
                equip_menu_render(app.renderer, equip_render_st, app.equip_assets,
                                  app.active_save >= 0 && app.active_save < 3 && app.menu_state.slots[app.active_save].is_mugman,
                                  &progress);
            if (app.map_contract.active)
                worldmap_draw_contract(app.renderer, app.map_contract, app.map_assets, &app.equip_assets);
        });
        app.first_frame = false;
    }
    else
    {
        pace_idle_frame(app);
    }
}

