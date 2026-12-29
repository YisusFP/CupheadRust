#pragma once
#include "app.h"
#include "menu_profile.h"
#include "worldmap.h"

// MODE_MAUSOLEUM sirve para los tres mausoleos: MausoleumLevel.Awake elige por el mapa del que se viene (App::mausoleum_isle).
inline void init_mausoleum(App &app, uint32_t seed)
{
    const SlotProgress &p = current_progress(app);
    const uint8_t isle = app.mausoleum_isle;
    (isle == 3 ? game_init_mausoleum_3 : isle == 2 ? game_init_mausoleum_2 : game_init_mausoleum)(&app.state, seed);
    mausoleum_set_already_cleared(&app.state, profile_mausoleum_cleared(p, isle) ? 1 : 0);
    mausoleum_set_talk(&app.state, profile_mausoleums_won(p));
}

// MausoleumLevel.OnWin: true si el Super es nuevo.
inline bool record_mausoleum_win(const App &app, SaveSlot &slot, SlotProgress &progress)
{
    return app.mausoleum_isle == 1 ? record_mausoleum1_win(slot, progress)
                                   : record_later_mausoleum_win(slot, progress, app.mausoleum_isle);
}

inline uint8_t mausoleum_notif(uint8_t isle)
{
    return isle == 3 ? MAP_NOTIF_SUPER_III : isle == 2 ? MAP_NOTIF_SUPER_II : MAP_NOTIF_SUPER_I;
}
