#include "menu_profile.h"
#include <algorithm>
#include <cstdio>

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
constexpr int profile_bytes = extras_offset + 3 * extras_per_slot;
constexpr uint8_t options_version_v1 = 1;
constexpr uint8_t options_version_v2 = 2;
constexpr uint8_t profile_version_v3 = 3;
constexpr uint8_t profile_version_v4 = 4;
}

void title_menu_load_profile(MenuState &ms, ProfileProgress &progress)
{
    progress = {};
    FILE *file = std::fopen(profile_path, "rb");
    if (!file)
        return;

    uint8_t bytes[profile_bytes] = {};
    const size_t length = std::fread(bytes, 1, sizeof(bytes), file);
    std::fclose(file);
    if (length < slot_bytes)
        return;

    for (int i = 0; i < 3; ++i)
    {
        const uint8_t *slot = bytes + i * 4;
        ms.slots[i] = {slot[0] == 1, slot[1] == 1, slot[2], slot[3]};
        if (!ms.slots[i].used)
            continue;
        if (length >= profile_bytes_v3 && (bytes[12] == profile_version_v3 || bytes[12] == profile_version_v4))
        {
            const uint8_t saved = bytes[progress_offset + i];
            if (saved <= 13)
                progress.slots[i] = {saved != 0, static_cast<uint8_t>(saved > 1 ? saved - 1 : 0)};
        }
        else if (ms.slots[i].world != 0 && ms.slots[i].percent >= 15)
        {
            // Previous builds only advanced to 15 percent on the first clear.
            progress.slots[i].root_pack_cleared = true;
        }
    }
    if (length >= profile_bytes && bytes[12] == profile_version_v4)
    {
        for (int i = 0; i < 3; ++i)
        {
            const uint8_t *e = bytes + extras_offset + i * extras_per_slot;
            if (!ms.slots[i].used)
                continue;
            SlotProgress &p = progress.slots[i];
            p.slime_cleared = e[0] == 1;
            p.best_slime_grade = e[1] <= 12 ? e[1] : 0;
            p.map_valid = e[2] == 1;
            p.map_x_cm = static_cast<int16_t>(e[3] | (e[4] << 8));
            p.map_y_cm = static_cast<int16_t>(e[5] | (e[6] << 8));
        }
    }
    if (length >= slot_bytes + options_bytes_v1 &&
        (bytes[12] == options_version_v1 || bytes[12] == options_version_v2 || bytes[12] == profile_version_v3 ||
         bytes[12] == profile_version_v4))
    {
        ms.master_vol = bytes[13] <= 10 ? bytes[13] : ms.master_vol;
        ms.music_vol = bytes[14] <= 10 ? bytes[14] : ms.music_vol;
        ms.sfx_vol = bytes[15] <= 10 ? bytes[15] : ms.sfx_vol;
        ms.vintage_mode = bytes[16] == 1;
        ms.fullscreen = bytes[17] == 1;
        ms.filter = bytes[18] <= 2 ? bytes[18] : ms.filter;
        ms.language = bytes[19] <= 2 ? bytes[19] : ms.language;
    }
    if (length >= progress_offset && (bytes[12] == options_version_v2 || bytes[12] == profile_version_v3 || bytes[12] == profile_version_v4))
    {
        ms.resolution = bytes[20] <= 2 ? bytes[20] : ms.resolution;
        ms.vsync = bytes[21] == 1;
        ms.overscan = bytes[22] <= 10 ? bytes[22] : ms.overscan;
        ms.brightness = bytes[23] <= 10 ? bytes[23] : ms.brightness;
        ms.color_bleed = bytes[24] <= 10 ? bytes[24] : ms.color_bleed;
    }
}

bool record_root_pack_win(SaveSlot &slot, SlotProgress &progress, uint8_t grade)
{
    const uint8_t best = std::max(grade, progress.best_root_pack_grade);
    if (!slot.used || (progress.root_pack_cleared && progress.best_root_pack_grade == best
                       && slot.world != 0 && slot.percent >= 15))
        return false;
    progress = {true, best};
    slot.world = std::max<uint8_t>(slot.world, 1);
    slot.percent = std::max<uint8_t>(slot.percent, 15);
    return true;
}

bool record_slime_win(SaveSlot &slot, SlotProgress &progress, uint8_t grade)
{
    const uint8_t best = std::max(grade, progress.best_slime_grade);
    if (!slot.used || (progress.slime_cleared && progress.best_slime_grade == best && slot.percent >= 30))
        return false;
    progress.slime_cleared = true;
    progress.best_slime_grade = best;
    slot.world = std::max<uint8_t>(slot.world, 1);
    slot.percent = std::max<uint8_t>(slot.percent, 30);
    return true;
}

bool record_frogs_win(SaveSlot &slot)
{
    // Ribby & Croaks: por ahora solo avanza el porcentaje de la partida (sin nota guardada).
    if (!slot.used || slot.percent >= 45)
        return false;
    slot.world = std::max<uint8_t>(slot.world, 1);
    slot.percent = 45;
    return true;
}

bool title_menu_save_profile(const MenuState &ms, const ProfileProgress &progress)
{
    uint8_t bytes[profile_bytes] = {};
    for (int i = 0; i < 3; ++i)
    {
        const SaveSlot &slot = ms.slots[i];
        bytes[i * 4] = slot.used;
        bytes[i * 4 + 1] = slot.is_mugman;
        bytes[i * 4 + 2] = slot.percent;
        bytes[i * 4 + 3] = slot.world;
        const SlotProgress &level = progress.slots[i];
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
        }
    }
    bytes[12] = profile_version_v4;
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
    const bool written = std::fwrite(bytes, 1, sizeof(bytes), file) == sizeof(bytes);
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
