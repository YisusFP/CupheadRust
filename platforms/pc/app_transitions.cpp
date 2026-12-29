// Transiciones entre escenas (fundido, iris, reloj de arena) y vuelta al mapa.
#include "app.h"
#include <algorithm>
#include <cstdio>
#include <cstring>

void start_transition(App &app, AppMode next_m, uint8_t spawn_m, float out_dur, uint8_t in_kind, bool out_iris)
{
    app.trans.phase = (out_dur > 0.001f) ? (out_iris ? SceneTrans::OUT_IRIS : SceneTrans::OUT_FADE) : SceneTrans::LOAD_IN;
    app.trans.next_mode = next_m;
    app.trans.next_spawn = spawn_m;
    app.trans.in_kind = in_kind;
    app.trans.t = 0.0f;
    app.trans.dur = (out_dur > 0.001f) ? out_dur : 0.40f;
    app.trans.load_anim_t = 0.0f;
    app.trans.plain = false;
    app.paused = false;
    app.menu_state.in_pause = false;
}

// Map.CreatePlayers: el jugador aparece en MapData.playerOnePosition (guardada al activar un nivel).
void restore_map_position(App &app)
{
    if (app.active_save < 0 || app.active_save >= 3)
        return;
    SlotProgress &p = app.profile_progress.slots[app.active_save];
    if (profile_map_world(p) != 1)
    {
        map_init_world(&app.map_state, app.seed, profile_map_world(p));
        float px, py;
        if (profile_map_position(p, px, py))
            map_place_player(&app.map_state, px, py);
        return;
    }
    if (app.map_state.world != 1)
        map_init(&app.map_state, app.seed);
    if (p.map_valid)
    {
        float px = (float)p.map_x_cm / 100.0f;
        float py = (float)p.map_y_cm / 100.0f;
        // Partidas viejas guardaban el interior de tienda/mausoleo/blueprint/dado y encerraban al jugador.
        static const struct { uint8_t id; float ox, oy; } TRAPPED[4] = {
            {MAP_ENTRY_SHOP, 0.85f, -1.26f},
            {MAP_ENTRY_MAUSOLEUM, 10.72f, -6.33f},
            {MAP_ENTRY_SHMUP_TUT, 6.71f, 7.91f},
            {MAP_ENTRY_DIE_HOUSE, 17.25f, -2.72f},
        };
        for (const auto &tr : TRAPPED)
        {
            const float dx = px - tr.ox;
            const float dy = py - tr.oy;
            if (dx * dx + dy * dy <= 0.45f * 0.45f)
            {
                float rx = px, ry = py;
                if (map_entry_return_pos(tr.id, &rx, &ry))
                {
                    px = rx;
                    py = ry;
                    p.map_x_cm = (int16_t)std::lround(rx * 100.0f);
                    p.map_y_cm = (int16_t)std::lround(ry * 100.0f);
                    autosave_progress(app);
                }
                break;
            }
        }
        map_place_player(&app.map_state, px, py);
    }
    else if (p.root_pack_cleared)
        map_spawn_at_root_pack(&app.map_state); // partidas viejas sin posicion guardada
}

// Cambia de isla y deja al jugador donde llega. Las compuertas de la otra isla no se animan: ya estaban abiertas.
void travel_to_island(App &app)
{
    const uint8_t world = app.pending_island;
    app.pending_island = 0;
    if (app.active_save >= 0 && app.active_save < 3)
    {
        profile_travel(app.menu_state.slots[app.active_save], app.profile_progress.slots[app.active_save], world);
        autosave_progress(app);
        restore_map_position(app);
    }
    else
    {
        const uint8_t from = profile_map_world(app.no_progress);
        if (from != 1)
            profile_set_map_position(app.no_progress, app.map_state.x, app.map_state.y); // esa isla ya se visito
        app.no_progress.map_world = world;
        map_init_world(&app.map_state, app.seed, world);
        float x, y; // de regreso se aparece en la otra casa del dado
        const uint8_t door = world == 3 ? MAP_ENTRY_HELL_GATE : world == 2 ? MAP_ENTRY_DIE_HOUSE_2 : MAP_ENTRY_DIE_HOUSE;
        if (world < from && map_entry_return_pos(door, &x, &y))
            map_place_player(&app.map_state, x, y);
    }
    app.map_obs_anim = {};
    app.map_obs_anim.active_gate = -1;
    app.map_obs_anim.seen_gates = profile_unlocked_gates(current_progress(app));
}

