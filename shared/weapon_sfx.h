// Sonidos de las armas no-Peashooter (claves de AudioManager de Level_Audio.prefab) y bucle de disparo por arma.
// Eventos: game_weapon_sfx() -> WSFX_* (core/src/weapons/sfx.rs).
#pragma once
#include "audio.h"
#include "ffi_core.h"

// El Peashooter original (0.18 / 0.20 en Level_Audio) queda muy bajo frente al resto de la mezcla del port:
// ganancia uniforme para los disparos del jugador.
const float WEAPON_SFX_GAIN = 2.0f;

void weapon_sfx_load();
void weapon_sfx_free();
uint8_t weapon_sfx_active(const GameState &state);
// Sonidos de un cuadro (llamar con el dispositivo bloqueado).
void weapon_sfx_play(AudioEngine &audio, uint32_t mask);
// Bucle que debe sonar en la voz 0 en tierra (nullptr = ninguno) y su volumen.
const SoundClip *weapon_sfx_loop(const GameState &state, uint32_t mask, const SoundClip *peashot_loop, float *vol);
