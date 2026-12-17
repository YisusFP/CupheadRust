//! Eventos de sonido de las armas no-Peashooter (claves de AudioManager de Level_Audio.prefab), un cuadro cada uno.
//! El Peashooter sigue con `GameState.sfx_flags` / `is_shooting`. Se limpian al empezar cada game_update.
use super::loadout::ws;
use crate::types::GameState;

pub const WSFX_BOUNCER: u32 = 1 << 0; // player_weapon_bouncer (BasicSoundOneShot en fireBasic)
pub const WSFX_BOOMERANG: u32 = 1 << 1; // player_weapon_boomerang
pub const WSFX_CHARGE_START: u32 = 1 << 2; // player_weapon_charge_start (StartCharging)
pub const WSFX_CHARGE_READY: u32 = 1 << 3; // player_weapon_charge_ready (timeCharged > timeStateThree)
pub const WSFX_CHARGE_SMALL: u32 = 1 << 4; // player_weapon_charge_fire_small
pub const WSFX_CHARGE_FULL: u32 = 1 << 5; // player_weapon_charge_full_fireball
pub const WSFX_CHARGE_IMPACT: u32 = 1 << 6; // player_weapon_charge_full_impact (Die del disparo cargado)
pub const WSFX_HOMING_START: u32 = 1 << 7; // player_weapon_homing_fire_start (BeginBasic)
pub const WSFX_HOMING_IMPACT: u32 = 1 << 8; // player_weapon_homing_impact (choque sin DamageReceiver)
pub const WSFX_SPREAD_EX: u32 = 1 << 9; // player_weapon_exploder_fire (WeaponSpread.fireEx)
pub const WSFX_BOUNCER_EX_EXPLODE: u32 = 1 << 10; // player_weapon_bouncer_ex_explosion
pub const WSFX_SHOOT_HIT: u32 = 1 << 11; // player_shoot_hit_cuphead (BasicProjectile contra un DamageReceiver)
pub const WSFX_MISS: u32 = 1 << 12; // player_weapon_peashot_miss (Die sin pegar)
pub const WSFX_EX_IMPACT: u32 = 1 << 13; // player_ex_impact_hit
/// Loops (BasicSoundLoop en BeginBasic / StopLoopSound en EndBasic): estado, no evento
pub const WSFX_LOOP_SPREAD: u32 = 1 << 16; // player_weapon_spread_loop
pub const WSFX_LOOP_HOMING: u32 = 1 << 17; // player_weapon_homing_loop

pub fn emit(state: &mut GameState, bits: u32) {
    ws(state).sfx |= bits;
}
