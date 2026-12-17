// Pares Steam/port del mismo objeto en un snapshot: tamaño y offset de colliders, posicion de lo
// determinista, clip y cuadro de animacion de los objetos unicos, tamaño de sprites; y sonido.
#include "av_report.h"
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <cmath>
#include <set>

namespace
{
const int W = 30;
const int SFX_TOL = 6;
const float SIZE_EPS = 0.75f, SP_SIZE_EPS = 1.0f, OFF_EPS = 1.5f, POS_EPS = 2.0f, SAME_INSTANCE = 8.0f;

bool deterministic(const std::string &k)
{
    return k == "PlayerOne" || k == "PlayerOne/Cuphead" || k.rfind("Plane_", 0) == 0 ||
           k == "PlayerOne/Plane_Parry_Effect";
}

float dist(const AvObj &a, const AvObj &b)
{
    return std::hypot(a.cx - b.cx, a.cy - b.cy);
}

std::string r1(float v)
{
    char b[32];
    std::snprintf(b, sizeof b, "%.1f", std::round(v * 10.0f) / 10.0f);
    return b;
}

std::string pair_str(float a, float b)
{
    return "(" + r1(a) + ", " + r1(b) + ")";
}

std::vector<std::pair<int, int>> pairs_of(const std::vector<AvObj> &A, const std::vector<AvObj> &B,
                                          const std::string &key)
{
    std::vector<std::tuple<float, int, int>> d;
    for (int a = 0; a < (int)A.size(); a++)
        if (A[a].key == key)
            for (int b = 0; b < (int)B.size(); b++)
                if (B[b].key == key)
                    d.emplace_back(dist(A[a], B[b]), a, b);
    std::sort(d.begin(), d.end());
    std::set<int> ua, ub;
    std::vector<std::pair<int, int>> out;
    for (auto &[dd, a, b] : d)
        if (!ua.count(a) && !ub.count(b))
        {
            ua.insert(a);
            ub.insert(b);
            out.emplace_back(a, b);
        }
    return out;
}

}

std::string av_family(const std::string &s)
{
    size_t e = s.size();
    while (e > 0)
    {
        size_t d = e;
        while (d > 0 && std::isdigit((unsigned char)s[d - 1]))
            d--;
        if (d == e || d == 0 || s[d - 1] != '_')
            break;
        e = d - 1;
    }
    return s.substr(0, e);
}

int av_frame_no(const std::string &s)
{
    const std::string fam = av_family(s);
    if (fam.size() + 1 >= s.size())
        return -1;
    return std::atoi(s.c_str() + fam.size() + 1);
}

// Sprite "dueño" de un collider: el mismo objeto, su hijo Cuphead/Explosion o el padre, cuyo rect contiene
// el centro del collider (con varios del mismo objeto, el mas cercano).
const AvObj *av_owner_sprite(const std::vector<AvObj> &sp, const AvObj &col)
{
    const std::string &key = col.key;
    const std::string cands[4] = {key, key + "/Cuphead", key + "/Explosion",
                                  key.find('/') != std::string::npos ? key.substr(0, key.find('/')) : key};
    for (const std::string &c : cands)
    {
        const AvObj *best = nullptr;
        for (const AvObj &o : sp)
            if (o.key == c && std::fabs(o.cx - col.cx) <= o.hx + 5.0f && std::fabs(o.cy - col.cy) <= o.hy + 5.0f &&
                (!best || dist(o, col) < dist(*best, col)))
                best = &o;
        if (best)
            return best;
    }
    return nullptr;
}

void av_index_colliders(const AvFrame &st, AvColIndex &idx, std::map<std::string, std::vector<AvColSample>> &by_key)
{
    for (const AvObj &b : st.bx)
    {
        const AvObj *o = av_owner_sprite(st.sp, b);
        AvColSample smp{b.hx, b.hy, o ? b.cx - o->cx : 0.0f, o ? b.cy - o->cy : 0.0f};
        by_key[b.key].push_back(smp);
        if (o)
            idx[{b.key, o->sprite}].push_back(smp);
    }
}

// Muestras del port por (objeto, sprite del dueño), juntadas en toda la traza y comparadas al final contra
// las de Steam con el mismo sprite: el collider animado cambia dentro de un cuadro de 24 fps y cada lado
// muestrea instantes distintos, asi que se comparan rangos (no depende del azar ni de la fase).
struct PortColSample
{
    int f;
    float hx, hy, lw, lh, dx, dy;
    bool rot;
};
static std::map<std::pair<std::string, std::string>, std::vector<PortColSample>> g_port_cols;
static std::map<std::string, std::vector<PortColSample>> g_port_nosprite;

