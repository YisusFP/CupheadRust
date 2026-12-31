// Phear Lap (LEVEL_DICE_HORSE), minijefe de avion del Rey Dado, con los sprites de Steam.
#include "render_palace.h"
#include "render_dice_horse_cast.h"
#include "render_dice_horse_scenery.h"
#include "render_plane.h"

namespace
{
using namespace dice_horse_art;
constexpr plane_art::Clips PLANE = {PuffA, ShrinkFx, GrowFx, HitDust, HitSpark, ParrySpark,
                                    Bomb, BombBlast, BombDust, Magnet, MagnetZap, MagnetPop, MagnetTrailA,
                                    ExSpark, SmallDeathA};

// Entre dos cuadros de la simulacion: lo que se mueve se dibuja donde toca a esta altura del cuadro. `world_time` es el
// reloj de todo: se detiene con la tarjeta de K.O. y despues sigue.
float smooth(HorseView &v, const GameState &s)
{
    const float now = s.world_time;
#ifdef __PSP__ // alli se dibuja siempre el ultimo cuadro
    (void)v;
    return now;
#else
    static HorseView was;
    if (!g_prev_game_state || g_render_alpha >= .999f || g_prev_game_state->level_id != s.level_id ||
        !dice_horse_view(g_prev_game_state, &was))
        return now;
    const float before = g_prev_game_state->world_time;
    if (now <= before || now - before > .05f) return now;
    const float k = g_render_alpha;
    const auto mix = [k](float &value, float old) {
        if (std::abs(value - old) < 60) value = render_lerp_pos(old, value, k);
    };
    mix(v.plane.x, was.plane.x), mix(v.plane.y, was.plane.y);
    for (size_t i = 0; i < PLANE_MAX_SHOTS; ++i)
    {
        PlaneShot &p = v.plane.shots[i];
        const PlaneShot &q = was.plane.shots[i];
        if (p.kind == q.kind && p.t >= q.t) mix(p.x, q.x), mix(p.y, q.y);
    }
    // las piezas no tienen nombre: la de la misma clase y el mismo carril que estaba mas cerca es la misma
    for (int i = 0; i < v.n_pieces; ++i)
    {
        HorsePiece &p = v.pieces[i];
        const HorsePiece *near = nullptr;
        float best = 60 * 60;
        for (int j = 0; j < was.n_pieces; ++j)
        {
            const HorsePiece &q = was.pieces[j];
            const float d = (p.x - q.x) * (p.x - q.x) + (p.y - q.y) * (p.y - q.y);
            const bool same = q.kind == p.kind && q.lane == p.lane && (p.kind != dice_horse::piece::Shoe || q.look == p.look);
            if (same && d < best) best = d, near = &q;
        }
        if (near) mix(p.x, near->x), mix(p.y, near->y);
    }
    return before + (now - before) * k;
#endif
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
}

static HorseView g_drawn;
HorseView &dice_horse_drawn() { return g_drawn; } // platforms/psp/dice_horse_stage.h

// Aqui solo se decide el orden, el mismo de Unity: capas Background, Default, Enemies, Player, Projectiles, Effects y
// Foreground, y dentro de cada una su sortingOrder.
void draw_dice_horse(SDL_Renderer *r, const GameState &s, const Assets &assets)
{
    g_cam_x = s.cam_x + s.shake_x;
    g_cam_y = s.shake_y;
    g_cam_zoom = 1.f;
    still_camera();
    SDL_SetRenderDrawColor(r, 0, 0, 0, 255); // el fondo de la camara de la escena
    SDL_RenderClear(r);
    HorseView &v = g_drawn;
    if (!dice_horse_view(&s, &v)) return;

    static dice_horse_cast::Memory memory;
    memory.update(v, s.world_time);
    const float now = smooth(v, s);

    isle2::Art backdrop{r, assets.isle2_bg, dice_horse_bg::clips, dice_horse_bg::frames, now};
    isle2::Art art{r, assets.isle2, clips, frames, now};
    art.hit_tint = true;
    art.tint = {154, 244, 255, 160}; // `HitFlash.damageColor`, el mismo en el caballo y en los jinetes
#ifdef __PSP__ // sus hojas vienen en trozos
    backdrop.parts = dice_horse_bg::parts, backdrop.first = dice_horse_bg::first;
    art.parts = parts, art.first = first;
#endif

    static plane_art::Trail trail(PLANE);
    trail.update(art, s, v.plane, now);
    watch_parry(trail, art, s);
    plane_art::Plane plane{art, assets, s, v.plane, PLANE, trail};
#ifdef __PSP__
    using namespace dice_horse_plane;
    const auto atlas = [&](const auto &table, const SpriteFrame *cells) {
        return BlimpAtlas{assets.isle2, table, cells, int(sizeof table / sizeof *table)};
    };
    plane.main = atlas(main_clips, gu_mugman() ? mug_frames : main_frames);
    plane.extra = atlas(extra_clips, extra_frames);
    plane.parry = atlas(parry_clips, parry_frames);
#endif
    const dice_horse_scenery::Scenery scenery{backdrop, now};
    const dice_horse_cast::Cast cast{art, v, memory, s.world_time};

    scenery.draw(false);
    // Default: los que vuelven por el fondo (-100), regalos y balas encogidas (0) y el caballo (1)
    cast.riders(true);
    cast.gifts();
    plane.small_shots();
    cast.boss(s.enemy.hit_flash > .083f && !v.dead);
    // Enemies, Player, Projectiles y Effects
    cast.riders(false);
    plane.body();
    cast.shoes();
    plane.shots();
    plane.effects();
    scenery.draw(true);
}
