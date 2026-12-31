// Cala Maria (LEVEL_MERMAID) en PC y PSP, con los sprites de Steam.
#include "render_plane.h"
#include "render_mermaid_fx.h"
#include "render_mermaid_scenery.h"

namespace
{
using namespace mermaid_art;
constexpr plane_art::Clips PLANE = {PuffA, ShrinkFx, GrowFx, HitDust, HitSpark, ParrySpark,
                                    Bomb, BombBlast, BombDust, Magnet, MagnetZap, MagnetPop, MagnetTrailA,
                                    ExSpark, SmallDeathA};

// Entre dos cuadros de la simulacion: lo que se mueve se dibuja donde toca a esta altura del cuadro.
float smooth(MermaidView &v, const GameState &s)
{
    const float now = s.world_time;
    static MermaidView was; // 4 KB: fuera de la pila de la PSP
    if (!g_prev_game_state || g_render_alpha >= .999f || g_prev_game_state->level_id != s.level_id ||
        !mermaid_view(g_prev_game_state, &was))
        return now;
    const float before = g_prev_game_state->world_time;
    if (now <= before || now - before > .05f) return now;
    const float k = g_render_alpha;
    const auto mix = [k](float &value, float old) {
        if (std::abs(value - old) < 60) value = render_lerp_pos(old, value, k);
    };
    mix(v.cam_y, was.cam_y), mix(v.x, was.x), mix(v.y, was.y);
    mix(v.merdusa_x, was.merdusa_x), mix(v.head_x, was.head_x), mix(v.head_y, was.head_y);
    mix(v.body_x, was.body_x), mix(v.body_y, was.body_y), mix(v.coral_scroll, was.coral_scroll);
    mix(v.seahorse_x, was.seahorse_x), mix(v.seahorse_y, was.seahorse_y);
    mix(v.turtle_x, was.turtle_x), mix(v.turtle_y, was.turtle_y);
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
        MermaidPiece &p = v.pieces[i];
        const MermaidPiece *near = nullptr;
        float best = 60 * 60;
        for (int j = 0; j < was.n_pieces; ++j)
        {
            const MermaidPiece &q = was.pieces[j];
            const float d = (p.x - q.x) * (p.x - q.x) + (p.y - q.y) * (p.y - q.y);
            if (q.kind == p.kind && d < best) best = d, near = &q;
        }
        if (near) mix(p.x, near->x), mix(p.y, near->y);
    }
    return before + (now - before) * k;
}

// El destello del parry nace donde estaba lo que se golpeo.
void watch_parry(plane_art::Trail &trail, const isle2::Art &art, const GameState &s)
{
    static float last = 1;
    float now = 1;
    for (const Vfx &fx : s.vfx)
    {
        if (!fx.active || fx.kind != VFX_PARRY) continue;
        now = fx.anim_time;
        if (now < last) trail.parried(art, fx.x, fx.y);
    }
    last = now;
}

MermaidView g_drawn = {};
}

// La vista del ultimo cuadro dibujado: mermaid_stage.h prepara con ella las hojas que siguen.
const MermaidView &mermaid_drawn() { return g_drawn; }

