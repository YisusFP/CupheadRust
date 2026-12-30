#pragma once
#ifndef __PSP__
#include "audio_internal.h"
#endif
#include "wally_sfx_table.h"

namespace aviary
{
// Las plumas, los huevos del hijo y la camilla pertenecen a fases excluyentes.
struct Sounds
{
    unsigned play = 0;
    Sound loop = SoundCount, stop = SoundCount;
    bool stopPant = false;
    void cue(Sound id, bool on) { if (on) play |= 1u << id; }
    bool changed() const { return play || loop != SoundCount || stop != SoundCount || stopPant; }
};
static_assert(SoundCount <= 32, "Wally cue mask overflow");

struct Heard
{
    int clip = -1, sonClip = -1;
    float t = 0, sonAge = 0;
    unsigned nurses = 0;
    Sound loop = SoundCount;

    Sounds tick(const WallyView *v, bool reset, float winTime)
    {
        Sounds out;
        if (reset || !v)
        {
            out.stop = loop;
            out.stopPant = clip == WALLY_FEATHERS_OUT || clip == WALLY_PANT;
            *this = {};
            if (!v) return out;
        }
        const auto enters = [&](int c) { return v->clip == c && clip != c; };
        // Eventos de animacion a 24 fps. El primer clip se repite antes del combate.
        const auto frame = [&](int c, int n)
        {
            return v->clip == c && v->clip_t >= n / 24.f && (clip != c || t < n / 24.f);
        };
        out.cue(IntroA, enters(WALLY_INTRO_LOOP) || (v->clip == WALLY_INTRO_LOOP && v->clip_t < t));
        out.cue(IntroB, enters(WALLY_INTRO));
        out.cue(Throat, enters(WALLY_SPIT));
        out.cue(Spit, frame(WALLY_SPIT, 1));
        out.cue(LaserWindup, enters(WALLY_LASERS));
        out.cue(LaserFire, frame(WALLY_LASERS, 25));
        out.cue(Whistle, enters(WALLY_WHISTLE));
        out.cue(FeatherStart, enters(WALLY_FEATHERS_IN));
        out.cue(Pant, enters(WALLY_FEATHERS_OUT));
        if ((clip == WALLY_FEATHERS_OUT || clip == WALLY_PANT) &&
            v->clip != WALLY_FEATHERS_OUT && v->clip != WALLY_PANT) out.stopPant = true;

        out.cue(SonShoot, v->son_clip == WALLY_SON_SHOOT && sonClip != WALLY_SON_SHOOT);
        out.cue(SonCry, v->son_clip == WALLY_SON_DIE && sonClip != WALLY_SON_DIE);
        out.cue(Nurse, (v->nurse_throws & ~nurses) != 0);
        out.cue(DumpStart, enters(WALLY_DUMP_IN));
        out.cue(HeartStart, enters(WALLY_HEART_IN));
        out.cue(HeartEnd, enters(WALLY_HEART_OUT));

        // La primera muestra de una pieza a 60 Hz tiene t=1/60. Omitir t==0 (parry+hitstop) y
        // cuadros congelados evita disparar BirdDown 9 veces seguidas al parrear el pajaro rosa.
        const bool frozen = (v->clip == clip && v->clip_t == t && v->son_clip == sonClip);
        for (int i = 0; !frozen && !v->dead && i < v->n_pieces && i < int(WALLY_MAX_PIECES); ++i)
        {
            const auto &p = v->pieces[i];
            if (p.t <= 0.f || p.t > 1.f / 60.f + .0001f) continue;
            switch (p.kind)
            {
            case WALLY_EGG_BREAK: out.cue(Explode, true); out.cue(Break, true); break;
            case WALLY_BIRD_POP: case WALLY_PINK_POP: out.cue(BirdDown, true); break;
            case WALLY_APPLE: case WALLY_BOOT: case WALLY_FISH: case WALLY_PINK_BOOT:
                out.cue(Dump, true); break;
            case WALLY_HEART_SHOT: out.cue(HeartShot, true); break;
            }
        }

        if (v->son == WALLY_SON_ALIVE) sonAge += 1.f / 60.f;
        else sonAge = 0;
        // El resultado empieza tras el K.O., 2.3 s de espera y 3 s de fundido (render_end).
        if (v->clip == WALLY_BED_DEATH && winTime < WIN_KO_LEN + 5.3f) out.loop = Death;
        else if (!v->dead && v->clip == WALLY_FEATHERS) out.loop = Feathers;
        else if (!v->dead && v->son == WALLY_SON_ALIVE && sonAge >= 58.f / 60.f) out.loop = Orbit;
        if (loop != SoundCount && loop != out.loop) out.stop = loop;
        loop = out.loop;
        clip = v->clip;
        t = v->clip_t;
        sonClip = v->son_clip;
        nurses = v->nurse_throws;
        return out;
    }
};

#ifndef __PSP__ // alli reparte fight_audio.cpp
// Bajo el bloqueo SDL de dispatch_tick_audio.
inline void dispatch(AudioEngine &audio, const SoundBank &bank, const Sounds &s)
{
    static_assert(sizeof(bank.sfx_wally) / sizeof(SoundClip) == ClipCount, "Wally bank mismatch");
    static int cursor[SoundCount] = {};
    const auto *fx = bank.sfx_wally;
    if (s.stopPant) audio_stop_clip(&audio, fx + Pant);
    if (s.stop != SoundCount) audio_stop_clip(&audio, fx + s.stop);
    for (int k = 0; k < SoundCount; ++k)
    {
        if (!(s.play & (1u << k))) continue;
        const Group &g = groups[k];
        play_clip(audio, fx[g.clip[cursor[k]]], .65f * g.volume);
        cursor[k] = (cursor[k] + 1) % g.count;
    }
    if (s.loop == SoundCount) return;
    // Pausa y reintento apagan todas las voces. Recuperar el bucle sin duplicarlo.
    for (const auto &voice : audio.voices)
        if (voice.active && voice.loop && voice.clip == fx + s.loop) return;
    audio_play_sfx_loop_unlocked(&audio, fx + s.loop, .65f * groups[s.loop].volume);
}
#endif
}
