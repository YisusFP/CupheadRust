// Super Arts II y III: PlayerSuperInvincible.cs, PlayerSuperGhost.cs y PlayerSuperGhostHeart.cs, con las posiciones y
// ordenes de sus prefabs y los clips de super_arts_clips.h (tools/pack_supers.py). El estado viene del core
// (SuperArtsView); aqui solo se guardan los destellos, que en el original son al azar.
#include "render_supers.h"
#ifndef __PSP__
#include "super_arts_pages.h"
#endif
#include <algorithm>
#include <cmath>
#include <cstdio>

const PaletteTone SUPER_GOLD = {{{0.299f, 0.587f, 0.114f, 0.0f},
                                 {0.2603f, 0.5110f, 0.0992f, 0.0f},
                                 {0.0387f, 0.0760f, 0.0148f, 0.0f}}};

namespace
{
// Donde esta el super y como se refleja; `sin`/`cos`, su giro.
struct Root
{
    float x, y;
    int8_t sx, sy;
    float sin = 0.0f, cos = 1.0f;
};
// localPosition de las piezas de los prefabs.
constexpr float CUP_X = -34.0f, CUP_Y = 139.0f, CUP_FX_Y = 169.0f;
constexpr float RAYS_X = -19.0f, RAYS_Y = 154.0f, TOP_Y = 114.1f, SPIN_Y = 150.0f;
constexpr float BOLT_X = -39.0f, BOLT_Y = 188.0f, BORN_X = -20.0f, BORN_Y = 157.0f;
// ResetSpriteOrder: hasta aqui el jugador sale por delante del vaso.
constexpr float CUP_BEHIND = 2.75f;
constexpr float DIM = 0.451f;

float g_ground = -1.0e9f;    // suelo del jugador en el ultimo cuadro
float g_cup_ground = -1.0e9f; // el de cuando empezo el super

struct Spark
{
    bool on;
    uint8_t first, count;
    float x, y, t, angle;
};
constexpr int MAX_SPARKS = 6; // cada 0.1 s sale uno y el mas largo dura 0.33
Spark g_sparks[MAX_SPARKS] = {};
float g_spark_clock = 0.0f;
int g_spark_count = 0;
uint32_t g_spark_seed = 0x5EED;

#ifndef __PSP__
constexpr int MAX_PAGES = 6, MAX_PIECES = 64; // de un cuadro; lo comprueba tools/pack_supers.py
struct Loaded
{
    int super_art = 0;
    bool mugman = false;
    Sprite fx[MAX_PAGES] = {};
    Sprite hero[MAX_PAGES] = {};
} g_sheets;
#endif

float random_between(float a, float b)
{
    g_spark_seed = g_spark_seed * 1664525u + 1013904223u;
    return a + (b - a) * ((float)(g_spark_seed >> 16) / 65535.0f);
}

// Cuadro `t` de un clip de `n`, a 24 por segundo; el ultimo se queda.
int frame_at(float t, int n) { return std::min(n - 1, std::max(0, (int)(t * SUPER_FPS + 0.01f))); }

/// Un cuadro del super `art`, con su pivote en (ox, oy) del prefab.
void put(SDL_Renderer *r, int art, int frame, const Root &root, float ox, float oy, float alpha = 1.0f, float size = 1.0f)
{
    if (frame < 0 || alpha <= 0.003f)
        return;
    const float px = to_screen_fx(root.x), py = to_screen_fy(root.y), z = g_cam_zoom * size;
#ifdef __PSP__
    const SuperBankView *bank = psp_super_bank(art);
    if (!bank)
        return;
    const SuperFrame &f = bank->frames[frame];
    if (f.unit == 0.0f)
    {
        psp_super_shapes(r, f, px + ox * root.sx * z, py - oy * root.sy * z, z * root.sx, z * root.sy, alpha);
        return;
    }
    const SuperPiece *pieces = bank->pieces;
#else
    const int shared = art == SUPER_INVINCIBLE ? (int)(sizeof(SUPER2_FX_FRAMES) / sizeof(SuperFrame))
                                               : (int)(sizeof(SUPER3_FX_FRAMES) / sizeof(SuperFrame));
    const bool own = frame >= shared, mm = g_sheets.mugman;
    const int at = own ? frame - shared : frame;
    const SuperFrame &f = art == SUPER_INVINCIBLE ? (own ? (mm ? SUPER2_MM_FRAMES : SUPER2_CH_FRAMES) : SUPER2_FX_FRAMES)[at]
                                                  : (own ? (mm ? SUPER3_MM_FRAMES : SUPER3_CH_FRAMES) : SUPER3_FX_FRAMES)[at];
    const SuperPiece *pieces = art == SUPER_INVINCIBLE ? (own ? (mm ? SUPER2_MM_PIECES : SUPER2_CH_PIECES) : SUPER2_FX_PIECES)
                                                       : (own ? (mm ? SUPER3_MM_PIECES : SUPER3_CH_PIECES) : SUPER3_FX_PIECES);
    const Sprite *pages = own ? g_sheets.hero : g_sheets.fx;
#endif
    const Uint8 a = (Uint8)(alpha * 255.0f + 0.5f);
#ifdef __PSP__
    // La pantalla crece hacia abajo: el giro del mundo va al reves.
    const float angle = root.sin == 0.0f ? 0.0f : -std::atan2(root.sin, root.cos) * 57.2957795f;
    const int flip = (root.sx < 0 ? SDL_FLIP_HORIZONTAL : 0) | (root.sy < 0 ? SDL_FLIP_VERTICAL : 0);
    for (int k = 0; k < f.count; ++k)
    {
        const SuperPiece &p = pieces[f.first + k];
        SDL_Texture *tex = bank->pages + p.page;
        const float w = p.w * f.unit, h = p.h * f.unit;
        const float left = ox + f.left + p.dx * f.unit, top = oy + f.top - p.dy * f.unit;
        const float rx = (root.sx < 0 ? -left - w : left) * z, ry = (root.sy < 0 ? top - h : -top) * z;
        const SDL_Rect src = {p.x, p.y, p.w, p.h};
        const SDL_FRect dst = {px + rx, py + ry, w * z, h * z};
        const SDL_FPoint pivot = {-rx, -ry};
        if (a != 255)
            SDL_SetTextureAlphaMod(tex, a);
        SDL_RenderCopyExF(r, tex, &src, &dst, angle, angle == 0.0f ? nullptr : &pivot, (SDL_RendererFlip)flip);
        if (a != 255)
            SDL_SetTextureAlphaMod(tex, 255);
    }
#else
    // Todo el cuadro de una vez. Dos trozos vecinos calculan igual su borde comun: no queda raya entre ellos.
    SDL_Vertex mesh[MAX_PIECES * 4];
    int index[MAX_PIECES * 6];
    for (int page = 0, left = f.count; left > 0 && page < MAX_PAGES; ++page)
    {
        SDL_Texture *tex = pages[page].tex;
        const float uw = 1.0f / std::max(1, pages[page].w), uh = 1.0f / std::max(1, pages[page].h);
        int n = 0;
        for (int k = 0; k < f.count; ++k)
        {
            const SuperPiece &p = pieces[f.first + k];
            if (p.page != page)
                continue;
            --left;
            for (int c = 0; c < 4; ++c)
            {
                const int cx = (c & 1) * p.w, cy = (c >> 1) * p.h;
                const float x = (ox + f.left + (p.dx + cx) * f.unit) * root.sx * z;
                const float y = (oy + f.top - (p.dy + cy) * f.unit) * root.sy * z;
                mesh[n * 4 + c] = {{px + x * root.cos - y * root.sin, py - x * root.sin - y * root.cos},
                                   {255, 255, 255, a},
                                   {(p.x + cx) * uw, (p.y + cy) * uh}};
            }
            static const int QUAD[6] = {0, 1, 2, 1, 3, 2};
            for (int c = 0; c < 6; ++c)
                index[n * 6 + c] = n * 4 + QUAD[c];
            ++n;
        }
        if (n && tex)
            SDL_RenderGeometry(r, tex, mesh, n * 4, index, n * 6);
    }
#endif
}

/// ScreenEffects: negro sobre todo y las lineas de velocidad, siempre a pantalla completa.
void put_screen(SDL_Renderer *r, int art, int lines, float dim, float alpha)
{
    if (dim > 0.0f)
    {
        SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(r, 0, 0, 0, (Uint8)(dim * 255.0f + 0.5f));
        const SDL_Rect all = {0, 0, 1280, 720};
        SDL_RenderFillRect(r, &all);
        SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
    }
    const float zoom = g_cam_zoom;
    g_cam_zoom = 1.0f;
    put(r, art, lines, {g_cam_x, g_cam_y, 1, 1}, 0.0f, 0.0f, alpha);
    g_cam_zoom = zoom;
}

float fade(float frame, float from, float to) { return std::min(1.0f, std::max(0.0f, (to - frame) / (to - from))); }

template <int N> int cell(const int16_t (&line)[N], float t) { return line[frame_at(t, N)]; }

void put_cup(SDL_Renderer *r, const SuperArtsView &v)
{
    put(r, SUPER_INVINCIBLE, cell(SUPER2_CUP, v.clip_t), {v.x, v.y, v.facing, v.scale_y}, CUP_X, CUP_Y);
}

/// ShadowGround: bajo el vaso o, si empezo en el aire, en el suelo y mas chica cuanto mas lejos (BigCupAppears).
void put_cup_shadow(SDL_Renderer *r, const SuperArtsView &v)
{
    Root root = {v.x, v.y, v.facing, v.scale_y};
    float size = 1.0f;
    if (v.airborne)
    {
        if (v.clip_t < 0.25f)
            return;
        root.y = g_cup_ground - 15.0f;
        size = 1.0f - std::fabs(v.y - root.y) / 500.0f;
        if (size <= 0.0f)
            return;
    }
    put(r, SUPER_INVINCIBLE, cell(SUPER2_SHADOW, v.clip_t), root, 0.0f, 0.0f, 1.0f, size);
}

/// sparkle_cr: un destello cada 0.1 s en un sitio al azar alrededor del jugador (colliderManager de pie: 50x105).
void step_sparks(const GameState &state, const SuperArtsView &v)
{
    // Clown_Horseshoe_Yellow_Sparkle: cuatro clips.
    static const uint8_t FIRST[4] = {0, 7, 11, 19}, COUNT[4] = {7, 4, 8, 4};
    float dt = v.fx_t - g_spark_clock;
    if (v.fx_t <= 0.0f || dt < 0.0f)
    {
        for (Spark &s : g_sparks)
            s.on = false;
        g_spark_count = 0;
        dt = 0.0f;
    }
    g_spark_clock = v.fx_t;
    for (Spark &s : g_sparks)
        if (s.on && (s.t += dt) * SUPER_FPS >= s.count)
            s.on = false;
    const float ends = 4.6f; // StopCoroutine al acabar invincibility_fx_cr
    while (v.fx_t > 0.0f && v.fx_t < ends && g_spark_count * 0.1f <= v.fx_t)
    {
        Spark &s = g_sparks[g_spark_count++ % MAX_SPARKS];
        const int kind = (int)random_between(0.0f, 3.999f);
        s = {true, FIRST[kind], COUNT[kind], state.x + random_between(-50.0f, 50.0f), state.y + random_between(-52.5f, 157.5f),
             0.0f, random_between(0.0f, 6.2831853f)};
    }
}

/// Posicion del fantasma entre dos pasos de simulacion (PC a mas de 60 Hz).
void between_steps(SuperArtsView &v)
{
#ifndef __PSP__
    SuperArtsView was;
    if (!g_prev_game_state || g_render_alpha >= 0.999f || !game_super_arts_view(g_prev_game_state, &was))
        return;
    if (was.ghost != SUPER_GHOST_OFF && v.ghost != SUPER_GHOST_OFF)
    {
        v.ghost_x = render_lerp_pos(was.ghost_x, v.ghost_x, g_render_alpha);
        v.ghost_y = render_lerp_pos(was.ghost_y, v.ghost_y, g_render_alpha);
    }
    if (was.heart && v.heart)
        v.heart_y = render_lerp_pos(was.heart_y, v.heart_y, g_render_alpha);
#else
    (void)v;
#endif
}

bool view(SDL_Renderer *r, const GameState &state, SuperArtsView &v)
{
    if (!game_super_arts_view(&state, &v))
        return false;
#ifndef __PSP__
    supers_prepare(r, v.equipped, render_player_is_mugman());
#else
    (void)r;
#endif
    between_steps(v);
    return true;
}
} // namespace

