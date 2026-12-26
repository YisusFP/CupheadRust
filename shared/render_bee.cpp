#include "explo_atlas.h"
#include "render_bee_plane.h"
#include "render_bee_scenery.h"

namespace
{
// Tras el K.O. el reloj del nivel ya no avanza, pero al acabar la tarjeta todo sigue moviendose.
float level_clock(const GameState &s) { return s.world_time + std::max(0.f, s.win_timer - WIN_KO_LEN); }

// Entre dos cuadros de la simulacion: lo que se mueve se dibuja donde toca a esta altura del cuadro. Devuelve el reloj.
float smooth(BeeView &v, const GameState &s)
{
    const float now = level_clock(s);
    BeeView was;
    if (!g_prev_game_state || g_render_alpha >= .999f || g_prev_game_state->level_id != s.level_id ||
        !bee_view(g_prev_game_state, &was))
        return now;
    const float before = level_clock(*g_prev_game_state);
    if (now <= before || now - before > .05f) return now;
    const float k = g_render_alpha;
    // un salto grande es otra cosa (vuelta del fondo, fila que renace): no se mezcla
    const auto mix = [k](float &value, float old, float limit = 40) {
        if (std::abs(value - old) < limit) value = render_lerp_pos(old, value, k);
    };
    mix(v.guard_x, was.guard_x), mix(v.guard_y, was.guard_y);
    if (v.queen_act == was.queen_act) mix(v.queen_x, was.queen_x), mix(v.queen_y, was.queen_y, 60); // cae a 43 por cuadro
    mix(v.body_y, was.body_y), mix(v.head_y, was.head_y);
    mix(v.plane_x, was.plane_x), mix(v.plane_y, was.plane_y);
    mix(v.travel, was.travel), mix(v.mid_y, was.mid_y);
    for (int g = 0; g < int(BEE_HIVE_GROUPS); ++g) mix(v.hive_y[g], was.hive_y[g]);
    for (int i = 0; i < v.n_platforms; ++i)
        for (int j = 0; j < was.n_platforms; ++j)
            if (v.platforms[i].x == was.platforms[j].x && std::abs(v.platforms[i].y - was.platforms[j].y) < 20)
                mix(v.platforms[i].y, was.platforms[j].y);
    // las piezas no tienen nombre: la de la misma clase que estaba mas cerca es la misma
    for (int i = 0; i < v.n_pieces; ++i)
    {
        BeePiece &p = v.pieces[i];
        const BeePiece *near = nullptr;
        float best = 40 * 40;
        for (int j = 0; j < was.n_pieces; ++j)
        {
            const BeePiece &q = was.pieces[j];
            const float d = (p.x - q.x) * (p.x - q.x) + (p.y - q.y) * (p.y - q.y);
            if (q.kind == p.kind && d < best) best = d, near = &q;
        }
        if (near) mix(p.x, near->x), mix(p.y, near->y);
    }
    return before + (now - before) * k;
}

// Las explosiones del K.O. que suelta el core alrededor del jefe (Effects).
void explosions(SDL_Renderer *r, const GameState &s, const Assets &assets)
{
    for (const Vfx &fx : s.vfx)
    {
        if (!fx.active || fx.kind != VFX_BOSS_EXPLO) continue;
        const SpriteAnimDef &anim = EXPLO_ANIMS[BOSS_EXPLO];
        const SpriteFrame &f = EXPLO_FRAMES[anim.start + pick_anim_frame(anim, fx.anim_time, false)];
        SDL_Texture *tex = assets.explo[f.page].tex;
        if (!tex) continue;
        const float zoom = (fx.variant == 1 ? .55f : 1.f) * g_cam_zoom;
        const SDL_Rect src{f.x, f.y, f.w, f.h};
        const SDL_FRect dst{to_screen_fx(fx.x) + f.ox * zoom, to_screen_fy(fx.y) + f.oy * zoom, f.w * zoom, f.h * zoom};
        SDL_RenderCopyF(r, tex, &src, &dst);
    }
}
}

// Rumor Honeybottoms. Aqui solo se decide el orden, el mismo de Unity: capas Background, Default, Enemies, Player,
// Projectiles, Effects y Foreground, y dentro de cada una su sortingOrder.
void draw_bee_world(SDL_Renderer *r, const GameState &s, const Assets &assets)
{
    isle2::begin(r, s);
    BeeView v = {};
    if (!bee_view(&s, &v)) return;
    const float now = smooth(v, s);
    // al transformarse la reina, con la miel ya abajo, la camara se aleja un 3 %: `change_zoom_cr` acerca el zoom a su
    // destino una parte cada vez mayor en cada cuadro
    float zoomed = v.plane_flight ? 1.f : 0.f;
    if (v.queen_act == bee_cast::MORPH && v.queen_t > bee_cast::ZOOM_AT)
    {
        const float t = float(v.queen_t - bee_cast::ZOOM_AT);
        zoomed = 1.f - std::exp(-t * t / 240.f);
    }
    g_cam_zoom = 1.f - .03f * zoomed;

    isle2::Art art{r, assets.isle2, bee_art::clips, bee_art::frames, now};
    art.hit_tint = true;
    isle2::Art backdrop{r, assets.isle2_bg, bee_bg::clips, bee_bg::frames, now};
#ifdef __PSP__
    art.parts = bee_art::parts, art.first = bee_art::first;
    backdrop.parts = bee_bg::parts, backdrop.first = bee_bg::first;
#endif
    const bee_stage::Stage stage{backdrop, v};
    const bool lit = s.enemy.hit_flash > .083f;
    const bee_cast::Actors actors{art, s, v, lit};
    const bee_cast::Airplane airplane{art, v, now, lit};

    // Background
    stage.behind();

    // Default
    stage.platforms();
    actors.low();
    actors.jets();
    actors.puffs();
    actors.hand();
    draw_player_shadow(r, s, assets.cuphead);

    // Enemies
    actors.guard();
    actors.grunts();
    actors.intro();
    actors.queen();

    // Player
    draw_vfx(r, s, assets, true);
    draw_player(r, s, assets.cuphead);
    airplane.draw();
    actors.morph();

    // Projectiles
    actors.trails();
    draw_bullets(r, s, assets.cuphead);
    actors.shots();

    // Effects
    actors.bursts();
    draw_vfx(r, s, assets, false);
    explosions(r, s, assets);

    // Foreground
    actors.wand();
    stage.foreground(now);

    g_cam_zoom = 1.f;
}
