// Que suena en cada paso de Sally Stageplay, en PC y en PSP: sale de los cambios de la vista. Los tiempos son los de
// `SallyStagePlayLevel*.cs` y los eventos de sus `.anim`, comprobados con los sonidos de las trazas de Steam.
#pragma once
#include "ffi_core.h"
#include "isle3_boss_sfx.h"
#include <cmath>

namespace sally_audio
{
// El banco trae 74 sonidos y no todos se oyen: estos caben en una mascara de 64.
#define SALLY_SOUNDS(X) \
    X(BgStageCurtainRaise) X(BgStageCurtainLower) X(AudienceApplause) X(BgStageResetPhase1) X(BgStageResetPhase2) \
    X(BgStageResetPhase3) X(BgChurchFianceYay) X(BgChurchFianceOhno) X(PlatformCherubFullTravel) X(ChandelierWarning) \
    X(ChandelierImpact) X(Cry) X(Ph1BgCarEnter) X(Ph1BgCarExit) X(SallyIntroPhase1) X(SallyIntroPhase2) \
    X(VoxPainGrowl) X(VoxAttackQuick) X(SallyLand) X(DivekickLoop) X(SallyKiss) X(VoxAttackMmmYoh) \
    X(SallyUmbrellaIntro) X(VoxLaughBig) X(UmbrellaSpin) X(UmbrellaSpinShoot) X(UmbrellaSpinEnd) X(SallyTeleportOut) \
    X(SallyTeleportEnd) X(VoxLaughSmall) X(DoubleJumpRollLoop) X(FanShoot) X(FanStick) X(FanDissappear) \
    X(FanShootLoop) X(BabyBoy) X(BabyGirl) X(BottleSmash) X(VoxDeathCry) X(VoxManiacal) X(FianceEnter) \
    X(MeteorAscendDecend) X(MeteorOpen) X(Thunder) X(ThunderImpact) X(ThunderEnd) X(SallyLightningMoveLoop) X(Wave) \
    X(WaveSweet) X(CherubVocalWheelin) X(CherubFirepropMove) X(AudienceApplausePh4Loop) X(AngelIdle) X(AngelDeath) \
    X(P4AngelDeathVox) X(UmbrellaFall) X(UmbrellaSpinLoop) X(UmbrellaChangeDirection)
enum Sound
{
#define X(name) name,
    SALLY_SOUNDS(X)
#undef X
    SoundCount
};
// Su sitio en isle3_boss_sfx.h.
constexpr uint8_t EVENT[] = {
#define X(name) isle3_audio::sally::name,
    SALLY_SOUNDS(X)
#undef X
};
#undef SALLY_SOUNDS
static_assert(SoundCount <= 64, "Sally cue mask overflow");

struct Sounds
{
    uint64_t play = 0, loops = 0, stop = 0;
    void cue(Sound id, bool on = true) { if (on) play |= 1ull << id; }
    void loop(Sound id, bool on) { if (on) loops |= 1ull << id; }
};

// Los clips y piezas de core/src/levels/sally/view.rs que se oyen.
enum { TAKE_OFF = 1, ROLL = 4, LAND = 6, LAND_TURN, DIVE, KISS, UMB_INTRO, UMB_START, UMB_SPIN, UMB_END, TP_OUT,
       TP_END = 17, INTRO_2 = 19, INTRO_1 = 21 };
enum { P_FAN = 1, P_MOUSE = 3, P_BOLT = 6, P_METEOR = 8, P_STAR, P_WAVE, P_CHERUB, P_BROLLY = 13, P_WINDOW, P_BURST };
enum { YAY = 2, OH_NO = 4 };
constexpr float CURTAIN = 2.5f; // lo que tarda en volver a subir

// Lo que hay en escena en un cuadro.
struct Scene
{
    int fans = 0, flying = 0, fading = 0, mice = 0, bolts = 0, bounced = 0, meteors = 0, stars = 0, waves = 0;
    int cherubs = 0, pushing = 0, brollies = 0, falling = 0, boys = 0, girls = 0, smashed = 0;
    int way = 0; // hacia donde rueda la sombrilla
    void look(const SallyView &v)
    {
        *this = {};
        for (int i = 0; i < v.n_pieces && i < int(SALLY_MAX_PIECES); ++i)
        {
            const SallyPiece &p = v.pieces[i];
            switch (p.kind)
            {
            case P_FAN: ++fans, flying += !p.state, fading += p.state && p.vy < .25f; break;
            case P_MOUSE: ++mice; break;
            case P_BOLT: ++bolts, bounced += p.state == 1; break;
            case P_METEOR: ++meteors; break;
            case P_STAR: ++stars; break;
            case P_WAVE: ++waves; break;
            case P_CHERUB: ++cherubs, pushing += p.state == 1; break;
            case P_BROLLY:
                ++brollies, falling += !p.state;
                if (p.state) way = p.vx < 0 ? -1 : p.vx > 0;
                break;
            case P_WINDOW: boys += p.state == 1, girls += p.state == 2; break;
            case P_BURST: smashed += !p.state; break;
            }
        }
    }
};

struct Heard
{
    float time = -1, ko = 0;
    uint64_t loops = 0;
    // Lo que habia en el cuadro anterior.
    Scene had;
    float clip_t = 0, curtain = 0, opening = 0, stage_t = 0, warn_t = 0, chandelier_t = 0, cupid_y[2] = {};
    uint8_t clip = 0, stage = 0, groom = 0, dead = 0;

