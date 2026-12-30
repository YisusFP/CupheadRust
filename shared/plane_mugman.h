#pragma once
// El avion de Mugman en PC y Android: blimp_atlas y blimp_extra_atlas solo traen al de Cuphead. Cambia esos cuadros por los
// de assets/plane_mm_N.png (plane_mm_atlas.h) y sus balas por las azules. En PSP lo hace platforms/psp/mug_pose.h.
#include "render.h"

struct BlimpAtlas;

// `r`: para cargar las hojas la primera vez. No cambia nada si juega Cuphead o faltan las hojas.
void plane_mugman(BlimpAtlas &atlas, bool extra, SDL_Renderer *r);
void plane_mugman_load(SDL_Renderer *r);
void plane_mugman_free();
