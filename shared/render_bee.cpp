// Render provisional (cajas de colores) de Rumor Honeybottoms (LEVEL_BEE) en PC.
#include "render_isle3_box.h"

void draw_bee_world(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    using namespace isle3_box;
    g_cam_x = state.cam_x + state.shake_x;
    g_cam_y = state.shake_y;
    g_cam_zoom = 1.0f;

    set_color(r, 42, 28, 12);
    SDL_RenderClear(r);

    BeeView v = {};
    if (!bee_view(&state, &v)) return;

    // Fondo de panal y suelo de miel
    set_color(r, 64, 44, 18);
    for (float x = -700.0f; x <= 700.0f; x += 140.0f)
        SDL_RenderDrawLineF(r, to_screen_fx(x), 0.0f, to_screen_fx(x), 720.0f);
    fill_rect(r, 0.0f, -340.0f, 800.0f, 65.0f, 232, 168, 36, 235);
    fill_rect(r, 0.0f, -276.0f, 800.0f, 5.0f, 255, 224, 96);

    // Plataformas de la colmena
    for (uint8_t i = 0; i < v.n_platforms && i < BEE_MAX_PLATFORMS; ++i)
    {
        const BeePlatform &p = v.platforms[i];
        fill_rect(r, p.x, p.y - 10.0f, p.half_w, 10.0f, 198, 144, 34, 240);
        fill_rect(r, p.x, p.y - 2.0f, p.half_w, 3.0f, 255, 236, 130);
    }

    // Policia (fase 1)
    if (v.phase == 0)
    {
        fill_rect(r, v.guard_x, v.guard_y, 58.0f, 82.0f, state.enemy.hit_flash > 0.0f ? 255 : 228, state.enemy.hit_flash > 0.0f ? 255 : 186, state.enemy.hit_flash > 0.0f ? 255 : 44, 220);
        outline_rect(r, v.guard_x, v.guard_y, 58.0f, 82.0f, 255, 245, 190);
    }

    // Reina (fases 1-2)
    if (v.queen_act != 0)
    {
        const bool fl = state.enemy.hit_flash > 0.0f;
        fill_rect(r, v.queen_x, v.queen_y, 70.0f, 92.0f, fl ? 255 : 244, fl ? 255 : 196, fl ? 255 : 32, 210);
        outline_rect(r, v.queen_x, v.queen_y, 70.0f, 92.0f, 255, 240, 120);
    }
    if (v.body_on)
    {
        fill_rect(r, 0.0f, v.body_y, 260.0f, 28.0f, 180, 118, 28, 180);
        outline_rect(r, 0.0f, v.body_y, 260.0f, 28.0f, 255, 220, 100);
    }
    if (v.head_on)
    {
        fill_circle(r, 0.0f, v.head_y, 72.0f, 245, 190, 48, 200);
        outline_circle(r, 0.0f, v.head_y, 72.0f, 255, 240, 150);
    }

    // Avion (fase 3)
    if (v.phase >= 2 && v.plane_flight != 0)
    {
        const bool fl = state.enemy.hit_flash > 0.0f;
        fill_rect(r, v.plane_x, v.plane_y, 130.0f, 70.0f, fl ? 255 : 230, fl ? 255 : 172, fl ? 255 : 36, 225);
        outline_rect(r, v.plane_x, v.plane_y, 130.0f, 70.0f, 255, 245, 160);
    }

    draw_ground_player_and_fx(r, state, assets);

    // Proyectiles y piezas
    for (uint8_t i = 0; i < v.n_pieces && i < BEE_MAX_PIECES; ++i)
    {
        const BeePiece &p = v.pieces[i];
        const bool pk = p.pink != 0;
        if (p.kind == 9) // Saw (OBB)
        {
            fill_obb(r, p.x, p.y, p.r, p.h > 0.0f ? p.h : p.r, p.angle, 220, 224, 232, 235);
            continue;
        }
        uint8_t cr = pk ? 255 : 244, cg = pk ? 92 : 176, cb = pk ? 196 : 42;
        if (p.kind == 2 || p.kind == 3) { cr = 225; cg = 190; cb = 70; }
        else if (p.kind == 4) { cr = 180; cg = 110; cb = 240; }
        else if (p.kind == 6) { cr = 255; cg = 100; cb = 190; }
        else if (p.kind == 8) { cr = 255; cg = 130; cb = 60; }
        if (p.flash) { cr = 255; cg = 255; cb = 255; }
        fill_circle(r, p.x, p.y, p.r > 0.0f ? p.r : 12.0f, cr, cg, cb, 225);
        outline_circle(r, p.x, p.y, p.r > 0.0f ? p.r : 12.0f, 255, 250, 220, 220);
    }

    draw_bar(r, state.enemy.hp, state.enemy.max_hp, v.phase, state.enemy.hit_flash, 244, 192, 42);
}
