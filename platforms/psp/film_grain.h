#pragma once
// Grano de pelicula (ChromaticAberrationFilmGrain.cs), sobre el cuadro ya terminado, como platforms/pc/film_grain.cpp. Una
// sola pasada a un texel por pixel hace la vineta y el grano; las motas, los pelos y los rayones son unos veinte recortes de
// 16x16 o menos. Los datos y el porque de cada parte, en pack_film_grain.py. Las dos hojas viven en 48 KB de VRAM que nadie
// usaba. Lo incluye gu_backend.cpp.
#include <malloc.h>
#include <cstddef>
#include <pspiofilemgr.h>
#include "boot_log.h"
unsigned gu_power_epoch();
namespace film_grain {
constexpr int offset = 1884160 + 32 * 1024;        // Tras la hoja del marcador (hudOffset de gu_assets.cpp).
constexpr int tileBytes = 256 * 128 / 2, sheetBytes = 256 * 256 / 2;
static_assert(offset + tileBytes + sheetBytes <= 1920 * 1024); // De ahi en adelante son las franjas del polen y de las ranas.
constexpr int cells = 8, halves = 2, corners = (cells + 1) * (cells + 1), stripWidth = 480 / cells, cellHeight = 272 / cells;
// Lo que se queda de la luz antes de sumar el grano. A esta altura, el paso de 5 bits de rojo y azul cae justo en un
// multiplo de 8 y el tramado que trae el grano sale parejo en claros y oscuros.
constexpr float keep = 248.f;
constexpr float frameTime = .025f;                 // FRAME_TIME
constexpr int earlyLoop = 102;                     // earlyLoopPoint del prefab RenderCamera

struct Speck { uint16_t x, y; uint8_t u, v; };      // En x y en y, 9 bits de sitio y 4 de tamano menos uno.
struct Header { char magic[4]; uint16_t frames, specks; uint32_t pad[2], grain[16], dark[16], light[16]; float shape[2][corners]; };
static_assert(sizeof(Header) == 208 + 8 * corners && sizeof(Speck) == 6);
static_assert(offsetof(Header, grain) % 16 == 0); // El GE solo lee paletas en multiplos de 16 bytes.

Header *head = nullptr;
const float (*weight)[2];                          // Cuanto pesa cada forma de la vineta en cada cuadro.
const uint16_t *first;                             // Donde empiezan las oscuras y las claras de cada cuadro.
const Speck *specks;
bool ready = false, on = true, drawn = false;      // drawn: este cuadro ya lo lleva.
int frame = 0, loops = 10, flipX = 0, flipY = 0;
float clock = 0;
unsigned last = 0, seed = 2463534242u, noise = seed, epoch = 0; // noise: de donde salen los sitios del grano de este cuadro.

unsigned roll(unsigned &s) {
    s ^= s << 13;
    s ^= s >> 17;
    return s ^= s << 5;
}

// Al arrancar y al volver del reposo, que borra la VRAM. La lista del GE esta libre: hace de memoria de paso.
void load() {
    ready = false;
    static const char *path = "assets/film_grain.bin";
    const int file = sceIoOpen(path, PSP_O_RDONLY, 0);
    if (file < 0) { io_report("grano", path, file); return; }
    auto *data = reinterpret_cast<unsigned char *>(commands);
    const int size = sceIoRead(file, data, sizeof commands), tables = size - tileBytes - sheetBytes;
    sceIoClose(file);
    const auto *h = reinterpret_cast<const Header *>(data);
    const int needed = tables < int(sizeof(Header)) || memcmp(h->magic, "FGR3", 4) ? 1 << 30
        : int(sizeof(Header) + h->frames * (sizeof *weight + 2 * sizeof *first) + sizeof *first + h->specks * sizeof(Speck));
    if (tables < needed || h->frames < earlyLoop) { io_report("grano_incompleto", path, size); return; }
    if (!head) head = static_cast<Header *>(memalign(64, tables));
    if (!head) { io_report("grano_memoria", path, tables); return; }
    memcpy(head, data, tables);
    sceKernelDcacheWritebackRange(head, tables);
    weight = reinterpret_cast<const float (*)[2]>(head + 1);
    first = reinterpret_cast<const uint16_t *>(weight + head->frames);
    specks = reinterpret_cast<const Speck *>(first + 2 * head->frames + 1);
    auto *vram = static_cast<unsigned char *>(sceGeEdramGetAddr()) + offset;
    memcpy(vram, data + tables, tileBytes + sheetBytes);
    sceKernelDcacheWritebackRange(vram, tileBytes + sheetBytes);
    // sceGu escribe la lista sin pasar por la cache: una linea sucia que se vaciara mas tarde le caeria encima.
    sceKernelDcacheWritebackInvalidateRange(commands, sizeof commands);
    epoch = gu_power_epoch();
    ready = true;
}

// animate_cr: 40 cuadros por segundo. De 7 a 14 vueltas cortas y una entera; en cada una se voltea al azar.
void advance() {
    const unsigned now = sceKernelGetSystemTimeLow();
    clock += std::min((now - last) * 1e-6f, .25f);
    last = now;
    while (clock > frameTime) {
        clock -= frameTime;
        noise = roll(seed);
        if (++frame < (loops > 0 ? earlyLoop : int(head->frames))) continue;
        loops = loops > 0 ? loops - 1 : 7 + int(roll(seed) % 8);
        frame = 0;
        flipX = roll(seed) & 1;
        flipY = roll(seed) & 1;
    }
}

constexpr int format = GU_TEXTURE_32BITF | GU_COLOR_8888 | GU_VERTEX_32BITF | GU_TRANSFORM_2D;

void dust(int list, const uint32_t *palette, SDL_BlendMode mode) {
    const int n = first[list + 1] - first[list];
    if (!n) return;
    sceGuClutLoad(2, palette);
    blend(mode);
    auto *v = static_cast<Vertex *>(sceGuGetMemory(2 * n * sizeof(Vertex)));
    for (int i = 0; i < n; ++i) {
        const Speck &s = specks[first[list] + i];
        const float w = (s.x >> 9) + 1, h = (s.y >> 9) + 1, u = s.u, t = s.v;
        const float x = flipX ? 480 - (s.x & 511) - w : s.x & 511, y = flipY ? 272 - (s.y & 511) - h : s.y & 511;
        v[2 * i] = {u + (flipX ? w : 0), t + (flipY ? h : 0), 0xffffffff, x, y, 0};
        v[2 * i + 1] = {u + (flipX ? 0 : w), t + (flipY ? 0 : h), 0xffffffff, x + w, y + h, 0};
    }
    ++perf::frame.calls;
    sceGuDrawArray(GU_SPRITES, format, 2 * n, nullptr, v);
}

void draw() {
    if (!ready || !on || drawn || epoch != gu_power_epoch()) return; // Tras un reposo, hasta que load() la reponga.
    drawn = true;
    advance();
    submit_pending();
    if (sceGuCheckList() > int(sizeof(commands)) - 16384) gu_flush();
    auto *vram = static_cast<unsigned char *>(sceGeEdramGetAddr()) + offset;
    sceGuEnable(GU_TEXTURE_2D);
    sceGuTexMode(GU_PSM_T4, 0, 0, GU_TRUE);
    sceGuTexFilter(GU_NEAREST, GU_NEAREST);

    sceGuTexImage(0, 256, 256, 256, vram + tileBytes);
    dust(2 * frame, head->dark, SDL_BLENDMODE_BLEND);
    dust(2 * frame + 1, head->light, SDL_BLENDMODE_ADD);

    // pantalla * vineta (alfa del vertice) + grano (textura). Cada media tira lee el trozo desde otro sitio y en otro sentido:
    // no se ve nada repetido en la pantalla ni de un cuadro al siguiente. Como en el original, cambia 40 veces por segundo.
    sceGuClutLoad(2, head->grain);
    sceGuTexImage(0, 256, 128, 256, vram);
    sceGuTexFunc(GU_TFX_MODULATE, GU_TCC_RGB);
    sceGuTexWrap(GU_REPEAT, GU_REPEAT);
    sceGuEnable(GU_BLEND);
    sceGuBlendFunc(GU_ADD, GU_FIX, GU_SRC_ALPHA, 0xffffff, 0);
    lastBlend = -1;
    uint32_t light[corners];
    for (int i = 0; i < corners; ++i) {
        const float lost = head->shape[0][i] * weight[frame][0] + head->shape[1][i] * weight[frame][1];
        light[i] = uint32_t(std::min(keep, std::max(0.f, keep * (1.f - lost)))) << 24 | 0xffffffu;
    }
    constexpr int rows = cells / halves, tall = rows * cellHeight, parts = cells * halves, count = parts * (2 * (rows + 1) + 2) - 2;
    auto *out = static_cast<Vertex *>(sceGuGetMemory(count * sizeof(Vertex)));
    unsigned dice = noise;
    for (int p = 0; p < parts; ++p) {
        const int s = p / halves, top = p % halves * rows;
        // Empiezan una pieza mas alla del cero, para no cruzarlo al ir hacia atras.
        const unsigned spot = roll(dice);
        const float u = float(stripWidth + (spot & 255)), t = float(tall + (spot >> 8 & 127));
        const float du = spot >> 16 & 1 ? -stripWidth : stripWidth, dt = spot >> 17 & 1 ? -cellHeight : cellHeight;
        const float x = float(s * stripWidth);
        const int a = flipX ? cells - s : s, b = flipX ? a - 1 : a + 1;
        for (int k = 0; k <= rows; ++k) {
            const float y = float((top + k) * cellHeight);
            const int row = (flipY ? cells - top - k : top + k) * (cells + 1);
            const Vertex left = {u, t + k * dt, light[row + a], x, y, 0};
            if (!k && p) *out++ = left; // Une las piezas con triangulos sin area.
            *out++ = left;
            *out++ = {u + du, t + k * dt, light[row + b], x + stripWidth, y, 0};
            if (k == rows && p + 1 < parts) { *out = out[-1]; ++out; }
        }
    }
    ++perf::frame.calls;
    sceGuDrawArray(GU_TRIANGLE_STRIP, format, count, nullptr, out - count);

    sceGuTexWrap(GU_CLAMP, GU_CLAMP);
    sceGuTexFunc(GU_TFX_MODULATE, GU_TCC_RGBA);
    sceGuTexMode(GU_PSM_T8, 0, 0, GU_TRUE);
    apply_texture_filter();
    invalidate_texture_binding();
}
}
// Para quien pinta algo por encima del grano (los fundidos entre escenas). Si nadie la llama, lo hace gu_present.
void gu_film_grain(){film_grain::draw();}
// Este cuadro va sin grano.
void gu_skip_film_grain(){film_grain::drawn=true;}
bool gu_film_grain_on(){return film_grain::on;}
void gu_toggle_film_grain(){film_grain::on=!film_grain::on;}
void gu_wake_film_grain(){film_grain::load();}
