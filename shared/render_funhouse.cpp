// Funhouse Frazzle (scene_level_platforming_2_2F): decorado con parallax, bandas transportadoras, Cuphead (de cabeza con
// la gravedad invertida) y las piezas de render_funhouse_pieces.cpp, todo intercalado por SortingLayer y sortingOrder.
// La logica vive en core/src/levels/funhouse; aqui solo se dibuja lo que dan funhouse_view() y funhouse_enemy_view().
#include "render_funhouse.h"
#include "render_anim.h"
#include "render_supers.h"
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

#ifndef __PSP__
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

#endif

const Frame &bg_frame(int clip, float t) { return frame_at(funhouse_bg::clips, funhouse_bg::frames, clip, t); }

#ifdef __PSP__
// Sin lienzo ni mascara: cada hueco de la mascara son unos cuadrilateros fijos en el mundo y lo que corre es el dibujo.
// En la hoja viene repetido, asi que basta con empezar en la primera vuelta.
void draw_belt(const Sprite *pages, const funhouse_bg::Belt &b, float clock)
{
    SDL_Texture *tex = pages[b.page].tex;
    if (!tex)
        return;
    const float roll = b.step * std::fmod(funhouse_bg::belt_speed * clock + b.start + b.period, b.period);
    const float wx = g_cam_x - 640 / g_cam_zoom, wy = g_cam_y + 360 / g_cam_zoom, k = 1 / g_cam_zoom;
    const float *m = b.inverse;
    for (int i = b.first; i < b.first + b.count; ++i)
    {
        const funhouse_bg::BeltRun &run = funhouse_bg::belt_runs[i];
        SDL_FPoint points[4 * 32];
        int n = 0;
        for (int j = run.first; j < run.first + run.count && n < 32; ++j)
        {
            const funhouse_bg::BeltQuad &q = funhouse_bg::belt_quads[j];
            const float x0 = to_screen_fx(q.x0), x1 = to_screen_fx(q.x1);
            if (x1 <= 0 || x0 >= 1280)
                continue;
            SDL_FPoint *p = points + 4 * n++;
            p[0] = {x0, to_screen_fy(q.top0)};
            p[1] = {x0, to_screen_fy(q.low0)};
            p[2] = {x1, to_screen_fy(q.low1)};
            p[3] = {x1, to_screen_fy(q.top1)};
        }
        if (!n)
            continue;
        const float turn = b.period * std::floor((run.along - roll) / b.period);
        const float map[6] = {b.du * m[0] * k, -b.du * m[1] * k, b.u + b.du * (m[0] * wx + m[1] * wy + m[2] - roll - turn),
                              b.dv * m[3] * k, -b.dv * m[4] * k, b.v + b.dv * (m[3] * wx + m[4] * wy + m[5])};
        gu_mapped_quads(tex, points, n, map, true);
    }
}
#else
// Entre que x cae el hueco propio de cada banda. Su mascara ensena tambien un trozo de las vecinas, que traen su dibujo:
// sin este limite una pinta encima de la otra con las flechas a destiempo. Sale de own_holes (platforms/psp/pack_funhouse.py).
const float OWN_HOLE[][2] = {
    {22191, 23153}, {22209, 23167}, {19039, 19801}, {18865, 19361}, {20961, 21723}, {19547, 20249},
    {21460, 21954}, {17920, 18686}, {16884, 17650}, {20388, 20884}, {15743, 16505}, {15049, 15543},
    {16784, 17546}, {15692, 16456}, {14167, 14933}, {14087, 14851}, {17693, 18191}};
static_assert(sizeof(OWN_HOLE) / sizeof(OWN_HOLE[0]) == sizeof(funhouse_bg::belts) / sizeof(funhouse_bg::belts[0]), "una fila por banda");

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
    const float *own = OWN_HOLE[&belt - funhouse_bg::belts];
    const float left = std::max(window.x, to_screen_fx(own[0] - 4)), right = std::min(window.x + window.w, to_screen_fx(own[1] + 4));
    if (right <= left)
        return;
    SDL_Rect part = {int(std::ceil(left)), int(std::ceil(window.y)), 0, 0};
    part.w = int(right) - part.x;
    part.h = int(window.y + window.h) - part.y;
    const SDL_Rect screen = {0, 0, 1280, 720};
    SDL_Rect seen;
    if (!SDL_IntersectRect(&part, &screen, &seen))
        return;
    SDL_SetTextureBlendMode(layer, SDL_BLENDMODE_BLEND);
    SDL_RenderCopy(r, layer, &seen, &seen);
}
#endif

