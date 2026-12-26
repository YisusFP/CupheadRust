#pragma once
// Sally Stageplay: que animacion toca cada actor segun lo que dice el nucleo (`SallyView`).
// Posiciones de `scene_level_sally_stage_play`; tiempos de `SallyStagePlayLevel*.cs` y sus `.anim`.
#include "render_isle2.h"
#include "sally_art.h"

namespace sally_cast
{
// `core/src/levels/sally/anim.rs` (`C_*`), en el mismo orden.
constexpr int CLIP_UP = 2, CLIP_LAND = 6, CLIP_LAND_TURN = 7, CLIP_TP_LOOP = 16, CLIP_WAIT = 20, CLIP_INTRO = 21;
constexpr int ORDERS = 7;
enum Piece { P_NONE, P_FAN, P_HEART, P_MOUSE, P_BOTTLE, P_RULER, P_BOLT, P_ROSE, P_METEOR, P_STAR, P_WAVE,
             P_CHERUB, P_WHEEL, P_BROLLY, P_WINDOW, P_BURST, P_DEBRIS };
// Que se rompio (`P_BURST`).
enum { BROKEN_BOTTLE, BROKEN_RULER, BROKEN_PINK, BROKEN_MOUSE };
constexpr float FLOOR_Y = -247.f;

struct Cast
{
    isle2::Art art, bg;
    const SallyView &v;
    float clock;

    void draw(int clip, float x, float y, float t, bool flip = false, bool flash = false, float angle = 0) const
    {
        const float scale = sally_art::clip_scale[clip];
        art.at(clip, x, y, flip ? -scale : scale, std::max(0.f, t), flash, angle, scale);
    }
    void loop(int clip, float x, float y, bool flip = false, float angle = 0) const
    {
        draw(clip, x, y, clock, flip, false, angle);
    }
    void still(int clip, float x, float y, float angle = 0) const
    {
        bg.at(clip, x, y, sally_bg::clip_scale[clip], 0.f, false, angle);
    }
    // `swing_cr`: 3 grados a cada lado, hasta 6.6 cuando el candelabro sacude el teatro. La mitad empieza al reves.
    float sway(int swing) const
    {
        const float t = v.chandelier_t - 1.05f;
        const float reach = t < 0.f ? 3.f : t < .4f ? 3.f + 9.f * t : std::max(3.f, 6.6f - 3.f * (t - .4f));
        return std::sin(clock) * (swing % 2 ? reach : -reach);
    }
    // Una capa del decorado con lo que la mueve.
    void layer(const sally_bg::Layer &l) const
    {
        const float bob = .5f - .5f * std::cos(clock * 1.5707963f); // luna: sube y baja en 4 s
        switch (l.move)
        {
        case 0: still(l.clip, l.x, l.y); return;
        case sally_bg::MOON: still(l.clip, l.x, l.y - 25.5f * bob); return;
        case sally_bg::MOON_SHADE: still(l.clip, l.x - 2.5f * bob, l.y - 14.6f * bob); return;
        case sally_bg::FLICKER_A: flicker(l, 0.f); return;
        case sally_bg::FLICKER_B: flicker(l, 7.f); return;
        default: break;
        }
        const sally_bg::Swing &pin = sally_bg::swings[l.move - 1];
        const float angle = sway(l.move), a = angle * .0174533f, dx = l.x - pin.x, dy = l.y - pin.y;
        still(l.clip, pin.x + dx * std::cos(a) - dy * std::sin(a), pin.y + dx * std::sin(a) + dy * std::cos(a), -angle);
    }
    // `flicker_cr`: dos parpadeos de 0.6 s cada tanto.
    void flicker(const sally_bg::Layer &l, float late) const
    {
        const float t = std::fmod(clock + late, 16.f) - 14.8f;
        const float k = t < 0.f ? 1.f : std::abs(1.f - std::fmod(t, .6f) / .3f);
        SDL_Texture *tex = bg.pages[bg.frame(l.clip, 0.f, false).page].tex;
        if (!tex) return;
        SDL_SetTextureAlphaMod(tex, Uint8(k * 255.f));
        still(l.clip, l.x, l.y);
        SDL_SetTextureAlphaMod(tex, 255);
    }
    bool lit() const { return v.hit_flash > .083f; }
    float length(int clip) const { return sally_art::clips[clip].count / sally_art::clips[clip].fps; }

