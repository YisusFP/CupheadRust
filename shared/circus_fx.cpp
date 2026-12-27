// Estado solo visual y sonidos de Funfair Fever. La logica (y los estados de Animator que importan al juego) vive en
// core/src/levels/circus; aqui va lo que en Unity no cambia nada:
// - HitFlash y las explosiones de AbstractPlatformingLevelEnemy.Explode y LevelBossDeathExploder.
// - animator_lv2-1_trampoline (reposo, pestaneo, rebote y sueno) y su humo.
// - Color de cada bola, volteo del humo de la magia y chispa de los hot dogs.
// - Los AudioManager.Play que el core no marca: reposos, trampolin, moneda y bucles.
#include "circus_fx.h"
#include "circus_art.h"
#include "circus_sfx_table.h"
#include "tree_enemy_fx_parts.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iterator>

using namespace circus_art;
using tree_fx::DT;
using tree_fx::frand;
using tree_fx::rsign;

CircusFxState g_circus_fx;

static_assert(SmallBang_C == SmallBang_A + 2 && SmallStars_B == SmallStars_A + 1 && BigBang_C == BigBang_A + 2 &&
                  BigStars_B == BigStars_A + 1,
              "circus_fx.cpp cuenta con este orden de clips");

namespace
{
// CAMERA_DEATH_PADDING: fuera de esto los enemigos mueren sin explosion.
const float DEATH_PAD = 100.0f;
const int BLASTERS = 3;

uint32_t bit(int row) { return 1u << row; }

CircusFx *spawn(int clip, float x, float y)
{
    for (CircusFx &f : g_circus_fx.fx)
        if (!f.on)
        {
            f = {true, (uint16_t)clip, x, y, 0.0f, 0.0f, 1.0f, 1.0f};
            return &f;
        }
    return nullptr;
}

// Effect.Create con randomRotation, randomMirrorX y randomMirrorY.
void spawn_tumbled(int clip, float x, float y)
{
    if (CircusFx *f = spawn(clip, x, y))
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

bool on_camera(const CircusView &v, float x, float y, float pad_x, float pad_y)
{
    return std::fabs(x - v.cam_x) < tree_fx::HALF_W + pad_x && std::fabs(y - v.cam_y) < tree_fx::ORTHO + pad_y;
}

// LevelBossDeathExploder.GetRandomPoint: Random.Range(-1, 1) con enteros solo da -1 o 0, asi que siempre cae en el
// centro o hacia abajo y a la izquierda.
void blast(int who, float x, float y, uint32_t &sfx)
{
    static const float OFFSET_Y[BLASTERS] = {6.08f, 0.0f, 0.0f}, RADIUS[BLASTERS] = {253.42f, 100.0f, 100.0f};
    float dx = -float(std::rand() % 2), dy = -float(std::rand() % 2);
    const float reach = RADIUS[who] * frand(0.0f, 2.0f) / (dx != 0 && dy != 0 ? std::sqrt(2.0f) : 1.0f);
    spawn_tumbled(BossBang_A, x + dx * reach, y + OFFSET_Y[who] + dy * reach);
    // solo la primera de cada muerte lleva sonido
    if (g_circus_fx.blast[who] <= 0.0f)
        sfx |= bit(CIRCUS_SFX_BOSS_BLAST);
    g_circus_fx.blast[who] = 0.5f;
}

void step_smoke(CircusClip &smoke, bool sleep)
{
    smoke.t += DT;
    if (smoke.clip < 0 && sleep)
        smoke.play(TrampolineSmoke_JumpFX);
    else if (smoke.clip == TrampolineSmoke_JumpFX && smoke.t >= clips[smoke.clip].len)
        smoke.play(TrampolineSmoke_ExitSleep);
    else if (smoke.clip == TrampolineSmoke_ExitSleep && !sleep)
        smoke.clip = -1;
}

// Entrada a IdleA desde el principio del clip: su evento Looped cuenta para el pestaneo.
void idle_a(CircusTrampolineFx &o, float from)
{
    o.body.play(Trampoline_IdleA, from);
    if (from < 0.04f && --o.blinks <= 0)
    {
        o.blinks = 3 + std::rand() % 3;
        o.blink = true;
    }
}

void step_trampoline(const CircusView &v, uint32_t &sfx)
{
    CircusTrampolineFx &o = g_circus_fx.tramp;
    CircusClip &c = o.body;
    const bool sleep = v.tramp_sleep != 0, first = c.clip == Trampoline_IdleA || c.clip == Trampoline_IdleAltA;
    const bool second = c.clip == Trampoline_IdleB || c.clip == Trampoline_IdleAltB;
    o.bounce |= (sfx & bit(CIRCUS_SFX_TRAMP_BOUNCE)) != 0;
    step_smoke(o.smoke, sleep);
    c.t += DT;
    const float len = clips[c.clip].len, over = c.t - len;
    if ((first || second) && sleep)
    {
        c.play(Trampoline_JumpSleepIntro);
        o.snore = frand(2.0f, 5.0f);
        o.humming = false;
        sfx |= bit(CIRCUS_SFX_TRAMP_SLEEP_INTRO);
    }
    else if ((first || second) && o.bounce)
    {
        c.play(first ? Trampoline_BounceB : Trampoline_BounceA);
        o.bounce = false;
    }
    else if (c.clip == Trampoline_IdleA && o.blink)
    {
        c.play(Trampoline_IdleAltA, 0.25f * clips[Trampoline_IdleAltA].len);
        o.blink = false;
    }
    else if (c.clip == Trampoline_JumpSleepBoilLoop)
    {
        if (!sleep)
        {
            c.play(Trampoline_JumpSleepOutro);
            o.humming = true;
            sfx |= bit(CIRCUS_SFX_TRAMP_SLEEP_OUTRO);
        }
        else if ((o.snore -= DT) <= 0.0f)
        {
            o.snore = frand(2.0f, 5.0f);
            if (on_camera(v, v.mover_x[CIRCUS_MOVERS - 1], v.cam_y, 200.0f, 0.0f))
                sfx |= bit(CIRCUS_SFX_TRAMP_SNORE);
        }
    }
    else if (over >= 0.0f)
        switch (c.clip)
        {
        case Trampoline_IdleA:
        case Trampoline_BounceB: c.play(Trampoline_IdleB, over); break;
        case Trampoline_IdleAltA: c.play(Trampoline_IdleAltB, over); break;
        case Trampoline_JumpSleepIntro: c.play(Trampoline_JumpSleepBoilLoop, over); break;
        case Trampoline_BounceA:
        case Trampoline_JumpSleepOutro: idle_a(o, over + 0.25f * clips[Trampoline_IdleA].len); break;
        default: idle_a(o, over); break; // IdleB e IdleAltB
        }
}

// idle_audio_delayer_cr(clave, 2, 4): la espera solo empieza con el globo en pantalla.
void step_chatter(float &wait, bool born, const ForestEnemySprite &it, const CircusView &v, uint32_t &sfx)
{
    if (born)
        wait = 0.0f;
    if (wait > 0.0f && (wait -= DT) <= 0.0f)
        sfx |= bit(it.anim == 0 ? CIRCUS_SFX_BALLOON_BOY : CIRCUS_SFX_BALLOON_GIRL);
    else if (wait <= 0.0f && on_camera(v, it.x, it.y, DEATH_PAD, DEATH_PAD))
        wait = frand(2.0f, 4.0f);
}

void step_actor(const ForestEnemySprite &it, const CircusView &v, TreeObjFx &o, bool fresh, uint32_t &sfx)
{
    const int slot = it.id & 255;
    // la ranura de un proyectil o un globo se reusa: vale su propio reloj
    const bool born = fresh || it.t < o.t;
    switch (it.kind)
    {
    case CIRCUS_BALLOON:
        // El reloj del globo que revienta vuelve a 0; no es otro globo
        if (it.anim & CIRCUS_BALLOON_DYING)
            break;
        step_chatter(g_circus_fx.chatter[slot], born, it, v, sfx);
        break;
    case CIRCUS_MAGICIAN:
        if (it.anim == CIRCUS_MAGICIAN_DEAD && o.anim != it.anim && !fresh && on_camera(v, it.x, it.y, DEATH_PAD, DEATH_PAD))
            explode(false, it.cx, it.cy);
        break;
    case CIRCUS_ARCADE:
        if (it.anim == 2 && o.anim != 2)
            explode(true, it.x, it.y);
        break;
    case CIRCUS_MAGIC_SHOT:
        if (born)
            g_circus_fx.puffs[slot] = uint8_t(std::rand() % 4);
        g_circus_fx.magic = true;
        break;
    case CIRCUS_HOTDOG_SHOT:
        if (born)
            if (CircusFx *f = spawn(HotdogSparkBase, it.x - 10.0f, it.y))
                f->rot = frand(0.0f, 360.0f);
        break;
    default: break;
    }
}

// CircusPlatformingLevelBallRunner.IdleSFX: evento al empezar cada vuelta del clip.
void runner_steps(const CircusEnemyView &en, const CircusView &v, uint32_t &sfx)
{
    const float len = clips[RunnerBase].len;
    if (std::fmod(v.clock, len) >= DT)
        return;
    for (uint32_t i = 0; i < en.count; ++i)
        if (en.items[i].kind == CIRCUS_RUNNER && on_camera(v, en.items[i].x, en.items[i].y, 100.0f, 1000.0f))
            sfx |= bit(CIRCUS_SFX_RUNNER_IDLE);
}

// LevelCoin.Collect.
void step_coins(const CircusView &v, uint32_t &sfx)
{
    for (int i = 0; i < CIRCUS_COINS; ++i)
    {
        TreeCoinFx &c = g_circus_fx.coin[i];
        if (v.coin_events & (1u << i))
        {
            c = {true, 0.0f, rsign(), rsign()};
            sfx |= bit(CIRCUS_SFX_COIN);
        }
        else if (c.dying)
            c.t += DT;
    }
}

void step_actors(const CircusEnemyView &en, const CircusView &v, uint32_t &sfx)
{
    static const uint8_t BLASTER[BLASTERS] = {CIRCUS_CANNON, CIRCUS_ARCADE, CIRCUS_HOTDOG};
    g_circus_fx.magic = false;
    static bool present[CIRCUS_KINDS * CIRCUS_SLOTS];
    std::fill(std::begin(present), std::end(present), false);
    for (uint32_t i = 0; i < en.count; ++i)
    {
        const ForestEnemySprite &it = en.items[i];
        const int slot = circus_slot(it.id);
        TreeObjFx &o = g_circus_fx.actor[slot];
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
        step_actor(it, v, o, fresh, sfx);
        for (int who = 0; who < BLASTERS; ++who)
            if (it.kind == BLASTER[who] && (en.sfx & (CIRCUS_SFX_BLAST << who)))
                blast(who, it.x, it.y, sfx);
        o.hp = it.hp;
        o.x = it.x;
        o.y = it.y;
        o.cx = it.cx;
        o.cy = it.cy;
        o.anim = it.anim;
        o.t = it.t;
    }
    for (int i = 0; i < CIRCUS_KINDS * CIRCUS_SLOTS; ++i)
    {
        TreeObjFx &o = g_circus_fx.actor[i];
        if (!o.seen || present[i])
            continue;
        o.seen = false;
        const int kind = i / CIRCUS_SLOTS;
        if ((kind == CIRCUS_RUNNER || kind == CIRCUS_PRETZEL) && on_camera(v, o.x, o.y, DEATH_PAD, DEATH_PAD))
            explode(false, o.cx, o.cy);
    }
}
} // namespace

void circus_fx_reset()
{
    g_circus_fx = {};
    CircusTrampolineFx &o = g_circus_fx.tramp;
    o.body.play(Trampoline_IdleA);
    o.humming = true;
    o.blinks = 3 + std::rand() % 3;
    for (bool &b : g_circus_fx.blue)
        b = std::rand() % 2;
}

uint32_t circus_fx_tick(const GameState &state, uint32_t &loops)
{
    static CircusEnemyView en;
    CircusView v;
    loops = 0;
    if (!circus_view(&state, &v) || !circus_enemy_view(&state, &en))
        return 0;
    uint32_t sfx = en.sfx & (CIRCUS_SFX_BLAST - 1u); // las explosiones suenan solo al empezar
    if (v.clock != g_circus_fx.clock) // en el congelado del parry tampoco corren los Animator
    {
        g_circus_fx.clock = v.clock;
        for (float &b : g_circus_fx.blast)
            b -= DT;
        for (CircusFx &f : g_circus_fx.fx)
            if (f.on && (f.t += DT) >= clips[f.clip].end)
                f.on = false;
        step_trampoline(v, sfx);
        step_actors(en, v, sfx);
        runner_steps(en, v, sfx);
        step_coins(v, sfx);
    }
    if (g_circus_fx.magic)
        loops |= bit(CIRCUS_SFX_MAGIC_LOOP);
    if (g_circus_fx.tramp.humming)
        loops |= bit(CIRCUS_SFX_TRAMP_LOOP);
    return sfx;
}
