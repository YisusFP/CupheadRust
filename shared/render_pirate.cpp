// Render provisional (cajas de colores) de Captain Brineybeard (LEVEL_PIRATE) en PC.
#include "render_isle3_box.h"

void draw_pirate_world(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    using namespace isle3_box;
    g_cam_x = state.cam_x + state.shake_x;
    g_cam_y = state.shake_y;
    g_cam_zoom = 1.0f;

    set_color(r, 20, 52, 82);
    SDL_RenderClear(r);

    PirateView v = {};
    if (!pirate_view(&state, &v)) return;

    // Mar y muelle
    fill_rect(r, 0.0f, -310.0f, 800.0f, 70.0f, 28, 92, 138);
    fill_rect(r, -220.0f, -258.0f, 460.0f, 18.0f, 134, 88, 48);
    fill_rect(r, -220.0f, -242.0f, 460.0f, 3.0f, 192, 144, 86);

    // Barco (se balancea o se transforma en boca)
    const float by = -40.0f + v.bob;
    const bool fl = state.enemy.hit_flash > 0.0f;
    if (v.boat_stage == 0)
    {
        fill_rect(r, 470.0f, by, 180.0f, 190.0f, 118, 72, 38, 225);
        outline_rect(r, 470.0f, by, 180.0f, 190.0f, 210, 165, 108);
    }
    else
    {
        fill_rect(r, 460.0f, -45.0f, 195.0f, 210.0f, fl ? 255 : 152, fl ? 255 : 64, fl ? 255 : 54, 225);
        outline_rect(r, 460.0f, -45.0f, 195.0f, 210.0f, 255, 210, 140);
        if (v.uvula_on)
            fill_circle(r, v.uvula_x, v.uvula_y, 38.0f, fl ? 255 : 255, fl ? 255 : 120, fl ? 255 : 150);
    }

    // Pirata
    if (v.pirate_present)
    {
        const float py = -125.0f + v.bob + v.pirate_lift;
        fill_rect(r, 340.0f, py, 64.0f, 112.0f, fl ? 255 : 212, fl ? 255 : 74, fl ? 255 : 56, 235);
        outline_rect(r, 340.0f, py, 64.0f, 112.0f, 255, 230, 165);
    }

    // Laser del barco
    if (v.beam_half > 0.0f)
    {
        fill_rect(r, -510.0f, -64.86f, 1000.0f, v.beam_half, 255, 220, 64, 210);
        fill_rect(r, -510.0f, -64.86f, 1000.0f, v.beam_half * 0.45f, 255, 252, 230, 240);
    }

    // Barril colgante
    if (v.barrel_stage != 0)
    {
        fill_rect(r, v.barrel_x, v.barrel_y, 68.0f, 52.0f, 166, 112, 56, 235);
        outline_rect(r, v.barrel_x, v.barrel_y, 68.0f, 52.0f, 255, 224, 150);
    }

    // Tiburon (aleta o mordida)
    if (v.shark_stage == 1)
        fill_rect(r, v.shark_fin_x, -220.0f, 26.0f, 28.0f, 110, 138, 165, 220);
    else if (v.shark_stage >= 2)
        fill_rect(r, v.shark_x, -90.0f, 110.0f, 130.0f, 92, 128, 164, 210);

    // Calamar
    if (v.squid_stage != 0)
        fill_circle(r, v.squid_x, v.squid_y, 46.0f, 216, 156, 210, 225);

    // Perros
    for (size_t i = 0; i < PIRATE_N_DOGS; ++i)
    {
        const PirateDog &d = v.dogs[i];
        if (d.stage == 0) continue;
        fill_rect(r, d.x, d.y, 44.0f, 34.0f, 180, 126, 74, 230);
        outline_rect(r, d.x, d.y, 44.0f, 34.0f, 255, 230, 190);
    }

    draw_ground_player_and_fx(r, state, assets);

    auto draw_shots = [&](const PirateShot *arr, size_t n, float rad, uint8_t cr, uint8_t cg, uint8_t cb) {
        for (size_t i = 0; i < n; ++i)
        {
            if (arr[i].kind == 0) continue;
            const bool pk = arr[i].kind == 2;
            fill_circle(r, arr[i].x, arr[i].y, rad, pk ? 255 : cr, pk ? 92 : cg, pk ? 196 : cb, 240);
        }
    };
    draw_shots(v.bullets, PIRATE_N_BULLETS, 16.0f, 255, 196, 68);
    draw_shots(v.balls, PIRATE_N_BALLS, 38.0f, 80, 86, 98);
    draw_shots(v.shots, PIRATE_N_SHOTS, 24.0f, 255, 120, 64);
    draw_shots(v.blobs, PIRATE_N_BLOBS, 20.0f, 18, 16, 28);

    // Tinta en pantalla
    if (v.ink > 0.01f)
    {
        const uint8_t a = (uint8_t)std::min(200.0f, v.ink * 200.0f);
        set_color(r, 8, 8, 14, a);
        SDL_FRect full{0.0f, 0.0f, 1280.0f, 720.0f};
        SDL_RenderFillRectF(r, &full);
    }

    draw_bar(r, state.enemy.hp, state.enemy.max_hp, v.boat_stage ? 1 : 0, state.enemy.hit_flash, 224, 96, 64);
}