    // Fases 1 y 2. Los dibujos miran a la izquierda.
    void sally() const
    {
        using namespace sally_art;
        if (!v.sally_visible) return;
        const bool flip = v.face > 0.f;
        if (v.stage >= 2) // cae con las cuerdas del titere
        {
            const float intro = length(Die2Start);
            const bool start = v.stage_t < intro;
            draw(start ? int(Die2Ropes) : int(Die2Hang), v.x, v.y, v.stage_t, flip);
            draw(start ? int(Die2Start) : int(Die2), v.x, v.y, v.stage_t, flip);
            return;
        }
        static constexpr int CLIPS[] = {Idle, TakeOff, Up, RollTrans, Roll, Fall, Land, LandTurn, Dive, Kiss,
                                        UmbIntro, UmbStart, UmbSpin, UmbEnd, TpOut, TpIn, TpLoop, TpEnd, TpOut,
                                        Intro2, IntroWait, Intro1};
        int clip = CLIPS[v.clip <= CLIP_INTRO ? v.clip : 0];
        float t = v.clip_t;
        if (clip == Dive)
        {
            if (t < length(DiveStart)) clip = DiveStart;
            else t -= length(DiveStart);
        }
        if (v.clip == CLIP_TP_LOOP) t = clock;
        draw(clip, v.x, v.y, t, flip, lit());
        if (v.clip == CLIP_INTRO) draw(IntroTop, v.x, v.y, t, flip); // jirones del vestido
    }

    // `shadow_cr`: al saltar se encoge la sombra que dejo en el piso y al caer aparece.
    void jump_shadow() const
    {
        using namespace sally_art;
        if (!v.sally_visible || v.stage >= 2) return;
        const bool up = v.clip == CLIP_UP, down = v.clip == CLIP_LAND || v.clip == CLIP_LAND_TURN;
        const int clip = up ? ShadowOut : ShadowIn;
        if ((up || down) && v.clip_t < length(clip)) draw(clip, v.x, FLOOR_Y, v.clip_t);
    }

    // `birds_death_cr`: los pajaros suben a dar vueltas sobre el angel vencido.
    void birds(float t) const
    {
        using namespace sally_art;
        static constexpr float AT[][2] = {{0, -2.5f}, {-7.9f, -1.3f}, {-16.5f, -13.3f}, {-7.9f, -18.8f}, {-7.9f, -18.8f}};
        float left = 1.f; // `Lerp` desde donde va, 60 veces por segundo
        for (int i = 1; i <= int(std::min(t, 2.f) * 60.f); ++i) left *= .5f + .5f * std::cos(i * 3.1415927f / 120.f);
        const float y = v.angel_y + 34.f + 364.f * left;
        for (int i = 0; i < 5; ++i)
        {
            const int clip = Bird1 + i;
            const float scale = .635f * sally_art::clip_scale[clip];
            art.at(clip, v.angel_x + AT[i][0], y + AT[i][1], scale, clock, false, 0, scale);
        }
    }

    // Fases 3 y 4: la diosa de carton, el novio titere y el angel.
    void goddess() const
    {
        using namespace sally_art;
        if (v.angel_phase == 0) return;
        const bool flash = lit() && v.sally_visible == 0;
        if (v.stage == 2)
        {
            const float start = length(PuppetStart), end = length(PuppetEnd);
            const bool on = v.angel_attack != 0;
            const float first = on ? start : end; // lo que dura levantar o bajar los brazos
            int clip = on ? int(PuppetAttack) : int(PuppetIdle);
            if (v.attack_t < first) clip = on ? int(PuppetStart) : int(PuppetEnd);
            if (v.dead) loop(PuppetDie, v.angel_x, v.angel_y);
            else draw(clip, v.angel_x, v.angel_y, v.attack_t < first ? v.attack_t : v.attack_t - first, false, flash);
        }
        else if (v.dead) loop(AngelDie, v.angel_x, v.angel_y);
        else if (v.stage_t < 3.f) loop(PuppetDie, v.angel_x, v.angel_y); // sube colgada antes de volver de angel
        else draw(AngelIdle, v.angel_x, v.angel_y, clock, false, flash);
    }

