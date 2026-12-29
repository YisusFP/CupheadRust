#include "equip_menu.h"
#include "equip_menu_data.h"
#include "ffi_core.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>

// Logica de MapEquipUICard (HandleInputFront / HandleInputBackSelect), MapEquipUICardFront.ChangeSelection y
// MapEquipUICardBackSelect.Accept / Unequip. Solo Shot-A y Shot-B escriben algo; Super, Charm y List se navegan.

namespace
{
constexpr float ROTATE_TIME = 0.15f; // MapEquipUICard.rotate_cr(start, end, 0.15f)
constexpr float CARD_OUT_Y = -720.0f; // SetSinglePlayerOut

// EaseUtils.EaseType.easeOutBack (ROTATION_EASE)
float ease_out_back(float start, float end, float t)
{
    const float s = 1.70158f;
    const float u = t - 1.0f;
    return (end - start) * (u * u * ((s + 1.0f) * u + s) + 1.0f) + start;
}

void play(AudioEngine &audio, const SoundClip &clip, float vol)
{
    if (clip.data)
        audio_play_sfx_unlocked(&audio, &clip, vol);
}

void start_rotation(EquipMenuState &st, float to)
{
    st.rotating = true;
    st.rot_from = st.rot;
    st.rot_to = to;
    st.rot_t = 0.0f;
}

// MapEquipUICardBackSelect.Setup: el cursor arranca en lo equipado en ese slot (o en el primero).
uint8_t equipped_index(const EquipMenuState &st, uint8_t slot)
{
    if (slot == EQUIP_SLOT_SHOT_A || slot == EQUIP_SLOT_SHOT_B)
    {
        const uint8_t w = (slot == EQUIP_SLOT_SHOT_A) ? st.shot_a : st.shot_b;
        for (uint8_t i = 0; i < EQUIP_WEAPON_COUNT; ++i)
            if (EQUIP_WEAPON_IDS[i] == w)
                return i;
    }
    else if (slot == EQUIP_SLOT_SUPER)
    {
        for (uint8_t i = 0; i < EQUIP_SUPER_COUNT; ++i)
            if (EQUIP_SUPER_IDS[i] == st.super_art)
                return i;
    }
    else if (slot == EQUIP_SLOT_CHARM)
    {
        for (uint8_t i = 0; i < EQUIP_CHARM_COUNT; ++i)
            if (EQUIP_CHARM_IDS[i] == st.charm)
                return i;
    }
    return 0;
}

bool item_owned(const EquipMenuState &st, uint8_t slot, uint8_t idx)
{
    if (slot == EQUIP_SLOT_SHOT_A || slot == EQUIP_SLOT_SHOT_B)
        return idx < EQUIP_WEAPON_COUNT && (st.owned_weapons & (1u << EQUIP_WEAPON_IDS[idx])) != 0;
    if (slot == EQUIP_SLOT_SUPER)
        return idx < EQUIP_SUPER_COUNT && (st.unlocked_supers & (1u << idx)) != 0;
    if (slot == EQUIP_SLOT_CHARM)
        return idx < EQUIP_CHARM_COUNT && (st.owned_charms & (1u << idx)) != 0;
    return false;
}

// MapEquipUICardBackSelectIcon.GetIndexOfNeighbor con los vecinos del prefab (la rejilla da la vuelta).
uint8_t neighbor(uint8_t slot, uint8_t index, int dx, int dy)
{
    if (slot == EQUIP_SLOT_SUPER)
    {
        // SuperIcons: fila de 3
        if (dx != 0)
            return (uint8_t)((index + 3 + dx) % 3);
        return index;
    }
    // Icons 2,3,4 / 6,7,8 (normalIcons): 3 columnas x 2 filas
    const int col = index % 3, row = index / 3;
    if (dx != 0)
        return (uint8_t)(row * 3 + (col + 3 + dx) % 3);
    if (dy != 0)
        return (uint8_t)(((row + 1) % 2) * 3 + col);
    return index;
}

void close_card(EquipMenuState &st, AudioEngine &audio, const EquipMenuAssets &assets, float vol)
{
    st.closing = true;
    st.roll_target = 0.0f; // SetSinglePlayerOut
    play(audio, assets.sfx_down, vol); // menu_carddown
}
} // namespace

void equip_menu_open(EquipMenuState &st, uint8_t shot_a, uint8_t shot_b,
                     uint8_t super_art, uint8_t charm,
                     uint8_t owned_weapons, uint8_t owned_charms, uint8_t unlocked_supers)
{
    st = {};
    st.open = true;
    st.pos_y = CARD_OUT_Y;
    st.roll = 0.0f;
    st.roll_target = (float)(std::rand() % 801 - 400) / 100.0f; // Random.Range(-4f, 4f)
    st.owned_weapons = (uint8_t)(owned_weapons | 1u);
    st.owned_charms = owned_charms;
    st.unlocked_supers = unlocked_supers;
    st.shot_a = (shot_a <= WEAPON_BOOMERANG && (st.owned_weapons & (1u << shot_a))) ? shot_a : WEAPON_PEASHOT;
    st.shot_b = (shot_b <= WEAPON_BOOMERANG && shot_b != st.shot_a && (st.owned_weapons & (1u << shot_b))) ? shot_b : WEAPON_NONE;
    st.super_art = (super_art == SUPER_BEAM && (unlocked_supers & 1u)) ? SUPER_BEAM : SUPER_NONE;
    st.charm = CHARM_NONE;
    for (int i = 0; i < EQUIP_CHARM_COUNT; ++i)
        if (EQUIP_CHARM_IDS[i] == charm && (owned_charms & (1u << i)))
            st.charm = charm;
}

