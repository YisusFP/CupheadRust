// Dr. Kahl's Robot (`scene_level_robot`). Aqui solo se decide el orden, el mismo de Unity: capas Background,
// Default, Enemies, Player, Projectiles, Effects y Foreground.
#include <algorithm>
#include "render_plane.h"
#include "render_robot_foes.h"
#include "render_robot_scenery.h"

#ifdef __PSP__
void gu_hold_group(bool on); // platforms/psp/occlusion.h
#else
static void gu_hold_group(bool) {}
#endif

namespace
{
using namespace robot_draw;

constexpr plane_art::Clips PLANE = {art::PuffA,      art::ShrinkFx,    art::GrowFx,    art::HitDust,
                                    art::HitSpark,   art::ParrySpark,  art::PlaneBomb, art::Blast,
                                    art::BlastDust,  art::PlaneMagnet, art::MagnetZap, art::MagnetPop,
                                    art::MagnetTrailA, art::ExSpark,    art::SmallDeathA};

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
    mix(v.cam_y, was.cam_y), mix(v.root_x, was.root_x), mix(v.head_x, was.head_x), mix(v.head_y, was.head_y);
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

// La vista del ultimo cuadro dibujado, para que la PSP prepare el siguiente sin volver a pedirla.
static RobotView drawn;
const RobotView &robot_drawn() { return drawn; }

void draw_robot_world(SDL_Renderer *r, const GameState &s, const Assets &assets)
{
    isle2::begin(r, s);
    RobotView &v = drawn;
    if (!robot_view(&s, &v)) return;
    const float now = smooth(v, s);
    // La camara sube y baja un poco con el avion (`CupheadLevelCamera`, modo `Relative`).
    g_cam_y = v.cam_y + s.shake_y;
#ifdef __PSP__
    g_cam_y = std::max(-24.f, std::min(24.f, g_cam_y)); // las hojas de PSP acaban ahi (TOP en pack_robot.py)
#endif
    isle2::Art actors{r, assets.isle2, art::clips, art::frames, now};
    actors.hit_tint = true;
    actors.tint = {154, 244, 255, 160}; // `HitFlash.damageColor` de este nivel
    isle2::Art scenery{r, assets.isle2_bg, bg::clips, bg::frames, now};
#ifdef __PSP__
    actors.parts = art::parts, actors.first = art::first;
    scenery.parts = bg::parts, scenery.first = bg::first;
#endif

    static plane_art::Trail trail(PLANE);
    static Wrecks wrecks;
    static float last_parry = 1;
    trail.update(actors, s, v.plane, now);
    wrecks.update(v);
    float parry = 1;
    for (const Vfx &fx : s.vfx)
        if (fx.active && fx.kind == VFX_PARRY)
        {
            parry = fx.anim_time;
            if (parry < last_parry) trail.parried(actors, fx.x, fx.y);
        }
    last_parry = parry;

    const float glow = s.enemy.hit_flash;
    const Giant giant{actors, v, glow, intro_clock(s, v)};
    const Foes foes{actors, v, glow};
    plane_art::Plane plane{actors, assets, s, v.plane, PLANE, trail};
#ifdef __PSP__
    using namespace robot_plane;
    const auto atlas = [&](const auto &table, const SpriteFrame *cells) {
        return BlimpAtlas{assets.isle2, table, cells, int(sizeof table / sizeof *table)};
    };
    plane.main = atlas(main_clips, gu_mugman() ? mug_frames : main_frames);
    plane.extra = atlas(extra_clips, extra_frames);
    plane.parry = atlas(parry_clips, parry_frames);
#endif

    // Background. En PSP todo espera hasta tener el robot delante: lo que tapa no se pinta.
    gu_hold_group(true);
    backdrop(scenery);

    // Default
    if (v.stage == ROBOT_GIANT && giant.walking()) giant.behind();
    foes.behind();
    wrecks.pieces(actors, v.frame);
    plane.small_shots();

    // Enemies
    if (v.stage <= ROBOT_FALLING) giant.back();
    foes.enemies();
    foes.arms();
    if (v.stage <= ROBOT_FALLING) giant.front();
    foes.head();
    gu_hold_group(false);
    foes.inventor();
    foes.gems();

    // Player
    plane.body();

    // Projectiles
    foes.projectiles();
    plane.shots();

    // Effects
    wrecks.smoke(actors, v.frame);
    if (v.stage <= ROBOT_FALLING) giant.effects();
    foes.inventor_glow();
    plane.effects();

    // Foreground
    foreground(scenery);
}
