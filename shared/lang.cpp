#include "lang.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace
{
// En el orden de MenuState.language (core/src/menu). nullptr: ingles.
const char *const LANGS[] = {nullptr, "es_la", "es_eu"};

// TXT1: magia, cantidad, `cantidad` pares {hash, posicion} por hash creciente y las frases con cero final.
struct Entry
{
    uint32_t hash, pos;
};
constexpr uint32_t MAX_BYTES = 64 * 1024;

uint8_t g_language = 0;
char *g_file = nullptr;
const Entry *g_entries = nullptr;
uint32_t g_count = 0;

uint32_t hash_text(const char *s)
{
    uint32_t h = 2166136261u;
    for (; *s; ++s)
        h = (h ^ (unsigned char)*s) * 16777619u;
    return h;
}

bool valid(const char *data, uint32_t size)
{
    uint32_t count;
    if (size < 9 || std::memcmp(data, "TXT1", 4) || data[size - 1] != 0)
        return false;
    std::memcpy(&count, data + 4, 4);
    if (count > (size - 8) / sizeof(Entry))
        return false;
    const uint32_t text = 8 + count * (uint32_t)sizeof(Entry);
    const Entry *e = reinterpret_cast<const Entry *>(data + 8);
    for (uint32_t i = 0; i < count; ++i)
        if (e[i].pos < text || e[i].pos >= size || (i && e[i].hash <= e[i - 1].hash))
            return false;
    return true;
}
} // namespace

uint8_t lang_current()
{
    return g_language;
}

void lang_set(uint8_t language)
{
    if (language == g_language)
        return;
    g_language = language;
    g_entries = nullptr;
    g_count = 0;
    std::free(g_file);
    g_file = nullptr;
    if (language >= sizeof(LANGS) / sizeof(LANGS[0]) || !LANGS[language])
        return;
    char path[48];
    std::snprintf(path, sizeof(path), "assets/text_%s.bin", LANGS[language]);
    std::FILE *f = std::fopen(path, "rb");
    if (!f)
        return;
    std::fseek(f, 0, SEEK_END);
    const long size = std::ftell(f);
    std::fseek(f, 0, SEEK_SET);
    if (size > 0 && (uint32_t)size <= MAX_BYTES)
        g_file = static_cast<char *>(std::malloc((size_t)size));
    const bool ok = g_file && std::fread(g_file, 1, (size_t)size, f) == (size_t)size && valid(g_file, (uint32_t)size);
    std::fclose(f);
    if (!ok)
    {
        std::free(g_file);
        g_file = nullptr;
        return;
    }
    std::memcpy(&g_count, g_file + 4, 4);
    g_entries = reinterpret_cast<const Entry *>(g_file + 8);
}

const char *tr(const char *english)
{
    if (!g_count || !english || !*english)
        return english;
    const uint32_t h = hash_text(english);
    uint32_t lo = 0, hi = g_count;
    while (lo < hi)
    {
        const uint32_t mid = (lo + hi) / 2;
        if (g_entries[mid].hash < h)
            lo = mid + 1;
        else
            hi = mid;
    }
    return lo < g_count && g_entries[lo].hash == h ? g_file + g_entries[lo].pos : english;
}
