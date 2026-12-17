// tools/avcheck: verificador A/V headless de Hilda Berg.
//   avcheck <traza>.csv [<traza2>.csv ...] [--out <carpeta>] [--dump <cuadro>]...
// Para cada traza lee <traza>_av.jsonl (Steam), reproduce el CSV con el nucleo Rust real (feature avcheck),
// dibuja cada cuadro con render_blimp*.cpp (SDL falso) y compara hitboxes, sprites y sonido.
#define SDL_MAIN_HANDLED
#include "ffi_core.h"
#include "av.h"
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <set>
#include "av_report.h"

namespace
{
std::vector<int> g_dump; // --dump <cuadro>: lista Steam y port de ese snapshot
std::vector<std::string> g_timeline; // --timeline <texto>: cambios de las familias de sprite que lo contienen


void timeline(const AvTrace &steam, const AvTrace &port, const std::string &pat)
{
    std::printf("\n--- timeline '%s' (cuadro: Steam | port) ---\n", pat.c_str());
    std::string ls, lp;
    for (auto &[f, fr] : steam)
    {
        if (!fr.snap || !port.count(f))
            continue;
        auto fams = [&](const std::vector<AvObj> &v) {
            std::set<std::string> out;
            for (const AvObj &o : v)
                if (std::fabs(o.cx) - o.hx < 640 && std::fabs(o.cy) - o.hy < 360 &&
                    (o.sprite.find(pat) != std::string::npos || o.key.find(pat) != std::string::npos))
                    out.insert(av_family(o.sprite));
            std::string j;
            for (auto &x : out)
                j += (j.empty() ? "" : ",") + x;
            return j;
        };
        const std::string a = fams(fr.sp), b = fams(port.at(f).sp);
        if (a != ls || b != lp)
            std::printf("  %5d: %-50s | %s\n", f, a.c_str(), b.c_str());
        ls = a;
        lp = b;
    }
}

void dump_frame(const AvTrace &steam, const AvTrace &port, int f)
{
    auto list = [](const char *who, const char *what, const std::vector<AvObj> &v) {
        std::printf("  %s %s (%d):\n", who, what, (int)v.size());
        for (const AvObj &o : v)
            std::printf("    %-46s %-36s c(%.1f, %.1f) h(%.1f, %.1f)%s\n", o.key.c_str(), o.sprite.c_str(), o.cx, o.cy,
                        o.hx, o.hy, o.angle != 0.0f ? (" ang " + std::to_string((int)o.angle)).c_str() : "");
    };
    std::printf("\n--- cuadro %d ---\n", f);
    if (steam.count(f))
    {
        list("Steam", "sp", steam.at(f).sp);
        list("Steam", "bx", steam.at(f).bx);
        for (auto &e : steam.at(f).sfx)
            std::printf("  Steam sfx %s\n", e.c_str());
    }
    if (port.count(f))
    {
        list("port", "sp", port.at(f).sp);
        list("port", "bx", port.at(f).bx);
        for (auto &e : port.at(f).sfx)
            std::printf("  port sfx %s\n", e.c_str());
    }
}

int run_trace(const std::string &csv, const std::string &outdir)
{
    const auto t0 = std::chrono::steady_clock::now();
    std::string base = csv.size() > 4 && csv.substr(csv.size() - 4) == ".csv" ? csv.substr(0, csv.size() - 4) : csv;
    AvTrace steam, port;
    if (!av_load_steam(base + "_av.jsonl", steam))
    {
        std::fprintf(stderr, "no pude leer %s_av.jsonl\n", base.c_str());
        return -1;
    }
    const std::string av = base + "_av.jsonl";
    // AVCHECK_NO_STEER=1: sin sincronizar el azar con Steam (para ver cuanto aporta steer.rs).
    const bool steer_on = !std::getenv("AVCHECK_NO_STEER");
    AvReplay *r = av_replay_open(csv.c_str(), steer_on ? av.c_str() : nullptr);
    if (!r)
        return -1;
    AvAudio audio;
    AvNotes sim;
    char err[1024];
    int rows = 0;
    for (int f; (f = av_replay_step(r)) >= 0; rows++)
    {
        const GameState &st = *av_replay_state(r);
        if (av_replay_sim_errors(r, err, sizeof err) > 0)
            sim.emplace_back(f, err);
        uint32_t sf = 0, bf = 0;
        av_replay_sfx(r, &sf, &bf);
        AvFrame &fr = port[f];
        fr.f = f;
        auto it = steam.find(f);
        fr.snap = it != steam.end() && it->second.snap;
        const float dt = (1.0f / 60.0f) * (float)(av_replay_updates(r) ? av_replay_updates(r) : 1);
        av_audio_step(audio, st, sf, bf, av_replay_psfx(r), dt, fr.sfx);
        av_port_snapshot(st, fr);
    }
    AvNotes steer;
    for (uint32_t i = 0;; i++)
    {
        const int f = av_replay_steer_log(r, i, err, sizeof err);
        if (f < 0)
            break;
        steer.emplace_back(f, err);
    }
    av_replay_close(r);
    const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();

    for (int f : g_dump)
        dump_frame(steam, port, f);
    for (const std::string &t : g_timeline)
        timeline(steam, port, t);
    AvReport *rep = av_compare(steam, port, sim, steer);
    std::string name = base.substr(base.find_last_of("/\\") + 1);
    char title[512];
    std::snprintf(title, sizeof title, "%s  (%d filas, %.0f ms)", name.c_str(), rows, ms);
    const int groups = av_print_report(rep, title, stdout);
    if (!outdir.empty())
    {
        const std::string path = outdir + "/" + name + "_avcheck.txt";
        if (FILE *fo = std::fopen(path.c_str(), "w"))
        {
            av_print_report(rep, title, fo);
            std::fclose(fo);
            std::printf("\nreporte: %s\n", path.c_str());
        }
    }
    av_free_report(rep);
    return groups;
}
}

int main(int argc, char **argv)
{
    std::vector<std::string> traces;
    std::string outdir;
    for (int i = 1; i < argc; i++)
    {
        if (!std::strcmp(argv[i], "--out") && i + 1 < argc)
            outdir = argv[++i];
        else if (!std::strcmp(argv[i], "--timeline") && i + 1 < argc)
            g_timeline.push_back(argv[++i]);
        else if (!std::strcmp(argv[i], "--dump") && i + 1 < argc)
            g_dump.push_back(std::atoi(argv[++i]));
        else
            traces.push_back(argv[i]);
    }
    if (traces.empty())
    {
        std::fprintf(stderr, "uso: avcheck <traza>.csv [...] [--out <carpeta>]\n");
        return 2;
    }
    av_port_init();
    int bad = 0;
    for (const std::string &t : traces)
    {
        const int g = run_trace(t, outdir);
        bad += g != 0;
    }
    return bad ? 1 : 0;
}
