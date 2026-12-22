#pragma once
#include "ffi_core.h"
#include <cmath>

namespace beppi
{
// anim_level_clown_clown_bumper_death triggers end_bumper_car_cr on frame 17.
inline float bumperAge(const ClownView &v) { return 7.43f-v.transition; }
constexpr float bumperFall=17.f/24;

// Phase-local clocks shared by the SDL renderer and the PC sound dispatcher.
inline bool nearMuzzle(const ClownView &v,const ClownPiece &p)
{
    if (p.kind!=CLOWN_PIECE_GREEN_SHOE && p.kind!=CLOWN_PIECE_GOLD_SHOE) return false;
    float distance=(v.x-p.x)*v.scale-159;
    return distance>=-12 && distance<65 && std::abs(p.y-v.y+185)<55;
}

inline float landedFor(const ClownView &v,const ClownPiece &p)
{
    return p.t-.65f-std::abs(p.x-42.18f)/(v.difficulty==2 ? 800.f : 700.f);
}

inline float penguinInterval(const ClownView &v)
{
    return v.difficulty==2 ? .7f : .8f;
}

// ClownLevelCoaster.BackCoasterSetup starts at (-313,-205) and moves
// along a 17.57 degree incline. The FFI exposes only the foreground run.
// Use the midpoint of the LevelProperties.Clown delays between passes.
inline float distantDistance(const ClownView &v,float sinceExit)
{
    if (v.dead || !v.difficulty) return -1;
    const bool expert=v.difficulty==2;
    const int phase=v.stage;
    float age=sinceExit;
    float speed=phase==3 ? (expert ? 1200.f : 1050.f) :
                phase==2 ? (expert ? 500.f : 475.f) : (expert ? 450.f : 425.f);
    if (phase==0 && v.transition>0) age=(expert ? 4.93f : 2.43f)-v.transition;
    else if (phase==3 && age>v.phase_t) age=v.phase_t-5.55f;
    else if (phase==1 && age>v.phase_t) age=v.phase_t+(expert ? 4.93f : 2.43f);
    else age-=phase==3 ? 7.f : expert ? 1.2f : 1.5f;
    float distance=age*speed;
    return distance>2160 ? -1 : distance;
}
}