    void husband() const
    {
        using namespace sally_art;
        if (v.stage == 3 && v.secret)
        {
            // `SallyStagePlayLevelFianceDeity.move_cr`: se va por la izquierda en 3 s
            const float t = v.stage_t - 1.3f, x = v.husband_x + (-1140.f - v.husband_x) * std::max(0.f, t) / 3.f;
            if (t < 3.f) loop(HubbyDie, x, v.husband_y);
            return;
        }
        if (!v.husband_on) return;
        const float t = -v.husband_wait, start = length(HubbyStart), attack = start + length(HubbyAttack);
        if (v.dead) loop(HubbyDie, v.husband_x, v.husband_y);
        else if (v.angel_phase != 2 || t < 0.f) loop(HubbyIdle, v.husband_x, v.husband_y);
        else if (t < start) draw(HubbyStart, v.husband_x, v.husband_y, t);
        else if (t < attack) draw(HubbyAttack, v.husband_x, v.husband_y, t - start);
        else draw(HubbyEnd, v.husband_x, v.husband_y, t - attack);
    }

    void sign() const
    {
        using namespace sally_art;
        if (v.sign_drop <= 0.f) return;
        const int clip = v.sign == 'L' ? SignBolt : (v.sign == 'M' ? SignMeteor : SignWave);
        loop(clip, -494.f, 441.f - v.sign_drop);
    }

    // La monja va en dos partes: la de atras tras la pared y la de delante sobre el marco.
    void window(const SallyPiece &p, bool front) const
    {
        using namespace sally_art;
        if (int(p.kind) != P_WINDOW) return;
        if (front)
        {
            if (p.state > 2) draw(p.warning ? int(NunDieFront) : int(NunFront), p.x, p.y, p.t);
            if (p.pink && !p.warning) draw(NunPink, p.x, p.y, p.t);
            return;
        }
        if (p.state <= 2)
        {
            const bool boy = p.state == 1;
            draw(p.warning ? (boy ? BabyBoyCry : BabyGirlCry) : (boy ? BabyBoy : BabyGirl), p.x, p.y, p.t);
            return;
        }
        draw(p.warning ? int(NunDieBack) : int(NunBack), p.x, p.y, p.t);
    }

    // `t` = segundos en el paso actual; `vx` del raton: hacia donde salio andando.
    void mouse(const SallyPiece &p) const
    {
        using namespace sally_art;
        const bool flip = p.vx > 0;
        const float run = length(MouseTrans), hover = length(MouseLaunch);
        if (p.state == 1 && p.t < run) draw(MouseTrans, p.x, p.y, p.t, flip);
        else if (p.state == 1) draw(MouseRun, p.x, p.y, p.t - run, flip);
        else if (p.state == 2 && p.t < hover) draw(MouseLaunch, p.x, p.y, p.t, flip);
        else loop(p.state == 4 ? int(MouseSpin) : int(MouseHover), p.x, p.y, flip);
    }

    // `vy` en el suelo: segundos que le quedan.
    void fan(const SallyPiece &p) const
    {
        using namespace sally_art;
        const float stick = length(FanStick), gone = length(FanGone);
        if (p.state == 0) draw(Fan, p.x, p.y, p.t);
        else if (p.vy < gone) draw(FanGone, p.x, p.y, gone - p.vy);
        else draw(p.t < stick ? int(FanStick) : int(FanTilt), p.x, p.y, p.t < stick ? p.t : p.t - stick);
    }

    // Al romperse el meteoro sube 700 en 1 s (`slide_meteor_cr`) y deja la estrella; `vx` = de donde salio.
    void star(const SallyPiece &p) const
    {
        using namespace sally_art;
        loop(p.pink ? int(Star) : int(StarSpin), p.x, p.y); // gira al hacerle parry
        if (p.t >= 1.f) return;
        const float split = length(MeteorSplit), y = p.vx + 700.f * (1.f - std::cos(p.t * 1.5707963f));
        draw(p.t < split ? int(MeteorSplit) : int(MeteorOpen), p.x, y, p.t < split ? p.t : p.t - split);
    }

