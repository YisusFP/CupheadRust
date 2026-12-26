#pragma once
// Atajos para dibujar los clips de Dr. Kahl (tools/pack_robot_atlas.py) sobre `isle2::Art`.
#include "render_isle2.h"
#include "robot_art.h"

namespace robot_draw
{
namespace art = robot_art;

inline float secs(uint32_t frames) { return float(frames) / 60.f; }
inline float length(const isle2::Art &a, int clip) { return a.clips[clip].count / a.clips[clip].fps; }

// En bucle, a `t` segundos de su inicio. (x, y) es el `transform` de Unity.
inline void loop(const isle2::Art &a, int clip, float x, float y, float t, bool flash = false, float angle = 0)
{
    a.at(clip, x, y, art::clip_scale[clip], std::fmod(std::max(0.f, t), length(a, clip)), flash, angle);
}

// Una sola pasada: al acabar se queda en el ultimo cuadro aunque el .anim sea de bucle.
inline void hold(const isle2::Art &a, int clip, float x, float y, float t, bool flash = false, float angle = 0)
{
    const float last = (a.clips[clip].count - .5f) / a.clips[clip].fps;
    a.at(clip, x, y, art::clip_scale[clip], std::max(0.f, std::min(t, last)), flash, angle);
}

// Una sola pasada: al acabar desaparece.
inline void once(const isle2::Art &a, int clip, float x, float y, float t, float angle = 0)
{
    if (t >= 0 && t < length(a, clip)) hold(a, clip, x, y, t, false, angle);
}

// Un azar fijo de 0 a 1: el mismo numero para la misma entrada, en el dibujo y en la carga de hojas de PSP.
inline float chance(uint32_t n)
{
    n = (n ^ 61u) ^ (n >> 16);
    n *= 9u;
    n ^= n >> 4;
    n *= 0x27d4eb2du;
    n ^= n >> 15;
    return float(n >> 8) / 16777216.f;
}

// `EaseUtils.easeInOutSine` de 0 a 1.
inline float ease_sine(float k) { return .5f - .5f * std::cos(3.14159265f * std::max(0.f, std::min(1.f, k))); }
}
