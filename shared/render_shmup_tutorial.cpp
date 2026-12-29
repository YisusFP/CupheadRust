// Tutorial de avion (scene_level_shmup_tutorial). El Canvas de la escena va a 1280x720, asi que las posiciones de aqui
// son de pantalla; el avion, sus disparos y las esferas vienen del nucleo (shmup_tutorial_view).
#include "render_plane.h"
#include "bitmap_font.h"
#include "lang.h"
#include "shmup_tut_atlas.h"
#ifdef CUPHEAD_PSP_OPT
#include "house_tutorial.h" // draw_pad_symbol
#endif
#include <algorithm>
#include <cstdio>
#include <cstring>

namespace
{
// Nada lastima al avion ni recibe sus disparos: las chispas de los golpes no hacen falta.
constexpr plane_art::Clips PLANE = {STUT_PUFF_A, STUT_SHRINK_FX, STUT_GROW_FX, 0, 0, STUT_PARRY_SPARK,
                                    STUT_BOMB, 0, 0, STUT_MAGNET, STUT_MAGNET_ZAP, STUT_MAGNET_POP, STUT_MAGNET_TRAIL_A,
                                    -1, STUT_SMALL_DEATH_A};

constexpr SDL_Color WHITE = {255, 255, 255, 255};
constexpr SDL_Color INK = {38, 90, 160, 255}; // el papel, que se ve por el hueco de la letra (mat_alpha_mask_font_vogue)

BitmapFontBank g_fonts;
Sprite g_pages[STUT_ATLAS_PAGES];

const SpriteFrame *frames()
{
#ifdef __PSP__
    return room_tab_parts(4, 0); // cada cuadro cabe en un trozo: la tabla es la lista de cuadros
#else
    return STUT_FRAMES;
#endif
}

void ensure_page(SDL_Renderer *r, int i)
{
    if (g_pages[i].tex)
        return;
    char path[64];
#ifdef __PSP__
    std::snprintf(path, sizeof(path), "assets/shmup_tut_nat_atlas_%d.png", i);
#else
    std::snprintf(path, sizeof(path), "assets/shmup_tut_atlas_%d.png", i);
#endif
    g_pages[i] = load_sprite(r, path);
}

void stamp(SDL_Renderer *r, int id, float x, float y)
{
    draw_sprite_frame(r, g_pages, frames()[id], x, y, false, false);
}

// Canvas/ShmupTutorial_Mask: mientras el plano se abre, lo dibujado solo se ve entre sus dos orillas.
#ifndef __PSP__
SDL_Rect paper_gap(int paper, float top, float bottom)
{
    constexpr int H = 720 / STUT_BANDS;
    int left = 0, right = 1280;
    for (int k = std::max(0, int(top) / H); k <= std::min(STUT_BANDS - 1, int(bottom) / H); ++k)
    {
        left = std::max<int>(left, STUT_HOLE[paper][k][0]);
        right = std::min<int>(right, STUT_HOLE[paper][k][1]);
    }
    return {left, 0, std::max(0, right - left), 720};
}
#endif

template <typename F> void on_paper(SDL_Renderer *r, int paper, float y, float half, F draw)
{
#ifndef __PSP__
    if (paper < STUT_FIRST_OPEN)
    {
        const SDL_Rect gap = paper_gap(paper, y - half, y + half);
        if (!gap.w)
            return;
        SDL_RenderSetClipRect(r, &gap);
        draw();
        SDL_RenderSetClipRect(r, nullptr);
        return;
    }
#endif
    draw();
}

// ShmupTutorial_BG y ShmupTutorial_Linework.
void draw_blueprint(SDL_Renderer *r, int paper, const Sprite &film)
{
#ifndef __PSP__
    if (film.tex) // platforms/pc/phase_assets.cpp lo va pasando
    {
        const SDL_FRect all = {0, 0, 1280, 720};
        SDL_RenderCopyF(r, film.tex, nullptr, &all);
        const SpriteFrame &f = STUT_FRAMES[STUT_LINES];
        if (paper >= STUT_FIRST_OPEN)
            return stamp(r, STUT_LINES, 640, 360);
        constexpr int H = 720 / STUT_BANDS;
        for (int k = 0; k < STUT_BANDS; ++k)
        {
            const SDL_Rect sheet = {640 + f.ox, 360 + f.oy, f.w, f.h};
            const SDL_Rect gap = {STUT_HOLE[paper][k][0], k * H, STUT_HOLE[paper][k][1] - STUT_HOLE[paper][k][0], H};
            SDL_Rect part;
            if (!SDL_IntersectRect(&sheet, &gap, &part))
                continue;
            const SDL_Rect src = {f.x + part.x - sheet.x, f.y + part.y - sheet.y, part.w, part.h};
            SDL_RenderCopy(r, g_pages[f.page].tex, &src, &part);
        }
        return;
    }
    for (int i = 1; i < STUT_ATLAS_PAGES; ++i)
        ensure_page(r, i);
#endif
    (void)film;
    stamp(r, STUT_OPEN + std::max(0, paper - STUT_FIRST_OPEN), 640, 360);
}

// Un renglon del plano: su boton, el titulo (TextMeshPro de 33 en 140 px) y la explicacion (de 21).
struct Row
{
    const char *title, *help;
    float y, help_y, help_w;
    const char *key;
    int pad; // PspAction
};
#ifdef __PSP__
constexpr float SPECIAL_W = 275; // parte "SUPER / BOMB MORPH" en vez de dejar sola la ultima palabra
#else
constexpr float SPECIAL_W = 375;
#endif
constexpr Row ROWS[] = {
    {"SHOOT", "HOLD FOR RAPID FIRE.", 175.5f, 174.0f, 275, "X", 1},
    {"SPECIAL", "ONE METER: EX ATTACK.\nFULL METER: SUPER BOMB MORPH.", 288.3f, 287.4f, SPECIAL_W, "V", 3},
    {"PARRY", "PRESS AT ANY TIME TO NULLIFY\nOR INTERACT WITH PINK OBJECTS.", 401.3f, 400.9f, 375, "Z", 0},
    {"SHRINK", "HOLD TO REDUCE SIZE & INCREASE SPEED -- EQUIPPED WITH MINI-BULLETS.", 511.6f, 513.0f, 375, "SHIFT", 2},
};

#ifdef CUPHEAD_PSP_OPT
void draw_key(SDL_Renderer *r, const Row &row)
{
    static_assert(PAD_JUMP == 0 && PAD_SHOOT == 1 && PAD_DASH == 2 && PAD_EX == 3, "Row::pad");
    constexpr float KEY_X = 214.8f;
    const SpriteFrame &f = frames()[STUT_KEY];
    const SDL_Rect src = {f.x, f.y, f.w, f.h};
    const SDL_FRect dst = {KEY_X - 18, row.y - 18, 36, 36};
    SDL_RenderCopyF(r, g_pages[f.page].tex, &src, &dst);
    draw_pad_symbol(r, g_fonts, row.pad, KEY_X, row.y, 28, INK);
}
#else
// CupheadGlyph: circulo de 25 a 1.25, o pastilla hasta la misma orilla derecha si el nombre es largo.
void draw_key(SDL_Renderer *r, const Row &row)
{
    constexpr float SIZE = 31.25f, KEY_X = 214.8f, TEXT = 21.25f, PADDING = 17.5f;
    const size_t letters = std::strlen(row.key);
    const float scale = TEXT / float(BMF_DEFS[BMF_VOGUE_BOLD].size);
    const float w = letters > 1 ? bmf_measure_line(BMF_VOGUE_BOLD, row.key, row.key + letters, scale) + PADDING : SIZE;
    const float left = letters > 1 ? KEY_X + SIZE * .5f - w : KEY_X - SIZE * .5f, top = row.y - SIZE * .5f;
    const SpriteFrame &f = frames()[STUT_KEY];
    SDL_Texture *tex = g_pages[f.page].tex;
    SDL_SetTextureColorMod(tex, 231, 240, 248);
    const int half = f.w / 2;
    const SDL_Rect cut[3] = {{f.x, f.y, half, f.h}, {f.x + half - 1, f.y, 2, f.h}, {f.x + half, f.y, half, f.h}};
    // el centro se mete 1 px bajo cada punta: si no, el filtrado deja una raya en la junta
    const SDL_FRect to[3] = {{left, top, SIZE * .5f, SIZE}, {left + SIZE * .5f - 1, top, w - SIZE + 2, SIZE},
                             {left + w - SIZE * .5f, top, SIZE * .5f, SIZE}};
    for (int i = 0; i < 3; ++i)
        SDL_RenderCopyF(r, tex, &cut[i], &to[i]);
    SDL_SetTextureColorMod(tex, 255, 255, 255);
    bmf_draw_text(r, g_fonts, BMF_VOGUE_BOLD, row.key, left + w * .5f, row.y, TEXT, INK, true);
}
#endif

void draw_rows(SDL_Renderer *r, int paper)
{
#ifdef __PSP__
    constexpr float HELP = 25, WIDER = 1.04f; // a 21 las letras quedarian en 5 pixeles de la consola
#else
    constexpr float HELP = 21, WIDER = 1;
#endif
    constexpr float LEFT = 248.8f, HELP_LEFT = 397.9f, SPACING = .906f; // 229.19 / 191 por punto de TextMeshPro
    for (const Row &row : ROWS)
        on_paper(r, paper, row.y, 30, [&] {
            draw_key(r, row);
            const char *title = tr(row.title);
            bmf_draw_text(r, g_fonts, BMF_VOGUE_BOLD, title, LEFT, row.y, bmf_fit(BMF_VOGUE_BOLD, title, 33, 140), WHITE, false);
            bmf_draw_text_wrapped(r, g_fonts, BMF_VOGUE_BOLD, tr(row.help), HELP_LEFT, row.help_y, HELP, row.help_w * WIDER,
                                  WHITE, false, SPACING);
        });
}

// Canvas/ExitSign: el rotulo dibujado en ingles, o texto en los demas idiomas.
void draw_exit_sign(SDL_Renderer *r, const ShmupTutView &v, int paper)
{
    const float x = to_screen_fx(v.exit_x), y = to_screen_fy(v.exit_y);
    on_paper(r, paper, y, 14, [&] {
        const char *text = tr("EXIT");
        if (!std::strcmp(text, "EXIT"))
            stamp(r, STUT_EXIT, x, y);
        else
            bmf_draw_text(r, g_fonts, BMF_VOGUE_BOLD, text, x - 33, y, bmf_fit(BMF_VOGUE_BOLD, text, 23, 72), WHITE, false);
    });
}

// LevelUIInteractionDialogue sobre el jugador, solo con el boton.
void draw_accept_prompt(SDL_Renderer *r, const PlaneView &p)
{
    const float x = to_screen_fx(p.x), y = to_screen_fy(p.y + 85);
    stamp(r, STUT_PROMPT, x, y);
#ifdef CUPHEAD_PSP_OPT
    draw_pad_symbol(r, g_fonts, PAD_JUMP, x, y, 22);
#else
    bmf_draw_text(r, g_fonts, BMF_VOGUE_BOLD, "Z", x, y, 22, SDL_Color{30, 30, 33, 255}, true);
#endif
}

// Entre dos cuadros de la simulacion. Devuelve el reloj.
float smooth(PlaneView &p, const GameState &s)
{
    ShmupTutView was;
    if (!g_prev_game_state || g_render_alpha >= .999f || !shmup_tutorial_view(g_prev_game_state, &was))
        return s.world_time;
    const float before = g_prev_game_state->world_time, k = g_render_alpha;
    if (s.world_time <= before || s.world_time - before > .05f)
        return s.world_time;
    p.x = render_lerp_pos(was.plane.x, p.x, k), p.y = render_lerp_pos(was.plane.y, p.y, k);
    for (size_t i = 0; i < PLANE_MAX_SHOTS; ++i)
    {
        PlaneShot &a = p.shots[i];
        const PlaneShot &b = was.plane.shots[i];
        if (a.kind == b.kind && a.t >= b.t)
            a.x = render_lerp_pos(b.x, a.x, k), a.y = render_lerp_pos(b.y, a.y, k);
    }
    return before + (s.world_time - before) * k;
}
} // namespace