    Sounds tick(const GameState &s)
    {
        Sounds out;
        static SallyView v;
        const bool valid = s.level_id == LEVEL_SALLY && sally_view(&s, &v), first = time < 0 || s.world_time < time;
        if (!valid || first)
        {
            out.stop = loops;
            *this = {};
            if (!valid) return out;
        }
        else if (s.world_time == time && s.win_timer == ko)
        {
            out.loops = loops; // pausa del parry o tarjeta del K.O.
            return out;
        }
        Scene now;
        now.look(v);
        if (!first)
        {
            theatre(out, v);
            if (!v.dead)
            {
                sally(out, v, now);
                props(out, v, now, s.world_time);
                acts(out, v);
            }
            else
                curtain_call(out, v, s.win_timer);
        }
        if (s.hp <= 0) out.loops = 0;
        out.stop |= loops & ~out.loops;

        loops = out.loops, had = now;
        time = s.world_time, ko = s.win_timer;
        clip = v.clip, clip_t = v.clip_t, stage = v.stage, stage_t = v.stage_t, groom = v.groom, dead = v.dead;
        curtain = v.moved ? v.curtain : 0, opening = v.opening, warn_t = v.warn_t, chandelier_t = v.chandelier_t;
        cupid_y[0] = v.cupid_y[0], cupid_y[1] = v.cupid_y[1];
        return out;
    }

private:
    static bool passes(float before, float after, float at) { return before < at && after >= at; }

    // Telones, publico, el novio, los querubines y el candelabro.
    void theatre(Sounds &out, const SallyView &v) const
    {
        const float in = v.stage == stage ? stage_t : -1; // segundos en el acto, tambien al empezarlo
        const auto left = [&](float at) { return v.moved && v.stage == 1 && curtain > at && v.curtain <= at; };
        const bool home = left(CURTAIN), heaven = v.stage == 2 && passes(in, v.stage_t, 2.f);
        const bool finale = v.stage == 3 && stage != 3;
        out.cue(BgStageCurtainLower, home || heaven || finale);
        out.cue(BgStageResetPhase1, home);
        out.cue(BgStageResetPhase2, heaven);
        out.cue(BgStageResetPhase3, finale);
        const bool sits = passes(opening, v.opening, 0) || left(0) ||
                          (v.stage == 2 && passes(in, v.stage_t, 2.f + CURTAIN));
        out.cue(BgStageCurtainRaise, sits || (v.stage == 3 && passes(in, v.stage_t, CURTAIN)));
        out.cue(AudienceApplause, home || heaven || finale || sits);

        out.cue(BgChurchFianceYay, v.groom == YAY && groom != YAY);
        out.cue(BgChurchFianceOhno, v.groom == OH_NO && groom != OH_NO);
        for (int i = 0; i < 2; ++i) // no vuelve a subir
            out.cue(PlatformCherubFullTravel, v.stage == 0 && cupid_y[i] >= 400.f && v.cupid_y[i] < 400.f);
        out.cue(ChandelierWarning, passes(warn_t, v.warn_t, .8f));
        out.cue(ChandelierImpact, passes(chandelier_t, v.chandelier_t, .75f));
        out.cue(Cry, v.secret && left(CURTAIN + .4f));
        out.cue(Ph1BgCarEnter, !v.secret && left(CURTAIN + 4.f));
        out.cue(Ph1BgCarExit, !v.secret && left(CURTAIN + 2.5f));
    }

