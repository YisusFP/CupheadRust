// Sonidos de Funfair Fever: AudioManager.Play / PlayLoop / Stop de circus_sfx_table.h, que pide circus_fx_tick.
// Volumen = AudioSource.m_Volume * bus creatures (-3.5 dB), como Forest Follies y Treetop Trouble.
#include "assets.h"
#include "audio_internal.h"
#include "circus_fx.h"
#include "circus_sfx_table.h"
#include <cstdlib>

void play_circus_sfx(AudioEngine &audio, const SoundBank &bank, const GameState &state)
{
    const float BUS = 0.668f;
    uint32_t loops;
    const uint32_t sfx = circus_fx_tick(state, loops);
    if (audio.dev)
        SDL_LockAudioDevice(audio.dev);
    if (sfx & (1u << CIRCUS_SFX_HOTDOG_DEATH)) // HotDogDeathSFX corta el baile
        stop_variant_set(audio, bank.sfx_circus[CIRCUS_SFX_HOTDOG_DANCE], CIRCUS_SFX[CIRCUS_SFX_HOTDOG_DANCE].count);
    for (int k = 0; k < CIRCUS_SFX_ROWS; ++k)
    {
        const CircusSfxDef &d = CIRCUS_SFX[k];
        const uint32_t bit = 1u << k;
        const SoundClip *takes = bank.sfx_circus[k];
        if (k >= CIRCUS_SFX_ONCE)
        {
            if (loops & ~g_circus_loops & bit)
            {
                if (takes[0].data)
                    audio_play_sfx_loop_unlocked(&audio, &takes[0], d.vol * BUS);
            }
            else if (g_circus_loops & ~loops & bit)
                stop_variant_set(audio, takes, d.count);
        }
        else if ((sfx & bit) && d.count)
        {
            const SoundClip &c = takes[std::rand() % d.count];
            if (c.data)
                audio_play_sfx_unlocked(&audio, &c, d.vol * BUS, d.pitch);
        }
    }
    g_circus_loops = loops;
    if (audio.dev)
        SDL_UnlockAudioDevice(audio.dev);
}