void draw_decor(SDL_Renderer *r, const Assets &a, const funhouse_bg::Decor &d, float clock)
{
#ifdef __PSP__
    if (d.belt >= 0)
    {
        draw_belt(a.isle2, funhouse_bg::belts[d.belt], clock);
        return;
    }
    const Sprite *pages = a.isle2; // todas las hojas del nivel van juntas
    const float scale = 1;
#else
    const Sprite *pages = a.isle2_bg;
    const float scale = funhouse_bg::clip_scale[d.clip];
#endif
    Quad q{&bg_frame(d.clip, clock), scale, d.x + g_cam_x * d.k, d.y + g_cam_y * d.k, d.sx, d.sy, d.rot};
    if (d.spin)
        q.rot += std::fmod(d.spin * clock, 360.f);
#ifndef __PSP__
    if (d.belt >= 0)
    {
        draw_belt(r, pages, funhouse_bg::belts[d.belt], q, clock);
        return;
    }
#endif
    draw_quad(r, pages, q);
}

#ifdef __PSP__
// Solo lo que asoma a la izquierda de la campana, por grupos de filas con el mismo corte. Las notas no giran ni se voltean.
void draw_note_beside(SDL_Renderer *r, const Assets &a, const FunhousePiece &tuba, const Quad &note)
{
    using namespace funhouse_art;
    const SpriteAnimDef &mask = clips[TubaMask];
    const Bell &bell = bells[int(std::max(0.f, tuba.t) * mask.fps + 1e-3f) % mask.count];
    for (const Frame *f = note.f;; ++f)
    {
        const float left = note.x + f->left, top = note.y + f->top;
        const auto width = [&](int row) {
            const float y = (top - (row + .5f) * f->uy - tuba.y) * tuba.sy; // respecto a la tuba, sin voltear
            const int at = int(std::floor((bell.top - y) / bell_row));
            if (at < 0 || at >= bell.count)
                return int(f->w);
            const float edge = tuba.x + bell_edge[bell.first + at] * tuba.sx;
            return std::max(0, std::min(int(f->w), int((edge - left) / f->ux + .5f)));
        };
        SDL_Texture *tex = a.isle2[f->page].tex;
        for (int row = 0; tex && row < f->h;)
        {
            const int w = width(row), from = row;
            while (++row < f->h && width(row) == w)
                ;
            if (!w)
                continue;
            const SDL_Rect src = {f->x, f->y + from, w, row - from};
            const SDL_FRect dst = {to_screen_fx(left), to_screen_fy(top - from * f->uy), w * f->ux * g_cam_zoom,
                                   (row - from) * f->uy * g_cam_zoom};
            SDL_RenderCopyF(r, tex, &src, &dst);
        }
        if (!f->more)
            return;
    }
}
#endif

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
#ifdef __PSP__
    if (owner)
        draw_note_beside(r, a, *owner, note);
    else
        draw_quad(r, a.isle2, note);
#else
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
#endif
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
#ifdef __PSP__
    // La PSP no necesita lienzo: el backend voltea cada sprite segun lo recibe.
    const float camera = g_cam_y;
    if (on)
        g_cam_y = 2 * mirror_y - camera;
    r->upside_down = on;
    draw();
    r->upside_down = false;
    g_cam_y = camera;
#else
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
#endif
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
    // Se apagan un momento los que no tocan, en vez de copiar el estado entero dos veces por cuadro.
    Vfx *list = const_cast<GameState &>(s).vfx;
    uint8_t was[MAX_VFX];
    for (int i = 0; i < MAX_VFX; ++i)
    {
        was[i] = list[i].active;
        if (on_floor(list[i].kind))
            list[i].active = 0;
    }
    draw_vfx(r, s, a, behind);
    for (int i = 0; i < MAX_VFX; ++i)
        list[i].active = 0;
    for (int i = 0; i < MAX_VFX; ++i)
        if (was[i] && on_floor(list[i].kind))
        {
            list[i].active = was[i];
            mirrored(r, true, list[i].y, [&] { draw_vfx(r, s, a, behind); });
            list[i].active = 0;
        }
    for (int i = 0; i < MAX_VFX; ++i)
        list[i].active = was[i];
}

