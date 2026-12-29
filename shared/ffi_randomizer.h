// Modo Randomizer (core/src/randomizer). Como conectarlo: docs/MODO_RANDOMIZER.md.
#pragma once
#include <cstddef>
#include <cstdint>

struct MenuInput; // input.h

const uint8_t RANDO_OPT_WEAPONS = 1u << 0;
const uint8_t RANDO_OPT_SUPER = 1u << 1;
const uint8_t RANDO_OPT_CHARM = 1u << 2;

// Por que no sirve un codigo o una partida (0: sirve).
const uint8_t RANDO_BAD_LENGTH = 1;
const uint8_t RANDO_BAD_SYMBOL = 2;
const uint8_t RANDO_BAD_CHECK = 3;   // algun simbolo esta mal copiado
const uint8_t RANDO_BAD_VERSION = 4; // lo hizo otra version del modo

const int RANDO_BOSSES = 17;
const int RANDO_CODE_TEXT = 12; // "XXXXX-XXXXX" y el cero final
const int RANDO_SAVE_LEN = 16;
const uint8_t RANDO_NO_PLACE = 0xFF;

// Un reto en curso. Con {} no hay ninguno y todo se comporta como el juego normal.
struct RandoRun
{
    uint32_t seed;
    uint32_t cleared; // un bit por lugar; se consulta con rando_is_cleared
    uint16_t deaths;
    uint8_t options; // RANDO_OPT_*
    bool active;
    uint8_t place;                 // lugar en juego, o RANDO_NO_PLACE
    uint8_t boss_at[RANDO_BOSSES]; // MAP_ENTRY_* del jefe que toco en cada lugar
    uint8_t _pad[2];
};

// Valores de game_set_weapon, game_set_super, game_set_charm y game_set_plane_bomb.
struct RandoLoadout
{
    uint8_t shot_a, shot_b, super_art, charm, plane_bomb;
};

const uint8_t RANDO_ROW_WEAPONS = 0;
const uint8_t RANDO_ROW_SUPER = 1;
const uint8_t RANDO_ROW_CHARM = 2;
const uint8_t RANDO_ROW_SEED = 3; // izquierda y derecha: otra semilla; confirmar: escribir un codigo
const uint8_t RANDO_ROW_START = 4;

const uint8_t RANDO_ACT_NONE = 0;
const uint8_t RANDO_ACT_MOVE = 1;
const uint8_t RANDO_ACT_CHANGE = 2;
const uint8_t RANDO_ACT_ERROR = 3; // el motivo queda en `error`
const uint8_t RANDO_ACT_START = 4; // rando_start(&run, setup.seed, setup.options)
const uint8_t RANDO_ACT_BACK = 5;

// Pantalla previa al reto.
struct RandoSetup
{
    uint32_t seed;
    uint8_t row; // RANDO_ROW_*
    uint8_t options;
    bool editing; // escribiendo un codigo
    uint8_t pos;  // posicion en `code` del simbolo que se edita
    uint8_t error; // RANDO_BAD_*, o 0
    char code[RANDO_CODE_TEXT];
    uint8_t _pad[3];
};

static_assert(sizeof(RandoRun) == 32, "FFI RandoRun size mismatch");
static_assert(sizeof(RandoLoadout) == 5, "FFI RandoLoadout size mismatch");
static_assert(sizeof(RandoSetup) == 24, "FFI RandoSetup size mismatch");

extern "C"
{
    void rando_start(RandoRun *run, uint32_t seed, uint8_t options);
    // Acepta minusculas, espacios y el codigo sin guion. Devuelve 0 o RANDO_BAD_*; si falla, `run` no cambia.
    uint8_t rando_start_code(RandoRun *run, const char *code, size_t len);
    void rando_code(const RandoRun *run, char (*out)[RANDO_CODE_TEXT]);

    // Entra a un lugar del mapa (MAP_ENTRY_*) y devuelve la entrada cuyo nivel hay que cargar.
    uint8_t rando_enter(RandoRun *run, uint8_t entry);
    // Lo mismo sin entrar, para la tarjeta del mapa.
    uint8_t rando_fight_at(const RandoRun *run, uint8_t entry);
    // Recibe el equipo de la partida y lo cambia por el del lugar en juego.
    void rando_loadout(const RandoRun *run, RandoLoadout *loadout);
    // Fin de un intento en el lugar en juego.
    void rando_result(RandoRun *run, uint8_t won);
    uint8_t rando_is_cleared(const RandoRun *run, uint8_t entry);
    uint8_t rando_finished(const RandoRun *run); // vencidos los 17 jefes

    void rando_save(const RandoRun *run, uint8_t (*out)[RANDO_SAVE_LEN]);
    uint8_t rando_load(RandoRun *run, const uint8_t (*data)[RANDO_SAVE_LEN]); // 0 o RANDO_BAD_*

    // `entropy`: reloj o ticks. Un cuadro de la pantalla devuelve RANDO_ACT_*.
    void rando_setup_init(RandoSetup *setup, uint32_t entropy, uint8_t options);
    uint8_t rando_setup_update(RandoSetup *setup, const MenuInput *input);
    uint8_t rando_setup_type(RandoSetup *setup, uint8_t ch); // teclado o portapapeles, con `editing`
}
