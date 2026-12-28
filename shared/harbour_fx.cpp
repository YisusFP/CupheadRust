// Estado solo visual de Perilous Piers. La logica (y los estados de Animator que importan al juego) vive en
// core/src/levels/harbour; aqui va lo que en Unity no cambia nada:
// - HitFlash y las explosiones de AbstractPlatformingLevelEnemy.Explode, con el azar de cada prefab.
// - El giro de cada bala de percebe (HarbourPlatformingLevelBarnacleShot).
// - Capas Gems, Tentacles, Splash, Squish y Wince de Octopus.controller y Splash de Lobster.controller.
// - HarbourPlatformingLevelStarfishBubble, los Rock_Piece (SpriteDeathParts) y Octopus_Effect_Puff.
#include "harbour_fx.h"
#include "harbour_atlas.h"
#include "tree_enemy_fx_parts.h"
#include <cmath>
#include <cstdlib>

using namespace harbour_art;
using tree_fx::DT;
using tree_fx::frand;
using tree_fx::rsign;

HarbourFxState g_harbour_fx;

static_assert(RockPieceEBase == RockPieceABase + 4 && BubbleBlue_Pop == BubbleBlue_Bubbles + 1 &&
                  BubblePink_Pop == BubblePink_Bubbles + 1 && SmallBang_C == SmallBang_A + 2 && BigBang_C == BigBang_A + 2,
              "harbour_fx.cpp cuenta con este orden de clips");

