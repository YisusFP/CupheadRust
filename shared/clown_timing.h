#pragma once
#include "ffi_core.h"
#include <algorithm>
#include <cmath>

// Lo que comparten el dibujo (render_clown*.h) y el sonido (platforms/pc/clown_audio.h) de Beppi. Los tiempos salen de
// los AnimationClip de Unity; donde se pudo, contrastados con trace_clown_20261204_001142_av.jsonl (Steam).
namespace beppi
{
enum Stage : uint8_t { CAR, BALLOON, HORSE, SWING };
enum CarClip : uint8_t { FORWARD, BACKWARD, WARN, RUSH, BRAKE };                   // ClownView.action en el coche
enum PenguinAct : uint8_t { LEAP, ROLL, IDLE, CLAP };                              // ClownPiece.act
enum GoldAct : uint8_t { LEAVING, RETURNING, HOLDING, FALLING };                   // ClownPiece.act

constexpr float FRAME = 1.f / 24.f;

// La intro: espera, sonrie y se sube al coche. En segundos del nivel.
constexpr float SMILE_AT = 1.42f;
constexpr float SMILE_SECS = 39 * FRAME;

// Salida del coche: segundos desde que recibio el ultimo golpe. En el cuadro 11 pasa detras de la via (SwitchLayer) y
// en el 17 empieza a caer (end_bumper_car_cr).
constexpr float CAR_EXIT_SECS = 7.43f;
constexpr float CAR_BEHIND_TRACK = 11 * FRAME;
constexpr float CAR_FALLS = 17 * FRAME;
inline float car_exit_age(const ClownView &v) { return CAR_EXIT_SECS - v.transition; }

// Los ultimos segundos de esa salida el globo ya viene subiendo, y al final se infla.
constexpr float TANK_RISES = 5.34f;
constexpr float INFLATE_SECS = 1.29f;
inline bool tank_rising(const ClownView &v) { return v.stage == CAR && v.transition > 0 && v.transition <= TANK_RISES; }

constexpr float BALLOON_EXIT_SECS = 3.56f;

// Salida del caballo: cuanto le queda cuando empieza a soltar a Beppi, y cuando de verdad cae (Separate).
constexpr float RIDER_SLIPS = 4.68f;
constexpr float RIDER_FALLS = 16 * FRAME;

// El carrusel: la sombrilla se abre a los 5.5 s. La cara tarda 0.22 s en reaccionar cuando se va el tren.
constexpr float UMBRELLA_OPENS = 5.5f;
constexpr float FACE_LAG = 0.22f;
constexpr float FACE_IN_SECS = 24 * FRAME;
constexpr float FACE_OUT_SECS = 10 * FRAME;
constexpr float PENGUIN_IN_MOUTH = 11 * FRAME; // SwitchLayer: hasta aqui su salto se ve dentro de la boca

inline int piece_count(const ClownView &v) { return std::min<int>(v.n_pieces, CLOWN_MAX_PIECES); }
}
