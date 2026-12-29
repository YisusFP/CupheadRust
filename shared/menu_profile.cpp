#include "menu_profile.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cerrno>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#else
#include <sys/stat.h>
#include <unistd.h>
#endif

namespace
{
constexpr char profile_path[] = "build/saves.dat";
constexpr int slot_bytes = 12;
constexpr int options_bytes_v1 = 8;
constexpr int options_bytes_v2 = 13;
constexpr int progress_offset = slot_bytes + options_bytes_v2;
constexpr int extras_offset = progress_offset + 3;
constexpr int extras_per_slot = 7;
constexpr int profile_bytes_v3 = extras_offset;
constexpr int profile_bytes_v4 = extras_offset + 3 * extras_per_slot;
constexpr int weapons_offset = profile_bytes_v4; // v5: Shot-A, Shot-B+1 por ranura
constexpr int profile_bytes_v5 = weapons_offset + 3 * 2;
constexpr int runs_offset = profile_bytes_v5; // v6: niveles extra y monedas por ranura
constexpr int runs_per_slot = 3;               // [bit0 Hilda, bit1 Forest Follies, bit2 Treetop Trouble], monedas 1-1, 1-2
constexpr int profile_bytes_v6 = runs_offset + 3 * runs_per_slot;
constexpr int v7_offset = profile_bytes_v6; // v7: monedas, tienda, equipamiento y progreso Isla 1
constexpr int v7_per_slot = 12;
constexpr int profile_bytes_v7 = v7_offset + 3 * v7_per_slot;
constexpr int v8_offset = profile_bytes_v7; // v8: mejores tiempos, grados Run & Gun, jugado y experto
constexpr int v8_per_slot = 18;
constexpr int profile_bytes_v8 = v8_offset + 3 * v8_per_slot;
constexpr int v9_offset = profile_bytes_v8; // v9: mascara de contratos (solo Regular/Expert)
constexpr int v9_per_slot = 1;
constexpr int profile_bytes_v9 = v9_offset + 3 * v9_per_slot;
constexpr int v10_offset = profile_bytes_v9; // v10: isla actual y progreso de la isla 2
constexpr int v10_per_slot = 33;
constexpr int profile_bytes_v10 = v10_offset + 3 * v10_per_slot;
constexpr int v11_offset = profile_bytes_v10; // v11: progreso de la isla 3
constexpr int v11_per_slot = 42;
constexpr int profile_bytes_v11 = v11_offset + 3 * v11_per_slot;
constexpr int v12_offset = profile_bytes_v11; // v12: NPCs de islas 2 y 3, muertes y cadena musical
constexpr int v12_per_slot = 5;
constexpr int profile_bytes = v12_offset + 3 * v12_per_slot;
// v13: modo 1 HP. Al guardado v12 le siguen 4 bytes por ranura (modo, isla del punto de control e intentos) y los tres
// puntos de control, que son otro guardado v12 completo. Solo se escribe si alguna ranura usa el modo: una partida
// normal sigue saliendo en v12, byte por byte.
constexpr int challenge_offset = profile_bytes;
constexpr int challenge_per_slot = 4;
constexpr int checkpoint_offset = challenge_offset + 3 * challenge_per_slot;
constexpr int profile_bytes_v13 = checkpoint_offset + profile_bytes;
// v14: el infierno. A los bytes de v13 (con el modo 1 HP en cero si nadie lo usa) les siguen los de las tres ranuras y los
// de sus tres puntos de control. Solo se escribe si alguna llego al infierno: las demas partidas salen como antes.
constexpr int isle4_offset = profile_bytes_v13;
constexpr int isle4_per_slot = 12;
constexpr int profile_bytes_v14 = isle4_offset + 6 * isle4_per_slot;
constexpr uint8_t challenge_mode_last = 3;
constexpr uint8_t options_version_v1 = 1;
constexpr uint8_t options_version_v2 = 2;
constexpr uint8_t profile_version_v3 = 3;
constexpr uint8_t profile_version_v4 = 4;
constexpr uint8_t profile_version_v5 = 5;
constexpr uint8_t profile_version_v6 = 6;
constexpr uint8_t profile_version_v7 = 7;
constexpr uint8_t profile_version_v8 = 8;
constexpr uint8_t profile_version_v9 = 9;
constexpr uint8_t profile_version_v10 = 10;
constexpr uint8_t profile_version_v11 = 11;
constexpr uint8_t profile_version_v12 = 12;
constexpr uint8_t profile_version_v13 = 13;
constexpr uint8_t profile_version_v14 = 14;
constexpr uint8_t profile_version_last = profile_version_v14;

int popcount16(uint16_t m)
{
    int c = 0;
    for (; m; m = static_cast<uint16_t>(m & (m - 1)))
        ++c;
    return c;
}

uint8_t popcount5(uint8_t m)
{
    uint8_t c = 0;
    for (int b = 0; b < 5; ++b)
        c += (m & (1u << b)) != 0 ? 1 : 0;
    return c;
}

bool from_version(uint8_t v, uint8_t first) { return v >= first && v <= profile_version_last; }
bool at_least_v3(uint8_t v) { return from_version(v, profile_version_v3); }
bool at_least_v5(uint8_t v) { return from_version(v, profile_version_v5); }
bool at_least_v6(uint8_t v) { return from_version(v, profile_version_v6); }
bool at_least_v7(uint8_t v) { return from_version(v, profile_version_v7); }
bool at_least_v8(uint8_t v) { return from_version(v, profile_version_v8); }

void put16(uint8_t *out, int v)
{
    out[0] = static_cast<uint8_t>(v & 0xFF);
    out[1] = static_cast<uint8_t>((v >> 8) & 0xFF);
}
uint16_t get16(const uint8_t *in) { return static_cast<uint16_t>(in[0] | (in[1] << 8)); }

// v10, 33 bytes: isla, banderas, posicion, cuatro mascaras, 7 notas, 7 tiempos y monedas de los dos Run & Gun.
void write_isle2(uint8_t *out, const SlotProgress &p)
{
    const Isle2Progress &q = p.isle2;
    out[0] = p.map_world >= 2 && p.map_world <= 4 ? std::min<uint8_t>(p.map_world, 3) : 1; // el infierno va en v14
    out[1] = static_cast<uint8_t>((q.map_valid ? 1 : 0) | (q.hidden_coin ? 2 : 0));
    put16(out + 2, q.map_x_cm);
    put16(out + 4, q.map_y_cm);
    out[6] = static_cast<uint8_t>(q.cleared);
    out[7] = static_cast<uint8_t>(q.contracts);
    out[8] = static_cast<uint8_t>(q.expert);
    out[9] = static_cast<uint8_t>(q.played);
    for (int i = 0; i < ISLE2_LEVELS; ++i)
    {
        out[10 + i] = q.grade[i];
        put16(out + 17 + i * 2, q.best_time_s[i]);
    }
    out[31] = q.coins[0];
    out[32] = q.coins[1];
}

void read_isle2(const uint8_t *in, SlotProgress &p)
{
    constexpr uint8_t levels = (1u << ISLE2_LEVELS) - 1, bosses = (1u << ISLE2_BOSSES) - 1;
    Isle2Progress &q = p.isle2;
    p.map_world = in[0] == 2 || in[0] == 3 ? in[0] : 1;
    q.map_valid = (in[1] & 1) != 0;
    q.hidden_coin = (in[1] & 2) != 0;
    q.map_x_cm = static_cast<int16_t>(get16(in + 2));
    q.map_y_cm = static_cast<int16_t>(get16(in + 4));
    q.cleared = in[6] & levels;
    q.contracts = in[7] & bosses;
    q.expert = in[8] & bosses;
    q.played = in[9] & levels;
    for (int i = 0; i < ISLE2_LEVELS; ++i)
    {
        q.grade[i] = in[10 + i] <= (i < ISLE2_BOSSES ? 13 : 14) ? in[10 + i] : 0;
        q.best_time_s[i] = get16(in + 17 + i * 2);
    }
    q.coins[0] = in[31] & 31;
    q.coins[1] = in[32] & 31;
}

// v11, 42 bytes: banderas, posicion, cuatro mascaras de 16 bits, 9 notas, 9 tiempos y monedas de los dos Run & Gun.
void write_isle3(uint8_t *out, const SlotProgress &p)
{
    const Isle3Progress &q = p.isle3;
    out[0] = static_cast<uint8_t>((q.map_valid ? 1 : 0) | (q.hidden_coin ? 2 : 0) | (p.die_house2_visited ? 4 : 0) | (p.king_dice2_gone ? 8 : 0));
    put16(out + 1, q.map_x_cm);
    put16(out + 3, q.map_y_cm);
    put16(out + 5, q.cleared);
    put16(out + 7, q.contracts);
    put16(out + 9, q.expert);
    put16(out + 11, q.played);
    for (int i = 0; i < ISLE3_LEVELS; ++i)
    {
        out[13 + i] = q.grade[i];
        put16(out + 22 + i * 2, q.best_time_s[i]);
    }
    out[40] = q.coins[0];
    out[41] = q.coins[1];
}

void read_isle3(const uint8_t *in, SlotProgress &p)
{
    constexpr uint16_t levels = (1u << ISLE3_LEVELS) - 1, bosses = (1u << ISLE3_BOSSES) - 1;
    Isle3Progress &q = p.isle3;
    q.map_valid = (in[0] & 1) != 0;
    q.hidden_coin = (in[0] & 2) != 0;
    p.die_house2_visited = (in[0] & 4) != 0;
    p.king_dice2_gone = (in[0] & 8) != 0;
    q.map_x_cm = static_cast<int16_t>(get16(in + 1));
    q.map_y_cm = static_cast<int16_t>(get16(in + 3));
    q.cleared = get16(in + 5) & levels;
    q.contracts = get16(in + 7) & bosses;
    q.expert = get16(in + 9) & bosses;
    q.played = get16(in + 11) & levels;
    for (int i = 0; i < ISLE3_LEVELS; ++i)
    {
        q.grade[i] = in[13 + i] <= (i < ISLE3_BOSSES ? 13 : 14) ? in[13 + i] : 0;
        q.best_time_s[i] = get16(in + 22 + i * 2);
    }
    q.coins[0] = in[40] & 31;
    q.coins[1] = in[41] & 31;
}

bool isle4_used(const SlotProgress &p) { return p.map_world == 4 || p.isle4.map_valid || p.isle4.played || p.isle4.cleared || p.isle4.hidden_coin; }

// v14, 12 bytes: banderas (con si esta ahi), posicion, mascaras de dos bits, 2 notas y 2 tiempos.
void write_isle4(uint8_t *out, const SlotProgress &p)
{
    const Isle4Progress &q = p.isle4;
    out[0] = static_cast<uint8_t>((q.map_valid ? 1 : 0) | (q.hidden_coin ? 2 : 0) | (p.map_world == 4 ? 4 : 0));
    put16(out + 1, q.map_x_cm);
    put16(out + 3, q.map_y_cm);
    out[5] = static_cast<uint8_t>((q.cleared & 3) | (q.contracts & 3) << 2 | (q.expert & 3) << 4 | (q.played & 3) << 6);
    for (int i = 0; i < ISLE4_LEVELS; ++i)
    {
        out[6 + i] = q.grade[i];
        put16(out + 8 + i * 2, q.best_time_s[i]);
    }
}

void read_isle4(const uint8_t *in, SlotProgress &p)
{
    Isle4Progress &q = p.isle4;
    q.map_valid = (in[0] & 1) != 0;
    q.hidden_coin = (in[0] & 2) != 0;
    if (in[0] & 4)
        p.map_world = 4;
    q.map_x_cm = static_cast<int16_t>(get16(in + 1));
    q.map_y_cm = static_cast<int16_t>(get16(in + 3));
    q.cleared = in[5] & 3;
    q.contracts = in[5] >> 2 & 3;
    q.expert = in[5] >> 4 & 3;
    q.played = in[5] >> 6 & 3;
    for (int i = 0; i < ISLE4_LEVELS; ++i)
    {
        q.grade[i] = in[6 + i] <= 13 ? in[6 + i] : 0;
        q.best_time_s[i] = get16(in + 8 + i * 2);
    }
}

bool update_best_time(SlotProgress &progress, uint8_t chk_idx, uint16_t clear_time_s, uint8_t grade, uint8_t prev_best_grade)
{
    if (chk_idx >= 7 || clear_time_s == 0)
        return false;
    uint16_t &best = progress.best_time_s[chk_idx];
    if (best == 0 || grade > prev_best_grade || (grade == prev_best_grade && clear_time_s < best))
    {
        best = clear_time_s;
        return true;
    }
    return false;
}
}

