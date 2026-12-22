// Render provisional (cajas de colores) de Werner Werman (LEVEL_MOUSE) en PC.
#include "render_isle3_box.h"

void draw_mouse_world(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    using namespace isle3_box;
    g_cam_x = state.cam_x + state.shake_x;
    g_cam_y = state.shake_y;
    g_cam_zoom = 1.0f;

    set_color(r, 38, 30, 26);
    SDL_RenderClear(r);

    MouseView v = {};
    if (!mouse_view(&state, &v)) return;

    // Suelo de madera (y = -265)
    fill_rect(r, 0.0f, -315.0f, 800.0f, 50.0f, 96, 66, 44);
    fill_rect(r, 0.0f, -266.0f, 800.0f, 3.0f, 168, 124, 84);

    if (v.shelf)
    {
        fill_rect(r, 0.0f, -72.0f, 140.0f, 10.0f, 180, 148, 92, 235);
        fill_rect(r, 0.0f, -64.0f, 140.0f, 3.0f, 240, 214, 148);
    }

    // Piezas atras del jugador
    for (uint8_t i = 0; i < v.n_pieces && i < MOUSE_MAX_PIECES; ++i)
    {
        const MousePiece &p = v.pieces[i];
        const bool fl = v.hit_flash > 0.0f && (p.roles & 1);
        uint8_t cr = 180, cg = 160, cb = 140, ca = 215;
        if (p.pink) { cr = 255; cg = 92; cb = 196; ca = 240; }
        else if (p.kind == 1 || p.kind == 2 || p.kind == 3) { cr = 128; cg = 138; cb = 152; }
        else if (p.kind == 4) { cr = 255; cg = 146; cb = 44; }
        else if (p.kind == 5) { cr = 220; cg = 226; cb = 236; }
        else if (p.kind == 6 || p.kind == 7) { cr = 192; cg = 112; cb = 64; }
        else if (p.kind == 8) { cr = 150; cg = 225; cb = 240; ca = 200; }
        else if (p.kind == 9) { cr = 240; cg = 210; cb = 82; }
        else if (p.kind == 10 || p.kind == 11 || p.kind == 12) { cr = 232; cg = 72; cb = 68; }
        else if (p.kind == 13 || p.kind == 14 || p.kind == 15) { cr = 248; cg = 196; cb = 74; }
        else if (p.kind == 16) { cr = 140; cg = 98; cb = 62; }
        if (fl) { cr = 255; cg = 255; cb = 255; }
        if (p.circle)
        {
            fill_circle(r, p.x, p.y, p.half_w, cr, cg, cb, ca);
            outline_circle(r, p.x, p.y, p.half_w, 245, 240, 230, 220);
        }
        else
        {
            fill_rect(r, p.x, p.y, p.half_w, p.half_h, cr, cg, cb, ca);
            outline_rect(r, p.x, p.y, p.half_w, p.half_h, 245, 240, 230, 220);
        }
    }

    draw_ground_player_and_fx(r, state, assets);
    draw_bar(r, v.hp, v.max_hp, v.phase, v.hit_flash, 198, 126, 76);
}
