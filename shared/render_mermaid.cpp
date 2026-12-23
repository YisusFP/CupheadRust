// Cala Maria (LEVEL_MERMAID) en PC, con los sprites de Steam.
#include "explo_atlas.h"
#include "render_isle2_plane.h"
#include "render_mermaid_scenery.h"
#include "render_mermaid_things.h"

namespace
{
// Tras el K.O. el reloj del nivel ya no avanza, pero al acabar la tarjeta todo sigue moviendose.
float level_clock(const GameState &s) { return s.world_time + std::max(0.f, s.win_timer - WIN_KO_LEN); }

// Entre dos cuadros de la simulacion: lo que se mueve se dibuja donde toca a esta altura del cuadro.
float smooth(MermaidView &v, const GameState &s)
{
    const float now = level_clock(s);
    MermaidView was;
    if (!g_prev_game_state || g_render_alpha >= .999f || g_prev_game_state->level_id != s.level_id ||
        !mermaid_view(g_prev_game_state, &was))
        return now;
    const float before = level_clock(*g_prev_game_state);
    if (now <= before || now - before > .05f) return now;
    const float k = g_render_alpha;
    const auto mix = [k](float &value, float old) {
        if (std::abs(value - old) < 60) value = render_lerp_pos(old, value, k);
    };
    mix(v.x, was.x), mix(v.y, was.y);
    mix(v.merdusa_x, was.merdusa_x), mix(v.head_x, was.head_x), mix(v.head_y, was.head_y);
    mix(v.body_x, was.body_x), mix(v.body_y, was.body_y), mix(v.coral_scroll, was.coral_scroll);
    mix(v.seahorse_x, was.seahorse_x), mix(v.seahorse_y, was.seahorse_y);
    mix(v.turtle_x, was.turtle_x), mix(v.turtle_y, was.turtle_y);
    mix(v.plane_x, was.plane_x), mix(v.plane_y, was.plane_y);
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

// El avion compartido; petrificado se ve gris piedra.
void airplane(const isle2::Art &art, const Assets &assets, const GameState &s, const MermaidView &v, float now)
{
    const bool stone = v.stone > 0;
    const auto tint = [&](Uint8 c) {
        for (int i = 0; i < BLIMP_ATLAS_PAGES; ++i)
            if (assets.blimp[i].tex) SDL_SetTextureColorMod(assets.blimp[i].tex, c, c, c);
    };
    if (stone) tint(135);
    const bool blink = s.invuln_timer > 0 && v.stone <= 0;
    isle2::plane(art, assets, s, v, stone ? 0.f : now, blink, 34, mermaid_art::Bomb, mermaid_art::BombBlast,
                 mermaid_art::BombMagnet);
    if (stone) tint(255);
}
}

// Aqui solo se decide el orden, el mismo de Unity: capas Background, Default, Enemies, Player, Map, Projectiles,
// Effects y Foreground, y dentro de cada una su sortingOrder.
void draw_mermaid_world(SDL_Renderer *r, const GameState &s, const Assets &assets)
{
    isle2::begin(r, s);
    g_cam_x = s.shake_x; // la camara del nivel de avion no se mueve
    MermaidView v = {};
    if (!mermaid_view(&s, &v)) return;
    const float now = smooth(v, s);

    const isle2::Art backdrop{r, assets.isle2_bg, mermaid_bg::clips, mermaid_bg::frames, now};
    isle2::Art art{r, assets.isle2, mermaid_art::clips, mermaid_art::frames, now};
    art.hit_tint = true;
    const bool lit = s.enemy.hit_flash > .083f && !v.dead;
    const bool cave_on = v.head_act != mermaid_cast::H_OFF;
    const float cave = cave_on ? std::max(0.f, v.body_t - mermaid_cast::PART_WAIT) : -1.f;
    const mermaid_scenery::Scenery scenery{backdrop, now, cave, v.coral_scroll, cave_on ? now - v.body_t : 1e9f};
    const mermaid_cast::Actors actors{art, v, lit, v.dead ? s.win_timer : -1.f};
    const mermaid_things::Things things{art, v, lit};
    static constexpr int BEHIND[] = {0, 2, 1}, OVER[] = {7}, FRONT[] = {3, 4, 5, 6};

    // Background
    scenery.sky();
    scenery.sea();
    actors.parts();
    scenery.walls();
    scenery.coral_layer(-1);

    // Default
    actors.beam();
    things.pillars();

    // Enemies
    actors.eels(BEHIND, 3);
    actors.merdusa();
    actors.head();
    actors.eels(OVER, 1);
    actors.queen();
    things.enemy_shots();
    scenery.coral_layer(1);

    // Player
    things.spray();
    airplane(art, assets, s, v, now);
    draw_vfx(r, s, assets, true);

    // Map y Projectiles
    scenery.coral_layer(3);
    things.projectiles();
    draw_vfx(r, s, assets, false);

    // Effects
    things.queen_effects();
    things.cannon_blasts();
    const bool queen_up = v.queen_act != mermaid_cast::Q_GONE && v.queen_act != mermaid_cast::Q_FISH &&
                          (v.queen_act != mermaid_cast::Q_INTRO || v.act_t > 1.6f);
    if (queen_up) art.at(mermaid_art::Wake, v.x + 58, -235);
    if (v.queen_act == mermaid_cast::Q_IDLE) actors.splashes(v.x);
    if (v.merdusa_act != mermaid_cast::M_OFF) art.at(mermaid_art::Wake, v.merdusa_x + 58, -235);
    explosions(r, s, assets);

    // Foreground
    scenery.water_front_low();
    things.puffers();
    things.seahorse();
    scenery.coral_layer(6);
    things.cannonballs();
    actors.eels(FRONT, 4);
    things.turtle();
    scenery.water_front_high();
    things.eel_shots();
    scenery.foreground();
    g_cam_zoom = 1.f;
}