// Aqui solo se decide el orden, el mismo de Unity: capas Background, Default, Enemies, Player, Map, Projectiles,
// Effects y Foreground, y dentro de cada una su sortingOrder.
void draw_mermaid_world(SDL_Renderer *r, const GameState &s, const Assets &assets)
{
    isle2::begin(r, s);
    MermaidView &v = g_drawn;
    if (!mermaid_view(&s, &v)) return;
    const float now = smooth(v, s);
    // la camara sube y baja con el avion; de lado solo tiembla
    g_cam_x = s.shake_x, g_cam_y = v.cam_y + s.shake_y;

    isle2::Art backdrop{r, assets.isle2_bg, mermaid_bg::clips, mermaid_bg::frames, now};
    isle2::Art art{r, assets.isle2, mermaid_art::clips, mermaid_art::frames, now};
    art.hit_tint = true;
    art.tint = {154, 244, 255, 160}; // `HitFlash.damageColor` de este nivel
    art.wash = .4f; // `mat_boss_screen_40`: la sirena, sus peces, la Medusa y sus invocaciones
#ifdef __PSP__
    backdrop.parts = mermaid_bg::parts, backdrop.first = mermaid_bg::first;
    art.parts = mermaid_art::parts, art.first = mermaid_art::first;
#endif
    const bool lit = isle2::flash_turn(s.enemy.hit_flash) > .083f && !v.dead;
    const bool cave_on = v.head_act != mermaid_cast::H_OFF;
    const float cave = cave_on && v.body_t >= mermaid_cast::PART_WAIT ? v.body_t - mermaid_cast::PART_WAIT : -1.f;

    static plane_art::Trail trail(PLANE);
    static mermaid_fx::Effects fx;
    trail.update(art, s, v.plane, now);
    watch_parry(trail, art, s);
    fx.update(v, now);

    const mermaid_scenery::Scenery scenery{backdrop, now, cave, v.coral_scroll, cave >= 0 ? now - cave : 1e9f};
    const mermaid_cast::Actors actors{art, v, lit, fx.beam_x, v.dead ? s.win_timer : -1.f};
    const mermaid_things::Things things{art, v};
    plane_art::Plane plane{art, assets, s, v.plane, PLANE, trail};
#ifdef __PSP__
    using namespace mermaid_plane;
    const auto atlas = [&](const auto &table, const SpriteFrame *cells) {
        return BlimpAtlas{assets.isle2, table, cells, int(sizeof table / sizeof *table)};
    };
    plane.main = atlas(main_clips, gu_mugman() ? mug_frames : main_frames);
    plane.extra = atlas(extra_clips, extra_frames);
    plane.parry = atlas(parry_clips, parry_frames);
#endif
    static constexpr int BEHIND[] = {0, 2, 1}, OVER[] = {7}, FRONT[] = {3, 4, 5, 6};

#ifdef __PSP__
    gu_group_hold(true); // el decorado va en muchos trozos: juntos, lo que tapan las paredes y los cuerpos no se pinta
#endif

    // Background
    scenery.sky();
    scenery.sea();
    fx.draw(art, mermaid_fx::FAR_SEA);
    scenery.sea_near();
    fx.draw(art, mermaid_fx::NEAR_SEA);
    actors.parts();
    if (cave >= 0) scenery.water_front_high(), scenery.water_front_low(); // `CheckParts`: `wave1` (FrontB)=100, `wave2` (FrontA)=101
    scenery.walls();
    scenery.coral_layer(-1);

    // Default
    things.ghost_tails();
    actors.hip_splashes();
    things.pillars();
    actors.beam();
    fx.draw(art, mermaid_fx::DEFAULT);
    things.skull_pops();
    plane.small_shots();

    // Enemies
    actors.eels(BEHIND, 3);
    fx.draw(art, mermaid_fx::BEHIND_BOSS);
    scenery.coral_layer(1); // Enemies:0, detras de Merdusa_Head (1), Eel 7 (10) y RightArm (99)
    actors.merdusa();
    actors.queen();
    actors.head();
    things.enemy_shots();
    actors.queen_over();
    actors.eels(OVER, 1);
    fx.draw(art, mermaid_fx::ENEMIES);
    actors.right_arm();
    fx.draw(art, mermaid_fx::OVER_BOSS);

#ifdef __PSP__
    gu_group_hold(false);
#endif

    // Player
    things.spray();
    fx.draw(art, mermaid_fx::PLAYER);
    if (!fx.stone_plane(art, v)) plane.body();
    fx.stone_debris(art, v);

    // Map y Projectiles
    scenery.coral_layer(3);
    things.projectiles();
    plane.shots();
    fx.draw(art, mermaid_fx::BUBBLES);
    things.skulls();
    fx.draw(art, mermaid_fx::PROJECTILES);

    // Effects
    things.queen_effects();
    things.cannon_blasts();
    things.puffer_poofs();
    plane.effects();
    fx.draw(art, mermaid_fx::EFFECTS);
    actors.wakes();
    fx.draw(art, mermaid_fx::CREST);

    // Foreground
    if (cave < 0) scenery.water_front_low();
    scenery.coral_layer(6);
    fx.draw(art, mermaid_fx::FOREGROUND);
    things.puffers();
    things.seahorse();
    things.cannonballs();
    actors.eels(FRONT, 4);
    things.turtle();
    fx.draw(art, mermaid_fx::BY_EELS);
    if (cave < 0) scenery.water_front_high();
    fx.draw(art, mermaid_fx::OVER_WATER);
    things.eel_shots();
    things.fish_front();
    fx.draw(art, mermaid_fx::TOPMOST);
    scenery.foreground();
    g_cam_zoom = 1.f;
}
