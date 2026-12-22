#include "render_grim_props.h"

namespace
{
using namespace matchstick;

// ScrollingSprite: velocidad (positiva = hacia la izquierda) y ancho de cada capa, partida en dos si no cabe en una
// pagina. Las de noche llevan detras sus dos versiones de relampago, a media resolucion.
struct Scroll { int clip; float y, speed, width; };
constexpr Scroll SKY = {bg::SkyA, 0, -100, 1521}, NIGHT_SKY = {bg::NightSkyA, 0, -100, 2944};
constexpr Scroll FAR_5 = {bg::Far5A, 0, -85, 3308}, FAR_4 = {bg::Far4A, 0, -70, 2388}, FAR_3 = {bg::Far3A, 0, -55, 2445};
constexpr Scroll FAR_2 = {bg::Far2A, 0, -40, 1945}, FAR_1 = {bg::Far1A, 0, -20, 1565};
constexpr Scroll NIGHT_4 = {bg::NightFar4A, 152, -70, 2188}, NIGHT_5 = {bg::NightFar5A, 0, -85, 2188};
constexpr Scroll NEAR_3 = {bg::Near3A, 0, 70, 1513}, NIGHT_NEAR_3 = {bg::NightNear3A, 0, 70, 3308};
constexpr Scroll NEAR_2 = {bg::Near2A, 0, 200, 1561}, NIGHT_NEAR_2 = {bg::NightNear2A, 0, 200, 3308};
constexpr Scroll NEAR_1 = {bg::Near1A, 0, 400, 1381}, NIGHT_NEAR_1 = {bg::NightNear1A, 0, 400, 3308};

struct Scenery
{
    const Art &b;
    const GrimView &v;
    const Playback &fx;
    float run;    // segundos de desplazamiento a velocidad completa
    float day = 1, night = 0; // opacidad de cada juego de capas (DragonLevelBackgroundChange: 6 s)

    void behind() const
    {
        day_layer(SKY);
        night_layer(NIGHT_SKY);
        bolt(0);
        day_layer(FAR_5);
        night_layer(NIGHT_4);
        bolt(1);
        day_layer(FAR_4);
        night_layer(NIGHT_5);
        bolt(2);
        if (v.storm >= 0) return; // backgroundsToHide
        for (const Scroll &l : {FAR_3, FAR_2, FAR_1}) scroll(l, 1);
    }

    // 180 cuadros por vuelta, al reves y a 0.7 de velocidad. La version oscura entra en 3 s.
    void spire() const
    {
        const float frame = 180 - std::fmod(v.scroll * 12 * .7f, 180.f), t = std::min(frame, 179.99f) / 12;
        for (int band = 0; band < 4; ++band) b.at(bg::SpireA + band, 0, -45, 1, t);
        if (v.storm < 0) return;
        const float level = fx.flash() == Playback::FIRST ? .2f : fx.flash() == Playback::SECOND ? .1f : 1;
        for (int band = 0; band < 4; ++band)
        {
            const Tone tone(b, bg::DarkSpireA + band, t, level, v.storm / 3);
            b.at(bg::DarkSpireA + band, 0, -45, 1, t);
        }
    }

    // Background, 1400 a 1501: ya delante de la torre.
    void middle() const
    {
        day_layer(NEAR_3);
        night_layer(NIGHT_NEAR_3);
        rain(bg::RainBack);
    }

    void front() const
    {
        rain(bg::RainFront);
        day_layer(NEAR_2);
        night_layer(NIGHT_NEAR_2);
        day_layer(NEAR_1);
        night_layer(NIGHT_NEAR_1);
        rain(bg::RainNear);
    }

private:
    void day_layer(const Scroll &l) const
    {
        if (day > 0) scroll(l, day);
    }
    void night_layer(Scroll l) const
    {
        if (night <= 0) return;
        const int flash = fx.flash();
        l.clip += 2 * flash;
        scroll(l, night, flash ? 2.f : 1.f);
    }
    void bolt(int slot) const
    {
        if (v.storm >= 0) fx.bolt(b, slot);
    }
    void rain(int clip) const
    {
        if (v.storm < 0) return;
        const Tone tone(b, clip, b.clock, 1.f, v.storm / 3);
        b.at(clip, 0, 0, 2, b.clock);
    }

