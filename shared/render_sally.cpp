// Sally Stageplay (LEVEL_SALLY): decorados, telones y orden de dibujo (capas y sortingOrder de Unity).
#include "explo_atlas.h"
#include "render.h"
#include "render_sally_cast.h"

namespace
{
enum class Set { Church, House, Nunnery, Purgatory, Finale };

// El telon baja, y a los 2.5 s empieza a subir (`curtainWaitTime`).
constexpr float HOLD = 2.5f, CURTAIN_UP = 800.f;

struct Scene
{
    Set set;
    float shut;   // telon: 0 = arriba, 1 = abajo
    float t;      // segundos desde que empezo a bajar (-1 = no hay cambio de decorado)
    bool cheering; // el publico ya no se sienta
};

float ease_linear(float k) { return k; }
float ease_in(float k) { return 1.f - std::cos(k * 1.5707963f); }
float ease_in_out(float k) { return .5f - .5f * std::cos(k * 3.1415927f); }

// Lo que falta por recorrer: el C# hace `Lerp(posicion actual, final, ease(t / total))` 24 veces por segundo.
float left(float t, float total, float (*ease)(float))
{
    float rest = 1.f;
    for (int i = 1; i <= int(std::min(t, total) * 24.f); ++i) rest *= 1.f - ease(std::min(1.f, i / (24.f * total)));
    return rest;
}

// Entre dos cuadros de la simulacion: lo que se mueve se dibuja donde toca a esta altura del cuadro.
void smooth(SallyView &v, const GameState &s)
{
    SallyView was;
    if (!g_prev_game_state || g_render_alpha >= .999f || g_prev_game_state->level_id != s.level_id ||
        !sally_view(g_prev_game_state, &was) || was.stage != v.stage)
        return;
    const float step = s.world_time - g_prev_game_state->world_time;
    if (step <= 0 || step > .05f) return;
    // un salto grande es otra cosa (se teletransporta, un hueco que se reutiliza): no se mezcla
    const auto mix = [](float &value, float old) {
        if (std::abs(value - old) < 39) value = render_lerp_pos(old, value, g_render_alpha);
    };
    if (v.clip == was.clip) mix(v.x, was.x), mix(v.y, was.y);
    mix(v.angel_x, was.angel_x), mix(v.angel_y, was.angel_y);
    mix(v.husband_x, was.husband_x), mix(v.husband_y, was.husband_y);
    mix(v.groom_x, was.groom_x), mix(v.sign_drop, was.sign_drop);
    for (int i = 0; i < 2; ++i) mix(v.cupid_y[i], was.cupid_y[i]);
    // las piezas no tienen nombre: la de la misma clase que estaba mas cerca es la misma
    for (int i = 0; i < v.n_pieces; ++i)
    {
        SallyPiece &p = v.pieces[i];
        const SallyPiece *near = nullptr;
        float best = 40 * 40;
        for (int j = 0; j < was.n_pieces; ++j)
        {
            const SallyPiece &q = was.pieces[j];
            const float d = (p.x - q.x) * (p.x - q.x) + (p.y - q.y) * (p.y - q.y);
            if (q.kind == p.kind && q.state == p.state && d < best) best = d, near = &q;
        }
        if (near) mix(p.x, near->x), mix(p.y, near->y);
    }
}

// Cambios de decorado de `SallyStagePlayLevelBackgroundHandler`.
Scene scene_of(const SallyView &v)
{
    const Set home = v.secret ? Set::Nunnery : Set::House;
    Scene s = {Set::Church, 0.f, -1.f, v.stage == 3};
    Set from = Set::Church, to = home;
    if (v.stage == 0)
    {
        // el nivel empieza con el telon abajo y el publico de pie
        s.t = HOLD + v.opening;
        s.shut = v.opening < 0.f ? 1.f : left(v.opening, 1.58f, ease_linear);
        return s;
    }
    if (v.stage == 1) s.t = v.moved ? HOLD - v.curtain : -1.f;
    else if (v.stage == 2) { s.t = v.stage_t - 2.f; from = home; to = Set::Purgatory; }
    else { s.t = v.stage_t; from = Set::Purgatory; to = Set::Finale; }
    s.set = s.t < HOLD ? from : to;
    if (s.t > 0.f) s.shut = s.t < HOLD ? 1.f - left(s.t, 1.58f, ease_linear) : left(s.t - HOLD, 1.58f, ease_linear);
    return s;
}

void layers(const sally_cast::Cast &c, int layer)
{
    for (const sally_bg::Layer &l : sally_bg::frame_layers)
        if (l.layer == layer) c.layer(l);
}

// Capas de un decorado con el suelo y sus actores metidos por `m_SortingOrder`.
template <size_t N, class F> void paint(const sally_cast::Cast &c, const sally_bg::Layer (&list)[N], F actor)
{
    const sally_bg::Layer *ground = sally_bg::frame_layers;
    size_t floor = 0;
    int order = 0;
    const auto upto = [&](int limit) {
        for (; order < limit; ++order)
        {
            for (; ground[floor].layer < 0 && ground[floor].order <= order; ++floor)
                c.layer(ground[floor]);
            actor(order);
        }
    };
    for (const sally_bg::Layer &l : list)
    {
        upto(l.order);
        c.layer(l);
    }
    upto(256);
}

// Las nubes de la iglesia cruzan despacio.
void clouds(const sally_cast::Cast &c)
{
    using namespace sally_bg;
    constexpr float SPAN = 1900.f;
    const struct { int shade, cloud; float x, y, speed; } list[] = {
        {CloudShade1, Cloud1, -265.f, 341.f, 14.f}, {CloudShade2, Cloud2, 78.f, 339.f, 22.f},
        {CloudShade3, Cloud3, 205.f, 358.f, 30.f},  {CloudShade1, Cloud1, 885.f, 341.f, 14.f},
        {CloudShade2, Cloud2, 1295.f, 339.f, 22.f}, {CloudShade3, Cloud3, 720.f, 358.f, 30.f}};
    for (const auto &l : list)
    {
        const float x = std::fmod(l.x + 950.f + c.clock * l.speed, SPAN) - 950.f;
        c.still(l.shade, x + 6.f, l.y - 17.f);
        c.still(l.cloud, x, l.y);
    }
}

// El novio: pasea, celebra, lo aplasta el candelabro o se casa.
void groom(const sally_cast::Cast &c, const SallyView &v, float wed, float x)
{
    using namespace sally_art;
    constexpr float Y = 103.4f, FLOOR_Y = -110.6f;
    if (v.chandelier_t >= 0.f)
    {
        const float crush = c.length(GroomCrush), t = v.chandelier_t - crush;
        if (t < 0.f) { c.draw(GroomCrush, x, Y, v.chandelier_t); return; }
        if (t >= c.length(Crushed)) c.loop(GroomShadow, x, FLOOR_Y);
        c.draw(Crushed, x, Y, t);
        if (t < c.length(Poof)) c.draw(Poof, x, FLOOR_Y, t);
        return;
    }
    const float tada = c.length(Tada);
    if (wed < 0.f && v.groom == 2) c.draw(GroomYay, x, Y, v.groom_t);
    else if (wed < 0.f && v.groom == 4) c.draw(GroomOhNo, x, Y, v.groom_t);
    else if (wed < 0.f) c.loop(GroomMove, x, Y, v.groom == 1);
    else if (wed < tada) c.draw(Tada, x, Y, wed);
    else if (wed < tada + 1.5f) c.loop(TadaLoop, x, Y);
    else c.draw(Drive, x, Y, wed - tada - 1.5f);
}

// El candelabro tiembla en cuanto se hunde un querubin (0.8 s) y mientras esten los dos abajo.
void chandelier(const sally_cast::Cast &c, const SallyView &v)
{
    constexpr float HANGS = 323.f, LANDS = -52.f, LOW = 400.f;
    float y = HANGS, x = 2.7f;
    if (v.chandelier_t > .75f) y += (LANDS - HANGS) * std::min(1.f, (v.chandelier_t - .75f) / .3f);
    const bool both = v.cupid_y[0] < LOW && v.cupid_y[1] < LOW;
    const bool shakes = v.chandelier_t < 0.f ? both || (v.warn_t >= 0.f && v.warn_t < .8f) : v.chandelier_t < .75f;
    if (shakes) { x += int(c.clock * 24.f) % 2 ? 4.f : -4.f; y -= int(c.clock * 24.f) % 3 * 2.f; }
    else if (v.warn_t >= 0.f && v.chandelier_t < 0.f) y -= 8.f; // queda vencido
    c.still(sally_bg::Chandelier, x, y);
}

// La iglesia. Al irse Sally llega el coche (`just_married_cr`) o ella encuentra al novio (`crying_cr`).
void church(const sally_cast::Cast &c, const SallyView &v)
{
    using namespace sally_art;
    constexpr float CAR = -1095.3f;
    const float before = v.moved ? v.curtain - HOLD : 99.f; // segundos hasta que baja el telon
    const float wed = v.moved && !v.secret ? c.length(Tada) + 4.f - before : -1.f;
    const float go = wed - c.length(Tada);
    // aplastado: antes corre al centro en .3 s
    float car = CAR, gx = v.groom_x * (v.chandelier_t < 0.f ? 1.f : std::max(0.f, 1.f - v.chandelier_t / .3f));
    if (go > 0.f) car = gx + (CAR - gx) * left(go, 1.5f, ease_in_out);
    if (go > 2.f)
    {
        const float away = (1140.f - car) * (1.f - left(go - 2.f, 2.f, ease_in));
        car += away;
        gx += away;
    }
    const float found = c.length(Run) + c.length(RunEnd) - before;
    // el cura se agacha al ver el coche o al novio aplastado
    const float gone = v.secret ? found : wed + .5f;

    paint(c, sally_bg::church_layers, [&](int order) {
        switch (order)
        {
        case 5: clouds(c); break;
        case 48:
            if (gone < 0.f) c.loop(Priest, -9.6f, 80.f);
            else if (gone < c.length(PriestGone)) c.draw(PriestGone, -9.6f, 80.f - 40.f * gone * gone, gone);
            break;
        case 55: groom(c, v, wed, gx); break;
        case 59: chandelier(c, v); break;
        case 60: if (go > 0.f) c.still(sally_bg::Car, car, -32.f); break;
        case 61:
            if (go > 0.f) c.loop(Wave, car - 147.f, 76.f);
            else if (v.secret && v.moved && found >= 0.f)
            {
                const float run = c.length(Run), end = run + c.length(RunEnd);
                if (found < run) c.draw(Run, 198.7f, 18.2f, found);
                else if (found < end) c.draw(RunEnd, 198.7f, 18.2f, found - run);
                else c.loop(Cry, 198.7f, 18.2f);
            }
            break;
        default: break;
        }
    });
}

// El novio o el cura se asoman por un lado cada tanto (`peek_cr`); al caer Sally se quedan llorando.
struct Peek { int side, up, grief; float x[2], y[2]; bool flip[2]; };

void peek(const sally_cast::Cast &c, const SallyView &v, const Peek &p)
{
    if (v.stage == 2) { c.loop(p.grief, p.x[0], p.y[0], p.flip[0]); return; }
    constexpr float EVERY = 14.f;
    const int turn = int(c.clock / EVERY), root = turn / 2 % 2, clip = turn % 2 || root ? p.side : p.up;
    const float t = c.clock - turn * EVERY - (EVERY - 4.f);
    if (t >= 0.f && t < c.length(clip)) c.draw(clip, p.x[root], p.y[root], t, p.flip[root]);
}

void backdrop(const sally_cast::Cast &c, const SallyView &v, Set set)
{
    using namespace sally_art;
    const Peek husband = {NailDiag, NailUp, NailCry, {484.6f, -410.9f}, {-4.4f, -36.f}, {false, true}};
    const Peek priest = {PriestSide, PriestUp, PriestShake, {-488.f, 595.f}, {-9.f, -14.f}, {true, false}};
    const auto windows = [&](bool front) { c.each([&](const SallyPiece &p) { c.window(p, front); }); };
    const auto none = [](int) {};
    switch (set)
    {
    case Set::Church: church(c, v); break;
    case Set::House:
        paint(c, sally_bg::house_layers, [&](int order) {
            if (order == 7) windows(false);
            else if (order == 14) peek(c, v, husband);
        });
        break;
    case Set::Nunnery:
        paint(c, sally_bg::nunnery_layers, [&](int order) {
            if (order == 7) windows(false);
            else if (order == 10) windows(true);
            else if (order == 29) peek(c, v, priest);
        });
        break;
    case Set::Purgatory: paint(c, sally_bg::purgatory_layers, none); break;
    case Set::Finale: paint(c, sally_bg::finale_layers, none); break;
    }
}

// El elenco entra a saludar en la fase 4, segun haya sobrevivido el novio, y se espanta cuando cae Sally.
void bows(const sally_cast::Cast &c, const SallyView &v, float since, const GameState &s)
{
    using namespace sally_art;
    if (v.stage != 3 || since < 0.f) return;
    // `BowingAnimation`: de 12 a 20 vueltas del cura y saludan todos a la vez
    constexpr float REST = 4.25f, TURN = 1.55f;
    const auto actor = [&](int enter, float x, float y) {
        const int boil = enter + 1, bow = enter + 2, shock = enter + 3;
        const float came = c.length(enter), t = std::fmod(std::max(0.f, since - 5.1f), REST + TURN) - REST;
        if (v.dead && s.win_timer < c.length(shock)) c.draw(shock, x, y, s.win_timer);
        else if (v.dead) c.loop(shock + 1, x, y);
        else if (since < came) c.draw(enter, x, y, since);
        else if (t >= 0.f && t < c.length(bow)) c.draw(bow, x, y, t);
        else c.loop(boil, x, y);
    };
    if (v.secret)
    {
        actor(PriestEnter, -91.1f, 24.4f);
        actor(NunEnter, 66.9f, 20.1f);
        return;
    }
    actor(PriestEnter, -152.f, 24.7f);
    actor(BoyEnter, -34.f, 22.2f);
    actor(FianceEnter, 78.f, 15.4f);
    actor(GirlEnter, 195.f, 21.8f);
}

// `SlideApplause`: el publico se levanta al bajar el telon y se sienta cuando sube, menos en el final.
void crowd(const sally_cast::Cast &c, const Scene &scene)
{
    constexpr float UP_Y = -321.f;
    float delay = .3f;
    for (const sally_bg::Layer &l : sally_bg::crowd_layers)
    {
        const auto slid = [&](float t) { return std::max(0.f, std::min(1.f, (t - delay) / .6f)); };
        const float up = slid(scene.t) - (scene.cheering ? 0.f : slid(scene.t - HOLD));
        if (up > 0.f) c.bg.at(l.clip, l.x, l.y + (UP_Y - l.y) * up, sally_bg::clip_scale[l.clip], c.clock);
        delay += .1f;
    }
}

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
}

