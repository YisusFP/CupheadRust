#pragma once
#include "baroness_timing.h"

namespace bonbon
{
enum Sound {
    GateOpen, GateClose, Roar, Fire, Roll, BeanSpawn, Land, Angry, IntroA, IntroB,
    Effort, Pop, Grab, Hands, Go, Yank, LidOpen, LidClose, Split, Reform,
    JawDeath, BeanDeath, Jump, Cane, Feet, Shoot, SoundCount
};
struct Sounds
{
    unsigned play=0,start=0,stop=0;
    bool changed() const { return play || start || stop; }
};

inline Sounds sounds(const GameState &s)
{
    static Timing timing;
    static unsigned loops=0;
    static BaronessView last={};
    static int count[15]={};
    Sounds out;
    if (s.level_id!=LEVEL_BARONESS || s.world_time<timing.time)
    {
        out.stop=loops;
        loops=0;
        timing={};
        last={};
        for (int &k:count) k=0;
    }
    if (s.level_id!=LEVEL_BARONESS || s.world_time==timing.time) return out;
    BaronessView v={};
    if (!baroness_view(&s,&v)) return out;
    int n[15]={};
    for (int i=0;i<std::min<int>(v.n_pieces,BARONESS_MAX_PIECES);++i)
        if (v.pieces[i].kind<15) ++n[v.pieces[i].kind];
    auto cue=[&](int id,bool on) { if (on) out.play|=1u<<id; };
    auto at=[&](float u){return timing.time<u && s.world_time>=u;};
    auto transition=[&](float u){return v.stage==2 && last.chase_t<u && v.chase_t>=u;};
    auto mad=[&](float u){return v.gate==2 && last.gate_t<u && v.gate_t>=u;};
    auto hand=[&](float u){
        return v.stage==3 && last.stage==3 && !v.dead &&
            std::floor((v.chase_t-u)*24/23)>std::floor((last.chase_t-u)*24/23);
    };
    cue(GateOpen,at(3.48f) || (v.gate==2 && last.gate!=2 && s.world_time>4));
    cue(GateClose,v.gate==4 && last.gate!=4);
    cue(Roar,transition(roar));
    cue(Fire,n[10]>count[10]);
    cue(Roll,n[14]>count[14]);
    cue(BeanSpawn,n[9]>count[9]);

    cue(Angry,mad(.75f));
    cue(IntroA,at(.97f+8.f/24));
    cue(IntroB,at(.97f+21.f/24));
    cue(Effort,at(.97f+62.f/24) || (v.action==1 && last.action!=1) || transition(1.f/24));
    cue(Pop,mad(10.f/24) || mad(2.28f));
    cue(Grab,transition(change));
    cue(Hands,hand(11.f/24) || hand(19.f/24));
    cue(Go,transition(point+2.f/24));
    cue(Yank,transition(change-2.f/24));
    cue(Cane,transition(change-8.f/24));
    cue(Split,v.boss_id==2 && n[6]>2 && count[6]<=2);
    cue(Reform,v.boss_id==2 && n[6]<=2 && count[6]>2);
    cue(JawDeath,last.boss_id==5 && !v.boss_id);
    bool open=timing.open, flat=timing.flat;
    timing.update(v,s.world_time);
    cue(BeanDeath,timing.burst.t==s.world_time);
    cue(Land,!flat && timing.flat);
    cue(Jump,v.boss_id==4 && flat && !timing.flat);
    cue(LidOpen,!open && timing.open);
    cue(LidClose,open && !timing.open && v.boss_id==1);
    unsigned next=0;
    if (!v.dead && timing.running)
    {
        next|=1u<<Feet;
        if (timing.open) next|=1u<<Shoot;
    }
    out.start=next&~loops;
    out.stop|=loops&~next;
    loops=next;
    std::copy(n,n+15,count);
    last=v;
    return out;
}
}
