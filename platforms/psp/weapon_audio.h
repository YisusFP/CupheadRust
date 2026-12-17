#pragma once
#include "ffi_psp.h"
#include "sound_bank.h"

struct WeaponTick {
    const SoundClip* loop;
    float volume;
    uint32_t events;
};

bool open_weapon_audio(const GameState& state);
void close_weapon_audio();
WeaponTick weapon_tick(const GameState& state,const SoundBank& bank);
// Called under the audio semaphore, with no file reads during play.
void play_weapon_tick(AudioEngine& audio,const SoundBank& bank,const WeaponTick& tick,
                      const SoundClip*& previous);