namespace
{
// CAMERA_DEATH_PADDING: fuera de esto los enemigos mueren sin explosion.
const float DEATH_PAD = 100.0f;
// HarbourPlatformingLevelLobster.pop_down_cr: splashDepth.
const float SPLASH_Y = -1200.0f;
const float TAU = 6.2831853f;

float clip_len(const HarbourClip &c) { return clips[c.clip].len; }

HarbourFx *spawn(int clip, float x, float y, int variant = -1)
{
    for (HarbourFx &f : g_harbour_fx.fx)
        if (f.kind == HarbourFx::OFF)
        {
            f = {};
            f.kind = HarbourFx::EFFECT;
            f.clip = (uint16_t)clip;
            f.variant = (int8_t)variant;
            f.x = f.px = x;
            f.y = f.py = y;
            f.sx = f.sy = 1.0f;
            return &f;
        }
    return nullptr;
}

// Effect.Create con randomRotation, randomMirrorX y randomMirrorY.
void spawn_tumbled(int clip, float x, float y)
{
    if (HarbourFx *f = spawn(clip, x, y))
    {
        f->rot = frand(0.0f, 360.0f);
        f->sx = rsign();
        f->sy = rsign();
    }
}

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

void break_iceberg(float x, float y)
{
    explode(true, x, y);
    for (int i = 0; i < 5; ++i)
        if (HarbourFx *f = spawn(RockPieceABase + i, x, y))
        {
            f->kind = HarbourFx::DEBRIS;
            f->vx = frand(-1500.0f, 1500.0f);
            f->vy = frand(500.0f, 2000.0f);
        }
}

// spawn_bubbles_cr de la estrella (rosa si se puede parar).
void spawn_bubble(float x, float y, bool pink)
{
    if (HarbourFx *f = spawn(pink ? BubblePink_Bubbles : BubbleBlue_Bubbles, x, y, std::rand() % 4))
    {
        f->kind = HarbourFx::BUBBLE;
        f->vx = frand(0.4f, 0.9f) * 60.0f;
        f->vy = frand(50.0f, 100.0f);
        f->life = frand(4.0f, 7.0f);
        f->phase = frand(0.0f, TAU);
    }
}

bool on_camera(const HarbourView &v, float x, float y, float pad)
{
    return std::fabs(x - v.cam_x) < tree_fx::HALF_W + pad && std::fabs(y - v.cam_y) < tree_fx::ORTHO + pad;
}

void step_fx(HarbourFx &f)
{
    f.t += DT;
    f.px = f.x;
    f.py = f.y;
    if (f.kind == HarbourFx::DEBRIS)
    {
        // SpriteDeathParts.Step: GRAVITY -100 por cuadro, hasta -360 - bottomOffset (1500)
        f.x += f.vx * DT;
        f.y += (f.vy + f.fall) * DT;
        f.fall -= 100.0f;
        if (f.y < -1860.0f)
            f.kind = HarbourFx::OFF;
    }
    else if (f.kind == HarbourFx::BUBBLE)
    {
        f.phase += DT;
        f.x += std::sin(f.phase) * f.vx * DT;
        f.y += f.vy * DT;
        if (f.t >= f.life)
        {
            f.kind = HarbourFx::EFFECT;
            ++f.clip; // Pop
            f.t = 0.0f;
        }
    }
    else if (f.kind == HarbourFx::EFFECT && f.t >= clips[f.clip].end)
        f.kind = HarbourFx::OFF;
}

void step_lobster(const ForestEnemySprite &it, const TreeObjFx &before, bool fresh)
{
    HarbourClip &splash = g_harbour_fx.lobster_splash;
    const int state = LobsterBase + it.anim;
    // OnEmerge y Attack disparan a la vez la capa base y la de salpicaduras
    if (fresh || it.anim != before.anim)
    {
        if (state == Lobster_Emerge)
            splash.play(LobsterSplash_SplashEmerge);
        else if (state == Lobster_Attack)
            splash.play(LobsterSplash_SplashWarning);
    }
    else if (splash.clip >= 0 && (splash.t += DT) >= clip_len(splash))
        splash.clip = -1;
    if (!fresh && it.y <= SPLASH_Y && before.y > SPLASH_Y && it.y > SPLASH_Y - 200.0f)
        if (HarbourFx *f = spawn(MegasplashBase, it.x, SPLASH_Y))
            f->sx = rsign();
}

void step_tentacles(HarbourOctopusFx &o, bool ending, float dt)
{
    HarbourClip &c = o.tentacles;
    const float before = c.t;
    c.t += dt;
    if (c.clip == OctopusTentacles_TentaclesIdle)
    {
        // TentacleBackSwitch (0.75) y TentacleFrontSwitch (0.9583): cambian de sitio con el tentaculo bajo el agua
        if (before < 0.75f && c.t >= 0.75f)
            o.back += o.moved ? -100.0f : 100.0f;
        if (before < 0.9583333f && c.t >= 0.9583333f)
        {
            o.moved = !o.moved;
            o.front += o.moved ? -100.0f : 100.0f;
        }
    }
    if (c.t < clip_len(c))
        return;
    const float rest = c.t - clip_len(c);
    if (ending)
        c.clip = -1;
    else if (c.clip == OctopusTentacles_TentaclesIdle && o.struck)
    {
        o.struck = false;
        c.play(OctopusTentacles_TentaclesFast, rest);
    }
    else
        c.play(OctopusTentacles_TentaclesIdle, rest);
}

void step_wince(HarbourOctopusFx &o, bool hit, float dt)
{
    HarbourClip &c = o.wince;
    if (c.clip < 0)
    {
        if (o.struck)
            c.play(OctopusWince_IdleWince);
        else if (hit)
            c.play(OctopusWince_TuckWince);
        o.struck = false;
        return;
    }
    c.t += dt;
    if (c.t < clip_len(c))
        return;
    if (c.clip == OctopusWince_TuckWince)
        c.play(hit ? OctopusWince_TuckWince : OctopusWince_TuckWinceEnd);
    else
        c.clip = -1;
}

void step_octopus(const ForestEnemySprite &it, const HarbourView &v)
{
    HarbourOctopusFx &o = g_harbour_fx.octopus;
    const bool ending = it.anim & HARBOUR_OCTOPUS_END, on = v.ride & HARBOUR_RIDE_ON;
    // animator.speed vale para todas las capas
    const float dt = DT * (OctopusBase + (it.anim & 15) == Octopus_Idle ? v.ride_speed : 1.0f);
    o.struck |= (v.ride & HARBOUR_RIDE_STRUCK) != 0;

    // gem_shine_switch_cr
    o.shine.t += dt;
    if ((o.shine_wait -= DT) <= 0.0f)
    {
        static const int ORDER[8] = {OctopusGems_ShineA1, OctopusGems_ShineB1, OctopusGems_ShineB2, OctopusGems_ShineA2,
                                     OctopusGems_ShineB1, OctopusGems_ShineA1, OctopusGems_ShineB2, OctopusGems_ShineA2};
        o.shine.play(ORDER[o.shine_next]);
        o.shine_next = (o.shine_next + 1) % 8;
        o.shine_wait = frand(0.42f, 0.67f);
    }

    if (o.tentacles.clip >= 0)
        step_tentacles(o, ending, dt);
    else if ((it.anim & HARBOUR_OCTOPUS_RIDE) && o.splash.clip < 0)
    {
        o.tentacles.play(OctopusTentacles_TentaclesIdle);
        o.splash.play(OctopusSplash_Splash);
    }
    if (o.splash.clip >= 0 && (o.splash.t += dt) >= clip_len(o.splash))
    {
        if (ending)
            o.splash.clip = -1;
        else
            o.splash.t -= clip_len(o.splash);
    }

    HarbourClip &s = o.squish;
    s.t += dt;
    if (s.clip < 0 && on)
        s.play(OctopusSquish_SquishStart);
    else if (s.clip == OctopusSquish_SquishStart && s.t >= clip_len(s))
        s.play(OctopusSquish_Squish);
    else if (s.clip == OctopusSquish_Squish && !on)
        s.play(OctopusSquish_SquishEnd);
    else if (s.clip == OctopusSquish_SquishEnd && s.t >= clip_len(s))
        s.clip = -1;
    step_wince(o, it.anim & HARBOUR_OCTOPUS_HIT, dt);
}

void step_actor(const ForestEnemySprite &it, const HarbourView &v, TreeObjFx &o, bool fresh, uint32_t sfx)
{
    const int slot = it.id & (HARBOUR_SLOTS - 1);
    switch (it.kind)
    {
    case HARBOUR_CRAB:
        // "Pick" y "Turn" no tienen clip: se queda el dibujo anterior
        if (clips[CrabBase + it.anim].tracks)
            g_harbour_fx.held[slot] = {CrabBase + it.anim, it.t};
        break;
    case HARBOUR_STAR:
        if ((o.t -= DT) <= 0.0f)
        {
            o.t = 1.0f + DT;
            spawn_bubble(it.x, it.y, it.anim == 0);
        }
        break;
    case HARBOUR_LOBSTER:
        step_lobster(it, o, fresh);
        // LevelBossDeathExploder.GetRandomPoint: circulo de radio 100
        if (sfx & HARBOUR_SFX_LOBSTER_BLAST)
        {
            const float a = frand(0.0f, TAU), d = frand(0.0f, 100.0f);
            spawn_tumbled(BossBang_A, it.x + d * std::cos(a), it.y + d * std::sin(a));
        }
        break;
    case HARBOUR_OCTOPUS: step_octopus(it, v); break;
    case HARBOUR_SHOT:
        // Create sortea el parametro Speed de la capa Rotate; la ranura se reusa, asi que vale el reloj de la bala
        if (fresh || it.t < o.t)
            g_harbour_fx.spin[slot] = rsign() * frand(0.9f, 1.1f);
        o.t = it.t;
        break;
    case HARBOUR_OCTO_SHOT:
        if (fresh)
            spawn(OctopusPuffBase, it.x, it.y);
        break;
    default: break;
    }
}

// Un actor que ya no esta: murio en pantalla o salio de ella.
void lost(int kind, const TreeObjFx &o, const HarbourView &v)
{
    if (kind == HARBOUR_ICEBERG)
        break_iceberg(o.x, o.y);
    else if (!on_camera(v, o.x, o.y, DEATH_PAD))
        return;
    else if (kind == HARBOUR_STAR)
    {
        if (HarbourFx *f = spawn(StarPopBase, o.cx, o.cy))
            f->rot = frand(0.0f, 360.0f);
    }
    else if (kind == HARBOUR_BARNACLE || kind == HARBOUR_URCHIN || kind == HARBOUR_FISH || kind == HARBOUR_KRILL)
        explode(false, o.cx, o.cy);
    else if (kind == HARBOUR_CRAB)
        explode(true, o.cx, o.cy);
}

// LevelCoin.Collect.
void step_coins(const HarbourView &v)
{
    for (int i = 0; i < HARBOUR_COINS; ++i)
    {
        TreeCoinFx &c = g_harbour_fx.coin[i];
        if (v.coin_events & (1u << i))
            c = {true, 0.0f, rsign(), rsign()};
        else if (c.dying)
            c.t += DT;
    }
}
} // namespace

