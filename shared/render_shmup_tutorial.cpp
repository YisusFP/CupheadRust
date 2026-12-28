#include "render.h"
#include "render_anim.h"
#include "render_blimp_draw.h"
#include "shmup_tut_atlas.h"
#include "bitmap_font.h"
#include "lang.h"
#include "ffi_core.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace
{
BitmapFontBank g_shmup_fonts;
bool g_shmup_fonts_loaded = false;
Sprite g_stut_atlas[STUT_ATLAS_PAGES] = {};
bool g_stut_atlas_tried = false;

void ensure_stut_assets(SDL_Renderer *r)
{
    if (!g_shmup_fonts_loaded)
    {
        g_shmup_fonts_loaded = true;
        bmf_load(r, g_shmup_fonts, BMF_MEMPHIS_MEDIUM);
        bmf_load(r, g_shmup_fonts, BMF_VOGUE_EXTRABOLD);
    }
    if (!g_stut_atlas_tried)
    {
        g_stut_atlas_tried = true;
        char path[64];
        for (int i = 0; i < STUT_ATLAS_PAGES; ++i)
        {
#ifdef __PSP__
            std::snprintf(path, sizeof(path), "assets/shmup_tut_nat_atlas_%d.png", i);
#else
            std::snprintf(path, sizeof(path), "assets/shmup_tut_atlas_%d.png", i);
#endif
            g_stut_atlas[i] = load_sprite(r, path);
        }
    }
}

void fill_circle(SDL_Renderer *r, float cx, float cy, float rad, SDL_Color col)
{
    SDL_SetRenderDrawColor(r, col.r, col.g, col.b, col.a);
    const int ir = (int)rad;
    for (int dy = -ir; dy <= ir; dy += 2)
    {
        const float dx = std::sqrt(std::max(0.0f, rad * rad - (float)(dy * dy)));
        SDL_FRect row = {cx - dx, cy + (float)dy, dx * 2.0f, 2.0f};
        SDL_RenderFillRectF(r, &row);
    }
}
void draw_stut_spr(SDL_Renderer *r, int frame_id, float sx, float sy, bool flash = false)
{
#ifdef __PSP__
    const int n = room_tab_count(4, frame_id);
    const SpriteFrame *parts = room_tab_parts(4, frame_id);
    for (int i = 0; i < n; ++i)
        draw_sprite_frame(r, g_stut_atlas, parts[i], sx, sy, false, flash);
#else
    draw_sprite_frame(r, g_stut_atlas, STUT_FRAMES[frame_id], sx, sy, false, flash);
#endif
}
} // namespace

