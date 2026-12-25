#pragma once
#include <cstdint>

// La vista, el dibujo y el audio usan los mismos indices y tiempos.
namespace bee_cast
{
// `queen::Act` y `guard::Step` del core.
enum Act { IDLE, WARNING, SPELL_START, CHARGE, CHARGE_END, ATTACK_START, ATTACK_LOOP, REPEAT, ATTACK_END, REST, CHAIN,
           MORPH, GONE };
enum Step { WAIT, MOVE, TURN, ATTACK, LEAVE, FLY, GUARD_GONE };

// `airplane::Flight` del core.
enum Flight { AWAY, INTRO, HOVER, SAW_START, SAW_MOVE, SAW_WARN, SWIPE, SWIPE_HOLD, SAW_END, HESITATE, TURBINE,
              TURBINE_REST, DEAD };

constexpr int ANTIC_AT = 90, TOSS_AT = 255, CAST_AT = 321, MORPH_AT = 514;
}

namespace bee_stage
{
// Numero fijo entre 0 y 1: lo que en Unity sale de Random y no toca la pelea.
inline float dice(uint32_t a, uint32_t b)
{
    uint32_t h = a * 374761393u + b * 668265263u + 1274126177u;
    h = (h ^ (h >> 13)) * 1274126177u;
    return float((h ^ (h >> 16)) & 0xFFFF) / 65536.f;
}

inline float drip_start(int i) { return i * 2 + dice(i, 1); }
inline int drip_kind(int i) { return int(dice(i, 2) * 6) % 6; }
inline bool drip_pair(int i) { return dice(i, 4) < .5f; }
}
