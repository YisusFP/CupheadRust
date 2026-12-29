// El palacio del Rey Dado (core/src/levels/dice_palace/ y core/src/init/palace.rs). Lo incluye ffi_core.h.
//
// Orden de llamadas de la plataforma (platforms/pc/palace.cpp):
//   dice_hub_reset(&hub, semilla)               al entrar desde el mapa y en cada reintento
//   game_init_dice, dificultad, armas, amuleto  y al final dice_hub_enter(&estado, &hub)
//   dice_hub_next(&estado)                      en el tablero, cada cuadro: nivel que toca cargar (0 = ninguno)
//   dice_hub_leave(&estado, &hub)               al salir del tablero y al ganar un minijefe
//
// Si cambias una vista, cambia a la vez su `view.rs`, su struct de aqui y sus FFI_AT (posicion y tamano de cada campo).
// `dice_palace::ffi` (core/src/levels/dice_palace/ffi.rs) lee este archivo y falla si algo no coincide con Rust.
#pragma once
#include <cstddef>
#include <cstdint>

// El archivo se incluye desde ffi_core.h, que ya trae PlaneView y GameState.
#define FFI_AT(type, field, offset, size) \
    static_assert(offsetof(type, field) == offset && sizeof(type::field) == size, "FFI " #type "::" #field " moved")

// Tablero, pelea final o minijefe. En PSP el nucleo no los trae.
inline bool level_is_palace(uint8_t level) { return level >= LEVEL_KING_DICE && level <= LEVEL_DICE_ROULETTE; }
// Los dos minijefes de avion.
inline bool level_is_palace_plane(uint8_t level) { return level == LEVEL_DICE_HORSE || level == LEVEL_DICE_MEMORY; }

// `DicePalaceMainLevelGameInfo`: lo que se conserva entre el tablero y los minijefes. Lo guarda la plataforma.
struct Hub
{
    float super_meter;
    // Segundos jugados en todas las peleas (`Level.ScoringData.time`).
    float time;
    // `SAFE_INDEXES`: bit `i` = la casilla `i` ya esta libre.
    uint16_t safe;
    // `PLAYER_SPACES_MOVED` (0 = salida, 13 = volver a empezar).
    uint8_t moved;
    // `TURN_COUNTER`.
    uint8_t turns;
    // `HEART_INDEXES`: casillas con un corazon (-1 = ya lo tomo).
    int8_t hearts[3];
    // Vida con la que se llega al siguiente nivel (0 = aun no se ha jugado ninguno).
    uint8_t hp;
    // Corazones ganados en el tablero que no se han perdido.
    uint8_t bonus_hp;
    // `!IS_FIRST_ENTRY`.
    bool entered;
    // `PLAYED_INTRO_SFX`.
    bool greeted;
    uint8_t pad;
};
static_assert(sizeof(Hub) == 20, "FFI Hub size mismatch");
FFI_AT(Hub, super_meter, 0, 4);
FFI_AT(Hub, time, 4, 4);
FFI_AT(Hub, safe, 8, 2);
FFI_AT(Hub, moved, 10, 1);
FFI_AT(Hub, turns, 11, 1);
FFI_AT(Hub, hearts, 12, 3);
FFI_AT(Hub, hp, 15, 1);
FFI_AT(Hub, bonus_hp, 16, 1);
FFI_AT(Hub, entered, 17, 1);
FFI_AT(Hub, greeted, 18, 1);
FFI_AT(Hub, pad, 19, 1);

// --- King Dice: el tablero y la pelea final (`LEVEL_KING_DICE`, core/src/levels/dice_palace/court/view.rs) ---
constexpr size_t DICE_KING_CUES = 6;
constexpr size_t DICE_KING_CARDS = 16;
struct KingCard
{
    // `transform` de la carta.
    float x;
    float y;
    // Segundos desde que salio: 5 cuadros de `intro` y despues 16 de `walk`, a 24 fps.
    float t;
    // 1 = trebol, 2 = corazon (rosa).
    uint8_t kind;
    // Va hacia la izquierda: se dibuja espejada.
    bool mirror;
    // Orden de dibujo dentro de su tanda.
    uint8_t order;
    // Se puede parrear ahora.
    bool pink;
};
static_assert(sizeof(KingCard) == 16, "FFI KingCard size mismatch");
FFI_AT(KingCard, x, 0, 4);
FFI_AT(KingCard, y, 4, 4);
FFI_AT(KingCard, t, 8, 4);
FFI_AT(KingCard, kind, 12, 1);
FFI_AT(KingCard, mirror, 13, 1);
FFI_AT(KingCard, order, 14, 1);
FFI_AT(KingCard, pink, 15, 1);

struct CourtView
{
    float hp;
    float max_hp;
    float hit_flash;
    // Clip del Rey Dado (`king::INTRO..DEATH`) y segundos en el.
    float king_t;
    float die_x;
    float die_y;
    float die_t;
    float marker_x;
    float marker_y;
    // Grados.
    float marker_rot;
    // Segundos del corazon ganado (negativo = no se ve) y donde sale.
    float heart_t;
    float heart_x;
    float heart_y;
    // Segundos de la pelea final: tarjeta `READY? WALLOP!` desde 0, y la meta parpadea cada 0,1 s.
    float battle_t;
    // Bit `i` = la casilla `i` se dibuja ganada.
    uint16_t safe;
    // Bit `i` = la casilla `i` tiene corazon.
    uint16_t hearts;
    uint8_t king;
    // El ataque va por la izquierda.
    bool king_left;
    // 0 = escondido, 1 = girando, 2 = numero elegido, 3 = se deshace.
    uint8_t die;
    // Numero que se ve (1..=3).
    uint8_t die_face;
    bool die_reverse;
    // La ficha viaja (animacion `Move`).
    bool marker_moves;
    uint8_t moved;
    bool battle;
    bool attacking;
    bool dead;
    uint8_t difficulty;
    // Nivel que toca cargar (0 = ninguno).
    uint8_t next;
    // Contadores de sonido (`Cue`).
    uint8_t cues[DICE_KING_CUES];
    uint8_t n_cards;
    uint8_t pad;
    KingCard cards[DICE_KING_CARDS];
};
static_assert(sizeof(CourtView) == 336, "FFI CourtView size mismatch");
FFI_AT(CourtView, hp, 0, 4);
FFI_AT(CourtView, max_hp, 4, 4);
FFI_AT(CourtView, hit_flash, 8, 4);
FFI_AT(CourtView, king_t, 12, 4);
FFI_AT(CourtView, die_x, 16, 4);
FFI_AT(CourtView, die_y, 20, 4);
FFI_AT(CourtView, die_t, 24, 4);
FFI_AT(CourtView, marker_x, 28, 4);
FFI_AT(CourtView, marker_y, 32, 4);
FFI_AT(CourtView, marker_rot, 36, 4);
FFI_AT(CourtView, heart_t, 40, 4);
FFI_AT(CourtView, heart_x, 44, 4);
FFI_AT(CourtView, heart_y, 48, 4);
FFI_AT(CourtView, battle_t, 52, 4);
FFI_AT(CourtView, safe, 56, 2);
FFI_AT(CourtView, hearts, 58, 2);
FFI_AT(CourtView, king, 60, 1);
FFI_AT(CourtView, king_left, 61, 1);
FFI_AT(CourtView, die, 62, 1);
FFI_AT(CourtView, die_face, 63, 1);
FFI_AT(CourtView, die_reverse, 64, 1);
FFI_AT(CourtView, marker_moves, 65, 1);
FFI_AT(CourtView, moved, 66, 1);
FFI_AT(CourtView, battle, 67, 1);
FFI_AT(CourtView, attacking, 68, 1);
FFI_AT(CourtView, dead, 69, 1);
FFI_AT(CourtView, difficulty, 70, 1);
FFI_AT(CourtView, next, 71, 1);
FFI_AT(CourtView, cues, 72, 6);
FFI_AT(CourtView, n_cards, 78, 1);
FFI_AT(CourtView, pad, 79, 1);
FFI_AT(CourtView, cards, 80, 256);

namespace dice_rey
{
    namespace king
    {
        enum : uint8_t
        {
            INTRO = 0,
            IDLE = 1,
            REVEAL = 2,
            REVEAL_2 = 3,
            EAGER_START = 4,
            EAGER_LEFT = 5,
            TO_RIGHT = 6,
            EAGER_RIGHT = 7,
            TO_LEFT = 8,
            EAGER_TO_REVEAL = 9,
            EAT = 10,
            EAT_END = 11,
            ATTACK = 12,
            ATTACK_LOOP = 13,
            ATTACK_END = 14,
            DEATH = 15,
        };
    }
    namespace die
    {
        enum : uint8_t
        {
            HIDDEN = 0,
            SPIN = 1,
            CHOICE = 2, // Muestra el numero elegido.
            GONE = 3, // Se deshace.
        };
    }
    namespace card
    {
        enum : uint8_t
        {
            CLUB = 1,
            HEART = 2,
        };
    }
    // Avisos de sonido: posicion en `cues`. Cada uno es un contador que solo sube.
    namespace cue
    {
        enum : uint8_t
        {
            Curious = 0, // `vox_curious`.
            Laugh = 1, // `vox_laugh` (corta `vox_curious`).
            StartOver = 2, // `vox_startover` (corta `vox_curious`).
            Counter = 3, // `counter_move`.
            Heart = 4, // `pop_up`.
            Death = 5, // `vox_death` y `king_dice_death` en bucle.
        };
    }
}

// --- Tipsy Troop (`LEVEL_DICE_BOOZE`, core/src/levels/dice_palace/booze/view.rs) ---
constexpr size_t DICE_BOOZE_CUES = 10;
constexpr size_t DICE_BOOZE_PIECES = 16;
struct BoozePiece
{
    // `transform` del objeto.
    float x;
    float y;
    // Segundos en el clip.
    float t;
    // Vida que le queda (bebidas y aceitunas).
    float hp;
    uint8_t kind;
    uint8_t state;
    bool pink;
    // Le acaban de pegar.
    bool lit;
};
static_assert(sizeof(BoozePiece) == 20, "FFI BoozePiece size mismatch");
FFI_AT(BoozePiece, x, 0, 4);
FFI_AT(BoozePiece, y, 4, 4);
FFI_AT(BoozePiece, t, 8, 4);
FFI_AT(BoozePiece, hp, 12, 4);
FFI_AT(BoozePiece, kind, 16, 1);
FFI_AT(BoozePiece, state, 17, 1);
FFI_AT(BoozePiece, pink, 18, 1);
FFI_AT(BoozePiece, lit, 19, 1);

struct BoozeView
{
    float hp;
    float max_hp;
    float hit_flash;
    // Contadores de sonido (`Cue`).
    uint8_t cues[DICE_BOOZE_CUES];
    uint8_t difficulty;
    bool dead;
    uint8_t n_pieces;
    uint8_t pad[3];
    BoozePiece pieces[DICE_BOOZE_PIECES];
};
static_assert(sizeof(BoozeView) == 348, "FFI BoozeView size mismatch");
FFI_AT(BoozeView, hp, 0, 4);
FFI_AT(BoozeView, max_hp, 4, 4);
FFI_AT(BoozeView, hit_flash, 8, 4);
FFI_AT(BoozeView, cues, 12, 10);
FFI_AT(BoozeView, difficulty, 22, 1);
FFI_AT(BoozeView, dead, 23, 1);
FFI_AT(BoozeView, n_pieces, 24, 1);
FFI_AT(BoozeView, pad, 25, 3);
FFI_AT(BoozeView, pieces, 28, 320);

namespace dice_booze
{
    // `kind` de cada pieza.
    namespace piece
    {
        enum : uint8_t
        {
            None = 0,
            Decanter = 1, // `state` = clip (`drinks::INTRO..DEATH`).
            Martini = 2,
            Tumbler = 3,
            Olive = 4, // `state` = clip (`olives::APPEAR..DEATH`).
            Spray = 5, // Chorro que cae.
            Pimento = 6,
        };
    }
    namespace drink
    {
        enum : uint8_t
        {
            INTRO = 0,
            IDLE = 1,
            START = 2, // Solo el vaso: se llena antes de volcarse (`Attack_Start`).
            HOLD = 3, // Solo el vaso: `Attack_Warning`.
            ATTACK = 4,
            DEATH = 5,
        };
    }
    namespace olive
    {
        enum : uint8_t
        {
            APPEAR = 0,
            FLY = 1,
            SPIT = 2,
            DEATH = 3,
        };
    }
    // Avisos de sonido: posicion en `cues`. Cada uno es un contador que solo sube.
    namespace cue
    {
        enum : uint8_t
        {
            DecanterAttack = 0,
            DecanterSpray = 1,
            DecanterDeath = 2,
            MartiniAttack = 3,
            MartiniDeath = 4,
            TumblerAttack = 5, // `booze_tumbler_attack`; el chorro suena medio segundo despues.
            TumblerSpray = 6,
            TumblerDeath = 7,
            OliveAttack = 8,
            OliveDeath = 9,
        };
    }
}

// --- Chips Bettigan (`LEVEL_DICE_CHIPS`, core/src/levels/dice_palace/chips/view.rs) ---
constexpr size_t DICE_CHIPS_CUES = 6;
constexpr size_t DICE_CHIPS_STACK = 8;
struct ChipPiece
{
    // `transform` de la ficha.
    float x;
    float y;
    // Giro en grados, contra reloj.
    float turn;
};
static_assert(sizeof(ChipPiece) == 12, "FFI ChipPiece size mismatch");
FFI_AT(ChipPiece, x, 0, 4);
FFI_AT(ChipPiece, y, 4, 4);
FFI_AT(ChipPiece, turn, 8, 4);

struct ChipsView
{
    float hp;
    float max_hp;
    float hit_flash;
    // Segundos desde que cargo la escena (el fondo se mece con `sin(t / 1,5)` grados).
    float scene_t;
    // Segundos en el clip de la pila, de la cabeza caida y del sombrero.
    float t;
    float head_t;
    float hat_t;
    // Sitio de `MainLayer` y del sombrero.
    float body_x;
    float body_y;
    float hat_x;
    float hat_y;
    // `Chip_1` (la cabeza) a `Chip_8`.
    ChipPiece chips[DICE_CHIPS_STACK];
    // Contadores de sonido (`Cue`).
    uint8_t cues[DICE_CHIPS_CUES];
    // Clip de la pila (`anim::INTRO..CLOSE`), de la cabeza (0 = viva, `death::FALL..LAID`) y del sombrero.
    uint8_t clip;
    uint8_t head_clip;
    uint8_t hat_clip;
    uint8_t difficulty;
    bool flipped;
    // Suena `chips_spin_loop`.
    bool spinning;
    bool dead;
    uint8_t pad[3];
};
static_assert(sizeof(ChipsView) == 156, "FFI ChipsView size mismatch");
FFI_AT(ChipsView, hp, 0, 4);
FFI_AT(ChipsView, max_hp, 4, 4);
FFI_AT(ChipsView, hit_flash, 8, 4);
FFI_AT(ChipsView, scene_t, 12, 4);
FFI_AT(ChipsView, t, 16, 4);
FFI_AT(ChipsView, head_t, 20, 4);
FFI_AT(ChipsView, hat_t, 24, 4);
FFI_AT(ChipsView, body_x, 28, 4);
FFI_AT(ChipsView, body_y, 32, 4);
FFI_AT(ChipsView, hat_x, 36, 4);
FFI_AT(ChipsView, hat_y, 40, 4);
FFI_AT(ChipsView, chips, 44, 96);
FFI_AT(ChipsView, cues, 140, 6);
FFI_AT(ChipsView, clip, 146, 1);
FFI_AT(ChipsView, head_clip, 147, 1);
FFI_AT(ChipsView, hat_clip, 148, 1);
FFI_AT(ChipsView, difficulty, 149, 1);
FFI_AT(ChipsView, flipped, 150, 1);
FFI_AT(ChipsView, spinning, 151, 1);
FFI_AT(ChipsView, dead, 152, 1);
FFI_AT(ChipsView, pad, 153, 3);

namespace dice_chips
{
    namespace pile
    {
        enum : uint8_t
        {
            INTRO = 0,
            IDLE = 1,
            IDLE_2 = 2,
            OPEN = 3,
            CLOSE = 4,
        };
    }
    namespace head
    {
        enum : uint8_t
        {
            FALL = 1, // Clips de la cabeza (capa `DeathHead`).
            CRASH = 2,
            LAID = 3,
        };
    }
    namespace hat
    {
        enum : uint8_t
        {
            FLOAT_START = 0, // Clips del sombrero.
            FLOAT = 1,
            FLOAT_END = 2,
        };
    }
    // Avisos de sonido: posicion en `cues`. Cada uno es un contador que solo sube.
    namespace cue
    {
        enum : uint8_t
        {
            Intro = 0, // `chips_intro` y `vox_intro`.
            Bounce = 1, // `chips_bounce`: cada vez que empieza `Idle_2`.
            Expand = 2, // `chips_expand` y `vox_idle`.
            Shoot = 3, // `chips_shoot`: sale una tanda.
            Retract = 4, // `chips_retract` y `vox_idle`.
            Death = 5, // `vox_die` y `chips_death` en bucle.
        };
    }
}

// --- Mr. Wheezy (`LEVEL_DICE_CIGAR`, core/src/levels/dice_palace/cigar/view.rs) ---
constexpr size_t DICE_CIGAR_CUES = 9;
constexpr size_t DICE_CIGAR_PIECES = 10;
struct CigarPiece
{
    // `transform` del objeto.
    float x;
    float y;
    // Segundos en el clip.
    float t;
    uint8_t kind;
    // Espiral hacia la derecha: girada 180 grados en Z (de cabeza, no en espejo).
    bool flip;
    uint8_t pad[2];
};
static_assert(sizeof(CigarPiece) == 16, "FFI CigarPiece size mismatch");
FFI_AT(CigarPiece, x, 0, 4);
FFI_AT(CigarPiece, y, 4, 4);
FFI_AT(CigarPiece, t, 8, 4);
FFI_AT(CigarPiece, kind, 12, 1);
FFI_AT(CigarPiece, flip, 13, 1);
FFI_AT(CigarPiece, pad, 14, 2);

struct CigarView
{
    float hp;
    float max_hp;
    float hit_flash;
    // `transform` del jefe y segundos en el clip (el humo del teletransporte sale en 0,9583 y 1,4583 de `VANISH`).
    float x;
    float y;
    float t;
    // `smoker::INTRO..DEATH_LOOP`.
    uint8_t clip;
    // En espejo: mira a la derecha.
    bool flip;
    // Cenicero del jefe; en el otro se ve la ceniza (`leftAsh`, `rightAsh`).
    bool on_right;
    bool dead;
    uint8_t difficulty;
    uint8_t n_pieces;
    // Contadores de sonido (`Cue`).
    uint8_t cues[DICE_CIGAR_CUES];
    uint8_t pad;
    CigarPiece pieces[DICE_CIGAR_PIECES];
};
static_assert(sizeof(CigarView) == 200, "FFI CigarView size mismatch");
FFI_AT(CigarView, hp, 0, 4);
FFI_AT(CigarView, max_hp, 4, 4);
FFI_AT(CigarView, hit_flash, 8, 4);
FFI_AT(CigarView, x, 12, 4);
FFI_AT(CigarView, y, 16, 4);
FFI_AT(CigarView, t, 20, 4);
FFI_AT(CigarView, clip, 24, 1);
FFI_AT(CigarView, flip, 25, 1);
FFI_AT(CigarView, on_right, 26, 1);
FFI_AT(CigarView, dead, 27, 1);
FFI_AT(CigarView, difficulty, 28, 1);
FFI_AT(CigarView, n_pieces, 29, 1);
FFI_AT(CigarView, cues, 30, 9);
FFI_AT(CigarView, pad, 39, 1);
FFI_AT(CigarView, pieces, 40, 160);

namespace dice_cigar
{
    // `kind` de cada pieza.
    namespace piece
    {
        enum : uint8_t
        {
            None = 0,
            Spit = 1, // Espiral de humo.
            Ghost = 2,
        };
    }
    namespace boss
    {
        enum : uint8_t
        {
            INTRO = 0, // `Intro_Start`, en bucle hasta los 2 s de la escena.
            WAKE = 1, // `Intro_End`.
            IDLE = 2,
            ATTACK = 3,
            VANISH = 4, // `Teleport`: se deshace en ceniza.
            HIDDEN = 5, // `Teleport_Warning`: ceniza que tiembla en el otro cenicero.
            APPEAR = 6, // `Teleport_End`.
            DEATH = 7,
            DEATH_LOOP = 8,
        };
    }
    // Avisos de sonido: posicion en `cues`. Cada uno es un contador que solo sube.
    namespace cue
    {
        enum : uint8_t
        {
            IntroLoopEnd = 0, // Se calla `intro_start_loop`.
            VoiceIntro = 1,
            Attack = 2,
            Teleport = 3,
            VoiceTeleport = 4,
            WarningLoop = 5, // Empieza `teleport_warning_loop`.
            Appear = 6, // Se calla el bucle; suenan `teleport_end` y `vox_warning`.
            Death = 7, // `cigar_death` y `vox_death`.
            DeathEnd = 8, // `cigar_death_end`, otra vez en cada vuelta de `DEATH_LOOP`.
        };
    }
}

// --- Pip and Dot (`LEVEL_DICE_DOMINO`, core/src/levels/dice_palace/domino/view.rs) ---
constexpr size_t DICE_DOMINO_CUES = 10;
constexpr size_t DICE_DOMINO_PIECES = 12;
constexpr size_t DICE_DOMINO_GROUPS = 6;
struct DominoPiece
{
    // `transform` del objeto.
    float x;
    float y;
    // Segundos en el clip.
    float t;
    // Grados.
    float rot;
    // Pajaro: la vida que le queda (`HitFlash` se enciende al bajar). Bola: segundos desde que nacio.
    float life;
    uint8_t kind;
    uint8_t state;
    bool flip_x;
    bool flip_y;
    bool off;
    uint8_t pad[3];
};
static_assert(sizeof(DominoPiece) == 28, "FFI DominoPiece size mismatch");
FFI_AT(DominoPiece, x, 0, 4);
FFI_AT(DominoPiece, y, 4, 4);
FFI_AT(DominoPiece, t, 8, 4);
FFI_AT(DominoPiece, rot, 12, 4);
FFI_AT(DominoPiece, life, 16, 4);
FFI_AT(DominoPiece, kind, 20, 1);
FFI_AT(DominoPiece, state, 21, 1);
FFI_AT(DominoPiece, flip_x, 22, 1);
FFI_AT(DominoPiece, flip_y, 23, 1);
FFI_AT(DominoPiece, off, 24, 1);
FFI_AT(DominoPiece, pad, 25, 3);

// Un grupo de tres picos.
struct SpikeGroup
{
    float x;
    // Segundos desde que cada pico empezo a derretirse; negativo = entero.
    float melt[3];
    // Dibujo de cada uno: 0 = `Top1`, `Mid1`, `Btm1`; 1 = `Top2`, `Mid2`, `Btm2`.
    uint8_t look[3];
    uint8_t pad;
};
static_assert(sizeof(SpikeGroup) == 20, "FFI SpikeGroup size mismatch");
FFI_AT(SpikeGroup, x, 0, 4);
FFI_AT(SpikeGroup, melt, 4, 12);
FFI_AT(SpikeGroup, look, 16, 3);
FFI_AT(SpikeGroup, pad, 19, 1);

struct DominoView
{
    float hp;
    float max_hp;
    float hit_flash;
    // `Domino`: sitio y segundos en el clip.
    float x;
    float y;
    float t;
    // Las dos mitades del piso (`DicePalaceDomino_FloorPrefab`) y la semilla de sus fichas (cambia al dar la vuelta).
    float floor_x[2];
    uint32_t floor_look[2];
    float floor_speed;
    // Segundos del clip de `MidGround` y centro de la pared.
    float mid_t;
    float wall_x;
    // Contadores de sonido (`Cue`).
    uint8_t cues[DICE_DOMINO_CUES];
    // `pair::INTRO_START..DEATH`.
    uint8_t clip;
    uint8_t difficulty;
    bool dead;
    uint8_t n_groups;
    uint8_t n_pieces;
    uint8_t pad[1];
    SpikeGroup groups[DICE_DOMINO_GROUPS];
    DominoPiece pieces[DICE_DOMINO_PIECES];
};
static_assert(sizeof(DominoView) == 524, "FFI DominoView size mismatch");
FFI_AT(DominoView, hp, 0, 4);
FFI_AT(DominoView, max_hp, 4, 4);
FFI_AT(DominoView, hit_flash, 8, 4);
FFI_AT(DominoView, x, 12, 4);
FFI_AT(DominoView, y, 16, 4);
FFI_AT(DominoView, t, 20, 4);
FFI_AT(DominoView, floor_x, 24, 8);
FFI_AT(DominoView, floor_look, 32, 8);
FFI_AT(DominoView, floor_speed, 40, 4);
FFI_AT(DominoView, mid_t, 44, 4);
FFI_AT(DominoView, wall_x, 48, 4);
FFI_AT(DominoView, cues, 52, 10);
FFI_AT(DominoView, clip, 62, 1);
FFI_AT(DominoView, difficulty, 63, 1);
FFI_AT(DominoView, dead, 64, 1);
FFI_AT(DominoView, n_groups, 65, 1);
FFI_AT(DominoView, n_pieces, 66, 1);
FFI_AT(DominoView, pad, 67, 1);
FFI_AT(DominoView, groups, 68, 120);
FFI_AT(DominoView, pieces, 188, 336);

namespace dice_domino
{
    // `kind` de cada pieza.
    namespace piece
    {
        enum : uint8_t
        {
            None = 0,
            Bird = 1, // `state` = clip (`bird::LEFT..DEATH`); `off` = las balas ya lo borraron y aun no empieza «Death».
            Ball = 2, // `state` = color (`ball::BLUE..PINK`); `t` = segundos desde el ultimo rebote, para «Bounce».
            Fx = 3, // `state` = `fx::HIT..POOF`.
        };
    }
    namespace pair
    {
        enum : uint8_t
        {
            INTRO_START = 0, // Mientras suena `intro_start_loop`.
            INTRO = 1,
            IDLE = 2,
            BIRD = 3,
            BALL = 4,
            DEATH_START = 5, // Suena `death_start_loop` hasta `EndDeathLoop` (0,5417 s).
            DEATH = 6, // Se repite hasta que se va la pantalla.
        };
    }
    namespace bird
    {
        enum : uint8_t
        {
            LEFT = 0,
            DROP_START = 1,
            DROP = 2,
            DROP_END = 3,
            RIGHT = 4,
            DEATH = 5, // Solo se ve el hijo `Death`.
        };
    }
    namespace ball
    {
        enum : uint8_t
        {
            BLUE = 1, // Color (`Variation`).
            ORANGE = 2,
            PINK = 3,
        };
    }
    namespace fx
    {
        enum : uint8_t
        {
            HIT = 1, // `Dice_Palace_Domino_Bouncy_Ball_Hit`: tres dibujos, de 8, 6 y 7 cuadros.
            BLAST = 4, // `Explosion_Small_Light`.
            POOF = 5, // `DicePalaceDomino_Effect_BirdDeath`.
        };
    }
    // Avisos de sonido: posicion en `cues`. Cada uno es un contador que solo sube.
    namespace cue
    {
        enum : uint8_t
        {
            Intro = 0,
            SwingForward = 1,
            SwingBack = 2,
            BallAttack = 3, // `dice_palace_domino_projectile_attack`.
            BirdAttack = 4,
            Death = 5, // `dice_palace_domino_death`: una vez por vuelta del clip.
            Bounce = 6, // `dice_projectile_bounce`: en cada rebote y al romperse.
            BirdDive = 7,
            BirdFlap = 8,
            BirdDeath = 9,
        };
    }
}

// --- Mangosteen (`LEVEL_DICE_EIGHT_BALL`, core/src/levels/dice_palace/eightball/view.rs) ---
constexpr size_t DICE_EIGHT_BALL_CUES = 5;
constexpr size_t DICE_EIGHT_BALL_PIECES = 22;
struct EightBallPiece
{
    // `transform` del objeto.
    float x;
    float y;
    // Segundos en el clip.
    float t;
    // Giro en grados, contra reloj.
    float rot;
    uint8_t kind;
    uint8_t state;
    uint8_t color;
    bool flip_x;
};
static_assert(sizeof(EightBallPiece) == 20, "FFI EightBallPiece size mismatch");
FFI_AT(EightBallPiece, x, 0, 4);
FFI_AT(EightBallPiece, y, 4, 4);
FFI_AT(EightBallPiece, t, 8, 4);
FFI_AT(EightBallPiece, rot, 12, 4);
FFI_AT(EightBallPiece, kind, 16, 1);
FFI_AT(EightBallPiece, state, 17, 1);
FFI_AT(EightBallPiece, color, 18, 1);
FFI_AT(EightBallPiece, flip_x, 19, 1);

struct EightBallView
{
    float hp;
    float max_hp;
    float hit_flash;
    // Segundos en el clip del jefe; en `DEATH`, desde el K.O. (tambien corre `Death_Splash`).
    float t;
    // Contadores de sonido (`Cue`).
    uint8_t cues[DICE_EIGHT_BALL_CUES];
    uint8_t difficulty;
    bool dead;
    // Clip del jefe (`mango::INTRO_START..DEATH`).
    uint8_t clip;
    uint8_t n_pieces;
    uint8_t pad[2];
    EightBallPiece pieces[DICE_EIGHT_BALL_PIECES];
};
static_assert(sizeof(EightBallView) == 468, "FFI EightBallView size mismatch");
FFI_AT(EightBallView, hp, 0, 4);
FFI_AT(EightBallView, max_hp, 4, 4);
FFI_AT(EightBallView, hit_flash, 8, 4);
FFI_AT(EightBallView, t, 12, 4);
FFI_AT(EightBallView, cues, 16, 5);
FFI_AT(EightBallView, difficulty, 21, 1);
FFI_AT(EightBallView, dead, 22, 1);
FFI_AT(EightBallView, clip, 23, 1);
FFI_AT(EightBallView, n_pieces, 24, 1);
FFI_AT(EightBallView, pad, 25, 2);
FFI_AT(EightBallView, pieces, 28, 440);

namespace dice_eightball
{
    // `kind` de cada pieza.
    namespace piece
    {
        enum : uint8_t
        {
            None = 0,
            Ball = 1, // `state` = clip (`balls::SMASH_START..FLIP_JUMP_BOIL`), `color` = tipo.
            Shadow = 2, // `DicePalaceEightBall_CueMen_Shadow` (4 cuadros y se queda en el ultimo).
            Dust = 3, // `DicePalaceEightBall_CueMen_Dust`: `Dust_Front` va 50,7 px mas abajo y `Dust_Back`, 9,4.
            Shot = 4,
            Charge = 5, // `DicePalaceEightBall_Projectile_Effect`.
            Flash = 6, // `DicePalaceEightBall_Effect`.
        };
    }
    namespace boss
    {
        enum : uint8_t
        {
            INTRO_START = 0,
            INTRO = 1,
            RIGHT_IDLE = 2,
            RIGHT_TO_MIDDLE = 3,
            MIDDLE_IDLE = 4,
            MIDDLE_TO_LEFT = 5,
            LEFT_IDLE = 6,
            LEFT_TO_MIDDLE = 7,
            MIDDLE_TO_RIGHT = 8,
            ATTACK_START = 9,
            ATTACK = 10,
            ATTACK_END = 11,
            DEATH = 12,
        };
    }
    namespace ball
    {
        enum : uint8_t
        {
            SMASH_START = 0,
            SMASH_LOOP = 1,
            SMASH_END = 2,
            IDLE = 3,
            JUMP = 4,
            JUMP_BOIL = 5,
            TURN = 6,
            FLIP_BOIL = 7, // `JumpUpsideDownBoil`.
            FLIP_SMASH = 8,
            FLIP_IDLE = 9, // `UpsideDownSmashBoil`: solo despega al acabar una vuelta.
            FLIP_JUMP = 10,
            FLIP_JUMP_BOIL = 11,
        };
    }
    // Avisos de sonido: posicion en `cues`. Cada uno es un contador que solo sube.
    namespace cue
    {
        enum : uint8_t
        {
            Awake = 0, // `dice_palace_eight_ball_intro`.
            AttackStart = 1,
            Fire = 2, // `dice_palace_eight_ball_eight_attack_fire`.
            AttackEnd = 3,
            Death = 4, // `dice_palace_eight_ball_attack_death_loop`: en bucle.
        };
    }
}

// --- Phear Lap (avion) (`LEVEL_DICE_HORSE`, core/src/levels/dice_palace/horse/view.rs) ---
constexpr size_t DICE_HORSE_CUES = 6;
constexpr size_t DICE_HORSE_PIECES = 85;
struct HorsePiece
{
    // `transform` del objeto.
    float x;
    float y;
    // Segundos en el clip.
    float t;
    uint8_t kind;
    uint8_t state;
    uint8_t look;
    // Carril del caballito (0 el de atras) y bit 7 = va por el fondo.
    uint8_t lane;
};
static_assert(sizeof(HorsePiece) == 16, "FFI HorsePiece size mismatch");
FFI_AT(HorsePiece, x, 0, 4);
FFI_AT(HorsePiece, y, 4, 4);
FFI_AT(HorsePiece, t, 8, 4);
FFI_AT(HorsePiece, kind, 12, 1);
FFI_AT(HorsePiece, state, 13, 1);
FFI_AT(HorsePiece, look, 14, 1);
FFI_AT(HorsePiece, lane, 15, 1);

struct HorseView
{
    float hp;
    float max_hp;
    float hit_flash;
    // Contadores de sonido (`Cue`).
    uint8_t cues[DICE_HORSE_CUES];
    uint8_t difficulty;
    bool dead;
    uint8_t n_pieces;
    uint8_t pad[3];
    HorsePiece pieces[DICE_HORSE_PIECES];
    PlaneView plane;
};
static_assert(sizeof(HorseView) == 1908, "FFI HorseView size mismatch");
FFI_AT(HorseView, hp, 0, 4);
FFI_AT(HorseView, max_hp, 4, 4);
FFI_AT(HorseView, hit_flash, 8, 4);
FFI_AT(HorseView, cues, 12, 6);
FFI_AT(HorseView, difficulty, 18, 1);
FFI_AT(HorseView, dead, 19, 1);
FFI_AT(HorseView, n_pieces, 20, 1);
FFI_AT(HorseView, pad, 21, 3);
FFI_AT(HorseView, pieces, 24, 1360);
FFI_AT(HorseView, plane, 1384, 524);

namespace dice_horse
{
    // `kind` de cada pieza.
    namespace piece
    {
        enum : uint8_t
        {
            None = 0,
            Boss = 1, // `state` = clip (`gifts::HIDDEN..DEATH`).
            Gift = 2, // `state` = `gifts::FLY`, `TICK` o `WRAP` (se desarma).
            Shoe = 3, // `state` = 1 normal, 2 rosa; `look` = angulo / 45.
            Rider = 4, // `state` = `riders::RUN` o `BACK` (por el fondo: a media escala y volteado); `look` = dibujo (1 o 2).
            Jockey = 5, // `state` = `riders::SIT..LEAP`; `look` = dibujo (1 a 3; 4 el embozado) y, en los 5 bits altos, su vida modulo 32.
        };
    }
    namespace boss
    {
        enum : uint8_t
        {
            HIDDEN = 0,
            INTRO = 1,
            IDLE = 2,
            ATTACK = 3,
            DEATH = 4,
        };
    }
    namespace shoe
    {
        enum : uint8_t
        {
            SHOE = 1, // `kind` de las herraduras.
            SHOE_PINK = 2,
        };
    }
    namespace gift
    {
        enum : uint8_t
        {
            FLY = 1,
            TICK = 2,
            WRAP = 4,
        };
    }
    namespace rider
    {
        enum : uint8_t
        {
            RUN = 1, // `Rider::st`: cruza, espera fuera de la pantalla y vuelve por el fondo.
            BACK = 3,
        };
    }
    namespace jockey
    {
        enum : uint8_t
        {
            SIT = 0, // `Rider::act`: sentado, encogiendose, en el aire y ya sin jinete.
            CROUCH = 1,
            LEAP = 2,
            GONE = 3,
        };
    }
    // Avisos de sonido: posicion en `cues`. Cada uno es un contador que solo sube.
    namespace cue
    {
        enum : uint8_t
        {
            Intro = 0,
            Vox = 1, // `dice_palace_horse_vox`.
            Trot = 2,
            Attack = 3,
            Burst = 4, // `projectile_explo`.
            Death = 5, // `dice_horse_death` y su bucle.
        };
    }
}

// --- Mr. Chimes (avion) (`LEVEL_DICE_MEMORY`, core/src/levels/dice_palace/memory/view.rs) ---
constexpr size_t DICE_MEMORY_CUES = 7;
constexpr size_t DICE_MEMORY_CARDS = 12;
constexpr size_t DICE_MEMORY_NOTES = 36;
struct MemoryCard
{
    float x;
    float y;
    // Segundos desde que empezo a girar (`rotate_cr`: una vuelta en 0,6 s, `easeOutBack`).
    float t;
    // Dibujo: Cuphead, fichas, flores, escudo, huso, Mugman.
    uint8_t face;
    bool up;
    // Pareja ya hecha: se queda boca arriba.
    bool kept;
    // Lleva el punto rosa.
    bool pink;
};
static_assert(sizeof(MemoryCard) == 16, "FFI MemoryCard size mismatch");
FFI_AT(MemoryCard, x, 0, 4);
FFI_AT(MemoryCard, y, 4, 4);
FFI_AT(MemoryCard, t, 8, 4);
FFI_AT(MemoryCard, face, 12, 1);
FFI_AT(MemoryCard, up, 13, 1);
FFI_AT(MemoryCard, kept, 14, 1);
FFI_AT(MemoryCard, pink, 15, 1);

struct MemoryNote
{
    float x;
    float y;
    // Cuadros (60 Hz) desde que nacio: hasta `notes::WANE`, `Note_Loop`; hasta `notes::BURST`, `Note_Death`; luego
    // estalla.
    uint8_t age;
    bool on;
    uint8_t pad[2];
};
static_assert(sizeof(MemoryNote) == 12, "FFI MemoryNote size mismatch");
FFI_AT(MemoryNote, x, 0, 4);
FFI_AT(MemoryNote, y, 4, 4);
FFI_AT(MemoryNote, age, 8, 1);
FFI_AT(MemoryNote, on, 9, 1);
FFI_AT(MemoryNote, pad, 10, 2);

struct MemoryView
{
    // `transform` del mono.
    float x;
    float y;
    // Segundos en `clip` (`anim::INTRO_LOOP..DEATH`).
    float t;
    float cam_x;
    float hp;
    float max_hp;
    float hit_flash;
    // Contadores de sonido (`Cue`).
    uint8_t cues[DICE_MEMORY_CUES];
    uint8_t clip;
    // Bucles `..crane_movement` y `..shake`.
    bool crane;
    bool shaking;
    uint8_t difficulty;
    bool dead;
    // Cada nota conserva su lugar mientras vive.
    uint8_t n_notes;
    uint8_t pad[3];
    MemoryCard cards[DICE_MEMORY_CARDS];
    MemoryNote notes[DICE_MEMORY_NOTES];
    PlaneView plane;
};
static_assert(sizeof(MemoryView) == 1192, "FFI MemoryView size mismatch");
FFI_AT(MemoryView, x, 0, 4);
FFI_AT(MemoryView, y, 4, 4);
FFI_AT(MemoryView, t, 8, 4);
FFI_AT(MemoryView, cam_x, 12, 4);
FFI_AT(MemoryView, hp, 16, 4);
FFI_AT(MemoryView, max_hp, 20, 4);
FFI_AT(MemoryView, hit_flash, 24, 4);
FFI_AT(MemoryView, cues, 28, 7);
FFI_AT(MemoryView, clip, 35, 1);
FFI_AT(MemoryView, crane, 36, 1);
FFI_AT(MemoryView, shaking, 37, 1);
FFI_AT(MemoryView, difficulty, 38, 1);
FFI_AT(MemoryView, dead, 39, 1);
FFI_AT(MemoryView, n_notes, 40, 1);
FFI_AT(MemoryView, pad, 41, 3);
FFI_AT(MemoryView, cards, 44, 192);
FFI_AT(MemoryView, notes, 236, 432);
FFI_AT(MemoryView, plane, 668, 524);

namespace dice_memory
{
    namespace boss
    {
        enum : uint8_t
        {
            INTRO_LOOP = 0,
            INTRO = 1,
            CLOSED = 2,
            SHAKE = 3,
            ATTACK_A = 4, // `Open_Attack_A` y `_B`: se abre a disparar, desde cerrado y ya abierto.
            ATTACK_B = 5,
            BRACE_A = 6, // `Open_Attack_Anti` y `_Anti_B`: el mismo clip, pero el primero acaba su vuelta antes de soltar.
            BRACE_B = 7,
            RELEASE = 8, // `Open_Attack_End` e `Idle_Open_Start`; el controlador los repite para cada ataque.
            OPENING = 9,
            OPEN = 10,
            CLOSING = 11,
            DEATH = 12,
        };
    }
    // Avisos de sonido: posicion en `cues`. Cada uno es un contador que solo sube.
    namespace cue
    {
        enum : uint8_t
        {
            Intro = 0, // `dice_palace_memory_monkey_intro`.
            Clatter = 1, // `..open_to_close`: solo suena mientras baja, una vez por vuelta del clip.
            Attack = 2, // `..open_attack` y `..attack_end`.
            AttackEnd = 3,
            Angry = 4, // `vox_angry` (en la entrada suena 0,125 s despues) y `vox_anticipation`.
            Anticipation = 5,
            Death = 6,
        };
    }
}

// --- Hopus Pocus (`LEVEL_DICE_RABBIT`, core/src/levels/dice_palace/rabbit/view.rs) ---
constexpr size_t DICE_RABBIT_CUES = 11;
constexpr size_t DICE_RABBIT_PIECES = 19;
struct RabbitPiece
{
    // `transform` del objeto.
    float x;
    float y;
    // Segundos en el clip.
    float t;
    // Opacidad (0 a 1).
    float alpha;
    // Grados, contra el reloj.
    float angle;
    uint8_t kind;
    uint8_t state;
    bool alt;
    // El clip va media vuelta adelantado.
    bool half;
};
static_assert(sizeof(RabbitPiece) == 24, "FFI RabbitPiece size mismatch");
FFI_AT(RabbitPiece, x, 0, 4);
FFI_AT(RabbitPiece, y, 4, 4);
FFI_AT(RabbitPiece, t, 8, 4);
FFI_AT(RabbitPiece, alpha, 12, 4);
FFI_AT(RabbitPiece, angle, 16, 4);
FFI_AT(RabbitPiece, kind, 20, 1);
FFI_AT(RabbitPiece, state, 21, 1);
FFI_AT(RabbitPiece, alt, 22, 1);
FFI_AT(RabbitPiece, half, 23, 1);

struct RabbitView
{
    float hp;
    float max_hp;
    float hit_flash;
    // Contadores de sonido (`Cue`).
    uint8_t cues[DICE_RABBIT_CUES];
    uint8_t difficulty;
    bool dead;
    uint8_t n_pieces;
    uint8_t pad[2];
    RabbitPiece pieces[DICE_RABBIT_PIECES];
};
static_assert(sizeof(RabbitView) == 484, "FFI RabbitView size mismatch");
FFI_AT(RabbitView, hp, 0, 4);
FFI_AT(RabbitView, max_hp, 4, 4);
FFI_AT(RabbitView, hit_flash, 8, 4);
FFI_AT(RabbitView, cues, 12, 11);
FFI_AT(RabbitView, difficulty, 23, 1);
FFI_AT(RabbitView, dead, 24, 1);
FFI_AT(RabbitView, n_pieces, 25, 1);
FFI_AT(RabbitView, pad, 26, 2);
FFI_AT(RabbitView, pieces, 28, 456);

namespace dice_rabbit
{
    // `kind` de cada pieza.
    namespace piece
    {
        enum : uint8_t
        {
            None = 0,
            Rabbit = 1, // `state` = clip (`boss::INTRO..DEATH`).
            Platform = 2,
            Orb = 3, // `state` = 1 si es dorada.
            Card = 4, // `state` = palo (0 a 2) o 3 si es rosa; `alt` = clip de ataque.
            Dust = 5, // `Rabbit_Skull_Dust`.
        };
    }
    namespace boss
    {
        enum : uint8_t
        {
            INTRO = 0,
            INTRO_CONTINUE = 1,
            IDLE_START = 2,
            IDLE = 3,
            ATTACK_START = 4,
            ATTACK = 5,
            ATTACK_END = 6,
            DEATH = 7,
        };
    }
    // Avisos de sonido: posicion en `cues`. Cada uno es un contador que solo sube.
    namespace cue
    {
        enum : uint8_t
        {
            IntroContinue = 0,
            IdleRock = 1,
            IdleVox = 2,
            StickTwirl = 3, // Empieza el bucle `stick_twirl`; se para con `AttackStart` o `Death`.
            AttackStart = 4,
            AttackLoop = 5, // Empieza `attack_loop` (o sigue, si ya sonaba); se para con `AttackEnd` o `Death`.
            AttackEnd = 6,
            CardsAppear = 7, // `projectile_magic_start`, `projectile_laser` y `projectile_explo`.
            CardsLaunch = 8,
            RingBurst = 9,
            Death = 10,
        };
    }
}

// --- Pirouletta (`LEVEL_DICE_ROULETTE`, core/src/levels/dice_palace/roulette/view.rs) ---
constexpr size_t DICE_ROULETTE_CUES = 8;
constexpr size_t DICE_ROULETTE_PIECES = 20;
struct RoulettePiece
{
    // `transform` del objeto.
    float x;
    float y;
    // Segundos en el clip.
    float t;
    uint8_t kind;
    uint8_t state;
    // Ficha con los clips `A` (`isOffset`).
    bool offset;
    // Le acaban de pegar.
    bool lit;
};
static_assert(sizeof(RoulettePiece) == 16, "FFI RoulettePiece size mismatch");
FFI_AT(RoulettePiece, x, 0, 4);
FFI_AT(RoulettePiece, y, 4, 4);
FFI_AT(RoulettePiece, t, 8, 4);
FFI_AT(RoulettePiece, kind, 12, 1);
FFI_AT(RoulettePiece, state, 13, 1);
FFI_AT(RoulettePiece, offset, 14, 1);
FFI_AT(RoulettePiece, lit, 15, 1);

struct RouletteView
{
    float hp;
    float max_hp;
    float hit_flash;
    // Contadores de sonido (`Cue`).
    uint8_t cues[DICE_ROULETTE_CUES];
    uint8_t difficulty;
    bool dead;
    uint8_t n_pieces;
    // El jugador ya cayo: el mezclador del original calla los efectos (`Snapshots.Death`).
    bool player_down;
    RoulettePiece pieces[DICE_ROULETTE_PIECES];
};
static_assert(sizeof(RouletteView) == 344, "FFI RouletteView size mismatch");
FFI_AT(RouletteView, hp, 0, 4);
FFI_AT(RouletteView, max_hp, 4, 4);
FFI_AT(RouletteView, hit_flash, 8, 4);
FFI_AT(RouletteView, cues, 12, 8);
FFI_AT(RouletteView, difficulty, 20, 1);
FFI_AT(RouletteView, dead, 21, 1);
FFI_AT(RouletteView, n_pieces, 22, 1);
FFI_AT(RouletteView, player_down, 23, 1);
FFI_AT(RouletteView, pieces, 24, 320);

namespace dice_roulette
{
    // `kind` de cada pieza.
    namespace piece
    {
        enum : uint8_t
        {
            None = 0,
            Wheel = 1, // `state` = clip (`wheel::INTRO..DEATH`).
            Chip = 2, // `state` = clip (`platforms::IDLE..BACK`; `BACK` es `FLIP` al reves).
            Marble = 3, // `state` = `marbles::FALLING` o `SPLASH..`.
            Launch = 4, // Canicas que salen hacia arriba.
        };
    }
    namespace boss
    {
        enum : uint8_t
        {
            INTRO = 0,
            TRAVEL = 1,
            START = 2,
            LOOP = 3,
            END = 4,
            DEATH = 5,
        };
    }
    namespace chip
    {
        enum : uint8_t
        {
            IDLE = 0,
            FLIP = 1, // `*_Transition`: crece de 0,83 a 1 en 7 cuadros.
            OPEN = 2, // `*_Boil`: volteada.
            BACK = 3, // `*_Transition_Reverse` (el mismo clip al reves).
        };
    }
    namespace marble
    {
        enum : uint8_t
        {
            FALLING = 1,
            SPLASH = 2, // `marble_splash_a`, `_b` y `_c` son `SPLASH`, `SPLASH + 1` y `SPLASH + 2`.
        };
    }
    // Avisos de sonido: posicion en `cues`. Cada uno es un contador que solo sube.
    namespace cue
    {
        enum : uint8_t
        {
            Intro = 0,
            AttackStart = 1,
            BallsStart = 2, // `attack_loop`, `balls_start` y `balls_shoot_loop`.
            BallsEnd = 3, // `balls_end` (corta `balls_shoot_loop`).
            AttackEnd = 4, // `attack_end` (corta `attack_loop`).
            Splat = 5,
            Travel = 6, // Una vez por vuelta de `Roulette_Travel`.
            Death = 7,
        };
    }
}

extern "C"
{
    // 0 = ese nivel no esta portado y el estado no se toca (en PSP, siempre).
    int32_t game_init_dice(GameState *state, uint8_t level, uint32_t seed);
    void dice_hub_reset(Hub *hub, uint32_t seed);
    void dice_hub_enter(GameState *state, const Hub *hub);
    void dice_hub_leave(const GameState *state, Hub *hub);
    uint8_t dice_hub_next(const GameState *state);
    int32_t king_dice_view(const GameState *state, CourtView *out);
    int32_t dice_booze_view(const GameState *state, BoozeView *out);
    int32_t dice_chips_view(const GameState *state, ChipsView *out);
    int32_t dice_cigar_view(const GameState *state, CigarView *out);
    int32_t dice_domino_view(const GameState *state, DominoView *out);
    int32_t dice_eightball_view(const GameState *state, EightBallView *out);
    int32_t dice_horse_view(const GameState *state, HorseView *out);
    int32_t dice_memory_view(const GameState *state, MemoryView *out);
    int32_t dice_rabbit_view(const GameState *state, RabbitView *out);
    int32_t dice_roulette_view(const GameState *state, RouletteView *out);
    // Colliders de este cuadro en cualquiera de los diez niveles: [tipo, x, y, a, b, angulo] (core/src/levels/dice_palace/shapes.rs).
    uint32_t dice_debug_shapes(const GameState *state, float (*out)[6], uint32_t cap);
}
constexpr uint32_t DICE_MAX_SHAPES = 160;

#undef FFI_AT
