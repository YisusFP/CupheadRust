#pragma once
#include "clown_timing.h"
#include <algorithm>

namespace beppi
{
// Indices follow tools/pack_clown_audio.py. Keep the loop edges separate
// from the one-shot events so Retry and leaving the level silence the train.
enum Sound
{
    Dash, Chomp, DogSpawn, HorseSpit, RollStart, SwingOpen, Inflate, Death,
    Smile, Brake, Crash, Spin, Clap, BulbBurst, DogPop, Extend, Tanks,
    Drop, Land, HorseDeath, Fall, SwingIntro, FaceIn, FaceOut, RollEnd,
    PenguinDeath, Warning, Ratchet, Distant, Move, SoundCount
};

struct Sounds
{
    unsigned play=0, start=0, stop=0;
    bool changed() const { return play || start || stop; }
};

struct AudioState
{
    float time=-1, engine=-5000, transition=0, phase=0, attack=-100, anim=0, speed=0;
    unsigned loops=0, stage=0, action=0;
    int count[16]={}, acts[4]={}, spinning=0, falling=0;
    bool dead=false, face=false;
};

inline AudioState listen(const ClownView &v,float t)
{
    AudioState now;
    now.time=t;
    now.stage=v.stage;
    now.action=v.action;
    now.phase=v.phase_t;
    now.transition=v.transition;
    now.attack=v.attack_t;
    now.anim=v.anim_t;
    now.dead=v.dead!=0;
    now.face=v.stage==SWING && v.attack_t>=FACE_LAG && !v.dead;
    for (int i=0;i<piece_count(v);++i)
    {
        const auto &p=v.pieces[i];
        if (p.kind<=CLOWN_PIECE_BACK_SEAT) ++now.count[p.kind];
        if (p.kind==CLOWN_PIECE_TRAIN_ENGINE) now.engine=p.x;
        if (p.kind==CLOWN_PIECE_DUCK && p.t>0) ++now.spinning;
        if (p.kind==CLOWN_PIECE_PENGUIN && p.act<=CLAP) ++now.acts[p.act];
        if (p.kind==CLOWN_PIECE_GOLD_SHOE && p.act==FALLING) ++now.falling;
    }
    return now;
}

inline bool &reset_flag() { static bool f = false; return f; }
inline bool &resync_flag() { static bool f = false; return f; }
inline void reset() { reset_flag() = true; resync_flag() = false; }
inline void reset_loops() { resync_flag() = true; }

inline Sounds sounds(const GameState &s,uint32_t &flags)
{
    static AudioState prev;
    Sounds events;
    const float t=s.world_time;
    if (reset_flag())
    {
        reset_flag()=false;
        prev={};
    }
    if (resync_flag())
    {
        resync_flag()=false;
        prev.loops=0;
    }
    if (s.level_id!=LEVEL_CLOWN || t<prev.time)
    {
        events.stop=prev.loops;
        prev={};
    }
    if (s.level_id!=LEVEL_CLOWN) return events;
    ClownView v={};
    if (!clown_view(&s,&v)) return events;
    if (t==prev.time) return events;
    // The core marks bulb, dog and penguin impacts with the same bit.
    // Use the dedicated clip even when a new piece replaces the old one.
    bool impact=(flags&SFX_WORM_EXPLODE)!=0;
    flags&=~SFX_WORM_EXPLODE;
    AudioState now=listen(v,t);
    auto cue=[&](Sound id,bool play) { if (play) events.play|=1u<<id; };
    auto loop=[&](Sound id,bool play) { if (play && !v.dead) now.loops|=1u<<id; };
    auto spawn=[&](int k){ return now.count[k]>prev.count[k]; };
    auto gone=[&](int k){ return now.count[k]<prev.count[k]; };
    const bool train=now.count[CLOWN_PIECE_TRAIN_ENGINE]>0;
    loop(Ratchet,train);
    loop(Warning,v.train_lights!=0);
    loop(Distant,v.far_train>=0);
    // ChompSound occurs at frame 3 of the 8-frame locomotive cycle.
    // Lock the coaster's real speed for the whole lap so a mid-lap phase change does not shift chomp timing.
    float speed=prev.speed>0 ? prev.speed :
                v.stage==SWING ? (v.difficulty==2 ? 1200.f : 1050.f) :
                v.stage==HORSE ? (v.difficulty==2 ? 500.f : 475.f) : (v.difficulty==2 ? 450.f : 425.f);
    if (train && prev.count[CLOWN_PIECE_TRAIN_ENGINE] && prev.engine>now.engine && t>prev.time)
        now.speed=prev.speed>0 ? prev.speed : (prev.engine-now.engine)/(t-prev.time), speed=now.speed;
    else if (train && prev.speed>0)
        now.speed=prev.speed;
    auto chomp=[&](float x){ return int(std::floor(((903.3f-x)/speed-.125f)*3)); };
    cue(Chomp,train && now.engine<795 && now.engine>-770 && chomp(now.engine)!=chomp(prev.engine));

    const bool car=v.stage==CAR;
    cue(Smile,car && t>=SMILE_AT && prev.time<SMILE_AT);
    cue(Move,car && !v.transition && v.action<=BACKWARD &&
        (v.action!=prev.action || v.anim_t<prev.anim || (v.phase_t>=0 && prev.phase<0)));
    cue(Dash,car && v.action==WARN && prev.action!=WARN);
    cue(Sound::Brake,car && v.action==CarClip::BRAKE && prev.action!=CarClip::BRAKE);
    cue(Crash,car && v.transition>0 && car_exit_age(v)>=CAR_FALLS &&
        (prev.transition==0 || CAR_EXIT_SECS-prev.transition<CAR_FALLS));
    cue(Spin,now.spinning>prev.spinning);
    cue(BulbBurst,impact && car);

    cue(Tanks,car && prev.transition>TANK_RISES && v.transition<=TANK_RISES);
    const bool inflate=car && prev.transition>INFLATE_SECS && v.transition<=INFLATE_SECS;
    cue(Inflate,inflate);
    cue(Extend,inflate);
    cue(DogSpawn,spawn(CLOWN_PIECE_DOG));
    cue(DogPop,impact && v.stage==BALLOON);

    cue(HorseSpit,v.stage==HORSE && v.attack_t>=0 && (prev.attack<0 || v.attack_t<prev.attack));
    cue(Drop,now.falling && !prev.falling);
    cue(Land,gone(CLOWN_PIECE_GOLD_SHOE) || now.falling<prev.falling);
    cue(HorseDeath,v.stage==HORSE && ((v.transition>0 && !prev.transition) || (now.dead && !prev.dead)));
    cue(Fall,v.stage==HORSE && prev.transition>RIDER_SLIPS && v.transition<=RIDER_SLIPS);

    const bool swing=v.stage==SWING;
    cue(SwingIntro,swing && prev.stage!=SWING);
    cue(SwingOpen,swing && v.phase_t>=UMBRELLA_OPENS && prev.phase<UMBRELLA_OPENS);
    cue(FaceIn,now.face && !prev.face);
    cue(FaceOut,prev.face && !now.face && !v.dead);
    cue(RollStart,spawn(CLOWN_PIECE_PENGUIN));
    cue(RollEnd,now.acts[IDLE]+now.acts[CLAP]>prev.acts[IDLE]+prev.acts[CLAP]);
    cue(Clap,spawn(CLOWN_PIECE_BASEBALL));
    cue(PenguinDeath,swing && (impact || gone(CLOWN_PIECE_PENGUIN)));
    cue(Death,swing && now.dead && !prev.dead);
    events.start=now.loops & ~prev.loops;
    events.stop|=prev.loops & ~now.loops;
    prev=now;
    return events;
}
}
