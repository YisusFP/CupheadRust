// Render de niveles custom (LEVEL_CUSTOM): su arte (.charte) si lo trae, y formas de colores para lo que no tenga dibujo.
#include "custom_art.h"
#include "render_plane.h"
#include "rig_art.h"
#include "wally_art.h"
#include <algorithm>
#include <cmath>
#include <stb_image.h>

namespace
{
constexpr float PI_F = 3.14159265f;

void set_color(SDL_Renderer *r, uint8_t cr, uint8_t cg, uint8_t cb, uint8_t ca = 255)
{
    SDL_SetRenderDrawBlendMode(r, ca < 255 ? SDL_BLENDMODE_BLEND : SDL_BLENDMODE_NONE);
    SDL_SetRenderDrawColor(r, cr, cg, cb, ca);
}

void fill_rect_world(SDL_Renderer *r, float x, float y, float hw, float hh,
                     uint8_t cr, uint8_t cg, uint8_t cb, uint8_t ca = 255)
{
    set_color(r, cr, cg, cb, ca);
    SDL_FRect dst{to_screen_fx(x - hw), to_screen_fy(y + hh), hw * 2.0f * g_cam_zoom, hh * 2.0f * g_cam_zoom};
    SDL_RenderFillRectF(r, &dst);
}

void outline_rect_world(SDL_Renderer *r, float x, float y, float hw, float hh,
                        uint8_t cr, uint8_t cg, uint8_t cb, uint8_t ca = 255)
{
    set_color(r, cr, cg, cb, ca);
    SDL_FRect dst{to_screen_fx(x - hw), to_screen_fy(y + hh), hw * 2.0f * g_cam_zoom, hh * 2.0f * g_cam_zoom};
    SDL_RenderDrawRectF(r, &dst);
}

void fill_circle(SDL_Renderer *r, float wx, float wy, float rad,
                 uint8_t cr, uint8_t cg, uint8_t cb, uint8_t ca = 255)
{
    const float cx = to_screen_fx(wx);
    const float cy = to_screen_fy(wy);
    const float sr = std::max(1.0f, rad * g_cam_zoom);
    constexpr int SEGS = 20;
    SDL_Vertex verts[SEGS + 1];
    int idx[SEGS * 3];
    SDL_Color col{cr, cg, cb, ca};
    verts[0] = {{cx, cy}, col, {0.0f, 0.0f}};
    for (int i = 0; i < SEGS; ++i)
    {
        const float a = (float)i * (2.0f * PI_F / (float)SEGS);
        verts[i + 1] = {{cx + std::cos(a) * sr, cy + std::sin(a) * sr}, col, {0.0f, 0.0f}};
        idx[i * 3 + 0] = 0;
        idx[i * 3 + 1] = i + 1;
        idx[i * 3 + 2] = (i + 1 < SEGS) ? (i + 2) : 1;
    }
    SDL_SetRenderDrawBlendMode(r, ca < 255 ? SDL_BLENDMODE_BLEND : SDL_BLENDMODE_NONE);
    SDL_RenderGeometry(r, nullptr, verts, SEGS + 1, idx, SEGS * 3);
}

void outline_circle(SDL_Renderer *r, float wx, float wy, float rad,
                    uint8_t cr, uint8_t cg, uint8_t cb, uint8_t ca = 255)
{
    const float cx = to_screen_fx(wx);
    const float cy = to_screen_fy(wy);
    const float sr = std::max(1.0f, rad * g_cam_zoom);
    constexpr int SEGS = 24;
    SDL_FPoint pts[SEGS + 1];
    for (int i = 0; i <= SEGS; ++i)
    {
        const float a = (float)i * (2.0f * PI_F / (float)SEGS);
        pts[i] = {cx + std::cos(a) * sr, cy + std::sin(a) * sr};
    }
    set_color(r, cr, cg, cb, ca);
    SDL_RenderDrawLinesF(r, pts, SEGS + 1);
}

void fill_beam(SDL_Renderer *r, const CustomBeamView &b, uint8_t cr, uint8_t cg, uint8_t cb, uint8_t ca)
{
    const float rad = b.angle * (PI_F / 180.0f);
    const float dx = std::cos(rad) * b.length;
    const float dy = std::sin(rad) * b.length;
    const float nx = -std::sin(rad) * (b.width * 0.5f);
    const float ny = std::cos(rad) * (b.width * 0.5f);
    SDL_Color col{cr, cg, cb, ca};
    SDL_Vertex verts[4] = {
        {{to_screen_fx(b.x + nx), to_screen_fy(b.y + ny)}, col, {0.0f, 0.0f}},
        {{to_screen_fx(b.x - nx), to_screen_fy(b.y - ny)}, col, {0.0f, 0.0f}},
        {{to_screen_fx(b.x + dx - nx), to_screen_fy(b.y + dy - ny)}, col, {0.0f, 0.0f}},
        {{to_screen_fx(b.x + dx + nx), to_screen_fy(b.y + dy + ny)}, col, {0.0f, 0.0f}},
    };
    const int idx[6] = {0, 1, 2, 0, 2, 3};
    SDL_SetRenderDrawBlendMode(r, ca < 255 ? SDL_BLENDMODE_BLEND : SDL_BLENDMODE_NONE);
    SDL_RenderGeometry(r, nullptr, verts, 4, idx, 6);
}

void draw_arena(SDL_Renderer *r, const CustomArenaView &a)
{
    set_color(r, 22, 27, 38);
    SDL_RenderClear(r);

    // Cuadricula cada 100 px dentro de la arena
    const float x0 = std::floor(a.min_x / 100.0f) * 100.0f;
    const float y0 = std::floor(a.ground_y / 100.0f) * 100.0f;
    set_color(r, 38, 46, 64);
    for (float x = x0; x <= a.max_x + 100.0f; x += 100.0f)
    {
        const float sx = to_screen_fx(x);
        SDL_RenderDrawLineF(r, sx, to_screen_fy(a.ceiling_y), sx, to_screen_fy(a.ground_y));
    }
    for (float y = y0; y <= a.ceiling_y; y += 100.0f)
    {
        const float sy = to_screen_fy(y);
        SDL_RenderDrawLineF(r, to_screen_fx(a.min_x), sy, to_screen_fx(a.max_x), sy);
    }

    // Suelo normal o foso de peligro
    const float floor_sy = to_screen_fy(a.ground_y);
    if (a.hazard_floor)
    {
        set_color(r, 150, 32, 32);
        SDL_FRect f{0.0f, floor_sy, 1280.0f, 720.0f - floor_sy + 4.0f};
        SDL_RenderFillRectF(r, &f);
        set_color(r, 240, 110, 48);
        for (float x = -700.0f; x < 700.0f; x += 48.0f)
        {
            const float sx = to_screen_fx(x);
            SDL_RenderDrawLineF(r, sx, floor_sy, sx + 18.0f, floor_sy + 24.0f);
            SDL_RenderDrawLineF(r, sx + 1.0f, floor_sy, sx + 19.0f, floor_sy + 24.0f);
        }
    }
    else
    {
        set_color(r, 62, 68, 78);
        SDL_FRect f{0.0f, floor_sy, 1280.0f, 720.0f - floor_sy + 4.0f};
        SDL_RenderFillRectF(r, &f);
        set_color(r, 130, 145, 165);
        SDL_RenderDrawLineF(r, to_screen_fx(a.min_x), floor_sy, to_screen_fx(a.max_x), floor_sy);
    }

    // Limites laterales y techo
    set_color(r, 92, 112, 148, 180);
    SDL_RenderDrawLineF(r, to_screen_fx(a.min_x), to_screen_fy(a.ceiling_y), to_screen_fx(a.min_x), floor_sy);
    SDL_RenderDrawLineF(r, to_screen_fx(a.max_x), to_screen_fy(a.ceiling_y), to_screen_fx(a.max_x), floor_sy);
    SDL_RenderDrawLineF(r, to_screen_fx(a.min_x), to_screen_fy(a.ceiling_y), to_screen_fx(a.max_x), to_screen_fy(a.ceiling_y));
}

void draw_boss_bar(SDL_Renderer *r, const CustomBossView &b)
{
    if (b.max_hp <= 0.0f)
        return;
    const float frac = std::max(0.0f, std::min(1.0f, b.hp / b.max_hp));
    const float w = 420.0f;
    const float h = 14.0f;
    const float x = (1280.0f - w) * 0.5f;
    const float y = 20.0f;
    set_color(r, 16, 20, 28, 220);
    SDL_FRect bg{x - 2.0f, y - 2.0f, w + 4.0f, h + 4.0f};
    SDL_RenderFillRectF(r, &bg);
    if (b.hit_flash > 0.0f)
        set_color(r, 255, 255, 255);
    else if (b.vulnerable)
        set_color(r, 224, 72, 72);
    else
        set_color(r, 130, 140, 155);
    SDL_FRect fg{x, y, w * frac, h};
    SDL_RenderFillRectF(r, &fg);
    set_color(r, 210, 220, 235);
    SDL_RenderDrawRectF(r, &bg);
}

// Todo lo que se queda detras del jugador.
void draw_shapes(SDL_Renderer *r, const CustomView &v)
{
    // Plataformas activas
    for (uint32_t i = 0; i < v.plats.n && i < CUSTOM_MAX_PLATS; ++i)
    {
        const CustomPlatView &p = v.plats.items[i];
        fill_rect_world(r, p.x, p.top_y - 10.0f, p.half_w, 10.0f, 70, 86, 114, 240);
        if (p.ridden)
            fill_rect_world(r, p.x, p.top_y - 2.0f, p.half_w, 2.5f, 248, 206, 78);
        else
            fill_rect_world(r, p.x, p.top_y - 2.0f, p.half_w, 2.5f, 175, 200, 235);
    }

    // Silueta del jefe
    const CustomBossView &b = v.boss;
    if (b.max_hp > 0.0f && b.half_w > 0.0f)
    {
        if (b.dead)
            fill_rect_world(r, b.x, b.y, b.half_w, b.half_h, 70, 70, 80, 90);
        else if (b.hit_flash > 0.0f)
            fill_rect_world(r, b.x, b.y, b.half_w, b.half_h, 255, 255, 255, 110);
        else if (b.vulnerable)
            fill_rect_world(r, b.x, b.y, b.half_w, b.half_h, 72, 92, 130, 85);
        else
            fill_rect_world(r, b.x, b.y, b.half_w, b.half_h, 90, 95, 110, 70);
        outline_rect_world(r, b.x, b.y, b.half_w, b.half_h, 190, 205, 230, b.dead ? 70 : 170);
    }

    // Cajas Hurt / Hazard / Both
    for (uint32_t i = 0; i < v.boxes.n && i < CUSTOM_MAX_BOXES; ++i)
    {
        const CustomBoxView &bx = v.boxes.items[i];
        uint8_t cr = 58, cg = 208, cb = 112; // Hurt
        if (bx.hurt && bx.hazard) { cr = 240; cg = 150; cb = 48; }
        else if (bx.hazard) { cr = 232; cg = 72; cb = 72; }
        if (!bx.open)
        {
            if (bx.circle)
                outline_circle(r, bx.x, bx.y, bx.half_w, 240, 210, 72, 180);
            else
                outline_rect_world(r, bx.x, bx.y, bx.half_w, bx.half_h, 240, 210, 72, 180);
            continue;
        }
        const bool flash = b.hit_flash > 0.0f && bx.hurt;
        if (flash) { cr = 255; cg = 255; cb = 255; }
        if (bx.circle)
        {
            fill_circle(r, bx.x, bx.y, bx.half_w, cr, cg, cb, flash ? 190 : 100);
            outline_circle(r, bx.x, bx.y, bx.half_w, cr, cg, cb, 235);
        }
        else
        {
            fill_rect_world(r, bx.x, bx.y, bx.half_w, bx.half_h, cr, cg, cb, flash ? 190 : 100);
            outline_rect_world(r, bx.x, bx.y, bx.half_w, bx.half_h, cr, cg, cb, 235);
        }
    }

    // Haces laser (aviso amarillo vs activo rojo-blanco)
    for (uint32_t i = 0; i < v.beams.n && i < CUSTOM_MAX_BEAMS; ++i)
    {
        const CustomBeamView &bm = v.beams.items[i];
        if (bm.active)
        {
            fill_beam(r, bm, 255, 72, 72, 220);
            CustomBeamView core = bm;
            core.width *= 0.4f;
            fill_beam(r, core, 255, 248, 220, 245);
        }
        else
        {
            const uint8_t pulse = (uint8_t)(70.0f + 90.0f * (0.5f + 0.5f * std::sin(bm.progress * 24.0f)));
            fill_beam(r, bm, 255, 220, 64, pulse);
        }
    }

    // Esbirros con barra de vida
    for (uint32_t i = 0; i < v.minions.n && i < CUSTOM_MAX_MINIONS; ++i)
    {
        const CustomMinionView &m = v.minions.items[i];
        uint8_t cr = m.parryable ? 255 : 156;
        uint8_t cg = m.parryable ? 96 : 92;
        uint8_t cb = m.parryable ? 196 : 230;
        if (m.hit_flash > 0.0f) { cr = 255; cg = 255; cb = 255; }
        fill_rect_world(r, m.x, m.y, m.half_w, m.half_h, cr, cg, cb, 200);
        outline_rect_world(r, m.x, m.y, m.half_w, m.half_h, 245, 230, 255, 240);
        if (m.max_hp > 0.0f)
        {
            const float f = std::max(0.0f, std::min(1.0f, m.hp / m.max_hp));
            fill_rect_world(r, m.x, m.y + m.half_h + 7.0f, m.half_w, 2.5f, 20, 20, 28, 220);
            fill_rect_world(r, m.x - m.half_w * (1.0f - f), m.y + m.half_h + 7.0f, m.half_w * f, 2.5f, 110, 240, 140);
        }
    }

    // Interruptores de parry
    for (uint32_t i = 0; i < v.switches.n && i < CUSTOM_MAX_SWITCHES; ++i)
    {
        const CustomSwitchView &sw = v.switches.items[i];
        if (sw.ready)
        {
            fill_circle(r, sw.x, sw.y, sw.r, 255, 100, 200, 220);
            fill_circle(r, sw.x, sw.y, sw.r * 0.45f, 255, 235, 250, 245);
        }
        else
        {
            fill_circle(r, sw.x, sw.y, sw.r, 95, 95, 110, 160);
            outline_circle(r, sw.x, sw.y, sw.r, 150, 150, 170, 200);
        }
    }
}

void draw_shots(SDL_Renderer *r, const CustomView &v)
{
    // Proyectiles del jefe
    for (uint32_t i = 0; i < v.projs.n && i < CUSTOM_MAX_PROJS; ++i)
    {
        const CustomProjView &p = v.projs.items[i];
        if (p.kind == 2)
            fill_circle(r, p.x, p.y, p.r, 255, 96, 200, 245);
        else
            fill_circle(r, p.x, p.y, p.r, 248, 128, 48, 245);
        fill_circle(r, p.x, p.y, p.r * 0.45f, 255, 248, 235, 245);
    }
}

// El arte cargado. El core lee `file` directamente: no se toca mientras este en uso.
struct
{
    std::vector<uint8_t> file;
    std::vector<SDL_Texture *> pages;
    bool background = false;
} g_art;

// El avion se dibuja como en los jefes de avion; el humo, las bombas y sus chispas salen de las hojas de Wally
// (load_isle2_assets con LEVEL_CUSTOM).
using namespace wally_art;
constexpr plane_art::Clips PLANE = {PuffA, ShrinkFx, GrowFx, HitDust, HitSpark, ParrySpark,
                                    Bomb, Blast, BlastDust, Magnet, MagnetZap, MagnetPop, MagnetTrailA,
                                    ExSpark, SmallDeathA};

// El avion entre dos cuadros de la simulacion.
PlaneView smooth_plane(PlaneView v)
{
    PlaneView was;
    if (!g_prev_game_state || g_render_alpha >= .999f || !custom_plane(g_prev_game_state, &was)) return v;
    const float k = g_render_alpha;
    v.x = render_lerp_pos(was.x, v.x, k), v.y = render_lerp_pos(was.y, v.y, k);
    for (size_t i = 0; i < PLANE_MAX_SHOTS; ++i)
    {
        PlaneShot &p = v.shots[i];
        const PlaneShot &q = was.shots[i];
        if (p.kind == q.kind && p.t >= q.t) p.x = render_lerp_pos(q.x, p.x, k), p.y = render_lerp_pos(q.y, p.y, k);
    }
    return v;
}
} // namespace

