#include "jpeg_loop.h"
#include <stb_image.h>
#include <condition_variable>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <thread>
#include <vector>

namespace
{
struct Header
{
    char magic[4];
    uint32_t frames, width, height, soft;
};

struct Loop
{
    std::FILE *file = nullptr;
    Header head = {};
    std::vector<uint32_t> starts;
    std::vector<uint8_t> packed; // solo lo toca quien decodifica
    int shown = -1;

    std::thread worker;
    std::mutex lock;
    std::condition_variable wake;
    int wanted = -1, ready = -1; // cuadro pedido al hilo y cuadro que hay en `pixels`
    bool busy = false, quit = false;
    std::vector<uint8_t> pixels;
} g;

// Lee y decodifica un cuadro en RGBA. Debajo de la imagen va, en gris, el alfa de sus primeras filas.
bool decode(int frame, std::vector<uint8_t> &out)
{
    const uint32_t from = g.starts[frame], size = g.starts[frame + 1] - from;
    g.packed.resize(size);
    if (std::fseek(g.file, long(from), SEEK_SET) || std::fread(g.packed.data(), 1, size, g.file) != size) return false;
    int w = 0, h = 0, n = 0;
    stbi_uc *rgb = stbi_load_from_memory(g.packed.data(), int(size), &w, &h, &n, 3);
    const int width = int(g.head.width), height = int(g.head.height), soft = int(g.head.soft);
    const bool ok = rgb && w == width && h == height + soft;
    if (ok)
    {
        out.resize(size_t(width) * height * 4);
        const stbi_uc *in = rgb, *alpha = rgb + size_t(width) * height * 3;
        uint8_t *px = out.data();
        for (int i = 0; i < width * height; ++i, in += 3, px += 4)
        {
            px[0] = in[0];
            px[1] = in[1];
            px[2] = in[2];
            px[3] = i < width * soft ? alpha[size_t(i) * 3] : 255;
        }
    }
    stbi_image_free(rgb);
    return ok;
}

void work()
{
    std::vector<uint8_t> back;
    std::unique_lock<std::mutex> hold(g.lock);
    for (;;)
    {
        g.wake.wait(hold, [] { return g.quit || (g.wanted >= 0 && g.wanted != g.ready); });
        if (g.quit) return;
        const int frame = g.wanted;
        g.busy = true;
        hold.unlock();
        const bool ok = decode(frame, back);
        hold.lock();
        g.busy = false;
        g.pixels.swap(back);
        g.ready = ok ? frame : -1;
        if (!ok) g.wanted = -1;
        g.wake.notify_all();
    }
}

void upload(int frame, const std::vector<uint8_t> &px, Sprite &out)
{
    SDL_UpdateTexture(out.tex, nullptr, px.data(), int(g.head.width) * 4);
    g.shown = frame;
}
}

bool jpeg_loop_open(SDL_Renderer *r, const char *path, int frame, Sprite &out)
{
    jpeg_loop_close(out);
    g.file = std::fopen(path, "rb");
    bool ok = g.file && std::fread(&g.head, sizeof(Header), 1, g.file) == 1 && !std::memcmp(g.head.magic, "JPGS", 4) &&
              g.head.frames > 0 && g.head.frames < 10000 && g.head.width <= 4096 && g.head.height <= 4096;
    if (ok)
    {
        g.starts.resize(g.head.frames + 1);
        ok = std::fread(g.starts.data(), 4, g.starts.size(), g.file) == g.starts.size();
    }
    const int width = int(g.head.width), height = int(g.head.height);
    if (ok) out.tex = SDL_CreateTexture(r, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STREAMING, width, height);
    if (!out.tex || !decode(frame, g.pixels))
    {
        std::fprintf(stderr, "No se pudo abrir %s\n", path);
        jpeg_loop_close(out);
        return false;
    }
    out.w = width;
    out.h = height;
    SDL_SetTextureBlendMode(out.tex, SDL_BLENDMODE_BLEND);
    upload(frame, g.pixels, out);
    g.worker = std::thread(work);
    return true;
}

void jpeg_loop_step(SDL_Renderer *, int frame, int next, Sprite &out)
{
    if (!g.file || !out.tex) return;
    std::unique_lock<std::mutex> hold(g.lock);
    if (frame != g.shown)
    {
        if (g.ready != frame && g.wanted != frame && !g.busy)
        {
            g.wanted = frame;
            g.wake.notify_all();
        }
        // si aun no esta listo se queda el anterior: mejor repetir un cuadro que parar el juego
        if (g.ready == frame) upload(frame, g.pixels, out);
    }
    if (g.shown == frame && g.wanted != next)
    {
        g.wanted = next;
        g.wake.notify_all();
    }
}

void jpeg_loop_close(Sprite &out)
{
    if (g.worker.joinable())
    {
        {
            std::lock_guard<std::mutex> hold(g.lock);
            g.quit = true;
        }
        g.wake.notify_all();
        g.worker.join();
    }
    if (g.file) std::fclose(g.file);
    g.file = nullptr;
    g.quit = g.busy = false;
    g.wanted = g.ready = g.shown = -1;
    g.pixels = std::vector<uint8_t>();
    if (out.tex) SDL_DestroyTexture(out.tex);
    out = {};
}

int jpeg_loop_frames() { return g.file ? int(g.head.frames) : 0; }
