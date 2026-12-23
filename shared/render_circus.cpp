// Funfair Fever (scene_level_platforming_2_1F): decorado con PlatformingLevelParallax, letras del letrero que se mueven,
// actores (render_circus_actors.cpp) y jugador, en el orden de capas de la escena. La logica vive en
// core/src/levels/circus; circus_atlas.h trae la escena (tools/pack_circus_atlas.py).
#include "render_circus.h"
#include "render_anim.h"
#include <cmath>

using namespace circus_art;

namespace
{
// AbstractCupheadGameCamera: orthographicSize = 360 / zoom.
const float ZOOM = 0.811f;
// Indice de la SortingLayer "Player" (SORT_LAYERS de pack_forest_atlas.py).
const uint8_t PLAYER_LAYER = 3;

void set_tint(SDL_Texture *tex, uint8_t r, uint8_t g, uint8_t b, uint8_t a)
{
    SDL_SetTextureColorMod(tex, r, g, b);
    SDL_SetTextureAlphaMod(tex, a);
}

// mat_stencil_masked: el cielo y las colinas de dentro de la carpa solo se ven por sus ventanas.
void draw_through_windows(SDL_Renderer *r, const Sprite *pages, const CircusDraw &s)
{
    for (const float *w : windows)
    {
        const int left = (int)std::floor(to_screen_fx(w[0])), right = (int)std::ceil(to_screen_fx(w[2]));
        const int top = (int)std::floor(to_screen_fy(w[1])), bottom = (int)std::ceil(to_screen_fy(w[3]));
        if (right <= 0 || left >= 1280)
            continue;
        const SDL_Rect hole = {left, top, right - left, bottom - top};
        SDL_RenderSetClipRect(r, &hole);
        circus_draw_sprite(r, pages, s);
    }
    SDL_RenderSetClipRect(r, nullptr);
}

void draw_decor(SDL_Renderer *r, const Assets &a, const CircusView &v, const Decor &d)
{
    if (d.mover < 0 && (g_cam_x < d.lo || g_cam_x > d.hi))
        return;
    CircusDraw s = {};
    s.x = d.x + (d.mover >= 0 ? v.mover_x[d.mover] : g_cam_x * d.speed);
    s.y = d.y + (d.mover >= 0 ? v.mover_y[d.mover] : g_cam_y * d.speed_y);
    s.sx = d.sx;
    s.sy = d.sy;
    s.rot = d.rot;
    s.spr = d.spr;
    SDL_Texture *tex = a.isle2[sprites[d.spr].page].tex;
    const bool tinted = (d.r & d.g & d.b & d.a) != 255;
    if (tinted && tex)
        set_tint(tex, d.r, d.g, d.b, d.a);
    if (d.masked)
        draw_through_windows(r, a.isle2, s);
    else
        circus_draw_sprite(r, a.isle2, s);
    if (tinted && tex)
        set_tint(tex, 255, 255, 255, 255);
}

// Sigue por los actores (ya ordenados) hasta el primero que va por delante de (layer, order).
int draw_actors(SDL_Renderer *r, const Assets &a, const CircusDraw *list, int i, int n, int layer, int order)
{
    for (; i < n && (list[i].layer < layer || (list[i].layer == layer && list[i].order < order)); ++i)
        circus_draw_sprite(r, a.isle2, list[i]);
    return i;
}

void draw_player_layer(SDL_Renderer *r, const GameState &state, const Assets &assets, const CircusView &v)
{
    // LevelPlayerShadow cae en el suelo que encontro el raycast del motor, no en ground_y
    if ((!state.grounded || state.dash_timer > 0.0f) && state.hp > 0 && v.down_y > -9000.0f)
    {
        static GameState shadow;
        shadow = state;
        shadow.ground_y = v.down_y;
        draw_player_shadow(r, shadow, assets.cuphead);
    }
    draw_vfx(r, state, assets, true);
    draw_player(r, state, assets.cuphead);
    draw_bullets(r, state, assets.cuphead);
    draw_vfx(r, state, assets, false);
}
} // namespace

