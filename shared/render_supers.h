#pragma once
// Super Arts II (invencible) y III (fantasma): render_supers.cpp. Las llama render_player.cpp.
#include "render.h"
#include "super_arts_clips.h"

// Lo que va detras del jugador: sombra, polvo, destellos, corazon y el vaso gigante mientras el jugador sale por delante.
void draw_supers_under(SDL_Renderer *r, const GameState &state);
// Falso: draw_player no la llama. Funhouse Frazzle la dibuja antes, fuera del reflejo del techo.
extern bool g_supers_under;
// Lo que va delante: la entrada con el mundo en pausa y el fantasma.
void draw_supers_over(SDL_Renderer *r, const GameState &state);
// El suelo bajo el jugador, que solo conoce quien dibuja su sombra: ahi cae la del vaso si el super empieza en el aire.
void supers_note_ground(float y);

// mat_gold_no_black: _MonochromeBase (1, 0.871, 0.129) por la luz de cada color.
extern const PaletteTone SUPER_GOLD;

#ifdef __PSP__
// platforms/psp/super_bank.h: hojas a 3/8 y manchas lisas en triangulos, solo las del super equipado.
struct SuperBankView
{
    const SuperFrame *frames; // unit 0: el cuadro son formas (psp_super_shapes)
    const SuperPiece *pieces;
    SDL_Texture *pages;
};
const SuperBankView *psp_super_bank(int super_art);
void psp_super_shapes(SDL_Renderer *r, const SuperFrame &f, float x, float y, float kx, float ky, float alpha);
#else
// Carga las hojas del super (y suelta las del otro). Las escenas lo llaman al entrar; si no, al dibujar por primera vez.
void supers_prepare(SDL_Renderer *r, int super_art, bool mugman);
// El jugador dorado: hoja con el cuadro `f` (`page`: N de player_body) en `src`, o nulo. PC lo pone; sin el, se tine.
extern SDL_Texture *(*g_gold_frame)(SDL_Renderer *r, int page, SDL_Rect &src);
#endif
