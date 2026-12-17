// Impresion del reporte: resumen por categoria y, en cada una, los grupos ordenados por primer cuadro.
#include "av_report.h"
#include <algorithm>

namespace
{
std::string short_key(std::string k)
{
    for (size_t i; (i = k.find("(Clone)")) != std::string::npos;)
        k.erase(i, 7);
    return k;
}
}

int av_print_report(const AvReport *rep, const std::string &title, FILE *out)
{
    std::map<std::string, std::vector<std::pair<std::tuple<std::string, std::string, std::string>, AvReport::Group>>>
        cats;
    for (auto &[k, g] : rep->groups)
        cats[std::get<0>(k)].push_back({k, g});
    std::fprintf(out, "\n==================== %s ====================\n", title.c_str());
    std::fprintf(out, "Resumen (grupos / cuadros o eventos, primer cuadro):\n");
    int total = 0;
    for (auto &[cat, v] : cats)
    {
        int n = 0, first = 1 << 30;
        for (auto &e : v)
        {
            n += e.second.count;
            first = std::min(first, e.second.first);
        }
        total += (int)v.size();
        std::fprintf(out, "  %-16s %4d grupos  %6d  (primero: %d)\n", cat.c_str(), (int)v.size(), n, first);
    }
    if (cats.empty())
        std::fprintf(out, "  sin divergencias\n");
    for (auto &[cat, v] : cats)
    {
        std::sort(v.begin(), v.end(), [](auto &a, auto &b) {
            return a.second.first != b.second.first ? a.second.first < b.second.first : a.first < b.first;
        });
        std::fprintf(out, "\n[%s]\n  %-7s %-7s %-6s %-34s %s\n", cat.c_str(), "primero", "ultimo", "veces",
                     "objeto", "grupo | ejemplo (primer cuadro)");
        for (auto &[k, g] : v)
        {
            std::string d = std::get<2>(k);
            if (!g.example.empty())
                d += (d.empty() ? "" : " | ") + g.example;
            std::fprintf(out, "  %-7d %-7d %-6d %-34s %s\n", g.first, g.last, g.count,
                         short_key(std::get<1>(k)).c_str(), d.c_str());
        }
    }
    return total;
}

void av_free_report(AvReport *rep)
{
    delete rep;
}
