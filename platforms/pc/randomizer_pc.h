// Modo Randomizer en PC (docs/MODO_RANDOMIZER.md). Trabaja desde main.cpp: las escenas no saben que existe.
#pragma once
#include <SDL.h>
#include <cstdint>
struct App;
struct RandoSetup;

// Lee `--randomizer [codigo | continue]`. Devuelve -1 si el juego sigue, o el codigo con el que hay que salir.
int randomizer_begin(App &app, int argc, char **argv);
// Teclas de la pantalla previa. Verdadero si se quedo con el evento.
bool randomizer_event(App &app, const SDL_Event &event);
// Al principio de cada vuelta del bucle, despues de leer los controles. Verdadero si ya dibujo el cuadro.
bool randomizer_frame(App &app);
// Entre step_retry y step_simulation: pone el equipo del lugar antes del primer paso de la pelea.
void randomizer_gear(App &app);

// randomizer_setup.cpp: dibujo y teclado de la pantalla previa.
void rando_setup_draw(App &app, const RandoSetup &setup);
// Verdadero si se quedo con la tecla; `act` recibe el RANDO_ACT_*.
bool rando_setup_key(RandoSetup &setup, const SDL_KeyboardEvent &event, uint8_t &act);
const char *rando_error_text(const App &app, uint8_t error);