void av_compare_bx_pairs(AvReport &rep, int f, const AvFrame &s, const AvFrame &p, const AvColIndex &,
                         const std::map<std::string, std::vector<AvColSample>> &)
{
    for (const AvObj &B : p.bx)
    {
        if (deterministic(B.key))
            continue; // avion y proyectiles: cuadro a cuadro abajo (su fisica ya la valida golden_check)
        const AvObj *o = av_owner_sprite(p.sp, B);
        const bool rot = B.angle != 0.0f;
        PortColSample ps{f, B.hx, B.hy, rot ? B.lw : B.hx, rot ? B.lh : B.hy, o ? B.cx - o->cx : 0, o ? B.cy - o->cy : 0, rot};
        if (o)
            g_port_cols[{B.key, o->sprite}].push_back(ps);
        else
            g_port_nosprite[B.key].push_back(ps);
    }
    // Proyectiles del avion: solo el tamaño cuadro a cuadro. Su posicion no se compara: se mueven en otro
    // FixedUpdate que el motor (donde se escribe la fila) y el par mas cercano no siempre es la misma bala.
    std::set<std::string> keys;
    for (const AvObj &o : s.bx)
        if (deterministic(o.key))
            keys.insert(o.key);
    for (const std::string &k : keys)
        for (auto [a, b] : pairs_of(s.bx, p.bx, k))
        {
            const AvObj &A = s.bx[a], &B = p.bx[b];
            // Los proyectiles se mueven en otro FixedUpdate que el motor (donde se escribe la fila): solo y.
            if (std::fabs(A.hx - B.hx) > SIZE_EPS || std::fabs(A.hy - B.hy) > SIZE_EPS)
                rep.add("BX tamano", k, "", f, "Steam " + pair_str(A.hx, A.hy) + " port " + pair_str(B.hx, B.hy));
        }
}

namespace
{
// ¿Hay alguna caja local (a en [a0, a1], b en [b0, b1]) que girada de el AABB (hx, hy)?
bool rotated_fits(float a0, float a1, float b0, float b1, float hx, float hy)
{
    for (int i = 0; i <= 8; i++)
        for (int j = 0; j <= 4; j++)
        {
            const float a = a0 + (a1 - a0) * i / 8.0f, b = b0 + (b1 - b0) * j / 4.0f;
            for (float t = 0.0f; t <= 90.0f; t += 1.0f)
            {
                const float c = std::cos(t * 0.0174533f), sn = std::sin(t * 0.0174533f);
                if (std::fabs(a * c + b * sn - hx) <= 2.0f && std::fabs(a * sn + b * c - hy) <= 2.0f)
                    return true;
            }
        }
    return false;
}
}

