#include "house_tutorial.h"
#include "lang.h"
#include "render.h"
#include "render_anim.h"
#include "render_player_body.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#ifdef CUPHEAD_PSP_OPT
int psp_action_button(int action); // controls.cpp: boton fisico asignado a cada accion
#endif

#ifdef __PSP__
bool hud_large(); // hud_trial.h
void hud_trial_draw(int, bool, float, bool, float);
#endif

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

#ifdef CUPHEAD_PSP_OPT
} // namespace
void draw_pad_symbol(SDL_Renderer *r, const BitmapFontBank &fonts, int action, float cx, float cy, float size, SDL_Color ink)
{
    const float h = size * 0.30f;
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    if (action == PAD_DOWN)
    {
        draw_filled_triangle(r, cx - h, cy - h * 0.7f, cx + h, cy - h * 0.7f, cx, cy + h, ink);
        return;
    }
    const int button = psp_action_button(action);
    if (button == 1)
    {
        const float t = std::max(2.0f, size * 0.10f);
        const SDL_FRect sides[4] = {{cx - h, cy - h, 2 * h, t}, {cx - h, cy + h - t, 2 * h, t},
                                    {cx - h, cy - h, t, 2 * h}, {cx + h - t, cy - h, t, 2 * h}};
        SDL_SetRenderDrawColor(r, ink.r, ink.g, ink.b, ink.a);
        for (const auto &side : sides)
            SDL_RenderFillRectF(r, &side);
    }
    else if (button == 3)
        draw_filled_triangle(r, cx - h, cy + h * 0.8f, cx + h, cy + h * 0.8f, cx, cy - h, ink);
    else
        bmf_draw_text(r, fonts, fonts.tex[BMF_VOGUE_EXTRABOLD].tex ? BMF_VOGUE_EXTRABOLD : BMF_VOGUE_BOLD, button == 2 ? "O" : button == 4 ? "L" : button == 5 ? "R" : "X",
                      cx, cy, size, ink, true);
}
namespace
{
#endif

static void draw_interaction_prompt(SDL_Renderer *r, const BitmapFontBank &fonts,
                                    const Sprite &glyph_box, const Sprite &glyph_tail,
                                    const Sprite &glyph_circle, float sx, float sy,
                                    const char *label, PromptTail tail)
{
    const SDL_Color bg{18, 18, 20, 232};
    const float key_sz = 22.0f;
    const float txt_sz = 24.0f;
    label = tr(label);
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
#ifdef CUPHEAD_PSP_OPT
    draw_pad_symbol(r, fonts, PAD_JUMP, kx, sy, key_sz);
#else
    bmf_draw_text(r, fonts, BMF_VOGUE_EXTRABOLD, "Z", kx, sy, key_sz, SDL_Color{30, 30, 33, 255}, true);
#endif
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

static const char *elder_kettle_line(uint8_t talk, uint8_t page)
{
    static const char *INITIAL[11] = {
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
    static const char *POST[3] = {
        "Well, what are you rascals waiting for? Off you go!",
        "Meanwhile, I shall try to figure some way out of this mess!",
        "Good luck, you troublesome little mugs!!"
    };
    static const char *TUTORIAL_DONE[2] = {
        "You'll have to lay out all those debtors to move on!",
        "Now shake a leg!"
    };
    static const char *SOME_BOSSES[4] = {
        "Why, you're making fine progress, boys!",
        "But that crumb King Dice won't let you move on just yet!",
        "You have to defeat all this isle's debtors first!",
        "'Til then, that double-crosser will keep giving you the high hat!"
    };
    static const char *ISLE_DONE[2] = {
        "Remember to collect all of those soul contracts, boys!",
        "It's your only way out of servitude to the Dark One!"
    };
    switch (talk)
    {
        case HOUSE_TALK_INITIAL: return INITIAL[page % 11];
        case HOUSE_TALK_TUTORIAL_DONE: return TUTORIAL_DONE[page % 2];
        case HOUSE_TALK_SOME_BOSSES: return SOME_BOSSES[page % 4];
        case HOUSE_TALK_ISLE_DONE: return ISLE_DONE[page % 2];
        default: return POST[page % 3];
    }
}
} // namespace

void draw_speech_bubble(SDL_Renderer *r, const SpeechArt &art, const char *raw_txt, float base_sx, float base_sy,
                        bool show_arrow, float anim_t)
{
    raw_txt = tr(raw_txt);
    std::string raw(raw_txt);
    upper_text(raw);

    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);

    const BitmapFontId fid = art.fonts->tex[BMF_FELIX_REGULAR].tex ? BMF_FELIX_REGULAR : BMF_VOGUE_BOLD;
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

    // Caja: esquina inferior derecha en (+50, -50) de base, 30 px de margen y crece hacia arriba a la izquierda.
    const float pad_x = 30.0f;
    const float pad_y = 30.0f;
    const float arrow_reserve = 56.0f;
    const float bw = std::max(max_lw, last_lw + arrow_reserve) + 2.0f * pad_x;
    const float bh = (float)lines.size() * line_h + 2.0f * pad_y;
    const float bx = std::max(8.0f, base_sx + 50.0f - bw);
    const float by = std::max(8.0f, base_sy + 50.0f - bh);

    if (art.box->tex)
        draw_bubble_nine_slice(r, *art.box, bx, by, bw, bh, 28);
    else
        draw_filled_pill(r, bx + bw * 0.5f, by + bh * 0.5f, bw, bh,
                         SDL_Color{247, 240, 220, 248}, SDL_Color{28, 24, 22, 255});
    if (art.tail->tex)
    {
        const SDL_FRect dst = {bx + bw - 73.0f - art.tail->w * 0.5f, by + bh - 11.0f, (float)art.tail->w, (float)art.tail->h};
        SDL_RenderCopyF(r, art.tail->tex, nullptr, &dst);
    }

    bmf_draw_text(r, *art.fonts, fid, joined.c_str(), bx + pad_x, by + bh * 0.5f - 2.0f, target_size,
                  SDL_Color{12, 12, 12, 255}, false, line_spacing);

    if (show_arrow && art.arrow->tex)
    {
        const float bob = std::sin(anim_t * 6.0f) * 3.0f;
        const SDL_FRect dst = {bx + bw - 35.6f - art.arrow->w * 0.5f + bob, by + bh - 37.5f - art.arrow->h * 0.5f,
                               (float)art.arrow->w, (float)art.arrow->h};
        SDL_RenderCopyF(r, art.arrow->tex, nullptr, &dst);
    }

    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
}

void split_wav(const SoundClip &whole, const uint32_t spans[][2], int count, SoundClip *out)
{
    const uint32_t samples = whole.data ? whole.len / 2 : 0; // Mono de 16 bits ya cargado.
    const uint32_t total = spans[count - 1][0] + spans[count - 1][1];
    const uint32_t step = samples >= total * 2 ? 2 : 1; // En PC el clip puede seguir en estereo.
    for (int i = 0; i < count; i++)
    {
        const bool fits = (spans[i][0] + spans[i][1]) * step <= samples;
        out[i] = fits ? SoundClip{whole.data + spans[i][0] * step * 2, spans[i][1] * step * 2, whole.gain_q8} : SoundClip{};
    }
}

bool draw_power_up(SDL_Renderer *r, const Sprite *pages, bool mugman, bool super, float t, float sx, float sy, bool flip_x)
{
    const int f = (int)(t * 24.0f);
    if (t < 0.0f || f >= POWER_UP_LEN || !pages[0].tex)
        return false;
    const int id = mugman ? POWER_UP_MM_CLIP[super][f] : POWER_UP_CH_CLIP[super][f];
    if (id < 0)
        return false;
    draw_sprite_frame(r, pages, mugman ? POWER_UP_MM[id] : POWER_UP_CH[id], sx, sy, flip_x, false);
    return true;
}

namespace
{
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