void harbour_fx_reset()
{
    g_harbour_fx = {};
}

void harbour_fx_tick(const GameState &state)
{
    static HarbourEnemyView en;
    HarbourView v;
    if (!harbour_view(&state, &v) || !harbour_enemy_view(&state, &en))
        return;
    // En el congelado del parry (Time.timeScale 0) tampoco corren los Animator
    if (v.clock == g_harbour_fx.clock)
    {
        for (HarbourFx &f : g_harbour_fx.fx)
        {
            f.px = f.x;
            f.py = f.y;
        }
        return;
    }
    g_harbour_fx.clock = v.clock;
    bool present[HARBOUR_KINDS * HARBOUR_SLOTS] = {};
    for (uint32_t i = 0; i < en.count; ++i)
    {
        const ForestEnemySprite &it = en.items[i];
        const int slot = harbour_slot(it.id);
        TreeObjFx &o = g_harbour_fx.actor[slot];
        const bool fresh = !o.seen;
        if (fresh)
        {
            o = {};
            o.seen = true;
            o.hp = it.hp;
        }
        present[slot] = true;
        tree_fx::step_flash(o, it.hp);
        step_actor(it, v, o, fresh, en.sfx);
        o.hp = it.hp;
        o.x = it.x;
        o.y = it.y;
        o.cx = it.cx;
        o.cy = it.cy;
        o.anim = it.anim;
    }
    for (int i = 0; i < HARBOUR_KINDS * HARBOUR_SLOTS; ++i)
    {
        TreeObjFx &o = g_harbour_fx.actor[i];
        if (o.seen && !present[i])
        {
            lost(i / HARBOUR_SLOTS, o, v);
            o.seen = false;
        }
    }
    for (HarbourFx &f : g_harbour_fx.fx)
        if (f.kind != HarbourFx::OFF)
            step_fx(f);
    step_coins(v);
}
