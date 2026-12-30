#pragma once
// Polen de Cagney que toca a Cuphead (FlowerLevelPollenProjectile.OnCollisionPlayer): los colores de la pantalla se
// separan y ondulan (CupheadRenderer.TouchFuzzy(15, 8, 1.2)) y la musica sube y baja de tono (AudioWarble).
// En PSP: gu_pollen_effect (gu_backend.cpp) y pollenSamples (audio.cpp).
#include "chroma_shift.h"
#include "ffi_core.h"
#include "render.h"
#include <algorithm>
#include <cmath>

namespace pollen
{
constexpr float LENGTH = 2.2f; // lo que tarda BlurGamma en volver: +1/s la mitad de 1.2 s y -1/s el resto

inline float age(const GameState &state)
{
    if (state.level_id != LEVEL_FLOWER)
        return -1.0f;
    const FlowerPollenFx *fx = flower_pollen_fx(&state);
    return fx && fx->remaining > 0.0f ? LENGTH - fx->remaining : -1.0f;
}

// `unit`: ajuste de aberracion del jugador (SettingsData.chromaticAberration, de 0.5 a 1.5).
inline bool shift(const GameState &state, float unit, ChromaShift &out)
{
    const float t = age(state);
    if (t < 0.0f)
        return false;
    const float px = 720.0f / 1080.0f;
    // psychedelic_effect: 15 hasta los 1.2 s y luego -0.5 por cuadro
    const float amount = 15.0f * std::min(1.0f, std::max(0.0f, (1.7f - t) * 2.0f));
    const float phase = std::sin(8.0f * t) * amount * unit * px;
    // change_blur_cr: +1 de golpe, +1 por segundo hasta 0.6 s y -1 por segundo despues
    const float blur = 1.0f + (t < 0.6f ? t : 1.2f - t);
    if (amount > 0.0f)
        out = {0.0f, phase, 0.0f, phase * 0.5f, 0.0f, -phase, 0.0f};
    else // ya volvieron rStart, gStart y bStart (RenderCamera.prefab)
        out = {0.0f, -2.0f * px * unit, -1.0f * px * unit, 0.0f, 3.0f * px * unit, 0.0f, 0.0f};
    out.blur = std::max(0.0f, blur) * px;
    return true;
}

// Tono de la musica en este cuadro, o 0 si no hay que tocarlo. warble_pitch_cr: 0.1 por cuadro entre 0.5 y 1.5, 1 s.
struct Warble
{
    uint32_t serial = 0;
    int left = 0;
    float pitch = 1.0f;
    bool down = false;

    float tick(const GameState &state)
    {
        const FlowerPollenFx *fx = state.level_id == LEVEL_FLOWER ? flower_pollen_fx(&state) : nullptr;
        const uint32_t now = fx ? fx->serial : 0;
        if (now != serial)
        {
            serial = now;
            if (!now || fx->remaining <= 0.0f)
                return left ? (left = 0, 1.0f) : 0.0f; // pelea nueva
            left = 60;
            down = SDL_GetPerformanceCounter() & 1; // Rand.Bool
        }
        if (left <= 0)
            return 0.0f;
        if (down ? pitch > 0.5f : pitch < 1.5f)
            pitch += down ? -0.1f : 0.1f;
        else
            down = !down;
        if (--left == 0)
            pitch = 1.0f;
        return pitch;
    }
};
} // namespace pollen
