// Render provisional (cajas de colores) de Dr. Kahl's Robot (LEVEL_ROBOT) en PC.
#include "render_isle3_box.h"

void draw_robot_world(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    using namespace isle3_box;
    g_cam_x = state.shake_x;
    g_cam_y = state.shake_y;
    g_cam_zoom = 1.0f;

    set_color(r, 28, 34, 48);
    SDL_RenderClear(r);

    RobotView v = {};
    if (!robot_view(&state, &v)) return;

    // Fondo industrial
    set_color(r, 48, 56, 74);
    for (float x = -700.0f; x <= 700.0f; x += 160.0f)
        SDL_RenderDrawLineF(r, to_screen_fx(x), 0.0f, to_screen_fx(x), 720.0f);

    const bool fl = state.enemy.hit_flash > 0.0f;
    // Fase 1: cuerpo gigante + cabeza + pecho + escotilla + corazon + brazos
    if (v.stage == 0)
    {
        fill_rect(r, v.root_x + 40.0f, -20.0f, 150.0f, 240.0f, 92, 106, 124, 210);
        outline_rect(r, v.root_x + 40.0f, -20.0f, 150.0f, 240.0f, 195, 210, 228);
        if (v.head_alive)
            fill_circle(r, v.head_x, v.head_y, 72.0f, fl ? 255 : 228, fl ? 255 : 88, fl ? 255 : 64, 230);
        if (v.chest_alive)
            fill_rect(r, v.root_x - 70.0f, 10.0f, 52.0f, 62.0f, fl ? 255 : 230, fl ? 255 : 168, fl ? 255 : 54, 230);
        if (v.hatch_alive)
            fill_rect(r, v.root_x - 70.0f, -130.0f, 54.0f, 62.0f, fl ? 255 : 140, fl ? 255 : 196, fl ? 255 : 228, 230);
        if (v.heart_out)
            fill_circle(r, v.heart_x, v.heart_y, 46.0f, fl ? 255 : 255, fl ? 255 : 70, fl ? 255 : 110, 240);
        if (v.arms != 0)
            fill_rect(r, v.arms_x, v.arms_y, 64.0f, 44.0f, v.arms == 2 ? 236 : 168, v.arms == 2 ? 96 : 176, v.arms == 2 ? 96 : 192, 225);
        if (v.laser_warn)
            fill_obb(r, v.head_x - 420.0f, v.head_y, 420.0f, 16.0f, v.laser_deg, 255, 230, 64, 110);
        if (v.laser_on)
            fill_obb(r, v.head_x - 420.0f, v.head_y, 420.0f, 34.0f, v.laser_deg, 255, 76, 64, 225);
    }
    else
    {
        // Fase 2 (cabeza voladora) o Fase 3 (Dr. Kahl)
        if (v.heli_on || v.stage == 2)
        {
            const uint8_t cr = v.stage == 2 ? 236 : 168;
            const uint8_t cg = v.stage == 2 ? 96 : 128;
            const uint8_t cb = v.stage == 2 ? 72 : 210;
            fill_circle(r, v.heli_x, v.heli_y, 74.0f, fl ? 255 : cr, fl ? 255 : cg, fl ? 255 : cb, 230);
            outline_circle(r, v.heli_x, v.heli_y, 74.0f, 255, 240, 210);
        }
    }

    draw_plane_player(r, state, assets, state.x, state.y, 0, false, false);

    // Piezas
    for (uint8_t i = 0; i < v.n_pieces && i < ROBOT_MAX_PIECES; ++i)
    {
        const RobotPiece &p = v.pieces[i];
        if (p.pink)
        {
            fill_circle(r, p.x, p.y, 18.0f, 255, 92, 196, 240);
            continue;
        }
        switch (p.kind)
        {
        case 1: case 2: case 3: fill_circle(r, p.x, p.y, 14.0f, 244, 196, 72); break;
        case 4: fill_circle(r, p.x, p.y, 26.0f, 220, 72, 56); break;
        case 5: fill_circle(r, p.x, p.y, 72.0f, 255, 168, 48, 170); break;
        case 6: fill_rect(r, p.x, p.y, 22.0f, 22.0f, 152, 204, 244); break;
        case 7: fill_circle(r, p.x, p.y, 28.0f, 110, 228, 255); break;
        case 8: fill_circle(r, p.x, p.y, 10.0f, 255, 240, 120); break;
        case 9:
            fill_obb(r, p.x, p.y, 16.0f, 9.0f, p.deg, p.variant ? 245 : 78, p.variant ? 78 : 168, p.variant ? 92 : 255);
            break;
        case 10: fill_rect(r, p.x, p.y, 50.0f, 110.0f, 112, 124, 144, 230); break;
        default: break;
        }
    }

    draw_bar(r, state.enemy.hp, state.enemy.max_hp, v.stage, state.enemy.hit_flash, 120, 196, 248);
}
