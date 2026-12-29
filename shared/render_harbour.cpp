// Perilous Piers (scene_level_platforming_3_1F): decorado con PlatformingLevelParallax, agua animada, cajas que se
// hunden, actores (render_harbour_actors.cpp) y jugador, en el orden de capas de la escena. La logica vive en
// core/src/levels/harbour; harbour_atlas.h trae la escena (tools/pack_harbour_atlas.py) y, en PSP, harbour_sheets.h.
#include "render_harbour.h"
#include "render_anim.h"
#include <cmath>

using namespace harbour_art;

namespace
{
// AbstractCupheadGameCamera: orthographicSize = 360 / zoom.
const float ZOOM = 0.811f;
// Indice de la SortingLayer "Player" (SORT_LAYERS de pack_forest_atlas.py).
const uint8_t PLAYER_LAYER = 3;
const float WATER_FPS = 24.0f;
// Las tiras de agua van una junto a otra sin solaparse: se ensanchan un poco para que no asome la costura.
const float WATER_OVERLAP = 2.0f;

void draw_piece(SDL_Renderer *r, SDL_Texture *tex, const Image &s, const HarbourDraw &d);

void set_tint(SDL_Texture *tex, uint8_t r, uint8_t g, uint8_t b, uint8_t a)
{
    SDL_SetTextureColorMod(tex, r, g, b);
    SDL_SetTextureAlphaMod(tex, a);
}

// Bajo las olas de cada cuadro sigue el color plano de la capa.
void draw_water_body(SDL_Renderer *r, const Water &w, const Image &frame, const HarbourDraw &d)
{
    const float left = d.x + (d.sx < 0 ? w.right : w.left) * d.sx;
    const float right = d.x + (d.sx < 0 ? w.left : w.right) * d.sx;
    // medio texel de solape para que no asome una linea entre las dos partes
    const float top = to_screen_fy(d.y + (frame.top - (frame.h - 1.5f) * unit_y(frame)) * d.sy);
    const SDL_FRect body = {to_screen_fx(left), top, (right - left) * g_cam_zoom, to_screen_fy(d.y + w.bottom * d.sy) - top};
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
    SDL_SetRenderDrawColor(r, w.r, w.g, w.b, 255);
    SDL_RenderFillRectF(r, &body);
}

void draw_decor(SDL_Renderer *r, const Assets &a, const HarbourView &v, const Decor &d)
{
    if (g_cam_x < d.lo || g_cam_x > d.hi)
        return;
    HarbourDraw s = {};
    s.x = d.x + g_cam_x * d.speed;
    s.y = d.y + g_cam_y * d.speed + (d.sag >= 0 ? v.sag[d.sag] : 0.0f);
    s.sx = d.sx;
    s.sy = d.sy;
    s.rot = d.rot;
    s.spr = d.spr;
    if (d.water)
    {
        const Water &w = water[d.water - 1];
        s.spr = uint16_t(d.spr + (int)(v.clock * WATER_FPS) % water_frames * water_pieces(w));
        s.sx *= 1.0f + WATER_OVERLAP / (w.right - w.left);
        draw_water_body(r, w, sprites[s.spr], s);
    }
    if ((d.r & d.g & d.b & d.a) == 255)
        return harbour_draw_sprite(r, a.isle2, s);
    // Los trozos de un dibujo pueden venir de hojas distintas
    for (const Image *p = &sprites[s.spr];; ++p)
    {
        if (SDL_Texture *tex = a.isle2[p->page].tex)
        {
            set_tint(tex, d.r, d.g, d.b, d.a);
            draw_piece(r, tex, *p, s);
            set_tint(tex, 255, 255, 255, 255);
        }
        if (!more(*p))
            return;
    }
}

// Sigue por los actores (ya ordenados) hasta el primero que va por delante de (layer, order).
int draw_actors(SDL_Renderer *r, const Assets &a, const HarbourDraw *list, int i, int n, int layer, int order)
{
    for (; i < n && (list[i].layer < layer || (list[i].layer == layer && list[i].order < order)); ++i)
        harbour_draw_sprite(r, a.isle2, list[i]);
    return i;
}

void draw_player_layer(SDL_Renderer *r, const GameState &state, const Assets &assets, const HarbourView &v)
{
    // LevelPlayerShadow cae en el suelo que encontro el raycast del motor, no en ground_y
    if ((!state.grounded || state.dash_timer > 0.0f) && state.hp > 0 && v.down_y > -9000.0f)
        draw_player_shadow_at(r, state, assets.cuphead, v.down_y);
    draw_vfx(r, state, assets, true);
    draw_player(r, state, assets.cuphead);
    draw_bullets(r, state, assets.cuphead);
    draw_vfx(r, state, assets, false);
}
} // namespace

void draw_harbour_mugshot(SDL_Renderer *r, const Assets &assets, float x, float y, float scale, double angle)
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

void harbour_draw_sprite(SDL_Renderer *r, const Sprite *pages, const HarbourDraw &d)
{
    for (const Image *s = &sprites[d.spr];; ++s)
    {
        if (SDL_Texture *tex = pages[s->page].tex)
            draw_piece(r, tex, *s, d);
        if (!more(*s))
            return;
    }
}

namespace
{
void draw_piece(SDL_Renderer *r, SDL_Texture *tex, const Image &s, const HarbourDraw &d)
{
    if (s.w <= 0) // un dibujo sin nada que ver desde la camara (PSP)
        return;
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
} // namespace

bool harbour_frame_view(const GameState &state, HarbourView &v)
{
    HarbourView was;
    if (!harbour_view(&state, &v))
        return false;
    if (!g_prev_game_state || g_render_alpha >= 0.999f || g_prev_game_state->level_id != state.level_id ||
        !harbour_view(g_prev_game_state, &was))
        return true;
    v.cam_x = render_lerp_pos(was.cam_x, v.cam_x, g_render_alpha);
    v.cam_y = render_lerp_pos(was.cam_y, v.cam_y, g_render_alpha);
    v.down_y = render_lerp_pos(was.down_y, v.down_y, g_render_alpha);
    for (size_t i = 0; i < HARBOUR_SAG; ++i)
        v.sag[i] = render_lerp_pos(was.sag[i], v.sag[i], g_render_alpha, 40.0f);
    return true;
}

void draw_harbour_world(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    HarbourView v;
    if (!harbour_frame_view(state, v))
        return;
    g_cam_x = v.cam_x + state.shake_x;
    g_cam_y = v.cam_y + state.shake_y;
    g_cam_zoom = ZOOM;
    SDL_SetRenderDrawColor(r, 0, 0, 0, 255);
    SDL_RenderClear(r);

    static HarbourDraw actors[HARBOUR_DRAWS];
    const int n = harbour_actor_draws(state, v, actors);
    int next = 0;
    for (int i = 0; i < decor_count; ++i)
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
