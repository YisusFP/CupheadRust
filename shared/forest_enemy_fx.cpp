// Estado solo visual de los enemigos de Forest Follies, avanzado una vez por tick (forest_enemies_tick desde main.cpp):
// - HitFlash.flash_cr: al bajar la vida, 0.0416 s encendido / 0.0832 s apagado mientras queden 0.1 s.
// - Efectos sin colision (Effect.Create con UnityEngine.Random): explosion de muerte PlatformingLevelGenericExplosion
//   (+ rayo / estrellas), Lobber_Shoot_Effect y el rastro de la nube de la seta (Mushroom_Poison_Cloud_Trail).
// - Fase y espejo aleatorios de la semilla del Lobber y de su explosion; estado P1..P4 de las mariposas (Counter).
// - idle_audio_delayer_cr de BlobRunner y FlowerGrunt (sonidos de reposo, filas 21-22 de forest_sfx_table.h).
#include "forest_enemy_fx.h"
#include "forest_sfx_table.h"
#include "render.h"
#include <cmath>
#include <cstdlib>

ForestObjFx g_forest_obj[FOREST_OBJ_FX];
ForestFx g_forest_fx[FOREST_FX_MAX];
ForestCoinFx g_forest_coin[FOREST_COINS];

namespace
{
const float DT = 1.0f / 60.0f;
// CupheadLevelCamera del bosque (zoom 0.811): medio alto y medio ancho del rectangulo visible.
const float ORTHO = 360.0f / 0.811f;
const float HALF_W = ORTHO * 1280.0f / 720.0f;

float frand(float a, float b) { return a + (b - a) * (float)std::rand() / (float)RAND_MAX; }
float rsign() { return (std::rand() & 1) ? 1.0f : -1.0f; }

bool cam_contains(const ForestView &v, float x, float y, float px, float py)
{
    return std::fabs(x - v.cam_x) < HALF_W + px && std::fabs(y - v.cam_y) < ORTHO + py;
}

void spawn_fx(int clip, float x, float y, bool rnd_rot, bool mirror_x, bool mirror_y)
{
    for (ForestFx &f : g_forest_fx)
        if (!f.on)
        {
            f = {true, (uint16_t)clip, x, y, 0.0f, rnd_rot ? frand(0.0f, 360.0f) : 0.0f, mirror_x ? rsign() : 1.0f,
                 mirror_y ? rsign() : 1.0f};
            return;
        }
}

// AbstractPlatformingLevelEnemy.Explode -> PlatformingLevelGenericExplosion.Create (BigExplosion: 0.25/0.25/0.25,
// SmallExplosion: 0.3/0.3/0.3 de solo rayo / solo estrellas / ambos), todo con giro y espejo aleatorios.
void explode(bool big, float x, float y)
{
    const float c = big ? 0.25f : 0.3f;
    const float n = frand(0.0f, 1.0f);
    if (n < 3.0f * c)
    {
        if (n < c || n > 2.0f * c)
            spawn_fx(big ? FEN_BIG_LIGHTNING : FEN_SMALL_LIGHTNING, x, y, true, true, true);
        if (n > c)
            spawn_fx((big ? FEN_BIG_STARS_A : FEN_SMALL_STARS_A) + (std::rand() & 1), x, y, true, true, true);
    }
    spawn_fx((big ? FEN_BIG_EXPLOSION_A : FEN_SMALL_EXPLOSION_A) + std::rand() % 3, x, y, true, true, true);
}

// Bit de muerte de cada tipo con explosion (FlowerGrunt y Lobber: BigExplosion; bellota y seta: SmallExplosion).
uint32_t death_bit(uint8_t kind, bool *big)
{
    *big = kind == FOREST_EK_GRUNT || kind == FOREST_EK_LOBBER;
    switch (kind)
    {
    case FOREST_EK_ACORN: return FOREST_SFX_DIE_ACORN;
    case FOREST_EK_GRUNT: return FOREST_SFX_DIE_GRUNT;
    case FOREST_EK_LOBBER: return FOREST_SFX_DIE_LOBBER;
    case FOREST_EK_MUSHROOM: return FOREST_SFX_DIE_MUSH;
    default: return 0;
    }
}

void init_obj(ForestObjFx &o, const ForestEnemySprite &it)
{
    o = {};
    o.seen = true;
    o.hp = it.hp;
    o.sx = rsign();
    o.t_off = frand(0.0f, 1.0f) * FOREST_EN_CLIPS[FEN_LOBBER_SEED].len; // Play("A", 0, Random.Range(0, 1))
    o.var = 1 + std::rand() % 4;                                        // Setup: "P" + Random.Range(1, 5)
    o.max_loops = 4 + std::rand() % 3;                                  // Start: Random.Range(4, 7)
    o.trail_wait = frand(0.1f, 0.3f);                                   // trailPeriod
    o.idle_wait = 0.2f;
    // Shoot(): _shootEffect en _effectRoot (0, 13); la semilla recien creada sale en ProjectileRoot (0, 14)
    if (it.kind == FOREST_EK_LOBBER_SEED && it.t <= DT)
        spawn_fx(FEN_LOBBER_FX_A + (std::rand() & 1), it.x, it.y - 1.0f, false, true, false);
}

void step_flash(ForestObjFx &o, float hp)
{
    if (hp >= 0.0f && hp < o.hp)
    {
        o.flash_time = 0.1f;
        if (!o.flashing)
        {
            o.flashing = o.flash_on = true;
            o.flash_frames = 0;
        }
    }
    if (!o.flashing)
        return;
    o.flash_time -= DT;
    ++o.flash_frames;
    if (o.flash_on && o.flash_frames >= 3)
    {
        o.flash_on = false;
        o.flash_frames = 0;
    }
    else if (!o.flash_on && o.flash_frames >= 5)
    {
        o.flash_frames = 0;
        o.flash_on = o.flash_time > 0.0f;
        o.flashing = o.flash_on;
    }
}

// idle_audio_delayer_cr: 0.2 s y luego, mientras este en camara, Random(2, 4) s + un cuadro y suena.
bool step_idle(ForestObjFx &o, const ForestEnemySprite &it, const ForestView &v)
{
    if (o.idle_phase == 0)
    {
        o.idle_wait -= DT;
        if (o.idle_wait <= 0.0f)
            o.idle_phase = 1;
        return false;
    }
    if (o.idle_phase == 1)
    {
        if (cam_contains(v, it.x, it.y, 100.0f, 100.0f))
        {
            o.idle_wait = frand(2.0f, 4.0f) + DT;
            o.idle_phase = 2;
        }
        return false;
    }
    o.idle_wait -= DT;
    if (o.idle_wait > 0.0f)
        return false;
    o.idle_phase = 1;
    const bool idle = it.kind == FOREST_EK_BLOB ? it.anim < 2 : it.hp > 0.0f; // IdleSounds: el blob derretido calla
    return idle;
}

} // namespace

