// Comparacion Steam vs port. Hilda usa UnityEngine.Random sin semilla grabada (trayectoria, momento de
// cada ataque, filas de canoneros...), asi que solo se reportan divergencias que el azar no explica:
// - presencia por objeto con ventana de +-W cuadros (FALTA / SOBRA) y conteo contra el maximo de la ventana;
// - sprite equivocado: un objeto de Steam sin pareja y otro del port sin pareja en el mismo sitio;
// - tamaño (Collider2D.bounds / SpriteRenderer.bounds) y offset collider - sprite del mismo objeto;
// - clip/cuadro de animacion en objetos unicos (jefa, luna, avion, constelacion...);
// - posicion solo en lo que maneja la entrada grabada (avion, peashots, EX, super);
// - sonido por nombre con tolerancia de +-SFX_TOL cuadros.
#include "av_report.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <set>

namespace
{
const int W = 30;       // ventana de presencia (cuadros)
const float WRONG_DIST = 40.0f; // objeto de Steam y del port sin pareja en el mismo sitio: sprite equivocado

bool on_screen(const AvObj &o)
{
    return std::fabs(o.cx) - o.hx < 640.0f && std::fabs(o.cy) - o.hy < 360.0f;
}

float dist(const AvObj &a, const AvObj &b)
{
    return std::hypot(a.cx - b.cx, a.cy - b.cy);
}

using Index = std::map<std::string, std::vector<int>>;
Index by_key(const std::vector<AvObj> &v)
{
    Index m;
    for (int i = 0; i < (int)v.size(); i++)
        m[v[i].key].push_back(i);
    return m;
}

// Cuantas instancias de cada objeto hay en cada snapshot (para las ventanas).

int window_max(const Counts &c, const std::string &k, int f)
{
    auto it = c.find(k);
    if (it == c.end())
        return 0;
    int m = 0;
    for (auto j = it->second.lower_bound(f - W); j != it->second.end() && j->first <= f + W; ++j)
        m = std::max(m, j->second);
    return m;
}
}

void AvReport::add(const std::string &cat, const std::string &key, const std::string &group, int frame,
                   const std::string &example)
{
    Group &g = groups[{cat, key, group}];
    if (g.count == 0 || frame < g.first)
    {
        g.first = frame;
        g.example = example;
    }
    g.last = std::max(g.last, frame);
    g.count++;
}

AvReport *av_compare(const AvTrace &steam, const AvTrace &port, const AvNotes &sim, const AvNotes &steer)
{
    AvReport *rep = new AvReport();
    for (auto &[f, msg] : sim)
        rep->add("SIM fisica", "golden_check", msg.substr(0, msg.find(':')), f, msg);
    for (auto &[f, msg] : steer)
    {
        const bool fail = msg.find("ningun") != std::string::npos;
        rep->add(fail ? "AZAR sin igualar" : "~azar sincronizado", msg.substr(0, msg.find(':')), "", f, msg);
    }

    // Familia de sprite -> objeto de Unity mas frecuente en Steam (para nombrar lo que dibuja el port).
    std::map<std::string, std::map<std::string, int>> fam_obj;
    std::map<std::string, std::vector<std::pair<float, float>>> steam_ext; // semiejes por sprite
    std::map<std::string, int> steam_max_count;
    for (auto &[f, fr] : steam)
    {
        std::map<std::string, int> c;
        for (const AvObj &o : fr.sp)
        {
            fam_obj[av_family(o.sprite)][o.key]++;
            steam_ext[o.sprite].emplace_back(o.hx, o.hy);
            c[o.key]++;
        }
        for (auto &[k, n] : c)
            steam_max_count[k] = std::max(steam_max_count[k], n);
    }
    auto port_key = [&](const std::string &sprite) {
        auto it = fam_obj.find(av_family(sprite));
        if (it == fam_obj.end())
            return "(solo port) " + av_family(sprite);
        return std::max_element(it->second.begin(), it->second.end(),
                                [](auto &a, auto &b) { return a.second < b.second; })
            ->first;
    };

    // Objeto de Unity de cada sprite del port y modelo de la cache de AvCapture (av_capture.cpp).
    AvTrace pres = port;
    for (auto &[f, fr] : pres)
        for (AvObj &o : fr.sp)
            if (o.key.empty())
                o.key = port_key(o.sprite);
    if (!std::getenv("AVCHECK_NO_CACHE_MODEL"))
        av_apply_capture_model(steam, pres);

    // Snapshots filtrados (en pantalla).
    std::map<int, AvFrame> S, P;
    Counts csp[2], cbx[2];
    AvColIndex col_idx;
    std::map<std::string, std::vector<AvColSample>> col_by_key;
    std::map<int, AvFrame> P_all; // sprites del port sin filtrar (para el dueño de cada collider)
    for (auto &[f, fr] : steam)
    {
        if (!fr.snap || !pres.count(f))
            continue;
        av_index_colliders(fr, col_idx, col_by_key);
        AvFrame &s = S[f], &p = P[f], &pa = P_all[f];
        for (const AvObj &o : fr.sp)
            if (on_screen(o))
                s.sp.push_back(o);
        // El collider del avion (posicion, tamaño, encogido y apagado en la invulnerabilidad) ya lo compara
        // golden_check fila a fila (categoria SIM); el debug lo dibuja despues de HandleShrunk y siempre.
        for (const AvObj &o : fr.bx)
            if (o.key != "PlayerOne")
                s.bx.push_back(o);
        for (const AvObj &o : pres.at(f).sp)
        {
            pa.sp.push_back(o);
            if (on_screen(o))
                p.sp.push_back(o);
        }
        for (const AvObj &o : pres.at(f).bx)
            if (o.key != "PlayerOne")
                p.bx.push_back(o);
        pa.bx = p.bx;
        for (const AvObj &o : s.sp) csp[0][o.key][f]++;
        for (const AvObj &o : p.sp) csp[1][o.key][f]++;
        for (const AvObj &o : s.bx) cbx[0][o.key][f]++;
        for (const AvObj &o : p.bx) cbx[1][o.key][f]++;
    }

    for (auto &[f, s] : S)
    {
        const AvFrame &p = P[f];
        av_compare_presence(*rep, "SP", f, s.sp, p.sp, csp[0], csp[1], true);
        av_compare_presence(*rep, "BX", f, s.bx, p.bx, cbx[0], cbx[1], false);
        AvFrame st_all = steam.at(f);
        st_all.bx = s.bx;
        av_compare_bx_pairs(*rep, f, st_all, P_all[f], col_idx, col_by_key);
        av_compare_sp_pairs(*rep, f, s.sp, p.sp, steam_ext, steam_max_count);
    }
    av_finish_bx(*rep, col_idx, col_by_key);
    av_compare_sfx(*rep, steam, port);
    return rep;
}

