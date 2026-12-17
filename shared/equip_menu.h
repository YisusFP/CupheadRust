#pragma once
// Menu de equipamiento del mapa (MapEquipUI / MapEquipUICard de Map_UI.prefab).
// Solo la seleccion de armas (Shot-A / Shot-B) cambia algo; Super, Charm y List se muestran y se navegan.
#include <SDL.h>
#include "assets.h"
#include "audio.h"
#include "bitmap_font.h"
#include "menu_profile.h"
#include "title_menu.h" // MenuInput

// MapEquipUICard.Slot (y el indice del icono de la cara delantera)
enum EquipSlot : uint8_t
{
    EQUIP_SLOT_SHOT_A = 0,
    EQUIP_SLOT_SHOT_B = 1,
    EQUIP_SLOT_SUPER = 2,
    EQUIP_SLOT_CHARM = 3,
    EQUIP_SLOT_LIST = 4,
};

enum EquipAction : uint8_t
{
    EQUIP_ACT_NONE = 0,
    EQUIP_ACT_CLOSED,          // termino de bajar la tarjeta
    EQUIP_ACT_WEAPONS_CHANGED, // loadout cambiado (armas, super o charm -> guardar perfil)
};

struct EquipMenuState
{
    bool open;    // la tarjeta esta arriba o subiendo (bloquea mapa y pausa)
    bool closing; // bajando
    float pos_y;  // MapEquipUICard.position (Lerp 10/s hacia 0 o -720)
    float roll, roll_target; // SetRoll: Random.Range(-4, 4) al entrar
    float rot;    // rotacion Y del Container (0 frente, 180 reverso)
    float rot_from, rot_to, rot_t;
    bool rotating;
    uint8_t front_index; // MapEquipUICardFront.index (0..4)
    uint8_t back_slot;   // slot que muestra el reverso
    uint8_t back_index;  // MapEquipUICardBackSelect.index
    uint8_t shot_a;      // WEAPON_* (ffi_core.h)
    uint8_t shot_b;      // WEAPON_* o WEAPON_NONE
    uint8_t super_art;   // SUPER_* (ffi_core.h)
    uint8_t charm;       // CHARM_* (ffi_core.h)
    uint8_t owned_weapons;
    uint8_t owned_charms;
    uint8_t unlocked_supers;
    float anim_t;        // AbstractMapCardIcon: FRAME_DELAY 0.07
    float locked_t;      // MapEquipUICursor.OnLocked (sacudida corta)
    float select_t;      // MapEquipUICursor.SelectIcon
};

struct EquipMenuAssets
{
    bool loaded;
    Sprite atlas[4]; // equip_atlas_N.png (tools/pack_equip_atlas.py)
    BitmapFontBank fonts;
    SDL_Texture *card_target; // la tarjeta se arma aqui (595x668) y luego se voltea / inclina entera
    SoundClip sfx_up, sfx_down, sfx_move, sfx_select, sfx_locked, sfx_back;
};

void equip_menu_load_assets(SDL_Renderer *r, EquipMenuAssets &assets);
void equip_menu_free_assets(EquipMenuAssets &assets);

void equip_menu_open(EquipMenuState &st, uint8_t shot_a, uint8_t shot_b,
                     uint8_t super_art = 0, uint8_t charm = 0,
                     uint8_t owned_weapons = 1, uint8_t owned_charms = 0, uint8_t unlocked_supers = 0);
EquipAction equip_menu_update(EquipMenuState &st, const MenuInput &in, float dt, AudioEngine &audio,
                              const EquipMenuAssets &assets, float sfx_volume);
// Fondo oscuro + tarjeta. Va despues del mapa (fuera del film grain, como el canvas de UI).
void equip_menu_render(SDL_Renderer *r, const EquipMenuState &st, const EquipMenuAssets &assets, bool mugman,
                       const SlotProgress *progress = nullptr);
