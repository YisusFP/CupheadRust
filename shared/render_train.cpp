// Render provisional (cajas de colores) de Phantom Express (LEVEL_TRAIN) en PC.
#include "render_isle3_box.h"

void draw_train_world(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    using namespace isle3_box;
    g_cam_x = state.cam_x + state.shake_x;
    g_cam_y = state.shake_y;
    g_cam_zoom = 1.0f;

    set_color(r, 22, 18, 36);
    SDL_RenderClear(r);

    TrainView v = {};
    if (!train_view(&state, &v)) return;

    // Vias y vagon plataforma
    fill_rect(r, 0.0f, -315.0f, 800.0f, 50.0f, 38, 34, 48);
    fill_rect(r, v.cart_x, v.cart_y - 25.0f, 128.0f, 16.0f, 118, 126, 148, 240);
    fill_rect(r, v.cart_x, v.cart_y - 12.0f, 128.0f, 4.0f, 200, 210, 232);
    if (v.valves_on)
    {
        fill_circle(r, v.cart_x - 102.0f, v.cart_y + 10.0f, 18.0f, 255, 92, 196);
        fill_circle(r, v.cart_x + 102.0f, v.cart_y + 10.0f, 18.0f, 255, 92, 196);
    }

    // Locomotora (fase 4)
    if (v.engine_on)
    {
        fill_rect(r, v.engine_x, -20.0f, 210.0f, 200.0f, 74, 82, 102, 225);
        outline_rect(r, v.engine_x, -20.0f, 210.0f, 200.0f, 182, 200, 232);
    }

    const bool fl = v.hit_flash > 0.0f;
    // Piezas
    for (uint8_t i = 0; i < v.n_pieces && i < TRAIN_MAX_PIECES; ++i)
    {
        const TrainPiece &p = v.pieces[i];
        uint8_t cr = 160, cg = 224, cb = 196, ca = p.warning ? 115 : 225;
        if (p.pink) { cr = 255; cg = 92; cb = 196; ca = 240; }
        else if (p.kind == 1) { cr = 112; cg = 232; cb = 192; }
        else if (p.kind == 2) { cr = 235; cg = 245; cb = 225; }
        else if (p.kind == 3) { cr = 238; cg = 132; cb = 44; }
        else if (p.kind == 5 || p.kind == 6) { cr = 220; cg = 226; cb = 236; }
        else if (p.kind == 7 || p.kind == 8) { cr = 152; cg = 196; cb = 244; }
        else if (p.kind == 9) { cr = 128; cg = 224; cb = 248; }
        else if (p.kind == 11) { cr = 255; cg = 72; cb = 104; }
        else if (p.kind == 13) { cr = 255; cg = 148; cb = 48; }
        else if (p.kind == 14) { cr = 244; cg = 96; cb = 72; }
        if (fl && (p.kind == 1 || p.kind == 5 || p.kind == 7 || p.kind == 11)) { cr = 255; cg = 255; cb = 255; }
        fill_rect(r, p.x, p.y, std::max(6.0f, p.half_w), std::max(6.0f, p.half_h), cr, cg, cb, ca);
        outline_rect(r, p.x, p.y, std::max(6.0f, p.half_w), std::max(6.0f, p.half_h), 240, 248, 255, 210);
    }

    draw_ground_player_and_fx(r, state, assets);
    draw_bar(r, v.hp, v.max_hp, v.stage, v.hit_flash, 112, 232, 192);
}
