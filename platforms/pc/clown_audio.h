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
    float time=-1, left=-100, spit=-100, engine=-5000;
    unsigned loops=0, stage=0, action=0;
    int count[15]={}, spinning=0, landed=0;
    float transition=0, phase=0, youngest=100;
    bool dead=false, dropping=false;
};

inline Sounds sounds(const GameState &s,uint32_t &flags)
{
    static AudioState prev;
    Sounds events;
    const float t=s.world_time;
    if (s.level_id!=LEVEL_CLOWN || t<prev.time)
    {
        events.stop=prev.loops;
        prev={};
    }
    if (s.level_id!=LEVEL_CLOWN) return events;
    ClownView v={};
    if (!clown_view(&s,&v)) return events;
    // The core marks bulb, dog and penguin impacts with the same bit.
    // Use the dedicated clip even when a new piece replaces the old one.
    bool impact=(flags&SFX_WORM_EXPLODE)!=0;
    flags&=~SFX_WORM_EXPLODE;
    if (v.stage==0) flags&=~SFX_BOSS_EXPLO;
    if (t==prev.time) return events;
    AudioState now;
    now.time=t;
    now.left=prev.left;
    now.spit=prev.spit;
    now.stage=v.stage;
    now.action=v.action;
    now.phase=v.phase_t;
    now.transition=v.transition;
    now.dead=v.dead!=0;
    auto cue=[&](Sound id,bool play) { if (play) events.play|=1u<<id; };
    auto loop=[&](Sound id,bool play) { if (play && !v.dead) now.loops|=1u<<id; };
    for (int i=0;i<std::min<int>(v.n_pieces,CLOWN_MAX_PIECES);++i)
    {
        const auto &p=v.pieces[i];
        if (p.kind<=CLOWN_PIECE_BASEBALL) ++now.count[p.kind];
        if (p.kind==CLOWN_PIECE_TRAIN_ENGINE) now.engine=p.x;
        if (p.kind==CLOWN_PIECE_DUCK && p.t>0) ++now.spinning;
        if (p.kind==CLOWN_PIECE_PENGUIN)
        {
            now.youngest=std::min(now.youngest,p.t);
            if (landedFor(v,p)>.025f) ++now.landed;
        }
        if (p.kind==CLOWN_PIECE_GOLD_SHOE && p.y<259.9f && std::abs(p.y-v.y+180.1f)>1)
            now.dropping=true;
        if (nearMuzzle(v,p) && t-now.spit>.95f) now.spit=t;
    }
    auto spawn=[&](int k){ return now.count[k]>prev.count[k]; };
    auto gone=[&](int k){ return now.count[k]<prev.count[k]; };
    if (gone(CLOWN_PIECE_TRAIN_ENGINE)) now.left=t;
    const bool train=now.count[CLOWN_PIECE_TRAIN_ENGINE]>0;
    loop(Ratchet,train);
    loop(Warning,v.train_lights!=0);
    loop(Distant,!train && distantDistance(v,t-now.left)>=0);
    // ChompSound occurs at frame 3 of the 8-frame locomotive cycle.
    float speed=v.stage==3 ? (v.difficulty==2 ? 1200.f : 1050.f) :
                v.stage==2 ? (v.difficulty==2 ? 500.f : 475.f) : (v.difficulty==2 ? 450.f : 425.f);
    auto chomp=[&](float x){ return int(std::floor(((903.3f-x)/speed-.125f)*3)); };
    cue(Chomp,train && now.engine<795 && now.engine>-770 && chomp(now.engine)!=chomp(prev.engine));
    cue(Smile,!v.stage && t>=1.42f && prev.time<1.42f);
    cue(Move,!v.stage && !v.transition && v.action<2 && (v.action!=prev.action || (v.phase_t>=0 && prev.phase<0)));
    cue(Dash,!v.stage && v.action==2 && prev.action!=2);
    cue(Brake,!v.stage && v.action==4 && prev.action!=4);
    cue(Crash,!v.stage && v.transition>0 && bumperAge(v)>=bumperFall &&
        (prev.transition==0 || 7.43f-prev.transition<bumperFall));
    cue(Spin,now.spinning>prev.spinning);
    cue(BulbBurst,impact && v.stage==0);
    cue(Tanks,!v.stage && prev.transition>5.34f && v.transition<=5.34f);
    bool inflate=!v.stage && prev.transition>1.29f && v.transition<=1.29f;
    cue(Inflate,inflate);
    cue(Extend,inflate);
    cue(DogSpawn,spawn(CLOWN_PIECE_DOG));
    cue(DogPop,impact && v.stage==1);
    cue(HorseSpit,now.spit!=prev.spit);
    cue(Drop,now.dropping && !prev.dropping);
    cue(Land,gone(CLOWN_PIECE_GOLD_SHOE));
    cue(HorseDeath,v.stage==2 && ((v.transition>0 && !prev.transition) || (now.dead && !prev.dead)));
    cue(Fall,v.stage==2 && prev.transition>4.68f && v.transition<=4.68f);
    cue(SwingIntro,v.stage==3 && prev.stage!=3);
    cue(SwingOpen,v.stage==3 && v.phase_t>=5.5f && prev.phase<5.5f);
    cue(FaceIn,v.stage==3 && now.left==t && !v.dead);
    float interval=penguinInterval(v)+.03f;
    cue(FaceOut,now.youngest<2 && now.youngest>=interval && prev.youngest<interval);
    cue(RollStart,spawn(CLOWN_PIECE_PENGUIN));
    cue(RollEnd,now.landed>prev.landed);
    cue(Clap,spawn(CLOWN_PIECE_BASEBALL));
    cue(PenguinDeath,v.stage==3 && (impact || gone(CLOWN_PIECE_PENGUIN)));
    cue(Death,v.stage==3 && now.dead && !prev.dead);
    events.start=now.loops & ~prev.loops;
    events.stop|=prev.loops & ~now.loops;
    prev=now;
    return events;
}
}
