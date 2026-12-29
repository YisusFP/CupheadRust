#include "render_dice_box.h"
#include "render_isle3_box.h"
#include <cstdio>
#include <cstring>

namespace dice_box
{
namespace
{
// Cinco filas de tres puntos, de arriba abajo.
const char LETTERS[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789.-?!";
const uint16_t DOTS[] = {
    0x2BED, 0x6BAE, 0x3923, 0x6B6E, 0x79A7, 0x79A4, 0x396B, 0x5BED, 0x7497, 0x126A, // A-J
    0x5BAD, 0x4927, 0x5FED, 0x6B6D, 0x2B6A, 0x6BA4, 0x2B73, 0x6BAD, 0x388E, 0x7492, // K-T
    0x5B6F, 0x5B6A, 0x5BFD, 0x5AAD, 0x5A92, 0x72A7,                                 // U-Z
    0x7B6F, 0x2C97, 0x73E7, 0x73CF, 0x5BC9, 0x79CF, 0x79EF, 0x7292, 0x7BEF, 0x7BCF, // 0-9
    0x0002, 0x01C0, 0x7282, 0x2482,
};
static_assert(sizeof(DOTS) / sizeof(*DOTS) == sizeof(LETTERS) - 1, "a cada letra, su dibujo");
}

void text(SDL_Renderer *r, float x, float y, float size, const char *line, SDL_Color color)
{
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(r, color.r, color.g, color.b, color.a);
    for (; *line; ++line, x += size * 4)
    {
        const char *at = std::strchr(LETTERS, *line);
        if (!at) continue;
        const uint16_t dots = DOTS[at - LETTERS];
        for (int i = 0; i < 15; ++i)
            if (dots >> (14 - i) & 1)
            {
                const SDL_FRect dot = {x + float(i % 3) * size, y + float(i / 3) * size, size, size};
                SDL_RenderFillRectF(r, &dot);
            }
    }
}

void scene(SDL_Renderer *r, const GameState &s, const char *name, SDL_Color back, float hp, float max_hp, float flash)
{
    g_cam_x = s.cam_x + s.shake_x;
    g_cam_y = s.shake_y;
    g_cam_zoom = 1;
    SDL_SetRenderDrawColor(r, back.r, back.g, back.b, 255);
    SDL_RenderClear(r);
    text(r, 640.f - float(std::strlen(name)) * 6, 48, 3, name, {240, 240, 235, 255});
    if (max_hp <= 0) return;
    const float part = hp > 0 ? hp / max_hp : 0;
    const SDL_FRect frame = {430, 24, 420, 14}, full = {430, 24, 420 * part, 14};
    SDL_SetRenderDrawColor(r, 16, 18, 24, 255);
    SDL_RenderFillRectF(r, &frame);
    if (flash > 0) SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
    else SDL_SetRenderDrawColor(r, 214, 66, 58, 255);
    SDL_RenderFillRectF(r, &full);
}

void colliders(SDL_Renderer *r, const GameState &state)
{
    using namespace isle3_box;
    float all[DICE_MAX_SHAPES][6];
    const uint32_t n = dice_debug_shapes(&state, all, DICE_MAX_SHAPES);
    for (uint32_t i = 0; i < n; ++i)
    {
        const int kind = int(all[i][0]);
        const float x = all[i][1], y = all[i][2], a = all[i][3], b = all[i][4], deg = all[i][5] * 180 / PI_F;
        SDL_Color c = {235, 70, 60, 150}; // lastima
        if (kind <= 1) c = {245, 215, 70, 150};
        else if (kind == 4 || kind == 10) c = {255, 110, 200, 220};
        else if (kind == 5) c = {80, 120, 230, 220};
        else if (kind == 7) c = {90, 230, 100, 70};
        else if (kind >= 11) c = {150, 150, 155, 150};
        if (kind == 5) // la cara de arriba esta en `y`; el suelo no trae alto
        {
            const float tall = b > 0 ? b : 200;
            fill_rect(r, x, y - tall / 2, a, tall / 2, c.r, c.g, c.b, c.a);
        }
        else if (kind == 0 || kind == 3 || kind == 4 || kind == 12)
        {
            fill_circle(r, x, y, a, c.r, c.g, c.b, c.a);
            outline_circle(r, x, y, a, c.r, c.g, c.b);
        }
        else
            fill_obb(r, x, y, a, b, deg, c.r, c.g, c.b, c.a);
    }
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
}

void tag(SDL_Renderer *r, float x, float y, const char *name, SDL_Color c)
{
    const float sx = to_screen_fx(x), sy = to_screen_fy(y);
    SDL_SetRenderDrawColor(r, c.r, c.g, c.b, 255);
    SDL_RenderDrawLineF(r, sx - 6, sy, sx + 6, sy);
    SDL_RenderDrawLineF(r, sx, sy - 6, sx, sy + 6);
    text(r, sx - float(std::strlen(name)) * 4, sy + 9, 2, name, c);
}

void tag_clip(SDL_Renderer *r, float x, float y, const char *name, int clip, float t)
{
    char line[48];
    std::snprintf(line, sizeof line, "%s %d %.2f", name, clip, double(t));
    tag(r, x, y, line);
}

void player(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    isle3_box::draw_ground_player_and_fx(r, state, assets);
}

void player(SDL_Renderer *r, const GameState &state, const Assets &assets, const PlaneView &p)
{
    using namespace isle3_box;
    for (const PlaneShot &s : p.shots)
    {
        if (s.kind == PLANE_SHOT_EX) fill_circle(r, s.x, s.y, 30, 90, 225, 255, 200);
        else if (s.kind == PLANE_SHOT_BOMB || s.kind == PLANE_SHOT_BOMB_EX) fill_circle(r, s.x, s.y, 16, 90, 225, 255, 200);
        else if (s.kind == PLANE_SHOT_BOOM) outline_circle(r, s.x, s.y, 70, 90, 225, 255);
    }
    if (p.super_phase) outline_circle(r, p.super_x, p.super_y, p.super_phase == 3 ? 300.f : 40.f, 90, 225, 255);
    draw_plane_player(r, state, assets, p.x, p.y, p.anim, (p.flags & PLANE_SHRUNK) != 0,
                      (p.flags & (PLANE_HIDDEN | PLANE_DEAD)) != 0);
    draw_vfx(r, state, assets, false); // explosiones del K.O.
}
}