    void scroll(const Scroll &l, float alpha, float zoom = 1) const
    {
        const float x = -std::fmod(run * l.speed, l.width);
        for (int half = 0; half < 2; ++half)
        {
            const SpriteFrame &f = b.frame(l.clip + half, 0, false);
            if (f.w < 2) continue;
            const Tone tone(b, l.clip + half, 0, 1.f, alpha);
            const float left = f.ox * zoom, w = f.w * zoom;
            for (int copy = -1; copy <= 1; ++copy)
            {
                const float at = x + copy * l.width + left;
                if (at < 700 && at + w > -700) b.draw(f, at, l.y - f.oy * zoom, w, f.h * zoom, false, 0, false, 0, 0);
            }
        }
    }
};

// Tras el K.O. el reloj del nivel ya no avanza, pero al acabar la tarjeta todo sigue moviendose.
float level_clock(const GameState &s) { return s.world_time + std::max(0.f, s.win_timer - WIN_KO_LEN); }

// Entre dos cuadros de la simulacion: lo que se mueve se dibuja donde toca a esta altura del cuadro. Devuelve el reloj.
float smooth(GrimView &v, const GameState &s)
{
    const float now = level_clock(s);
    GrimView was;
    if (!g_prev_game_state || g_render_alpha >= .999f || g_prev_game_state->level_id != s.level_id ||
        !grim_view(g_prev_game_state, &was))
        return now;
    const float before = level_clock(*g_prev_game_state);
    if (now <= before || now - before > .05f) return now;
    const float k = g_render_alpha, behind = (1 - k) / 60;
    const auto mix = [k](float &now, float before) { now = render_lerp_pos(before, now, k); };
    if (v.stage == was.stage) mix(v.x, was.x), mix(v.y, was.y);
    if (v.dash_t >= 0 && was.dash_t >= 0) mix(v.dash_x, was.dash_x);
    if (v.scroll >= was.scroll) v.scroll = was.scroll + (v.scroll - was.scroll) * k;
    for (int i = 0; i < v.n_pieces; ++i)
    {
        GrimPiece &p = v.pieces[i];
        if (p.kind == GRIM_FIREBALL && p.state) continue;
        p.x -= p.vx * behind;
        p.y -= p.vy * behind;
        if (p.kind == GRIM_TAIL)
            for (int j = 0; j < was.n_pieces; ++j)
                if (was.pieces[j].kind == GRIM_TAIL && was.pieces[j].x == p.x) mix(p.y, was.pieces[j].y);
    }
    return before + (now - before) * k;
}

Light scene_light(const GrimView &v, Playback::Flash flash)
{
    Light l;
    if (v.storm < 0) return l;
    if (flash != Playback::DARK)
    {
        const bool first = flash == Playback::FIRST;
        l.boss = l.player = first ? .2f : .1f;
        for (Uint8 &c : l.cloud) c = first ? 0x19 : 0x0c;
        return l;
    }
    const float k = std::min(1.f, v.storm / 6);
    l.player = 1 - k * (1 - 0xd8 / 255.f);
    static const float CLOUD[3] = {0x9c, 0x9d, 0xa6};
    for (int i = 0; i < 3; ++i) l.cloud[i] = Uint8(255 - k * (255 - CLOUD[i]));
    return l;
}

// SetColor sobre todas las paginas de un actor compartido (jugador y balas).
template<size_t N> void shade(const Sprite (&pages)[N], float level)
{
    const Uint8 c = Uint8(255 * level);
    for (const Sprite &p : pages)
        if (p.tex) SDL_SetTextureColorMod(p.tex, c, c, c);
}
}

// Grim Matchstick. Aqui solo se decide el orden, el mismo de Unity: capas Background, Default, Player, Map,
// Projectiles, Effects y Foreground, y dentro de cada una su sortingOrder.
void draw_grim_world(SDL_Renderer *r, const GameState &s, const Assets &assets)
{
    isle2::begin(r, s);
    GrimView v = {};
    if (!grim_view(&s, &v)) return;
    const float now = smooth(v, s);
    Art art{r, assets.isle2, clips, frames, now};
    art.hit_tint = true;
    Art back{r, assets.isle2_bg, bg::clips, bg::frames, now};
    back.hit_tint = true;

    static Playback fx;
    fx.update(v, now);
    const Light light = scene_light(v, fx.flash());
    const float night = v.storm < 0 ? 0 : std::min(1.f, v.storm / 6);
    // antes de WALLOP el fondo ya corre, a la decima parte
    const Scenery scenery{back, v, fx, .1f * now + .9f * v.scroll, 1 - night, night};
    const Boss boss{art, back, v, light, v.hit_flash > .083f};
    const Props props{art, v, light};

    // Background
    scenery.behind();
    boss.dash();
    scenery.spire();
    scenery.middle();
    props.clouds();

    // Default
    props.behind();

    // Player
    shade(assets.cuphead, light.player);
    draw_vfx(r, s, assets, true);
    draw_player(r, s, assets.cuphead);
    props.cloud_tops();

    // Map
    boss.side_body();
    props.marchers();
    boss.side_front();

    // Projectiles
    boss.dragon();
    fx.meteor_smoke(art);
    props.shots();
    draw_bullets(r, s, assets.cuphead);
    shade(assets.cuphead, 1);

    // Effects
    boss.eyes();
    fx.eye_smoke(art);
    draw_vfx(r, s, assets, false);

    // Foreground
    scenery.front();
}