void draw_shmup_tutorial_world(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    static ShmupTutView v;
    SDL_SetRenderDrawColor(r, 30, 56, 86, 255);
    SDL_RenderClear(r);
    if (!shmup_tutorial_view(&state, &v))
        return;
    bmf_load(r, g_fonts, BMF_VOGUE_BOLD);
#ifdef __PSP__
    for (int i = 0; i < STUT_ATLAS_PAGES; ++i)
        ensure_page(r, i);
    if (!frames())
        return;
#else
    ensure_page(r, 0);
#endif
    const float now = smooth(v.plane, state);
    g_cam_x = v.cam_x;
    g_cam_y = v.cam_y;
    g_cam_zoom = 1.0f;
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);

    const int paper = STUT_PAPER[v.paper];
    draw_blueprint(r, paper, assets.isle2_loop);
    draw_rows(r, paper);
    const float sphere_y = to_screen_fy(v.target_y[v.pink]);
    on_paper(r, paper, sphere_y, 37, [&] { stamp(r, STUT_SPHERE + v.pink, to_screen_fx(v.target_x[v.pink]), sphere_y); });
    draw_exit_sign(r, v, paper);

    const isle2::Art art{r, g_pages, STUT_CLIPS, frames(), now};
    static plane_art::Trail trail(PLANE);
    static float last_parry = 1;
    trail.update(art, state, v.plane, now);
    float parry = 1;
    for (const Vfx &fx : state.vfx)
        if (fx.active && fx.kind == VFX_PARRY)
        {
            parry = fx.anim_time;
            if (parry < last_parry)
                trail.parried(art, fx.x, fx.y);
        }
    last_parry = parry;
    plane_art::Plane plane{art, assets, state, v.plane, PLANE, trail};
#ifdef __PSP__
    plane.main = blimp_main_atlas(nullptr);
    plane.extra = blimp_extra_atlas(nullptr);
#endif
    plane.small_shots();
    plane.body();
    plane.shots();
    plane.effects();
    if (v.in_exit)
        draw_accept_prompt(r, v.plane);
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
}