EquipAction equip_menu_update(EquipMenuState &st, const MenuInput &in, float dt, AudioEngine &audio,
                              const EquipMenuAssets &assets, float vol)
{
    if (!st.open)
        return EQUIP_ACT_NONE;
    const bool first = (st.anim_t == 0.0f);
    if (first)
        play(audio, assets.sfx_up, vol); // menu_cardup (AbstractEquipUI.OnPause)
    st.anim_t += dt;
    st.locked_t = std::max(0.0f, st.locked_t - dt);
    st.select_t = std::max(0.0f, st.select_t - dt);

    // MapEquipUICard.LateUpdate: Lerp(posicion, objetivo, dt * 10) y roll con dt * 8
    const float target_y = st.closing ? CARD_OUT_Y : 0.0f;
    st.pos_y += (target_y - st.pos_y) * std::min(1.0f, dt * 10.0f);
    st.roll += (st.roll_target - st.roll) * std::min(1.0f, dt * 8.0f);
    if (st.closing && st.pos_y < CARD_OUT_Y + 20.0f)
    {
        st.open = false;
        return EQUIP_ACT_CLOSED;
    }

    if (st.rotating)
    {
        st.rot_t += dt;
        if (st.rot_t >= ROTATE_TIME)
        {
            st.rot = st.rot_to;
            st.rotating = false;
        }
        else
        {
            st.rot = ease_out_back(st.rot_from, st.rot_to, st.rot_t / ROTATE_TIME);
        }
    }

    // CanRotate llega en OnPauseComplete (la tarjeta ya subio); sin entrada mientras gira o baja.
    if (st.closing || st.rotating || st.pos_y < -60.0f)
        return EQUIP_ACT_NONE;

    EquipAction act = EQUIP_ACT_NONE;
    if (st.rot < 90.0f)
    {
        // HandleInputFront
        if (in.back)
        {
            close_card(st, audio, assets, vol);
        }
        else if (in.left || in.right)
        {
            const int dir = in.right ? 1 : -1;
            const int next = std::max(0, std::min((int)EQUIP_SLOT_LIST, (int)st.front_index + dir));
            if (next != st.front_index)
                play(audio, assets.sfx_move, vol); // menu_equipment_move
            st.front_index = (uint8_t)next;
        }
        else if (in.confirm)
        {
            if (st.front_index == EQUIP_SLOT_LIST)
            {
                st.back_slot = EQUIP_SLOT_LIST;
                st.back_index = 0;
                play(audio, assets.sfx_select, vol);
                start_rotation(st, 180.0f);
            }
            else
            {
                st.back_slot = st.front_index;
                st.back_index = equipped_index(st, st.back_slot);
                play(audio, assets.sfx_select, vol);
                start_rotation(st, 180.0f); // RotateToBackSelect
            }
        }
        else if (in.delete_pressed)
        {
            if (st.front_index == EQUIP_SLOT_SHOT_B && st.shot_b != WEAPON_NONE)
            {
                st.shot_b = WEAPON_NONE;
                act = EQUIP_ACT_WEAPONS_CHANGED;
                play(audio, assets.sfx_select, vol);
            }
            else if (st.front_index == EQUIP_SLOT_SUPER && st.super_art != SUPER_NONE)
            {
                st.super_art = SUPER_NONE;
                act = EQUIP_ACT_WEAPONS_CHANGED;
                play(audio, assets.sfx_select, vol);
            }
            else if (st.front_index == EQUIP_SLOT_CHARM && st.charm != CHARM_NONE)
            {
                st.charm = CHARM_NONE;
                act = EQUIP_ACT_WEAPONS_CHANGED;
                play(audio, assets.sfx_select, vol);
            }
            else
            {
                play(audio, assets.sfx_locked, vol);
                st.locked_t = 0.25f;
            }
        }
        return act;
    }

    // HandleInputBackSelect
    if (st.back_slot == EQUIP_SLOT_LIST)
    {
        if (in.back || in.confirm)
        {
            play(audio, assets.sfx_back, vol);
            start_rotation(st, 0.0f); // RotateToFront
        }
        return act;
    }
    if (in.back)
    {
        play(audio, assets.sfx_back, vol);
        start_rotation(st, 0.0f); // RotateToFront
    }
    else if (in.left || in.right || in.up || in.down)
    {
        const int dx = in.right ? 1 : in.left ? -1 : 0;
        const int dy = (dx != 0) ? 0 : (in.up ? 1 : -1);
        const uint8_t next = neighbor(st.back_slot, st.back_index, dx, dy);
        if (next != st.back_index)
            play(audio, assets.sfx_move, vol);
        st.back_index = next;
    }
    else if (in.confirm)
    {
        // Las Super Art II y III se ganan, pero el core solo tiene la I (game_set_super): equiparlas dejaria sin super.
        const bool unfinished = st.back_slot == EQUIP_SLOT_SUPER && EQUIP_SUPER_IDS[st.back_index] > SUPER_BEAM;
        if (!item_owned(st, st.back_slot, st.back_index) || unfinished)
        {
            play(audio, assets.sfx_locked, vol);
            st.locked_t = 0.25f;
        }
        else if (st.back_slot == EQUIP_SLOT_SHOT_A)
        {
            const uint8_t w = EQUIP_WEAPON_IDS[st.back_index];
            if (st.shot_b == w)
                st.shot_b = st.shot_a;
            st.shot_a = w;
            st.select_t = 0.25f;
            act = EQUIP_ACT_WEAPONS_CHANGED;
            play(audio, assets.sfx_select, vol);
        }
        else if (st.back_slot == EQUIP_SLOT_SHOT_B)
        {
            const uint8_t w = EQUIP_WEAPON_IDS[st.back_index];
            if (st.shot_a == w && st.shot_b == WEAPON_NONE)
            {
                play(audio, assets.sfx_locked, vol);
                st.locked_t = 0.25f;
            }
            else
            {
                if (st.shot_a == w)
                    st.shot_a = st.shot_b;
                st.shot_b = w;
                st.select_t = 0.25f;
                act = EQUIP_ACT_WEAPONS_CHANGED;
                play(audio, assets.sfx_select, vol);
            }
        }
        else if (st.back_slot == EQUIP_SLOT_SUPER)
        {
            st.super_art = EQUIP_SUPER_IDS[st.back_index];
            st.select_t = 0.25f;
            act = EQUIP_ACT_WEAPONS_CHANGED;
            play(audio, assets.sfx_select, vol);
        }
        else if (st.back_slot == EQUIP_SLOT_CHARM)
        {
            st.charm = EQUIP_CHARM_IDS[st.back_index];
            st.select_t = 0.25f;
            act = EQUIP_ACT_WEAPONS_CHANGED;
            play(audio, assets.sfx_select, vol);
        }
        else
        {
            play(audio, assets.sfx_locked, vol);
            st.locked_t = 0.25f;
        }
    }
    else if (in.delete_pressed)
    {
        if (st.back_slot == EQUIP_SLOT_SHOT_B && st.shot_b != WEAPON_NONE)
        {
            st.shot_b = WEAPON_NONE;
            act = EQUIP_ACT_WEAPONS_CHANGED;
            play(audio, assets.sfx_select, vol);
        }
        else if (st.back_slot == EQUIP_SLOT_SUPER && st.super_art != SUPER_NONE)
        {
            st.super_art = SUPER_NONE;
            act = EQUIP_ACT_WEAPONS_CHANGED;
            play(audio, assets.sfx_select, vol);
        }
        else if (st.back_slot == EQUIP_SLOT_CHARM && st.charm != CHARM_NONE)
        {
            st.charm = CHARM_NONE;
            act = EQUIP_ACT_WEAPONS_CHANGED;
            play(audio, assets.sfx_select, vol);
        }
        else
        {
            play(audio, assets.sfx_locked, vol);
            st.locked_t = 0.25f;
        }
    }
    return act;
}