void av_finish_bx(AvReport &rep, const AvColIndex &idx, const std::map<std::string, std::vector<AvColSample>> &by_key)
{
    for (auto &[kk, ports] : g_port_cols)
    {
        const std::string &key = kk.first, &spr = kk.second;
        auto it = idx.find(kk);
        if (it == idx.end())
            continue; // Steam nunca muestra ese sprite con ese collider: lo cubre la parte de sprites
        const std::vector<AvColSample> &st = it->second;
        const bool star = key.find("Star_") != std::string::npos; // escala -1 al azar
        float r[8] = {1e9f, -1e9f, 1e9f, -1e9f, 1e9f, -1e9f, 1e9f, -1e9f}; // Steam hx, hy, dx|dist, dy
        const bool rot = ports[0].rot;
        auto vals = [&](const AvColSample &c, float *v) {
            v[0] = c.hx, v[1] = c.hy, v[2] = rot ? std::hypot(c.dx, c.dy) : (star ? std::fabs(c.dx) : c.dx), v[3] = c.dy;
        };
        for (const AvColSample &c : st)
        {
            float v[4];
            vals(c, v);
            for (int q = 0; q < 4; q++)
                r[2 * q] = std::fmin(r[2 * q], v[q]), r[2 * q + 1] = std::fmax(r[2 * q + 1], v[q]);
        }
        // Un sprite dura 1/24 s y el collider animado sigue cambiando dentro: el rango real llega hasta la
        // mitad del camino a los valores de Steam con el cuadro anterior y el siguiente del mismo clip.
        const int fno = av_frame_no(spr);
        for (int dn = -1; fno > 0 && dn <= 1; dn += 2)
        {
            char nb[16];
            std::snprintf(nb, sizeof nb, "_%04d", fno + dn);
            auto jt = idx.find({key, av_family(spr) + nb});
            if (jt == idx.end())
                continue;
            float m[4] = {0, 0, 0, 0};
            for (const AvColSample &c : jt->second)
            {
                float v[4];
                vals(c, v);
                for (int q = 0; q < 4; q++)
                    m[q] += v[q] / jt->second.size();
            }
            for (int q = 0; q < 4; q++)
            {
                const float mid_lo = 0.5f * (r[2 * q] + m[q]), mid_hi = 0.5f * (r[2 * q + 1] + m[q]);
                r[2 * q] = std::fmin(r[2 * q], std::fmin(mid_lo, mid_hi));
                r[2 * q + 1] = std::fmax(r[2 * q + 1], std::fmax(mid_lo, mid_hi));
            }
        }
        float p[8] = {1e9f, -1e9f, 1e9f, -1e9f, 1e9f, -1e9f, 1e9f, -1e9f}; // port lw, lh, dx|dist, dy
        for (const PortColSample &c : ports)
        {
            const float v[4] = {c.lw, c.lh, rot ? std::hypot(c.dx, c.dy) : (star ? std::fabs(c.dx) : c.dx), c.dy};
            for (int q = 0; q < 4; q++)
                p[2 * q] = std::fmin(p[2 * q], v[q]), p[2 * q + 1] = std::fmax(p[2 * q + 1], v[q]);
        }
        auto overlap = [&](int q, float eps) { return p[2 * q] <= r[2 * q + 1] + eps && p[2 * q + 1] >= r[2 * q] - eps; };
        auto rng = [](const float *a, int q) {
            return a[2 * q + 1] - a[2 * q] < 0.05f ? r1(a[2 * q]) : r1(a[2 * q]) + ".." + r1(a[2 * q + 1]);
        };
        const int f0 = ports[0].f, n = (int)ports.size();
        const std::string fam = av_family(spr);
        bool size_ok, off_ok;
        if (rot)
        {
            size_ok = false;
            for (const AvColSample &c : st)
                size_ok |= rotated_fits(p[0], p[1], p[2], p[3], c.hx, c.hy);
            off_ok = overlap(2, OFF_EPS * 2);
        }
        else
        {
            // Colliders animados de la jefa/luna: el Animator de Steam corre con el deltaTime real y el port a
            // 60 Hz fijos; dentro de un mismo sprite la fase difiere hasta ~1 cuadro (3 px en dash/tornado).
            const bool boss = key == "BlimpLady" || key == "MoonLady" || key == "BlimpLady/TaurusCollider";
            const float se = boss ? 3.0f : SIZE_EPS, oe = boss ? 3.0f : OFF_EPS;
            size_ok = overlap(0, se) && overlap(1, se);
            off_ok = overlap(2, oe) && overlap(3, oe);
        }
        for (int q = 0; !size_ok && q < n; q++)
            rep.add("BX tamano", key, fam, ports[q].f,
                    spr + (rot ? ": caja local del port (" + rng(p, 0) + ", " + rng(p, 1) + ") no da ningun AABB de Steam (" +
                                     rng(r, 0) + ", " + rng(r, 1) + ")"
                               : ": Steam (" + rng(r, 0) + ", " + rng(r, 1) + ") port (" + rng(p, 0) + ", " + rng(p, 1) + ")"));
        for (int q = 0; !off_ok && q < n; q++)
            rep.add("BX offset", key, fam, ports[q].f,
                    spr + (rot ? ": distancia collider - sprite Steam " + rng(r, 2) + " port " + rng(p, 2)
                               : ": collider - sprite Steam (" + rng(r, 2) + ", " + rng(r, 3) + ") port (" + rng(p, 2) +
                                     ", " + rng(p, 3) + ")"));
        (void)f0;
    }
    // Colliders del port sin sprite dueño: tamaño contra Steam solo si alli mide siempre lo mismo.
    for (auto &[key, ports] : g_port_nosprite)
    {
        auto it = by_key.find(key);
        if (it == by_key.end())
            continue;
        float x0 = 1e9f, x1 = -1e9f, y0 = 1e9f, y1 = -1e9f;
        for (const AvColSample &c : it->second)
            x0 = std::fmin(x0, c.hx), x1 = std::fmax(x1, c.hx), y0 = std::fmin(y0, c.hy), y1 = std::fmax(y1, c.hy);
        if (x1 - x0 > SIZE_EPS || y1 - y0 > SIZE_EPS)
            continue;
        for (const PortColSample &c : ports)
            if (std::fabs(c.hx - x0) > SIZE_EPS || std::fabs(c.hy - y0) > SIZE_EPS)
                rep.add("BX tamano", key, "", c.f, "Steam siempre " + pair_str(x0, y0) + ", port " + pair_str(c.hx, c.hy));
    }
    g_port_cols.clear();
    g_port_nosprite.clear();
}

