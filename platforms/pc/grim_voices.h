// La mezcla de PC de los sonidos de Grim (grim_audio.h): rotacion de tomas y bucles.
#pragma once
#include "audio_internal.h"
#include "grim_audio.h"

namespace grim_audio
{
// Bajo el bloqueo de SDL. Tras una pausa se recupera la misma toma del bucle.
inline void dispatch(AudioEngine &audio, const SoundBank &bank, const Sounds &s)
{
    static_assert(sizeof(bank.sfx_grim) / sizeof(SoundClip) == ClipCount, "Grim bank mismatch");
    static int cursor[SoundCount] = {};
    const auto *fx = bank.sfx_grim;
    for (int i = 0; i < SoundCount; ++i)
    {
        const unsigned mask = 1u << i;
        if (!((s.play | s.loops | s.stop) & mask)) continue;
        const Group &g = groups[i];
        if (s.stop & mask)
        {
            for (int j = 0; j < g.count; ++j) audio_stop_clip(&audio, fx + g.takes[j].clip);
            cursor[i] = (cursor[i] + 1) % g.count;
        }
        const Take &take = g.takes[cursor[i]];
        if (take.volume <= 0) continue; // meteor_a_loop esta silenciado en la escena
        if (s.play & mask)
        {
            play_clip(audio, fx[take.clip], .65f * take.volume);
            cursor[i] = (cursor[i] + 1) % g.count;
        }
        if (s.loops & mask)
        {
            bool playing = false;
            for (const auto &voice : audio.voices)
                playing |= voice.active && voice.loop && voice.clip == fx + take.clip;
            if (!playing) audio_play_sfx_loop_unlocked(&audio, fx + take.clip, .65f * take.volume);
        }
    }
}
}
