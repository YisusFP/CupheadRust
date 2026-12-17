// Sonido de los niveles y del jugador por tick (antes en main.cpp): KoAudio, IntroAudio y dispatch_tick_audio.
#pragma once
#include "audio.h"
#include "ffi_core.h"
#include <cstdint>

struct SoundBank;
struct SoundClip;

// Level.knockoutSFX_cr: campana + "Knockout!" y 1.4s despues el sting de derrota.
struct KoAudio
{
    bool active;
    float timer;
    bool sting_played;
};

// Level.startBattle_cr: locutor "Ready?" al empezar y "Wallop!" en el evento StartLevel.
struct IntroAudio
{
    bool ready;
    bool begin;
    bool radish_active;
    bool radish_bonk;
    bool radish_loop;
    bool carrot_loop;
    bool devil_firewall_loop;
    bool devil_amb_loop;
    bool devil_p3_bgm;
    bool devil_swoop_spin_loop;
    bool devil_dead_loop;
};

// Corta todos los efectos y marca los bucles de Hilda Berg, las ranas y el arbol para volver a pedirlos.
void stop_all_sfx(AudioEngine *audio);
void play_clip(AudioEngine &audio, const SoundClip &clip, float vol);
// Todo el sonido de un tick fijo: one-shots y bucles del core, disparo, locutor, KO y ambientes.
void dispatch_tick_audio(AudioEngine &audio, const SoundBank &bank, const GameState &state, bool &prev_shoot,
                         bool &prev_cry, KoAudio &ko, IntroAudio &intro, float dt);