bool g_supers_under = true;
void supers_note_ground(float y) { g_ground = y; }

void draw_supers_under(SDL_Renderer *r, const GameState &state)
{
    SuperArtsView v;
    if (!view(r, state, v))
        return;
    if (v.clip == SUPER_INVINCIBLE)
    {
        if (v.intro && v.clip_t < 0.25f)
            g_cup_ground = g_ground;
        put_cup_shadow(r, v);
        put(r, SUPER_INVINCIBLE, cell(SUPER2_DUST, v.clip_t), {v.x, v.y, v.facing, v.scale_y}, CUP_X, CUP_Y);
    }
    step_sparks(state, v);
    for (const Spark &s : g_sparks)
        if (s.on)
            put(r, SUPER_INVINCIBLE, SUPER2_SPARK + s.first + std::min(s.count - 1, (int)(s.t * SUPER_FPS)),
                {s.x, s.y, 1, 1, std::sin(s.angle), std::cos(s.angle)}, 0.0f, 0.0f);
    if (v.clip == SUPER_INVINCIBLE && !v.intro && v.clip_t < CUP_BEHIND)
        put_cup(r, v);
    if (v.heart)
        put(r, SUPER_GHOST, SUPER3_HEART[(int)(v.heart_t * SUPER_FPS + 0.01f) % 8], {v.heart_x, v.heart_y, 1, v.heart}, 0.0f, 0.0f);
}

