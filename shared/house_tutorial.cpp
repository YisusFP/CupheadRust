#include "house_tutorial.h"
#include "render.h"
#include "render_anim.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace
{
static uint32_t g_intro_sfx_var = 0;

static inline float wx_to_sx(float wx, float cam_x) { return (wx - cam_x) * g_cam_zoom + 640.0f; }
static inline float wy_to_sy(float wy) { return 360.0f - wy * g_cam_zoom; }

static void draw_filled_pill(SDL_Renderer *r, float cx, float cy, float w, float h,
                             SDL_Color fill, SDL_Color border)
{
    SDL_FRect outer = {cx - w * 0.5f - 2.0f, cy - h * 0.5f - 2.0f, w + 4.0f, h + 4.0f};
    SDL_FRect inner = {cx - w * 0.5f, cy - h * 0.5f, w, h};
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(r, border.r, border.g, border.b, border.a);
    SDL_RenderFillRectF(r, &outer);
    SDL_SetRenderDrawColor(r, fill.r, fill.g, fill.b, fill.a);
    SDL_RenderFillRectF(r, &inner);
}

enum PromptTail { TAIL_BOTTOM = 0, TAIL_LEFT = 1 };

static void draw_filled_triangle(SDL_Renderer *r, float x0, float y0, float x1, float y1, float x2, float y2, SDL_Color c)
{
    const SDL_Vertex v[3] = {
        {{x0, y0}, c, {0, 0}},
        {{x1, y1}, c, {0, 0}},
        {{x2, y2}, c, {0, 0}},
    };
    SDL_RenderGeometry(r, nullptr, v, 3, nullptr, 0);
}

static void draw_interaction_prompt(SDL_Renderer *r, const BitmapFontBank &fonts,
                                    const Sprite &glyph_box, const Sprite &glyph_tail,
                                    const Sprite &glyph_circle, float sx, float sy,
                                    const char *label, PromptTail tail)
{
    const SDL_Color bg{18, 18, 20, 232};
    const float key_sz = 22.0f;
    const float txt_sz = 24.0f;
    const bool has_text = (label && label[0] != '\0');
    float tw = has_text
        ? bmf_measure_line(BMF_VOGUE_EXTRABOLD, label, label + std::strlen(label), txt_sz / (float)BMF_DEFS[BMF_VOGUE_EXTRABOLD].size)
        : 0.0f;
    float box_w = has_text ? (20.0f + tw + 14.0f + 28.0f + 14.0f) : 42.0f;
    float box_h = 41.0f;
    float left = sx - box_w * 0.5f;
    float topy = sy - box_h * 0.5f;

    if (glyph_box.tex)
    {
        const float sl = 3.0f, sr = 4.0f, st = 3.0f, sb = 5.0f;
        const float sw = (float)glyph_box.w;
        const float sh = 41.0f;
        const float sx4[4] = {0.0f, sl, sw - sr, sw};
        const float sy4[4] = {0.0f, st, sh - sb, sh};
        const float dx4[4] = {left, left + sl, left + box_w - sr, left + box_w};
        const float dy4[4] = {topy, topy + st, topy + box_h - sb, topy + box_h};
        for (int j = 0; j < 3; j++)
            for (int i = 0; i < 3; i++)
            {
                const SDL_Rect src = {(int)sx4[i], (int)sy4[j], (int)(sx4[i + 1] - sx4[i]), (int)(sy4[j + 1] - sy4[j])};
                const SDL_FRect dst = {dx4[i], dy4[j], dx4[i + 1] - dx4[i], dy4[j + 1] - dy4[j]};
                SDL_RenderCopyF(r, glyph_box.tex, &src, &dst);
            }
        if (glyph_tail.tex)
        {
            if (tail == TAIL_LEFT)
            {
                const SDL_FRect dst = {left - 26.0f, sy - 25.5f, (float)glyph_tail.w, (float)glyph_tail.h};
                SDL_RenderCopyExF(r, glyph_tail.tex, nullptr, &dst, 90.0, nullptr, SDL_FLIP_NONE);
            }
            else
            {
                const SDL_FRect dst = {sx - (float)glyph_tail.w * 0.5f, topy, (float)glyph_tail.w, (float)glyph_tail.h};
                SDL_RenderCopyF(r, glyph_tail.tex, nullptr, &dst);
            }
        }
    }
    else
    {
        SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(r, bg.r, bg.g, bg.b, bg.a);
        SDL_FRect rect = {left, topy, box_w, box_h};
        SDL_RenderFillRectF(r, &rect);
        if (tail == TAIL_LEFT)
            draw_filled_triangle(r, left, sy - 8.0f, left, sy + 8.0f, left - 10.0f, sy, bg);
        else
            draw_filled_triangle(r, sx - 8.0f, topy + box_h, sx + 8.0f, topy + box_h, sx, topy + box_h + 10.0f, bg);
    }

    float kx = has_text ? (left + box_w - 28.0f) : sx;
    if (has_text)
    {
        bmf_draw_text(r, fonts, BMF_VOGUE_EXTRABOLD, label, left + 18.0f, sy, txt_sz, SDL_Color{248, 246, 240, 255}, false);
    }
    if (glyph_circle.tex)
    {
        const SDL_FRect g = {kx - 14.0f, sy - 14.0f, 28.0f, 28.0f};
        SDL_RenderCopyF(r, glyph_circle.tex, nullptr, &g);
    }
    bmf_draw_text(r, fonts, BMF_VOGUE_EXTRABOLD, "Z", kx, sy, key_sz, SDL_Color{30, 30, 33, 255}, true);
}

static void draw_bubble_nine_slice(SDL_Renderer *r, const Sprite &s, float x, float y, float w, float h, int border)
{
    if (!s.tex || s.w <= border * 2 || s.h <= border * 2)
        return;
    const float bf = (float)border;
    const int sx[4] = {0, border, s.w - border, s.w};
    const int sy[4] = {0, border, s.h - border, s.h};
    const float dx[4] = {x, x + bf, x + w - bf, x + w};
    const float dy[4] = {y, y + bf, y + h - bf, y + h};
    for (int j = 0; j < 3; ++j)
        for (int i = 0; i < 3; ++i)
        {
            const SDL_Rect src = {sx[i], sy[j], sx[i + 1] - sx[i], sy[j + 1] - sy[j]};
            const SDL_FRect dst = {dx[i], dy[j], dx[i + 1] - dx[i], dy[j + 1] - dy[j]};
            SDL_RenderCopyF(r, s.tex, &src, &dst);
        }
}

static void draw_elder_kettle_speech(SDL_Renderer *r, const HouseAssets &ha, uint8_t page, bool post_tut, float anim_t)
{
    static const char *INITIAL_LINES[11] = {
        "What a fine pickle you boys have gotten yourselves into!",
        "I know you don't want to be pawns of the Devil!",
        "But if you refuse... I can't bear to imagine your fates!",
        "You must play along for now. Collect those contracts!",
        "And you'd best be ready for some nasty business...!",
        "Your debtor 'friends' won't be very friendly once you confront them!",
        "In fact, I expect they'll transform into terrible beasts!",
        "Take this potion so they won't hang you out to dry.",
        "It will give you the most remarkable magical abilities!",
        "Now go to my writing desk and use the mystical inkwell there.",
        "You need to prepare yourselves for a scrap!!"
    };
    static const char *POST_LINES[3] = {
        "Well, what are you rascals waiting for? Off you go!",
        "Meanwhile, I shall try to figure some way out of this mess!",
        "Good luck, you troublesome little mugs!!"
    };
    const char *raw_txt = post_tut ? POST_LINES[page % 3] : INITIAL_LINES[page % 11];
    std::string raw(raw_txt);
    for (char &ch : raw)
        ch = (char)std::toupper((unsigned char)ch);

    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);

    const BitmapFontId fid = ha.fonts.tex[BMF_FELIX_REGULAR].tex ? BMF_FELIX_REGULAR : BMF_VOGUE_BOLD;
    const float target_size = 25.0f;
    const float line_spacing = 1.08f;
    const float scale = target_size / (float)BMF_DEFS[fid].size;
    const float line_h = (float)BMF_DEFS[fid].line_height * scale * line_spacing;
    const float max_text_w = 540.0f;

    std::vector<std::string> lines;
    std::string line;
    const char *p = raw.c_str();
    while (*p)
    {
        if (*p == '\n')
        {
            lines.push_back(line);
            line.clear();
            ++p;
            continue;
        }
        while (*p == ' ')
            ++p;
        if (!*p || *p == '\n')
            continue;
        const char *ws = p;
        while (*p && *p != ' ' && *p != '\n')
            ++p;
        std::string word(ws, (size_t)(p - ws));
        std::string cand = line.empty() ? word : (line + ' ' + word);
        if (!line.empty() && bmf_measure_line(fid, cand.c_str(), cand.c_str() + cand.size(), scale) > max_text_w)
        {
            lines.push_back(line);
            line = word;
        }
        else
        {
            line = cand;
        }
    }
    if (!line.empty() || lines.empty())
        lines.push_back(line);

    float max_lw = 0.0f;
    float last_lw = 0.0f;
    std::string joined;
    for (size_t i = 0; i < lines.size(); ++i)
    {
        const float lw = bmf_measure_line(fid, lines[i].c_str(), lines[i].c_str() + lines[i].size(), scale);
        max_lw = std::max(max_lw, lw);
        last_lw = lw;
        if (i > 0)
            joined.push_back('\n');
        joined.append(lines[i]);
    }

    const float pad_x = 34.0f;
    const float pad_y = 24.0f;
    const float arrow_reserve = 56.0f;
    const float inner_w = std::max(max_lw, last_lw + arrow_reserve);
    const float bw = std::max(280.0f, std::min(640.0f, inner_w + 2.0f * pad_x));
    const float bh = std::max(106.0f, (float)lines.size() * line_h + 2.0f * pad_y);

    // Elder Kettle habla desde su cabeza (world x ~ 527, top ~ -80) -> globo comic arriba a la izquierda de el
    const float anchor_sx = wx_to_sx(515.0f, 0.0f);
    const float anchor_sy = wy_to_sy(-55.0f);
    const float bx = std::max(40.0f, std::min(1240.0f - bw, anchor_sx - bw * 0.72f));
    const float by = std::max(28.0f, std::min(400.0f - bh, anchor_sy - 72.0f - bh));

    if (ha.speech_box.tex)
    {
        draw_bubble_nine_slice(r, ha.speech_box, bx, by, bw, bh, 28);
    }
    else
    {
        draw_filled_pill(r, bx + bw * 0.5f, by + bh * 0.5f, bw, bh,
                         SDL_Color{247, 240, 220, 248}, SDL_Color{28, 24, 22, 255});
    }

    if (ha.speech_tail.tex)
    {
        const float tw = (float)ha.speech_tail.w;
        const float th = (float)ha.speech_tail.h;
        const float min_tx = bx + 34.0f;
        const float max_tx = std::max(min_tx, bx + bw - 34.0f - tw);
        const float tx = std::max(min_tx, std::min(max_tx, anchor_sx - tw * 0.5f));
        const float ty = by + bh - 6.0f;
        const SDL_FRect tdst = {tx, ty, tw, th};
        const bool flip = anchor_sx > (tx + tw * 0.5f);
        SDL_RenderCopyExF(r, ha.speech_tail.tex, nullptr, &tdst, 0.0, nullptr,
                          flip ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
    }

    bmf_draw_text(r, ha.fonts, fid, joined.c_str(), bx + pad_x, by + bh * 0.5f - 2.0f, target_size,
                  SDL_Color{12, 12, 12, 255}, false, line_spacing);

    if (ha.speech_arrow.tex)
    {
        const float aw = (float)ha.speech_arrow.w;
        const float ah = (float)ha.speech_arrow.h;
        const float bob = std::sin(anim_t * 6.0f) * 3.0f;
        const SDL_FRect adst = {bx + bw - pad_x - aw + 6.0f + bob, by + bh - pad_y - ah + 4.0f, aw, ah};
        SDL_RenderCopyF(r, ha.speech_arrow.tex, nullptr, &adst);
    }

    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
}

static double intro_shot_angle(float vx, float vy)
{
    int sx = (vx > 1.0f) ? 1 : (vx < -1.0f) ? -1 : 0;
    int sy = (vy > 1.0f) ? 1 : (vy < -1.0f) ? -1 : 0;
    if (sx > 0 && sy == 0) return 0.0;
    if (sx > 0 && sy > 0)  return -45.0;
    if (sx == 0 && sy > 0) return -90.0;
    if (sx < 0 && sy > 0)  return -135.0;
    if (sx < 0 && sy == 0) return 180.0;
    if (sx < 0 && sy < 0)  return 135.0;
    if (sx == 0 && sy < 0) return 90.0;
    return 45.0;
}

static void play_var(AudioEngine &audio, const SoundClip *set, int count, float vol)
{
    for (int i = 0; i < count; i++)
    {
        int idx = (int)((g_intro_sfx_var + (uint32_t)i) % (uint32_t)count);
        if (set[idx].data)
        {
            g_intro_sfx_var = (uint32_t)(idx + 1);
            audio_play_sfx_unlocked(&audio, &set[idx], vol, 1.0f);
            return;
        }
    }
}

static void dispatch_intro_player_audio(AudioEngine &audio, const SoundBank &bank,
                                        const IntroPlayer &p, bool &prev_shoot)
{
    uint32_t f = p.sfx_flags;
    bool sh_chg = (p.is_shooting != prev_shoot);
    if (!f && !sh_chg)
        return;
    if (audio.dev)
        SDL_LockAudioDevice(audio.dev);
    if (f & SFX_JUMP)       play_var(audio, bank.sfx_jump, 3, 0.50f);
    if (f & SFX_DASH)       play_var(audio, bank.sfx_dash, 3, 0.80f);
    if (f & SFX_PARRY)      play_var(audio, bank.sfx_parry, 2, 1.00f);
    if (f & SFX_PARRY_FULL) audio_play_sfx_unlocked(&audio, &bank.sfx_parry_full, 1.00f, 1.0f);
    if (f & SFX_EX_FIRE)    play_var(audio, bank.sfx_ex_fire, 4, 1.00f);
    if (f & SFX_EX_HIT)     play_var(audio, bank.sfx_ex_hit, 3, 0.60f);
    if (f & SFX_LAND)       play_var(audio, bank.sfx_land, 2, 0.25f);
    if (sh_chg)
    {
        if (p.is_shooting)
            audio_play_sfx_unlocked(&audio, &bank.sfx_shoot, 0.18f, 1.0f);
        audio_set_shoot_loop_unlocked(&audio, &bank.sfx_shoot_loop, p.is_shooting, 0.20f);
        prev_shoot = p.is_shooting;
    }
    if (audio.dev)
        SDL_UnlockAudioDevice(audio.dev);
}

static void draw_intro_film_grain(SDL_Renderer *r, SDL_Texture *grain_tex, float world_time)
{
    // El grano ahora lo dibuja film_grain.cpp una sola vez por cuadro, despues de la aberracion cromatica.
    (void)r; (void)grain_tex;
    return;
    if (!grain_tex)
        return;
    int step = (int)(world_time / 0.025f);
    if (step < 0)
        step = 0;
    const int CYCLE = 7 * 24 + 32;
    int cycle_idx = step / CYCLE;
    int in_cycle = step % CYCLE;
    int loop_idx, frame;
    if (in_cycle < 7 * 24)
    {
        loop_idx = cycle_idx * 8 + (in_cycle / 24);
        frame = in_cycle % 24;
    }
    else
    {
        loop_idx = cycle_idx * 8 + 7;
        frame = in_cycle - 7 * 24;
    }
    uint32_t h = (uint32_t)loop_idx * 2654435761u;
    int flip_bits = 0;
    if (h & 1u) flip_bits |= SDL_FLIP_HORIZONTAL;
    if (h & 2u) flip_bits |= SDL_FLIP_VERTICAL;
    SDL_Rect src = {(frame % 4) * 512, (frame / 4) * 256, 512, 256};
    SDL_FRect dst = {0.0f, 0.0f, 1280.0f, 720.0f};
    SDL_RenderCopyExF(r, grain_tex, &src, &dst, 0.0, nullptr, (SDL_RendererFlip)flip_bits);
}

static void draw_intro_player(SDL_Renderer *r, const IntroPlayer &p, const Sprite cuphead_pages[],
                              float cam_x, float ground_y)
{
    // Sombra en el suelo
    if (!p.grounded || p.dash_timer > 0.0f)
    {
        float dist = p.y - ground_y;
        if (dist >= 0.0f && dist < 250.0f)
        {
            const SpriteAnimDef &sa = CUPHEAD_ANIMS[ANIM_SHADOW];
            int idx = (int)(dist / 250.0f * (float)sa.count);
            if (idx < 0) idx = 0;
            if (idx >= sa.count) idx = sa.count - 1;
            draw_sprite_frame(r, cuphead_pages, CUPHEAD_FRAMES[sa.start + idx],
                              wx_to_sx(p.x, cam_x), wy_to_sy(ground_y), false, false);
        }
    }

    int id = (p.anim_id < ANIM_COUNT) ? p.anim_id : 0;
    const SpriteAnimDef &anim = CUPHEAD_ANIMS[id];
    int local = pick_anim_frame(anim, p.anim_time, id == ANIM_IDLE || id == ANIM_DUCK);
    const SpriteFrame &f = CUPHEAD_FRAMES[anim.start + local];
    draw_sprite_frame(r, cuphead_pages, f, wx_to_sx(p.x, cam_x), wy_to_sy(p.y - PLAYER_FOOT_DROP), p.facing < 0, false);
}

static void draw_intro_bullets(SDL_Renderer *r, const IntroBullet bullets[], const IntroExBullet exs[],
                               float world_time, const Sprite cuphead_pages[], float cam_x)
{
    const SpriteAnimDef &pa = CUPHEAD_ANIMS[ANIM_PEASHOT];
    const SpriteFrame &pf = CUPHEAD_FRAMES[pa.start + pick_anim_frame(pa, world_time, false)];
    for (int i = 0; i < MAX_INTRO_BULLETS; i++)
    {
        if (!bullets[i].active)
            continue;
        draw_rotated_sprite_frame(r, cuphead_pages, pf, wx_to_sx(bullets[i].x, cam_x),
                                  wy_to_sy(bullets[i].y), intro_shot_angle(bullets[i].vx, bullets[i].vy));
    }
    for (int i = 0; i < MAX_INTRO_EX; i++)
    {
        const IntroExBullet &ex = exs[i];
        if (!ex.active)
            continue;
        int aid = ex.dead ? ANIM_PEASHOT_EX_DIE : (ex.anim_time < 0.125f ? ANIM_PEASHOT_EX_INTRO : ANIM_PEASHOT_EX_LOOP);
        float t = (aid == ANIM_PEASHOT_EX_LOOP) ? (ex.anim_time - 0.125f) : ex.anim_time;
        const SpriteAnimDef &ea = CUPHEAD_ANIMS[aid];
        const SpriteFrame &ef = CUPHEAD_FRAMES[ea.start + pick_anim_frame(ea, t, false)];
        draw_rotated_sprite_frame(r, cuphead_pages, ef, wx_to_sx(ex.x, cam_x), wy_to_sy(ex.y),
                                  intro_shot_angle(ex.vx, ex.vy), ex.vx < -1.0f);
    }
}

static void draw_intro_vfx(SDL_Renderer *r, const IntroVfx vfx[], const Sprite cuphead_pages[],
                           const Sprite *explo_pages, float cam_x)
{
    for (int i = 0; i < MAX_INTRO_VFX; i++)
    {
        const IntroVfx &v = vfx[i];
        if (!v.active)
            continue;
        float sx = wx_to_sx(v.x, cam_x);
        float sy = wy_to_sy(v.y);
        if (v.kind == VFX_BOSS_EXPLO && explo_pages)
        {
            const SpriteAnimDef &ea = EXPLO_ANIMS[BOSS_EXPLO];
            int idx = ea.start + pick_anim_frame(ea, v.anim_time, false);
            draw_sprite_frame(r, explo_pages, EXPLO_FRAMES[idx], sx, sy, false, false);
            continue;
        }
        int aid = -1;
        switch (v.kind)
        {
            case VFX_PARRY:          aid = ANIM_PARRY_FX; break;
            case VFX_GROUND_DUST:    aid = ANIM_GROUND_DUST; break;
            case VFX_DASH_DUST:      aid = ANIM_DASH_DUST; break;
            case VFX_RUN_DUST:       aid = ANIM_RUN_DUST; break;
            case VFX_PEASHOT_MUZZLE: aid = ANIM_PEASHOT_MUZZLE; break;
            case VFX_PEASHOT_DIE:    aid = ANIM_PEASHOT_DIE; break;
            case VFX_EX_CHARGE:      aid = ANIM_EX_CHARGE; break;
            case VFX_EX_HIT:         aid = ANIM_PARRY_FX_B; break;
            default: break;
        }
        if (aid >= 0)
        {
            const SpriteAnimDef &a = CUPHEAD_ANIMS[aid];
            int idx = a.start + pick_anim_frame(a, v.anim_time, false);
            draw_sprite_frame(r, cuphead_pages, CUPHEAD_FRAMES[idx], sx, sy, v.facing < 0, false);
        }
    }
}

static void draw_tut_hud(SDL_Renderer *r, const IntroPlayer &p, const Sprite &hud)
{
    if (!hud.tex)
        return;
    const SpriteFrame &hr = HUD_HP_RECTS[HUD_HP_3];
    SDL_Rect src = {hr.x, hr.y, hr.w, hr.h};
    SDL_Rect dst = {21, 668, hr.w, hr.h};
    SDL_RenderCopy(r, hud.tex, &src, &dst);

    const bool full_super = p.super_meter >= 50.0f;
    for (int i = 0; i < 5; i++)
    {
        float fill = (p.super_meter - (float)i * 10.0f) / 10.0f;
        if (fill <= 0.0f)
            continue;
        if (fill > 1.0f)
            fill = 1.0f;
        int cidx = HUD_CARD_1;
        if (full_super)
        {
            static const int SPIN[6] = {HUD_CARD_2, HUD_CARD_4, HUD_CARD_6, HUD_CARD_5, HUD_CARD_3, HUD_CARD_1};
            cidx = SPIN[((int)(p.world_time * 12.0f) + i) % 6];
        }
        else if (fill >= 1.0f)
        {
            cidx = HUD_CARD_6;
        }
        const SpriteFrame &cr = HUD_HP_RECTS[cidx];
        int card_x = 108 + i * 18;
        int vis_h = (fill < 1.0f) ? (int)(cr.h * fill + 0.5f) : cr.h;
        if (vis_h < 1) vis_h = 1;
        SDL_Rect csrc = {cr.x, cr.y, cr.w, vis_h};
        SDL_Rect cdst = {card_x, 701 - vis_h, cr.w, vis_h};
        SDL_RenderCopy(r, hud.tex, &csrc, &cdst);
    }
}
} // namespace

