// Render provisional (cajas/colliders reales) de Funhouse Frazzle y Perilous Piers en PC.
#include "render_isle3_box.h"

namespace
{
void draw_rg_shapes(SDL_Renderer *r, const float (*shapes)[6], uint32_t n)
{
    using namespace isle3_box;
    for (uint32_t i = 0; i < n; ++i)
    {
        const int kind = (int)shapes[i][0];
        const float x = shapes[i][1], y = shapes[i][2];
        const float a = shapes[i][3], b = shapes[i][4], ang = shapes[i][5] * (180.0f / PI_F); // el core da radianes
        // Convencion de los run and guns (*_debug_shapes): 5 suelo o plataforma, 11 pared o techo, 12 dano, 13 lo demas
        uint8_t cr = 96, cg = 200, cb = 120, ca = 220;
        if (kind == 5) { cr = 198; cg = 166; cb = 82; ca = 235; }
        else if (kind == 11) { cr = 110; cg = 96; cb = 92; ca = 200; }
        else if (kind == 12) { cr = 236; cg = 86; cb = 72; ca = 220; }
        if (b <= 0.0f && a > 0.0f && kind != 11)
            fill_circle(r, x, y, std::max(4.0f, a), cr, cg, cb, ca);
        else if (std::fabs(ang) > 0.5f)
            fill_obb(r, x, y, std::max(3.0f, a), std::max(3.0f, b), ang, cr, cg, cb, ca);
        else
            fill_rect(r, x, y, std::max(3.0f, a), std::max(3.0f, b), cr, cg, cb, ca);
    }
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
}

void draw_rg_hud(SDL_Renderer *r, uint8_t coins, uint8_t total, uint8_t exit_state)
{
    using namespace isle3_box;
    for (uint8_t i = 0; i < total && i < 8; ++i)
    {
        const bool got = (coins & (1u << i)) != 0;
        SDL_FRect pip{580.0f + i * 24.0f, 18.0f, 16.0f, 16.0f};
        set_color(r, got ? 255 : 42, got ? 224 : 46, got ? 64 : 58, 235);
        SDL_RenderFillRectF(r, &pip);
        set_color(r, 240, 240, 248);
        SDL_RenderDrawRectF(r, &pip);
    }
    if (exit_state != 0)
    {
        SDL_FRect ex{590.0f, 42.0f, 100.0f, 10.0f};
        set_color(r, 86, 236, 128, 235);
        SDL_RenderFillRectF(r, &ex);
    }
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
}
} // namespace

void draw_funhouse_world(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    FunhouseView v = {};
    if (!funhouse_view(&state, &v)) return;
    g_cam_x = v.cam_x + state.shake_x;
    g_cam_y = v.cam_y + state.shake_y;
    g_cam_zoom = 0.811f; // AbstractCupheadGameCamera de la escena
    isle3_box::set_color(r, 28, 22, 52);
    SDL_RenderClear(r);
    static float shapes[256][6];
    uint32_t n = funhouse_debug_shapes(&state, shapes, 256);
    draw_rg_shapes(r, shapes, n);
    // Si gravedad invertida, resalta al jugador con caja indicadora encima del sprite
    isle3_box::draw_ground_player_and_fx(r, state, assets);
    if (v.gravity_reversed)
        isle3_box::outline_rect(r, state.x, state.y - 30.0f, 34.0f, 52.0f, 110, 232, 255);
    draw_rg_hud(r, v.coins, v.coin_count, v.exit_state);
}

void draw_harbour_world(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    HarbourView v = {};
    if (!harbour_view(&state, &v)) return;
    g_cam_x = v.cam_x + state.shake_x;
    g_cam_y = v.cam_y + state.shake_y;
    g_cam_zoom = 0.811f; // AbstractCupheadGameCamera de la escena
    isle3_box::set_color(r, 18, 44, 68);
    SDL_RenderClear(r);
    static float shapes[256][6];
    uint32_t n = harbour_debug_shapes(&state, shapes, 256);
    draw_rg_shapes(r, shapes, n);
    isle3_box::draw_ground_player_and_fx(r, state, assets);
    draw_rg_hud(r, v.coins, v.coin_count, v.exit_state);
}
