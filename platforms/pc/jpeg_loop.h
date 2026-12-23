// Un fondo animado de pantalla completa que no cabe como texturas (el desierto de Djimmi, 288 cuadros): va en JPEG y
// un hilo decodifica el cuadro siguiente mientras se ve el actual. Formato en tools/pack_djimmi_dunes.py.
#pragma once
#include "assets.h"

// Abre el archivo y deja puesto el cuadro `frame`. False si no esta: el nivel se dibuja sin ese fondo.
bool jpeg_loop_open(SDL_Renderer *r, const char *path, int frame, Sprite &out);
// Una vez por cuadro de pantalla. `next` es el que se espera despues de `frame`.
void jpeg_loop_step(SDL_Renderer *r, int frame, int next, Sprite &out);
void jpeg_loop_close(Sprite &out);
int jpeg_loop_frames();
