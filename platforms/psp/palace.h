#pragma once
// El palacio del Rey Dado en PSP, como platforms/pc/palace.cpp: tablero -> minijefe -> tablero -> pelea final, y lo que se
// conserva entre uno y otro. Solo lo incluye main.cpp. Si un minijefe aun no esta en PSP (`here`), el Rey Dado se traga la
// pantalla y se vuelve al tablero con esa casilla ganada.
#include "native.h"
#include "ffi_psp.h"
#include "audio.h"

void campaign_palace(float time,unsigned parries,unsigned supers,unsigned fights); // island_results.cpp

namespace palace {
constexpr bool here(uint8_t level){return level==LEVEL_KING_DICE || level==LEVEL_DICE_BOOZE || level==LEVEL_DICE_CHIPS || level==LEVEL_DICE_CIGAR || level==LEVEL_DICE_DOMINO || level==LEVEL_DICE_RABBIT || level==LEVEL_DICE_HORSE || level==LEVEL_DICE_MEMORY || level==LEVEL_DICE_ROULETTE || level==LEVEL_DICE_EIGHT_BALL;}
constexpr float WIN_QUIET=3.825f,WIN_LEAVE=6.425f; // desde el K.O. de un minijefe: ya no hay musica; ya esta en negro
enum Step:uint8_t { STAY, GO, OUT };

static Hub hub;
static unsigned parries,supers,fights; // de los niveles anteriores: el Hub solo lleva el tiempo
static uint8_t next;  // el que toca cargar; 0 = empezar de cero
static uint8_t solo;  // en la practica, solo ese minijefe
static uint8_t turn[LEVEL_DICE_ROULETTE-LEVEL_KING_DICE+1]; // pista de cada minijefe
static bool battle,quiet; // ya suena la musica de la pelea; ya se callo la del minijefe

static uint8_t target(){return next?next:solo?solo:LEVEL_KING_DICE;}
// Lo que viene no es lo que esta cargado: hay que traer sus hojas y sonidos.
static bool changes(uint8_t loaded){return level_is_palace(loaded) && target()!=loaded;}

static void start(GameState* s,uint32_t seed){
    if(!next){ // al entrar y en cada reintento (CleanUpRetry)
        dice_hub_reset(&hub,seed);
        parries=supers=fights=0;
    }
    battle=quiet=false;
    game_init_dice(s,target(),seed);
    next=0;
}
static void init(GameState* s,uint32_t seed){solo=0;start(s,seed);}
static void init_booze(GameState* s,uint32_t seed){solo=LEVEL_DICE_BOOZE;start(s,seed);}
static void init_chips(GameState* s,uint32_t seed){solo=LEVEL_DICE_CHIPS;start(s,seed);}
static void init_cigar(GameState* s,uint32_t seed){solo=LEVEL_DICE_CIGAR;start(s,seed);}
static void init_domino(GameState* s,uint32_t seed){solo=LEVEL_DICE_DOMINO;start(s,seed);}
static void init_rabbit(GameState* s,uint32_t seed){solo=LEVEL_DICE_RABBIT;start(s,seed);}
static void init_horse(GameState* s,uint32_t seed){solo=LEVEL_DICE_HORSE;start(s,seed);}
static void init_memory(GameState* s,uint32_t seed){solo=LEVEL_DICE_MEMORY;start(s,seed);}
static void init_roulette(GameState* s,uint32_t seed){solo=LEVEL_DICE_ROULETTE;start(s,seed);}
static void init_eightball(GameState* s,uint32_t seed){solo=LEVEL_DICE_EIGHT_BALL;start(s,seed);}

// Despues de dificultad, armas y amuleto (campaign_level).
static void enter(GameState& s){
    if(!level_is_palace(s.level_id))return;
    dice_hub_enter(&s,&hub); // con el palacio recien empezado, deja la vida que dan los amuletos
    campaign_palace(hub.time,parries,supers,fights);
}
// Ya acabo la visita al tablero (el Rey Dado se trago la pantalla) o la pelea del minijefe.
static Step leave(const GameState& s){
    if(!level_is_palace(s.level_id) || s.hp<=0)return STAY;
    const bool board=s.level_id==LEVEL_KING_DICE;
    const uint8_t mini=board?dice_hub_next(&s):0;
    if(board?!mini:!s.level_won || s.win_timer<WIN_LEAVE)return STAY;
    if(solo)return OUT;
    dice_hub_leave(&s,&hub);
    parries+=s.parries_count;
    supers+=s.super_used;
    if(!board)++fights;
    next=board && here(mini)?mini:LEVEL_KING_DICE;
    return GO;
}

// Las tres pistas del casino se turnan; StartBGMPlaylist avanza antes de empezar: la primera vez suena la segunda.
static const char* track(uint8_t level){
    static const char* const casino[]={"casino_1","casino_2","casino_3"};
    if(level==LEVEL_KING_DICE)return "kings_court";
    uint8_t& now=turn[level-LEVEL_KING_DICE];
    return casino[now=uint8_t((now+1)%3)];
}
// La musica del tablero pasa a la de la pelea. Se lee antes: abrir un archivo de `assets/audio` cuesta unos 190 ms.
static bool starts(const GameState& s){
    if(battle || s.level_id!=LEVEL_KING_DICE)return false;
    static CourtView v;
    if(!king_dice_view(&s,&v))return false;
    if(v.moved>=11)audio_preload(nullptr,0,"assets/audio/bgm_king_dice.wav",.34f);
    return battle=v.battle;
}
static bool hushes(const GameState& s){
    if(quiet || !level_is_palace(s.level_id) || s.level_id==LEVEL_KING_DICE || !s.level_won || s.win_timer<WIN_QUIET)return false;
    return quiet=true;
}
}
