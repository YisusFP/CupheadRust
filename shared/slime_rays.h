#pragma once
#include <SDL.h>

// Rayos de luz del bosque (LightRay.cs + shader Cuphead/Sprites/LightRay): dos texturas que se
// deslizan en sentidos opuestos, recortadas por la mascara del rayo. light: 1=A 2=B 3=C 4=D 5=D(1) del slime,
// 6 = Light_Ray_a de Forest Follies (mascara A con color.a = 1).
// Devuelve una textura premultiplicada del tamano de la mascara (a 1/4 de resolucion) o nullptr.
SDL_Texture *slime_ray_texture(SDL_Renderer *r, int light, float world_time);
void slime_rays_free();
#ifdef __PSP__
// Los de Goopy en PSP (platforms/psp/light_rays.h): girado `angle` grados sobre `pivot`, relativo a `dst`.
void slime_ray_draw(SDL_Renderer *r, int light, float time, const SDL_FRect &dst, float angle, const SDL_FPoint &pivot);
#endif