    PlayerSprite body;
    if (!player_sprite(r, cuphead_pages, p.anim_id, p.anim_time, p.hitstop_timer > 0.0f, body))
        return;
    Sprite page = {body.tex, 0, 0};
    SpriteFrame f = *body.f;
    f.page = 0;
    if (body.pink)
        SDL_SetTextureColorMod(page.tex, 255, 165, 225);
    draw_sprite_frame(r, &page, f, wx_to_sx(p.x, cam_x), wy_to_sy(p.y - PLAYER_FOOT_DROP), p.facing < 0, false);
    if (body.pink)
        SDL_SetTextureColorMod(page.tex, 255, 255, 255);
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

// Level.CreateHUD: la casa y el tutorial tambien son niveles y llevan el marcador, siempre con 3 de vida.
static void draw_tut_hud(SDL_Renderer *r, const IntroPlayer &p, const Sprite &hud)
{
#ifdef __PSP__
    if (hud_large()) // el mismo tamano que en las peleas
    {
        hud_trial_draw(3, false, p.super_meter, p.super_meter >= 50.0f, p.world_time);
        return;
    }
#endif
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
        SDL_Texture *sheet;
        const SpriteFrame &cr = hud_card(r, cidx, hud, sheet);
        int card_x = 108 + i * 18;
        int vis_h = (fill < 1.0f) ? (int)(cr.h * fill + 0.5f) : cr.h;
        if (vis_h < 1) vis_h = 1;
        SDL_Rect csrc = {cr.x, cr.y, cr.w, vis_h};
        SDL_Rect cdst = {card_x, 701 - vis_h, cr.w, vis_h};
        SDL_RenderCopy(r, sheet, &csrc, &cdst);
    }
}
} // namespace

