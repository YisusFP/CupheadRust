// El palacio del Rey Dado en PC (MODE_PALACE): tablero -> minijefe -> tablero -> pelea final. El nivel en curso y lo que se
// conserva entre uno y otro van en `App::palace`; las hojas, en palace_assets.cpp, y los sonidos, en palace_audio.cpp.
#pragma once
#include "app.h"

// Como se llaman en `--dice` y en sus archivos (dice_<nombre>_*), de LEVEL_KING_DICE a LEVEL_DICE_ROULETTE.
constexpr const char *PALACE_NAMES[] = {"rey", "booze", "chips", "cigar", "domino", "eightball", "horse", "memory", "rabbit", "roulette"};

uint8_t palace_level_named(const char *name); // 0 = no hay un minijefe con ese nombre
// Los llama enter_mode: hojas, sonidos y estado del nivel que toca, y su musica. `dice_hub_enter` va despues de las armas.
void palace_enter(App &app, uint32_t seed);
void palace_music(App &app);
// LevelGameOverGUI.Retry: todo se pierde y se vuelve al tablero, tambien si fue en un minijefe.
void palace_retry(App &app);
// Un minijefe vencido no lleva resultados (LevelEnd.cs, Level.IsDicePalace).
bool palace_skips_results(const App &app);
LoopStep step_palace(App &app);

void palace_assets_load(SDL_Renderer *r, Assets &assets, uint8_t level);
// El Rey Dado trae mas hojas que cualquier minijefe: solo estan cargadas las del momento (dice_rey_assets.cpp).
void dice_rey_sheets_load(SDL_Renderer *r, Assets &assets);
void dice_rey_sheets_step(SDL_Renderer *r, Assets &assets, const GameState &state); // cada cuadro
void dice_rey_sheets_stop();
