// Argumentos de la linea de comandos: escena inicial (--tree, --devil, --map, --custom...) y modos de prueba.
#include "palace.h"
#include <cstdio>
#include <cstring>

static bool read_binary_file(const char *path, std::vector<uint8_t> &out)
{
    out.clear();
    std::FILE *f = std::fopen(path, "rb");
    if (!f)
        return false;
    std::fseek(f, 0, SEEK_END);
    long sz = std::ftell(f);
    if (sz < 0)
    {
        std::fclose(f);
        return false;
    }
    std::fseek(f, 0, SEEK_SET);
    out.resize((size_t)sz);
    size_t got = sz > 0 ? std::fread(out.data(), 1, (size_t)sz, f) : 0;
    std::fclose(f);
    if (got != (size_t)sz)
    {
        out.clear();
        return false;
    }
    return true;
}

void parse_args(App &app, int argc, char **argv)
{
    app.devil_greybox = argc > 1 && std::strcmp(argv[1], "--devil-greybox") == 0;
    app.greybox = app.devil_greybox;
    app.sandbox_map = argc > 1 && std::strcmp(argv[1], "--sandbox-map") == 0;
    app.initial_mode = app.sandbox_map ? MODE_SANDBOX_MAP : MODE_TITLE;
    app.custom_path.clear();
    app.custom_bytes.clear();
    app.custom_art.clear();
    app.custom_flight = false;
    for (int i = 1; i < argc; ++i)
    {
        const char *arg = argv[i];
        if (std::strcmp(arg, "--custom") == 0)
        {
            app.initial_mode = MODE_CUSTOM;
            if (i + 1 < argc && std::strncmp(argv[i + 1], "--", 2) != 0)
            {
                app.custom_path = argv[++i];
                if (!read_binary_file(app.custom_path.c_str(), app.custom_bytes) || app.custom_bytes.empty())
                {
                    std::fprintf(stderr, "No se pudo leer '%s'; se usara SAMPLE_SPEC.\n", app.custom_path.c_str());
                    app.custom_bytes.clear();
                }
                // Su arte: nivel.charte o, si no hay, arte.charte de la misma carpeta.
                const size_t slash = app.custom_path.find_last_of("\\/") + 1; // 0 si no hay carpeta
                const size_t dot = app.custom_path.find_last_of('.');
                const std::string stem = app.custom_path.substr(0, dot == std::string::npos || dot < slash ? std::string::npos : dot);
                if (!read_binary_file((stem + ".charte").c_str(), app.custom_art))
                    read_binary_file((app.custom_path.substr(0, slash) + "arte.charte").c_str(), app.custom_art);
                app.custom_flight = custom_is_flight(app.custom_bytes.data(), app.custom_bytes.size()) != 0;
            }
        }
        else if (std::strcmp(arg, "--difficulty") == 0 && i + 1 < argc)
        {
            const char *d = argv[++i];
            if (std::strcmp(d, "simple") == 0)
                app.level_difficulty = 0;
            else if (std::strcmp(d, "regular") == 0)
                app.level_difficulty = 1;
            else if (std::strcmp(d, "expert") == 0)
                app.level_difficulty = 2;
        }
        else if (i == 1)
        {
            if (std::strcmp(arg, "--level") == 0)
                app.initial_mode = MODE_LEVEL;
            else if (std::strcmp(arg, "--devil") == 0)
                app.initial_mode = MODE_DEVIL;
            else if (std::strcmp(arg, "--slime") == 0)
                app.initial_mode = MODE_SLIME;
            else if (std::strcmp(arg, "--frogs") == 0)
                app.initial_mode = MODE_FROGS;
            else if (std::strcmp(arg, "--flower") == 0)
                app.initial_mode = MODE_FLOWER;
            else if (std::strcmp(arg, "--blimp") == 0)
                app.initial_mode = MODE_BLIMP;
            else if (std::strcmp(arg, "--forest") == 0)
                app.initial_mode = MODE_FOREST;
            else if (std::strcmp(arg, "--tree") == 0)
                app.initial_mode = MODE_TREE;
            else if (std::strcmp(arg, "--mausoleum") == 0 || std::strcmp(arg, "--mausoleum2") == 0
                     || std::strcmp(arg, "--mausoleum3") == 0)
            {
                app.initial_mode = MODE_MAUSOLEUM;
                app.mausoleum_isle = arg[11] ? arg[11] - '0' : 1;
            }
            else if (std::strcmp(arg, "--shmup-tutorial") == 0)
                app.initial_mode = MODE_SHMUP_TUTORIAL;
            else if (std::strcmp(arg, "--dice-gate") == 0)
                app.initial_mode = MODE_DICE_GATE;
            else if (std::strcmp(arg, "--clown") == 0)
                app.initial_mode = MODE_CLOWN;
            else if (std::strcmp(arg, "--baroness") == 0)
                app.initial_mode = MODE_BARONESS;
            else if (std::strcmp(arg, "--djimmi") == 0)
                app.initial_mode = MODE_DJIMMI;
            else if (std::strcmp(arg, "--wally") == 0)
                app.initial_mode = MODE_WALLY;
            else if (std::strcmp(arg, "--grim") == 0)
                app.initial_mode = MODE_GRIM;
            else if (std::strcmp(arg, "--bee") == 0)
                app.initial_mode = MODE_BEE;
            else if (std::strcmp(arg, "--pirate") == 0)
                app.initial_mode = MODE_PIRATE;
            else if (std::strcmp(arg, "--mouse") == 0)
                app.initial_mode = MODE_MOUSE;
            else if (std::strcmp(arg, "--robot") == 0)
                app.initial_mode = MODE_ROBOT;
            else if (std::strcmp(arg, "--sally") == 0)
                app.initial_mode = MODE_SALLY;
            else if (std::strcmp(arg, "--mermaid") == 0)
                app.initial_mode = MODE_MERMAID;
            else if (std::strcmp(arg, "--train") == 0)
                app.initial_mode = MODE_TRAIN;
            else if (std::strcmp(arg, "--circus") == 0)
                app.initial_mode = MODE_CIRCUS;
            else if (std::strcmp(arg, "--funhouse") == 0)
                app.initial_mode = MODE_FUNHOUSE;
            else if (std::strcmp(arg, "--mountain") == 0)
                app.initial_mode = MODE_MOUNTAIN;
            else if (std::strcmp(arg, "--harbour") == 0)
                app.initial_mode = MODE_HARBOUR;
            else if (std::strcmp(arg, "--king-dice") == 0)
                app.initial_mode = MODE_PALACE;
            else if (std::strcmp(arg, "--dice") == 0)
            {
                app.initial_mode = MODE_PALACE;
                const char *name = i + 1 < argc ? argv[++i] : "";
                app.palace.solo = palace_level_named(name);
                if (!app.palace.solo)
                    std::fprintf(stderr, "--dice '%s' no existe: booze, chips, cigar, domino, eightball, horse, memory, rabbit o roulette. "
                                         "Se abre el tablero.\n", name);
            }
            else if (std::strcmp(arg, "--shop") == 0)
                app.initial_mode = MODE_SHOP;
            else if (std::strcmp(arg, "--blimp-taurus") == 0)
            {
                app.initial_mode = MODE_BLIMP;
                app.blimp_debug_hp = 0.90f;
            }
            else if (std::strcmp(arg, "--blimp-moon") == 0)
            {
                app.initial_mode = MODE_BLIMP;
                app.blimp_debug_hp = 0.30f;
            }
            else if (std::strcmp(arg, "--map") == 0 || std::strcmp(arg, "--worldmap") == 0)
                app.initial_mode = MODE_WORLDMAP;
            else if (std::strcmp(arg, "--map2") == 0)
            {
                app.initial_mode = MODE_WORLDMAP;
                app.initial_world = 2;
            }
            else if (std::strcmp(arg, "--map3") == 0)
            {
                app.initial_mode = MODE_WORLDMAP;
                app.initial_world = 3;
            }
            else if (std::strcmp(arg, "--map4") == 0)
            {
                app.initial_mode = MODE_WORLDMAP;
                app.initial_world = 4;
            }
            else if (std::strcmp(arg, "--tutorial") == 0)
                app.initial_mode = MODE_TUTORIAL;
            else if (std::strcmp(arg, "--house") == 0)
                app.initial_mode = MODE_HOUSE;
        }
    }
}
