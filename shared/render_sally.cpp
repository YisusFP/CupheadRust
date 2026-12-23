// Sally Stageplay (LEVEL_SALLY) en PC: decorados, telones y orden de dibujo (capas y sortingOrder de Unity).
#include "explo_atlas.h"
#include "render.h"
#include "render_sally_cast.h"

namespace
{
enum class Set { Church, House, Nunnery, Purgatory, Finale };

// Cuanto del telon ya no llega: la iglesia se cierra mientras Sally se va (`CURTAIN` del nucleo).
constexpr float CURTAIN_MOVE = .6f, CURTAIN_HOLD = 2.5f, CHURCH_CLOSE = CURTAIN_HOLD + CURTAIN_MOVE;

// `t`: segundos desde que empieza a bajar. 0 = arriba, 1 = cerrado.
float closed(float t)
{
    if (t <= 0.f || t >= CHURCH_CLOSE + CURTAIN_MOVE) return 0.f;
    if (t < CURTAIN_MOVE) return t / CURTAIN_MOVE;
    return t < CHURCH_CLOSE ? 1.f : 1.f - (t - CHURCH_CLOSE) / CURTAIN_MOVE;
}

// Cambios de decorado de `SallyStagePlayLevelBackgroundHandler`.
Set scenery_of(const SallyView &v, float &curtain)
{
    const Set home = v.secret ? Set::Nunnery : Set::House;
    curtain = 0.f;
    if (v.stage == 0) return Set::Church;
    if (v.stage == 1)
    {
        if (!v.moved) return Set::Church;
        const float t = CHURCH_CLOSE + CURTAIN_MOVE - v.curtain;
        curtain = v.curtain > 0.f ? closed(t) : 0.f;
        return v.curtain > CHURCH_CLOSE ? Set::Church : home;
    }
    if (v.stage == 2)
    {
        curtain = closed(v.stage_t - 2.f);
        return v.stage_t < 2.f + CURTAIN_MOVE ? home : Set::Purgatory;
    }
    curtain = closed(v.stage_t);
    return v.stage_t < CURTAIN_MOVE ? Set::Purgatory : Set::Finale;
}

template <size_t N> void layers(const sally_cast::Cast &c, const sally_bg::Layer (&list)[N], bool front, float dy = 0)
{
    for (const sally_bg::Layer &l : list)
        if (bool(l.front) == front) c.still(l.clip, l.x, l.y + dy);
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

// La iglesia: cura, novio, candelabro y, al irse Sally, el coche o el disgusto.
void church(const sally_cast::Cast &c, const SallyView &v)
{
    using namespace sally_art;
    // las nubes van entre el cielo (primera capa) y la fachada de la iglesia
    bool sky = true;
    for (const sally_bg::Layer &l : sally_bg::church_layers)
    {
        c.still(l.clip, l.x, l.y);
        if (sky) clouds(c);
        sky = false;
    }
    c.loop(Priest, -9.6f, 80.f);

    // segundos desde que Sally salio
    const float total = (v.secret ? 315.f : 419.f) / 60.f;
    const float gone = v.stage == 1 && v.moved ? total - v.curtain : -1.f;
    const float gx = v.groom_x, gy = 103.4f;
    float chandelier = 323.f;
    if (v.chandelier_t >= 0.f)
    {
        const float fall = std::max(0.f, std::min(1.f, (v.chandelier_t - .75f) / .4f));
        chandelier += (-52.f - 323.f) * fall * fall;
    }
    if (v.chandelier_t >= 0.f)
    {
        const float land = 1.15f, crush = c.length(GroomCrush);
        if (v.chandelier_t < land) c.draw(GroomOhNo, gx, gy, v.chandelier_t);
        else if (v.chandelier_t < land + crush) c.draw(GroomCrush, gx, gy, v.chandelier_t - land);
        else c.draw(Crushed, gx, gy, v.chandelier_t - land - crush);
    }
    c.still(sally_bg::Chandelier, 2.7f, chandelier);
    if (v.chandelier_t >= 1.15f && v.chandelier_t < 1.15f + c.length(Poof))
        c.draw(Poof, gx, -110.6f, v.chandelier_t - 1.15f);

    if (v.secret)
    {
        if (gone >= 0.f && gone < 1.5f) c.draw(Cry, 198.7f, 18.2f, gone);
        else if (gone >= 1.5f) c.draw(Run, 198.7f - (gone - 1.5f) * 260.f, 18.2f, gone - 1.5f);
        return;
    }
    if (gone < .5f)
    {
        if (v.groom == 2) c.loop(GroomYay, gx, gy);
        else c.loop(GroomMove, gx, gy, v.groom == 1);
        return;
    }
    // el coche entra, recoge a los novios y se los lleva
    const float come = std::min(1.f, (gone - .5f) / 1.5f), leave = std::max(0.f, (gone - 2.5f) / .8f);
    const float car = -1095.f + (gx + 1095.f) * come + 1500.f * leave * leave;
    if (gone < 2.5f) c.loop(GroomYay, gx, gy);
    c.loop(Wave, car + 40.f, 18.f);
    if (gone >= 2.5f) c.loop(Drive, car, -32.f);
}

void backdrop(const sally_cast::Cast &c, const SallyView &v, Set set)
{
    using namespace sally_art;
    switch (set)
    {
    case Set::Church: church(c, v); break;
    case Set::House:
        layers(c, sally_bg::house_layers, false);
        c.loop(std::fmod(c.clock, 6.f) < 3.f ? int(NailDiag) : int(NailUp), 484.6f, -4.4f);
        break;
    case Set::Nunnery:
        layers(c, sally_bg::nunnery_layers, false);
        c.loop(std::fmod(c.clock, 7.f) < 3.5f ? int(PriestSide) : int(PriestUp), -488.f, -9.f, true);
        break;
    case Set::Purgatory: layers(c, sally_bg::purgatory_layers, false); break;
    case Set::Finale: layers(c, sally_bg::finale_layers, false); break;
    }
}

// El publico saluda al final segun haya sobrevivido el novio.
void bows(const sally_cast::Cast &c, const SallyView &v, const GameState &s)
{
    using namespace sally_art;
    if (!v.dead || s.win_timer < 1.f) return;
    if (v.secret)
    {
        c.loop(BowPriest, -91.1f, 24.4f);
        c.loop(BowNun, 66.9f, 20.1f);
        return;
    }
    c.loop(BowPriest, -152.f, 24.7f);
    c.loop(BowBoy, -34.f, 22.2f);
    c.loop(BowFiance, 78.f, 15.4f);
    c.loop(BowGirl, 195.f, 21.8f);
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
    const float clock = s.world_time + s.win_timer;
    isle2::Art art{r, assets.isle2, sally_art::clips, sally_art::frames, clock};
    art.hit_tint = true;
    const isle2::Art bg{r, assets.isle2_bg, sally_bg::clips, sally_bg::frames, clock};
    const sally_cast::Cast c{art, bg, v, clock};

    float curtain = 0.f;
    const Set set = scenery_of(v, curtain);
    backdrop(c, v, set);
    c.pieces(true); // bebes y monjas asoman de la fachada
    // el telon (Default) va detras de todo lo que se mueve
    if (curtain > 0.f) layers(c, sally_bg::curtain_layers, false, (1.f - curtain) * 720.f);
    layers(c, sally_bg::frame_layers, false);
    bows(c, v, s);

    c.sign();
    c.husband();
    c.goddess();
    draw_player_shadow(r, s, assets.cuphead);
    c.sally();

    draw_vfx(r, s, assets, true);
    draw_player(r, s, assets.cuphead);
    c.pieces(false);
    draw_bullets(r, s, assets.cuphead);
    draw_vfx(r, s, assets, false);
    explosions(r, s, assets);

    layers(c, sally_bg::frame_layers, true);
    c.still(sally_bg::CupidLeft, -478.3f, v.cupid_y[0]);
    c.still(sally_bg::CupidRight, 488.7f, v.cupid_y[1]);
    // el publico aplaude al cambiar de acto y al final
    const bool clap = v.dead || curtain > 0.f;
    for (const sally_bg::Layer &l : sally_bg::crowd_layers)
        bg.at(l.clip, l.x, l.y, sally_bg::clip_scale[l.clip], clap ? clock : 0.f);
}
