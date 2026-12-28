// Actores de Perilous Piers: traduce harbour_enemy_view() (tipo, estado del Animator, tiempo y transform) y el estado
// visual de harbour_fx.cpp a los sprites de harbour_atlas.h.
#include "harbour_fx.h"
#include "render_harbour.h"
#include <algorithm>
#include <cmath>

using namespace harbour_art;

namespace
{
// LevelCoin de la escena, en el orden de COINS (core/src/levels/harbour/scene_gen.rs).
const float COIN_POS[HARBOUR_COINS][2] = {
    {4325.0f, 205.0f}, {8724.0f, -434.0f}, {13166.747f, -888.0f}, {18591.0f, -1029.0f}, {25452.0f, -701.0f}};
// Los erizos del muelle de madera van por delante de los cangrejos (orden 4 contra 3).
const int URCHIN_ORDER = 4;
// Escala del pulpo: sus tentaculos se corren en coordenadas locales.
const float OCTOPUS_SCALE = 0.92f;

struct List
{
    HarbourDraw *out;
    int n = 0;

    void track(const Track &tr, float t, HarbourDraw d)
    {
        const Key *key = nullptr;
        for (int i = 0; i < tr.count && keys[tr.first + i].t <= t + 1e-4f; ++i)
            key = &keys[tr.first + i];
        if (!key || key->spr < 0 || n >= HARBOUR_DRAWS)
            return;
        const float a = d.rot * 0.017453292f, c = std::cos(a), s = std::sin(a);
        const float lx = tr.x * d.sx, ly = tr.y * d.sy;
        d.x += c * lx - s * ly;
        d.y += s * lx + c * ly;
        d.sx *= tr.sx;
        d.sy *= tr.sy;
        d.spr = (uint16_t)key->spr;
        d.layer = tr.layer;
        d.order = int16_t(d.order + tr.order);
        out[n++] = d;
    }

