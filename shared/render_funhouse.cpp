// Funhouse Frazzle (scene_level_platforming_2_2F): decorado con parallax, bandas transportadoras, Cuphead (de cabeza con
// la gravedad invertida) y las piezas de render_funhouse_pieces.cpp, todo intercalado por SortingLayer y sortingOrder.
// La logica vive en core/src/levels/funhouse; aqui solo se dibuja lo que dan funhouse_view() y funhouse_enemy_view().
#include "render_funhouse.h"
#include "render_anim.h"
#include <algorithm>
#include <cmath>

namespace funhouse
{
namespace
{
// CupheadLevelCamera: orthographicSize = 360 / zoom (0.811), como los otros Run & Gun.
const float ZOOM = .811f;
const float RAD = 3.14159265f / 180.f;

// Pagina con otra mezcla mientras dure el ambito. `ok` es falso si el renderer no la tiene (el de software).
struct WithBlend
{
    SDL_Texture *tex;
    SDL_BlendMode old = SDL_BLENDMODE_BLEND;
    bool ok;
    WithBlend(SDL_Texture *t, SDL_BlendMode mode) : tex(t)
    {
        SDL_GetTextureBlendMode(tex, &old);
        ok = SDL_SetTextureBlendMode(tex, mode) == 0;
    }
    ~WithBlend() { SDL_SetTextureBlendMode(tex, old); }
};

// Lo que se dibuje dentro del ambito va al lienzo auxiliar, vacio al empezar. Al salir deja la escala como estaba: el
// fondo borroso de la tarjeta de derrota se dibuja en una textura con escala propia.
struct OnLayer
{
    SDL_Renderer *r;
    SDL_Texture *before;
    float sx, sy;
    OnLayer(SDL_Renderer *renderer, SDL_Texture *layer) : r(renderer), before(SDL_GetRenderTarget(renderer))
    {
        SDL_RenderGetScale(r, &sx, &sy);
        SDL_SetRenderTarget(r, layer);
        SDL_SetRenderDrawColor(r, 0, 0, 0, 0);
        SDL_RenderClear(r);
    }
    ~OnLayer()
    {
        SDL_SetRenderTarget(r, before);
        if (before)
            SDL_RenderSetScale(r, sx, sy);
    }
};

const SpriteFrame &bg_frame(int clip, float t) { return frame_at(funhouse_bg::clips, funhouse_bg::frames, clip, t); }

void draw_belt(SDL_Renderer *r, const Sprite *pages, const funhouse_bg::Belt &belt, Quad q, float clock)
{
    SDL_Texture *layer = layer_target(r);
    const SpriteFrame &m = bg_frame(belt.mask, 0);
    const float k = funhouse_bg::clip_scale[belt.mask] * g_cam_zoom;
    const SDL_FRect window = {to_screen_fx(belt.x), to_screen_fy(belt.y), m.w * k, m.h * k};
    if (!layer || !pages[m.page].tex || !pages[q.f->page].tex || window.x > 1280 || window.x + window.w < 0 ||
        window.y > 720 || window.y + window.h < 0)
        return;
    {
        const OnLayer on(r, layer);
        // ScrollingSprite da la vuelta cada ancho de sprite. Unity pone una copia a cada lado; aqui dos, que con una a
        // la banda de Chevron04 le asoma el final al acabar la vuelta.
        const WithBlend copy(pages[q.f->page].tex, SDL_BLENDMODE_NONE);
        const float width = q.f->w * q.scale;
        const float roll = std::fmod(funhouse_bg::belt_speed * clock + belt.start + width, width);
        const float c = std::cos(q.rot * RAD) * q.sx * width, s = std::sin(q.rot * RAD) * q.sx * width;
        const float x = q.x + belt.ux * roll, y = q.y + belt.uy * roll;
        for (int i = -2; i <= 2; ++i)
        {
            q.x = x + c * float(i);
            q.y = y + s * float(i);
            draw_quad(r, pages, q);
        }
        const WithBlend mask(pages[m.page].tex, alpha_multiply_blend());
        if (!mask.ok)
            return;
        const SDL_Rect src = {m.x, m.y, m.w, m.h};
        SDL_RenderCopyF(r, pages[m.page].tex, &src, &window);
    }
    // fuera de la ventana la mascara no paso: solo se vuelca esa parte
    SDL_Rect part = {int(std::ceil(window.x)), int(std::ceil(window.y)), 0, 0};
    part.w = int(window.x + window.w) - part.x;
    part.h = int(window.y + window.h) - part.y;
    const SDL_Rect screen = {0, 0, 1280, 720};
    SDL_Rect seen;
    if (!SDL_IntersectRect(&part, &screen, &seen))
        return;
    SDL_SetTextureBlendMode(layer, SDL_BLENDMODE_BLEND);
    SDL_RenderCopy(r, layer, &seen, &seen);
}

void draw_decor(SDL_Renderer *r, const Assets &a, const funhouse_bg::Decor &d, float clock)
{
    Quad q{&bg_frame(d.clip, clock), funhouse_bg::clip_scale[d.clip], d.x + g_cam_x * d.k, d.y + g_cam_y * d.k,
           d.sx, d.sy, d.rot};
    if (d.spin)
        q.rot += std::fmod(d.spin * clock, 360.f);
    if (d.belt >= 0)
        draw_belt(r, a.isle2_bg, funhouse_bg::belts[d.belt], q, clock);
    else
        draw_quad(r, a.isle2_bg, q);
}

// Las notas nacen dentro de la campana: la capa Mask de Tuba_Attack las tapa hasta que asoman.
void draw_note(SDL_Renderer *r, const Assets &a, const FunhouseEnemyView &v, const Quad &note)
{
    using namespace funhouse_art;
    const FunhousePiece *owner = nullptr;
    for (uint32_t i = 0; i < v.count; ++i)
    {
        const FunhousePiece &p = v.items[i];
        const float away = std::fabs(p.x - note.x);
        if (p.kind == FH_TUBA && p.act == 2 && away < 400 && (!owner || away < std::fabs(owner->x - note.x)))
            owner = &p;
    }
    SDL_Texture *layer = owner ? layer_target(r) : nullptr;
    if (!layer || !a.isle2[note.f->page].tex)
    {
        draw_quad(r, a.isle2, note);
        return;
    }
    const Quad mask{&frame_at(clips, frames, TubaMask, owner->t), 1, owner->x, owner->y, owner->sx, owner->sy, 0};
    {
        const OnLayer on(r, layer);
        {
            const WithBlend copy(a.isle2[note.f->page].tex, SDL_BLENDMODE_NONE);
            draw_quad(r, a.isle2, note);
        }
        if (SDL_Texture *tex = a.isle2[mask.f->page].tex)
        {
            const WithBlend erase(tex, alpha_erase_blend());
            if (erase.ok)
                draw_quad(r, a.isle2, mask);
        }
    }
    SDL_SetTextureBlendMode(layer, SDL_BLENDMODE_BLEND);
    SDL_RenderCopy(r, layer, nullptr, nullptr);
}

void draw_item(SDL_Renderer *r, const Assets &a, const FunhouseEnemyView &v, const Item &i)
{
    using namespace funhouse_art;
    const Quad q{&frame_at(clips, frames, i.clip, i.t), 1, i.x, i.y, i.sx, i.sy, i.rot};
    SDL_Texture *tex = a.isle2[q.f->page].tex;
    if (!tex)
        return;
    if (i.blend == CUT)
        draw_note(r, a, v, q);
    else if (i.blend == SCREEN)
    {
        const WithBlend glass(tex, screen_blend());
        if (glass.ok)
            draw_quad(r, a.isle2, q);
    }
    else
        draw_quad(r, a.isle2, q, i.lit);
}

// SetGravityReversed pone scale.y = -1: lo que dibujen los pasos de Cuphead se vuelca reflejado sobre `mirror_y`. La
// camara se refleja tambien, asi el lienzo volteado cubre justo la pantalla.
template <class Draw> void mirrored(SDL_Renderer *r, bool on, float mirror_y, Draw draw)
{
    SDL_Texture *layer = on ? layer_target(r) : nullptr;
    if (!layer)
    {
        draw();
        return;
    }
    const float camera = g_cam_y;
    {
        const OnLayer target(r, layer);
        g_cam_y = 2 * mirror_y - camera;
        draw();
        g_cam_y = camera;
    }
    if (SDL_SetTextureBlendMode(layer, premultiplied_blend()) != 0)
        SDL_SetTextureBlendMode(layer, SDL_BLENDMODE_BLEND);
    SDL_RenderCopyEx(r, layer, nullptr, nullptr, 0, nullptr, SDL_FLIP_VERTICAL);
}

bool on_floor(uint8_t kind)
{
    return kind == VFX_GROUND_DUST || kind == VFX_DASH_DUST || kind == VFX_RUN_DUST;
}

// Efectos del jugador; los polvos del techo van de cabeza, cada uno sobre su propio pivote.
void draw_player_vfx(SDL_Renderer *r, const GameState &s, const Assets &a, bool behind, bool reversed)
{
    if (!reversed)
    {
        draw_vfx(r, s, a, behind);
        return;
    }
    static GameState one;
    one = s;
    for (Vfx &v : one.vfx)
        if (on_floor(v.kind))
            v.active = 0;
    draw_vfx(r, one, a, behind);
    for (Vfx &v : one.vfx)
        v.active = 0;
    for (int i = 0; i < MAX_VFX; ++i)
        if (s.vfx[i].active && on_floor(s.vfx[i].kind))
        {
            one.vfx[i].active = 1;
            mirrored(r, true, s.vfx[i].y, [&] { draw_vfx(r, one, a, behind); });
            one.vfx[i].active = 0;
        }
}

void draw_cuphead(SDL_Renderer *r, const GameState &s, const Assets &a, const FunhouseView &v)
{
    const bool reversed = v.gravity_reversed != 0;
    // LevelPlayerShadow: en el suelo (o el techo) que encontro el raycast del motor, tambien en el dash
    if ((!s.grounded || s.dash_timer > 0) && s.hp > 0 && std::fabs(v.down_y) < 9000)
    {
        static GameState shadow;
        shadow = s;
        shadow.ground_y = reversed ? 2 * s.y - v.down_y : v.down_y;
        mirrored(r, reversed, s.y, [&] { draw_player_shadow(r, shadow, a.cuphead); });
    }
    draw_player_vfx(r, s, a, true, reversed);
    if (reversed && s.anim_id == ANIM_PLAYER_GHOST)
    {
        // OnDeath: el fantasma sale derecho, de donde queda la cabeza (2 * (center.y - y))
        static GameState ghost;
        ghost = s;
        ghost.y -= 124;
        draw_player(r, ghost, a.cuphead);
    }
    else
        mirrored(r, reversed, s.y, [&] { draw_player(r, s, a.cuphead); });
}

void draw_shots(SDL_Renderer *r, const GameState &s, const Assets &a, bool reversed)
{
    // El core guarda el rayo de forma que su caja quede bajo el techo: se refleja sobre su propio centro (y + 76).
    SuperBeamView beam = {};
    const bool on = reversed && game_super_beam_view(&s, &beam);
    mirrored(r, on, beam.y + 76, [&] { draw_bullets(r, s, a.cuphead); });
}

// Reloj y posiciones entre dos pasos de simulacion.
void interpolate(const GameState &now, FunhouseView &v, FunhouseEnemyView &e)
{
    static FunhouseView pv;
    static FunhouseEnemyView pe;
    if (!g_prev_game_state || g_render_alpha >= .999f || g_prev_game_state->level_id != now.level_id ||
        !funhouse_view(g_prev_game_state, &pv) || !funhouse_enemy_view(g_prev_game_state, &pe))
        return;
    v.cam_x = render_lerp_pos(pv.cam_x, v.cam_x, g_render_alpha);
    v.cam_y = render_lerp_pos(pv.cam_y, v.cam_y, g_render_alpha);
    if (pv.gravity_reversed == v.gravity_reversed)
        v.down_y = render_lerp_pos(pv.down_y, v.down_y, g_render_alpha);
    for (uint32_t i = 0; i < e.count; ++i)
        for (uint32_t j = 0; j < pe.count; ++j)
        {
            FunhousePiece &p = e.items[i];
            const FunhousePiece &q = pe.items[j];
            // un hueco reutilizado empieza con el reloj a cero
            if (q.id != p.id || (p.kind == FH_FX && (q.act != p.act || q.t > p.t)))
                continue;
            p.x = render_lerp_pos(q.x, p.x, g_render_alpha, 120);
            p.y = render_lerp_pos(q.y, p.y, g_render_alpha, 120);
            break;
        }
}
} // namespace

} // namespace funhouse