void title_menu_load_profile(MenuState &ms, ProfileProgress &progress)
{
    progress = {};
    read_profile_file(ms, progress, profile_path, false); // Keep legacy PC imports compatible.
}

namespace
{
ProfileRead decode_profile(MenuState &ms, ProfileProgress &progress, const uint8_t *bytes, size_t length, bool strict);
bool read_challenge(const MenuState &ms, ProfileProgress &progress, const uint8_t *bytes);
} // namespace

ProfileRead read_profile_file(MenuState &ms, ProfileProgress &progress, const char *path, bool strict)
{
    FILE *file = std::fopen(path, "rb");
    if (!file)
        return errno == ENOENT ? ProfileRead::Missing : ProfileRead::Unreadable;

    uint8_t bytes[profile_bytes_v14 + 1] = {};
    const size_t length = std::fread(bytes, 1, sizeof(bytes), file);
    const bool failed = std::ferror(file) != 0;
    if (std::fclose(file) || failed)
        return ProfileRead::Unreadable;
    const ProfileRead result = decode_profile(ms, progress, bytes, length, strict);
    if (result != ProfileRead::Complete || length < profile_bytes_v13 || !from_version(bytes[12], profile_version_v13))
        return result;
    if (!read_challenge(ms, progress, bytes))
        return ProfileRead::Invalid;
    if (length >= profile_bytes_v14 && from_version(bytes[12], profile_version_v14))
        for (int i = 0; i < 3; ++i)
        {
            if (!ms.slots[i].used)
                continue;
            read_isle4(bytes + isle4_offset + i * isle4_per_slot, progress.slots[i]);
            ms.slots[i].percent = compute_completion_percent(progress.slots[i]);
            if (progress.challenge[i].checkpoint_world != 0)
                read_isle4(bytes + isle4_offset + (3 + i) * isle4_per_slot, progress.challenge[i].checkpoint);
        }
    return result;
}

