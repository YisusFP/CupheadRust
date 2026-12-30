#pragma once
// Que dibujo del jugador toca: PLAYER_CLIPS (los .anim del juego) y la hoja donde esta.
//  - PC y Android: assets/player_body_{ch,mm}_N.png, con todos los dibujos de Cuphead o de Mugman.
//  - PSP: cuphead_atlas, y lo que no trae, de player_pose_{ch,mm}.bin (platforms/psp/pose_bank.h).
//  - Si falta lo suyo: el dibujo mas parecido de cuphead_atlas.
#include "render.h"
#include "player_clips.h"

struct PlayerSprite
{
    const SpriteFrame *f = nullptr;
    SDL_Texture *tex = nullptr;
    int sheet = -1; // N de player_body, o -1
    int base = -1;  // indice en CUPHEAD_FRAMES, o -1
    bool pink = false; // parry con acierto pero sin el dibujo rosa: hay que tenirlo
};

// `pink`: pausa del parry con acierto (LevelPlayerParryAnimator). Falso si no hay con que dibujarlo.
bool player_sprite(SDL_Renderer *r, const Sprite cuphead_pages[], int anim_id, float t, bool pink, PlayerSprite &out);

#ifndef __PSP__
bool player_body_exists();           // estan las hojas de los dos personajes
void player_body_load(SDL_Renderer *r); // antes de entrar al nivel; si no, al primer dibujo
void player_body_free();
#endif
