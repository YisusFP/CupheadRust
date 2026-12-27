// Actores de Rugged Ridge: traduce mountain_enemy_view() (tipo, estado del Animator, tiempo y transform), las piezas de
// mountain_view() y el estado visual de mountain_fx.cpp a los sprites de mountain_atlas.h.
#include "mountain_fx.h"
#include "render_mountain.h"
#include <algorithm>
#include <cmath>

using namespace mountain_art;

namespace
{
// Media pantalla en unidades de mundo mas el margen de un sprite: lo de fuera no entra en la lista.
const float SIGHT = 640.0f / 0.811f + 450.0f;
const uint8_t LAYER_BACK = 0, LAYER_ENEMIES = 2, LAYER_MAP = 4;
// Lo que el dibujo de Steam va detras del reloj del ciclope, y lo que los clips en bucle llevan corrido desde que carga la
// escena (trazas _av).
const float CYCLOPS_LAG = 1.0f / 60.0f, BOIL_START = 2.5f / 60.0f;
// El decorado enmascarado del castillo va 50 por detras de su orden (BEHIND de pack_mountain_decor.py).
const int16_t BEHIND = 50;

struct List
{
    MountainDraw *out;
    int n = 0;

    void track(const Track &tr, float t, MountainDraw d)
    {
        const Key *key = nullptr;
        for (int i = 0; i < tr.count && keys[tr.first + i].t <= t + 1e-4f; ++i)
            key = &keys[tr.first + i];
        if (!key || key->spr < 0 || n >= MOUNTAIN_DRAWS)
            return;
        const float a = d.rot * 0.017453292f, c = std::cos(a), s = std::sin(a);
        const float lx = key->x * d.sx, ly = key->y * d.sy;
        d.x += c * lx - s * ly;
        d.y += s * lx + c * ly;
        d.sx *= tr.sx;
        d.sy *= tr.sy;
        d.spr = (uint16_t)key->spr;
        d.layer = tr.layer;
        d.order = int16_t(d.order + tr.order);
        out[n++] = d;
    }

