// Render provisional (cajas de colores) de Sally Stageplay (LEVEL_SALLY) en PC.
#include "render_isle3_box.h"

void draw_sally_world(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    using namespace isle3_box;
    g_cam_x = state.cam_x + state.shake_x;
    g_cam_y = state.shake_y;
    g_cam_zoom = 1.0f;

    set_color(r, 52, 20, 32);
    SDL_RenderClear(r);

    SallyView v = {};
    if (!sally_view(&state, &v)) return;

    // Escenario y suelo (y = -247)
    fill_rect(r, 0.0f, -305.0f, 800.0f, 58.0f, 108, 68, 46);
    fill_rect(r, 0.0f, -248.0f, 800.0f, 3.0f, 212, 168, 106);

    // Querubines (plataformas colgantes)
    for (int i = 0; i < 2; ++i)
    {
        const float cx = (i == 0) ? -340.0f : 340.0f;
        fill_rect(r, cx, v.cupid_y[i], 70.0f, 12.0f, 236, 208, 168, 220);
    }

    const bool fl = v.hit_flash > 0.0f;
    // Sally (fases 1-2)
    if (v.sally_visible)
    {
        fill_rect(r, v.x, v.y, 48.0f, 86.0f, fl ? 255 : 238, fl ? 255 : 112, fl ? 255 : 158, v.vulnerable ? 235 : 150);
        outline_rect(r, v.x, v.y, 48.0f, 86.0f, 255, 235, 245);
    }
    if (v.stage == 0)
        fill_rect(r, v.groom_x, -165.0f, 40.0f, 76.0f, 112, 124, 152, 215);

    // Diosa / Angel (fases 3-4)
    if (v.angel_phase != 0)
    {
        fill_rect(r, v.angel_x, v.angel_y, 78.0f, 112.0f, fl ? 255 : 244, fl ? 255 : 224, fl ? 255 : 140, 220);
        outline_rect(r, v.angel_x, v.angel_y, 78.0f, 112.0f, 255, 248, 210);
    }
    if (v.husband_on)
        fill_rect(r, v.husband_x, v.husband_y, 42.0f, 78.0f, 152, 178, 212, 220);

    // Telon
    if (v.curtain > 0.0f)
    {
        const uint8_t a = (uint8_t)std::min(210.0f, v.curtain * 200.0f);
        set_color(r, 128, 20, 36, a);
        SDL_FRect full{0.0f, 0.0f, 1280.0f, 720.0f};
        SDL_RenderFillRectF(r, &full);
    }

    draw_ground_player_and_fx(r, state, assets);

    // Piezas
    for (uint16_t i = 0; i < v.n_pieces && i < SALLY_MAX_PIECES; ++i)
    {
        const SallyPiece &p = v.pieces[i];
        const float hw = p.half_w > 0.0f ? p.half_w : 18.0f;
        const float hh = p.half_h > 0.0f ? p.half_h : 18.0f;
        uint8_t cr = p.pink ? 255 : 240, cg = p.pink ? 92 : 182, cb = p.pink ? 196 : 92;
        if (p.kind == 14) { cr = p.pink ? 255 : 182; cg = p.pink ? 110 : 124; cb = p.pink ? 196 : 96; }
        else if (p.warning) { cr = 240; cg = 220; cb = 96; }
        const uint8_t ca = p.warning ? 120 : 225;
        fill_rect(r, p.x, p.y, hw, hh, cr, cg, cb, ca);
        outline_rect(r, p.x, p.y, hw, hh, 255, 245, 230, 220);
    }

    draw_bar(r, v.hp, v.max_hp, v.stage, v.hit_flash, 238, 112, 168);
}
