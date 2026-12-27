#pragma once
#include "audio.h"
#include "ffi_psp.h"
bool open_fight_audio(uint8_t level);
void close_fight_audio();
void tick_fight_audio(AudioEngine& audio,const GameState& state);
void reset_fight_audio();
void silence_fight_loops(AudioEngine& audio);
