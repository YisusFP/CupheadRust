#pragma once
#include <SDL.h>
#include "audio.h"
#include "equip_menu.h"
#include "ffi_core.h"
#include "title_menu.h"
#include "worldmap.h"

struct ShopSceneState
{
    ShopState shop;
    float anim_t;
    float feedback_t;
    bool feedback_ok;
    bool exit_requested;
};

void shop_scene_open(ShopSceneState &sc, uint16_t coins, uint8_t owned_weapons, uint8_t owned_charms);
// Devuelve true si se completo una compra este cuadro (actualizar perfil).
bool shop_scene_update(ShopSceneState &sc, const MenuInput &in, float dt, AudioEngine &audio,
                       const EquipMenuAssets &eq_assets, float sfx_vol);
void shop_scene_render(SDL_Renderer *r, const ShopSceneState &sc, const EquipMenuAssets &eq_assets,
                       const WorldMapAssets &map_assets);
