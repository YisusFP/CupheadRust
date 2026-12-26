#include "render_plane.h"
#include "render_wally_props.h"

namespace
{
using namespace cuckoo;
namespace bg = wally_bg;

constexpr plane_art::Clips PLANE = {PuffA, ShrinkFx, GrowFx, HitDust, HitSpark, ParrySpark,
                                    Bomb, Blast, BlastDust, Magnet, MagnetZap, MagnetPop, MagnetTrailA,
                                    ExSpark, SmallDeathA};

// ScrollingSprite: velocidad y ancho (sprite.bounds) de cada capa, partida en dos mitades en el atlas.
struct Scroll { int clip; float x, speed, width; };
constexpr Scroll SKY[] = {{bg::L8A, 0, 100, 2194}, {bg::L7A, 0, 300, 1896}, {bg::L6A, 0, 400, 1956},
                          {bg::L5A, 0, 500, 1962}, {bg::L4A, 0, 700, 3584}};
constexpr Scroll FRONT[] = {{bg::L3A, 0, 900, 1569}, {bg::L2A, -21, 1000, 2381}, {bg::L1A, 0, 1600, 4000}};

void scroll(const Art &b, const Scroll &l)
{
    const float x = l.x - std::fmod(b.clock * l.speed, l.width);
    for (int copy = -1; copy <= 1; ++copy)
        for (int half = 0; half < 2; ++half)
        {
            const SpriteFrame &f = b.frame(l.clip + half, 0, false);
            const float left = x + copy * l.width;
#ifdef __PSP__
            constexpr float lap = 0; // las hojas de PSP ya traen el principio de la copia vecina (pack_grim.py)
#else
            constexpr float lap = 2; // sin solape el filtrado deja ver una raya donde se unen las mitades
#endif
            if (left + f.ox < 700 && left + f.ox + f.w > -700)
                b.draw(f, left + f.ox, -float(f.oy), f.w + lap, f.h, false, 0, false, 0, 0);
        }
}

// Tras el K.O. el reloj del nivel ya no avanza, pero al acabar la tarjeta todo sigue moviendose.
float level_clock(const GameState &s) { return s.world_time + std::max(0.f, s.win_timer - WIN_KO_LEN); }

// Entre dos cuadros de la simulacion: lo que se mueve se dibuja donde toca a esta altura del cuadro. Devuelve el reloj.
float smooth(WallyView &v, const GameState &s)
{
    const float now = level_clock(s);
    WallyView was;
    if (!g_prev_game_state || g_render_alpha >= .999f || g_prev_game_state->level_id != s.level_id ||
        !wally_view(g_prev_game_state, &was))
        return now;
    const float before = level_clock(*g_prev_game_state);
    if (now <= before || now - before > .05f) return now;
    const float k = g_render_alpha, behind = (1 - k) / 60;
    const auto mix = [k](float &now, float before) { now = render_lerp_pos(before, now, k); };
    if (v.form == was.form) mix(v.x, was.x), mix(v.y, was.y);
    if (v.son == was.son) mix(v.son_x, was.son_x), mix(v.son_y, was.son_y);
    if (v.heart_on && was.heart_on) mix(v.heart_x, was.heart_x), mix(v.heart_y, was.heart_y);
    mix(v.plane.x, was.plane.x);
    mix(v.plane.y, was.plane.y);
    for (size_t i = 0; i < PLANE_MAX_SHOTS; ++i)
    {
        PlaneShot &p = v.plane.shots[i];
        const PlaneShot &q = was.plane.shots[i];
        if (p.kind == q.kind && p.t >= q.t) mix(p.x, q.x), mix(p.y, q.y);
    }
    for (int i = 0; i < v.n_pieces; ++i)
    {
        v.pieces[i].x -= v.pieces[i].vx * behind;
        v.pieces[i].y -= v.pieces[i].vy * behind;
    }
    return before + (now - before) * k;
}
}

// La vista del ultimo cuadro dibujado, para que la PSP prepare el siguiente sin volver a pedirla.
static WallyView drawn;
const WallyView &wally_drawn() { return drawn; }

// Wally Warbles. Aqui solo se decide el orden, el mismo de Unity: capas Background, Default, Enemies, Player,
// Projectiles, Effects y Foreground, y dentro de cada una su sortingOrder.
void draw_wally_world(SDL_Renderer *r, const GameState &s, const Assets &assets)
{
    isle2::begin(r, s);
    WallyView &v = drawn;
    if (!wally_view(&s, &v)) return;
    const float now = smooth(v, s);
    Art art{r, assets.isle2, clips, frames, now};
    art.hit_tint = true;
    Art scenery{r, assets.isle2_bg, bg::clips, bg::frames, now};
#ifdef __PSP__
    art.parts = parts, art.first = first;
    scenery.parts = bg::parts, scenery.first = bg::first;
#endif

    static plane_art::Trail trail(PLANE);
    static float last_parry = 1;
    trail.update(art, s, v.plane, now);
    float parry = 1;
    for (const Vfx &fx : s.vfx)
        if (fx.active && fx.kind == VFX_PARRY)
        {
            parry = fx.anim_time;
            if (parry < last_parry) trail.parried(art, fx.x, fx.y);
        }
    last_parry = parry;

    const Boss boss{art, v, v.hit_flash > .083f};
    const Props props{art, v};
    plane_art::Plane plane{art, assets, s, v.plane, PLANE, trail};
#ifdef __PSP__
    using namespace wally_plane;
    const auto atlas = [&](const auto &table, const SpriteFrame *cells) {
        return BlimpAtlas{assets.isle2, table, cells, int(sizeof table / sizeof *table)};
    };
    plane.main = atlas(main_clips, gu_mugman() ? mug_frames : main_frames);
    plane.extra = atlas(extra_clips, extra_frames);
    plane.parry = atlas(parry_clips, parry_frames);
#endif

    // Background
    for (const Scroll &l : SKY) scroll(scenery, l);

    // Default
    props.behind();
    plane.small_shots();

    // Enemies
    props.feathers();
    boss.son();
    boss.body();
    props.enemies();
    boss.heart();
    boss.nurses();
    props.garbage(false);

    // Player
    plane.body();

    // Projectiles
    props.garbage(true);
    props.shots();
    plane.shots();
    boss.beak();

    // Effects
    boss.spit();
    props.effects();
    plane.effects();

    // Foreground
    for (const Scroll &l : FRONT) scroll(scenery, l);
}