void av_compare_presence(AvReport &rep, const char *cat, int f, const std::vector<AvObj> &s,
                         const std::vector<AvObj> &p, const Counts &cs, const Counts &cp, bool sprites)
{
    const Index is = by_key(s), ip = by_key(p);
    std::set<std::string> keys;
    for (auto &kv : is) keys.insert(kv.first);
    for (auto &kv : ip) keys.insert(kv.first);
    // Objetos sin pareja en su ventana: candidatos a FALTA / SOBRA / equivocado.
    std::vector<int> miss, extra;
    for (const std::string &k : keys)
    {
        const int ns = is.count(k) ? (int)is.at(k).size() : 0, np = ip.count(k) ? (int)ip.at(k).size() : 0;
        const int pmax = window_max(cp, k, f), smax = window_max(cs, k, f);
        if (ns > 0 && pmax == 0)
            for (int i : is.at(k)) miss.push_back(i);
        else if (np > 0 && smax == 0)
            for (int i : ip.at(k)) extra.push_back(i);
        else if (ns > pmax)
            rep.add(std::string(cat) + " conteo", k, "faltan instancias", f,
                    "Steam " + std::to_string(ns) + ", port max " + std::to_string(pmax) + " en +-" + std::to_string(W));
        else if (np > smax)
            rep.add(std::string(cat) + " conteo", k, "sobran instancias", f,
                    "port " + std::to_string(np) + ", Steam max " + std::to_string(smax) + " en +-" + std::to_string(W));
    }
    std::set<int> used_m, used_e;
    for (int a : miss)
        for (int b : extra)
            if (!used_e.count(b) && dist(s[a], p[b]) < WRONG_DIST && s[a].hx < 2 * p[b].hx && p[b].hx < 2 * s[a].hx &&
                s[a].hy < 2 * p[b].hy && p[b].hy < 2 * s[a].hy)
            {
                const std::string ds = sprites ? av_family(s[a].sprite) : s[a].key;
                const std::string dp = sprites ? av_family(p[b].sprite) : p[b].key;
                rep.add(std::string(cat) + " equivocado", s[a].key, "Steam " + ds + " / port " + dp, f,
                        "port lo dibuja/atribuye a " + p[b].key);
                used_m.insert(a);
                used_e.insert(b);
                break;
            }
    std::set<std::string> done;
    for (int a : miss)
        if (!used_m.count(a) && done.insert("m" + s[a].key).second)
            rep.add(std::string(cat) + " falta", s[a].key, sprites ? av_family(s[a].sprite) : "", f);
    for (int b : extra)
        if (!used_e.count(b) && done.insert("e" + p[b].key).second)
            rep.add(std::string(cat) + " sobra", p[b].key, sprites ? av_family(p[b].sprite) : "", f);
}
