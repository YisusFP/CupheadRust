#pragma once
// Menu de equipo y lista de jefes, a un texel por pixel (pack_equip_native.py). Los usa shared/equip_menu_render.cpp.
#include "SDL.h"
#include <cstdint>
namespace equip_nat {
enum Part : uint8_t { Front, Back, RingSix, RingSuper };
// Al cargar el mapa: `card` es la hoja del personaje e `icons`, la de iconos y letras.
void load(SDL_Renderer*,bool mug);
SDL_Texture* card_sheet();
SDL_Texture* icon_sheet();
// (x, y): centro de la imagen, en unidades de 1280x720 mas r->ox y r->oy. Cae en un pixel entero.
void part(SDL_Renderer*,Part,float x,float y);
void check(SDL_Renderer*,int id,float x,float y,SDL_Color);      // ChkSpriteId
void icon(SDL_Renderer*,int frame,bool back,float x,float y,float zoom,Uint8 alpha); // EquipSprite
void super_icon(SDL_Renderer*,int frame,float x,float y,Uint8 alpha);
// Una o varias lineas, colocadas como bmf_draw_text. false: falta ese tamano o algun signo, y no pinta nada.
bool text(SDL_Renderer*,int font,const char*,float x,float y,float size,SDL_Color,bool centered);
}