void enter_worldmap(App &app, bool start_iris)
{
    app.map_card = false;
    app.map_dlg_open = false;
    app.map_dlg_pages = nullptr;
    app.map_dlg_page = 0;
    app.map_dlg_count = 0;
    app.map_dlg_npc = MAP_NPC_NONE;
    if (((app.mode == MODE_LEVEL || app.mode == MODE_SLIME || app.mode == MODE_FROGS || app.mode == MODE_BLIMP || app.mode == MODE_FLOWER || app.mode == MODE_FOREST || app.mode == MODE_TREE || app.mode == MODE_MAUSOLEUM || app.mode == MODE_SHMUP_TUTORIAL || app.mode == MODE_DICE_GATE || isle2_level_of(app.mode) != ISLE2_NONE || isle3_level_of(app.mode) != ISLE3_NONE || app.mode == MODE_PALACE || isle4_level_of(app) != ISLE4_NONE) && app.level_from_map) || app.mode == MODE_HOUSE || app.mode == MODE_TUTORIAL || app.mode == MODE_SHOP)
        restore_map_position(app);
    if (app.pending_island != 0)
        travel_to_island(app);
    if (app.map_dlg_pending_toast)
    {
        app.map_dlg_pending_toast = false;
        std::snprintf(app.map_dlg_speaker, sizeof(app.map_dlg_speaker), "%s", app.map_toast_speaker);
        std::snprintf(app.map_dlg_body, sizeof(app.map_dlg_body), "%s", app.map_toast_body);
        app.map_dlg_open = true;
    }
    if (app.active_save >= 0 && app.active_save < 3)
    {
        bool changed = false;
        const uint8_t world = profile_map_world(app.profile_progress.slots[app.active_save]);
        if (app.menu_state.slots[app.active_save].world != world)
        {
            app.menu_state.slots[app.active_save].world = world;
            changed = true;
        }
        const uint8_t next_pct = compute_completion_percent(app.profile_progress.slots[app.active_save]);
        if (app.menu_state.slots[app.active_save].percent != next_pct)
        {
            app.menu_state.slots[app.active_save].percent = next_pct;
            changed = true;
        }
        if (changed)
            autosave_progress(app);
    }
    enter_mode(app, MODE_WORLDMAP);
    if (app.pending_contract_boss < 0)
        worldmap_begin_unlock_check(app.map_obs_anim, app.map_state, profile_unlocked_gates(current_progress(app)));
    if (start_iris)
    {
        app.trans.phase = SceneTrans::IN_IRIS;
        app.trans.t = 0.0f;
        app.trans.dur = 0.6666667f;
    }
}

void draw_hourglass_screen(App &app, float anim_t, float icon_alpha)
{
    SDL_SetRenderTarget(app.renderer, nullptr);
    SDL_SetRenderDrawBlendMode(app.renderer, SDL_BLENDMODE_NONE);
    SDL_SetRenderDrawColor(app.renderer, 0, 0, 0, 255);
    SDL_RenderClear(app.renderer);
    if (icon_alpha > 0.005f)
    {
        const int fidx = ((int)(anim_t * 24.0f)) % HGLASS_FRAME_COUNT;
        const SpriteFrame &f = HGLASS_FRAMES[fidx];
        SDL_Texture *tex = (f.page >= 0 && f.page < HGLASS_ATLAS_PAGES) ? app.hourglass_pages[f.page].tex : nullptr;
        if (tex)
        {
            const float sc = 0.99766123f;
            const float cx = 1280.0f - 123.2f; // Scene_Loader.prefab Icon bottom-right anchor
            const float cy = 720.0f - 194.7f;
            const SDL_Rect src = {f.x, f.y, f.w, f.h};
            const SDL_FRect dst = {cx + (float)f.ox * sc, cy + (float)f.oy * sc, (float)f.w * sc, (float)f.h * sc};
            const Uint8 a = (Uint8)std::max(0, std::min(255, (int)(icon_alpha * 255.0f)));
            SDL_SetTextureAlphaMod(tex, a);
            SDL_RenderCopyF(app.renderer, tex, &src, &dst);
            SDL_SetTextureAlphaMod(tex, 255);
        }
    }
    film_grain_draw(app.renderer);
    SDL_RenderPresent(app.renderer);
}