void draw_funhouse_world(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    using namespace funhouse;
    static FunhouseEnemyView e;
    static Queue queue;
    FunhouseView v = {};
    if (!funhouse_view(&state, &v) || !funhouse_enemy_view(&state, &e))
        return;
    interpolate(state, v, e);
    g_cam_x = v.cam_x + state.shake_x;
    g_cam_y = v.cam_y + state.shake_y;
    g_cam_zoom = ZOOM;
    SDL_SetRenderDrawColor(r, 0, 0, 0, 255);
    SDL_RenderClear(r);

    queue.n = 0;
    queue_pieces(e, queue);

    const bool reversed = v.gravity_reversed != 0;
    int next = 0, step = 0;
    // Todo lo que Unity dibuja antes de (layer, order), y Cuphead con sus balas y chispas en su sitio.
    const auto advance = [&](int layer, int order) {
        const auto player_steps = [&](int upto_layer, int upto_order) {
            const auto reached = [&](int l, int o) { return l < upto_layer || (l == upto_layer && o < upto_order); };
            if (step == 0 && reached(PLAYER, 0))
                ++step, draw_cuphead(r, state, assets, v);
            if (step == 1 && reached(PROJECTILES, 1))
                ++step, draw_shots(r, state, assets, reversed);
            if (step == 2 && reached(EFFECTS, 1))
                ++step, draw_player_vfx(r, state, assets, false, reversed);
        };
        for (; next < queue.n; ++next)
        {
            const Item &i = queue.items[next];
            if (i.layer > layer || (i.layer == layer && i.order >= order))
                break;
            player_steps(i.layer, i.order);
            draw_item(r, assets, e, i);
        }
        player_steps(layer, order);
    };
    for (const funhouse_bg::Decor &d : funhouse_bg::decor)
    {
        advance(d.layer, d.order);
        draw_decor(r, assets, d, state.world_time);
    }
    advance(255, 0);
}
