#pragma once
#include <SDL.h>
#include <cstdint>
#include "assets.h"
#include "audio.h"
#include "bitmap_font.h"

// Escena de la primera llegada a la isla 2 o a la 3 (GenericCutscene.cs, scene_cutscene_world2 y scene_cutscene_world3).
// El dibujo y los tiempos vienen de tools/pack_isle_cutscenes.py: assets/isle_cut_w<N>.bin y sus hojas.

constexpr int ISLE_CUT_PAGES = 48;

// Tablas del .bin, tal como estan en el archivo (little-endian, sin huecos).
struct IsleCutCell
{
    uint16_t page, x, y, w, h, left, top, _pad; // recorte en la hoja y su esquina en la pantalla de 1280x720
};
struct IsleCutShot
{
    uint16_t layer, layers, text, bar; // primera capa y cuantas; cuadro en que sale el texto; gris de las franjas
};
struct IsleCutLayer
{
    uint16_t key, keys, lead, total, words, _pad; // [0, lead) pasa una vez y [lead, total) se repite; words: letrero en ingles
};
struct IsleCutKey
{
    uint16_t at, cell; // desde el cuadro `at`; 0xFFFF: no se ve
    int16_t dx, dy;
    uint16_t alpha, _pad;
};

struct IsleCutsceneAssets
{
    char *file;
    const IsleCutCell *cells;
    const IsleCutShot *shots;
    const IsleCutLayer *layers;
    const IsleCutKey *keys;
    const char *text; // las frases de cada plano: primero todas en es_la y luego en es_eu, con cero final
    int page_count, shot_count;
    uint16_t arrow;
    uint8_t world;
    Sprite pages[ISLE_CUT_PAGES];
    BitmapFontBank fonts;
};

struct IsleCutsceneState
{
    int shot;       // plano que se ve
    float shot_t;   // segundos desde que salio
    float total_t;
    float wait_t;   // lo que falta para la flecha o, tras la ultima pulsacion, para el final
    float swap_t;   // lo que falta para cambiar de plano; negativo: nada
    float arrow;    // opacidad de la flecha
    bool arrow_on;
    bool closing;   // ya se pulso en el ultimo plano
    bool done;
};

// Falso si falta la escena (assets de una version anterior): entonces se viaja sin ella.
bool isle_cutscene_load(SDL_Renderer *r, IsleCutsceneAssets &a, uint8_t world);
void isle_cutscene_free(IsleCutsceneAssets &a);
// Hojas de un plano en el orden en que se van a dibujar. Devuelve cuantas.
int isle_cutscene_shot_pages(const IsleCutsceneAssets &a, int shot, uint8_t out[ISLE_CUT_PAGES]);
// PC: trae como mucho una hoja por cuadro del plano siguiente y suelta las que ya no salen.
void isle_cutscene_stream(SDL_Renderer *r, IsleCutsceneAssets &a, const IsleCutsceneState &s);

void isle_cutscene_init(IsleCutsceneState &s);
// Verdadero cuando la escena acabo o se salto con pausa.
bool isle_cutscene_update(IsleCutsceneState &s, AudioEngine &audio, const SoundBank &bank, const IsleCutsceneAssets &a,
                          bool any_btn_pressed, bool pause_pressed, float dt);
void isle_cutscene_render(SDL_Renderer *r, const IsleCutsceneState &s, const IsleCutsceneAssets &a);
