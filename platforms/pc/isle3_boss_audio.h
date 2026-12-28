#pragma once
#include "audio_internal.h"
#include "isle3_boss_sfx.h"
#include "mermaid_audio.h"
#include "pirate_audio.h"
#include "mouse_audio.h"
#include "robot_audio.h"
#include "sally_audio.h"
#include "train_audio.h"
#include <bitset>
#include <cmath>

// Solo los seis bancos restantes de Isla 3. Las vistas se muestrean a 60 Hz.
namespace isle3_audio
{
using Mask = std::bitset<80>;
struct Events
{
    Mask play, loops, stop;
    void cue(int id, bool on = true) { if (on) play.set(id); }
    void loop(int id, bool on) { if (on) loops.set(id); }
    bool changed() const { return play.any() || loops.any() || stop.any(); }
};

inline bool crosses(float before, float now, float at) { return before < at && now >= at; }
inline bool beat(float before, float now, int frame, int period)
{
    return now >= frame / 60.f &&
           (before < frame / 60.f || std::floor((now * 60 - frame) / period) > std::floor((before * 60 - frame) / period));
}

template<class View, class Test>
int count(const View &v, int kind, Test test)
{
    int n = 0;
    for (int i = 0; i < v.n_pieces && i < int(sizeof(v.pieces) / sizeof(v.pieces[0])); ++i)
        if (v.pieces[i].kind == kind && test(v.pieces[i])) ++n;
    return n;
}

template<class View> struct Sample
{
    const View &a, &b;
    int number(int kind) const { return count(b, kind, [](const auto &){ return true; }); }
    template<class Test> int delta(int kind, Test test) const { return count(b, kind, test) - count(a, kind, test); }
    int delta(int kind) const { return delta(kind, [](const auto &){ return true; }); }
    bool added(int kind) const { return delta(kind) > 0; }
    bool lost(int kind) const { return delta(kind) < 0; }
};

struct Memory
{
    int level = -1;
    float time = -1;
    Mask loops;
    bool dead = false;
    mouse_audio::Heard can_rat;
    sally_audio::Heard actress;
    train_audio::Heard phantom;
    bool heartCracked = false;
    int cursor[LEVEL_TRAIN - LEVEL_PIRATE + 1][80] = {};
    const Group *groups = nullptr;
    const Take *takes = nullptr;
    int size = 0;
    template<size_t N> void select(const Group (&g)[N], const Take *t)
    {
        static_assert(N <= 80, "Isle III cue mask overflow");
        groups = g; takes = t; size = int(N);
    }

    void captain(Events &e, const PirateView &a, const PirateView &b)
    {
        select(pirate::groups, pirate::takes);
        const auto heard = pirate_audio::listen(a, b, time < 0);
        const auto mask = [](uint64_t bits) { return Mask(static_cast<unsigned long long>(bits)); };
        e.play |= mask(heard.play);
        e.loops |= mask(heard.loops);
        e.stop |= mask(heard.stop);
    }

    // Sus sonidos salen de mouse_audio.h, que tambien usa la PSP.
    void werner(Events &e, const GameState &s)
    {
        select(mouse::groups, mouse::takes);
        const auto heard = can_rat.tick(s);
        for (int i = 0; i < size; ++i)
        {
            const uint64_t mask = 1ull << i;
            if (heard.play & mask) e.play.set(i);
            if (heard.loops & mask) e.loops.set(i);
            if (heard.stop & mask) e.stop.set(i);
        }
    }

    void kahl(Events &e, const RobotView &a, const RobotView &b, const GameState &s)
    {
        select(robot::groups, robot::takes);
        const auto heard = robot_audio::listen(a, b, time < 0, time, s.world_time, s.difficulty);
        const auto mask = [](uint64_t bits) { return Mask(static_cast<unsigned long long>(bits)); };
        e.play |= mask(heard.play);
        e.loops |= mask(heard.loops);
        e.stop |= mask(heard.stop);
    }

    // Sus sonidos salen de sally_audio.h, que tambien usa la PSP.
    void stageplay(Events &e, const GameState &s)
    {
        select(sally::groups, sally::takes);
        const auto heard = actress.tick(s);
        for (int i = 0; i < sally_audio::SoundCount; ++i)
        {
            const uint64_t mask = 1ull << i;
            const int event = sally_audio::EVENT[i];
            if (heard.play & mask) e.play.set(event);
            if (heard.loops & mask) e.loops.set(event);
            if (heard.stop & mask) e.stop.set(event);
        }
    }

