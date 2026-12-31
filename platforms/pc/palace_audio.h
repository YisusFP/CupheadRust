// Sonidos del palacio del Rey Dado. Cada dice_<nombre>_audio.h dice que suena en un cuadro; palace_audio.cpp lo reproduce
// con el volumen, el tono y las tomas de palace_sfx.h.
#pragma once
#ifndef __PSP__ // alli solo hacen falta los avisos (platforms/psp/fight_audio.cpp)
#include "assets.h"
#endif
#include "ffi_core.h"
#include "palace_sfx.h"

namespace palace_audio
{
// Un bit por clave (`palace_sfx::<nombre>::Key`).
struct Sounds
{
    uint32_t play = 0, loops = 0, stop = 0;
    void cue(int key, bool on) { if (on) play |= 1u << key; }  // AudioManager.Play: en el cuadro en que empieza
    void loop(int key, bool on) { if (on) loops |= 1u << key; } // PlayLoop: en todos los cuadros en que deba sonar
    void cut(int key, bool on) { if (on) stop |= 1u << key; }  // Stop
};

// El nucleo conto otro aviso de sonido (`dice_<nombre>::cue`) desde la vista anterior.
template <class View> bool rang(const View &antes, const View &ahora, int cue) { return antes.cues[cue] != ahora.cues[cue]; }

#ifndef __PSP__
void load(SoundBank &bank, int level); // deja solo los sonidos de ese nivel
void unload(SoundBank &bank);
void tick(AudioEngine &audio, const SoundBank &bank, const GameState &state);
#endif
}