bool rig_art::upload_pages(SDL_Renderer *r, const std::vector<uint8_t> &file, std::vector<SDL_Texture *> &pages)
{
    const uint8_t *png = nullptr;
    for (uint32_t i = 0; const size_t len = rig_page(file.data(), file.size(), i, &png); ++i)
    {
        int w = 0, h = 0;
        unsigned char *pixels = stbi_load_from_memory(png, int(len), &w, &h, nullptr, 4);
        SDL_Surface *s = pixels ? SDL_CreateRGBSurfaceWithFormatFrom(pixels, w, h, 32, w * 4, SDL_PIXELFORMAT_RGBA32) : nullptr;
        SDL_Texture *tex = s ? SDL_CreateTextureFromSurface(r, s) : nullptr;
        SDL_FreeSurface(s);
        stbi_image_free(pixels);
        if (!tex)
        {
            std::fprintf(stderr, "Arte: no se pudo cargar la imagen %u: %s\n", i, SDL_GetError());
            free_pages(pages);
            return false;
        }
        SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
        SDL_SetTextureScaleMode(tex, SDL_ScaleModeLinear); // las piezas giran y se estiran
        pages.push_back(tex);
    }
    return true;
}

bool custom_art_open(SDL_Renderer *r, std::vector<uint8_t> file)
{
    custom_art_close();
    g_art.file = std::move(file);
    const int pages = custom_load_art(g_art.file.data(), g_art.file.size());
    if (pages < 0) std::fprintf(stderr, "Arte custom invalido (rc=%d); se veran formas de colores.\n", pages);
    g_art.background = custom_art_layers() > 0;
    if (pages > 0 && rig_art::upload_pages(r, g_art.file, g_art.pages)) return true;
    custom_art_close();
    return false;
}