namespace
{
// Un guardado completo, de cualquier version, sin la parte del modo 1 HP.
ProfileRead decode_profile(MenuState &ms, ProfileProgress &progress, const uint8_t *bytes, size_t length, bool strict)
{
    // Legacy slot-only saves have no version byte. Never decode a partial
    // newer save as an earlier version just because its prefix fits.
    constexpr size_t sizes[] = {0, slot_bytes + options_bytes_v1, progress_offset,
        profile_bytes_v3, profile_bytes_v4, profile_bytes_v5, profile_bytes_v6,
        profile_bytes_v7, profile_bytes_v8, profile_bytes_v9, profile_bytes_v10,
        profile_bytes_v11, profile_bytes, profile_bytes_v13, profile_bytes_v14};
    if (length < slot_bytes || (strict && length != slot_bytes && (bytes[12] == 0 ||
        bytes[12] > profile_version_last || length != sizes[bytes[12]])))
        return ProfileRead::Invalid;
    progress = {};

    for (int i = 0; i < 3; ++i)
    {
        const uint8_t *slot = bytes + i * 4;
        if (strict && (slot[0] > 1 || slot[1] > 1))
            return ProfileRead::Invalid;
        ms.slots[i] = {slot[0] == 1, slot[1] == 1, slot[2], slot[3]};
        if (!ms.slots[i].used)
            continue;
        if (length >= profile_bytes_v3 && at_least_v3(bytes[12]))
        {
            const uint8_t saved = bytes[progress_offset + i];
            if (saved <= 14)
                progress.slots[i] = {saved != 0, static_cast<uint8_t>(saved > 1 ? saved - 1 : 0)};
        }
        else if (ms.slots[i].world != 0 && ms.slots[i].percent >= 15)
        {
            // Previous builds only advanced to 15 percent on the first clear.
            progress.slots[i].root_pack_cleared = true;
        }
    }
    if (length >= profile_bytes_v4 && (bytes[12] == profile_version_v4 || at_least_v5(bytes[12])))
    {
        for (int i = 0; i < 3; ++i)
        {
            const uint8_t *e = bytes + extras_offset + i * extras_per_slot;
            if (!ms.slots[i].used)
                continue;
            SlotProgress &p = progress.slots[i];
            p.slime_cleared = e[0] == 1;
            p.best_slime_grade = e[1] <= 13 ? e[1] : 0;
            p.map_valid = e[2] == 1;
            p.map_x_cm = static_cast<int16_t>(e[3] | (e[4] << 8));
            p.map_y_cm = static_cast<int16_t>(e[5] | (e[6] << 8));
        }
    }
    if (length >= profile_bytes_v6 && at_least_v6(bytes[12]))
    {
        for (int i = 0; i < 3; ++i)
        {
            if (!ms.slots[i].used)
                continue;
            const uint8_t *r = bytes + runs_offset + i * runs_per_slot;
            SlotProgress &p = progress.slots[i];
            p.blimp_cleared = (r[0] & 1) != 0;
            p.forest_cleared = (r[0] & 2) != 0;
            p.tree_cleared = (r[0] & 4) != 0;
            p.forest_coins = r[1] & 31;
            p.tree_coins = r[2] & 31;
        }
    }
    if (length >= profile_bytes_v7 && at_least_v7(bytes[12]))
    {
        for (int i = 0; i < 3; ++i)
        {
            if (!ms.slots[i].used)
                continue;
            const uint8_t *v = bytes + v7_offset + i * v7_per_slot;
            SlotProgress &p = progress.slots[i];
            p.coins = static_cast<uint16_t>(v[0] | (v[1] << 8));
            p.owned_weapons = static_cast<uint8_t>(v[2] | 1u);
            p.owned_charms = v[3] & 63u;
            p.unlocked_supers = v[4];
            p.equipped_super = v[5];
            p.equipped_charm = v[6];
            p.frogs_cleared = (v[7] & 1) != 0;
            p.flower_cleared = (v[7] & 2) != 0;
            p.mausoleum1_cleared = (v[7] & 4) != 0;
            p.shmup_tut_cleared = (v[7] & 8) != 0;
            p.plane_bomb_unlocked = (v[7] & 16) != 0;
            p.die_house_cleared = (v[7] & 32) != 0;
            p.best_frogs_grade = v[8] <= 13 ? v[8] : 0;
            p.best_flower_grade = v[9] <= 13 ? v[9] : 0;
            p.best_blimp_grade = v[10] <= 13 ? v[10] : 0;
            p.map_flags = v[11];
        }
    }
    else
    {
        // Migracion desde v1..v6: Peashooter siempre en propiedad y contratos previos inferidos
        for (int i = 0; i < 3; ++i)
        {
            if (!ms.slots[i].used)
                continue;
            SlotProgress &p = progress.slots[i];
            p.owned_weapons |= 1u;
            if (ms.slots[i].percent >= 45)
                p.frogs_cleared = true;
            if (ms.slots[i].percent >= 60)
                p.flower_cleared = true;
            p.coins = static_cast<uint16_t>(popcount5(p.forest_coins) + popcount5(p.tree_coins));
        }
    }
    if (length >= profile_bytes_v8 && at_least_v8(bytes[12]))
    {
        for (int i = 0; i < 3; ++i)
        {
            if (!ms.slots[i].used)
                continue;
            const uint8_t *v8 = bytes + v8_offset + i * v8_per_slot;
            SlotProgress &p = progress.slots[i];
            for (int k = 0; k < 7; ++k)
                p.best_time_s[k] = static_cast<uint16_t>(v8[k * 2] | (v8[k * 2 + 1] << 8));
            p.best_forest_grade = v8[14] <= 14 ? v8[14] : 0;
            p.best_tree_grade = v8[15] <= 14 ? v8[15] : 0;
            p.played_mask = v8[16];
            p.expert_mask = v8[17];
        }
    }
    else
    {
        for (int i = 0; i < 3; ++i)
        {
            if (!ms.slots[i].used)
                continue;
            SlotProgress &p = progress.slots[i];
            if (p.root_pack_cleared) p.played_mask |= (1u << CHK_LVL_VEGGIES);
            if (p.slime_cleared)     p.played_mask |= (1u << CHK_LVL_SLIME);
            if (p.blimp_cleared)     p.played_mask |= (1u << CHK_LVL_BLIMP);
            if (p.flower_cleared)    p.played_mask |= (1u << CHK_LVL_FLOWER);
            if (p.frogs_cleared)     p.played_mask |= (1u << CHK_LVL_FROGS);
            if (p.forest_cleared)    p.played_mask |= (1u << CHK_LVL_FOREST);
            if (p.tree_cleared)      p.played_mask |= (1u << CHK_LVL_TREE);
        }
    }
    if (length >= profile_bytes_v9 && from_version(bytes[12], profile_version_v9))
    {
        for (int i = 0; i < 3; ++i)
        {
            if (!ms.slots[i].used)
                continue;
            progress.slots[i].contracts_mask = bytes[v9_offset + i] & 31u;
        }
    }
    else
    {
        for (int i = 0; i < 3; ++i)
        {
            if (!ms.slots[i].used)
                continue;
            SlotProgress &p = progress.slots[i];
            p.contracts_mask = static_cast<uint8_t>((p.root_pack_cleared ? (1u << CHK_LVL_VEGGIES) : 0u)
                                                    | (p.slime_cleared ? (1u << CHK_LVL_SLIME) : 0u)
                                                    | (p.blimp_cleared ? (1u << CHK_LVL_BLIMP) : 0u)
                                                    | (p.flower_cleared ? (1u << CHK_LVL_FLOWER) : 0u)
                                                    | (p.frogs_cleared ? (1u << CHK_LVL_FROGS) : 0u));
        }
    }
    if (length >= profile_bytes_v10 && from_version(bytes[12], profile_version_v10))
        for (int i = 0; i < 3; ++i)
            if (ms.slots[i].used)
                read_isle2(bytes + v10_offset + i * v10_per_slot, progress.slots[i]);
    if (length >= profile_bytes_v11 && from_version(bytes[12], profile_version_v11))
        for (int i = 0; i < 3; ++i)
            if (ms.slots[i].used)
                read_isle3(bytes + v11_offset + i * v11_per_slot, progress.slots[i]);
    if (length >= profile_bytes && from_version(bytes[12], profile_version_v12))
        for (int i = 0; i < 3; ++i)
            if (ms.slots[i].used)
            {
                const uint8_t *v12 = bytes + v12_offset + i * v12_per_slot;
                progress.slots[i].death_count = get16(v12);
                progress.slots[i].npc_flags = get16(v12 + 2) & 0x0FFFu;
                progress.slots[i].music_chain = v12[4] <= 7 ? v12[4] : 0;
            }
    if (length >= profile_bytes_v5 && at_least_v5(bytes[12]))
    {
        for (int i = 0; i < 3; ++i)
        {
            if (!ms.slots[i].used)
                continue;
            const uint8_t *w = bytes + weapons_offset + i * 2;
            slot_set_shots(progress.slots[i], w[0], w[1] == 0 ? 0xFF : static_cast<uint8_t>(w[1] - 1));
        }
    }
    if (length >= profile_bytes_v7 && at_least_v7(bytes[12]))
    {
        for (int i = 0; i < 3; ++i)
        {
            if (ms.slots[i].used)
                ms.slots[i].percent = compute_completion_percent(progress.slots[i]);
        }
    }
    if (length >= slot_bytes + options_bytes_v1 &&
        (bytes[12] == options_version_v1 || bytes[12] == options_version_v2 || at_least_v3(bytes[12])))
    {
        ms.master_vol = bytes[13] <= 10 ? bytes[13] : ms.master_vol;
        ms.music_vol = bytes[14] <= 10 ? bytes[14] : ms.music_vol;
        ms.sfx_vol = bytes[15] <= 10 ? bytes[15] : ms.sfx_vol;
        ms.vintage_mode = bytes[16] == 1;
        ms.fullscreen = bytes[17] == 1;
        ms.filter = bytes[18] <= 2 ? bytes[18] : ms.filter;
        ms.language = bytes[19] <= 2 ? bytes[19] : ms.language;
    }
    if (length >= progress_offset && (bytes[12] == options_version_v2 || at_least_v3(bytes[12])))
    {
        ms.resolution = bytes[20] <= 2 ? bytes[20] : ms.resolution;
        ms.vsync = bytes[21] == 1;
        ms.overscan = bytes[22] <= 10 ? bytes[22] : ms.overscan;
        ms.brightness = bytes[23] <= 10 ? bytes[23] : ms.brightness;
        ms.color_bleed = bytes[24] <= 10 ? bytes[24] : ms.color_bleed;
    }
    return ProfileRead::Complete;
}

bool read_challenge(const MenuState &ms, ProfileProgress &progress, const uint8_t *bytes)
{
    // decode_profile tambien toca los ajustes del menu: los puntos de control se leen sobre una copia.
    MenuState scratch = ms;
    ProfileProgress saved;
    const uint8_t *image = bytes + checkpoint_offset;
    if (image[12] != profile_version_v12 || decode_profile(scratch, saved, image, profile_bytes, true) != ProfileRead::Complete)
        return false;
    for (int i = 0; i < 3; ++i)
    {
        const uint8_t *c = bytes + challenge_offset + i * challenge_per_slot;
        ChallengeSlot &out = progress.challenge[i];
        out = {};
        if (!ms.slots[i].used || c[0] > challenge_mode_last)
            continue;
        out.mode = c[0];
        out.attempts = get16(c + 2);
        // Un punto de control sin su copia dejaria la isla vacia: mejor volver al inicio.
        if (c[1] >= 2 && c[1] <= 4 && scratch.slots[i].used)
        {
            out.checkpoint_world = c[1];
            out.checkpoint = saved.slots[i];
        }
    }
    return true;
}
} // namespace

