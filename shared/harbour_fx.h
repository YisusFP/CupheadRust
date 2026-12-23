#pragma once
// Estado solo visual de Perilous Piers (harbour_fx.cpp), que el core no guarda y que render_harbour_actors.cpp lee al
// dibujar: destellos, capas del Animator del pulpo y de la langosta, efectos sueltos (explosiones, burbujas, pedazos de
// iceberg, salpicaduras) y monedas recogidas. Avanza una vez por cuadro del juego (harbour_fx_tick).
#include "ffi_core.h"
#include "tree_enemy_fx.h"

// Reloj de un clip: se reinicia al cambiar de clip. clip < 0: apagado.
struct HarbourClip
{
    int clip = -1;
    float t = 0;
    void play(int c, float from = 0)
    {
        clip = c;
        t = from;
    }
};

struct HarbourFx
{
    enum Kind : uint8_t { OFF, EFFECT, DEBRIS, BUBBLE };
    Kind kind;
    uint16_t clip;
    int8_t variant; // -1: todas las pistas del clip; si no, solo la del dibujo A..D
    float x, y, t, rot, sx, sy;
    float px, py;             // posicion del tick anterior, para interpolar el dibujo
    float vx, vy;             // DEBRIS: velocidad; BUBBLE: vx = amplitud del vaiven
    float fall, life, phase;  // gravedad acumulada; tiempo hasta reventar; fase del vaiven
};

struct HarbourOctopusFx
{
    HarbourClip shine, tentacles, splash, squish, wince;
    float shine_wait;
    int shine_next;
    float front, back; // desplazamiento de TentacleFront y TentacleBack (TentacleFrontSwitch / TentacleBackSwitch)
    bool moved;
    bool struck;       // trigger PlayerShooting sin consumir
};

const int HARBOUR_COINS = 5;
const int HARBOUR_SLOTS = 32; // ranuras por tipo de actor
const int HARBOUR_FX_MAX = 96;

struct HarbourFxState
{
    TreeObjFx actor[HARBOUR_KINDS * HARBOUR_SLOTS]; // destello y ultima posicion, como en Treetop Trouble
    HarbourClip held[HARBOUR_SLOTS];                // ultimo clip con dibujo de cada cangrejo
    float spin[HARBOUR_SLOTS];                      // giro de cada bala de percebe, en vueltas por segundo
    HarbourClip lobster_splash;
    HarbourOctopusFx octopus;
    HarbourFx fx[HARBOUR_FX_MAX];
    TreeCoinFx coin[HARBOUR_COINS];
    float clock = -1; // HarbourView.clock del ultimo tick
};
extern HarbourFxState g_harbour_fx;

inline int harbour_slot(uint16_t id) { return (id >> 8) * HARBOUR_SLOTS + (id & (HARBOUR_SLOTS - 1)); }

void harbour_fx_reset();
void harbour_fx_tick(const GameState &state);
