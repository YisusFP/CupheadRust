// Enemigos de Treetop Trouble. La logica vive en core/src/levels/tree (tree_enemy_view: tipo, estado del Animator,
// tiempo en el clip, transform y vida); aqui se traduce a los clips de tree_enemy_atlas.h (tools/pack_tree_enemies.py).
// El estado solo visual (destello, mosquitos, efectos, mariposas, monedas recogidas) lo lleva tree_enemy_fx.cpp.
// Tambien van aqui las monedas (LevelCoin) y las helices de las plataformas moviles.
#include "render.h"
#include "tree_enemy_atlas.h"
#include "tree_enemy_fx.h"
#include <cmath>

namespace
{
// LevelCoin de scene_level_platforming_1_2F (mismo orden que COINS de core/src/levels/tree/scene_gen.rs).
const float COIN_X[TREE_COINS] = {5089.553f, 10790.253f, 11302.553f, 11844.553f, 16433.553f};
const float COIN_Y[TREE_COINS] = {870.724f, 1716.024f, 3893.724f, 5969.724f, 5688.724f};

// Propeller_Normal / Propeller_Small bajo Sprite de cada lv1-2_mg_floating-platform: mover (orden de MOVERS),
// posicion respecto al origen del mover y escala x.
struct Propeller
{
    int mover;
    float dx, dy, sx;
};
const Propeller PROPELLERS[18] = {
    {0, 0.0f, -46.0f, 1.0f},          {1, 0.0f, -46.0f, 1.0f},          {2, -0.3999f, -43.9f, 1.0f},
    {3, -0.3999f, -43.9f, 1.0f},      {4, -0.3999f, -43.9f, 1.0f},      {5, 0.0f, -46.0f, 1.0f},
    {6, -2.0f, -49.0f, 0.6249842f},   {7, -0.3999f, -43.9f, 1.0f},      {8, 0.0f, -46.0f, 1.0f},
    {9, -2.0f, -49.0f, 0.6249842f},   {10, -2.0f, -49.0f, 0.6249842f},  {11, 0.0f, -46.0f, 1.0f},
    {12, -2.0f, -49.0f, 0.6249842f},  {13, -0.3999f, -43.9f, 1.0f},     {14, -0.3999f, -43.9f, 1.0f},
    {15, 0.0f, -46.0f, 1.0f},         {16, 0.0f, -46.0f, 1.0f},         {17, 0.0f, -46.0f, 1.0f},
};

const int LOG_BASE[6] = {TEN_LOG_A_BASE, TEN_LOG_B_BASE, TEN_LOG_C_BASE, TEN_LOG_D_BASE, TEN_LOG_E_BASE, TEN_LOG_F_BASE};

// Mosquito: clips de Idle / Trans / Struggle de cada tipo (AA..CC) y Death por la primera letra.
struct MosqClips
{
    int idle, trans, struggle;
};
const MosqClips MOSQ[9] = {
    {TEN_MOSQUITO_AA_IDLE, TEN_MOSQUITO_AA_TRANS, TEN_MOSQUITO_AA_STRUGGLE},
    {TEN_MOSQUITO_AB_IDLE, TEN_MOSQUITO_AB_TRANS, TEN_MOSQUITO_AB_STRUGGLE},
    {TEN_MOSQUITO_AC_IDLE, TEN_MOSQUITO_AC_TRANS, TEN_MOSQUITO_AC_STRUGGLE},
    {TEN_MOSQUITO_BA_IDLE, TEN_MOSQUITO_BA_TRANS, TEN_MOSQUITO_BA_STRUGGLE},
    {TEN_MOSQUITO_BB_IDLE, TEN_MOSQUITO_BB_TRANS, TEN_MOSQUITO_BB_STRUGGLE},
    {TEN_MOSQUITO_BC_IDLE, TEN_MOSQUITO_BC_TRANS, TEN_MOSQUITO_BC_STRUGGLE},
    {TEN_MOSQUITO_CA_IDLE, TEN_MOSQUITO_CA_TRANS, TEN_MOSQUITO_CA_STRUGGLE},
    {TEN_MOSQUITO_CB_IDLE, TEN_MOSQUITO_CB_TRANS, TEN_MOSQUITO_CB_STRUGGLE},
    {TEN_MOSQUITO_CC_IDLE, TEN_MOSQUITO_CC_TRANS, TEN_MOSQUITO_CC_STRUGGLE},
};
const int MOSQ_DEATH[3] = {TEN_MOSQUITO_A_DEATH, TEN_MOSQUITO_B_DEATH, TEN_MOSQUITO_C_DEATH};

int mosquito_clip(const ForestEnemySprite &it, const TreeObjFx &o, float *t)
{
    const int ty = (it.anim & 15) < 9 ? (it.anim & 15) : 0;
    *t = o.t;
    switch (o.vis)
    {
    case MQV_DEATH: return MOSQ_DEATH[ty / 3];
    case MQV_TRANS_IN:
    case MQV_TRANS_OUT: return MOSQ[ty].trans;
    case MQV_STRUGGLE: return MOSQ[ty].struggle;
    case MQV_PICK: *t = 0.0f; return MOSQ[ty].idle; // sprite de la escena: primer cuadro del Idle de su tipo
    default: return MOSQ[ty].idle;
    }
}

int clip_of(const ForestEnemySprite &it, const TreeObjFx &o, float *t, float *sx, float *sy, int *sel)
{
    *t = it.t;
    *sx = it.sx;
    *sy = it.sy;
    *sel = 0;
    switch (it.kind)
    {
    case TREE_EK_WOODPECKER: return TEN_WOODPECKER_BASE + (it.anim & 7);
    case TREE_EK_BEETLE: return TEN_BEETLE_BASE + it.anim;
    case TREE_EK_LOG: return LOG_BASE[(it.anim >> 4) % 6] + (it.anim & 15);
    case TREE_EK_LOG_SHOT:
        *sx *= TEN_LOG_SHOT_SX;
        *sy *= TEN_LOG_SHOT_SY;
        return (it.anim & 1) ? TEN_LOG_SHOT_ANIM_PLATFORMING_LOG_PROJECTILE_PINK : TEN_LOG_SHOT_ANIM_PLATFORMING_LOG_PROJECTILE;
    case TREE_EK_LADYBUG:
    {
        // Setup: GroundFast -> Fast_Ground, GroundSlow -> Slow_Ground, BounceFast -> Fast_Bounce,
        // BounceSlow -> Slow_Bounce, BouncePink -> Pink_Slow_Ground (orden de estados de Lady_Bug.controller)
        static const int STATE[5] = {0, 2, 1, 3, 4};
        *t = o.t;
        return TEN_LADYBUG_BASE + STATE[(it.anim & 15) % 5];
    }
    case TREE_EK_MOSQUITO:
        *sx *= TEN_MOSQUITO_SX;
        *sy *= TEN_MOSQUITO_SY;
        return mosquito_clip(it, o, t);
    case TREE_EK_DRAGONFLY:
        *sx *= TEN_DRAGONFLY_SX;
        *sy *= TEN_DRAGONFLY_SY;
        return TEN_DRAGONFLY_BASE + it.anim;
    case TREE_EK_DF_SHOT:
        *sx *= TEN_DF_SHOT_SX;
        *sy *= TEN_DF_SHOT_SY;
        return TEN_DF_SHOT_BASE;
    case TREE_EK_BUTTERFLY:
    {
        // SelectColor: 1 Purple, 2 Yellow, 3 Pink (4: ninguno); Animator P1..P4 con el reloj del Counter
        static const int P[5] = {TEN_BUTTERFLY_P1, TEN_BUTTERFLY_P1, TEN_BUTTERFLY_P2, TEN_BUTTERFLY_P3, TEN_BUTTERFLY_P4};
        *t = o.t;
        *sel = it.anim & 15;
        return P[o.var >= 1 && o.var <= 4 ? o.var : 1];
    }
    default: return -1;
    }
}

#ifdef CUPHEAD_PSP_OPT
// Bounds include every key, child and pivot, including the safety margin
// from draw_tree_enemy. Compute once before the first frame of the level.
float clipRadius[TEN_CLIP_COUNT];
bool haveBounds;
#endif
int emit_clip(int clip, float t, float wt, float x, float y, float sx, float sy, float rot, bool flash, int sel, int order_over,
              ForestEnDraw *out, int n, int cap)
{
    if (clip < 0 || clip >= TEN_CLIP_COUNT)
        return n;
    const TreeEnClip &c = TREE_EN_CLIPS[clip];
#ifdef CUPHEAD_PSP_OPT
    if (haveBounds) {
        const float ax = std::fabs(sx), ay = std::fabs(sy);
        const float pad = clipRadius[clip] * (ax > ay ? ax : ay) * g_cam_zoom + 2.f;
        if (std::fabs(x - g_cam_x) * g_cam_zoom > 640.f + pad ||
            std::fabs(y - g_cam_y) * g_cam_zoom > 360.f + pad)
            return n;
    }
#endif
    const float rr = rot * 0.017453292f;
    const float cs = rot == 0.f ? 1.f : std::cos(rr), sn = rot == 0.f ? 0.f : std::sin(rr);
    for (int k = 0; k < c.ntracks && n < cap; ++k)
    {
        const TreeEnTrack &tr = TREE_EN_TRACKS[c.track0 + k];
        if (tr.sel && tr.sel != sel)
            continue;
        // tiempo de la pista: Animator hijo (len > 0) en bucle con el reloj de la escena; si no, el del clip
        float tt;
        if (tr.len > 0.0f)
            tt = std::fmod(std::fmax(wt, 0.0f), tr.len);
        else if (c.loop && c.len > 0.0f)
            tt = std::fmod(std::fmax(t, 0.0f), c.len);
        else
            tt = std::fmin(t, c.len);
        const TreeEnKey *key = nullptr;
        for (int i = 0; i < tr.nkeys; ++i)
            if (TREE_EN_KEYS[tr.key0 + i].t <= tt + 1e-4f)
                key = &TREE_EN_KEYS[tr.key0 + i];
        if (!key || key->spr < 0)
            continue;
        // padre del SpriteRenderer (px, py, escala psx/psy) + posicion local, con la escala y el giro de la raiz
        const float lx = (tr.px + key->dx * tr.psx) * sx, ly = (tr.py + key->dy * tr.psy) * sy;
        ForestEnDraw &d = out[n++];
        d.order = order_over != 0x7fff ? (int16_t)order_over : tr.order;
        d.layer = tr.layer;
        d.flash = (uint8_t)flash;
        d.ray = -1;
        d.spr = (uint16_t)key->spr;
        d.wx = x + cs * lx - sn * ly;
        d.wy = y + sn * lx + cs * ly;
        d.sx = sx * tr.sx;
        d.sy = sy * tr.sy;
        d.rot = rot + (sx * sy < 0.0f ? -tr.rot : tr.rot);
    }
    return n;
}
} // namespace