// =========================================================================
// ELDER KETTLE'S HOUSE
// =========================================================================

// cuphead_atlas solo se repinta de azul si el cuerpo de Mugman sale de ahi; con player_body quedan los efectos.
static bool repaint_cuphead(SDL_Renderer *r, bool mugman)
{
#ifdef __PSP__
    (void)r;
    return mugman;
#else
    player_body_load(r);
    return mugman && !player_body_exists();
#endif
}

void house_load_assets(SDL_Renderer *r, HouseAssets &a, bool mugman_palette)
{
    if (a.loaded)
        return;
    a.bg = load_sprite(r, "assets/house_bg.png", SDL_BLENDMODE_NONE);
    a.fg = load_sprite(r, "assets/house_fg.png", SDL_BLENDMODE_BLEND);
    a.mugman = mugman_palette;
    char path[64];
    for (int i = 0; i < HOUSE_KETTLE_PAGES; i++)
    {
        std::snprintf(path, sizeof(path), "assets/house_kettle_%d.png", i);
        a.kettle[i] = load_sprite(r, path, SDL_BLENDMODE_BLEND);
    }
    for (int i = 0; i < POWER_UP_PAGES; i++)
    {
        std::snprintf(path, sizeof(path), "assets/house_power_%s_%d.png", mugman_palette ? "mm" : "ch", i);
        a.power_up[i] = load_sprite(r, path, SDL_BLENDMODE_BLEND);
    }
    const bool repaint = repaint_cuphead(r, mugman_palette);
    for (int i = 0; i < CUPHEAD_ATLAS_PAGES; i++)
    {
        std::snprintf(path, sizeof(path), "assets/cuphead_atlas_%d.png", i);
        a.cuphead[i] = load_sprite(r, path, SDL_BLENDMODE_BLEND, repaint);
    }
    a.voices = load_wav("assets/audio/sfx_ek_voices.wav");
    split_wav(a.voices, HOUSE_VOICE_SPAN, HOUSE_VOICE_CLIPS, a.ek_voice);
    a.sfx_potion_poof = load_wav("assets/audio/sfx_potion_poof.wav");
    a.sfx_potion_reveal = load_wav("assets/audio/sfx_potion_reveal.wav");
    a.sfx_powerup = load_wav("assets/audio/sfx_player_powerup.wav");
    a.hud = load_sprite(r, "assets/hud_atlas.png");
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
    for (auto &page : a.kettle)
        free_sprite(page);
    for (auto &page : a.power_up)
        free_sprite(page);
    free_sprite(a.hud);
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
    free_wav(&a.voices);
    for (auto &clip : a.ek_voice)
        clip = {};
    free_wav(&a.sfx_potion_poof);
    free_wav(&a.sfx_potion_reveal);
    free_wav(&a.sfx_powerup);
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
#ifdef CUPHEAD_PSP_OPT
    const float loud = 1.33f; // Aqui cada clip llega normalizado a 0.62 de pico.
#else
    const float loud = 1.0f;
#endif
    if (hs.house_sfx & HOUSE_SFX_TALK)
    {
        // Una frase nueva corta la anterior (OnDialogueTextSound).
        for (const auto &clip : ha.ek_voice)
            audio_stop_clip(&audio, &clip);
        const uint8_t *group = HOUSE_VOICE_GROUP[hs.voice % 6];
        play_var(audio, ha.ek_voice + group[0], group[1], 0.72f);
    }
    if (hs.house_sfx & HOUSE_SFX_REVEAL)
        audio_play_sfx_unlocked(&audio, &ha.sfx_potion_reveal, 0.75f * loud, 1.0f);
    if (hs.house_sfx & HOUSE_SFX_POTION)
    {
        audio_play_sfx_unlocked(&audio, &ha.sfx_potion_poof, 0.75f * loud, 1.0f);
        audio_play_sfx_unlocked(&audio, &ha.sfx_powerup, 0.35f * loud, 1.0f);
    }
    if (audio.dev)
        SDL_UnlockAudioDevice(audio.dev);
}