void draw_supers_over(SDL_Renderer *r, const GameState &state)
{
    SuperArtsView v;
    if (!view(r, state, v))
        return;
    const float frame = v.clip_t * SUPER_FPS;
    if (v.clip == SUPER_INVINCIBLE)
    {
        const Root root = {v.x, v.y, v.facing, v.scale_y};
        if (v.intro)
        {
            const float k = frame < 27.0f ? 1.0f - 0.055f * frame / 27.0f : 0.945f * fade(frame, 27.0f, 30.0f);
            put_screen(r, SUPER_INVINCIBLE, cell(SUPER2_LINES, v.clip_t), DIM * k, k);
            put(r, SUPER_INVINCIBLE, cell(SUPER2_FX, v.clip_t), root, CUP_X, CUP_FX_Y);
        }
        if (v.intro || v.clip_t >= CUP_BEHIND)
            put_cup(r, v);
        return;
    }
    if (v.clip == SUPER_GHOST)
    {
        const Root root = {v.x, v.y, v.facing, v.scale_y};
        const float k = fade(frame, 61.0f, 63.0f);
        if (k > 0.0f)
        {
            put_screen(r, SUPER_GHOST, cell(SUPER3_LINES, v.clip_t), DIM * k, k);
            put(r, SUPER_GHOST, cell(SUPER3_RAYS, v.clip_t), root, RAYS_X, RAYS_Y, k);
        }
        put(r, SUPER_GHOST, cell(SUPER3_BODY, v.clip_t), root, 0.0f, 0.0f);
        if (!v.airborne)
            put(r, SUPER_GHOST, cell(SUPER3_SHADOW, v.clip_t), root, 0.0f, 0.0f);
        put(r, SUPER_GHOST, cell(SUPER3_TOP, v.clip_t), root, 0.0f, frame < 11.99f ? 0.0f : TOP_Y);
        return;
    }
    if (v.ghost == SUPER_GHOST_OFF)
        return;
    const Root root = {v.ghost_x, v.ghost_y, v.facing, v.scale_y, v.ghost_sin, v.ghost_cos};
    if (v.ghost == SUPER_GHOST_SLOW)
        put(r, SUPER_GHOST, SUPER3_SLOW[(int)(v.ghost_t * SUPER_FPS + 0.01f) % 16], root, 0.0f, SPIN_Y);
    else if (v.ghost == SUPER_GHOST_FAST)
        put(r, SUPER_GHOST, SUPER3_FAST[(int)(v.ghost_t * SUPER_FPS + 0.01f) % 8], root, 0.0f, SPIN_Y);
    else
    {
        put(r, SUPER_GHOST, cell(SUPER3_BOLT, v.ghost_t), root, BOLT_X, BOLT_Y);
        put(r, SUPER_GHOST, cell(SUPER3_BLAST, v.ghost_t), root, RAYS_X, RAYS_Y);
        put(r, SUPER_GHOST, cell(SUPER3_BORN, v.ghost_t), root, BORN_X, BORN_Y);
    }
}

