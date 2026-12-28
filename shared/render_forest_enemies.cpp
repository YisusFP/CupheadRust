// Enemigos de Forest Follies. La logica vive en core/src/levels/forest/enemies (forest_enemy_view: tipo, estado del
// Animator, tiempo en el clip, transform y vida); aqui se traduce a los clips de forest_enemy_atlas.h
// (tools/pack_forest_enemies.py). El estado solo visual (destello, efectos, mariposas, monedas recogidas) lo lleva
// forest_enemy_fx.cpp. Tambien van aqui las monedas (LevelCoin) y las helices de las plataformas moviles, que son
// sprites animados del mismo atlas.
#include "forest_enemy_fx.h"
#include "render.h"
#include <cmath>

namespace
{
// LevelCoin de scene_level_platforming_1_1F (mismo orden que COINS de core/src/levels/forest/scene_gen.rs).
const float COIN_X[FOREST_COINS] = {3183.093f, 8637.0f, 13025.0f, 16991.234f, 22082.0f};
const float COIN_Y[FOREST_COINS] = {505.19f, 653.0f, 713.0f, 802.0f, -13.0f};

// Propeller_Normal / Propeller_Small (hijos de Platform_Floating_00x/Platform): mover (orden de MOVERS), posicion
// respecto al origen del mover y escala x.
struct Propeller
{
    int mover;
    float dx, dy, sx;
};
const Propeller PROPELLERS[6] = {
    {0, -3.3f, -47.6f, 1.0f},        // Platform_Floating_003 (Propeller_Normal)
    {1, -4.8f, -25.8f, 0.6249842f},  // Platform_Floating_002 (4)
    {5, -4.8f, -24.9f, 0.6249842f},  // Platform_Floating_002 (3)
    {2, -4.8f, -49.1f, 0.6249842f},  // Platform_Floating_002
    {4, -2.0f, -48.8f, 0.6249842f},  // Platform_Floating_001
    {3, -2.0f, -24.9f, 0.6249842f},  // Platform_Floating_001 (2)
};

int butterfly_clip(const ForestEnemySprite &it, const ForestObjFx &o)
{
    // SelectColor: 1 = sprite1 (Purple), 2 = sprite2 (Yellow), 3 = sprite3 (Pink); el atlas va Yellow, Purple, Pink
    static const int COL[4] = {0, 1, 0, 2};
    return FEN_BUTTERFLY_P1_YELLOW + (o.var - 1) * 3 + COL[it.anim & 3];
}

int clip_of(const ForestEnemySprite &it, const ForestObjFx &o, float *t, float *sx)
{
    *t = it.t;
    *sx = it.sx;
    switch (it.kind)
    {
    case FOREST_EK_BLOB: return FEN_BLOB_RUN + it.anim;
    case FOREST_EK_GRUNT: return FEN_GRUNT_RUN + it.anim;
    case FOREST_EK_CHOMPER: return FEN_CHOMPER_UP + it.anim;
    case FOREST_EK_LOBBER: return FEN_LOBBER_IDLE + it.anim;
    case FOREST_EK_MUSHROOM: return FEN_MUSH_HIDDEN + it.anim;
    case FOREST_EK_ACORN: return FEN_ACORN_IDLE + it.anim;
    case FOREST_EK_PROPELLER: return FEN_PROPELLER;
    case FOREST_EK_MAKER: return it.anim ? FEN_MAKER_DEATH : FEN_MAKER_IDLE;
    case FOREST_EK_MAKER_GRUNT: return FEN_MAKER_GRUNT;
    case FOREST_EK_SPIKER: return FEN_SPIKER;
    case FOREST_EK_LOBBER_SEED: *t += o.t_off; *sx = o.sx; return FEN_LOBBER_SEED;
    case FOREST_EK_MUSH_CLOUD: return it.anim ? FEN_MUSH_CLOUD_PINK : FEN_MUSH_CLOUD;
    case FOREST_EK_LOBBER_EXPLOSION: *sx = o.sx; return FEN_LOBBER_EXPLOSION;
    case FOREST_EK_BUTTERFLY: *t = o.t; return butterfly_clip(it, o);
    default: return -1;
    }
}

int emit_clip(int clip, float t, float x, float y, float sx, float sy, float rot, bool flash, ForestEnDraw *out, int n,
              int cap)
{
    const ForestEnClip &c = FOREST_EN_CLIPS[clip];
    if (c.loop && c.len > 0.0f)
        t = std::fmod(std::fmax(t, 0.0f), c.len);
    else
        t = std::fmin(t, c.len);
    const float rr = rot * 0.017453292f, cs = std::cos(rr), sn = std::sin(rr);
    for (int k = 0; k < c.ntracks && n < cap; ++k)
    {
        const ForestEnTrack &tr = FOREST_EN_TRACKS[c.track0 + k];
        const ForestEnKey *key = nullptr;
        for (int i = 0; i < tr.nkeys; ++i)
            if (FOREST_EN_KEYS[tr.key0 + i].t <= t + 1e-4f)
                key = &FOREST_EN_KEYS[tr.key0 + i];
        if (!key || key->spr < 0)
            continue;
        // posicion local del hijo (escala y giro del padre)
        const float lx = key->dx * sx, ly = key->dy * sy;
        out[n++] = {tr.order, tr.layer, (uint8_t)flash, (int8_t)-1, (uint16_t)key->spr, x + cs * lx - sn * ly, y + sn * lx + cs * ly, sx,
                    sy, rot};
    }
    return n;
}
} // namespace