static void draw_house_frame(SDL_Renderer *r, const HouseAssets &ha, int frame, float wx, float wy, float cam_x,
                             Uint8 alpha = 255)
{
    if (frame >= 0)
        draw_sprite_frame(r, ha.kettle, HOUSE_KETTLE_FRAMES[frame], wx_to_sx(wx, cam_x), wy_to_sy(wy), false, false, alpha);
}

void house_render(SDL_Renderer *r, const HouseState &hs, const HouseAssets &ha,
                  SDL_Texture *film_grain, bool show_debug, bool present)
{
    const float cam = hs.cam_x;
    SDL_SetRenderDrawColor(r, 20, 16, 14, 255);
    SDL_RenderClear(r);

    if (ha.bg.tex)
    {
        const SDL_FRect dst = {-40.0f - cam, 0.0f, 1360.0f, 720.0f};
        SDL_RenderCopyF(r, ha.bg.tex, nullptr, &dst);
    }

    // Resplandor animado de la chimenea (suave parpadeo calido)
    float flicker = 0.68f + 0.20f * std::sin(hs.ek_anim_time * 7.5f) + 0.10f * std::sin(hs.ek_anim_time * 13.0f);
    draw_house_frame(r, ha, HOUSE_GLOW_FRAME, 345.8f, -163.7f, cam, (Uint8)(flicker * 255.0f));

    // Notas musicales del fonografo: tres dibujos que se turnan al azar.
    const int notes = (int)(hs.notes_anim_time * 24.0f), lap = notes / 19;
    draw_house_frame(r, ha, HOUSE_CLIP_NOTES[((unsigned)lap * 2654435761u >> 16) % 3][notes % 19], -94.7f, 109.3f, cam);

    const int clip = hs.ek_clip % 8;
    const int frame = std::max(0, std::min(HOUSE_CLIP_LEN[clip] - 1, (int)(hs.ek_t * 24.0f)));
    draw_house_frame(r, ha, HOUSE_CLIP_KETTLE[clip][frame], 527.0f, -272.0f, cam);
    draw_house_frame(r, ha, HOUSE_CLIP_BOTTLE[clip][frame], 527.0f, -272.0f, cam);
    draw_house_frame(r, ha, HOUSE_CLIP_STEAM[clip][frame], 329.4f, -2.9f, cam);

    // Cuphead, disparos y VFX
    if (!draw_power_up(r, ha.power_up, ha.mugman, false, hs.power_t, wx_to_sx(hs.player.x, cam), wy_to_sy(hs.player.y),
                       hs.player.facing < 0))
        draw_intro_player(r, hs.player, ha.cuphead, cam, -240.0f);
    draw_intro_bullets(r, hs.bullets, hs.ex_bullets, hs.player.world_time, ha.cuphead, cam);
    draw_intro_vfx(r, hs.vfx, ha.cuphead, nullptr, cam);

    // Sillon, sofa y vineta en primer plano: ParallaxLayer los aleja un 30% mas que la camara.
    if (ha.fg.tex)
    {
        const SDL_FRect dst = {-52.0f - cam * 1.3f, 0.0f, 1384.0f, 720.0f};
        SDL_RenderCopyF(r, ha.fg.tex, nullptr, &dst);
    }

    // Burbujas de interaccion o dialogo de Elder Kettle
    float bob = std::sin(hs.player.world_time * 5.0f) * 4.0f;
    if (hs.dialogue_active && hs._h1 == HOUSE_STAGE_TALK)
    {
        const SpeechArt art = {&ha.speech_box, &ha.speech_tail, &ha.speech_arrow, &ha.fonts};
        draw_speech_bubble(r, art, elder_kettle_line(hs._h0, hs.dialogue_page), wx_to_sx(427.3f, cam), wy_to_sy(102.4f),
                           hs.page_lock <= 1e-4f, hs.player.world_time);
    }
    else if (hs.prompt == HOUSE_ZONE_EXIT)
    {
        draw_interaction_prompt(r, ha.fonts, ha.glyph_box, ha.glyph_tail, ha.glyph_circle,
                                wx_to_sx(-530.0f, cam), wy_to_sy(-75.0f + bob), "EXIT", TAIL_LEFT);
    }
    else if (hs.prompt == HOUSE_ZONE_TUTORIAL)
    {
        draw_interaction_prompt(r, ha.fonts, ha.glyph_box, ha.glyph_tail, ha.glyph_circle,
                                wx_to_sx(-67.5f, cam), wy_to_sy(-76.0f + bob), "TUTORIAL", TAIL_BOTTOM);
    }
    else if (hs.prompt == HOUSE_ZONE_TALK)
    {
        draw_interaction_prompt(r, ha.fonts, ha.glyph_box, ha.glyph_tail, ha.glyph_circle,
                                wx_to_sx(431.8f, cam), wy_to_sy(-8.2f + bob), "", TAIL_BOTTOM);
    }

    draw_tut_hud(r, hs.player, ha.hud);
    draw_intro_film_grain(r, film_grain, hs.player.world_time);

    if (show_debug)
    {
        int px = (int)wx_to_sx(hs.player.x, cam);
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
#ifdef __PSP__
        std::snprintf(path, sizeof(path), "assets/tutorial_nat_atlas_%d.png", i);
#else
        std::snprintf(path, sizeof(path), "assets/tutorial_atlas_%d.png", i);
#endif
        a.atlas[i] = load_sprite(r, path);
    }
    const bool repaint = repaint_cuphead(r, mugman_palette);
    for (int i = 0; i < CUPHEAD_ATLAS_PAGES; i++)
    {
        std::snprintf(path, sizeof(path), "assets/cuphead_atlas_%d.png", i);
        a.cuphead[i] = load_sprite(r, path, SDL_BLENDMODE_BLEND, repaint);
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
#ifdef __PSP__
    const int n = room_tab_count(0, idx);
    const SpriteFrame *parts = room_tab_parts(0, idx);
    const float sy = wy_to_sy(wy);
    for (int i = 0; i < n; ++i)
        draw_sprite_frame(r, ta.atlas, parts[i], sx, sy, false, hit_flash);
#else
    draw_sprite_frame(r, ta.atlas, TUTORIAL_FRAMES[idx], sx, wy_to_sy(wy), false, hit_flash);
#endif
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
    auto draw_tut_text = [&](const char *txt, float wx, float wy, float pt, float max_w = 330.0f) {
        float sx = wx_to_sx(wx, cx);
        if (sx < -420.0f || sx > 1700.0f)
            return;
        const char *shown = tr(txt);
        float sy = wy_to_sy(wy);
        const float size = pt * g_cam_zoom;
        if (shown != txt)
        {
            // Traducida: se parte sola y el primer renglon queda donde estaba el del original.
            const float line_h = (float)BMF_DEFS[BMF_VOGUE_BOLD].line_height * size / (float)BMF_DEFS[BMF_VOGUE_BOLD].size * 1.08f;
            // Los anchos no cambian entre cuadros: se guardan por letrero.
            static struct { const char *key; float width; uint8_t language; } widths[32];
            auto *slot = widths;
            while (slot < widths + 31 && slot->key && slot->key != txt)
                ++slot;
            if (slot->key != txt || slot->language != lang_current())
                *slot = {txt, bmf_balanced_width(BMF_VOGUE_BOLD, shown, size, max_w), lang_current()};
            max_w = slot->width;
            const int extra = bmf_wrapped_lines(BMF_VOGUE_BOLD, shown, size, max_w) - bmf_wrapped_lines(BMF_VOGUE_BOLD, txt, size, 9999.0f);
            sy += (float)extra * 0.5f * line_h;
            bmf_draw_text_wrapped(r, ta.fonts, BMF_VOGUE_BOLD, shown, sx, sy, size, max_w, ink, true, 1.08f);
            return;
        }
        bmf_draw_text(r, ta.fonts, BMF_VOGUE_BOLD, shown, sx, sy, size, ink, true, 1.08f);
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
    draw_tut_text("PRESS JUMP WHILE AIRBORNE TO\nNULLIFY OR INTERACT WITH <color=#ea328d>PINK</color> OBJECTS.\nTHIS ALSO BUILDS YOUR SUPER METER.", 4307.7f, 206.0f, 26.5f, 500.0f);
    draw_tut_anim(r, ta, TUT_ARR_P1, 0.0f, 4110.0f, -49.0f, cx);
    draw_tut_anim(r, ta, TUT_ARR_P2, 0.0f, 4356.0f, -49.0f, cx);
    draw_tut_anim(r, ta, TUT_ARR_P3, 0.0f, 4602.0f, -49.0f, cx);
    draw_tut_anim(r, ta, TUT_ARR_PBN, 0.0f, 4733.0f, 175.0f, cx);

    draw_tut_text("RESURRECT", 5496.9f, 223.4f, 42.0f);
    draw_tut_text("REVIVE YOUR DEAD PAL WITH\nA WELL TIMED <color=#ea328d>PARRY</color> ON THE\nGHOST -- 2P MODE ONLY.", 5496.9f, 145.0f, 26.5f, 460.0f);
    draw_tut_anim(r, ta, TUT_ARR_REV, 0.0f, 5274.8f, 196.2f, cx);

    draw_tut_text("EX MOVE", 5936.4f, 2.7f, 42.0f);
    draw_tut_text("AN UPGRADED ATTACK THAT\nREQUIRES ONE SUPER METER CARD.", 5932.2f, -57.0f, 26.5f, 380.0f);

    draw_tut_text("COIN", 6713.2f, 213.7f, 42.0f);
    draw_tut_text("COLLECT COINS TO PURCHASE\nITEMS FROM THE SHOP.", 6712.9f, 154.0f, 26.5f);

    draw_tut_text("SWITCH WEAPONS", 6940.3f, 27.1f, 42.0f);
    draw_tut_text("FLIPS BETWEEN YOUR TWO\nEQUIPPED WEAPONS.", 6940.3f, -33.0f, 26.5f);

#ifdef CUPHEAD_PSP_OPT
    // Boton asignado a cada accion, encima del titulo de su letrero.
    static const struct { uint8_t action; float x, y; } PADS[] = {
        {PAD_DOWN, 159.1f, 108.0f},     {PAD_JUMP, 708.6f, -104.0f},    {PAD_DASH, 1389.1f, 279.0f},
        {PAD_DOWN, 1994.0f, -66.0f},    {PAD_JUMP, 2086.0f, -66.0f},    {PAD_SHOOT, 2737.4f, 108.0f},
        {PAD_LOCK, 3176.8f, 108.0f},    {PAD_JUMP, 4307.3f, 346.0f},    {PAD_EX, 5936.4f, 65.0f},
        {PAD_SWITCH, 6940.3f, 89.0f},
    };
    for (const auto &pad : PADS)
    {
        const float sx = wx_to_sx(pad.x, cx);
        if (sx < -60.0f || sx > 1340.0f)
            continue;
        const float sy = wy_to_sy(pad.y);
        if (ta.glyph_circle.tex)
        {
            const SDL_FRect g = {sx - 21.0f, sy - 21.0f, 42.0f, 42.0f};
            SDL_RenderCopyF(r, ta.glyph_circle.tex, nullptr, &g);
        }
        draw_pad_symbol(r, ta.fonts, pad.action, sx, sy, 33.0f);
    }
#endif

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