void av_compare_sp_pairs(AvReport &rep, int f, const std::vector<AvObj> &s, const std::vector<AvObj> &p,
                         const std::map<std::string, std::vector<std::pair<float, float>>> &steam_ext,
                         const std::map<std::string, int> &steam_max_count)
{
    std::set<std::string> keys;
    for (const AvObj &o : s) keys.insert(o.key);
    for (const std::string &k : keys)
    {
        const bool single = steam_max_count.count(k) && steam_max_count.at(k) <= 1;
        for (auto [a, b] : pairs_of(s, p, k))
        {
            const AvObj &A = s[a], &B = p[b];
            if (k == "PlayerOne/Cuphead" && dist(A, B) > POS_EPS)
                rep.add("SP posicion", k, "", f, "Steam " + pair_str(A.cx, A.cy) + " port " + pair_str(B.cx, B.cy));
            const std::string fa = av_family(A.sprite), fb = av_family(B.sprite);
            if (single || dist(A, B) < SAME_INSTANCE)
            {
                if (fa != fb)
                    rep.add("SP clip", k, "Steam " + fa + " / port " + fb, f, A.sprite + " / " + B.sprite);
                else if (av_frame_no(A.sprite) != av_frame_no(B.sprite))
                {
                    const int d = av_frame_no(B.sprite) - av_frame_no(A.sprite);
                    rep.add("SP cuadro", k, fa + (d > 0 ? ": port adelantado" : ": port atrasado"), f,
                            A.sprite + " / " + B.sprite);
                }
            }
            // Tamaño: el mismo Sprite debe dar los mismos semiejes (rect completo x escala) que en Steam.
            if (std::fabs(B.angle) > 0.01f)
                continue;
            auto it = steam_ext.find(B.sprite);
            if (it == steam_ext.end())
                continue;
            bool ok = false;
            for (auto &[hx, hy] : it->second)
                ok |= std::fabs(hx - B.hx) <= SP_SIZE_EPS && std::fabs(hy - B.hy) <= SP_SIZE_EPS;
            // Bounds de Steam mas grandes y con otra proporcion: el transform gira/escala (el port dibuja recto).
            const auto &e0 = it->second[0];
            const bool rot = e0.first > B.hx + 1 && e0.second > B.hy + 1 &&
                             std::fabs(e0.first / e0.second - B.hx / B.hy) > 0.01f;
            if (!ok)
                rep.add("SP tamano", k, fb + (rot ? " (Steam girado/escalado)" : ""), f,
                        B.sprite + ": Steam " + pair_str(it->second[0].first, it->second[0].second) + " port " +
                            pair_str(B.hx, B.hy));
        }
    }
}

void av_compare_sfx(AvReport &rep, const AvTrace &steam, const AvTrace &port)
{
    std::map<std::string, std::vector<int>> fs, fp;
    for (auto &[f, fr] : steam)
        for (const std::string &e : fr.sfx) fs[e].push_back(f);
    for (auto &[f, fr] : port)
        for (const std::string &e : fr.sfx) fp[e].push_back(f);
    std::set<std::string> names;
    for (auto &kv : fs) names.insert(kv.first);
    for (auto &kv : fp) names.insert(kv.first);
    for (const std::string &n : names)
    {
        std::vector<int> a = fs[n], b = fp[n];
        std::vector<bool> ua(a.size()), ub(b.size());
        for (size_t i = 0; i < a.size(); i++)
        {
            int best = -1;
            for (size_t j = 0; j < b.size(); j++)
                if (!ub[j] && std::abs(b[j] - a[i]) <= SFX_TOL &&
                    (best < 0 || std::abs(b[j] - a[i]) < std::abs(b[best] - a[i])))
                    best = (int)j;
            if (best >= 0)
            {
                ua[i] = true;
                ub[best] = true;
            }
        }
        const std::string tot = "total Steam " + std::to_string(a.size()) + " / port " + std::to_string(b.size());
        for (size_t i = 0; i < a.size(); i++)
            if (!ua[i])
                rep.add("SFX falta", n, "", a[i], tot);
        for (size_t j = 0; j < b.size(); j++)
            if (!ub[j])
                rep.add("SFX sobra", n, "", b[j], tot);
    }
}
