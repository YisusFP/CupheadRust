// Atlas en QOI agrupados por ataque/fase que se cargan y liberan mientras se juega (The Devil, Hilda Berg, Cagney).
// Un grupo "necesario" se carga de golpe; uno "proximo" lo decodifica un hilo como mucho LOOKAHEAD paginas por
// delante y se sube una pagina por cuadro. Cada usuario tiene su propio QoiStream.
#pragma once
#include "assets.h"
#include <atomic>
#include <thread>

const int QOI_MAX_STREAM_PAGES = 32;

struct QoiGroupAtlas
{
    Sprite *pages;
    int page_count;
    int ngroups;
    const int *first;
    const int *count;
    const uint8_t *anim_group;
    int anim_count;
    const char *pattern;
    bool loaded[16];
};

struct QoiSlot
{
    unsigned char *px = nullptr;
    int w = 0, h = 0;
    std::atomic<bool> ready{false};
};

struct QoiStream
{
    int max_pages;     // paginas por grupo que se decodifican en segundo plano
    bool progress_cb;  // avisar a g_load_progress_cb (pantalla de carga) al subir cada pagina
    std::thread th;
    std::atomic<bool> cancel{false};
    std::atomic<int> uploaded{0};
    QoiGroupAtlas *atlas = nullptr;
    int group = -1, first = 0, count = 0;
    QoiSlot slots[QOI_MAX_STREAM_PAGES];

    QoiStream(int max_pages_, bool progress_cb_) : max_pages(max_pages_), progress_cb(progress_cb_) {}
};

void qoi_stream_stop(QoiStream &s);
void qoi_stream_start(QoiStream &s, QoiGroupAtlas &a, int g);
// Sube la siguiente pagina lista (una por cuadro) y marca el grupo como cargado al terminar.
void qoi_stream_pump(QoiStream &s, SDL_Renderer *r);
bool qoi_group_has_tex(const QoiGroupAtlas &a, int g);
void qoi_load_group_sync(QoiStream &s, SDL_Renderer *r, QoiGroupAtlas &a, int g);
void qoi_free_group(QoiStream &s, QoiGroupAtlas &a, int g);
// Carga lo necesario, libera lo que no se necesita ni se espera y corta el hilo si su grupo dejo de hacer falta.
void qoi_step_atlas(QoiStream &s, SDL_Renderer *r, QoiGroupAtlas &a, const bool *need, const bool *want);
// Empieza a decodificar el primer grupo esperado que falte; true si empezo uno.
bool qoi_start_wanted(QoiStream &s, QoiGroupAtlas &a, const bool *want);
void qoi_mark(const QoiGroupAtlas &a, bool *set, int aid);
