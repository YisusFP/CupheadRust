#pragma once
#include <algorithm>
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
constexpr int HONEY_AT = 333, ZOOM_AT = 483; // la miel empieza a bajar; ya abajo, la camara se aleja
constexpr int SPIT_WAIT_AT = 271;            // `Chain`: primera espera antes de escupir
constexpr int QUEEN_TRIANGLE = 1;            // `queen::Attack`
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

// Goteras (`drip_cr` y BeeLevelHoneyDrip): la numero `i` empieza 1 o 2 s despues de la anterior. Al acabar, la mitad de
// las veces le sigue otra, de otra clase y en otro sitio, hasta cinco.
constexpr int DRIP_LINKS = 5;
constexpr float DRIP_LENGTH[6] = {18 / 24.f, 14 / 24.f, 18 / 24.f, 23 / 24.f, 27 / 24.f, 28 / 24.f};
inline float drip_start(int i) { return float(i & 1 ? i / 2 * 3 + 3 : i / 2 * 3 + (dice(i, 1) < .5f ? 1 : 2)); }

struct Drip
{
    int kind;   // 0 a 5
    float x, t; // segundos desde que empezo; negativo si aun no cae
};

// Las gotas de la hora `now` con hasta `ago` s de empezadas o que empiezan antes de `ahead` s. `last`: hora desde la que
// ya no empiezan otras (al transformarse la reina).
template <class Fn> void drips(float now, float ago, float ahead, float last, Fn fn)
{
    const int newest = int((now + ahead) / 1.5f) + 1;
    // una cadena entera dura menos de 6 s
    for (int i = std::max(0, int((now - ago - 6) / 1.5f) - 1); i <= newest; ++i)
    {
        float start = drip_start(i);
        if (start >= last) return;
        for (int link = 0; link < DRIP_LINKS; ++link)
        {
            if (start > now + ahead || (link && dice(i, link * 4 + 1) >= .5f)) break;
            const int kind = int(dice(i, link * 4 + 2) * 6) % 6;
            if (now - start < ago) fn(Drip{kind, float(int(dice(i, link * 4 + 3) * 1080) - 540), now - start});
            start += DRIP_LENGTH[kind];
        }
    }
}
// Hora a la que la reina empezo a transformarse, si lo esta haciendo.
inline float drips_end(int act, int act_t, float now) { return act == bee_cast::MORPH ? now - act_t / 60.f : 1e9f; }

// El avion parpadea cada 3 a 6 vueltas de su reposo, con un ojo u otro (IdleCount, Blink_One y Blink_Two). Devuelve
// que cuadros de `Blink` tocan en la vuelta `loop`: 0 ninguno, 1 los primeros, 2 los ultimos.
inline int blink(int loop)
{
    int at = 0;
    for (int k = 0; at <= loop; ++k)
    {
        at += 3 + int(dice(k, 90) * 4) % 4;
        if (at == loop) return dice(k, 91) < .5f ? 1 : 2;
    }
    return 0;
}
}