#ifndef __PSP__
SDL_Texture *(*g_gold_frame)(SDL_Renderer *r, int page, SDL_Rect &src) = nullptr;

void supers_prepare(SDL_Renderer *r, int super_art, bool mugman)
{
    if (super_art != SUPER_INVINCIBLE && super_art != SUPER_GHOST)
        super_art = 0;
    if (super_art == g_sheets.super_art && (mugman == g_sheets.mugman || !super_art))
        return;
    for (Sprite &s : g_sheets.fx)
        free_sprite(s);
    for (Sprite &s : g_sheets.hero)
        free_sprite(s);
    g_sheets.super_art = super_art;
    g_sheets.mugman = mugman;
    if (!super_art)
        return;
    const bool two = super_art == SUPER_INVINCIBLE;
    const int fx = two ? SUPER2_FX_PAGES : SUPER3_FX_PAGES;
    const int hero = mugman ? (two ? SUPER2_MM_PAGES : SUPER3_MM_PAGES) : (two ? SUPER2_CH_PAGES : SUPER3_CH_PAGES);
    static_assert(SUPER2_FX_PAGES <= MAX_PAGES && SUPER3_FX_PAGES <= MAX_PAGES, "faltan huecos en Loaded");
    char path[64];
    for (int i = 0; i < fx; ++i)
    {
        std::snprintf(path, sizeof(path), "assets/super%d_fx_%d.png", super_art, i);
        g_sheets.fx[i] = load_sprite(r, path);
    }
    for (int i = 0; i < hero; ++i)
    {
        std::snprintf(path, sizeof(path), "assets/super%d_%s_%d.png", super_art, mugman ? "mm" : "ch", i);
        g_sheets.hero[i] = load_sprite(r, path);
    }
}
#endif