void custom_art_close()
{
    custom_load_art(nullptr, 0);
    rig_art::free_pages(g_art.pages);
    g_art.file.clear();
    g_art.background = false;
}

bool draw_custom_boxes(SDL_Renderer *r, const GameState &state)
{
    static CustomView v;
    if (!custom_view(&state, &v)) return false;
    draw_shapes(r, v);
    draw_shots(r, v);
    draw_boss_bar(r, v.boss);
    float box[4];
    if (!custom_plane_box(&state, box)) return false;
    outline_rect_world(r, box[0], box[1], box[2], box[3], 80, 255, 80);
    return true;
}

void draw_custom_world(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    g_cam_x = state.cam_x + state.shake_x;
    g_cam_y = state.shake_y;
    g_cam_zoom = 1.0f;

    CustomArenaView arena = {};
    if (!custom_arena(&state, &arena))
        arena = {-615.0f, 615.0f, -250.0f, 360.0f, 0, {0, 0, 0}};
    if (g_art.background)
    {
        set_color(r, 0, 0, 0);
        SDL_RenderClear(r);
    }
    else
        draw_arena(r, arena);
    static CustomView v;
    if (!custom_view_undressed(&state, &v))
        return;

    // Con arte, el core da los sprites ya colocados; `v` trae solo lo que se quedo sin dibujo.
    static SpriteDraw sprites[1024];
    const int n = std::max(0, custom_scene(&state, g_prev_game_state, g_prev_game_state ? g_render_alpha : 1.0f, sprites, 1024));
    constexpr int PLAYER = 0, FRONT = 1000;
    rig_art::paint(r, g_art.pages, sprites, n, -32768, PLAYER);
    draw_shapes(r, v);

    PlaneView p = {};
    if (custom_plane(&state, &p))
    {
        p = smooth_plane(p);
        const isle2::Art fx{r, assets.isle2, clips, frames, state.world_time};
        static plane_art::Trail trail(PLANE);
        trail.update(fx, state, p, state.world_time);
        const plane_art::Plane plane{fx, assets, state, p, PLANE, trail};
        plane.small_shots();
        plane.body();
        rig_art::paint(r, g_art.pages, sprites, n, PLAYER, FRONT);
        draw_shots(r, v);
        plane.shots();
        plane.effects();
    }
    else
    {
        draw_player_shadow(r, state, assets.cuphead);
        draw_vfx(r, state, assets, true);
        draw_player(r, state, assets.cuphead);
        draw_bullets(r, state, assets.cuphead);
        draw_vfx(r, state, assets, false);
        rig_art::paint(r, g_art.pages, sprites, n, PLAYER, FRONT);
        draw_shots(r, v);
    }
    rig_art::paint(r, g_art.pages, sprites, n, FRONT);

    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
    if (v.boss.half_w > 0.0f) // la barra es para afinar el nivel: con el jefe ya dibujado no sale
        draw_boss_bar(r, v.boss);
}