int profile_a_minus_count(const SlotProgress &p)
{
    int c = 0;
    const uint8_t g1[7] = {p.best_root_pack_grade, p.best_slime_grade, p.best_blimp_grade, p.best_flower_grade,
                           p.best_frogs_grade, p.best_forest_grade, p.best_tree_grade};
    for (uint8_t g : g1)
        if (g >= 10) ++c;
    for (int i = 0; i < ISLE2_LEVELS; ++i)
        if (p.isle2.grade[i] >= 10) ++c;
    for (int i = 0; i < ISLE3_LEVELS; ++i)
        if (p.isle3.grade[i] >= 10) ++c;
    for (int i = 0; i < ISLE4_LEVELS; ++i)
        if (p.isle4.grade[i] >= 10) ++c;
    return c;
}

int profile_pacifist_count(const SlotProgress &p)
{
    int c = 0;
    if (p.best_forest_grade == 14) ++c;
    if (p.best_tree_grade == 14) ++c;
    for (int i = ISLE2_BOSSES; i < ISLE2_LEVELS; ++i)
        if (p.isle2.grade[i] == 14) ++c;
    for (int i = ISLE3_BOSSES; i < ISLE3_LEVELS; ++i)
        if (p.isle3.grade[i] == 14) ++c;
    return c;
}