int forest_enemy_draws(const GameState &state, ForestEnDraw *out, int cap)
{
    static ForestEnemyView v, pv;
    ForestView fv, pfv;
    if (!forest_enemy_view(&state, &v) || !forest_view(&state, &fv))
        return 0;
    const bool has_prev = g_prev_game_state && g_render_alpha < 0.999f && g_prev_game_state->level_id == state.level_id
                          && forest_enemy_view(g_prev_game_state, &pv) && forest_view(g_prev_game_state, &pfv);
    if (has_prev)
    {
        for (int i = 0; i < FOREST_MOVERS; ++i)
        {
            fv.mover_x[i] = render_lerp_pos(pfv.mover_x[i], fv.mover_x[i], g_render_alpha);
            fv.mover_y[i] = render_lerp_pos(pfv.mover_y[i], fv.mover_y[i], g_render_alpha);
            fv.mover_sag[i] = render_lerp_pos(pfv.mover_sag[i], fv.mover_sag[i], g_render_alpha, 40.0f);
        }
    }
    int n = 0;
    // Animator de monedas y helices: arrancan con la escena, todos en fase
    const float t_scene = state.world_time;
    for (int i = 0; i < FOREST_COINS && i < fv.coin_count; ++i)
    {
        const ForestCoinFx &c = g_forest_coin[i];
        if (!(fv.coins & (1u << i)))
            n = emit_clip(FEN_COIN_IDLE, t_scene, COIN_X[i], COIN_Y[i], 1.0f, 1.0f, 0.0f, false, out, n, cap);
        else if (c.dying && c.t < FOREST_EN_CLIPS[FEN_COIN_DEATH].end) // OnDeathAnimComplete -> Destroy
            n = emit_clip(FEN_COIN_DEATH, c.t, COIN_X[i], COIN_Y[i], 1.2f * c.sx, 1.2f * c.sy, 0.0f, false, out, n, cap);
    }
    for (const Propeller &p : PROPELLERS)
        n = emit_clip(FEN_PLATFORM_PROPELLER, t_scene, fv.mover_x[p.mover] + p.dx,
                      fv.mover_y[p.mover] + fv.mover_sag[p.mover] + p.dy, p.sx, 1.0f, 0.0f, false, out, n, cap);
    for (uint32_t i = 0; i < v.count; ++i)
    {
        ForestEnemySprite it = v.items[i];
        if (has_prev)
        {
            for (uint32_t j = 0; j < pv.count; ++j)
            {
                if (pv.items[j].id == it.id && pv.items[j].kind == it.kind)
                {
                    it.x = render_lerp_pos(pv.items[j].x, it.x, g_render_alpha);
                    it.y = render_lerp_pos(pv.items[j].y, it.y, g_render_alpha);
                    it.rot = render_lerp_pos(pv.items[j].rot, it.rot, g_render_alpha, 45.0f);
                    break;
                }
            }
        }
        const ForestObjFx &o = g_forest_obj[forest_obj_index(it.id)];
        float t, sx;
        const int clip = clip_of(it, o, &t, &sx);
        if (clip >= 0)
            n = emit_clip(clip, t, it.x, it.y, sx, it.sy, it.rot, o.seen && o.flash_on, out, n, cap);
    }
    for (const ForestFx &f : g_forest_fx)
        if (f.on)
            n = emit_clip(f.clip, f.t, f.x, f.y, f.sx, f.sy, f.rot, false, out, n, cap);
    return n;
}

