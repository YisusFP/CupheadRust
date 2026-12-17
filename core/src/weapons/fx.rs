//! Efectos visuales de las armas no-Peashooter (muzzle flash, impacto, muerte por distancia, explosion del EX).
//! Solo dibujo: no cambian la simulacion. Duraciones = largo de los clips originales (ver tools/pack_weapons_atlas.py).
use super::loadout::ws;
use crate::types::GameState;

pub const FX_MUZZLE_SPREAD: u8 = 20; // Player_Weapon_Spread_Muzzle: anim_weapon_spread_basic_flash_a
pub const FX_MUZZLE_HOMING: u8 = 21;
pub const FX_MUZZLE_BOUNCER: u8 = 22;
pub const FX_MUZZLE_CHARGE: u8 = 23;
pub const FX_MUZZLE_BOOMERANG: u8 = 24;
pub const FX_SPREAD_HIT: u8 = 25; // Small_Hit_A
pub const FX_SPREAD_HIT_LARGE: u8 = 26; // Large_Hit_A
pub const FX_SPREAD_DIST: u8 = 27; // Small_Distance_A
pub const FX_SPREAD_DIST_LARGE: u8 = 28; // Large_Distance_A
pub const FX_SPREAD_EX_DIE: u8 = 29; // anim_weapon_level_spread_ex_die
pub const FX_CHARGE_DIE: u8 = 30; // DeathSmall
pub const FX_CHARGE_DIE_FULL: u8 = 31; // DeathFull
pub const FX_HOMING_DIE: u8 = 32; // anim_homing_basic_die
pub const FX_HOMING_EX_DIE: u8 = 33; // anim_homing_ex_die
pub const FX_BOUNCER_DIE: u8 = 34; // anim_bouncer_basic_death
pub const FX_BOUNCER_EX_EXPLODE: u8 = 35; // Player_Weapon_Bouncer_Ex_Explosion (WeaponArcProjectileExplosion)
pub const FX_BOOMERANG_DIE: u8 = 36; // anim_boomerang_basic_die
const FIRST: u8 = FX_MUZZLE_SPREAD;
const DURATION: [f32; 17] =
    [0.2, 0.375, 0.45, 0.2, 0.2, 0.25, 0.25, 0.458, 0.458, 0.292, 0.292, 0.583, 0.333, 0.375, 0.417, 0.792, 0.292];
pub const MAX_FX: usize = 24;

#[derive(Clone, Copy, Default)]
pub struct WeaponFx {
    pub kind: u8, // 0 = libre
    pub spark: u8, // attachment and layer, stored in existing padding
    pub x: f32,
    pub y: f32,
    pub rot: f32,
    pub t: f32,
}

pub fn push(state: &mut GameState, kind: u8, x: f32, y: f32, rot: f32) {
    let w = ws(state);
    // si no hay espacio se reemplaza el mas viejo
    let i =
        w.fx.iter()
            .position(|f| f.kind == 0)
            .unwrap_or_else(|| (0..MAX_FX).max_by(|&a, &b| w.fx[a].t.total_cmp(&w.fx[b].t)).unwrap_or(0));
    let spark = if (FX_MUZZLE_SPREAD..=FX_MUZZLE_BOOMERANG).contains(&kind) {
        spark_flags(w)
    } else { 0 };
    w.fx[i] = WeaponFx { kind, spark, x, y, rot, t: 0.0 };
}

pub fn step(state: &mut GameState, dt: f32) {
    for f in ws(state).fx.iter_mut().filter(|f| f.kind != 0) {
        f.t += dt;
        let dur = DURATION.get((f.kind - FIRST) as usize).copied().unwrap_or(0.0);
        if f.t >= dur {
            f.kind = 0;
        }
    }
}

/// Muzzle flash del arma que dispara (WEAPON_*)
pub fn muzzle_kind(weapon: u8) -> u8 {
    match weapon {
        1 => FX_MUZZLE_SPREAD,
        2 => FX_MUZZLE_HOMING,
        3 => FX_MUZZLE_BOUNCER,
        4 => FX_MUZZLE_CHARGE,
        5 => FX_MUZZLE_BOOMERANG,
        _ => 0,
    }
}


const FOLLOW: u8 = 1;
pub const LEFT: u8 = 2;
pub const FRONT: u8 = 4;
pub const NEW: u8 = 8;
const _: () = assert!(core::mem::size_of::<WeaponFx>() == 20);

pub fn spark_flags(w: &super::loadout::WeaponsState) -> u8 {
    let mut flags = if w.prev_facing < 0 { LEFT } else { 0 };
    if w.prev_grounded && (w.prev_aim_y == 0 || (w.prev_aim_y > 0 && w.prev_aim_x != 0)) {
        flags |= FOLLOW;
    }
    if w.prev_aim_y < 0 && w.prev_aim_x == 0 && !w.prev_ducking {
        flags |= FRONT;
    }
    flags
}

// Apply the movement of the current simulation tick, including the spawn tick.
// Detach permanently on takeoff or a turn, without mirroring old world positions.
pub fn follow_sparks(state: &mut GameState, from: (f32, f32)) {
    let (dx, dy) = (state.x-from.0, state.y-from.1);
    let grounded = state.grounded;
    let left = state.facing < 0;
    let follow = |flags: &mut u8, x: &mut f32, y: &mut f32| {
        if *flags & FOLLOW == 0 {return;}
        if grounded { *x += dx; *y += dy; }
        if !grounded || left != (*flags & LEFT != 0) { *flags &= !FOLLOW; }
    };
    for f in &mut ws(state).fx {
        if (FX_MUZZLE_SPREAD..=FX_MUZZLE_BOOMERANG).contains(&f.kind) {
            follow(&mut f.spark, &mut f.x, &mut f.y);
        }
    }
    for v in &mut state.vfx {
        if v.active && v.kind == crate::types::VFX_PEASHOT_MUZZLE {
            follow(&mut v.variant, &mut v.x, &mut v.y);
        }
    }
}