    // `d` trae el transform de la raiz; su order se suma al de cada pista. only >= 0: una sola pista.
    void clip(int id, float t, const MountainDraw &d, int only = -1)
    {
        if (id < 0 || id >= CLIPS)
            return;
        const Clip &c = clips[id];
        t = c.loop && c.len > 0 ? std::fmod(t < 0.0f ? t + c.len : t, c.len) : std::fmin(std::fmax(t, 0.0f), c.len);
        for (int i = 0; i < c.tracks; ++i)
            if (only < 0 || only == i || c.tracks == 1)
                track(tracks[c.first + i], t, d);
    }
    void clip(const MountainClip &c, const MountainDraw &d) { clip(c.clip, c.t, d); }
};

MountainDraw at(float x, float y, float sx = 1, float sy = 1, float rot = 0, bool flash = false)
{
    MountainDraw d = {};
    d.x = x;
    d.y = y;
    d.sx = sx;
    d.sy = sy;
    d.rot = rot;
    d.flash = flash;
    d.alpha = 255;
    return d;
}

void miner(List &l, const ForestEnemySprite &it, const MountainDraw &d)
{
    static const uint16_t CLIP[8] = {Miner_RopeHold, Miner_JumpStart, Miner_JumpLoop, Miner_JumpEnd,
                                     Miner_Idle, Miner_Attack, Miner_Catch, Miner_Turn};
    const int look = it.anim & MOUNTAIN_LOOK_UP ? 2 : it.anim & MOUNTAIN_LOOK_DOWN ? 0 : 1; // pistas Down, Straight, Up
    l.clip(CLIP[it.anim & 7], it.t, d, look);
}

void satyr(List &l, const ForestEnemySprite &it, const MountainDraw &d)
{
    const int first = l.n;
    l.clip(SatyrBase + (it.anim & 15) % 6, it.t, d);
    for (int i = first; i < l.n; ++i) // change_layer_cr
    {
        l.out[i].layer = it.anim & MOUNTAIN_BIT ? LAYER_BACK : LAYER_ENEMIES;
        l.out[i].order = it.anim & MOUNTAIN_BIT ? -1 : 20;
    }
}

void mudman(List &l, const ForestEnemySprite &it, const MountainDraw &d)
{
    static const uint16_t CLIP[2][3] = {{MudSmall_Intro, MudSmall_Idle, MudSmall_Outro},
                                        {MudLarge_Intro, MudLarge_Walk, MudLarge_Outro}};
    l.clip(CLIP[it.anim & MOUNTAIN_BIT ? 1 : 0][(it.anim & 15) % 3], it.t, d);
}

void dragon(List &l, const ForestEnemySprite &it, const MountainDraw &d)
{
    const int st = (it.anim & 15) % 3;
    const bool side = it.anim & MOUNTAIN_BIT;
    l.clip((side ? DragonSideBase : DragonBase) + st, it.t, d);
    // ActivateTail: evento de Shoot, solo en el prefab de frente
    if (!side && (st == 2 || (st == 1 && it.t >= 26.0f / 24.0f)))
        l.clip(DragonTail_Tail, st == 2 ? it.t + 1.0f / 24.0f : it.t - 26.0f / 24.0f, d);
}

void fan(List &l, const ForestEnemySprite &it, const MountainDraw &d)
{
    static const uint16_t CLIP[5] = {Fan_Intro, Fan_Intro, Fan_Roar, Fan_RoarEnd, Fan_Death};
    const int st = (it.anim & 15) % 5;
    l.clip(CLIP[st], st ? it.t : 0.0f, d); // sin ruido se queda en el primer cuadro de Intro
    l.clip(g_mountain_fx.wind[it.id & 1], d);
}

// dying_cr: 1.67 s despues de Wall_Death se desvanece en 0.65 s.
uint8_t wall_alpha(int i)
{
    const float t = g_mountain_fx.dead_t[i & 1] - clips[Wall_WallDeath].len - 1.67f;
    return t <= 0.0f ? 255 : uint8_t(255.0f * std::fmax(0.0f, 1.0f - t / 0.65f));
}

void wall(List &l, const ForestEnemySprite &it, MountainDraw d)
{
    static const uint16_t CLIP[5] = {Wall_False, Wall_WallIntro, Wall_WallIdle, Wall_WallDeath, Wall_WallDeathBoil};
    d.alpha = wall_alpha(it.id);
    l.clip(CLIP[it.anim % 5], it.t, d);
}

void wall_head(List &l, const ForestEnemySprite &it, MountainDraw d)
{
    if (it.anim == 0)
        return;
    d.alpha = wall_alpha(it.id);
    // las pistas de Head cuelgan de la raiz del muro, a (8, -27)
    d.x -= 8.0f;
    d.y += 27.0f;
    const float dead = g_mountain_fx.dead_t[it.id & 1], len = clips[WallFace_FaceDeath].len;
    if (it.anim == 3)
        dead < len ? l.clip(WallFace_FaceDeath, dead, d) : l.clip(WallFace_FaceDeathLoop, dead - len, d);
    else
        l.clip(it.anim == 2 ? WallFace_FaceAttack : WallFace_FaceIdle, it.t, d);
    l.clip(WallShield_ShieldIdle, g_mountain_fx.clock, d);
}

void cyclops(List &l, const ForestEnemySprite &it, const MountainDraw &d)
{
    const int first = l.n;
    l.clip(it.anim ? Cyclops_Fall : Cyclops_Run, it.anim ? it.t : it.t - CYCLOPS_LAG, d);
    for (int i = first; i < l.n && it.anim; ++i) // fall_cr
        l.out[i].layer = LAYER_MAP;
}

void actor(List &l, const ForestEnemySprite &it, MountainDraw d)
{
    const float life = g_mountain_fx.life[mountain_slot(it.id)];
    switch (it.kind)
    {
    case MOUNTAIN_MINER: miner(l, it, d); break;
    case MOUNTAIN_ROPE: l.clip(g_mountain_fx.rope[it.id & 15], d); break;
    case MOUNTAIN_PICKAXE: l.clip(PickaxeBase, life, d); break;
    case MOUNTAIN_SATYR: satyr(l, it, d); break;
    case MOUNTAIN_SHADOW: l.clip(SatyrShadow_Idle, it.t, d); break;
    case MOUNTAIN_MUDMAN: mudman(l, it, d); break;
    case MOUNTAIN_DRAGON: dragon(l, it, d); break;
    case MOUNTAIN_FIRE:
        d.sy = d.sx; // BabyDragonProjectile a 1.25
        l.clip(FireBase + (it.anim & 1), life, d);
        break;
    case MOUNTAIN_FLAMER: l.clip(it.anim > 1 ? FlamerFlamer_FlameFace : FlamerBase + it.anim, it.t, d); break;
    case MOUNTAIN_FAN: fan(l, it, d); break;
    case MOUNTAIN_WALL: wall(l, it, d); break;
    case MOUNTAIN_WALL_HEAD: wall_head(l, it, d); break;
    case MOUNTAIN_OIL:
        l.clip(it.t < 0.0f ? (it.anim ? OilPinkBase : Oil_Boil) : (it.anim ? OilPink_Hit : Oil_Hit), it.t < 0.0f ? life : it.t, d);
        break;
    case MOUNTAIN_CYCLOPS: cyclops(l, it, d); break;
    default: break;
    }
}

// Helices y plataformas (las rotas no se dibujan) y los platos de las balanzas.
void pieces(List &l, const GameState &state, const MountainView &v)
{
    for (const Prop &p : props)
    {
        MountainDraw d = at(p.x + (p.mover >= 0 ? v.mover_x[p.mover] : 0.0f), p.y + (p.mover >= 0 ? v.mover_y[p.mover] : 0.0f), p.sx, p.sy);
        if (std::fabs(d.x - v.cam_x) > SIGHT || (p.giant >= 0 && (v.giant_gone[p.giant >> 5] >> (p.giant & 31) & 1)))
            continue;
        d.order = p.order;
        l.clip(p.clip, state.world_time + BOIL_START, d);
    }
    for (size_t i = 0; i < MOUNTAIN_SCALES * 2; ++i)
        if (std::fabs(v.mover_x[3 + i] - v.cam_x) < SIGHT)
            l.clip(g_mountain_fx.scale[i / 2][i & 1], at(v.mover_x[3 + i], v.mover_y[3 + i], i & 1 ? -1.0f : 1.0f));
}

void coins(List &l, const GameState &state, const MountainView &v)
{
    for (size_t i = 0; i < MOUNTAIN_COINS; ++i)
    {
        const TreeCoinFx &c = g_mountain_fx.coin[i];
        const float x = v.coin_x[i], y = v.coin_y[i];
        if (!(v.coins & (1u << i)))
            l.clip(Coin_animlevelcoinidle, state.world_time + BOIL_START, at(x, y));
        else if (c.dying && c.t < clips[Coin_animlevelcoindeath].end)
            l.clip(Coin_animlevelcoindeath, c.t, at(x, y, 1.2f * c.sx, 1.2f * c.sy));
    }
}

void peek(List &l, const GameState &state, const MountainView &v)
{
    MountainDraw d = at(peek_x + v.cam_x * peek_speed, peek_y + v.cam_y * peek_speed_y);
    if (std::fabs(d.x - v.cam_x) > SIGHT)
        return;
    d.inside = true;
    d.order = -BEHIND;
    l.clip(Peek_PeekIdle, state.world_time, d);
    l.clip(g_mountain_fx.pupil, d);
    l.clip(g_mountain_fx.lid, d);
}
} // namespace