// =========================================================================
// ELDER KETTLE'S HOUSE
// =========================================================================

void house_load_assets(SDL_Renderer *r, HouseAssets &a, bool mugman_palette)
{
    if (a.loaded)
        return;
    a.bg = load_sprite(r, "assets/house_bg.png", SDL_BLENDMODE_NONE);
    a.fg = load_sprite(r, "assets/house_fg.png", SDL_BLENDMODE_BLEND);
    a.sprites = load_sprite(r, "assets/house_sprites.png", SDL_BLENDMODE_BLEND);
    char path[64];
    for (int i = 0; i < CUPHEAD_ATLAS_PAGES; i++)
    {
        std::snprintf(path, sizeof(path), "assets/cuphead_atlas_%d.png", i);
        a.cuphead[i] = load_sprite(r, path, SDL_BLENDMODE_BLEND, mugman_palette);
    }
    for (int i = 0; i < 4; i++)
    {
        std::snprintf(path, sizeof(path), "assets/audio/sfx_ek_talk_%02d.wav", i + 1);
        a.sfx_ek_talk[i] = load_wav(path);
    }
    a.sfx_potion_poof = load_wav("assets/audio/sfx_potion_poof.wav");
    bmf_load(r, a.fonts, BMF_FELIX_REGULAR);
    bmf_load(r, a.fonts, BMF_VOGUE_EXTRABOLD);
    bmf_load(r, a.fonts, BMF_VOGUE_BOLD);
    bmf_load(r, a.fonts, BMF_DIMBO);
    for (int i = 0; i < 4; i++)
    {
        std::snprintf(path, sizeof(path), "assets/map_ui/bubble_%03d.png", i + 1);
        a.bubble[i] = load_sprite(r, path, SDL_BLENDMODE_BLEND);
    }
    a.bubble_stem = load_sprite(r, "assets/map_ui/bubble_stem.png", SDL_BLENDMODE_BLEND);
    a.speech_box = load_sprite(r, "assets/map_ui/speech_bubble_box.png", SDL_BLENDMODE_BLEND);
    a.speech_tail = load_sprite(r, "assets/map_ui/speech_bubble_tail.png", SDL_BLENDMODE_BLEND);
    a.speech_arrow = load_sprite(r, "assets/map_ui/speech_bubble_arrow.png", SDL_BLENDMODE_BLEND);
    a.glyph_box = load_sprite(r, "assets/map_ui/glyph_box.png", SDL_BLENDMODE_BLEND);
    a.glyph_tail = load_sprite(r, "assets/map_ui/glyph_tail.png", SDL_BLENDMODE_BLEND);
    a.glyph_circle = load_sprite(r, "assets/map_ui/glyph_circle.png", SDL_BLENDMODE_BLEND);
    a.loaded = true;
}