    // `d` trae el transform de la raiz; order se suma al de cada pista. variant: solo la pista de ese dibujo.
    void clip(int id, float t, const HarbourDraw &d, int variant = -1)
    {
        if (id < 0 || id >= CLIPS)
            return;
        const Clip &c = clips[id];
        t = c.loop && c.len > 0 ? std::fmod(std::fmax(t, 0.0f), c.len) : std::fmin(t, c.len);
        for (int i = 0; i < c.tracks; ++i)
            if (variant < 0 || i == variant)
                track(tracks[c.first + i], t, d);
    }
    void clip(const HarbourClip &c, const HarbourDraw &d) { clip(c.clip, c.t, d); }
};

void octopus(List &l, const ForestEnemySprite &it, const HarbourDraw &d)
{
    const HarbourOctopusFx &o = g_harbour_fx.octopus;
    const int first = l.n;
    l.clip(OctopusBase + (it.anim & 15), it.t, d);
    if (OctopusBase + (it.anim & 15) == Octopus_Idle)
        l.clip(o.shine, d);
    if (!(it.anim & HARBOUR_OCTOPUS_GEM))
    {
        // pinkGem.SetActive(false): GemPink (55) y su brillo (56)
        l.n = int(std::remove_if(l.out + first, l.out + l.n, [](const HarbourDraw &s) { return s.order >= 55; }) - l.out);
    }
    HarbourDraw over = d;
    over.order = 1; // la mueca va sobre la cara (los dos son 50) y bajo las gemas
    l.clip(o.wince, over);
    l.clip(o.squish, d);
    // La pista de cada lado sigue a su tentaculo: TentacleFront a la izquierda y TentacleBack a la derecha
    for (const HarbourClip *c : {&o.tentacles, &o.splash})
    {
        const int from = l.n;
        l.clip(*c, d);
        for (int i = from; i < l.n; ++i)
            l.out[i].x += (l.out[i].x < d.x ? o.front : o.back) * OCTOPUS_SCALE;
    }
}

void lobster(List &l, const ForestEnemySprite &it, const HarbourDraw &d)
{
    const HarbourClip &splash = g_harbour_fx.lobster_splash;
    const int first = l.n;
    l.clip(LobsterBase + it.anim, it.t, d);
    if (splash.clip < 0)
        return;
    // La capa de salpicaduras manda sobre TopLayer (orden 50)
    l.n = int(std::remove_if(l.out + first, l.out + l.n, [](const HarbourDraw &s) { return s.order == 50; }) - l.out);
    HarbourDraw plain = d;
    plain.flash = false;
    l.clip(splash, plain);
}

void shot(List &l, const ForestEnemySprite &it, HarbourDraw d)
{
    static const int LAUNCH[3] = {BarnacleShotBase, ClamShotBase, LobsterShotBase};
    const int kind = it.anim < 3 ? it.anim : 0;
    if (kind == 0)
        d.rot += std::fmod(it.t * g_harbour_fx.spin[it.id & (HARBOUR_SLOTS - 1)], 1.0f) * 360.0f; // ..._shot_rotate
    const float len = clips[LAUNCH[kind]].len;
    it.t < len ? l.clip(LAUNCH[kind], it.t, d) : l.clip(LAUNCH[kind] + 1, it.t - len, d);
}

void actor(List &l, const ForestEnemySprite &it, HarbourDraw d)
{
    static const uint16_t FISH[4][2] = {{Fish_IdleA2, Fish_IdleA1}, {Fish_IdleB2, Fish_IdleB1}, {Fish_IdleC2, Fish_IdleC1},
                                        {Fish_IdleD2, Fish_IdleD1}};
    static const uint16_t TENTACLE[3] = {TentacleABase, TentacleBBase, TentacleCBase};
    const int low = it.anim & 15, high = it.anim >> 4;
    switch (it.kind)
    {
    case HARBOUR_BARNACLE: l.clip(BarnacleBase + it.anim, it.t, d); break;
    case HARBOUR_URCHIN:
        d.order = URCHIN_ORDER;
        l.clip(UrchinBase + low, it.t, d, high);
        break;
    case HARBOUR_CRAB: l.clip(g_harbour_fx.held[it.id & (HARBOUR_SLOTS - 1)], d); break;
    case HARBOUR_FISH: l.clip(FISH[low & 3][high & 1], it.t, d); break;
    case HARBOUR_KRILL: l.clip(high ? Krill_Fast : Krill_Slow, it.t, d, low); break;
    case HARBOUR_STAR: l.clip(StarfishBase, it.t, d, low); break;
    case HARBOUR_LOBSTER: lobster(l, it, d); break;
    case HARBOUR_CLAM: l.clip(ClamBase + it.anim, it.t, d); break;
    case HARBOUR_OCTOPUS: octopus(l, it, d); break;
    case HARBOUR_TENTACLE: l.clip(TENTACLE[low % 3], it.t, d); break;
    case HARBOUR_BUOY: l.clip(BuoyBase, it.t, d); break;
    case HARBOUR_ICEBERG: l.clip(IcebergABase + low, it.t, d); break;
    case HARBOUR_SHOT: shot(l, it, d); break;
    case HARBOUR_OCTO_SHOT: l.clip(OctopusShotBase, it.t, d); break;
    default: break;
    }
}

HarbourDraw at(float x, float y, float sx, float sy, float rot = 0, bool flash = false)
{
    HarbourDraw d = {};
    d.x = x;
    d.y = y;
    d.sx = sx;
    d.sy = sy;
    d.rot = rot;
    d.flash = flash;
    return d;
}

void coins(List &l, const HarbourView &v)
{
    for (int i = 0; i < HARBOUR_COINS; ++i)
    {
        const TreeCoinFx &c = g_harbour_fx.coin[i];
        const float *p = COIN_POS[i];
        if (!(v.coins & (1u << i)))
            l.clip(Coin_animlevelcoinidle, v.clock, at(p[0], p[1], 1, 1));
        else if (c.dying && c.t < clips[Coin_animlevelcoindeath].end)
            l.clip(Coin_animlevelcoindeath, c.t, at(p[0], p[1], 1.2f * c.sx, 1.2f * c.sy));
    }
}
} // namespace

int harbour_actor_draws(const GameState &state, const HarbourView &v, HarbourDraw *out)
{
    static HarbourEnemyView en, was;
    List l{out};
    if (!harbour_enemy_view(&state, &en))
        return 0;
    was.count = 0;
    if (g_prev_game_state && g_render_alpha < 0.999f && g_prev_game_state->level_id == state.level_id)
        harbour_enemy_view(g_prev_game_state, &was);
    coins(l, v);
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
        const TreeObjFx &o = g_harbour_fx.actor[harbour_slot(it.id)];
        actor(l, it, at(it.x, it.y, it.sx, it.sy, it.rot, o.seen && o.flash_on));
    }
    for (const HarbourFx &f : g_harbour_fx.fx)
        if (f.kind != HarbourFx::OFF)
        {
            const float x = render_lerp_pos(f.px, f.x, g_render_alpha), y = render_lerp_pos(f.py, f.y, g_render_alpha);
            l.clip(f.clip, f.t, at(x, y, f.sx, f.sy, f.rot), f.variant);
        }
    std::stable_sort(out, out + l.n, [](const HarbourDraw &a, const HarbourDraw &b) {
        return a.layer != b.layer ? a.layer < b.layer : a.order < b.order;
    });
    return l.n;
}