    void cala(Events &e, const MermaidView &a, const MermaidView &b)
    {
        select(mermaid::groups, mermaid::takes);
        const auto heard = mermaid_audio::listen(a, b, time < 0);
        const auto mask = [](uint64_t bits) { return Mask(static_cast<unsigned long long>(bits)); };
        e.play |= mask(heard.play);
        e.loops |= mask(heard.loops);
        e.stop |= mask(heard.stop);
    }

    void express(Events &e, const GameState &s)
    {
        select(train::groups, train::takes);
        const auto heard = phantom.tick(s);
        const auto mask = [](uint64_t bits) { return Mask(static_cast<unsigned long long>(bits)); };
        e.play |= mask(heard.play);
        e.loops |= mask(heard.loops);
        e.stop |= mask(heard.stop);
    }

    template<class V, class Read, class Emit>
    bool sample(const GameState &s, Read read, Emit emit)
    {
        static V prev{};
        if (time < 0) prev = {};
        V next{};
        if (!read(&s, &next)) return false;
        emit(prev, next);
        prev = next;
        return true;
    }

    Events tick(const GameState &s, const SoundBank &bank)
    {
        Events e;
        if (s.level_id != level || s.world_time < time)
        {
            if (bank.isle3_sound_level == level) e.stop = loops;
            level = s.level_id;
            time = -1;
            dead = false;
            loops.reset();
            can_rat = {};
            actress = {};
            phantom = {};
        }
        if (level < LEVEL_PIRATE || level > LEVEL_TRAIN || bank.isle3_sound_level != level) return e;
        if (level == LEVEL_MOUSE || level == LEVEL_SALLY) // los fantasmas y el angel se oyen morir despues del K.O.
        {
            if (level == LEVEL_MOUSE) werner(e,s); else stageplay(e,s);
            loops=e.loops;
            time=s.world_time;
            return e;
        }
        if (level == LEVEL_TRAIN) // la entrada del fantasma suena antes de la pelea
        {
            express(e,s);
            loops=e.loops;
            time=s.world_time;
            return e;
        }
        if (dead || (time == s.world_time && !s.level_won))
        {
            e.loops = loops;
            return e;
        }
        bool won=s.level_won, ok=false;
        switch (level)
        {
        case LEVEL_PIRATE:
            ok = sample<PirateView>(s,pirate_view,[&](auto &a,auto &b){captain(e,a,b); won |= b.ko!=0;});
            break;
        case LEVEL_ROBOT:
            ok = sample<RobotView>(s,robot_view,[&](auto &a,auto &b){kahl(e,a,b,s); won |= b.dead_t!=0;});
            break;
        case LEVEL_MERMAID:
            ok = sample<MermaidView>(s,mermaid_view,[&](auto &a,auto &b){cala(e,a,b); won |= b.dead!=0;});
            break;
        }
        if (!ok)
        {
            e.loops = loops;
            return e;
        }
        if (won || s.hp<=0) e.loops.reset();
        e.stop |= loops & ~e.loops;
        loops=e.loops;
        time=s.world_time;
        dead=won;
        return e;
    }

    // El llamador ya tiene el bloqueo SDL. La pausa puede haber vaciado voces.
    void dispatch(AudioEngine &audio, const SoundBank &bank, const Events &e)
    {
        const auto *fx=bank.isle3_boss;
        for (int i=0; i<size; ++i)
        {
            if (!e.stop[i] && !e.play[i] && !e.loops[i]) continue;
            const auto &g=groups[i];
            const auto *variants=takes+g.first;
            int &index=cursor[bank.isle3_sound_level-LEVEL_PIRATE][i];
            if (e.stop[i])
            {
                for (int j=0;j<g.count;++j) audio_stop_clip(&audio,fx+variants[j].index);
                index=(index+1)%g.count;
            }
            const auto &take=variants[index];
            const auto *clip=fx+take.index;
            const float volume=.65f*take.volume;
            if (e.play[i])
            {
                play_clip(audio,*clip,volume);
                index=(index+1)%g.count;
            }
            if (e.loops[i])
            {
                bool active=false;
                for (const auto &voice:audio.voices)
                    active |= voice.active && voice.loop && voice.clip==clip;
                if (!active) audio_play_sfx_loop_unlocked(&audio,clip,volume);
            }
        }
    }
};
}
