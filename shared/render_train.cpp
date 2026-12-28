// Phantom Express (LEVEL_TRAIN) en PC y PSP: el fondo que corre y el orden de dibujo (`sortingOrder` de la escena).
#include "explo_atlas.h"
#include "render_train_cast.h"

#ifdef __PSP__
void gu_hold_group(bool on); // platforms/psp/occlusion.h
#else
static void gu_hold_group(bool) {}
#endif

namespace
{
// Sigue corriendo tras el K.O., cuando el reloj del nivel ya se paro.
float level_clock(const GameState &s) { return s.world_time + std::max(0.f, s.win_timer - WIN_KO_LEN); }

// Entre dos cuadros de la simulacion: lo que se mueve se dibuja donde toca a esta altura del cuadro.
float smooth(TrainView &v, const GameState &s)
{
    const float now = level_clock(s);
    TrainView was;
    if (!g_prev_game_state || g_render_alpha >= .999f || g_prev_game_state->level_id != s.level_id ||
        !train_view(g_prev_game_state, &was))
        return now;
    const float before = level_clock(*g_prev_game_state);
    if (now <= before || now - before > .05f) return now;
    const float k = g_render_alpha;
    // un salto grande es otra cosa (un hueco que se vuelve a usar): no se mezcla
    const auto mix = [k](float &value, float old) {
        if (std::abs(value - old) < 60) value = render_lerp_pos(old, value, k);
    };
    mix(v.train_x, was.train_x), mix(v.engine_x, was.engine_x);
    mix(v.cart_x, was.cart_x), mix(v.cart_y, was.cart_y);
    for (uint8_t i = 0; i < v.n_pieces && i < was.n_pieces; ++i)
        if (v.pieces[i].kind == was.pieces[i].kind)
            mix(v.pieces[i].x, was.pieces[i].x), mix(v.pieces[i].y, was.pieces[i].y);
    return before + (now - before) * k;
}

// `ScrollingSprite`: cada capa corre a la izquierda y se repite con su ancho.
void layer(const isle2::Art &bg, const train_bg::Layer &l)
{
    const SpriteAnimDef &clip = bg.clips[l.clip];
    const float width = float(l.width);
    const float scroll = l.speed > 0 ? -std::fmod(bg.clock * l.speed, width) : 0.f;
    const int copies = l.speed > 0 ? int(640.f / width) + 2 : 0;
    for (int copy = -copies; copy <= copies; ++copy)
    {
        const float x = scroll + copy * width;
        for (int i = 0; i < clip.count; ++i)
        {
            const SpriteFrame &f = bg.frames[clip.start + i];
            if (x + f.ox + f.w < -700.f || x + f.ox > 700.f) continue;
            bg.at(l.clip, x, 0, 1, (i + .5f) / clip.fps);
        }
    }
}

// Las explosiones del K.O. que suelta el nucleo alrededor del jefe.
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
        const SDL_FRect dst{to_screen_fx(fx.x) + f.ox * zoom, to_screen_fy(fx.y) + f.oy * zoom, f.w * zoom,
                            f.h * zoom};
        SDL_RenderCopyF(r, tex, &src, &dst);
    }
}

// Segundos desde que entro el jefe que revienta los techos; negativo si no toca.
float roof_time(const train_draw::Cast &c)
{
    float t = -1;
    // solo la primera aparicion del esqueleto sale en x = -14
    c.each(train_draw::SKULL, [&](const TrainPiece &p) {
        if (p.state == train_draw::COMING && std::abs(p.vx + 14) < 1) t = p.t;
    });
    c.each(train_draw::GHOUL, [&](const TrainPiece &p) {
        if (p.state == train_draw::G_COMING) t = p.t;
        else if (p.state == train_draw::G_IDLE) t = p.t + 28.f / 60;
    });
    return t;
}
}

void draw_train_world(SDL_Renderer *r, const GameState &s, const Assets &assets)
{
    isle2::begin(r, s);
    TrainView v = {};
    if (!train_view(&s, &v)) return;
    const float now = smooth(v, s);
    const float offset = v.train_x - 455.f;

    isle2::Art art{r, assets.isle2, train_art::clips, train_art::frames, now};
    art.hit_tint = true;
    isle2::Art bg{r, assets.isle2_bg, train_bg::clips, train_bg::frames, now};
#ifdef __PSP__
    art.parts = train_art::parts, art.first = train_art::first;
    bg.parts = train_bg::parts, bg.first = train_bg::first;
#endif
    const train_draw::Cars cars{art, v, offset};
    const train_draw::Cast cast{art, v, offset};
    const bool train = v.stage < 3; // `engineBoss.StartBoss` apaga el tren

    // Background: paisaje, y las vias con lo que va entre ellas. En PSP todo espera hasta tener el tren delante: lo que
    // tapa no se pinta.
    gu_hold_group(true);
    for (const train_bg::Layer &l : train_bg::layers)
        if (l.order < 0) layer(bg, l);
    if (train) cars.backs();
    cast.engine_back();
    layer(bg, train_bg::layers[9]);
    cast.skeleton(false);
    cast.ghouls(false);
    cast.cannons();
    cast.engine();
    layer(bg, train_bg::layers[10]);
    if (train)
    {
        cars.engine();
        cars.body(false);
        cars.riders();
        cars.body(true);
    }
    cast.engine_front();
    cast.handcar();
    gu_hold_group(false);

    // Default y Enemies
    draw_player_shadow(r, s, assets.cuphead);
    cast.slap_dust(train_art::SlapFxBack);
    cast.engine_smoke();
    cast.specter();
    cast.ghouls(true);
    cast.bolts(false);

    // Player
    draw_vfx(r, s, assets, true);
    draw_player(r, s, assets.cuphead);

    // Projectiles
    cast.skeleton(true);
    cast.eyes();
    cast.shots();
    cast.ghosts();
    cast.pumpkins();
    draw_bullets(r, s, assets.cuphead);

    // Effects
    cast.slap_dust(train_art::SlapFx);
    cast.bolts(true);
    cast.cannon_smoke();
    if (train) cars.explosions(roof_time(cast));
    cast.effects();
    draw_vfx(r, s, assets, false);
    explosions(r, s, assets);
}
