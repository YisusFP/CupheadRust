#pragma once
// Estado solo visual de Rugged Ridge (mountain_fx.cpp), que el core no guarda y que el render lee al dibujar: fondos del
// elevador, Animator de las balanzas, del viento y del ciclope que se asoma, destellos, efectos sueltos (explosiones,
// trozos de plataforma, humo) y monedas recogidas. Avanza una vez por cuadro del juego y devuelve los sonidos de ese
// cuadro (mountain_fx_tick).
#include "ffi_core.h"
#include "tree_enemy_fx.h"

// Reloj de un clip: se reinicia al cambiar de clip. clip < 0: apagado.
struct MountainClip
{
    int clip = -1;
    float t = 0;
    void play(int c, float from = 0)
    {
        clip = c;
        t = from;
    }
};

struct MountainFx
{
    bool on, part; // part: SpriteDeathParts (velocidad fija y gravedad acumulada)
    uint16_t clip;
    float x, y, t, rot, sx, sy, vx, vy, fall;
};

const int MOUNTAIN_SLOTS = 16; // ranuras por tipo de actor
const int MOUNTAIN_FX_MAX = 96;
const int MOUNTAIN_LOOPS = 5;
const int MOUNTAIN_WALLS = 2, MOUNTAIN_FANS = 2;

struct MountainFxState
{
    TreeObjFx actor[MOUNTAIN_KINDS * MOUNTAIN_SLOTS]; // destello y ultima posicion, como en Treetop Trouble
    float life[MOUNTAIN_KINDS * MOUNTAIN_SLOTS];      // tiempo desde que aparecio (reloj de fuego y aceite)
    MountainClip rope[MOUNTAIN_SLOTS];
    float smoke[MOUNTAIN_SLOTS];                      // lo que falta para la proxima bocanada de cada fuego
    MountainClip wind[MOUNTAIN_FANS];
    MountainClip scale[MOUNTAIN_SCALES][2];           // plato izquierdo y derecho
    uint8_t scale_was[MOUNTAIN_SCALES];
    float tip_t;                                      // desde el ultimo castle_scales_tip_*
    bool hush;                                        // ChangeState(Still): corta castle_scales_tip_*
    float dead_t[MOUNTAIN_WALLS], blast[MOUNTAIN_WALLS];
    uint8_t spits[MOUNTAIN_WALLS];
    float loop_x[MOUNTAIN_LOOPS], loop_y[MOUNTAIN_LOOPS];       // desplazamiento de cada fondo que da vueltas
    float loop_wx[MOUNTAIN_LOOPS], loop_wy[MOUNTAIN_LOOPS];     // el del tick anterior
    float lock_x, lock_y; // camara cuando arranca el elevador
    MountainClip pupil, lid;
    float blink_wait, laugh_wait;
    MountainFx fx[MOUNTAIN_FX_MAX];
    TreeCoinFx coin[MOUNTAIN_COINS];
    bool started, flamer;  // flamer: hay una llama cerca (bucle de sonido)
    float clock;           // GameState.world_time del ultimo tick
};
extern MountainFxState g_mountain_fx;

inline int mountain_slot(uint16_t id) { return (id >> 8) * MOUNTAIN_SLOTS + (id & 255); }

void mountain_fx_reset();
// Bits MOUNTAIN_SFX_* (mountain_sfx_table.h) que suenan en este cuadro; `loops`: los que siguen sonando.
uint32_t mountain_fx_tick(const GameState &state, uint32_t &loops);
// Parte de mountain_fx_tick (mountain_fx_actors.cpp).
void mountain_fx_actors(const MountainEnemyView &en, const MountainView &v, uint32_t &sfx);
