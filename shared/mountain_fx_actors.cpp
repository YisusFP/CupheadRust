// Efectos que salen de los enemigos y las plataformas de Rugged Ridge (parte de mountain_fx.cpp): HitFlash, explosiones
// de AbstractPlatformingLevelEnemy.Explode, salpicaduras de barro, fogonazo y humo de los dragones, cuerda de los mineros,
// viento del leon, saliva y derrumbe del muro y trozos de las plataformas que rompe el ciclope.
#include "mountain_fx.h"
#include "mountain_art.h"
#include "mountain_sfx_table.h"
#include "tree_enemy_fx_parts.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iterator>

using namespace mountain_art;
using tree_fx::DT;
using tree_fx::frand;
using tree_fx::rsign;

static_assert(SmallBang_C == SmallBang_A + 2 && SmallStars_B == SmallStars_A + 1 && BigBang_C == BigBang_A + 2 &&
                  BigStars_B == BigStars_A + 1 && Break_C == Break_A + 2 && BreakFast_C == BreakFast_A + 2 &&
                  Muzzle_B == Muzzle_A + 1 && SplashSmall_SplashA == SplashSmall_SplashB + 1,
              "mountain_fx_actors.cpp cuenta con este orden de clips");

namespace
{
const float PAD = tree_fx::DEATH_PAD;
// Estados del core (levels/mountain/enemies): barro, dragones y muro.
const uint8_t MUD_OUTRO = 2, DRAGON_SHOOT = 1, WALL_DEAD = 3, FACE_ATTACK = 2;

uint32_t bit(int row) { return 1u << row; }
bool crossed(float at, float was, float now) { return was < at && now >= at; }

MountainFx *spawn(int clip, float x, float y, float rot = 0, float sx = 1, float sy = 1)
{
    for (MountainFx &f : g_mountain_fx.fx)
        if (!f.on)
        {
            f = {true, false, (uint16_t)clip, x, y, 0, rot, sx, sy, 0, 0, 0};
            return &f;
        }
    return nullptr;
}

// Effect.Create con randomRotation, randomMirrorX y randomMirrorY.
void spawn_tumbled(int clip, float x, float y) { spawn(clip, x, y, frand(0.0f, 360.0f), rsign(), rsign()); }

// PlatformingLevelGenericExplosion: `chance` de rayo, de estrellas y de las dos cosas.
void explode(bool big, float x, float y)
{
    const float chance = big ? 0.25f : 0.3f, n = frand(0.0f, 1.0f);
    if (n < chance || (n > 2 * chance && n < 3 * chance))
        spawn_tumbled(big ? BigZap_A : SmallZap_A, x, y);
    if (n > chance && n < 3 * chance)
        spawn_tumbled((big ? BigStars_A : SmallStars_A) + std::rand() % 2, x, y);
    spawn_tumbled((big ? BigBang_A : SmallBang_A) + std::rand() % 3, x, y);
}

bool on_camera(const MountainView &v, float x, float y, float pad_x, float pad_y)
{
    return std::fabs(x - v.cam_x) < tree_fx::HALF_W + pad_x && std::fabs(y - v.cam_y) < tree_fx::ORTHO + pad_y;
}

void step_wind(MountainClip &w, bool on)
{
    w.t += DT;
    const float over = w.clip < 0 ? -1.0f : w.t - clips[w.clip].len;
    if (w.clip < 0 && on)
        w.play(FanWind_WindIntro);
    else if (w.clip == FanWind_WindIntro && over >= 0)
        w.play(FanWind_Windloop, over);
    else if (w.clip == FanWind_Windloop && !on)
        w.play(FanWind_WindOutro);
    else if (w.clip == FanWind_WindOutro && over >= 0)
        w.clip = -1;
}

// Cada satiro, hombre de barro, etc. que deja de existir a la vista: murio.
void vanish(int kind, const TreeObjFx &o, const MountainView &v, uint32_t core_sfx)
{
    if (!on_camera(v, o.x, o.y, PAD, PAD))
        return;
    if (kind == MOUNTAIN_MINER)
        explode(true, o.cx, o.cy);
    else if (kind == MOUNTAIN_DRAGON ||
             (kind == MOUNTAIN_SATYR && (core_sfx & bit(MOUNTAIN_SFX_IMP_DEATH)) && on_camera(v, o.x, o.y, PAD * 0.5f, PAD * 0.5f)))
        explode(false, o.cx, o.cy);
    else if (kind == MOUNTAIN_MUDMAN && (o.anim & 15) != MUD_OUTRO)
    {
        // explodeSpawns de Mudman_Small y Mudman_Large, y otro en el centro (explosionPrefabs)
        static const float SMALL[2][2] = {{-19.0f, 123.0f}, {28.0f, 65.0f}};
        static const float LARGE[4][2] = {{-42.2f, 211.1f}, {-65.0f, 134.7f}, {18.4f, 62.2f}, {69.0f, 150.5f}};
        const bool big = o.anim & MOUNTAIN_BIT;
        const int first = big ? SplashLarge_SplashB : SplashSmall_SplashB, n = big ? 4 : 2;
        for (int i = 0; i < n; ++i)
        {
            const float *p = big ? LARGE[i] : SMALL[i];
            spawn(first + std::rand() % 2, o.x + p[0] * o.sx, o.y + p[1]);
        }
        spawn(first + std::rand() % 2, o.cx, o.cy);
        explode(big, o.cx, o.cy);
    }
}

void step_wall(const ForestEnemySprite &it, int i)
{
    MountainFxState &o = g_mountain_fx;
    if (it.anim < WALL_DEAD)
    {
        o.dead_t[i] = o.blast[i] = 0.0f;
        return;
    }
    o.dead_t[i] += DT;
    if ((o.blast[i] -= DT) > 0.0f)
        return;
    o.blast[i] = frand(0.2f, 0.4f); // create_explosions_cr: EffectRadius.CreateInRadius
    const float a = frand(0.0f, 6.2831853f), r = 211.34f * frand(0.0f, 1.0f);
    explode(false, it.x + std::cos(a) * r, it.y - 109.24f + std::sin(a) * r);
}

void step_rope(MountainClip &c, const ForestEnemySprite &it, const TreeObjFx &o, bool fresh)
{
    if (fresh)
        c.clip = -1;
    c.t += DT;
    const bool loose = it.anim >= 3 || (!fresh && it.y > o.y + 0.5f); // pull_up_rope_cr
    if (loose ? c.clip != Rope_Pull : it.anim != 0 && c.clip != Rope_Jump)
        c.play(loose ? Rope_Pull : Rope_Jump);
}

void step_actor(const ForestEnemySprite &it, const TreeObjFx &o, bool fresh, uint32_t &sfx)
{
    MountainFxState &fx = g_mountain_fx;
    const int i = it.id & 255, slot = mountain_slot(it.id);
    // la ranura de un proyectil se reusa: un salto de posicion es otro
    const bool born = fresh || std::fabs(it.x - o.x) + std::fabs(it.y - o.y) > 250.0f;
    fx.life[slot] = born ? 0.0f : fx.life[slot] + DT;
    switch (it.kind)
    {
    case MOUNTAIN_ROPE: step_rope(fx.rope[i], it, o, fresh); break;
    case MOUNTAIN_MUDMAN:
        if (fresh && (it.anim & MOUNTAIN_BIT) && (sfx & bit(MOUNTAIN_SFX_MUD_SPAWN)))
            sfx = (sfx & ~bit(MOUNTAIN_SFX_MUD_SPAWN)) | bit(MOUNTAIN_SFX_MUD_BIG_SPAWN);
        break;
    case MOUNTAIN_DRAGON:
    {
        // SpawnShootEffect: Pirate_Gun_Muzzle en SpitRoot
        const bool side = it.anim & MOUNTAIN_BIT;
        const float at = side ? 10.0f / 24.0f : 0.75f, was = (o.anim & 15) == DRAGON_SHOOT ? o.t : 0.0f;
        if ((it.anim & 15) == DRAGON_SHOOT && crossed(at, was, it.t))
        {
            const float rot = side ? 144.0f : 90.0f;
            spawn(Muzzle_A + std::rand() % 2, it.x + (side ? 75.0f : 17.5f) * it.sx, it.y + (side ? -54.0f : 0.0f),
                  it.sx < 0 ? rot - 180.0f : rot);
        }
        break;
    }
    case MOUNTAIN_FIRE:
        if (born)
            fx.smoke[i] = frand(0.08f, 0.13f);
        else if ((fx.smoke[i] -= DT) <= 0.0f)
        {
            const float a = frand(0.0f, 6.2831853f), r = 25.0f * std::sqrt(frand(0.0f, 1.0f)), b = it.rot * 0.017453292f;
            fx.smoke[i] = frand(0.08f, 0.13f);
            spawn(FireTrail_PuffA, it.x - 23.75f * std::cos(b) + r * std::cos(a), it.y - 23.75f * std::sin(b) + r * std::sin(a));
        }
        break;
    case MOUNTAIN_FAN: step_wind(fx.wind[i % MOUNTAIN_FANS], it.anim & MOUNTAIN_BIT); break;
    case MOUNTAIN_WALL: step_wall(it, i % MOUNTAIN_WALLS); break;
    case MOUNTAIN_WALL_HEAD:
        if (fresh)
            fx.spits[i % MOUNTAIN_WALLS] = 0;
        if (it.anim == FACE_ATTACK && crossed(0.5f, o.anim == FACE_ATTACK ? o.t : 0.0f, it.t))
            spawn(SpitBase + (fx.spits[i % MOUNTAIN_WALLS]++ % 3 == 2), it.x - 156.0f, it.y - 147.0f);
        break;
    default: break;
    }
}

void step_actors(const MountainEnemyView &en, const MountainView &v, uint32_t &sfx)
{
    static bool present[MOUNTAIN_KINDS * MOUNTAIN_SLOTS];
    std::fill(std::begin(present), std::end(present), false);
    g_mountain_fx.flamer = false;
    for (uint32_t i = 0; i < en.count; ++i)
    {
        const ForestEnemySprite &it = en.items[i];
        if ((it.id & 255) >= MOUNTAIN_SLOTS)
            continue;
        const int slot = mountain_slot(it.id);
        TreeObjFx &o = g_mountain_fx.actor[slot];
        const bool fresh = !o.seen;
        if (fresh)
        {
            o = {};
            o.seen = true;
            o.hp = it.hp;
            o.anim = it.anim;
        }
        present[slot] = true;
        tree_fx::step_flash(o, it.hp);
        step_actor(it, o, fresh, sfx);
        g_mountain_fx.flamer |= it.kind == MOUNTAIN_FLAMER && it.anim > 0 && on_camera(v, it.x, it.y, 150.0f, 400.0f);
        o.hp = it.hp;
        o.x = it.x;
        o.y = it.y;
        o.cx = it.cx;
        o.cy = it.cy;
        o.sx = it.sx;
        o.anim = it.anim;
        o.t = it.t;
    }
    for (int i = 0; i < MOUNTAIN_KINDS * MOUNTAIN_SLOTS; ++i)
    {
        TreeObjFx &o = g_mountain_fx.actor[i];
        if (!o.seen || present[i])
            continue;
        o.seen = false;
        vanish(i / MOUNTAIN_SLOTS, o, v, en.sfx);
    }
}

// MountainLevelGiantPlatform.OnCollisionEnemy: el ciclope la revienta en trozos.
void step_platforms(const MountainView &v)
{
    if (!(v.giant_events[0] | v.giant_events[1]))
        return;
    for (const Prop &p : props)
    {
        if (p.giant < 0 || !(v.giant_events[p.giant >> 5] >> (p.giant & 31) & 1))
            continue;
        const float x = p.x + (p.mover >= 0 ? v.mover_x[p.mover] : 0.0f), y = p.y + (p.mover >= 0 ? v.mover_y[p.mover] : 0.0f);
        for (const Shards &s : shards)
        {
            if (s.platform != p.clip)
                continue;
            for (int i = 0; i < s.count; ++i)
                if (MountainFx *f = spawn(s.piece[i], x, y))
                {
                    f->part = true;
                    f->vx = frand(-500.0f, 1000.0f);
                    f->vy = frand(700.0f, 1500.0f);
                }
        }
        spawn_tumbled((p.clip >= SmallABase ? BreakFast_A : Break_A) + std::rand() % 3, x, y);
    }
}

void step_effects()
{
    for (MountainFx &f : g_mountain_fx.fx)
    {
        if (!f.on)
            continue;
        f.t += DT;
        if (!f.part)
        {
            f.on = f.t < clips[f.clip].end;
            continue;
        }
        f.x += f.vx * DT;
        f.y += (f.vy + f.fall) * DT;
        f.fall -= 75.0f; // SpriteDeathParts.GRAVITY, una vez por cuadro
        f.on = f.y > -460.0f;
    }
}
} // namespace

void mountain_fx_actors(const MountainEnemyView &en, const MountainView &v, uint32_t &sfx)
{
    step_effects();
    step_actors(en, v, sfx);
    step_platforms(v);
}