uint8_t compute_completion_percent(const SlotProgress &progress)
{
    // PlayerData.GetCompletionPercentage (PlayerData.cs:1723-1787)
    const Isle2Progress &second = progress.isle2;
    const Isle3Progress &third = progress.isle3;
    constexpr uint16_t bosses2 = (1u << ISLE2_BOSSES) - 1, bosses3 = (1u << ISLE3_BOSSES) - 1;
    const int bosses_cleared = (progress.root_pack_cleared ? 1 : 0) + (progress.slime_cleared ? 1 : 0)
                             + (progress.frogs_cleared ? 1 : 0) + (progress.blimp_cleared ? 1 : 0)
                             + (progress.flower_cleared ? 1 : 0) + popcount16(second.cleared & bosses2) + popcount16(third.cleared & bosses3);
    const int bosses_normal_plus = popcount5(progress.contracts_mask) + popcount16(second.contracts) + popcount16(third.contracts);
    const int bosses_expert = popcount5(progress.expert_mask) + popcount16(second.expert) + popcount16(third.expert);
    const int rg_cleared = (progress.forest_cleared ? 1 : 0) + (progress.tree_cleared ? 1 : 0)
                         + popcount16(second.cleared & ~bosses2) + popcount16(third.cleared & ~bosses3);
    const int supers = popcount5(progress.unlocked_supers & 7u);
    const int coins = ((progress.map_flags & MAP_FLAG_TUT_COIN) ? 1 : 0)
                    + ((progress.map_flags & MAP_FLAG_MAC_COIN) ? 3 : 0)
                    + ((progress.map_flags & MAP_FLAG_HIDDEN_COIN) ? 1 : 0)
                    + popcount5(progress.forest_coins) + popcount5(progress.tree_coins)
                    + popcount5(second.coins[0]) + popcount5(second.coins[1]) + (second.hidden_coin ? 1 : 0)
                    + popcount5(third.coins[0]) + popcount5(third.coins[1]) + (third.hidden_coin ? 1 : 0)
                    + (progress.isle4.hidden_coin ? 1 : 0)
                    + ((progress.npc_flags & NPC_FLAG_W2_GINGER_COIN) ? 1 : 0)
                    + ((progress.npc_flags & NPC_FLAG_W2_JUGGLER_COIN) ? 1 : 0);
    const double pct = bosses_cleared * 1.5 + rg_cleared * 1.5 + coins * 0.5 + supers * 1.5
                     + bosses_normal_plus * 2.0 + bosses_expert * 5.0
                     + ((progress.isle4.cleared >> ISLE4_DICE & 1) ? 3.0 : 0.0) + ((progress.isle4.cleared >> ISLE4_DEVIL & 1) ? 4.0 : 0.0)
                     + ((progress.isle4.expert >> ISLE4_DICE & 1) ? 7.0 : 0.0) + ((progress.isle4.expert >> ISLE4_DEVIL & 1) ? 8.0 : 0.0);
    const long rounded = std::lrint(pct);
    return static_cast<uint8_t>(std::max<long>(0L, std::min<long>(200L, rounded)));
}

bool record_level_played(SlotProgress &progress, uint8_t chk_idx)
{
    if (chk_idx >= 7)
        return false;
    const uint8_t bit = static_cast<uint8_t>(1u << chk_idx);
    if ((progress.played_mask & bit) != 0)
        return false;
    progress.played_mask |= bit;
    return true;
}

bool record_root_pack_win(SaveSlot &slot, SlotProgress &progress, uint8_t grade, uint16_t clear_time_s, bool expert, bool award_contract)
{
    if (!slot.used)
        return false;
    const uint8_t prev_best = progress.best_root_pack_grade;
    const uint8_t best = std::max(grade, prev_best);
    const uint8_t exp_bit = expert ? static_cast<uint8_t>(1u << CHK_LVL_VEGGIES) : 0u;
    const uint8_t ctr_bit = award_contract ? static_cast<uint8_t>(1u << CHK_LVL_VEGGIES) : 0u;
    const bool t_upd = update_best_time(progress, CHK_LVL_VEGGIES, clear_time_s, grade, prev_best);
    const bool p_upd = record_level_played(progress, CHK_LVL_VEGGIES);
    const bool e_upd = (progress.expert_mask & exp_bit) != exp_bit;
    const bool c_upd = (progress.contracts_mask & ctr_bit) != ctr_bit;
    const bool was_cleared = progress.root_pack_cleared;
    // Solo los campos de la Raiz: con progress = {true, best} se perdian Slime, el mapa y las armas.
    progress.root_pack_cleared = true;
    progress.best_root_pack_grade = best;
    progress.expert_mask |= exp_bit;
    progress.contracts_mask |= ctr_bit;
    const uint8_t next_pct = compute_completion_percent(progress);
    const uint8_t next_world = std::max<uint8_t>(slot.world, 1);
    if (!t_upd && !p_upd && !e_upd && !c_upd && was_cleared && prev_best == best
        && slot.world == next_world && slot.percent == next_pct)
        return false;
    slot.world = next_world;
    slot.percent = next_pct;
    return true;
}

bool record_slime_win(SaveSlot &slot, SlotProgress &progress, uint8_t grade, uint16_t clear_time_s, bool expert, bool award_contract)
{
    if (!slot.used)
        return false;
    const uint8_t prev_best = progress.best_slime_grade;
    const uint8_t best = std::max(grade, prev_best);
    const uint8_t exp_bit = expert ? static_cast<uint8_t>(1u << CHK_LVL_SLIME) : 0u;
    const uint8_t ctr_bit = award_contract ? static_cast<uint8_t>(1u << CHK_LVL_SLIME) : 0u;
    const bool t_upd = update_best_time(progress, CHK_LVL_SLIME, clear_time_s, grade, prev_best);
    const bool p_upd = record_level_played(progress, CHK_LVL_SLIME);
    const bool e_upd = (progress.expert_mask & exp_bit) != exp_bit;
    const bool c_upd = (progress.contracts_mask & ctr_bit) != ctr_bit;
    const bool was_cleared = progress.slime_cleared;
    progress.slime_cleared = true;
    progress.best_slime_grade = best;
    progress.expert_mask |= exp_bit;
    progress.contracts_mask |= ctr_bit;
    const uint8_t next_pct = compute_completion_percent(progress);
    const uint8_t next_world = std::max<uint8_t>(slot.world, 1);
    if (!t_upd && !p_upd && !e_upd && !c_upd && was_cleared && prev_best == best
        && slot.world == next_world && slot.percent == next_pct)
        return false;
    slot.world = next_world;
    slot.percent = next_pct;
    return true;
}

bool record_frogs_win(SaveSlot &slot, SlotProgress &progress, uint8_t grade, uint16_t clear_time_s, bool expert, bool award_contract)
{
    if (!slot.used)
        return false;
    const uint8_t prev_best = progress.best_frogs_grade;
    const uint8_t best = std::max(grade, prev_best);
    const uint8_t exp_bit = expert ? static_cast<uint8_t>(1u << CHK_LVL_FROGS) : 0u;
    const uint8_t ctr_bit = award_contract ? static_cast<uint8_t>(1u << CHK_LVL_FROGS) : 0u;
    const bool t_upd = update_best_time(progress, CHK_LVL_FROGS, clear_time_s, grade, prev_best);
    const bool p_upd = record_level_played(progress, CHK_LVL_FROGS);
    const bool e_upd = (progress.expert_mask & exp_bit) != exp_bit;
    const bool c_upd = (progress.contracts_mask & ctr_bit) != ctr_bit;
    const bool was_cleared = progress.frogs_cleared;
    progress.frogs_cleared = true;
    progress.best_frogs_grade = best;
    progress.expert_mask |= exp_bit;
    progress.contracts_mask |= ctr_bit;
    const uint8_t next_pct = compute_completion_percent(progress);
    const uint8_t next_world = std::max<uint8_t>(slot.world, 1);
    if (!t_upd && !p_upd && !e_upd && !c_upd && was_cleared && prev_best == best
        && slot.world == next_world && slot.percent == next_pct)
        return false;
    slot.world = next_world;
    slot.percent = next_pct;
    return true;
}

