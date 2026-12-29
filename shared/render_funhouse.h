// Piezas comunes del dibujo de Funhouse Frazzle: sprites con los dos espejos y giro, mezclas y lienzos auxiliares.
#pragma once
#include "funhouse_art.h"
#include "render.h"

namespace funhouse
{
// SortingLayer de Unity en el orden en que se dibujan (indices de pack_funhouse_atlas.py).
enum Layer : uint8_t { BACKGROUND, DEFAULT, ENEMIES, PLAYER, PROJECTILES = 5, EFFECTS, FOREGROUND, HONKS = 9 };

enum Blend : uint8_t
{
    NORMAL,
    SCREEN, // mat_parry_top: el cristal de los autos (viene premultiplicado del atlas)
    CUT     // mat_alpha_masked_non_destructive_reversed: las notas, tapadas por las bocinas de las tubas
};

struct Item
{
    uint8_t layer;
    int16_t order;
    uint16_t clip; // funhouse_art::Clip
    float t, x, y, sx, sy, rot;
    bool lit;
    Blend blend;
};

struct Queue
{
    static constexpr int MAX = 320;
    Item items[MAX];
    int n = 0;

    void add(const Item &item)
    {
        if (n < MAX)
            items[n++] = item;
    }
};

// Traduce las piezas del core a sprites y las deja en el orden de Unity.
void queue_pieces(const FunhouseEnemyView &v, Queue &out);

#ifdef __PSP__
using Frame = funhouse_art::Image; // el primer trozo del cuadro
using FrameTable = uint16_t;
#else
using Frame = SpriteFrame;
using FrameTable = SpriteFrame;
#endif

struct Quad
{
    const Frame *f;
    float scale;               // unidades de mundo por pixel de atlas
    float x, y, sx, sy, rot;   // transform; `rot` antihorario
};

// Coloca el sprite como SpriteRenderer: pivote en (x, y), espejo por escala negativa y luego el giro.
void draw_quad(SDL_Renderer *r, const Sprite *pages, const Quad &q, bool lit = false);

SDL_BlendMode screen_blend();
#ifndef __PSP__
// Lienzos del tamano de la pantalla para mascaras y para voltear a Cuphead; nullptr si no hay render targets.
SDL_Texture *layer_target(SDL_Renderer *r);
SDL_BlendMode premultiplied_blend();
SDL_BlendMode alpha_multiply_blend(); // destino *= alfa del sprite
SDL_BlendMode alpha_erase_blend();    // destino *= 1 - alfa del sprite
#endif

const Frame &frame_at(const SpriteAnimDef *clips, const FrameTable *frames, int clip, float t);
} // namespace funhouse