void draw_cuphead(SDL_Renderer *r, const GameState &s, const Assets &a, const FunhouseView &v)
{
    const bool reversed = v.gravity_reversed != 0;
    // LevelPlayerShadow: en el suelo (o el techo) que encontro el raycast del motor, tambien en el dash
    if ((!s.grounded || s.dash_timer > 0) && s.hp > 0 && std::fabs(v.down_y) < 9000)
    {
        const float floor = reversed ? 2 * s.y - v.down_y : v.down_y;
        mirrored(r, reversed, s.y, [&] { draw_player_shadow_at(r, s, a.cuphead, floor); });
        supers_note_ground(v.down_y);
    }
    draw_player_vfx(r, s, a, true, reversed);
    if (reversed && s.anim_id == ANIM_PLAYER_GHOST)
    {
        // OnDeath: el fantasma sale derecho, de donde queda la cabeza (2 * (center.y - y))
        g_cam_y += 124;
        draw_player(r, s, a.cuphead);
        g_cam_y -= 124;
    }
    else
    {
        // Los Super Arts II y III ya traen su scale.y.
        draw_supers_under(r, s);
        g_supers_under = false;
        mirrored(r, reversed, s.y, [&] { draw_player(r, s, a.cuphead); });
        g_supers_under = true;
    }
}

void draw_shots(SDL_Renderer *r, const GameState &s, const Assets &a, bool reversed)
{
    // Solo reflejar el Super Beam (no las balas normales activas en pantalla).
    SuperBeamView beam = {};
    const bool on = reversed && game_super_beam_view(&s, &beam);
    g_defer_super_beam = on;
    draw_bullets(r, s, a.cuphead);
    g_defer_super_beam = false;
    if (on)
        mirrored(r, true, beam.y + 76, [&] { draw_super_beam(r, s); });
}

#ifndef __PSP__ // alli cada cuadro es un paso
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
#endif
} // namespace

} // namespace funhouse

void draw_funhouse_world(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    using namespace funhouse;
#ifdef __PSP__
    FunhouseEnemyView e; // 17 KB: en la pila, que como estaticos se los quitarian a las hojas de todos los niveles
    Queue queue;
#else
    static FunhouseEnemyView e;
    static Queue queue;
#endif
    FunhouseView v = {};
    if (!funhouse_view(&state, &v) || !funhouse_enemy_view(&state, &e))
        return;
#ifndef __PSP__
    interpolate(state, v, e);
#endif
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
#ifdef __PSP__
    for (int i = 0; i < funhouse_bg::decor_count; ++i)
    {
        const funhouse_bg::Decor &d = funhouse_bg::decor[i];
        if (g_cam_x < d.lo || g_cam_x > d.hi)
            continue;
#else
    for (const funhouse_bg::Decor &d : funhouse_bg::decor)
    {
#endif
        advance(d.layer, d.order);
        draw_decor(r, assets, d, state.world_time);
    }
    advance(255, 0);
}

#ifdef __PSP__
void draw_funhouse_mugshot(SDL_Renderer *r, const Assets &assets, float x, float y, float scale, double angle)
{
    for (const funhouse_art::Image *f = &funhouse_art::images[funhouse_art::mugshot];; ++f)
    {
        const SDL_Rect src = {f->x, f->y, f->w, f->h};
        const SDL_FRect dst = {x + f->left * scale, y - f->top * scale, f->w * f->ux * scale, f->h * f->uy * scale};
        const SDL_FPoint pivot = {x - dst.x, y - dst.y};
        if (SDL_Texture *tex = assets.isle2[f->page].tex)
            SDL_RenderCopyExF(r, tex, &src, &dst, angle, &pivot, SDL_FLIP_NONE);
        if (!f->more)
            return;
    }
}
#endif
