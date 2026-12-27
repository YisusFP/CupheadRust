// Ayudas de sonido compartidas: tomas al azar deterministas, play/stop y corte general.
#include "audio_internal.h"
#include "baroness_audio.h"
#include "clown_audio.h"

uint32_t g_sfx_variant = 0;
bool g_blimp_audio_resync = false;
bool g_frogs_audio_resync = false;
uint32_t g_tree_loops = 0;
uint32_t g_circus_loops = 0;
uint32_t g_mountain_loops = 0;

const SoundClip *pick_variant(const SoundClip *set, int count)
{
    for (int i = 0; i < count; i++)
    {
        int idx = (int)((g_sfx_variant + (uint32_t)i) % (uint32_t)count);
        if (set[idx].data)
        {
            g_sfx_variant = (uint32_t)(idx + 1);
            return &set[idx];
        }
    }
    return nullptr;
}

// AudioManager.Stop(key): corta todas las tomas de una key (p. ej. slime_tombstone_slide).
void stop_variant_set(AudioEngine &audio, const SoundClip *set, int count)
{
    for (int i = 0; i < count; ++i)
        audio_stop_clip(&audio, &set[i]);
}

void play_clip(AudioEngine &audio, const SoundClip &clip, float vol)
{
    audio_play_sfx_unlocked(&audio, &clip, vol);
}

void play_variant(AudioEngine &audio, const SoundClip *set, int count, float vol)
{
    const SoundClip *clip = pick_variant(set, count);
    if (clip)
        audio_play_sfx_unlocked(&audio, clip, vol);
}

void play_variant_pitched(AudioEngine &audio, const SoundClip *set, const float *pitches, int count, float vol)
{
    for (int i = 0; i < count; i++)
    {
        int idx = (int)((g_sfx_variant + (uint32_t)i) % (uint32_t)count);
        if (set[idx].data)
        {
            g_sfx_variant = (uint32_t)(idx + 1);
            audio_play_sfx_unlocked(&audio, &set[idx], vol, pitches ? pitches[idx] : 1.0f);
            return;
        }
    }
}

void stop_all_sfx(AudioEngine *audio)
{
    audio_stop_sfx(audio);
    g_tree_loops = 0;
    g_circus_loops = 0;
    g_mountain_loops = 0;
    g_blimp_audio_resync = true;
    g_frogs_audio_resync = true;
    beppi::reset_loops();
    bonbon::reset_loops();
}