void house_free_assets(HouseAssets &a)
{
    if (!a.loaded)
        return;
    free_sprite(a.bg);
    free_sprite(a.fg);
    free_sprite(a.sprites);
    for (int i = 0; i < CUPHEAD_ATLAS_PAGES; i++)
        free_sprite(a.cuphead[i]);
    for (int i = 0; i < 4; i++)
        free_sprite(a.bubble[i]);
    free_sprite(a.bubble_stem);
    free_sprite(a.speech_box);
    free_sprite(a.speech_tail);
    free_sprite(a.speech_arrow);
    free_sprite(a.glyph_box);
    free_sprite(a.glyph_tail);
    free_sprite(a.glyph_circle);
    for (int i = 0; i < 4; i++)
        free_wav(&a.sfx_ek_talk[i]);
    free_wav(&a.sfx_potion_poof);
    bmf_free_all(a.fonts);
    a.loaded = false;
}

void house_dispatch_audio(AudioEngine &audio, const SoundBank &bank, const HouseAssets &ha,
                          const HouseState &hs, bool &prev_shoot)
{
    dispatch_intro_player_audio(audio, bank, hs.player, prev_shoot);
    if (!hs.house_sfx || !ha.loaded)
        return;
    if (audio.dev)
        SDL_LockAudioDevice(audio.dev);
    if (hs.house_sfx & HOUSE_SFX_TALK)
        play_var(audio, ha.sfx_ek_talk, 4, 0.72f);
    if (hs.house_sfx & HOUSE_SFX_POTION)
        audio_play_sfx_unlocked(&audio, &ha.sfx_potion_poof, 0.80f, 1.0f);
    if (audio.dev)
        SDL_UnlockAudioDevice(audio.dev);
}

