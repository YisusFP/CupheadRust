// Rugged Ridge (scene_level_platforming_3_2F): decorado con PlatformingLevelParallax, fondos del elevador, agujeros del
// castillo, actores (render_mountain_actors.cpp) y jugador, en el orden de capas de la escena. La logica vive en
// core/src/levels/mountain; mountain_atlas.h trae la escena (tools/pack_mountain_atlas.py) y, en PSP, mountain_sheets.h.
#include "render_mountain.h"
#include "mountain_fx.h"
#include "render_anim.h"
#include <algorithm>
#include <cmath>
#include <iterator>

using namespace mountain_art;

namespace
{
// AbstractCupheadGameCamera: orthographicSize = 360 / zoom.
const float ZOOM = 0.811f;
// Indice de la SortingLayer "Player" (SORT_LAYERS de pack_forest_atlas.py).
const uint8_t PLAYER_LAYER = 3;
// Decor.mode y Decor.clip (pack_mountain_decor.py)
enum : uint8_t { PARALLAX, MOVER, TOP, BOTTOM, LOOP };
enum : uint8_t { NO_CLIP, HOLES, STONES, CLOUDS };
// Camara de la escena: basePos de Drag_Ruins, que no corre su parallax hasta que para el elevador.
const float CAM0_X = -86.0f, CAM0_Y = 145.0f;

struct Box
{
    float left, top, right, bottom; // en pantalla
};

void set_tint(const Sprite *pages, int spr, uint8_t r, uint8_t g, uint8_t b, uint8_t a)
{
    for (const Image *s = &sprites[spr];; ++s)
    {
        if (SDL_Texture *tex = pages[s->page].tex)
        {
            SDL_SetTextureColorMod(tex, r, g, b);
            SDL_SetTextureAlphaMod(tex, a);
        }
        if (!more(*s))
            return;
    }
}

void draw_image(SDL_Renderer *r, SDL_Texture *tex, const Image &s, const MountainDraw &d)
{
    const float kx = std::fabs(d.sx) * g_cam_zoom, ky = std::fabs(d.sy) * g_cam_zoom;
    const float w = s.w * unit_x(s) * kx, h = s.h * unit_y(s) * ky;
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

void draw_sprite(SDL_Renderer *r, const Sprite *pages, const MountainDraw &d)
{
    for (const Image *s = &sprites[d.spr];; ++s)
    {
        if (SDL_Texture *tex = pages[s->page].tex)
            if (s->w > 0)
                draw_image(r, tex, *s, d);
        if (!more(*s))
            return;
    }
}

// Solo la parte de cada trozo que cae en la caja, por texeles enteros: sirve igual sin recorte por hardware (PSP) y no
// obliga a partir los lotes de SDL. Lo que se recorta nunca va girado (pack_mountain_decor.py ya lo trae girado).
void draw_inside(SDL_Renderer *r, const Sprite *pages, const MountainDraw &d, const Box &box)
{
    for (const Image *s = &sprites[d.spr];; ++s)
    {
        SDL_Texture *tex = pages[s->page].tex;
        const float ux = unit_x(*s) * std::fabs(d.sx) * g_cam_zoom, uy = unit_y(*s) * std::fabs(d.sy) * g_cam_zoom;
        const bool flip = d.sx < 0, flip_y = d.sy < 0;
        const float x = to_screen_fx(d.x + (flip ? s->left + s->w * unit_x(*s) : s->left) * d.sx);
        const float y = to_screen_fy(d.y + (flip_y ? s->top - s->h * unit_y(*s) : s->top) * d.sy);
        const int a = std::max(0, (int)std::floor((box.left - x) / ux)), b = std::min((int)s->w, (int)std::ceil((box.right - x) / ux));
        const int c = std::max(0, (int)std::floor((box.top - y) / uy)), e = std::min((int)s->h, (int)std::ceil((box.bottom - y) / uy));
        if (tex && a < b && c < e)
        {
            const SDL_Rect src = {s->x + (flip ? s->w - b : a), s->y + (flip_y ? s->h - e : c), b - a, e - c};
            const SDL_FRect dst = {x + a * ux, y + c * uy, (b - a) * ux, (e - c) * uy};
            const int mode = (flip ? SDL_FLIP_HORIZONTAL : 0) | (flip_y ? SDL_FLIP_VERTICAL : 0);
            SDL_RenderCopyExF(r, tex, &src, &dst, 0, nullptr, (SDL_RendererFlip)mode);
        }
        if (!more(*s))
            return;
    }
}

// La caja (izquierda, arriba, derecha, abajo) en pantalla, recortada a ella; false si no se ve.
bool to_box(float left, float top, float right, float bottom, Box &b)
{
    b = {std::max(0.0f, to_screen_fx(left)), std::max(0.0f, to_screen_fy(top)), std::min(1280.0f, to_screen_fx(right)),
         std::min(720.0f, to_screen_fy(bottom))};
    return b.left < b.right && b.top < b.bottom;
}

// mat_alpha_masked: el bosque y el ciclope que se asoma solo se ven por los agujeros del muro; encima va el parche.
void draw_through_holes(SDL_Renderer *r, const Sprite *pages, const MountainDraw &d)
{
    Box b;
    for (const float *h : holes)
        if (to_box(h[0], h[1], h[2], h[3], b))
            draw_inside(r, pages, d, b);
}

void draw_clipped(SDL_Renderer *r, const Sprite *pages, const MountainDraw &d, uint8_t clip, const MountainView &v)
{
    Box b;
    if (clip == HOLES)
        draw_through_holes(r, pages, d);
    else if (clip == CLOUDS)
    {
        if (to_box(-1e6f, 1e6f, cloud_edge, -1e6f, b))
            draw_inside(r, pages, d, b);
    }
    else
        for (const Stone &s : stones)
        {
            const float dx = s.drag ? v.scroll_x : 0.0f, dy = s.drag ? v.scroll_y : 0.0f;
            if (to_box(s.left + dx, s.top + dy, s.right + dx, s.bottom + dy, b))
                draw_inside(r, pages, d, b);
        }
}

void place(const Decor &d, const MountainView &v, float &x, float &y)
{
    const MountainFxState &fx = g_mountain_fx;
    const bool rising = v.lift_phase >= MOUNTAIN_LIFT_UP;
    float cx = g_cam_x, cy = g_cam_y;
    x = d.x;
    y = d.y;
    switch (d.mode)
    {
    case MOVER:
        x += v.mover_x[d.link];
        y += v.mover_y[d.link];
        return;
    case TOP: // se queda donde lo dejo la camara al arrancar y sube con ScrollingPieces
        if (rising)
        {
            cx = fx.lock_x;
            cy = fx.lock_y;
            x += v.scroll_x;
            y += v.scroll_y;
        }
        break;
    case BOTTOM: // UpdateBasePosition al parar: a partir de ahi, parallax desde donde quedo
        x += v.scroll_x + CAM0_X * d.speed;
        y += v.scroll_y + CAM0_Y * d.speed_y;
        cx = v.lift_phase >= MOUNTAIN_LIFT_OFFSET ? g_cam_x - fx.lock_x : 0.0f;
        cy = v.lift_phase >= MOUNTAIN_LIFT_OFFSET ? g_cam_y - fx.lock_y : 0.0f;
        break;
    case LOOP:
        x += render_lerp_pos(fx.loop_wx[d.link], fx.loop_x[d.link], g_render_alpha);
        y += render_lerp_pos(fx.loop_wy[d.link], fx.loop_y[d.link], g_render_alpha);
        break;
    default: break;
    }
    x += cx * d.speed;
    y += cy * d.speed_y;
}

void draw_decor(SDL_Renderer *r, const Assets &a, const GameState &state, const MountainView &v, const Decor &d)
{
    if (g_cam_x < d.lo || g_cam_x > d.hi)
        return;
    MountainDraw s = {};
    place(d, v, s.x, s.y);
    s.sx = d.sx;
    s.sy = d.sy;
    s.rot = d.rot;
    s.spr = d.spr;
    const bool tinted = (d.r & d.g & d.b & d.a) != 255;
    if (tinted)
        set_tint(a.isle2, d.spr, d.r, d.g, d.b, d.a);
    // ScrollingSprite: se corre a la izquierda y vuelve cada `size`, con copias a los dos lados
    const Drift *drift = d.drift >= 0 ? &drifts[d.drift] : nullptr;
    const float start = s.x - (drift ? std::fmod(drift->speed * state.world_time, drift->size) : 0.0f);
    for (int i = drift ? -drift->count : 0, last = drift ? drift->count : 0; i <= last; ++i)
    {
        s.x = drift ? start + drift->size * i : s.x;
        if (d.clip != NO_CLIP)
            draw_clipped(r, a.isle2, s, d.clip, v);
        else
            draw_sprite(r, a.isle2, s);
    }
    if (tinted)
        set_tint(a.isle2, d.spr, 255, 255, 255, 255);
}

// Sigue por los actores (ya ordenados) hasta el primero que va por delante de (layer, order).
int draw_actors(SDL_Renderer *r, const Assets &a, const MountainDraw *list, int i, int n, int layer, int order)
{
    for (; i < n && (list[i].layer < layer || (list[i].layer == layer && list[i].order < order)); ++i)
    {
        const MountainDraw &d = list[i];
        if (d.alpha != 255)
            set_tint(a.isle2, d.spr, 255, 255, 255, d.alpha);
        if (d.inside)
            draw_through_holes(r, a.isle2, d);
        else
            draw_sprite(r, a.isle2, d);
        if (d.alpha != 255)
            set_tint(a.isle2, d.spr, 255, 255, 255, 255);
    }
    return i;
}

void draw_player_layer(SDL_Renderer *r, const GameState &state, const Assets &assets, const MountainView &v)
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

void draw_mountain_mugshot(SDL_Renderer *r, const Assets &assets, float x, float y, float scale, double angle)
{
    const float k = scale / 0.01f; // sprite de interfaz: 100 pixeles por unidad
    for (const Image *s = &sprites[mugshot];; ++s)
    {
        const SDL_Rect src = {s->x, s->y, s->w, s->h};
        const SDL_FRect dst = {x + s->left * k, y - s->top * k, s->w * unit_x(*s) * k, s->h * unit_y(*s) * k};
        const SDL_FPoint pivot = {x - dst.x, y - dst.y};
        if (SDL_Texture *tex = assets.isle2[s->page].tex)
            SDL_RenderCopyExF(r, tex, &src, &dst, angle, &pivot, SDL_FLIP_NONE);
        if (!more(*s))
            return;
    }
}

bool mountain_frame_view(const GameState &state, MountainView &v)
{
    MountainView was;
    if (!mountain_view(&state, &v))
        return false;
    if (!g_prev_game_state || g_render_alpha >= 0.999f || g_prev_game_state->level_id != state.level_id ||
        !mountain_view(g_prev_game_state, &was))
        return true;
    const auto blend = [](float a, float &b) { b = render_lerp_pos(a, b, g_render_alpha); };
    blend(was.cam_x, v.cam_x);
    blend(was.cam_y, v.cam_y);
    blend(was.down_y, v.down_y);
    blend(was.scroll_x, v.scroll_x);
    blend(was.scroll_y, v.scroll_y);
    for (size_t i = 0; i < MOUNTAIN_MOVERS; ++i)
    {
        blend(was.mover_x[i], v.mover_x[i]);
        blend(was.mover_y[i], v.mover_y[i]);
    }
    for (size_t i = 0; i < MOUNTAIN_COINS; ++i)
    {
        blend(was.coin_x[i], v.coin_x[i]);
        blend(was.coin_y[i], v.coin_y[i]);
    }
    return true;
}

void draw_mountain_world(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    MountainView v;
    if (!mountain_frame_view(state, v))
        return;
    g_cam_x = v.cam_x + state.shake_x;
    g_cam_y = v.cam_y + state.shake_y;
    g_cam_zoom = ZOOM;
    SDL_SetRenderDrawColor(r, 0, 0, 0, 255);
    SDL_RenderClear(r);

    static MountainDraw actors[MOUNTAIN_DRAWS];
    const int n = mountain_actor_draws(state, v, actors);
    int next = 0;
    for (int i = 0; i < decor_count; ++i)
    {
        if (i == decor_front)
        {
            next = draw_actors(r, assets, actors, next, n, PLAYER_LAYER, 0);
            draw_player_layer(r, state, assets, v);
        }
        next = draw_actors(r, assets, actors, next, n, decor[i].layer, decor[i].order);
        draw_decor(r, assets, state, v, decor[i]);
    }
    draw_actors(r, assets, actors, next, n, 256, 0);
}
