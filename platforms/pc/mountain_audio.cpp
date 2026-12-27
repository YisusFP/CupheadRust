// Sonidos de Rugged Ridge: AudioManager.Play / PlayLoop / Stop de mountain_sfx_table.h, que pide mountain_fx_tick.
// Volumen = AudioSource.m_Volume * bus creatures (-3.5 dB), como Forest Follies y Treetop Trouble.
#include "assets.h"
#include "audio_internal.h"
#include "mountain_fx.h"
#include "mountain_sfx_table.h"
#include <cstdlib>

void play_mountain_sfx(AudioEngine &audio, const SoundBank &bank, const GameState &state)
{
    const float BUS = 0.668f;
    uint32_t loops;
    const uint32_t sfx = mountain_fx_tick(state, loops);
    if (audio.dev)
        SDL_LockAudioDevice(audio.dev);
    if (g_mountain_fx.hush) // ChangeState(Still) corta el chirrido de las balanzas
        for (int k : {MOUNTAIN_SFX_SCALE_UP, MOUNTAIN_SFX_SCALE_DOWN})
            stop_variant_set(audio, bank.sfx_mountain[k], MOUNTAIN_SFX[k].count);
    for (int k = 0; k < MOUNTAIN_SFX_ROWS; ++k)
    {
        const MountainSfxDef &d = MOUNTAIN_SFX[k];
        const uint32_t bit = 1u << k;
        const SoundClip *takes = bank.sfx_mountain[k];
        if (k >= MOUNTAIN_SFX_ONCE)
        {
            if (loops & ~g_mountain_loops & bit)
            {
                if (takes[0].data)
                    audio_play_sfx_loop_unlocked(&audio, &takes[0], d.vol * BUS);
            }
            else if (g_mountain_loops & ~loops & bit)
                stop_variant_set(audio, takes, d.count);
        }
        else if ((sfx & bit) && d.count)
        {
            const SoundClip &c = takes[std::rand() % d.count];
            if (c.data)
                audio_play_sfx_unlocked(&audio, &c, d.vol * BUS, d.pitch);
        }
    }
    g_mountain_loops = loops;
    if (audio.dev)
        SDL_UnlockAudioDevice(audio.dev);
}