void draw_sally_world(SDL_Renderer *r, const GameState &s, const Assets &assets)
{
    isle2::begin(r, s);
    SallyView v = {};
    if (!sally_view(&s, &v)) return;
    smooth(v, s);
    const float clock = s.world_time + s.win_timer;
    isle2::Art art{r, assets.isle2, sally_art::clips, sally_art::frames, clock};
    art.hit_tint = true;
    isle2::Art bg{r, assets.isle2_bg, sally_bg::clips, sally_bg::frames, clock};
#ifdef __PSP__
    art.parts = sally_art::parts, art.first = sally_art::first;
    bg.parts = sally_bg::parts, bg.first = sally_bg::first;
#endif
    const sally_cast::Cast c{art, bg, v, clock};

    const Scene scene = scene_of(v);
    backdrop(c, v, scene.set);
    // capa Default: telon, saludos, lo que cae detras, cortinas del marco, diosa (10) y novio (15)
    if (scene.shut > 0.f)
        for (const sally_bg::Layer &l : sally_bg::curtain_layers)
            c.still(l.clip, l.x, l.y + (1.f - scene.shut) * CURTAIN_UP);
    bows(c, v, scene.set == Set::Finale ? scene.t - HOLD : -1.f, s);
    c.jump_shadow();
    c.each([&](const SallyPiece &p) { c.under(p); });
    layers(c, 0);
    if (v.dead && v.stage == 3) c.birds(s.win_timer);
    c.goddess();
    c.husband();
    draw_player_shadow(r, s, assets.cuphead);
    c.sally();

    draw_vfx(r, s, assets, true);
    draw_player(r, s, assets.cuphead);
    for (int order = 0; order < sally_cast::ORDERS; ++order)
        c.each([&](const SallyPiece &p) { c.over(p, order); });
    draw_bullets(r, s, assets.cuphead);
    draw_vfx(r, s, assets, false);
    explosions(r, s, assets);
    c.sign();

    layers(c, 6);
    c.still(sally_bg::CupidLeft, -478.3f, v.cupid_y[0], -c.sway(7));
    c.still(sally_bg::CupidRight, 488.7f, v.cupid_y[1], -c.sway(6));
#ifndef __PSP__ // en la PSP seria una pantalla entera mas de transparencia
    c.still(sally_bg::Vignette, -10.f, 92.f);
#endif
    crowd(c, scene);
    c.each([&](const SallyPiece &p) { c.toss(p); });
}