static void draw_house_anim(SDL_Renderer *r, const Sprite &sheet, int anim_id, float time,
                            float wx, float wy, Uint8 alpha = 255)
{
    const SpriteAnimDef &a = HOUSE_ANIMS[anim_id];
    int idx = a.start + pick_anim_frame(a, time, false);
    draw_sprite_frame(r, &sheet, HOUSE_FRAMES[idx], wx_to_sx(wx, 0.0f), wy_to_sy(wy), false, false, alpha);
}

void house_render(SDL_Renderer *r, const HouseState &hs, const HouseAssets &ha,
                  SDL_Texture *film_grain, bool show_debug, bool present)
{
    SDL_SetRenderDrawColor(r, 20, 16, 14, 255);
    SDL_RenderClear(r);

    if (ha.bg.tex)
        SDL_RenderCopy(r, ha.bg.tex, nullptr, nullptr);

    // Resplandor animado de la chimenea (suave parpadeo calido)
    float flicker = 0.68f + 0.20f * std::sin(hs.ek_anim_time * 7.5f) + 0.10f * std::sin(hs.ek_anim_time * 13.0f);
    Uint8 glow_a = (Uint8)(flicker * 255.0f);
    draw_house_anim(r, ha.sprites, HOUSE_FIRE_GLOW, 0.0f, 345.8f, -163.7f, glow_a);

    // Notas musicales del fonografo
    draw_house_anim(r, ha.sprites, HOUSE_NOTES, hs.notes_anim_time, -94.7f, 109.3f);

    // Elder Kettle (Idle o Hablando solo cuando ya termino la caminata inicial)
    const bool ek_talking = hs.dialogue_active && hs._h1 == 0;
    int ek_aid = ek_talking ? HOUSE_EK_TALK : HOUSE_EK_IDLE;
    draw_house_anim(r, ha.sprites, ek_aid, hs.ek_anim_time, 527.0f, -272.0f);

    // Cuphead, disparos y VFX
    draw_intro_player(r, hs.player, ha.cuphead, 0.0f, -240.0f);
    draw_intro_bullets(r, hs.bullets, hs.ex_bullets, hs.player.world_time, ha.cuphead, 0.0f);
    draw_intro_vfx(r, hs.vfx, ha.cuphead, nullptr, 0.0f);

    // Sillon, sofa y vineta en primer plano
    if (ha.fg.tex)
        SDL_RenderCopy(r, ha.fg.tex, nullptr, nullptr);

    // Burbujas de interaccion o dialogo de Elder Kettle (SpeechBubble estilo comic 1:1)
    float bob = std::sin(hs.player.world_time * 5.0f) * 4.0f;
    if (ek_talking)
    {
        draw_elder_kettle_speech(r, ha, hs.dialogue_page, hs._h0 != 0, hs.player.world_time);
    }
    else if (hs.prompt == HOUSE_ZONE_EXIT)
    {
        draw_interaction_prompt(r, ha.fonts, ha.glyph_box, ha.glyph_tail, ha.glyph_circle,
                                wx_to_sx(-530.0f, 0.0f), wy_to_sy(-75.0f + bob), "EXIT", TAIL_LEFT);
    }
    else if (hs.prompt == HOUSE_ZONE_TUTORIAL)
    {
        draw_interaction_prompt(r, ha.fonts, ha.glyph_box, ha.glyph_tail, ha.glyph_circle,
                                wx_to_sx(-67.5f, 0.0f), wy_to_sy(-76.0f + bob), "TUTORIAL", TAIL_BOTTOM);
    }
    else if (hs.prompt == HOUSE_ZONE_TALK)
    {
        draw_interaction_prompt(r, ha.fonts, ha.glyph_box, ha.glyph_tail, ha.glyph_circle,
                                wx_to_sx(431.8f, 0.0f), wy_to_sy(-8.2f + bob), "", TAIL_BOTTOM);
    }

    draw_intro_film_grain(r, film_grain, hs.player.world_time);

    if (show_debug)
    {
        int px = (int)wx_to_sx(hs.player.x, 0.0f);
        int py = (int)wy_to_sy(hs.player.y + 56.0f);
        draw_box(r, px - 24, py - 56, 48, 112, 80, 255, 80);
    }

    if (present)
        SDL_RenderPresent(r);
}

