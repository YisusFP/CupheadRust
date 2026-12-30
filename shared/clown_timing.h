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
constexpr float TICK = 1.f / 60.f;

// La intro: espera, sonrie y se sube al coche. En segundos del nivel.
constexpr float SMILE_AT = 1.42f;
constexpr float SMILE_SECS = 39 * FRAME;

// Salida del coche: segundos desde que acabo su ultima embestida. En el cuadro 11 pasa detras de la via (SwitchLayer) y
// en el 17 empieza a caer (end_bumper_car_cr).
constexpr float CAR_EXIT_SECS = 443 * TICK;
constexpr float CAR_BEHIND_TRACK = 11 * FRAME;
constexpr float CAR_FALLS = 43 * TICK;
inline float car_exit_age(const ClownView &v) { return CAR_EXIT_SECS - v.transition; }

// Los ultimos segundos de esa salida el globo ya viene subiendo, y al final se infla.
constexpr float TANK_RISES = 375 * TICK;
constexpr float INFLATE_SECS = 75 * TICK;
inline bool tank_rising(const ClownView &v) { return v.stage == CAR && v.transition > 0 && v.transition <= TANK_RISES; }

constexpr float BALLOON_EXIT_SECS = 214 * TICK;

// Salida del caballo: cuanto le queda cuando empieza a soltar a Beppi, y cuando de verdad cae (Separate).
constexpr float HORSE_EXIT_SECS = 765 * TICK;
constexpr float RIDER_SLIPS = 229 * TICK;
constexpr float RIDER_FALLS = 16 * FRAME;
constexpr float RIDER_LANDS = 46 * TICK; // clown_fall_cr: deja de gritar

// El carrusel: la sombrilla se abre a los 5.5 s y un cuadro.
constexpr float UMBRELLA_OPENS = 331 * TICK;
constexpr float FACE_IN_SECS = 24 * FRAME;
constexpr float FACE_OUT_SECS = 10 * FRAME;
constexpr float PENGUIN_IN_MOUTH = 11 * FRAME; // SwitchLayer: hasta aqui su salto se ve dentro de la boca

inline int piece_count(const ClownView &v) { return std::min<int>(v.n_pieces, CLOWN_MAX_PIECES); }
}