void forest_enemies_reset()
{
    for (ForestObjFx &o : g_forest_obj)
        o.seen = false;
    for (ForestFx &f : g_forest_fx)
        f.on = false;
    for (ForestCoinFx &c : g_forest_coin)
        c = {};
}

uint32_t forest_enemies_tick(const GameState &state)
{
    static ForestEnemyView v;
    ForestView fv;
    if (!forest_enemy_view(&state, &v) || !forest_view(&state, &fv))
        return 0;
    fv.cam_x += state.shake_x;
    fv.cam_y += state.shake_y;
    uint32_t sfx = v.sfx;
    bool present[FOREST_OBJ_FX] = {};
    for (uint32_t i = 0; i < v.count; ++i)
    {
        const ForestEnemySprite &it = v.items[i];
        const int idx = forest_obj_index(it.id);
        ForestObjFx &o = g_forest_obj[idx];
        present[idx] = true;
        if (!o.seen)
            init_obj(o, it);
        bool big;
        const uint32_t die = death_bit(it.kind, &big);
        if ((sfx & die) && o.hp > 0.0f && it.hp <= 0.0f && cam_contains(fv, it.x, it.y, 100.0f, 100.0f))
            explode(big, it.cx, it.cy); // FrameDelayedCallback(Kill, 1): sigue en la vista con vida <= 0
        step_flash(o, it.hp);
        if (it.kind == FOREST_EK_BUTTERFLY)
        {
            // Counter (t = 0.25 de cada vuelta de 0.3333 s): tras maxCounter vueltas cambia a otro P al azar
            const float len = FOREST_EN_CLIPS[FEN_BUTTERFLY_P1_YELLOW].len;
            const float a = std::fmod(o.t, len), b = a + DT;
            o.t += DT;
            if (a < 0.25f && b >= 0.25f && o.loops++ >= o.max_loops)
            {
                o.var = 1 + std::rand() % 4;
                o.max_loops = 4 + std::rand() % 2;
                o.loops = 0;
                o.t = 0.0f;
            }
        }
        if (it.kind == FOREST_EK_MUSH_CLOUD)
        {
            o.trail_wait -= DT;
            if (o.trail_wait <= 0.0f)
            {
                // trail_cr: trailRoot (-19, 0) girado con la nube + trailMaxOffset (25) * punto en el circulo unidad
                o.trail_wait = frand(0.1f, 0.3f);
                const float r = it.rot * 0.017453292f, a = frand(0.0f, 6.2831853f), d = 25.0f * std::sqrt(frand(0.0f, 1.0f));
                spawn_fx(FEN_MUSH_TRAIL_A + std::rand() % 4, it.x - 19.0f * std::cos(r) + d * std::cos(a),
                         it.y - 19.0f * std::sin(r) + d * std::sin(a), true, true, true);
            }
        }
        if ((it.kind == FOREST_EK_BLOB || it.kind == FOREST_EK_GRUNT) && step_idle(o, it, fv))
            sfx |= 1u << (it.kind == FOREST_EK_BLOB ? FOREST_SFX_IDLE_BLOB : FOREST_SFX_IDLE_GRUNT);
        o.hp = it.hp;
        o.x = it.x;
        o.y = it.y;
        o.cx = it.cx;
        o.cy = it.cy;
    }
    for (int idx = 0; idx < FOREST_OBJ_FX; ++idx)
    {
        ForestObjFx &o = g_forest_obj[idx];
        if (!o.seen || present[idx])
            continue;
        bool big;
        const uint32_t die = death_bit((uint8_t)(idx / 16), &big);
        if ((sfx & die) && o.hp > 0.0f && cam_contains(fv, o.x, o.y, 100.0f, 100.0f))
            explode(big, o.cx, o.cy); // Die() -> Explode() y Destroy en el mismo cuadro
        o.seen = false;
    }
    for (ForestFx &f : g_forest_fx)
        if (f.on && (f.t += DT) >= FOREST_EN_CLIPS[f.clip].end)
            f.on = false;
    // LevelCoin.Collect: "level_coin_pickup", SetTrigger("OnDeath"), escala * 1.2 y flipX/flipY al azar
    for (int i = 0; i < FOREST_COINS; ++i)
    {
        ForestCoinFx &c = g_forest_coin[i];
        if (fv.coin_events & (1u << i))
        {
            c = {true, 0.0f, rsign(), rsign()};
            sfx |= 1u << FOREST_SFX_COIN;
        }
        else if (c.dying)
            c.t += DT;
    }
    return sfx;
}