#ifdef CUPHEAD_PSP_OPT
void prepare_tree_bounds()
{
    if (haveBounds) return;
    for (int i=0; i<TEN_CLIP_COUNT; ++i) {
        const auto &c = TREE_EN_CLIPS[i];
        for (int j=0; j<c.ntracks; ++j) {
            const auto &tr = TREE_EN_TRACKS[c.track0+j];
            for (int k=0; k<tr.nkeys; ++k) {
                const auto &key = TREE_EN_KEYS[tr.key0+k];
                if (key.spr < 0) continue;
#ifdef __PSP__
                const auto &s = tree_en_nat_sprite(key.spr);
#else
                const auto &s = TREE_EN_SPRITES[key.spr];
#endif
                const float offset = std::fabs(tr.px+key.dx*tr.psx) + std::fabs(tr.py+key.dy*tr.psy);
                const float w = std::fabs(tr.sx), h = std::fabs(tr.sy);
                const float rx = (std::fabs(s.ox)+s.w)*w;
                const float ry = (std::fabs(s.oy)+s.h)*h;
                const float radius = offset + (rx>ry ? rx : ry) + std::fmax(s.w*w,s.h*h);
                if (radius > clipRadius[i]) clipRadius[i] = radius;
            }
        }
    }
    haveBounds = true;
}
#endif

