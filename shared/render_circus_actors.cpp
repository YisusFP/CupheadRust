// Actores de Funfair Fever: traduce circus_enemy_view() (tipo, estado del Animator, tiempo y transform), las tablas y
// mastiles de circus_view() y el estado visual de circus_fx.cpp a los sprites de circus_atlas.h.
#include "circus_fx.h"
#include "render_circus.h"
#include <algorithm>
#include <cmath>

using namespace circus_art;

namespace
{
// Escala de la raiz de la maquina recreativa y de su bala.
const float ARCADE_SCALE = 0.9f, ARCADE_SHOT_SCALE = 0.75f;
// El core da la posicion de Entity, que cuelga del objeto con el Animator (PretzelNew).
const float PRETZEL_DROP = 316.0f;
// Media pantalla en unidades de mundo mas el margen de un sprite: lo de fuera no entra en la lista.
const float SIGHT = 640.0f / 0.811f + 500.0f;

struct List
{
    CircusDraw *out;
    int n = 0;

    void track(const Track &tr, float t, CircusDraw d)
    {
        const Key *key = nullptr;
        for (int i = 0; i < tr.count && keys[tr.first + i].t <= t + 1e-4f; ++i)
            key = &keys[tr.first + i];
        if (!key || key->spr < 0 || n >= CIRCUS_DRAWS)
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

    // `d` trae el transform de la raiz; su order se suma al de cada pista.
    void clip(int id, float t, const CircusDraw &d)
    {
        if (id < 0 || id >= CLIPS)
            return;
        const Clip &c = clips[id];
        t = c.loop && c.len > 0 ? std::fmod(t < 0.0f ? t + c.len : t, c.len) : std::fmin(std::fmax(t, 0.0f), c.len);
        for (int i = 0; i < c.tracks; ++i)
            track(tracks[c.first + i], t, d);
    }
    void clip(const CircusClip &c, const CircusDraw &d) { clip(c.clip, c.t, d); }
};

CircusDraw at(float x, float y, float sx = 1, float sy = 1, float rot = 0, bool flash = false)
{
    CircusDraw d = {};
    d.x = x;
    d.y = y;
    d.sx = sx;
    d.sy = sy;
    d.rot = rot;
    d.flash = flash;
    return d;
}

void balloon(List &l, const ForestEnemySprite &it, const CircusDraw &d)
{
    static const uint16_t IDLE[3] = {Balloon_BoyIdle, Balloon_GirlIdle, Balloon_PinkIdle};
    static const uint16_t DEATH[3] = {Balloon_BoyDeath, Balloon_GirlDeath, Balloon_PinkDeath};
    const int color = (it.anim & 15) % 3;
    l.clip((it.anim & CIRCUS_BALLOON_DYING ? DEATH : IDLE)[color], it.t, d);
}

void cannon(List &l, const ForestEnemySprite &it, const CircusDraw &d)
{
    static const uint16_t CLIP[5] = {Cannon_Idle, Cannon_Cannon1Shoot, Cannon_Cannon2Shoot, Cannon_Cannon3Shoot, Cannon_Droop};
    const int state = CLIP[it.anim % 5];
    l.clip(state == Cannon_Droop && it.t >= clips[state].len ? Cannon_Dead : state, it.t, d);
}

void magic_shot(List &l, const ForestEnemySprite &it, const CircusDraw &d)
{
    l.clip(MagicShotBase, it.t, d);
    CircusDraw shapes = d;
    shapes.rot += std::fmod(it.t, 1.0f) * 360.0f; // ..._shapes_rotate
    l.clip(MagicShotShapesBase, it.t, shapes);
    const int first = l.n;
    l.clip(MagicShotPuffsBase, it.t, d);
    const uint8_t flip = g_circus_fx.puffs[it.id & 255];
    for (int i = first; i < l.n; ++i) // flipX y flipY voltean el dibujo, no su posicion
    {
        l.out[i].sx *= flip & 1 ? -1.0f : 1.0f;
        l.out[i].sy *= flip & 2 ? -1.0f : 1.0f;
    }
}

void cannon_shot(List &l, const ForestEnemySprite &it, const CircusDraw &d)
{
    static const uint16_t COLOR[3][2] = {{CannonShot_PinkA, CannonShot_PinkB}, {CannonShot_GreenA, CannonShot_GreenB},
                                         {CannonShot_OrangeA, CannonShot_OrangeB}};
    l.clip(COLOR[(it.anim & 3) % 3][it.anim >> 4 & 1], it.t, d);
    l.clip(CannonShotSpeedlinesBase, it.t, d);
}

void hotdog_shot(List &l, const ForestEnemySprite &it, CircusDraw d)
{
    if (it.anim >> 4 & 1)
        d.order = 3; // Side(true): sortingOrder += 3
    const int sauce = 1 + (it.anim & 3) % 3;
    l.clip(HotdogShotBase + sauce, it.t, d);
    // capa sincronizada: va al paso de la otra aunque su clip dure menos
    l.clip(HotdogShotSplashBase + sauce, it.t * clips[HotdogShotSplashBase + sauce].len / clips[HotdogShotBase + sauce].len, d);
}

// Cuadros que el dibujo de Steam va por detras del reloj del core. Medido contra las tres trazas (_av.jsonl): con esto
// los pretzels coinciden en el 100 % de los cuadros (antes 39 %), la maquina en el 88 % (55 %) y los munecos en el 85 %
// (68 %). Los demas ya coincidian.
float animator_lag(const ForestEnemySprite &it)
{
    switch (it.kind)
    {
    case CIRCUS_PRETZEL: return 1.4f / 60.0f;
    case CIRCUS_ARCADE: return 1.4f / 60.0f;
    case CIRCUS_POLE_BOT: return 0.75f / 60.0f;
    case CIRCUS_MAGICIAN: return it.anim == 2 ? 0.75f / 60.0f : 0.0f; // solo mientras ataca
    default: return 0.0f;
    }
}

void actor(List &l, ForestEnemySprite it, CircusDraw d)
{
    static const uint16_t HOTDOG[3] = {Hotdog_Dance, Hotdog_Dance, Hotdog_Death};
    it.t -= animator_lag(it);
    switch (it.kind)
    {
    case CIRCUS_BELL: l.clip(BellBase + (it.anim & 1), it.t, d); break;
    case CIRCUS_RUNNER: l.clip(RunnerBase, it.t, d); break;
    case CIRCUS_BALL:
        l.clip(g_circus_fx.blue[it.id & 3] ? Ball_animplatformingballrunnerballblue : Ball_animplatformingballrunnerballred,
               it.t, d);
        break;
    case CIRCUS_BALLOON: balloon(l, it, d); break;
    case CIRCUS_MAGICIAN:
        if (it.anim != CIRCUS_MAGICIAN_DEAD)
            l.clip(MagicianBase + it.anim, it.t, d);
        break;
    case CIRCUS_CANNON: cannon(l, it, d); break;
    case CIRCUS_POLE_BOT: l.clip(PoleBotBase + it.anim, it.t, d); break;
    case CIRCUS_PRETZEL:
        d.y += PRETZEL_DROP;
        l.clip(PretzelBase, it.t, d);
        break;
    case CIRCUS_ARCADE:
        d.sx = d.sy = ARCADE_SCALE;
        l.clip(ArcadeBase + it.anim, it.t, d);
        break;
    case CIRCUS_ARCADE_INTRO:
    {
        const float len = clips[ArcadeIntroBase].len;
        d.sx = d.sy = ARCADE_SHOT_SCALE;
        it.t < len ? l.clip(ArcadeIntroBase, it.t, d) : l.clip(ArcadeIntroBase + 1, it.t - len, d);
        break;
    }
    case CIRCUS_HOTDOG: l.clip(HOTDOG[it.anim % 3], it.anim ? it.t : 0.0f, d); break;
    case CIRCUS_BALLOON_SHOT: l.clip(BalloonShotBase, it.t, d); break;
    case CIRCUS_CANNON_SHOT: cannon_shot(l, it, d); break;
    case CIRCUS_MAGIC_SHOT: magic_shot(l, it, d); break;
    case CIRCUS_ARCADE_SHOT:
        d.rot = 0; // la raiz va a -90 y el hijo a 90
        l.clip(ArcadeShotBase + (it.anim & 1), it.t, d);
        break;
    case CIRCUS_HOTDOG_SHOT: hotdog_shot(l, it, d); break;
    default: break;
    }
}

// CircusPlatformingLevelDunkPlatform: blanco, poste, tabla y chispa.
void dunks(List &l, const CircusView &v)
{
    for (size_t i = 0; i < CIRCUS_DUNKS; ++i)
    {
        if (std::fabs(dunk_at[i][0] - v.cam_x) > SIGHT)
            continue;
        const CircusDraw d = at(dunk_at[i][0], dunk_at[i][1]);
        const float t = v.dunk_t[i], spin = v.dunk_spin[i];
        const uint8_t state = v.dunk_state[i];
        // SpinStop llega al segundo y el giro acaba su vuelta de 0.25 s
        const float turn = clips[Dunk_Spin].len, stop = turn * std::ceil(CIRCUS_DUNK_SPIN / turn);
        if (state == CIRCUS_DUNK_UP || spin >= stop + clips[Dunk_Stop].len)
            l.clip(Dunk_Idle, v.clock, d);
        else if (spin < stop)
            l.clip(Dunk_Spin, spin, d);
        else
            l.clip(Dunk_Stop, spin - stop, d);
        l.clip(DunkPoleBase, v.clock, d);
        if (state == CIRCUS_DUNK_DOWN)
            t < clips[DunkPlatform_Drop].len ? l.clip(DunkPlatform_Drop, t, d)
                                             : l.clip(DunkPlatform_Down, t - clips[DunkPlatform_Drop].len, d);
        else
            l.clip(state == CIRCUS_DUNK_RAISE ? DunkPlatform_Raise : DunkPlatform_Idle,
                   state == CIRCUS_DUNK_RAISE ? t : v.clock, d);
        if (state != CIRCUS_DUNK_UP && spin < clips[DunkSpark_Spark].len)
            l.clip(DunkSpark_Spark, spin, d);
    }
}

void coins(List &l, const CircusView &v)
{
    for (int i = 0; i < CIRCUS_COINS; ++i)
    {
        const TreeCoinFx &c = g_circus_fx.coin[i];
        const float *p = coin_at[i];
        if (!(v.coins & (1u << i)))
            l.clip(Coin_animlevelcoinidle, v.clock, at(p[0], p[1]));
        else if (c.dying && c.t < clips[Coin_animlevelcoindeath].end)
            l.clip(Coin_animlevelcoindeath, c.t, at(p[0], p[1], 1.2f * c.sx, 1.2f * c.sy));
    }
}
} // namespace

int circus_actor_draws(const GameState &state, const CircusView &v, CircusDraw *out)
{
    static CircusEnemyView en, was;
    List l{out};
    if (!circus_enemy_view(&state, &en))
        return 0;
    was.count = 0;
    if (g_prev_game_state && g_render_alpha < 0.999f && g_prev_game_state->level_id == state.level_id)
        circus_enemy_view(g_prev_game_state, &was);
    coins(l, v);
    dunks(l, v);
    for (const float *p : rope_at)
        l.clip(RopeBase, v.clock, at(p[0], p[1]));
    const CircusDraw tramp = at(v.mover_x[CIRCUS_MOVERS - 1], v.mover_y[CIRCUS_MOVERS - 1]);
    l.clip(g_circus_fx.tramp.body, tramp);
    l.clip(g_circus_fx.tramp.smoke, tramp);
    for (uint32_t i = 0; i < en.count; ++i)
    {
        ForestEnemySprite it = en.items[i];
        for (uint32_t j = 0; j < was.count; ++j)
            if (was.items[j].id == it.id && was.items[j].t <= it.t) // una ranura reusada no se interpola
            {
                it.x = render_lerp_pos(was.items[j].x, it.x, g_render_alpha);
                it.y = render_lerp_pos(was.items[j].y, it.y, g_render_alpha);
                break;
            }
        if (std::fabs(it.x - v.cam_x) > SIGHT)
            continue;
        const TreeObjFx &o = g_circus_fx.actor[circus_slot(it.id)];
        actor(l, it, at(it.x, it.y, it.sx, it.sy, it.rot, o.seen && o.flash_on));
    }
    for (const CircusFx &f : g_circus_fx.fx)
        if (f.on)
            l.clip(f.clip, f.t, at(f.x, f.y, f.sx, f.sy, f.rot));
    std::stable_sort(out, out + l.n, [](const CircusDraw &a, const CircusDraw &b) {
        return a.layer != b.layer ? a.layer < b.layer : a.order < b.order;
    });
    return l.n;
}
