// Estado solo visual y sonidos de Rugged Ridge. La logica vive en core/src/levels/mountain; aqui va lo que en Unity no
// cambia nada:
// - ScrollingBackgroundElevator (fondos que dan vueltas mientras sube el elevador).
// - animator_platforming_level_scale, la capa Wind de Fan.controller y CyclopsPeek.controller.
// - Lo que sale de los enemigos y de las plataformas: mountain_fx_actors.cpp.
// - Los AudioManager.Play que el core no marca: balanzas, moneda, llamas y la risa del ciclope.
#include "mountain_fx.h"
#include "mountain_art.h"
#include "mountain_sfx_table.h"
#include "tree_enemy_fx_parts.h"
#include <algorithm>
#include <cmath>
#include <iterator>

using namespace mountain_art;
using tree_fx::DT;
using tree_fx::frand;
using tree_fx::rsign;

MountainFxState g_mountain_fx;

static_assert(sizeof(loops) / sizeof(loops[0]) == MOUNTAIN_LOOPS, "mountain_atlas.h: loops");

namespace
{
const uint8_t STILL = 2; // ScaleState

uint32_t bit(int row) { return 1u << row; }
bool crossed(float at, float was, float now) { return was < at && now >= at; }

// ScrollingBackgroundElevator.move_cr: avanza hasta endPos y vuelve a startPos, salvo cuando ya va frenando.
void step_loops(const MountainView &v)
{
    MountainFxState &o = g_mountain_fx;
    const bool easing = v.lift_phase == MOUNTAIN_LIFT_EASE;
    for (int i = 0; i < MOUNTAIN_LOOPS; ++i)
    {
        const Loop &l = loops[i];
        float &x = o.loop_x[i], &y = o.loop_y[i];
        o.loop_wx[i] = x;
        o.loop_wy[i] = y;
        if (v.lift_speed <= 0.0f)
            continue;
        const float step = l.rate * v.lift_speed * DT;
        const bool back = i == 0 || i == 4, clouds = i == 2; // isBackground, isClouds
        const float dx = l.end_x - x, dy = l.end_y - y, left = std::sqrt(dx * dx + dy * dy);
        if (back ? left < 1e-3f : !(y < l.end_y && x > l.end_x) && !(clouds && easing))
        {
            if (!easing)
            {
                x = o.loop_wx[i] = l.start_x;
                y = o.loop_wy[i] = l.start_y;
            }
        }
        else if (back) // MoveTowards
        {
            const float k = left > step ? step / left : 1.0f;
            x += dx * k;
            y += dy * k;
        }
        else
        {
            x -= step * 0.70710678f;
            y += step * 0.70710678f;
        }
    }
}

void step_scale(MountainClip &c, bool up, bool down)
{
    c.t += DT;
    if (c.clip < 0)
        c.play(Scale_ScaleIdle);
    const float over = c.t - clips[c.clip].len;
    switch (c.clip)
    {
    case Scale_ScaleIdle:
        if (up || down)
            c.play(up ? Scale_UpStart : Scale_DownStart);
        break;
    case Scale_DownStart: if (over >= 0) c.play(Scale_DownLoop, over); break;
    case Scale_UpStart: if (over >= 0) c.play(Scale_UpLoop, over); break;
    case Scale_DownLoop: if (!down) c.play(Scale_DownEnd); break;
    case Scale_UpLoop: // exitTime 0.25: solo sale al pasar por un cuarto de cada vuelta
    {
        const float len = clips[c.clip].len, at = 0.25f * len, now = std::fmod(c.t, len);
        if (!up && crossed(at, now - DT, now))
            c.play(Scale_UpEnd);
        break;
    }
    default: if (over >= 0) c.play(Scale_ScaleIdle, over); break; // Down_End y Up_End
    }
}

void step_scales(const MountainView &v, uint32_t &sfx)
{
    MountainFxState &o = g_mountain_fx;
    o.tip_t += DT;
    for (size_t i = 0; i < MOUNTAIN_SCALES; ++i)
    {
        const uint8_t st = v.scale_state[i]; // 0 derecha abajo, 1 izquierda abajo
        step_scale(o.scale[i][0], st == 0, st == 1);
        step_scale(o.scale[i][1], st == 1, st == 0);
        if (st == o.scale_was[i])
            continue;
        o.scale_was[i] = st;
        if (st == STILL)
        {
            o.hush = true;
            o.tip_t = 1e6f;
        }
        else if (o.tip_t > 1.1f) // AudioManager.CheckIfPlaying
        {
            o.tip_t = 0.0f;
            sfx |= bit(MOUNTAIN_SFX_SCALE_UP) | bit(MOUNTAIN_SFX_SCALE_DOWN);
        }
    }
}

// MountainPlatformingLevelCyclopsPeek: mira hacia el jugador, parpadea y se rie.
void step_peek(const MountainView &v, float px, float py, uint32_t &sfx)
{
    MountainFxState &o = g_mountain_fx;
    const float x = peek_x + v.cam_x * peek_speed, y = peek_y + v.cam_y * peek_speed_y;
    if (std::fabs(x - v.cam_x) > 2500.0f)
        return;
    const int side = px < x - 300.0f ? 0 : px > x + 300.0f ? 2 : 1;
    MountainClip &p = o.pupil;
    if (p.clip < 0)
        p.play(PeekPupil_PupilLeft);
    p.t += DT;
    const bool end = p.t >= clips[p.clip].len;
    switch (p.clip)
    {
    case PeekPupil_PupilLeft: if (side > 0) p.play(PeekPupil_PupilLeftToCenter); break;
    case PeekPupil_PupilRight: if (side < 2) p.play(PeekPupil_PupilRightToCenter); break;
    case PeekPupil_PupilCentre:
        if (side != 1)
            p.play(side == 0 ? PeekPupil_PupilCenterToLeft : PeekPupil_PupilCenterToRight);
        break;
    case PeekPupil_PupilCenterToLeft: if (end) p.play(PeekPupil_PupilLeft); break;
    case PeekPupil_PupilCenterToRight: if (end) p.play(PeekPupil_PupilRight); break;
    default: if (end) p.play(PeekPupil_PupilCentre); break;
    }
    if (o.lid.clip >= 0 && (o.lid.t += DT) >= clips[o.lid.clip].len)
        o.lid.clip = -1;
    if ((o.blink_wait -= DT) <= 0.0f)
    {
        o.blink_wait = frand(1.5f, 3.5f);
        o.lid.play(PeekEyelid_PeekBlink);
    }
    if ((px - x) * (px - x) + (py - y) * (py - y) < 1000.0f * 1000.0f && (o.laugh_wait -= DT) <= 0.0f)
    {
        o.laugh_wait = frand(6.0f, 10.0f);
        sfx |= bit(MOUNTAIN_SFX_GIANT_PEER);
    }
}

// LevelCoin.Collect.
void step_coins(const MountainView &v, uint32_t &sfx)
{
    for (size_t i = 0; i < MOUNTAIN_COINS; ++i)
    {
        TreeCoinFx &c = g_mountain_fx.coin[i];
        if (v.coin_events & (1u << i))
        {
            c = {true, 0.0f, rsign(), rsign()};
            sfx |= bit(MOUNTAIN_SFX_COIN);
        }
        else if (c.dying)
            c.t += DT;
    }
}
} // namespace