// =========================================================================
// TUTORIAL LEVEL (scene_level_tutorial.unity)
// =========================================================================

void tutorial_load_assets(SDL_Renderer *r, TutorialAssets &a, bool mugman_palette)
{
    if (a.loaded)
        return;
    a.bg = load_sprite(r, "assets/tutorial_bg.png", SDL_BLENDMODE_NONE);
    a.fg = load_sprite(r, "assets/tutorial_fg.png", SDL_BLENDMODE_BLEND);
    char path[64];
    for (int i = 0; i < TUTORIAL_ATLAS_PAGES; i++)
    {
        std::snprintf(path, sizeof(path), "assets/tutorial_atlas_%d.png", i);
        a.atlas[i] = load_sprite(r, path);
    }
    for (int i = 0; i < CUPHEAD_ATLAS_PAGES; i++)
    {
        std::snprintf(path, sizeof(path), "assets/cuphead_atlas_%d.png", i);
        a.cuphead[i] = load_sprite(r, path, SDL_BLENDMODE_BLEND, mugman_palette);
    }
    for (int i = 0; i < EXPLO_ATLAS_PAGES; i++)
    {
        std::snprintf(path, sizeof(path), "assets/explo_atlas_%d.png", i);
        a.explo[i] = load_sprite(r, path);
    }
    a.hud = load_sprite(r, "assets/hud_atlas.png");
    a.sfx_explode = load_wav("assets/audio/sfx_object_explode.wav");
    a.sfx_coin = load_wav("assets/audio/sfx_coin_pickup.wav");
    a.sfx_revive = load_wav("assets/audio/sfx_player_revive.wav");
    bmf_load(r, a.fonts, BMF_VOGUE_BOLD);
    bmf_load(r, a.fonts, BMF_VOGUE_EXTRABOLD);
    bmf_load(r, a.fonts, BMF_DIMBO);
    for (int i = 0; i < 4; i++)
    {
        std::snprintf(path, sizeof(path), "assets/map_ui/bubble_%03d.png", i + 1);
        a.bubble[i] = load_sprite(r, path, SDL_BLENDMODE_BLEND);
    }
    a.bubble_stem = load_sprite(r, "assets/map_ui/bubble_stem.png", SDL_BLENDMODE_BLEND);
    a.speech_box = load_sprite(r, "assets/map_ui/speech_bubble_box.png", SDL_BLENDMODE_BLEND);
    a.speech_tail = load_sprite(r, "assets/map_ui/speech_bubble_tail.png", SDL_BLENDMODE_BLEND);
    a.speech_arrow = load_sprite(r, "assets/map_ui/speech_bubble_arrow.png", SDL_BLENDMODE_BLEND);
    a.glyph_box = load_sprite(r, "assets/map_ui/glyph_box.png", SDL_BLENDMODE_BLEND);
    a.glyph_tail = load_sprite(r, "assets/map_ui/glyph_tail.png", SDL_BLENDMODE_BLEND);
    a.glyph_circle = load_sprite(r, "assets/map_ui/glyph_circle.png", SDL_BLENDMODE_BLEND);
    a.loaded = true;
}

