// Modelo de la captura de Steam (AvCapture.cs): FindObjectsOfType<SpriteRenderer/Collider2D>() se guarda y
// solo se vuelve a pedir cada 16 llamadas a OnFrame (refreshCountdown = 15; OnFrame corre en cada linea del
// _av.jsonl, con snapshot o solo con sonido). Un objeto creado despues del ultimo refresco no sale en el
// snapshot aunque exista, y uno destruido desaparece al momento (la referencia queda null). Para comparar lo
// mismo, en el port solo cuentan los objetos que ya existian en el ultimo refresco: se siguen cuadro a cuadro
// por objeto de Unity (el mas cercano; si el conteo no cambia, se enlazan aunque salten, p. ej. el dash).
#include "av_report.h"
#include <algorithm>
#include <cmath>
#include <set>

namespace
{
const float LINK_DIST = 60.0f; // px por cuadro: mas que cualquier proyectil (peashot 30, HA 27)

struct Live
{
    float x, y;
    int born;
};

// Marca en `born` el cuadro en que nacio cada objeto de `v` (seguimiento desde `prev`).
void link(std::map<std::string, std::vector<Live>> &prev, std::vector<AvObj> &v, std::vector<int> &born, int f)
{
    std::map<std::string, std::vector<int>> by;
    for (int i = 0; i < (int)v.size(); i++)
        by[v[i].key].push_back(i);
    born.assign(v.size(), f);
    std::map<std::string, std::vector<Live>> next;
    for (auto &[k, idx] : by)
    {
        std::vector<Live> &pl = prev[k];
        std::vector<std::tuple<float, int, int>> d;
        for (int a = 0; a < (int)pl.size(); a++)
            for (int b : idx)
                d.emplace_back(std::hypot(pl[a].x - v[b].cx, pl[a].y - v[b].cy), a, b);
        std::sort(d.begin(), d.end());
        std::set<int> ua, ub;
        const bool same = pl.size() == idx.size();
        for (auto &[dd, a, b] : d)
            if (!ua.count(a) && !ub.count(b) && (dd < LINK_DIST || same))
            {
                ua.insert(a);
                ub.insert(b);
                born[b] = pl[a].born;
            }
        for (int b : idx)
            next[k].push_back({v[b].cx, v[b].cy, born[b]});
    }
    prev = std::move(next);
}
}

void av_apply_capture_model(const AvTrace &steam, AvTrace &port)
{
    // Cuadros de refresco: lineas 0, 16, 32... del _av.jsonl.
    std::vector<int> refresh;
    int line = 0;
    for (auto &[f, fr] : steam)
        if (line++ % 16 == 0)
            refresh.push_back(f);
    std::map<std::string, std::vector<Live>> prev_sp, prev_bx;
    for (auto &[f, fr] : port)
    {
        std::vector<int> bs, bb;
        link(prev_sp, fr.sp, bs, f);
        link(prev_bx, fr.bx, bb, f);
        if (!fr.snap)
            continue;
        auto it = std::upper_bound(refresh.begin(), refresh.end(), f);
        if (it == refresh.begin())
            continue;
        const int last = *(it - 1);
        std::vector<AvObj> sp, bx;
        for (size_t i = 0; i < fr.sp.size(); i++)
            if (bs[i] <= last)
                sp.push_back(fr.sp[i]);
        for (size_t i = 0; i < fr.bx.size(); i++)
            if (bb[i] <= last)
                bx.push_back(fr.bx[i]);
        fr.sp.swap(sp);
        fr.bx.swap(bx);
    }
}