void sort_forest_draws(ForestEnDraw *out, int n)
{
    // orden de dibujo de Unity: capa y luego orden dentro de la capa (insercion estable)
    for (int i = 1; i < n; ++i)
    {
        const ForestEnDraw d = out[i];
        int j = i - 1;
        while (j >= 0 && (out[j].layer > d.layer || (out[j].layer == d.layer && out[j].order > d.order)))
        {
            out[j + 1] = out[j];
            --j;
        }
        out[j + 1] = d;
    }
}

void draw_forest_enemy(SDL_Renderer *r, const Assets &a, const ForestEnDraw &d)
{
#ifdef __PSP__
    const ForestSprite &s = forest_en_nat_sprite(d.spr);
#else
    const ForestSprite &s = FOREST_EN_SPRITES[d.spr];
#endif
    SDL_Texture *tex = a.forest_en[s.page].tex;
    if (!tex)
        return;
    const float z = g_cam_zoom, asx = std::fabs(d.sx), asy = std::fabs(d.sy);
    const float dw = s.w * asx * z, dh = s.h * asy * z;
    float pvx = -s.ox * asx * z, pvy = s.oy * asy * z; // pivote dentro del rectangulo destino
    int flip = SDL_FLIP_NONE;
    if (d.sx < 0.0f)
    {
        pvx = dw - pvx;
        flip |= SDL_FLIP_HORIZONTAL;
    }
    if (d.sy < 0.0f)
    {
        pvy = dh - pvy;
        flip |= SDL_FLIP_VERTICAL;
    }
    const SDL_FRect dst = {to_screen_fx(d.wx) - pvx, to_screen_fy(d.wy) - pvy, dw, dh};
    const float m = dw > dh ? dw : dh;
    if (dst.x > 1280.0f + m || dst.y > 720.0f + m || dst.x + dw < -m || dst.y + dh < -m)
        return;
    const SDL_Rect src = {s.x, s.y, s.w, s.h};
    const SDL_FPoint pivot = {pvx, pvy};
    SDL_RenderCopyExF(r, tex, &src, &dst, -d.rot, &pivot, (SDL_RendererFlip)flip);
    if (d.flash)
    {
        // HitFlash: el material suma damageColor (0.603, 0.957, 1) al sprite mientras dura el destello
        SDL_BlendMode prev_blend = SDL_BLENDMODE_BLEND;
        SDL_GetTextureBlendMode(tex, &prev_blend);
        SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_ADD);
        SDL_SetTextureColorMod(tex, 154, 244, 255);
        SDL_RenderCopyExF(r, tex, &src, &dst, -d.rot, &pivot, (SDL_RendererFlip)flip);
        SDL_SetTextureColorMod(tex, 255, 255, 255);
        SDL_SetTextureBlendMode(tex, prev_blend);
    }
}
