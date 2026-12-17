#pragma once
// Tablas del menu de equipamiento: orden de MapEquipUICardBackSelect (WEAPONS / SUPERS / CHARMS sin DLC),
// iconos de equip_atlas.h y textos en ingles de Resources/LocalizationAsset.asset.
#include <cstdint>
#include "equip_atlas.h"

const int EQUIP_WEAPON_COUNT = 6;
const int EQUIP_SUPER_COUNT = 3;
const int EQUIP_CHARM_COUNT = 6;

// MapEquipUICardBackSelect.WEAPONS[0..5] -> WEAPON_* de ffi_core.h
static const uint8_t EQUIP_WEAPON_IDS[EQUIP_WEAPON_COUNT] = {0, 1, 2, 3, 4, 5};
// SUPERS[0..2] -> SUPER_* (solo Super Art I desbloqueable en Isla 1)
static const uint8_t EQUIP_SUPER_IDS[EQUIP_SUPER_COUNT] = {1, 2, 3};
// CHARMS[0..5] -> CHARM_* de ffi_core.h
static const uint8_t EQUIP_CHARM_IDS[EQUIP_CHARM_COUNT] = {1, 3, 4, 5, 2, 7};

struct EquipItemText
{
    const char *name;    // *_name
    const char *subtext; // *_subtext
    const char *desc;    // *_description
};

// Indexado por WEAPON_* (0 Peashooter .. 5 Roundabout)
static const EquipItemText EQUIP_WEAPON_TEXT[EQUIP_WEAPON_COUNT] = {
    {"PEASHOOTER", "EX: Mega Blast", "Standard issue weapon. Long range\nwith average damage."},
    {"SPREAD", "EX: Eight Way", "Short range with great damage - if\nyou can keep close to your target."},
    {"CHASER", "EX: Chaos Orbit", "Long range with below-average\ndamage. No aiming required."},
    {"LOBBER", "EX: Kablooey", "Medium range and good damage with\na slower rate of fire."},
    {"CHARGE", "EX: Radial Barrage", "Hold attack to increase damage. No\nrapid fire, so precision is key."},
    {"ROUNDABOUT", "EX: Jumbo Rebound", "Great coverage with average damage.\nAim backward for maximum range."},
};
static const int EQUIP_WEAPON_ICON[EQUIP_WEAPON_COUNT] = {
    EQ_W_PEASHOT, EQ_W_SPREAD, EQ_W_HOMING, EQ_W_BOUNCER, EQ_W_CHARGE, EQ_W_BOOMERANG,
};
static const int EQUIP_WEAPON_ICON_GREY[EQUIP_WEAPON_COUNT] = {
    EQ_W_PEASHOT_GREY, EQ_W_SPREAD_GREY, EQ_W_HOMING_GREY, EQ_W_BOUNCER_GREY, EQ_W_CHARGE_GREY, EQ_W_BOOMERANG_GREY,
};

// SUPERS: beam, invincible, ghost
static const EquipItemText EQUIP_SUPER_TEXT[EQUIP_SUPER_COUNT] = {
    {"SUPER ART I", "Energy Beam", "A devastating attack spills from your\nhead. Horizontal only (ground or air)."},
    {"SUPER ART II", "Invincibility", "Cross the astral plane to become\ninvulnerable for a short time."},
    {"SUPER ART III", "Giant Ghost", "Maneuver your spirit and body\nsimultaneously for maximum damage."},
};
static const int EQUIP_SUPER_ICON[EQUIP_SUPER_COUNT] = {EQ_S_BEAM, EQ_S_INVINCIBLE, EQ_S_GHOST};

