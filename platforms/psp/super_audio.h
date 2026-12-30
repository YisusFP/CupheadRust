#pragma once
#include "ffi_psp.h"
#include "audio.h"
// Super Arts II y III: solo los clips del que se lleva (72 KB el II, unos 140 el III), en IMA ADPCM.
bool open_super_audio(const GameState& state);
void close_super_audio();
void super_audio_tick(AudioEngine& audio,const GameState& state); // Cada paso de simulacion.
