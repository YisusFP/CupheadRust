// Convierte PNG -> QOI y comprueba que el resultado decodifica identico (sin perdida).
// Uso: png2qoi a.png [b.png ...]   (escribe a.qoi al lado)
// Compilar: g++ -O2 -I../shared -I../third_party/stb png2qoi.cpp -o png2qoi
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
#include "qoi_codec.h"
#include <chrono>
#include <string>

int main(int argc, char **argv)
{
    int fails = 0;
    for (int i = 1; i < argc; i++)
    {
        int w, h, ch;
        unsigned char *px = stbi_load(argv[i], &w, &h, &ch, 4);
        if (!px)
        {
            std::fprintf(stderr, "no se pudo leer %s\n", argv[i]);
            fails++;
            continue;
        }
        std::string out = argv[i];
        out = out.substr(0, out.size() - 4) + ".qoi";
        if (!qoi::save(out.c_str(), px, w, h))
        {
            std::fprintf(stderr, "no se pudo escribir %s\n", out.c_str());
            fails++;
        }
        auto t0 = std::chrono::steady_clock::now();
        int w2, h2;
        unsigned char *back = qoi::load(out.c_str(), &w2, &h2);
        auto t1 = std::chrono::steady_clock::now();
        const bool same = back && w2 == w && h2 == h && std::memcmp(back, px, (size_t)w * h * 4) == 0;
        std::printf("%s %dx%d %s (%.0f ms)\n", out.c_str(), w, h, same ? "identico" : "DISTINTO",
                    std::chrono::duration<double, std::milli>(t1 - t0).count());
        if (!same)
            fails++;
        std::free(back);
        stbi_image_free(px);
    }
    return fails;
}
