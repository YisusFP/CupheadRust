// Dr. Kahl's Robot (`scene_level_robot`). Aqui solo se decide el orden, el mismo de Unity: capas Background,
// Default, Enemies, Player, Projectiles, Effects y Foreground.
#include "render_plane.h"
#include "render_robot_foes.h"
#include "render_robot_scenery.h"

namespace
{
using namespace robot_draw;

constexpr plane_art::Clips PLANE = {art::PuffA,      art::ShrinkFx,    art::GrowFx,    art::HitDust,
                                    art::HitSpark,   art::ParrySpark,  art::PlaneBomb, art::Blast,
                                    art::BlastDust,  art::PlaneMagnet, art::MagnetZap, art::MagnetPop,
                                    art::MagnetTrailA};

// Tras el K.O. el reloj del nivel ya no avanza, pero al acabar la tarjeta todo sigue moviendose.
float level_clock(const GameState &s) { return s.world_time + std::max(0.f, s.win_timer - WIN_KO_LEN); }

// Entre dos cuadros de la simulacion: lo que se mueve se dibuja donde toca a esta altura del cuadro.
float smooth(RobotView &v, const GameState &s)
{
    const float now = level_clock(s);
    RobotView was;
    if (!g_prev_game_state || g_render_alpha >= .999f || g_prev_game_state->level_id != s.level_id ||
        !robot_view(g_prev_game_state, &was))
        return now;
    const float before = level_clock(*g_prev_game_state);
    if (now <= before || now - before > .05f) return now;
    const float k = g_render_alpha;
    const auto mix = [k](float &value, float old) {
        if (std::abs(value - old) < 40) value = render_lerp_pos(old, value, k);
    };
    mix(v.root_x, was.root_x), mix(v.head_x, was.head_x), mix(v.head_y, was.head_y);
    mix(v.heli_x, was.heli_x), mix(v.heli_y, was.heli_y), mix(v.arms_x, was.arms_x), mix(v.arms_y, was.arms_y);
    mix(v.plane.x, was.plane.x), mix(v.plane.y, was.plane.y);
    for (size_t i = 0; i < PLANE_MAX_SHOTS; ++i)
    {
        PlaneShot &p = v.plane.shots[i];
        const PlaneShot &q = was.plane.shots[i];
        if (p.kind == q.kind && p.t >= q.t) mix(p.x, q.x), mix(p.y, q.y);
    }
    // las piezas no tienen nombre: la de la misma clase que estaba mas cerca es la misma
    for (int i = 0; i < v.n_pieces; ++i)
    {
        RobotPiece &p = v.pieces[i];
        const RobotPiece *closest = nullptr;
        float best = 40 * 40;
        for (int j = 0; j < was.n_pieces; ++j)
        {
            const RobotPiece &q = was.pieces[j];
            const float d = (p.x - q.x) * (p.x - q.x) + (p.y - q.y) * (p.y - q.y);
            if (q.kind == p.kind && d < best) best = d, closest = &q;
        }
        if (closest) mix(p.x, closest->x), mix(p.y, closest->y);
    }
    return before + (now - before) * k;
}
}

void draw_robot_world(SDL_Renderer *r, const GameState &s, const Assets &assets)
{
    isle2::begin(r, s);
    RobotView v = {};
    if (!robot_view(&s, &v)) return;
    const float now = smooth(v, s);
    isle2::Art art_{r, assets.isle2, art::clips, art::frames, now};
    art_.hit_tint = true;
    const isle2::Art scenery{r, assets.isle2_bg, bg::clips, bg::frames, now};

    static plane_art::Trail trail(PLANE);
    static Wrecks wrecks;
    static float last_parry = 1;
    trail.update(art_, v.plane, now);
    wrecks.update(v);
    float parry = 1;
    for (const Vfx &fx : s.vfx)
        if (fx.active && fx.kind == VFX_PARRY)
        {
            parry = fx.anim_time;
            if (parry < last_parry) trail.parried(art_, fx.x, fx.y);
        }
    last_parry = parry;

    const bool lit = s.enemy.hit_flash > .083f;
    const Giant giant{art_, v, lit, s.world_time};
    const Foes foes{art_, v, lit};
    const plane_art::Plane plane{art_, assets, s, v.plane, PLANE, trail};

    // Background
    backdrop(scenery);

    // Default
    if (v.stage == ROBOT_GIANT) giant.behind();
    foes.behind();
    plane.small_shots();

    // Enemies
    if (v.stage == ROBOT_GIANT) giant.draw();
    foes.head();
    foes.inventor();
    foes.arms();
    foes.enemies();

    // Player
    plane.body();

    // Projectiles
    foes.projectiles();
    plane.shots();

    // Effects
    wrecks.draw(art_, v.frame);
    if (v.stage == ROBOT_GIANT) giant.effects();
    plane.effects();

    // Foreground
    foreground(scenery);
}
