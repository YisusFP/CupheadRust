// Modo speedrun en PC. Mira App desde fuera, una vez por vuelta: las escenas no saben que existe.
#pragma once
struct App;

// Lee `--speedrun <categoria> [--difficulty simple|regular|expert] [--nmg]` (`--speedrun list` las enumera).
// Devuelve -1 si el juego sigue, o el codigo con el que hay que salir.
int speedrun_begin(int argc, char **argv);
// Va al principio de cada vuelta del bucle, despues de leer los controles.
void speedrun_frame(App &app);
