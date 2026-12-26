#pragma once
#ifndef __PSP__
#include "audio_internal.h"
#endif
#include "djimmi_sfx_table.h"
#include <cmath>
#include <cstdint>

namespace djinni
{
static_assert(SoundCount <= 64, "Djimmi cue mask overflow");
constexpr uint64_t bit(Sound id) { return 1ull << id; }

struct Sounds
{
    uint64_t play = 0, loops = 0, stop = 0;
    void cue(Sound id, bool on) { if (on) play |= bit(id); }
    bool changed() const { return play || loops || stop; }
};

struct Heard
{
    int clip = -1, stage = -1, tomb = -1, goop = -1, tiny = -1;
    float t = 0, goopTime = 0, tinyTime = 0, stageTime = 0, lastTime = -1;
    float echoAt = -1;
    unsigned beams = 0;
    uint64_t loops = 0;

    Sounds tick(const DjimmiView *v, bool reset, float now)
    {
        Sounds out;
        if (reset || !v)
        {
            out.stop = loops;
            *this = {};
            if (!v) return out;
        }
        if (now == lastTime && stage == v->stage && !v->dead)
        {
            out.loops = loops;
            return out;
        }
        const auto enters = [&](int c) { return v->clip == c && clip != c; };
        const auto at = [](float before, float time, int frame)
        { return before < frame / 24.f && time >= frame / 24.f; };
        const auto frame = [&](int c, int n)
        { return v->clip == c && at(clip == c ? t : -1.f, v->clip_t, n); };
        const auto cycle = [](float before, float time, int frame, int period)
        {
            return std::floor((time * 24 - frame) / period) > std::floor((before * 24 - frame) / period);
        };

        bool sword = false, sphinx = false;
        for (int i = 0; !v->dead && i < v->n_pieces && i < int(DJIMMI_MAX_PIECES); ++i)
        {
            const auto &p = v->pieces[i];
            sword |= p.kind == DJIMMI_SWORD;
            sphinx |= p.kind == DJIMMI_SPHINX;
            // La espada reinicia el reloj al comenzar el giro. Las piezas nuevas
            // ya llevan un tick de vida al publicarse en la vista.
            if (p.t > 1.f / 60 + .0001f) continue;
            switch (p.kind)
            {
            case DJIMMI_SWORD:
                out.cue(SwordSpawn, p.look == 0);
                out.cue(Sword, p.look == 3 && p.t == 0);
                break;
            case DJIMMI_SKULL: out.cue(SkullShot, true); break;
            case DJIMMI_HALF: out.cue(Scarab, true); break;
            case DJIMMI_HEAD_POP: out.cue(PillarBreak, true); break;
            case DJIMMI_MUMMY: out.cue(Mummy, true); break;
            case DJIMMI_MUMMY_POP: out.cue(MummyDeath, true); out.stop |= bit(Mummy); break;
            case DJIMMI_EYE: out.cue(Eye, true); break;
            case DJIMMI_GHOST: out.cue(PuppetShot, true); break;
            case DJIMMI_TINY_SHOT: out.cue(TinyShot, true); break;
            }
        }
        out.cue(Entrance, enters(DJIMMI_APPEAR));
        out.cue(Intake, frame(DJIMMI_APPEAR_END, 27));
        out.cue(Chest, frame(DJIMMI_CHEST_IN, 8));
        out.cue(Effort, frame(DJIMMI_CHEST_IN, 10));
        out.cue(Skull, enters(DJIMMI_SKULL_SPIT));
        // El cuadro 37 coincide con el fin de Chest_Intro. Espada y esfinge
        // aparecen ese mismo tick. Las joyas se retrasan y se deducen por descarte.
        if (clip == DJIMMI_CHEST_IN && v->clip == DJIMMI_CHEST_IDLE)
        {
            out.cue(Laugh, true);
            out.cue(Escape, !sword);
            if (!sword) out.loops |= bit(sphinx ? QuietMagic : Magic);
        }
        if (v->clip == DJIMMI_CHEST_IDLE || v->clip == DJIMMI_SKULL_SPIT)
            out.loops |= loops & (bit(Magic) | bit(QuietMagic));
        if (enters(DJIMMI_CHEST_OUT))
        {
            out.cue(MagicEnd, loops & bit(Magic));
            out.cue(QuietEnd, loops & bit(QuietMagic));
        }

        out.cue(Meditate, enters(DJIMMI_MEDITATE));
        out.cue(Disappear, frame(DJIMMI_MEDITATE, 19));
        if (enters(DJIMMI_MEDITATE)) echoAt = now + 6;
        if (echoAt >= 0 && now >= echoAt)
        {
            out.cue(Echo, v->stage == DJIMMI_PILLARS);
            echoAt = -1;
        }
        if (v->stage == DJIMMI_PILLARS)
        {
            bool started = (loops & bit(PillarHum)) != 0;
            for (const auto &column : v->columns) started |= column.on != 0;
            if (started) out.loops |= bit(PillarHum) | bit(PillarCrack);
        }
        out.cue(TombIn, v->stage == DJIMMI_COFFIN && at(stageTime, v->stage_t, 24));
        out.cue(TombOut, v->tomb == DJIMMI_TOMB_CLOSE && tomb != v->tomb);
        out.cue(GoopIn, v->goop == DJIMMI_GOOP_IN && goop != v->goop);
        out.cue(GoopOut, v->goop == DJIMMI_GOOP_DEATH && goop != v->goop);
        if (v->goop == DJIMMI_GOOP_ATTACK)
        {
            const float before = goop == v->goop ? goopTime : -1.f;
            out.cue(GoopPre, at(before, v->goop_t, 2));
            out.cue(GoopAttack, at(before, v->goop_t, 14));
        }

        out.cue(Return, enters(DJIMMI_HEAD_ROLL));
        out.cue(Hand, frame(DJIMMI_MORPHING, 19));
        out.cue(Excited, frame(DJIMMI_MORPHING, 23));
        out.cue(Mobile, frame(DJIMMI_MORPHING, 81));
        if (v->clip == DJIMMI_PUPPET_IDLE)
            out.cue(Run, clip != v->clip || cycle(t, v->clip_t, 0, 32) || cycle(t, v->clip_t, 15, 32));
        out.cue(Echo, enters(DJIMMI_AIM));
        out.cue(PuppetExit, enters(DJIMMI_PUPPET_DEATH) && !v->skipped);
        out.cue(GiantVoice, frame(DJIMMI_GIANT_IN, 20));
        out.cue(Mind, frame(DJIMMI_GIANT_ATTACK, 7));
        unsigned active = 0;
        if (v->stage == DJIMMI_GIANT)
            for (int i = 0; i < DJIMMI_PYRAMIDS; ++i)
                if (v->pyramids[i].beam_t >= 0) active |= 1u << i;
        out.cue(Pyramid, (active & ~beams) != 0);
        beams = active;

        if (v->tiny_on)
        {
            const bool start = tiny != v->tiny;
            const float before = start ? -1.f : tinyTime;
            out.cue(TinyIn, start && v->tiny == DJIMMI_TINY_IN);
            out.cue(Dance, v->tiny == DJIMMI_TINY_DANCE && (start || cycle(before, v->tiny_t, 0, 22)));
            if (v->tiny == DJIMMI_TINY_WARN_UP || v->tiny == DJIMMI_TINY_WARN_DOWN)
            {
                const int first = v->tiny == DJIMMI_TINY_WARN_UP ? 7 : 6;
                out.cue(WarningShot, at(before, v->tiny_t, first) || at(before, v->tiny_t, first + 10));
            }
            out.cue(Warning, start && (v->tiny == DJIMMI_TINY_TURN_DOWN || v->tiny == DJIMMI_TINY_TURN_UP));
            out.cue(TinyDeath, start && v->tiny == DJIMMI_TINY_DEATH);
        }
        if (v->dead) out.loops = 0;
        out.stop |= loops & ~out.loops;
        loops = out.loops;
        lastTime = now;
        stage = v->stage; stageTime = v->stage_t;
        clip = v->clip; t = v->clip_t;
        tomb = v->tomb;
        goop = v->goop; goopTime = v->goop_t;
        tiny = v->tiny_on ? int(v->tiny) : -1; tinyTime = v->tiny_t;
        return out;
    }
};

#ifndef __PSP__ // alli reparte fight_audio.cpp
// Se llama con el dispositivo SDL bloqueado.
inline void dispatch(AudioEngine &audio, const SoundBank &bank, const Sounds &s)
{
    static_assert(sizeof(bank.sfx_djimmi) / sizeof(SoundClip) == ClipCount, "Djimmi bank mismatch");
    static int cursor[SoundCount] = {};
    const auto *fx = bank.sfx_djimmi;
    for (int i = 0; i < SoundCount; ++i)
    {
        const uint64_t mask = 1ull << i;
        if (!((s.play | s.stop | s.loops) & mask)) continue;
        const Group &g = groups[i];
        if (s.stop & mask)
            for (int j = 0; j < g.count; ++j) audio_stop_clip(&audio, fx + g.takes[j].clip);
        if (s.play & mask)
        {
            const Take &take = g.takes[cursor[i]];
            cursor[i] = (cursor[i] + 1) % g.count;
            if (take.volume > 0) play_clip(audio, fx[take.clip], .65f * take.volume);
        }
        if (s.loops & mask)
        {
            const Take &take = g.takes[0];
            bool playing = false;
            for (const auto &voice : audio.voices)
                playing |= voice.active && voice.loop && voice.clip == fx + take.clip;
            if (!playing) audio_play_sfx_loop_unlocked(&audio, fx + take.clip, .65f * take.volume);
        }
    }
}
#endif
}