bool record_flower_win(SaveSlot &slot, SlotProgress &progress, uint8_t grade, uint16_t clear_time_s, bool expert, bool award_contract)
{
    if (!slot.used)
        return false;
    const uint8_t prev_best = progress.best_flower_grade;
    const uint8_t best = std::max(grade, prev_best);
    const uint8_t exp_bit = expert ? static_cast<uint8_t>(1u << CHK_LVL_FLOWER) : 0u;
    const uint8_t ctr_bit = award_contract ? static_cast<uint8_t>(1u << CHK_LVL_FLOWER) : 0u;
    const bool t_upd = update_best_time(progress, CHK_LVL_FLOWER, clear_time_s, grade, prev_best);
    const bool p_upd = record_level_played(progress, CHK_LVL_FLOWER);
    const bool e_upd = (progress.expert_mask & exp_bit) != exp_bit;
    const bool c_upd = (progress.contracts_mask & ctr_bit) != ctr_bit;
    const bool was_cleared = progress.flower_cleared;
    progress.flower_cleared = true;
    progress.best_flower_grade = best;
    progress.expert_mask |= exp_bit;
    progress.contracts_mask |= ctr_bit;
    const uint8_t next_pct = compute_completion_percent(progress);
    const uint8_t next_world = std::max<uint8_t>(slot.world, 1);
    if (!t_upd && !p_upd && !e_upd && !c_upd && was_cleared && prev_best == best
        && slot.world == next_world && slot.percent == next_pct)
        return false;
    slot.world = next_world;
    slot.percent = next_pct;
    return true;
}

bool record_blimp_win(SaveSlot &slot, SlotProgress &progress, uint8_t grade, uint16_t clear_time_s, bool expert, bool award_contract)
{
    if (!slot.used)
        return false;
    const uint8_t prev_best = progress.best_blimp_grade;
    const uint8_t best = std::max(grade, prev_best);
    const uint8_t exp_bit = expert ? static_cast<uint8_t>(1u << CHK_LVL_BLIMP) : 0u;
    const uint8_t ctr_bit = award_contract ? static_cast<uint8_t>(1u << CHK_LVL_BLIMP) : 0u;
    const bool t_upd = update_best_time(progress, CHK_LVL_BLIMP, clear_time_s, grade, prev_best);
    const bool p_upd = record_level_played(progress, CHK_LVL_BLIMP);
    const bool e_upd = (progress.expert_mask & exp_bit) != exp_bit;
    const bool c_upd = (progress.contracts_mask & ctr_bit) != ctr_bit;
    const bool was_cleared = progress.blimp_cleared;
    progress.blimp_cleared = true;
    progress.best_blimp_grade = best;
    progress.expert_mask |= exp_bit;
    progress.contracts_mask |= ctr_bit;
    const uint8_t next_pct = compute_completion_percent(progress);
    const uint8_t next_world = std::max<uint8_t>(slot.world, 1);
    if (!t_upd && !p_upd && !e_upd && !c_upd && was_cleared && prev_best == best
        && slot.world == next_world && slot.percent == next_pct)
        return false;
    slot.world = next_world;
    slot.percent = next_pct;
    return true;
}

bool record_platforming_win(SaveSlot &slot, SlotProgress &progress, bool tree, uint8_t coins, uint8_t grade, uint16_t clear_time_s)
{
    // LevelCoin.OnLevelComplete -> PlayerData.ApplyLevelCoins: las monedas del intento cuentan al terminar el nivel.
    if (!slot.used)
        return false;
    const uint8_t chk_idx = tree ? CHK_LVL_TREE : CHK_LVL_FOREST;
    bool &cleared = tree ? progress.tree_cleared : progress.forest_cleared;
    uint8_t &saved = tree ? progress.tree_coins : progress.forest_coins;
    uint8_t &best_g = tree ? progress.best_tree_grade : progress.best_forest_grade;
    const uint8_t prev_best = best_g;
    const uint8_t next_g = std::max(grade, prev_best);
    const uint8_t added = static_cast<uint8_t>((coins & ~saved) & 31);
    const uint8_t merged = static_cast<uint8_t>(saved | added);
    const bool t_upd = update_best_time(progress, chk_idx, clear_time_s, grade, prev_best);
    const bool p_upd = record_level_played(progress, chk_idx);
    const bool was_cleared = cleared;
    const uint8_t prev_saved = saved;
    cleared = true;
    saved = merged;
    best_g = next_g;
    progress.coins = static_cast<uint16_t>(progress.coins + popcount5(added));
    const uint8_t next_pct = compute_completion_percent(progress);
    const uint8_t next_world = std::max<uint8_t>(slot.world, 1);
    if (was_cleared && merged == prev_saved && next_g == prev_best && !t_upd && !p_upd
        && slot.world == next_world && slot.percent == next_pct)
        return false;
    slot.world = next_world;
    slot.percent = next_pct;
    return true;
}

namespace
{
template <class Isle> bool record_played(Isle &q, uint8_t level)
{
    if (level >= Isle::levels || (q.played & (1u << level)) != 0)
        return false;
    q.played |= static_cast<uint16_t>(1u << level);
    return true;
}

template <class Isle> bool record_win(SaveSlot &slot, SlotProgress &progress, Isle &q, uint8_t world, uint8_t level, uint8_t grade,
                                      uint16_t clear_time_s, bool expert, bool award_contract, uint8_t coins)
{
    if (!slot.used || level >= Isle::levels)
        return false;
    const Isle before = q;
    const uint16_t bit = static_cast<uint16_t>(1u << level);
    const uint8_t prev_best = q.grade[level];
    q.cleared |= bit;
    q.grade[level] = std::max(grade, prev_best);
    // Se queda el tiempo de la mejor nota, como update_best_time.
    uint16_t &best = q.best_time_s[level];
    if (clear_time_s != 0 && (best == 0 || grade > prev_best || (grade == prev_best && clear_time_s < best)))
        best = clear_time_s;
    bool changed = record_played(q, level);
    if (level < Isle::bosses)
    {
        q.expert |= expert ? bit : 0;
        q.contracts |= award_contract ? bit : 0;
    }
    else
    {
        uint8_t &saved = q.coins[level - Isle::bosses];
        const uint8_t added = static_cast<uint8_t>(coins & ~saved & 31);
        saved |= added;
        progress.coins = static_cast<uint16_t>(progress.coins + popcount5(added));
        changed |= added != 0;
    }
    const uint8_t next_pct = compute_completion_percent(progress);
    changed |= q.cleared != before.cleared || q.grade[level] != prev_best || best != before.best_time_s[level]
            || q.expert != before.expert || q.contracts != before.contracts || slot.world != world || slot.percent != next_pct;
    slot.world = world;
    slot.percent = next_pct;
    return changed;
}

// Donde se guarda la posicion del jugador en el mapa actual.
struct MapSpot { bool &valid; int16_t &x, &y; };
MapSpot map_spot(SlotProgress &p)
{
    switch (profile_map_world(p))
    {
    case 4: return {p.isle4.map_valid, p.isle4.map_x_cm, p.isle4.map_y_cm};
    case 3: return {p.isle3.map_valid, p.isle3.map_x_cm, p.isle3.map_y_cm};
    case 2: return {p.isle2.map_valid, p.isle2.map_x_cm, p.isle2.map_y_cm};
    default: return {p.map_valid, p.map_x_cm, p.map_y_cm};
    }
}
} // namespace