void tutorial_free_assets(TutorialAssets &a)
{
    if (!a.loaded)
        return;
    free_sprite(a.bg);
    free_sprite(a.fg);
    for (int i = 0; i < TUTORIAL_ATLAS_PAGES; i++)
        free_sprite(a.atlas[i]);
    for (int i = 0; i < CUPHEAD_ATLAS_PAGES; i++)
        free_sprite(a.cuphead[i]);
    for (int i = 0; i < EXPLO_ATLAS_PAGES; i++)
        free_sprite(a.explo[i]);
    free_sprite(a.hud);
    for (int i = 0; i < 4; i++)
        free_sprite(a.bubble[i]);
    free_sprite(a.bubble_stem);
    free_sprite(a.speech_box);
    free_sprite(a.speech_tail);
    free_sprite(a.speech_arrow);
    free_sprite(a.glyph_box);
    free_sprite(a.glyph_tail);
    free_sprite(a.glyph_circle);
    free_wav(&a.sfx_explode);
    free_wav(&a.sfx_coin);
    free_wav(&a.sfx_revive);
    bmf_free_all(a.fonts);
    a.loaded = false;
}

void tutorial_dispatch_audio(AudioEngine &audio, const SoundBank &bank, const TutorialAssets &ta,
                             const TutorialState &ts, bool &prev_shoot)
{
    dispatch_intro_player_audio(audio, bank, ts.player, prev_shoot);
    if (!ts.tut_sfx || !ta.loaded)
        return;
    if (audio.dev)
        SDL_LockAudioDevice(audio.dev);
    if (ts.tut_sfx & TUT_SFX_EXPLODE)
        audio_play_sfx_unlocked(&audio, &ta.sfx_explode, 0.85f, 1.0f);
    if (ts.tut_sfx & TUT_SFX_COIN)
        audio_play_sfx_unlocked(&audio, &ta.sfx_coin, 0.80f, 1.0f);
    if (ts.tut_sfx & TUT_SFX_REVIVE)
        audio_play_sfx_unlocked(&audio, &ta.sfx_revive, 0.85f, 1.0f);
    if (audio.dev)
        SDL_UnlockAudioDevice(audio.dev);
}