    // Capa Default: pasa por detras de los actores.
    void under(const SallyPiece &p) const
    {
        using namespace sally_art;
        const bool flip = p.vx > 0;
        if (int(p.kind) == P_HEART)
        {
            const float start = length(HeartIn);
            draw(p.t < start ? int(HeartIn) : int(Heart), p.x, p.y, p.t < start ? p.t : p.t - start, flip);
        }
        else if (int(p.kind) == P_ROSE && p.t >= 1.4f)
        {
            const int clip = p.state == 0 ? (p.pink ? int(RosePink) : int(Rose))
                                          : (p.pink ? int(RoseFloorPink) : int(RoseFloor));
            // se borra en los 2 s finales
            SDL_Texture *tex = art.pages[art.frame(clip, p.t - 1.4f, false).page].tex;
            if (!tex) return;
            const float alpha = p.state == 0 ? 1.f : std::max(0.f, std::min(1.f, p.vy / 2.f));
            SDL_SetTextureAlphaMod(tex, Uint8(alpha * 255.f));
            draw(clip, p.x, p.y, p.t - 1.4f, flip);
            SDL_SetTextureAlphaMod(tex, 255);
        }
        else if (int(p.kind) == P_BROLLY && p.state != 0)
            loop(BrollyShadow, p.x - 6.f, p.y - 105.f);
        else if (int(p.kind) == P_CHERUB && p.state == 0)
            loop(CherubShadow, p.x + 1.2f, p.y);
        else if (int(p.kind) == P_DEBRIS)
            loop(MouseSpring + p.state, p.x, p.y);
    }

    void once(int clip, const SallyPiece &p) const
    {
        if (p.t < length(clip)) draw(clip, p.x, p.y, p.t);
    }

    // Capa Projectiles, por `m_SortingOrder` (0 a 6): tapa al jugador.
    void over(const SallyPiece &p, int order) const
    {
        using namespace sally_art;
        switch (int(p.kind) * 10 + order)
        {
        case P_BOTTLE * 10: draw(Bottle, p.x, p.y, p.t); break;
        case P_BURST * 10 + 0: if (p.state == BROKEN_BOTTLE) once(BottleSmash, p); break;
        case P_BURST * 10 + 1:
            if (p.state == BROKEN_RULER) once(RulerBreak, p);
            else if (p.state == BROKEN_PINK) once(RulerPinkBreak, p);
            break;
        case P_BURST * 10 + 2: if (p.state == BROKEN_MOUSE) once(MouseBreak, p); break;
        case P_WAVE * 10: loop(WaveShadow, p.x, p.y + 264.f); break;
        case P_RULER * 10 + 1: draw(p.pink ? int(RulerPink) : int(Ruler), p.x, p.y, p.t); break;
        case P_BOLT * 10 + 1: // cuelga derecho aunque caiga en diagonal; `vx` no cambia en todo el vuelo
        {
            const int clips[] = {BoltA, BoltB, BoltC};
            draw(clips[int(std::abs(p.vx)) % 3], p.x, p.y, p.t);
            break;
        }
        case P_STAR * 10 + 1: star(p); break;
        case P_WAVE * 10 + 1: loop(WaveFeet, p.x, p.y + 66.f); break;
        case P_WAVE * 10 + 2: loop(Wave3, p.x, p.y); break;
        case P_METEOR * 10 + 2: loop(Meteor, p.x, p.y); break;
        case P_MOUSE * 10 + 2: mouse(p); break;
        case P_BROLLY * 10 + 2:
        {
            // cae meciendose 12 grados; en el suelo se inclina 6 hacia donde va
            const float way = std::max(-1.f, std::min(1.f, p.vx / 150.f));
            const float lean = p.state == 0 ? 12.f * std::sin(p.t / .2f) : 6.f * way;
            loop(p.state == 0 ? int(Brolly) : int(BrollyFloor), p.x, p.y, false, -lean);
            break;
        }
        case P_FAN * 10 + 4: fan(p); break;
        case P_WHEEL * 10 + 4: loop(Trolley, p.x, p.y); break;
        case P_WHEEL * 10 + 5: loop(Wheel, p.x, p.y); break;
        case P_CHERUB * 10 + 6:
            draw(p.state == 0 ? int(CherubRun) : (p.state == 1 ? int(CherubPush) : int(CherubSpin)), p.x, p.y, p.t);
            break;
        default: break;
        }
    }

    // `throw_rose_cr`: el brazo del publico la lanza, sube a 900 por segundo y luego cae (`Rose`).
    void toss(const SallyPiece &p) const
    {
        using namespace sally_art;
        if (int(p.kind) != P_ROSE || p.t >= 1.4f) return;
        const float arm = length(RoseThrow), y = -355.f;
        if (p.t < arm) { draw(RoseThrow, p.x, y, p.t); return; }
        if (p.t < arm + length(RoseThrown)) draw(RoseThrown, p.x, y, p.t - arm);
        draw(RoseStill, p.x, y + 50.f + (p.t - arm) * 900.f, 0.f);
    }

    template <class F> void each(F draw_one) const
    {
        for (int i = 0; i < v.n_pieces && i < int(SALLY_MAX_PIECES); ++i) draw_one(v.pieces[i]);
    }
};
}