int mountain_actor_draws(const GameState &state, const MountainView &v, MountainDraw *out)
{
    static MountainEnemyView en, was;
    List l{out};
    if (!mountain_enemy_view(&state, &en))
        return 0;
    was.count = 0;
    if (g_prev_game_state && g_render_alpha < 0.999f && g_prev_game_state->level_id == state.level_id)
        mountain_enemy_view(g_prev_game_state, &was);
    coins(l, state, v);
    pieces(l, state, v);
    peek(l, state, v);
    for (uint32_t i = 0; i < en.count; ++i)
    {
        ForestEnemySprite it = en.items[i];
        for (uint32_t j = 0; j < was.count; ++j)
            if (was.items[j].id == it.id)
            {
                it.x = render_lerp_pos(was.items[j].x, it.x, g_render_alpha);
                it.y = render_lerp_pos(was.items[j].y, it.y, g_render_alpha);
                break;
            }
        if (std::fabs(it.x - v.cam_x) > SIGHT || (it.id & 255) >= MOUNTAIN_SLOTS)
            continue;
        const TreeObjFx &o = g_mountain_fx.actor[mountain_slot(it.id)];
        actor(l, it, at(it.x, it.y, it.sx, it.sy, it.rot, o.seen && o.flash_on));
    }
    for (const MountainFx &f : g_mountain_fx.fx)
        if (f.on)
            l.clip(f.clip, f.t, at(f.x, f.y, f.sx, f.sy, f.rot));
    std::stable_sort(out, out + l.n, [](const MountainDraw &a, const MountainDraw &b) {
        return a.layer != b.layer ? a.layer < b.layer : a.order < b.order;
    });
    return l.n;
}
