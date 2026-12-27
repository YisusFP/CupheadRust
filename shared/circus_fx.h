#pragma once
// Estado solo visual de Funfair Fever (circus_fx.cpp), que el core no guarda y que render_circus_actors.cpp lee al
// dibujar: destellos, Animator de la trampolin, efectos sueltos (explosiones, chispas) y monedas recogidas. Avanza una
// vez por cuadro del juego y devuelve los sonidos de ese cuadro (circus_fx_tick).
#include "ffi_core.h"
#include "tree_enemy_fx.h"

// Reloj de un clip: se reinicia al cambiar de clip. clip < 0: apagado.
struct CircusClip
{
    int clip = -1;
    float t = 0;
    void play(int c, float from = 0)
    {
        clip = c;
        t = from;
    }
};

struct CircusTrampolineFx
{
    CircusClip body, smoke;
    int blinks;       // MapNPCRandomTrigger: vueltas que faltan para el pestaneo
    bool blink, bounce; // triggers del Animator sin consumir
    bool humming;       // circus_trampoline_idle_loop
    float snore;      // sleep_sfx_cr
};

struct CircusFx
{
    bool on;
    uint16_t clip;
    float x, y, t, rot, sx, sy;
};

const int CIRCUS_COINS = 5;
const int CIRCUS_SLOTS = 40; // ranuras por tipo de actor
const int CIRCUS_FX_MAX = 64;

struct CircusFxState
{
    TreeObjFx actor[CIRCUS_KINDS * CIRCUS_SLOTS]; // destello y ultima posicion, como en Treetop Trouble
    CircusTrampolineFx tramp;
    CircusFx fx[CIRCUS_FX_MAX];
    TreeCoinFx coin[CIRCUS_COINS];
    bool blue[4];                 // color de la bola de cada corredor
    uint8_t puffs[CIRCUS_SLOTS];  // volteo del humo de cada magia (1 = x, 2 = y)
    float chatter[CIRCUS_SLOTS];  // lo que falta para que hable cada globo (<= 0: sin empezar a contar)
    float blast[3];               // desde la ultima explosion del canon, la maquina y el puesto
    bool magic;                   // hay magia en el aire (bucle de sonido)
    float clock = -1;             // CircusView.clock del ultimo tick
};
extern CircusFxState g_circus_fx;

inline int circus_slot(uint16_t id) { return (id >> 8) * CIRCUS_SLOTS + (id & 255); }

void circus_fx_reset();
// Bits CIRCUS_SFX_* (circus_sfx_table.h) que suenan en este cuadro; `loops`: los que siguen sonando.
uint32_t circus_fx_tick(const GameState &state, uint32_t &loops);