bool record_isle2_played(SlotProgress &progress, uint8_t level) { return record_played(progress.isle2, level); }
bool record_isle3_played(SlotProgress &progress, uint8_t level) { return record_played(progress.isle3, level); }
bool record_isle4_played(SlotProgress &progress, uint8_t level) { return record_played(progress.isle4, level); }

bool record_isle2_win(SaveSlot &slot, SlotProgress &progress, uint8_t level, uint8_t grade, uint16_t clear_time_s, bool expert, bool award_contract, uint8_t coins)
{
    return record_win(slot, progress, progress.isle2, 2, level, grade, clear_time_s, expert, award_contract, coins);
}

bool record_isle3_win(SaveSlot &slot, SlotProgress &progress, uint8_t level, uint8_t grade, uint16_t clear_time_s, bool expert, bool award_contract, uint8_t coins)
{
    return record_win(slot, progress, progress.isle3, 3, level, grade, clear_time_s, expert, award_contract, coins);
}

bool record_isle4_win(SaveSlot &slot, SlotProgress &progress, uint8_t level, uint8_t grade, uint16_t clear_time_s, bool expert)
{
    // En `contracts` queda que se vencio en Regular o mas (aqui no hay Simple): lo mira la bandera.
    return record_win(slot, progress, progress.isle4, 4, level, grade, clear_time_s, expert, true, 0);
}

void profile_set_map_position(SlotProgress &p, float x, float y)
{
    const MapSpot spot = map_spot(p);
    spot.valid = true;
    spot.x = static_cast<int16_t>(std::lround(x * 100.0f));
    spot.y = static_cast<int16_t>(std::lround(y * 100.0f));
}

bool profile_map_position(const SlotProgress &p, float &x, float &y)
{
    const MapSpot spot = map_spot(const_cast<SlotProgress &>(p));
    x = static_cast<float>(spot.x) / 100.0f;
    y = static_cast<float>(spot.y) / 100.0f;
    return spot.valid;
}

void profile_travel(SaveSlot &slot, SlotProgress &p, uint8_t world, bool keep_pos)
{
    const bool forward = world > profile_map_world(p);
    p.map_world = world >= 2 && world <= LAST_WORLD ? world : 1;
    slot.world = p.map_world;
    if (forward && !keep_pos)
        map_spot(p).valid = false; // MapData.EntryMethod.DiceHouseLeft: junto a la casa del dado de la entrada
}

void profile_take_map_coin(SlotProgress &p)
{
    if (profile_map_world(p) == 4)
        p.isle4.hidden_coin = true;
    else if (profile_map_world(p) == 3)
        p.isle3.hidden_coin = true;
    else if (profile_map_world(p) == 2)
        p.isle2.hidden_coin = true;
    else
        p.map_flags |= MAP_FLAG_HIDDEN_COIN;
    ++p.coins;
}

bool record_dice_gate(SlotProgress &p, bool visited, bool gone)
{
    const uint8_t flags = p.map_flags;
    const bool before = p.die_house_cleared, visited2 = p.die_house2_visited, gone2 = p.king_dice2_gone;
    if (profile_map_world(p) == 2)
    {
        p.die_house2_visited |= visited;
        p.king_dice2_gone |= gone;
    }
    else
    {
        p.map_flags |= visited ? MAP_FLAG_DIE_HOUSE_VISITED : 0;
        p.map_flags |= gone ? MAP_FLAG_KING_DICE_GONE : 0;
        p.die_house_cleared |= gone;
    }
    return flags != p.map_flags || before != p.die_house_cleared || visited2 != p.die_house2_visited || gone2 != p.king_dice2_gone;
}

bool record_mausoleum1_win(SaveSlot &slot, SlotProgress &progress)
{
    if (!slot.used)
        return false;
    const bool prev_cleared = progress.mausoleum1_cleared && (progress.unlocked_supers & 1u) != 0;
    progress.mausoleum1_cleared = true;
    progress.unlocked_supers |= 1u;
    const uint8_t next_pct = compute_completion_percent(progress);
    const uint8_t next_world = std::max<uint8_t>(slot.world, 1);
    if (prev_cleared && slot.world == next_world && slot.percent == next_pct)
        return false;
    slot.world = next_world;
    slot.percent = next_pct;
    return true;
}

bool record_later_mausoleum_win(SaveSlot &slot, SlotProgress &progress, uint8_t isle)
{
    if (!slot.used || isle < 2 || isle > 3 || profile_mausoleum_cleared(progress, isle))
        return false;
    progress.unlocked_supers |= 1u << (isle - 1);
    slot.percent = compute_completion_percent(progress);
    return true;
}

bool record_shmup_tut_win(SaveSlot &slot, SlotProgress &progress)
{
    if (!slot.used || progress.shmup_tut_cleared)
        return false;
    progress.shmup_tut_cleared = true;
    return true;
}

bool record_tutorial_coin(SaveSlot &slot, SlotProgress &progress)
{
    if (!slot.used || (progress.map_flags & 1u) != 0)
        return false;
    progress.map_flags |= 1u;
    progress.coins = static_cast<uint16_t>(progress.coins + 1);
    slot.percent = compute_completion_percent(progress);
    return true;
}

