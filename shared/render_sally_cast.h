#pragma once
// Sally Stageplay: que animacion toca cada actor segun lo que dice el nucleo (`SallyView`).
// Posiciones de `scene_level_sally_stage_play`; tiempos de `SallyStagePlayLevel*.cs` y sus `.anim`.
#include "render_isle2.h"
#include "sally_atlas.h"
#include "sally_bg_atlas.h"

namespace sally_cast
{
// `core/src/levels/sally/anim.rs` (`C_*`), en el mismo orden.
constexpr int CLIP_TP_LOOP = 16;
enum Piece { P_NONE, P_FAN, P_HEART, P_MOUSE, P_BOTTLE, P_RULER, P_BOLT, P_ROSE, P_METEOR, P_STAR, P_WAVE,
             P_CHERUB, P_WHEEL, P_BROLLY, P_WINDOW };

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
    void still(int clip, float x, float y) const { bg.at(clip, x, y, sally_bg::clip_scale[clip], 0.f); }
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
                                        Intro2};
        int clip = CLIPS[v.clip < 20 ? v.clip : 0];
        float t = v.clip_t;
        if (clip == Dive)
        {
            if (t < length(DiveStart)) clip = DiveStart;
            else t -= length(DiveStart);
        }
        if (v.clip == CLIP_TP_LOOP) t = clock;
        draw(clip, v.x, v.y, t, flip, lit());
    }

    // Fases 3 y 4: la diosa de carton, el novio titere y el angel.
    void goddess() const
    {
        using namespace sally_art;
        if (v.angel_phase == 0) return;
        const bool flash = lit() && v.sally_visible == 0;
        if (v.stage == 2)
        {
            int clip = PuppetIdle;
            float t = clock;
            if (v.angel_attack)
            {
                const float start = length(PuppetStart);
                clip = v.attack_t < start ? int(PuppetStart) : int(PuppetAttack);
                t = v.attack_t < start ? v.attack_t : v.attack_t - start;
            }
            draw(clip, v.angel_x, v.angel_y, t, false, flash);
        }
        else if (v.dead)
            loop(AngelDie, v.angel_x, v.angel_y);
        else if (v.stage_t < length(PuppetDie))
            draw(PuppetDie, v.angel_x, v.angel_y, v.stage_t);
        else
            draw(AngelIdle, v.angel_x, v.angel_y, clock, false, flash);
    }

    void husband() const
    {
        using namespace sally_art;
        if (v.stage == 3 && v.secret && v.stage_t < length(HubbyDie))
        {
            draw(HubbyDie, v.husband_x, v.husband_y, v.stage_t);
            return;
        }
        if (!v.husband_on) return;
        if (v.stage != 2 || v.husband_wait > 0.f) { loop(HubbyIdle, v.husband_x, v.husband_y); return; }
        const float t = -v.husband_wait, start = length(HubbyStart);
        if (t < start) draw(HubbyStart, v.husband_x, v.husband_y, t);
        else draw(HubbyAttack, v.husband_x, v.husband_y, t - start);
    }

    void sign() const
    {
        using namespace sally_art;
        if (v.stage != 2 || !v.angel_attack) return;
        const int clip = v.angel_attack == 'L' ? SignBolt : (v.angel_attack == 'M' ? SignMeteor : SignWave);
        loop(clip, -494.f, 441.f);
    }

    void window(const SallyPiece &p) const
    {
        using namespace sally_art;
        if (p.state <= 2)
        {
            const bool boy = p.state == 1;
            draw(p.warning ? (boy ? BabyBoyCry : BabyGirlCry) : (boy ? BabyBoy : BabyGirl), p.x, p.y, p.t);
            return;
        }
        draw(p.warning ? int(NunDieBack) : int(NunBack), p.x, p.y, p.t);
        draw(p.warning ? int(NunDieFront) : int(NunFront), p.x, p.y, p.t);
        if (p.pink && !p.warning) draw(NunPink, p.x, p.y, p.t);
    }

    void piece(const SallyPiece &p, int index) const
    {
        using namespace sally_art;
        switch (int(p.kind))
        {
        case P_FAN: draw(p.state == 0 ? int(Fan) : int(FanStick), p.x, p.y, p.t, p.vx > 0); break;
        case P_HEART:
        {
            const float start = length(HeartIn);
            draw(p.t < start ? int(HeartIn) : int(Heart), p.x, p.y, p.t < start ? p.t : p.t - start, p.vx > 0);
            break;
        }
        case P_MOUSE:
        {
            const bool flip = p.vx > 0;
            if (p.state == 1) loop(MouseRun, p.x, p.y, flip);
            else if (p.state == 2) loop(MouseHover, p.x, p.y, flip);
            else if (p.state == 3) loop(MouseRun, p.x, p.y, !flip, 180.f);
            else loop(MouseSpin, p.x, p.y, flip);
            break;
        }
        case P_BOTTLE: draw(Bottle, p.x, p.y, p.t); break;
        case P_RULER: draw(p.pink ? int(RulerPink) : int(Ruler), p.x, p.y, p.t); break;
        case P_BOLT:
        {
            const int clips[] = {BoltA, BoltB, BoltC};
            // el dibujo apunta hacia abajo; SDL gira en sentido horario
            const float deg = -(std::atan2(p.vy, p.vx) * 57.29578f + 90.f);
            draw(clips[index % 3], p.x, p.y, p.t, false, false, deg);
            break;
        }
        case P_ROSE:
            if (p.t < 1.4f) break;
            if (p.state == 0) draw(p.pink ? int(RosePink) : int(Rose), p.x, p.y, p.t, p.vx > 0);
            else draw(p.pink ? int(RoseFloorPink) : int(RoseFloor), p.x, p.y, p.t - 1.4f, p.vx > 0);
            break;
        case P_METEOR: loop(Meteor, p.x, p.y); break;
        case P_STAR: loop(Star, p.x, p.y); break;
        case P_WAVE:
            loop(WaveFeet, p.x, p.y + 66.f);
            loop(Wave3, p.x, p.y);
            break;
        case P_CHERUB:
            draw(p.state == 0 ? int(CherubRun) : (p.state == 1 ? int(CherubPush) : int(CherubSpin)), p.x, p.y, p.t);
            break;
        case P_WHEEL:
            loop(Trolley, p.x, p.y);
            loop(Wheel, p.x, p.y);
            break;
        case P_BROLLY: loop(p.state == 0 ? int(Brolly) : int(BrollyFloor), p.x, p.y); break;
        default: break;
        }
    }

    void pieces(bool windows) const
    {
        for (int i = 0; i < v.n_pieces && i < int(SALLY_MAX_PIECES); ++i)
            if ((int(v.pieces[i].kind) == P_WINDOW) == windows)
            {
                if (windows) window(v.pieces[i]);
                else piece(v.pieces[i], i);
            }
    }
};
}