static void draw_tut_anim(SDL_Renderer *r, const TutorialAssets &ta, int anim_id, float time,
                          float wx, float wy, float cam_x, bool hit_flash = false)
{
    float sx = wx_to_sx(wx, cam_x);
    if (sx < -420.0f || sx > 1700.0f)
        return;
    const SpriteAnimDef &a = TUTORIAL_ANIMS[anim_id];
    int idx = a.start + pick_anim_frame(a, time, false);
    draw_sprite_frame(r, ta.atlas, TUTORIAL_FRAMES[idx], sx, wy_to_sy(wy), false, hit_flash);
}

void tutorial_render(SDL_Renderer *r, const TutorialState &ts, const TutorialAssets &ta,
                     SDL_Texture *film_grain, bool show_debug, bool present)
{
    SDL_SetRenderDrawColor(r, 232, 222, 198, 255);
    SDL_RenderClear(r);

    if (ta.bg.tex)
        SDL_RenderCopy(r, ta.bg.tex, nullptr, nullptr);

    float cx = ts.cam_x;
    g_cam_zoom = 0.811f; // camera.zoom de scene_level_tutorial.unity

    // 1. Etiquetas tipograficas oficiales (CupheadVogue-Bold) y flechas (scene_level_tutorial.unity)
    const SDL_Color ink{65, 65, 65, 255};
    auto draw_tut_text = [&](const char *txt, float wx, float wy, float pt) {
        float sx = wx_to_sx(wx, cx);
        if (sx < -420.0f || sx > 1700.0f)
            return;
        bmf_draw_text(r, ta.fonts, BMF_VOGUE_BOLD, txt, sx, wy_to_sy(wy), pt * g_cam_zoom, ink, true, 1.08f);
    };

    draw_tut_text("THE TUTORIAL", -422.0f, 54.0f, 55.0f);

    draw_tut_text("DUCK", 159.1f, 45.6f, 42.0f);
    draw_tut_text("HOLD DOWN TO CROUCH.", 159.1f, 0.7f, 26.5f);
    draw_tut_anim(r, ta, TUT_ARR_DUCK, 0.0f, 217.8f, -121.4f, cx);

    draw_tut_text("JUMP", 708.6f, -166.6f, 42.0f);
    draw_tut_text("TAP FOR SHORT --\nHOLD FOR HIGH JUMP.", 708.6f, -226.0f, 26.5f);
    draw_tut_anim(r, ta, TUT_ARR_JUMP, 0.0f, 841.8f, -30.1f, cx);

    draw_tut_text("DASH", 1389.1f, 216.8f, 42.0f);
    draw_tut_text("QUICK EVADE ON\nGROUND OR AIR.", 1389.1f, 157.0f, 26.5f);
    draw_tut_anim(r, ta, TUT_ARR_DASH, 0.0f, 1588.0f, 278.0f, cx);

    draw_tut_text("&", 2040.0f, -68.5f, 35.0f);
    draw_tut_text("DESCEND", 2040.0f, -115.6f, 42.0f);
    draw_tut_text("DROP DOWN FROM\nCERTAIN PLATFORMS.", 2040.0f, -186.2f, 26.5f);

    draw_tut_text("SHOOT", 2737.4f, 46.0f, 42.0f);
    draw_tut_text("HOLD FOR RAPID FIRE.", 2737.4f, -27.0f, 26.5f);

    draw_tut_text("LOCK", 3176.8f, 45.5f, 42.0f);
    draw_tut_text("HOLD TO STAY IN PLACE.\n(8-WAY AIMING)", 3176.9f, -26.5f, 26.5f);
    draw_tut_anim(r, ta, TUT_ARR_LOCK, 0.0f, 3531.0f, -17.0f, cx);

    draw_tut_text("PARRY SLAP", 4307.3f, 284.4f, 42.0f);
    draw_tut_text("PRESS JUMP WHILE AIRBORNE TO\nNULLIFY OR INTERACT WITH <color=#ea328d>PINK</color> OBJECTS.\nTHIS ALSO BUILDS YOUR SUPER METER.", 4307.7f, 206.0f, 26.5f);
    draw_tut_anim(r, ta, TUT_ARR_P1, 0.0f, 4110.0f, -49.0f, cx);
    draw_tut_anim(r, ta, TUT_ARR_P2, 0.0f, 4356.0f, -49.0f, cx);
    draw_tut_anim(r, ta, TUT_ARR_P3, 0.0f, 4602.0f, -49.0f, cx);
    draw_tut_anim(r, ta, TUT_ARR_PBN, 0.0f, 4733.0f, 175.0f, cx);

    draw_tut_text("RESURRECT", 5496.9f, 223.4f, 42.0f);
    draw_tut_text("REVIVE YOUR DEAD PAL WITH\nA WELL TIMED <color=#ea328d>PARRY</color> ON THE\nGHOST -- 2P MODE ONLY.", 5496.9f, 145.0f, 26.5f);
    draw_tut_anim(r, ta, TUT_ARR_REV, 0.0f, 5274.8f, 196.2f, cx);

    draw_tut_text("EX MOVE", 5936.4f, 2.7f, 42.0f);
    draw_tut_text("AN UPGRADED ATTACK THAT\nREQUIRES ONE SUPER METER CARD.", 5932.2f, -57.0f, 26.5f);

    draw_tut_text("COIN", 6713.2f, 213.7f, 42.0f);
    draw_tut_text("COLLECT COINS TO PURCHASE\nITEMS FROM THE SHOP.", 6712.9f, 154.0f, 26.5f);

    draw_tut_text("SWITCH WEAPONS", 6940.3f, 27.1f, 42.0f);
    draw_tut_text("FLIPS BETWEEN YOUR TWO\nEQUIPPED WEAPONS.", 6940.3f, -33.0f, 26.5f);

    // 2. Obstaculos y plataformas (posiciones exactas de Unity)
    draw_tut_anim(r, ta, TUT_CUBE_1,     0.0f, 1071.1f, -297.3f, cx);
    draw_tut_anim(r, ta, TUT_CYL_PLAT,   0.0f, 2022.0f,  105.0f, cx);
    if (ts.pyramid_alive)
    {
        draw_tut_anim(r, ta, TUT_PLINTH_BEF,  0.0f, 3698.0f, -283.2f, cx);
        draw_tut_anim(r, ta, TUT_PYRAMID_TOP, 0.0f, 3711.3f,   23.1f, cx);
        draw_tut_anim(r, ta, TUT_TARGET, ts.target_anim_time, 3713.0f, 145.0f, cx, ts.target_flash > 0.0f);
    }
    else
    {
        draw_tut_anim(r, ta, TUT_PLINTH_AFT, 0.0f, 3698.0f, -283.2f, cx);
    }

    // 3 Esferas de Parry Slap
    static const float SPH_X[3] = {4115.0f, 4361.0f, 4607.0f};
    static const int SPH_NORM[3] = {TUT_SPHERE_N2, TUT_SPHERE_N1, TUT_SPHERE_N2};
    static const int SPH_PINK[3] = {TUT_SPHERE_P2, TUT_SPHERE_P1, TUT_SPHERE_P2};
    for (int i = 0; i < 3; i++)
    {
        int aid = (ts.active_sphere == (uint8_t)i) ? SPH_PINK[i] : SPH_NORM[i];
        draw_tut_anim(r, ta, aid, 0.0f, SPH_X[i], 70.0f, cx);
    }

    draw_tut_anim(r, ta, TUT_CYLINDER_1, 0.0f, 4896.0f, -284.0f, cx);
    draw_tut_anim(r, ta, TUT_CUBE_2,     0.0f, 5121.0f, -297.3f, cx);

    // Fantasma de resurreccion
    int ghost_aid = ts.ghost_reviving ? TUT_GHOST_REVIVE : TUT_GHOST_IDLE;
    draw_tut_anim(r, ta, ghost_aid, ts.ghost_anim_time, 5154.0f, ts.ghost_y, cx);

    draw_tut_anim(r, ta, TUT_CUBE_2, 0.0f, 6762.0f, -297.3f, cx);
    if (!ts.coin_collected)
        draw_tut_anim(r, ta, TUT_COIN, ts.coin_anim_time, 6774.7f, 27.4f, cx);

    // Puerta de salida
    draw_tut_anim(r, ta, TUT_DOOR, 0.0f, 7502.0f, -275.0f, cx);
    if (ts.prompt_exit)
    {
        float bob = std::sin(ts.player.world_time * 5.0f) * 4.0f;
        draw_interaction_prompt(r, ta.fonts, ta.glyph_box, ta.glyph_tail, ta.glyph_circle,
                                wx_to_sx(7497.0f, cx), wy_to_sy(50.0f + bob), "EXIT", TAIL_BOTTOM);
    }

    // 3. Cuphead, proyectiles y VFX
    draw_intro_player(r, ts.player, ta.cuphead, cx, -275.0f);
    draw_intro_bullets(r, ts.bullets, ts.ex_bullets, ts.player.world_time, ta.cuphead, cx);
    draw_intro_vfx(r, ts.vfx, ta.cuphead, ta.explo, cx);

    // 4. Marco superior del cuaderno, HUD y grano de pelicula
    g_cam_zoom = 1.0f;
    if (ta.fg.tex)
        SDL_RenderCopy(r, ta.fg.tex, nullptr, nullptr);

    draw_tut_hud(r, ts.player, ta.hud);
    draw_intro_film_grain(r, film_grain, ts.player.world_time);

    if (show_debug)
    {
        g_cam_zoom = 0.811f;
        int px = (int)wx_to_sx(ts.player.x, cx);
        int ph = (ts.player.ducking || ts.player.dash_timer > 0.0f) ? 44 : (!ts.player.grounded ? 82 : 112);
        int py = (int)wy_to_sy(ts.player.y + (float)ph);
        draw_box(r, px - (int)(24.0f * g_cam_zoom), py, (int)(48.0f * g_cam_zoom), (int)((float)ph * g_cam_zoom), 80, 255, 80);
        g_cam_zoom = 1.0f;
    }

    if (present)
        SDL_RenderPresent(r);
}
