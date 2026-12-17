// QOI ("Quite OK Image", qoiformat.org): formato sin perdida que se decodifica mucho mas rapido que PNG.
// Implementacion propia y minima (RGBA de 8 bits). La usan las paginas de The Devil, que se cargan
// a mitad de la pelea: decodificar rapido evita tirones.
#pragma once
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace qoi
{
inline unsigned hash(const uint8_t *p) { return (p[0] * 3 + p[1] * 5 + p[2] * 7 + p[3] * 11) % 64; }

// Decodifica un archivo .qoi a RGBA (malloc; liberar con free). Devuelve nullptr si falla.
inline unsigned char *load(const char *path, int *w, int *h)
{
    FILE *f = std::fopen(path, "rb");
    if (!f)
        return nullptr;
    std::fseek(f, 0, SEEK_END);
    long size = std::ftell(f);
    std::fseek(f, 0, SEEK_SET);
    if (size < 22)
    {
        std::fclose(f);
        return nullptr;
    }
    uint8_t *data = (uint8_t *)std::malloc((size_t)size);
    if (!data || std::fread(data, 1, (size_t)size, f) != (size_t)size)
    {
        std::free(data);
        std::fclose(f);
        return nullptr;
    }
    std::fclose(f);
    if (std::memcmp(data, "qoif", 4) != 0)
    {
        std::free(data);
        return nullptr;
    }
    const uint32_t W = (uint32_t)data[4] << 24 | data[5] << 16 | data[6] << 8 | data[7];
    const uint32_t H = (uint32_t)data[8] << 24 | data[9] << 16 | data[10] << 8 | data[11];
    if (W == 0 || H == 0 || W > 16384 || H > 16384)
    {
        std::free(data);
        return nullptr;
    }
    const size_t npx = (size_t)W * H;
    uint8_t *out = (uint8_t *)std::malloc(npx * 4);
    if (!out)
    {
        std::free(data);
        return nullptr;
    }
    uint8_t index[64][4] = {};
    uint8_t px[4] = {0, 0, 0, 255};
    size_t p = 14, end = (size_t)size - 8;
    int run = 0;
    for (size_t i = 0; i < npx; i++)
    {
        if (run > 0)
            run--;
        else if (p < end)
        {
            const uint8_t b1 = data[p++];
            if (b1 == 0xfe)
            {
                px[0] = data[p++];
                px[1] = data[p++];
                px[2] = data[p++];
            }
            else if (b1 == 0xff)
            {
                px[0] = data[p++];
                px[1] = data[p++];
                px[2] = data[p++];
                px[3] = data[p++];
            }
            else if ((b1 & 0xc0) == 0x00)
                std::memcpy(px, index[b1], 4);
            else if ((b1 & 0xc0) == 0x40)
            {
                px[0] += ((b1 >> 4) & 3) - 2;
                px[1] += ((b1 >> 2) & 3) - 2;
                px[2] += (b1 & 3) - 2;
            }
            else if ((b1 & 0xc0) == 0x80)
            {
                const uint8_t b2 = data[p++];
                const int vg = (b1 & 0x3f) - 32;
                px[0] += vg - 8 + ((b2 >> 4) & 0x0f);
                px[1] += vg;
                px[2] += vg - 8 + (b2 & 0x0f);
            }
            else
                run = b1 & 0x3f;
            std::memcpy(index[hash(px)], px, 4);
        }
        std::memcpy(out + i * 4, px, 4);
    }
    std::free(data);
    *w = (int)W;
    *h = (int)H;
    return out;
}

// Codifica RGBA a un archivo .qoi. Devuelve false si falla.
inline bool save(const char *path, const uint8_t *rgba, int w, int h)
{
    const size_t npx = (size_t)w * h;
    uint8_t *buf = (uint8_t *)std::malloc(14 + npx * 5 + 8);
    if (!buf)
        return false;
    size_t p = 0;
    std::memcpy(buf, "qoif", 4);
    p = 4;
    const uint32_t dims[2] = {(uint32_t)w, (uint32_t)h};
    for (uint32_t d : dims)
    {
        buf[p++] = (uint8_t)(d >> 24);
        buf[p++] = (uint8_t)(d >> 16);
        buf[p++] = (uint8_t)(d >> 8);
        buf[p++] = (uint8_t)d;
    }
    buf[p++] = 4;
    buf[p++] = 0;
    uint8_t index[64][4] = {};
    uint8_t prev[4] = {0, 0, 0, 255};
    int run = 0;
    for (size_t i = 0; i < npx; i++)
    {
        const uint8_t *px = rgba + i * 4;
        if (std::memcmp(px, prev, 4) == 0)
        {
            run++;
            if (run == 62 || i == npx - 1)
            {
                buf[p++] = (uint8_t)(0xc0 | (run - 1));
                run = 0;
            }
            continue;
        }
        if (run > 0)
        {
            buf[p++] = (uint8_t)(0xc0 | (run - 1));
            run = 0;
        }
        const unsigned hi = hash(px);
        if (std::memcmp(index[hi], px, 4) == 0)
            buf[p++] = (uint8_t)hi;
        else
        {
            std::memcpy(index[hi], px, 4);
            if (px[3] == prev[3])
            {
                const int vr = (int8_t)(px[0] - prev[0]);
                const int vg = (int8_t)(px[1] - prev[1]);
                const int vb = (int8_t)(px[2] - prev[2]);
                const int vg_r = vr - vg, vg_b = vb - vg;
                if (vr > -3 && vr < 2 && vg > -3 && vg < 2 && vb > -3 && vb < 2)
                    buf[p++] = (uint8_t)(0x40 | (vr + 2) << 4 | (vg + 2) << 2 | (vb + 2));
                else if (vg_r > -9 && vg_r < 8 && vg > -33 && vg < 32 && vg_b > -9 && vg_b < 8)
                {
                    buf[p++] = (uint8_t)(0x80 | (vg + 32));
                    buf[p++] = (uint8_t)((vg_r + 8) << 4 | (vg_b + 8));
                }
                else
                {
                    buf[p++] = 0xfe;
                    buf[p++] = px[0];
                    buf[p++] = px[1];
                    buf[p++] = px[2];
                }
            }
            else
            {
                buf[p++] = 0xff;
                std::memcpy(buf + p, px, 4);
                p += 4;
            }
        }
        std::memcpy(prev, px, 4);
    }
    for (int k = 0; k < 7; k++)
        buf[p++] = 0;
    buf[p++] = 1;
    FILE *f = std::fopen(path, "wb");
    bool ok = f && std::fwrite(buf, 1, p, f) == p;
    if (f)
        std::fclose(f);
    std::free(buf);
    return ok;
}
} // namespace qoi
