#include "explo_atlas.h"
#include "render_mouse_cat.h"

namespace
{
// Tras el K.O. el reloj del nivel ya no avanza, pero al acabar la tarjeta todo sigue moviendose.
float level_clock(const GameState &s) { return s.world_time + std::max(0.f, s.win_timer - WIN_KO_LEN); }

// Entre dos cuadros de la simulacion: lo que se mueve se dibuja donde toca a esta altura del cuadro.
void smooth(MouseView &v, const GameState &s)
{
    MouseView was;
    if (!g_prev_game_state || g_render_alpha >= .999f || g_prev_game_state->level_id != s.level_id ||
        !mouse_view(g_prev_game_state, &was))
        return;
    const float step = level_clock(s) - level_clock(*g_prev_game_state);
    if (step <= 0 || step > .05f) return;
    const float k = g_render_alpha;
    // un salto grande es otra cosa (la lata que se voltea, una casilla que se reutiliza): no se mezcla
    const auto mix = [k](float &value, float old) {
        if (std::abs(value - old) < 39) value = render_lerp_pos(old, value, k);
    };
    if (v.can_scale == was.can_scale) mix(v.can_x, was.can_x);
    mix(v.catapult_y, was.catapult_y);
    if (v.stage >= 2 && was.stage >= 2)
    {
        mix(v.broken_x, was.broken_x), mix(v.rat_y, was.rat_y);
        for (int i = 0; i < 2; ++i) mix(v.flame_x[i], was.flame_x[i]), mix(v.flame_y[i], was.flame_y[i]);
    }
    if (v.paw_left == was.paw_left && std::abs(v.paw_x - was.paw_x) < 60) v.paw_x = was.paw_x + (v.paw_x - was.paw_x) * k;
    // los dibujos sueltos no tienen nombre: el de la misma clase que estaba mas cerca es el mismo
    for (int i = 0; i < v.n_sprites; ++i)
    {
        MouseSprite &p = v.sprites[i];
        const MouseSprite *near = nullptr;
        float best = 40 * 40;
        for (int j = 0; j < was.n_sprites; ++j)
        {
            const MouseSprite &q = was.sprites[j];
            const float d = (p.x - q.x) * (p.x - q.x) + (p.y - q.y) * (p.y - q.y);
            const bool same = q.kind == p.kind && (p.kind != MOUSE_SAW || q.variant == p.variant);
            if (same && d < best) best = d, near = &q;
        }
        if (near) mix(p.x, near->x), mix(p.y, near->y);
    }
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
        const SDL_Rect src{f.x, f.y, f.w, f.h};
        const SDL_FRect dst{to_screen_fx(fx.x) + f.ox, to_screen_fy(fx.y) + f.oy, float(f.w), float(f.h)};
        SDL_RenderCopyF(r, tex, &src, &dst);
    }
}
}

// Werner Werman. Aqui solo se decide el orden, el mismo de Unity: capas Background, Default, Enemies, Player,
// Projectiles, Effects y Foreground, y dentro de cada una su sortingOrder.
void draw_mouse_world(SDL_Renderer *r, const GameState &s, const Assets &assets)
{
    isle2::begin(r, s);
    MouseView v = {};
    if (!mouse_view(&s, &v)) return;
    smooth(v, s);

    isle2::Art art{r, assets.isle2, mouse_art::clips, mouse_art::frames, 0};
    art.hit_tint = true;
    isle2::Art backdrop{r, assets.isle2_bg, mouse_bg::clips, mouse_bg::frames, 0};
#ifdef __PSP__
    art.parts = mouse_art::parts, art.first = mouse_art::first;
    backdrop.parts = mouse_bg::parts, backdrop.first = mouse_bg::first;
#endif
    const bool lit = v.hit_flash > .083f;
    const mouse_stage::Stage stage{backdrop, art, v};
    const mouse_cast::Can can{art, v, lit};
    const mouse_cast::Tank tank{art, v, lit};
    const mouse_cast::Cat cat{art, v, lit};
    const mouse_cast::Props props{art, v, false};

    // Background
    stage.room();
    cat.draw();
    stage.peeking_cat();
    stage.wall();
    cat.blink();
    can.behind();
    stage.trinkets();

    // Default
    stage.floor_front();
    stage.wall_pieces();
    draw_player_shadow(r, s, assets.cuphead);
    props.springs();

    // Enemies
    props.ghosts();
    cat.fallen();
    stage.wall_burst();
    tank.cart();

    // Player
    draw_vfx(r, s, assets, true);
    draw_player(r, s, assets.cuphead);

    // Projectiles
    cat.paw();
    cat.front();
    props.fires();
    can.draw();
    tank.draw();
    can.boom();
    draw_bullets(r, s, assets.cuphead);
    props.shots();

    // Effects
    props.puffs();
    draw_vfx(r, s, assets, false);
    explosions(r, s, assets);

    // Foreground
    stage.foreground();
    props.saws();
}
