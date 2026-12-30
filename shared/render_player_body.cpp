#include "render_player_body.h"
#include "player_hold_atlas.h"
#include "player_scared_atlas.h"
#include "render_anim.h"
#include <algorithm>
#include <cstdio>

#ifdef __PSP__
// platforms/psp/pose_bank.h: los dibujos que no trae cuphead_atlas.
const SpriteFrame *psp_player_pose(int slot, SDL_Texture *&tex);

/// La firma de PLAYER_SEQ, que tambien lleva el archivo de esas poses (pack_player_pose.py).
uint32_t player_clips_id()
{
    uint32_t h = 2166136261u;
    for (uint16_t v : PLAYER_SEQ)
        h = (((h ^ (v & 255)) * 16777619u) ^ (v >> 8)) * 16777619u;
    return h;
}
#endif

namespace
{
constexpr int CLIPS = sizeof PLAYER_CLIPS / sizeof *PLAYER_CLIPS;

/// El tiempo cae justo en el cambio de cuadro: Steam, que suma el tiempo real, aun va en el anterior.
int clip_step(const PlayerClip &c, float t)
{
    int k = std::max(0, (int)(t * c.fps - 0.01f));
    return k < c.count ? k : c.back + (k - c.back) % (c.count - c.back);
}

bool from_atlas(const Sprite pages[], int base, PlayerSprite &out)
{
    out.f = &CUPHEAD_FRAMES[base];
    out.tex = pages[out.f->page].tex;
    out.base = base;
    return out.tex != nullptr;
}

#ifndef __PSP__
Sprite g_body[PLAYER_BODY_MAX_PAGES];
bool g_body_tried = false;

void body_path(char (&path)[64], int hero, int page)
{
    std::snprintf(path, sizeof path, "assets/player_body_%s_%d.png", hero ? "mm" : "ch", page);
}
#endif
} // namespace

#ifndef __PSP__
bool player_body_exists()
{
    static const bool found = [] {
        for (int hero = 0; hero < 2; ++hero)
            for (int i = 0; i < PLAYER_BODY_PAGES[hero]; ++i)
            {
                char path[64];
                body_path(path, hero, i);
                SDL_RWops *file = SDL_RWFromFile(path, "rb"); // tambien dentro del APK
                if (!file)
                    return false;
                SDL_RWclose(file);
            }
        return true;
    }();
    return found;
}

void player_body_load(SDL_Renderer *r)
{
    if (g_body_tried)
        return;
    g_body_tried = true;
    if (!player_body_exists())
        return;
    const int hero = render_player_is_mugman();
    for (int i = 0; i < PLAYER_BODY_PAGES[hero]; ++i)
    {
        char path[64];
        body_path(path, hero, i);
        g_body[i] = load_sprite(r, path);
    }
}

void player_body_free()
{
    for (Sprite &page : g_body)
        free_sprite(page);
    g_body_tried = false;
}
#endif

bool player_sprite(SDL_Renderer *r, const Sprite cuphead_pages[], int anim_id, float t, bool pink, PlayerSprite &out)
{
    out = {};
    int id = anim_id == ANIM_PARRY_AXE ? ANIM_PARRY : anim_id; // sin la hoja del hacha (super_fx)
    pink = pink && id == ANIM_PARRY;
    if (id < 0 || id >= CLIPS || !PLAYER_CLIPS[id].count)
    {
        // Lo que no es un clip del jugador (Mausoleo: ANIM_EX_CHARGE).
        const SpriteAnimDef &anim = CUPHEAD_ANIMS[id >= 0 && id < ANIM_COUNT ? id : ANIM_IDLE];
        return from_atlas(cuphead_pages, anim.start + pick_anim_frame(anim, t, false), out);
    }
    const PlayerClip &clip = PLAYER_CLIPS[pink ? ANIM_PARRY_PINK : id];
    const int slot = PLAYER_SEQ[clip.first + clip_step(clip, t)];
    const int hero = render_player_is_mugman();
#ifndef __PSP__
    player_body_load(r);
    out.f = &PLAYER_BODY[hero][slot];
    out.tex = g_body[out.f->page].tex;
    if (out.tex)
    {
        out.sheet = out.f->page;
        return true;
    }
#else
    if ((out.f = psp_player_pose(slot, out.tex)))
        return true;
#endif
    out.pink = pink;
    if (const SpriteFrame *hold = player_hold_frame(r, id, t, out.tex))
    {
        out.f = hold;
        if (out.tex)
            return true;
        return from_atlas(cuphead_pages, int(hold - CUPHEAD_FRAMES), out);
    }
    if (id == ANIM_PLAYER_SCARED)
    {
        // Intro_Scared: cuadros propios y vuelta por cuphead_idle (player_scared_atlas.h)
        const int v = PLAYER_SCARED_SEQ[std::min(44, std::max(0, (int)(t * PLAYER_SCARED_FPS)))];
        if (v < 0)
            return from_atlas(cuphead_pages, CUPHEAD_ANIMS[ANIM_IDLE].start + (-v - 1), out);
        out.f = &PLAYER_SCARED_FRAMES[v];
        out.tex = cuphead_pages[PLAYER_SCARED_PAGE].tex;
        return out.tex != nullptr;
    }
    const int like = PLAYER_NEAR[hero][slot];
    return like >= 0 && from_atlas(cuphead_pages, like, out);
}
