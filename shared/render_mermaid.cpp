// Render provisional (cajas de colores) de Cala Maria (LEVEL_MERMAID) en PC.
#include "render_isle3_box.h"

void draw_mermaid_world(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    using namespace isle3_box;
    g_cam_x = state.shake_x;
    g_cam_y = state.shake_y;
    g_cam_zoom = 1.0f;

    set_color(r, 16, 62, 86);
    SDL_RenderClear(r);

    MermaidView v = {};
    if (!mermaid_view(&state, &v)) return;

    // Fondo marino y superficie
    fill_rect(r, 0.0f, -260.0f, 800.0f, 110.0f, 14, 48, 72);
    fill_rect(r, 0.0f, -150.0f, 800.0f, 4.0f, 96, 198, 224, 180);

    const bool fl = v.hit_flash > 0.0f;
    // Sirena (fase 1)
    if (v.queen_act != 0 && v.merdusa_act == 0 && v.head_act == 0)
    {
        fill_rect(r, v.x, v.y, 118.0f, 190.0f, fl ? 255 : 108, fl ? 255 : 196, fl ? 255 : 228, 220);
        outline_rect(r, v.x, v.y, 118.0f, 190.0f, 220, 248, 255);
    }
    // Merdusa (fase 2)
    if (v.merdusa_act != 0)
    {
        fill_rect(r, v.merdusa_x, v.merdusa_y, 112.0f, 170.0f, fl ? 255 : 96, fl ? 255 : 180, fl ? 255 : 148, 225);
        outline_rect(r, v.merdusa_x, v.merdusa_y, 112.0f, 170.0f, 210, 255, 220);
    }
    // Cabeza de cueva (fase 3)
    if (v.head_act != 0)
    {
        fill_circle(r, v.head_x, v.head_y, 108.0f, fl ? 255 : 112, fl ? 255 : 184, fl ? 255 : 162, 230);
        outline_circle(r, v.head_x, v.head_y, 108.0f, 220, 255, 230);
    }
    if (v.body_on)
        fill_rect(r, v.body_x, v.body_y, 90.0f, 110.0f, 84, 152, 168, 175);
    // Criaturas
    if (v.seahorse_st != 0)
        fill_rect(r, v.seahorse_x, v.seahorse_y, 44.0f, 80.0f, 244, 178, 72, 225);
    if (v.turtle_st != 0)
        fill_circle(r, v.turtle_x, v.turtle_y, 56.0f, 92, 168, 96, 225);

    if (v.zapping)
        fill_rect(r, 0.0f, v.plane_y, 680.0f, 32.0f, 235, 255, 110, 110);

    draw_plane_player(r, state, assets, v.plane_x, v.plane_y, v.plane_anim, v.plane_shrunk != 0, v.plane_hidden != 0);

    // Piezas
    for (uint8_t i = 0; i < v.n_pieces && i < MERMAID_MAX_PIECES; ++i)
    {
        const MermaidPiece &p = v.pieces[i];
        uint8_t cr = p.pink ? 255 : 232, cg = p.pink ? 92 : 172, cb = p.pink ? 196 : 96;
        if (p.kind == 32) { cr = p.pink ? 255 : 120; cg = p.pink ? 96 : 210; cb = p.pink ? 196 : 196; }
        else if (p.kind == 33) { cr = 136; cg = 236; cb = 148; }
        else if (p.kind >= 34) { cr = 112; cg = 228; cb = 255; }
        if (p.flash) { cr = 255; cg = 255; cb = 255; }
        fill_rect(r, p.x, p.y, std::max(6.0f, p.half_w), std::max(6.0f, p.half_h), cr, cg, cb, 225);
    }

    draw_bar(r, v.hp, v.max_hp, v.stage, v.hit_flash, 92, 208, 224);
}