// CHARMS (sin chalice / curse / healer del DLC)
static const EquipItemText EQUIP_CHARM_TEXT[EQUIP_CHARM_COUNT] = {
    {"HEART", "Extra Hit Point", "Adds an additional hit point but\nlightly weakens your attack power."},
    {"COFFEE", "Autofill Meter", "Super meter continuously fills - in\naddition to what you earn."},
    {"SMOKE BOMB", "Invisible Dash", "You will not take damage during a\ndash. A great defense maneuver."},
    {"P. SUGAR", "Automatic Parry", "The first parry move is automatic -\nall you need to do is jump."},
    {"TWIN HEART", "Extra Hit Points", "Adds two additional hit points but\nweakens your attack power."},
    {"WHETSTONE", "Parry Attack", "Your first parry move doubles as a\ndamaging axe attack."},
};
static const int EQUIP_CHARM_ICON[EQUIP_CHARM_COUNT] = {EQ_C_HP1, EQ_C_COFFEE, EQ_C_SMOKE, EQ_C_PARRY, EQ_C_HP2, EQ_C_WHETSTONE};

// slotLocalesKey: ShotABackTitle, ShotBBackTitle, SuperBackTitle, CharmBackTitle
static const char *const EQUIP_SLOT_TITLE[4] = {"SHOT-A", "SHOT-B", "SUPER", "CHARM"};
static const char *const EQUIP_EMPTY_NAME = "EMPTY"; // level_weapon_none_name / level_super_none_name / charm_none_name

// --- Posiciones de Map_UI.prefab (unidades de UI, relativas al centro de la tarjeta, y hacia arriba) ---
constexpr float EQUIP_CARD_W = 595.0f;
constexpr float EQUIP_CARD_H = 668.0f;
const float EQUIP_PLAYERS_X = -0.119140625f; // EquipGUI/Players.anchoredPosition
const float EQUIP_PLAYERS_Y = 25.200195f;
// Front/Icons: HorizontalLayoutGroup spacing 99.1, MiddleCenter, en (0.2, -165); Icon 80x80
const float EQUIP_FRONT_ICON_X0 = 0.2f - 2.0f * 99.1f;
const float EQUIP_FRONT_ICON_DX = 99.1f;
const float EQUIP_FRONT_ICON_Y = -165.0f;
const float EQUIP_FRONT_ICON_SIZE = 80.0f;
const float EQUIP_FRONT_CURSOR_DX = -1.0f, EQUIP_FRONT_CURSOR_DY = -0.5f; // Front/Cursor/Image
const float EQUIP_FRONT_TEXT_Y = -276.0f;  // Front/Text (CupheadVogue-ExtraBold 34)
// Back_Select/Icons 2,3,4 / 6,7,8 (normalIcons): centro de cada Image (100x100)
static const float EQUIP_BACK6_POS[6][2] = {
    {-100.9f, 100.0f}, {-3.1f, 100.0f}, {97.7f, 100.0f}, {-101.7f, 7.0f}, {-1.7f, 7.0f}, {96.2f, 7.0f},
};
// Back_Select/SuperIcons 1..3
static const float EQUIP_BACK_SUPER_POS[3][2] = {{-101.6f, 100.0f}, {-0.9f, 100.0f}, {96.9f, 100.0f}};
const float EQUIP_BACK_ICON_SIZE = 100.0f;
const float EQUIP_BACK_CURSOR_SCALE = 1.125f; // Back_Select/Cursor/Image (100x100, escala 1.125)
// Back_Select/Selection/Image (equip_E 94x97 a escala 0.58285): desplazado del centro del icono
const float EQUIP_E_DX = 20.9f, EQUIP_E_DY = 29.6f, EQUIP_E_W = 94.0f * 0.58285236f, EQUIP_E_H = 97.0f * 0.58285236f;
const float EQUIP_BACK_HEADER_Y = 239.0f; // Header: CupheadMemphis-Medium 50
const float EQUIP_BACK_NOISE_Y = 250.0f;  // Noise_*: 595x162
const float EQUIP_BACK_TITLE_Y = -111.0f; // Text_Title: Vogue 37
const float EQUIP_BACK_EX_Y = -150.0f;    // Text_Ex: Vogue 28
const float EQUIP_BACK_DESC_Y = -211.0f;  // Text_Description: Memphis 24
