#pragma once
// Reporte del verificador A/V: divergencias agrupadas por (categoria, objeto, detalle) con el primer cuadro
// y cuantos snapshots (o eventos de sonido) la muestran.
#include "av.h"
#include <tuple>

struct AvReport
{
    struct Group
    {
        int first = 0, last = 0, count = 0;
        std::string example; // detalle del primer cuadro
    };
    std::map<std::tuple<std::string, std::string, std::string>, Group> groups;
    void add(const std::string &cat, const std::string &key, const std::string &group, int frame,
             const std::string &example = "");
};

using Counts = std::map<std::string, std::map<int, int>>;

// Familia de un sprite: el nombre sin el numero de cuadro ("blimp_idle_0014" -> "blimp_idle").
std::string av_family(const std::string &sprite);
int av_frame_no(const std::string &sprite);

void av_compare_presence(AvReport &rep, const char *cat, int f, const std::vector<AvObj> &s,
                         const std::vector<AvObj> &p, const Counts &cs, const Counts &cp, bool sprites);
// Collider -> sprite dueño: (objeto, nombre del sprite) -> semiejes y offset collider - sprite en Steam.
struct AvColSample
{
    float hx, hy, dx, dy;
};
using AvColIndex = std::map<std::pair<std::string, std::string>, std::vector<AvColSample>>;
const AvObj *av_owner_sprite(const std::vector<AvObj> &sp, const AvObj &col);
void av_index_colliders(const AvFrame &steam_all, AvColIndex &idx, std::map<std::string, std::vector<AvColSample>> &by_key);
void av_compare_bx_pairs(AvReport &rep, int f, const AvFrame &s, const AvFrame &p, const AvColIndex &idx,
                         const std::map<std::string, std::vector<AvColSample>> &by_key);
void av_compare_sp_pairs(AvReport &rep, int f, const std::vector<AvObj> &s, const std::vector<AvObj> &p,
                         const std::map<std::string, std::vector<std::pair<float, float>>> &steam_ext,
                         const std::map<std::string, int> &steam_max_count);
void av_finish_bx(AvReport &rep, const AvColIndex &idx, const std::map<std::string, std::vector<AvColSample>> &by_key);
void av_apply_capture_model(const AvTrace &steam, AvTrace &port);
void av_compare_sfx(AvReport &rep, const AvTrace &steam, const AvTrace &port);