    void sally(Sounds &out, const SallyView &v, const Scene &now) const
    {
        const auto enters = [&](int c) { return v.clip == c && clip != c; };
        const auto at = [&](int c, float t) { return v.clip == c && passes(clip == c ? clip_t : -1.f, v.clip_t, t); };
        out.cue(SallyIntroPhase1, enters(INTRO_1));
        out.cue(SallyIntroPhase2, enters(INTRO_2));
        out.cue(VoxPainGrowl, at(INTRO_2, 1.f / 24));
        out.cue(VoxAttackQuick, at(TAKE_OFF, 1.f / 24) || at(TAKE_OFF, 6.f / 24)); // el salto da dos vueltas al clip
        out.loop(DoubleJumpRollLoop, v.clip == ROLL);
        out.cue(SallyLand, enters(LAND) || enters(LAND_TURN));
        out.cue(DivekickLoop, enters(DIVE));
        out.cue(SallyKiss, enters(KISS));
        out.cue(VoxAttackMmmYoh, enters(KISS));
        out.cue(SallyUmbrellaIntro, enters(UMB_INTRO));
        out.cue(VoxLaughBig, enters(UMB_START));
        out.cue(UmbrellaSpin, enters(UMB_SPIN));
        out.cue(UmbrellaSpinShoot, now.mice > had.mice);
        out.cue(UmbrellaSpinEnd, enters(UMB_END));
        out.cue(SallyTeleportOut, enters(TP_OUT));
        out.cue(SallyTeleportEnd, enters(TP_END));
        out.cue(VoxLaughSmall, enters(TP_END));
        out.cue(VoxDeathCry, v.stage == 2 && stage < 2);
        if (out.play >> VoxAttackQuick & 1) out.stop |= 1ull << VoxManiacal;
    }

    void props(Sounds &out, const SallyView &v, const Scene &now, float clock) const
    {
        out.cue(FanShoot, now.fans > had.fans);
        out.loop(FanShootLoop, now.flying);
        out.cue(FanStick, had.flying > now.flying);
        out.cue(FanDissappear, now.fading > had.fading);
        out.cue(BabyBoy, now.boys > had.boys);
        out.cue(BabyGirl, now.girls > had.girls);
        out.cue(BottleSmash, now.smashed > had.smashed);
        out.cue(MeteorOpen, now.stars > had.stars);
        // al caer, al abrirse y al irse volando con el cambio de acto
        const bool leaves = v.stage == 3 && stage != 3 && had.meteors + had.stars;
        out.cue(MeteorAscendDecend, now.meteors > had.meteors || now.stars > had.stars || leaves);
        out.cue(Thunder, now.bolts > had.bolts);
        out.loop(SallyLightningMoveLoop, now.bolts);
        out.cue(ThunderImpact, now.bounced > had.bounced);
        out.cue(ThunderEnd, had.bolts && !now.bolts && v.stage == 2);
        out.cue(CherubVocalWheelin, now.cherubs > had.cherubs);
        out.cue(CherubFirepropMove, now.pushing > had.pushing);
        out.loop(UmbrellaFall, now.falling);
        out.loop(UmbrellaSpinLoop, now.brollies > now.falling);
        out.cue(UmbrellaChangeDirection, now.way && now.way != had.way);
        if (!now.waves) return;
        // El oleaje da una vuelta cada 16 cuadros de dibujo: un pie en el 0, la voz en el 8 y el otro pie en el 14.
        const float loop = 16.f / 24, before = std::fmod(time, loop), after = std::fmod(clock, loop);
        out.cue(Wave, after < before || passes(before, after, 14.f / 24));
        out.cue(WaveSweet, passes(before, after, 8.f / 24));
    }

    // Lo que suena solo por estar en un acto.
    void acts(Sounds &out, const SallyView &v) const
    {
        const float in = v.stage == stage ? stage_t : -1;
        out.cue(FianceEnter, v.stage == 2 && v.husband_on && passes(in, v.stage_t, 3.77f));
        out.cue(VoxManiacal, v.stage == 2 && passes(in, v.stage_t, 6.73f));
        if (v.stage != 3) return;
        out.loop(AudienceApplausePh4Loop, true);
        // El angel aletea desde los 3 s y suena una vez por vuelta (52 cuadros de dibujo).
        constexpr float EVERY = 52.f / 24, FROM = 3.04f;
        out.cue(AngelIdle, v.stage_t >= FROM &&
                (in < FROM || std::fmod(v.stage_t - FROM, EVERY) < std::fmod(in - FROM, EVERY)));
    }

    void curtain_call(Sounds &out, const SallyView &v, float t) const
    {
        if (v.stage != 3) return;
        const float before = dead ? ko : -1;
        out.loop(AudienceApplausePh4Loop, t < 5.f);
        constexpr float EVERY = .5f; // `angel_death` se repite entero
        out.cue(AngelDeath, t < 5.f && (before < 0 || std::fmod(t, EVERY) < std::fmod(before, EVERY)));
        out.cue(P4AngelDeathVox, passes(before, t, 1.5f));
    }
};
}