namespace
{
// Un guardado v12 completo en `bytes` (profile_bytes, ya en cero).
void encode_profile(uint8_t *bytes, const MenuState &ms, const SaveSlot *saves, const SlotProgress *levels)
{
    for (int i = 0; i < 3; ++i)
    {
        const SaveSlot &slot = saves[i];
        bytes[i * 4] = slot.used;
        bytes[i * 4 + 1] = slot.is_mugman;
        bytes[i * 4 + 2] = slot.percent;
        bytes[i * 4 + 3] = slot.world;
        const SlotProgress &level = levels[i];
        if (slot.used && level.root_pack_cleared)
            bytes[progress_offset + i] = static_cast<uint8_t>(1 + level.best_root_pack_grade);
        if (slot.used)
        {
            uint8_t *e = bytes + extras_offset + i * extras_per_slot;
            e[0] = level.slime_cleared;
            e[1] = level.best_slime_grade;
            e[2] = level.map_valid;
            e[3] = static_cast<uint8_t>(level.map_x_cm & 0xFF);
            e[4] = static_cast<uint8_t>((level.map_x_cm >> 8) & 0xFF);
            e[5] = static_cast<uint8_t>(level.map_y_cm & 0xFF);
            e[6] = static_cast<uint8_t>((level.map_y_cm >> 8) & 0xFF);
            bytes[weapons_offset + i * 2] = level.shot_a;
            bytes[weapons_offset + i * 2 + 1] = level.shot_b_plus1;
            uint8_t *r = bytes + runs_offset + i * runs_per_slot;
            r[0] = (uint8_t)((level.blimp_cleared ? 1 : 0) | (level.forest_cleared ? 2 : 0) | (level.tree_cleared ? 4 : 0));
            r[1] = level.forest_coins & 31;
            r[2] = level.tree_coins & 31;
            uint8_t *v = bytes + v7_offset + i * v7_per_slot;
            v[0] = static_cast<uint8_t>(level.coins & 0xFF);
            v[1] = static_cast<uint8_t>((level.coins >> 8) & 0xFF);
            v[2] = static_cast<uint8_t>(level.owned_weapons | 1u);
            v[3] = level.owned_charms & 63u;
            v[4] = level.unlocked_supers;
            v[5] = level.equipped_super;
            v[6] = level.equipped_charm;
            v[7] = static_cast<uint8_t>((level.frogs_cleared ? 1 : 0) | (level.flower_cleared ? 2 : 0)
                                        | (level.mausoleum1_cleared ? 4 : 0) | (level.shmup_tut_cleared ? 8 : 0)
                                        | (level.plane_bomb_unlocked ? 16 : 0) | (level.die_house_cleared ? 32 : 0));
            v[8] = level.best_frogs_grade;
            v[9] = level.best_flower_grade;
            v[10] = level.best_blimp_grade;
            v[11] = level.map_flags;
            uint8_t *v8 = bytes + v8_offset + i * v8_per_slot;
            for (int k = 0; k < 7; ++k)
            {
                v8[k * 2] = static_cast<uint8_t>(level.best_time_s[k] & 0xFF);
                v8[k * 2 + 1] = static_cast<uint8_t>((level.best_time_s[k] >> 8) & 0xFF);
            }
            v8[14] = level.best_forest_grade;
            v8[15] = level.best_tree_grade;
            v8[16] = level.played_mask;
            v8[17] = level.expert_mask;
            bytes[v9_offset + i] = level.contracts_mask & 31u;
            write_isle2(bytes + v10_offset + i * v10_per_slot, level);
            write_isle3(bytes + v11_offset + i * v11_per_slot, level);
            uint8_t *v12 = bytes + v12_offset + i * v12_per_slot;
            put16(v12, level.death_count);
            put16(v12 + 2, level.npc_flags & 0x0FFFu);
            v12[4] = level.music_chain <= 7 ? level.music_chain : 0;
        }
    }
    bytes[12] = profile_version_v12;
    bytes[13] = ms.master_vol;
    bytes[14] = ms.music_vol;
    bytes[15] = ms.sfx_vol;
    bytes[16] = ms.vintage_mode;
    bytes[17] = ms.fullscreen;
    bytes[18] = ms.filter;
    bytes[19] = ms.language;
    bytes[20] = ms.resolution;
    bytes[21] = ms.vsync;
    bytes[22] = ms.overscan;
    bytes[23] = ms.brightness;
    bytes[24] = ms.color_bleed;
}

// Anade el modo 1 HP detras del guardado v12. Devuelve los bytes que hay que escribir.
size_t encode_challenge(uint8_t *bytes, const MenuState &ms, const ProfileProgress &progress)
{
    bool any = false;
    for (int i = 0; i < 3; ++i)
        any |= ms.slots[i].used && progress.challenge[i].mode != 0;
    if (!any)
        return profile_bytes;
    SlotProgress points[3] = {};
    SaveSlot saves[3] = {};
    for (int i = 0; i < 3; ++i)
    {
        const ChallengeSlot &c = progress.challenge[i];
        if (!ms.slots[i].used || c.mode == 0)
            continue;
        uint8_t *out = bytes + challenge_offset + i * challenge_per_slot;
        out[0] = c.mode;
        out[1] = c.checkpoint_world;
        put16(out + 2, c.attempts);
        if (c.checkpoint_world == 0)
            continue;
        points[i] = c.checkpoint;
        saves[i] = {true, ms.slots[i].is_mugman, 0, c.checkpoint_world};
    }
    encode_profile(bytes + checkpoint_offset, ms, saves, points);
    bytes[12] = profile_version_v13;
    return profile_bytes_v13;
}

// Anade el infierno detras de lo anterior (`total` bytes). Devuelve los que hay que escribir.
size_t encode_isle4(uint8_t *bytes, const MenuState &ms, const ProfileProgress &progress, size_t total)
{
    bool any = false;
    for (int i = 0; i < 3; ++i)
        any |= ms.slots[i].used && isle4_used(progress.slots[i]);
    if (!any)
        return total;
    if (total == profile_bytes) // sin modo 1 HP, sus puntos de control van vacios
    {
        const SaveSlot saves[3] = {};
        const SlotProgress points[3] = {};
        encode_profile(bytes + checkpoint_offset, ms, saves, points);
    }
    for (int i = 0; i < 3; ++i)
    {
        if (!ms.slots[i].used)
            continue;
        write_isle4(bytes + isle4_offset + i * isle4_per_slot, progress.slots[i]);
        if (progress.challenge[i].mode != 0 && progress.challenge[i].checkpoint_world != 0)
            write_isle4(bytes + isle4_offset + (3 + i) * isle4_per_slot, progress.challenge[i].checkpoint);
    }
    bytes[12] = profile_version_v14;
    return profile_bytes_v14;
}
} // namespace

bool title_menu_save_profile(const MenuState &ms, const ProfileProgress &progress)
{
    uint8_t bytes[profile_bytes_v14] = {};
    encode_profile(bytes, ms, ms.slots, progress.slots);
    const size_t total = encode_isle4(bytes, ms, progress, encode_challenge(bytes, ms, progress));

#ifdef _WIN32
    CreateDirectoryA("build", nullptr);
    const unsigned long process_id = GetCurrentProcessId();
#else
    mkdir("build", 0755);
    const unsigned long process_id = static_cast<unsigned long>(getpid());
#endif
    char temp[64];
    std::snprintf(temp, sizeof(temp), "%s.%lu.tmp", profile_path, process_id);
    FILE *file = std::fopen(temp, "wb");
    if (!file)
    {
        std::perror(temp);
        return false;
    }
    const bool written = std::fwrite(bytes, 1, total, file) == total;
    const bool closed = std::fclose(file) == 0;
    if (written && closed)
    {
#ifdef _WIN32
        if (MoveFileExA(temp, profile_path, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
#else
        if (std::rename(temp, profile_path) == 0)
#endif
            return true;
    }
    std::fprintf(stderr, "No se pudo guardar %s\n", profile_path);
    std::remove(temp);
    return false;
}