void equip_menu_load_assets(SDL_Renderer *r, EquipMenuAssets &assets)
{
    if (assets.loaded)
        return;
    for (int i = 0; i < EQUIP_ATLAS_PAGES && i < 4; ++i)
    {
        char path[64];
        std::snprintf(path, sizeof(path), "assets/equip_atlas_%d.png", i);
        assets.atlas[i] = load_sprite(r, path, SDL_BLENDMODE_BLEND);
    }
    bmf_load(r, assets.fonts, BMF_MEMPHIS_MEDIUM);
    bmf_load(r, assets.fonts, BMF_VOGUE_EXTRABOLD);
    assets.sfx_up = load_wav("assets/audio/sfx_menu_card_up.wav");
    assets.sfx_down = load_wav("assets/audio/sfx_menu_card_down.wav");
    assets.sfx_move = load_wav("assets/audio/sfx_menu_move.wav");
    assets.sfx_select = load_wav("assets/audio/sfx_menu_select.wav");
    assets.sfx_locked = load_wav("assets/audio/sfx_menu_locked.wav");
    assets.sfx_back = load_wav("assets/audio/sfx_menu_back.wav");
    assets.loaded = true;
}

void equip_menu_free_assets(EquipMenuAssets &assets)
{
    if (!assets.loaded)
        return;
    for (Sprite &s : assets.atlas)
        free_sprite(s);
    bmf_free_all(assets.fonts);
    if (assets.card_target)
        SDL_DestroyTexture(assets.card_target);
    free_wav(&assets.sfx_up);
    free_wav(&assets.sfx_down);
    free_wav(&assets.sfx_move);
    free_wav(&assets.sfx_select);
    free_wav(&assets.sfx_locked);
    free_wav(&assets.sfx_back);
    assets = {};
}