void draw_shmup_tutorial_world(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    ensure_stut_assets(r);

    ShmupTutView sv;
    if (!shmup_tutorial_view(&state, &sv))
    {
        g_cam_x = -86.0f;
        g_cam_y = 185.0f;
        g_cam_zoom = 1.0f;
        SDL_SetRenderDrawColor(r, 30, 56, 86, 255);
        SDL_RenderClear(r);
        return;
    }

    g_cam_x = sv.cam_x;
    g_cam_y = sv.cam_y;
    g_cam_zoom = 1.0f;

    SDL_SetRenderDrawColor(r, 30, 56, 86, 255);
    SDL_RenderClear(r);
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);

    // Blueprint oficial animado + linework de tutorial
    if (g_stut_atlas[0].tex)
    {
        const int bg_idx = ((int)(state.world_time * 12.0f)) % 8;
        draw_stut_spr(r, STUT_SHMUP_TUTORIAL_BLUEPRINT_BG_0001 + bg_idx, 640.0f, 360.0f);
        draw_stut_spr(r, STUT_SHMUP_TUTORIAL_LINEWORK, 640.0f, 360.0f);
    }

    // Esferas rosas oficiales de parry
    for (int i = 0; i < 2; ++i)
    {
        if (!sv.target_active[i])
            continue;
        const float tx = to_screen_fx(sv.target_x[i]);
        const float ty = to_screen_fy(sv.target_y[i]);
        if (g_stut_atlas[0].tex)
            draw_stut_spr(r, STUT_SHMUP_TUTORIAL_PINK_SPHERE_1 + (i % 2), tx, ty);
        else
            fill_circle(r, tx, ty, 24.0f, SDL_Color{255, 165, 220, 255});
    }

    // Letrero oficial EXIT (ShmupTutorialExitSign.cs)
    const float ex = to_screen_fx(sv.exit_x);
    const float ey = to_screen_fy(sv.exit_y);
    if (g_stut_atlas[0].tex)
    {
        draw_stut_spr(r, STUT_SHMUP_TUTORIAL_EXIT, ex, ey, sv.in_exit != 0);
    }
    else
    {
        bmf_draw_text(r, g_shmup_fonts, BMF_VOGUE_EXTRABOLD, tr("EXIT"), ex, ey, 26.0f,
                      sv.in_exit ? SDL_Color{255, 240, 150, 255} : SDL_Color{230, 242, 255, 225}, true);
    }
    if (sv.in_exit)
    {
        bmf_draw_text(r, g_shmup_fonts, BMF_VOGUE_EXTRABOLD, tr("Z: EXIT"), ex, ey - 38.0f, 20.0f,
                      SDL_Color{255, 240, 150, 255}, true);
    }

    // Avion (reutiliza blimp atlas)
    const BlimpAtlas atlas = blimp_main_atlas(assets.blimp);
    const BlimpAtlas extra = blimp_extra_atlas(assets.blimp_extra);
    const bool has_blimp = atlas.frames && atlas.pages && atlas.pages[0].tex;
    const bool has_extra = extra.frames && extra.pages && extra.pages[0].tex;
    if (has_blimp)
    {
        int anim = BL_BASE_PL + sv.plane_anim_state;
        if (sv.shrunk && BLIMP_ANIMS[BL_BASE_PLS + sv.plane_anim_state].count > 0)
            anim = BL_BASE_PLS + sv.plane_anim_state;
        blimp_draw_anim(r, atlas, anim, sv.plane_anim_t, sv.plane_x, sv.plane_y, false, -(double)sv.plane_rot);
    }

    // Peashots basicos
    for (int i = 0; i < MAX_BULLETS; ++i)
    {
        const Bullet &b = state.bullets[i];
        if (!b.active)
            continue;
        if (has_blimp)
            blimp_draw_anim(r, atlas, BL_BASE_PW + 7, state.world_time + i * 0.04f, b.x, b.y);
    }

    // EX / Mini-Bombas / Explosiones usando sprites reales de blimp_atlas
    for (int i = 0; i < sv.shot_count; ++i)
    {
        const ShmupTutShotView &sh = sv.shots[i];
        if (!sh.active)
            continue;
        if (sh.kind == 0 && has_extra)
        {
            blimp_draw_chain(r, extra, BX_EX_FIRE_INTRO, BX_EX_FIRE_LOOP, sh.t, sh.x, sh.y);
            blimp_draw_chain(r, extra, BX_EX_INTRO, BX_EX_LOOP, sh.t, sh.x, sh.y);
        }
        else if ((sh.kind == 2 || sh.kind == 3) && has_blimp)
        {
            blimp_draw_anim(r, atlas, BE_3_ENEMYEXPLODE, sh.t, sh.x, sh.y);
        }
        else if (has_blimp)
        {
            blimp_draw_anim(r, atlas, BL_BASE_PW + 7, state.world_time + i * 0.04f, sh.x, sh.y, false, 45.0);
        }
    }

    if (sv.bomb_unlocked)
    {
        const char *wlabel = (sv.weapon == 1) ? "WEAPON: MINI-BOMB (TAB)" : "WEAPON: PEASHOT (TAB)";
        bmf_draw_text_right(r, g_shmup_fonts, BMF_MEMPHIS_MEDIUM, tr(wlabel), 1252.0f, 688.0f, 20.0f,
                            SDL_Color{230, 242, 255, 225});
    }
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
}