int tree_enemy_draws(const GameState &state, ForestEnDraw *out, int cap)
{
    static TreeEnemyView pv;
    TreeView tv, ptv;
#ifdef CUPHEAD_PSP_OPT
    extern TreeEnemyView liveTreeEnemies;
    extern const GameState* liveTreeOwner;
    auto& v=liveTreeEnemies;
    if ((liveTreeOwner!=&state && !tree_enemy_view(&state, &v)) || !tree_view(&state, &tv))
#else
    static TreeEnemyView v;
    if (!tree_enemy_view(&state, &v) || !tree_view(&state, &tv))
#endif
        return 0;
    const bool has_prev = g_prev_game_state && g_render_alpha < 0.999f && g_prev_game_state->level_id == state.level_id
                          && tree_enemy_view(g_prev_game_state, &pv) && tree_view(g_prev_game_state, &ptv);
    if (has_prev)
    {
        for (int i = 0; i < TREE_MOVERS; ++i)
        {
            tv.mover_x[i] = render_lerp_pos(ptv.mover_x[i], tv.mover_x[i], g_render_alpha);
            tv.mover_y[i] = render_lerp_pos(ptv.mover_y[i], tv.mover_y[i], g_render_alpha);
            tv.mover_sag[i] = render_lerp_pos(ptv.mover_sag[i], tv.mover_sag[i], g_render_alpha, 40.0f);
        }
    }
    int n = 0;
    // Animator de monedas y helices: arrancan con la escena, todos en fase
    const float t_scene = state.world_time;
    for (int i = 0; i < TREE_COINS && i < tv.coin_count; ++i)
    {
        const TreeCoinFx &c = g_tree_coin[i];
        if (!(tv.coins & (1u << i)))
            n = emit_clip(TEN_COIN_IDLE, t_scene, t_scene, COIN_X[i], COIN_Y[i], 1.0f, 1.0f, 0.0f, false, 0, 0x7fff, out, n, cap);
        else if (c.dying && c.t < TREE_EN_CLIPS[TEN_COIN_DEATH].end) // OnDeathAnimComplete -> Destroy
            n = emit_clip(TEN_COIN_DEATH, c.t, t_scene, COIN_X[i], COIN_Y[i], 1.2f * c.sx, 1.2f * c.sy, 0.0f, false, 0, 0x7fff, out,
                          n, cap);
    }
    for (const Propeller &p : PROPELLERS)
        n = emit_clip(TEN_PROPELLER, t_scene, t_scene, tv.mover_x[p.mover] + p.dx, tv.mover_y[p.mover] + tv.mover_sag[p.mover] + p.dy,
                      p.sx, 1.0f, 0.0f, false, 0, 0x7fff, out, n, cap);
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
        const TreeObjFx &o = g_tree_obj[tree_obj_index(it.id)];
        float t, sx, sy;
        int sel;
        const int clip = clip_of(it, o, &t, &sx, &sy, &sel);
        // TreePlatformingLevelLogHandler.SetupLogs: sortingOrder = indice del tronco (de abajo arriba)
        const int order = it.kind == TREE_EK_LOG ? (it.id & 7) : 0x7fff;
        n = emit_clip(clip, t, t_scene, it.x, it.y, sx, sy, it.rot, o.seen && o.flash_on, sel, it.kind == TREE_EK_LOG ? order : 0x7fff,
                      out, n, cap);
        if (it.kind == TREE_EK_WOODPECKER && (it.anim & TREE_WP_ATTACKING))
            n = emit_clip(TEN_WOODPECKER_L1_FX, o.t, t_scene, it.x, it.y, sx, sy, it.rot, false, 0, 0x7fff, out, n, cap);
    }
    for (const TreeFx &f : g_tree_fx)
        if (f.on)
            n = emit_clip(f.clip, f.t, f.t, f.x, f.y, f.sx, f.sy, f.rot, false, 0, f.order, out, n, cap);
    return n;
}

void draw_tree_enemy(SDL_Renderer *r, const Assets &a, const ForestEnDraw &d)
{
#ifdef __PSP__
    const ForestSprite &s = tree_en_nat_sprite(d.spr);
#else
    const ForestSprite &s = TREE_EN_SPRITES[d.spr];
#endif
    SDL_Texture *tex = a.tree_en[s.page].tex;
    if (!tex)
        return;
    const float z = g_cam_zoom, asx = std::fabs(d.sx), asy = std::fabs(d.sy);
    const float dw = s.w * asx * z, dh = s.h * asy * z;
    float pvx = -s.ox * asx * z, pvy = s.oy * asy * z;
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