void draw_circus_mugshot(SDL_Renderer *r, const Assets &assets, float x, float y, float scale, double angle)
{
    const Image &s = sprites[mugshot];
    const SDL_Rect src = {s.x, s.y, s.w, s.h};
    const float k = scale / s.unit; // es un sprite de interfaz: un texel por pixel
    const SDL_FRect dst = {x + s.left * k, y - s.top * k, s.w * scale, s.h * scale};
    const SDL_FPoint pivot = {x - dst.x, y - dst.y};
    if (SDL_Texture *tex = assets.isle2[s.page].tex)
        SDL_RenderCopyExF(r, tex, &src, &dst, angle, &pivot, SDL_FLIP_NONE);
}

void circus_draw_sprite(SDL_Renderer *r, const Sprite *pages, const CircusDraw &d)
{
    const Image &s = sprites[d.spr];
    SDL_Texture *tex = pages[s.page].tex;
    if (!tex)
        return;
    const float kx = std::fabs(d.sx) * g_cam_zoom, ky = std::fabs(d.sy) * g_cam_zoom;
    const float w = s.w * s.unit * kx, h = s.h * s.unit * ky;
    SDL_FPoint pivot = {-s.left * kx, s.top * ky};
    int flip = SDL_FLIP_NONE;
    if (d.sx < 0)
    {
        pivot.x = w - pivot.x;
        flip |= SDL_FLIP_HORIZONTAL;
    }
    if (d.sy < 0)
    {
        pivot.y = h - pivot.y;
        flip |= SDL_FLIP_VERTICAL;
    }
    const SDL_FRect dst = {to_screen_fx(d.x) - pivot.x, to_screen_fy(d.y) - pivot.y, w, h};
    const float reach = d.rot != 0 ? w + h + std::fabs(pivot.x) + std::fabs(pivot.y) : 0.0f;
    if (dst.x > 1280 + reach || dst.y > 720 + reach || dst.x + w < -reach || dst.y + h < -reach)
        return;
    const SDL_Rect src = {s.x, s.y, s.w, s.h};
    SDL_RenderCopyExF(r, tex, &src, &dst, -d.rot, &pivot, (SDL_RendererFlip)flip);
    if (d.flash)
        draw_hit_flash(r, tex, src, dst, -d.rot, (SDL_RendererFlip)flip, &pivot);
}

bool circus_frame_view(const GameState &state, CircusView &v)
{
    CircusView was;
    if (!circus_view(&state, &v))
        return false;
    if (!g_prev_game_state || g_render_alpha >= 0.999f || g_prev_game_state->level_id != state.level_id ||
        !circus_view(g_prev_game_state, &was))
        return true;
    v.cam_x = render_lerp_pos(was.cam_x, v.cam_x, g_render_alpha);
    v.cam_y = render_lerp_pos(was.cam_y, v.cam_y, g_render_alpha);
    v.down_y = render_lerp_pos(was.down_y, v.down_y, g_render_alpha);
    for (size_t i = 0; i < CIRCUS_MOVERS; ++i)
    {
        v.mover_x[i] = render_lerp_pos(was.mover_x[i], v.mover_x[i], g_render_alpha);
        v.mover_y[i] = render_lerp_pos(was.mover_y[i], v.mover_y[i], g_render_alpha);
    }
    return true;
}

void draw_circus_world(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    CircusView v;
    if (!circus_frame_view(state, v))
        return;
    g_cam_x = v.cam_x + state.shake_x;
    g_cam_y = v.cam_y + state.shake_y;
    g_cam_zoom = ZOOM;
    SDL_SetRenderDrawColor(r, 0, 0, 0, 255);
    SDL_RenderClear(r);

    static CircusDraw actors[CIRCUS_DRAWS];
    const int n = circus_actor_draws(state, v, actors);
    int next = 0;
    const int count = int(sizeof(decor) / sizeof(decor[0]));
    for (int i = 0; i < count; ++i)
    {
        if (i == decor_front)
        {
            next = draw_actors(r, assets, actors, next, n, PLAYER_LAYER, 0);
            draw_player_layer(r, state, assets, v);
        }
        next = draw_actors(r, assets, actors, next, n, decor[i].layer, decor[i].order);
        draw_decor(r, assets, v, decor[i]);
    }
    draw_actors(r, assets, actors, next, n, 256, 0);
}
