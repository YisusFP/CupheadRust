// Argumentos de la linea de comandos: escena inicial (--tree, --devil, --map...) y modos de prueba.
#include "app.h"
#include <cstring>

void parse_args(App &app, int argc, char **argv)
{
    app.devil_greybox = argc > 1 && std::strcmp(argv[1], "--devil-greybox") == 0;
    app.greybox = app.devil_greybox;
    app.sandbox_map = argc > 1 && std::strcmp(argv[1], "--sandbox-map") == 0;
    app.initial_mode = app.sandbox_map ? MODE_SANDBOX_MAP : MODE_TITLE;
    if (argc > 1)
    {
        if (std::strcmp(argv[1], "--level") == 0)
            app.initial_mode = MODE_LEVEL;
        else if (std::strcmp(argv[1], "--devil") == 0)
            app.initial_mode = MODE_DEVIL;
        else if (std::strcmp(argv[1], "--slime") == 0)
            app.initial_mode = MODE_SLIME;
        else if (std::strcmp(argv[1], "--frogs") == 0)
            app.initial_mode = MODE_FROGS;
        else if (std::strcmp(argv[1], "--flower") == 0)
            app.initial_mode = MODE_FLOWER;
        else if (std::strcmp(argv[1], "--blimp") == 0)
            app.initial_mode = MODE_BLIMP;
        else if (std::strcmp(argv[1], "--forest") == 0)
            app.initial_mode = MODE_FOREST;
        else if (std::strcmp(argv[1], "--tree") == 0)
            app.initial_mode = MODE_TREE;
        else if (std::strcmp(argv[1], "--mausoleum") == 0)
            app.initial_mode = MODE_MAUSOLEUM;
        else if (std::strcmp(argv[1], "--shmup-tutorial") == 0)
            app.initial_mode = MODE_SHMUP_TUTORIAL;
        else if (std::strcmp(argv[1], "--dice-gate") == 0)
            app.initial_mode = MODE_DICE_GATE;
        else if (std::strcmp(argv[1], "--shop") == 0)
            app.initial_mode = MODE_SHOP;
        else if (std::strcmp(argv[1], "--blimp-taurus") == 0)
        {
            app.initial_mode = MODE_BLIMP;
            app.blimp_debug_hp = 0.90f;
        }
        else if (std::strcmp(argv[1], "--blimp-moon") == 0)
        {
            app.initial_mode = MODE_BLIMP;
            app.blimp_debug_hp = 0.30f;
        }
        else if (std::strcmp(argv[1], "--map") == 0 || std::strcmp(argv[1], "--worldmap") == 0)
            app.initial_mode = MODE_WORLDMAP;
        else if (std::strcmp(argv[1], "--tutorial") == 0)
            app.initial_mode = MODE_TUTORIAL;
        else if (std::strcmp(argv[1], "--house") == 0)
            app.initial_mode = MODE_HOUSE;
    }
}