void mountain_fx_reset()
{
    g_mountain_fx = {};
    MountainFxState &o = g_mountain_fx;
    std::fill(std::begin(o.scale_was), std::end(o.scale_was), STILL);
    o.clock = -1.0f;
    o.tip_t = 1e6f;
    o.blink_wait = 1.0f;
    o.laugh_wait = frand(6.0f, 10.0f);
}

uint32_t mountain_fx_tick(const GameState &state, uint32_t &loops_on)
{
    static MountainEnemyView en;
    MountainView v;
    MountainFxState &o = g_mountain_fx;
    loops_on = 0;
    o.hush = false;
    if (!mountain_view(&state, &v) || !mountain_enemy_view(&state, &en))
        return 0;
    uint32_t sfx = en.sfx & (bit(MOUNTAIN_SFX_COIN) - 1u);
    if (state.world_time != o.clock) // en el congelado del parry tampoco corren los Animator
    {
        o.clock = state.world_time;
        if (v.lift_phase < MOUNTAIN_LIFT_UP || !o.started)
        {
            o.lock_x = v.cam_x;
            o.lock_y = v.cam_y;
        }
        o.started = true;
        step_loops(v);
        step_scales(v, sfx);
        mountain_fx_actors(en, v, sfx);
        step_peek(v, state.x, state.y, sfx);
        step_coins(v, sfx);
    }
    if (o.flamer)
        loops_on |= bit(MOUNTAIN_SFX_FLAMER_LOOP);
    if (v.lift_phase >= MOUNTAIN_LIFT_UP && v.lift_phase <= MOUNTAIN_LIFT_EASE)
        loops_on |= bit(MOUNTAIN_SFX_LIFT_LOOP);
    return sfx;
}
