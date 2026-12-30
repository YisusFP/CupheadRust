//! Piezas comunes de los niveles de jefe: azar de Unity, formas de colision, parry y temporizadores.
//! Un nivel nuevo las reutiliza en vez de copiarlas (ranas ya las usa).
#![allow(unused_imports)] // los reexportes de la biblioteca (`Pool`, `BossLife`...) aun no los usa ningun jefe
use crate::types::*;
pub use super::anim::{AnimClip, AnimState};
pub use super::beam::{Beam, BeamAnchor, BeamPose, BeamSpec};
pub use super::boss::{BossLife, DamageOutcome};
pub use super::chain::Chain;
pub use super::hitbox::{HitKey, HitPose, HitRole, HitTable, Hitbox, Interp, PlacedBox, Shape, ShapeKind};
pub use super::minion::{Minion, MinionMove, MinionSpec};
pub use super::path::{Arc, Figure8, Orbit, Path, PathMode, Waypoints};
pub use super::pattern::PatternDeck;
pub use super::platform::MovingPlatform;
pub use super::proj::{Motion, Proj};
pub use super::rider::{Rider, leave_ground};
pub use super::script::Cue;

pub use super::rand::*;
pub use super::pool::{Pool, Slot};

/// Circulo contra caja (centro + semiejes).
pub fn circle_box(cx: f32, cy: f32, r: f32, bx: f32, by: f32, hw: f32, hh: f32) -> bool {
    let dx = ((cx - bx).abs() - hw).max(0.0);
    let dy = ((cy - by).abs() - hh).max(0.0);
    dx * dx + dy * dy <= r * r
}

/// Caja contra caja (centro + semiejes).
pub fn box_box(ax: f32, ay: f32, ahw: f32, ahh: f32, bx: f32, by: f32, bhw: f32, bhh: f32) -> bool {
    (ax - bx).abs() < ahw + bhw && (ay - by).abs() < ahh + bhh
}

/// Caja girada `ang` radianes (centro + semiejes locales) contra caja alineada (SAT).
pub fn obb_box(cx: f32, cy: f32, hw: f32, hh: f32, ang: f32, bx: f32, by: f32, bhw: f32, bhh: f32) -> bool {
    let (s, c) = (crate::math::sinf(ang), crate::math::cosf(ang));
    let (dx, dy) = (bx - cx, by - cy);
    // ejes de la caja girada
    let rx = (dx * c + dy * s).abs();
    let ry = (-dx * s + dy * c).abs();
    let ext_x = bhw * c.abs() + bhh * s.abs();
    let ext_y = bhw * s.abs() + bhh * c.abs();
    if rx > hw + ext_x || ry > hh + ext_y {
        return false;
    }
    // ejes del mundo
    let wx = hw * c.abs() + hh * s.abs();
    let wy = hw * s.abs() + hh * c.abs();
    dx.abs() <= wx + bhw && dy.abs() <= wy + bhh
}

/// Efectos de un parry exitoso en (cx, cy): salto, hit-stop, super meter y sonido (LevelPlayerParryController).
pub fn do_parry(state: &mut GameState, cx: f32, cy: f32) {
    state.sfx_flags |= SFX_PARRY;
    state.parry_timer = 0.0;
    state.parry_fx = 0;
    state.parry_ready = true;
    state.parries_count = state.parries_count.saturating_add(1);
    state.grounded = false;
    // OnParryComplete no toca jumpManager: un salto aun en Hold (parry forzado por P. Sugar) sigue fijando jumpPower
    // (Steam platforming_level_1_2 150445 f4133: dy 18.72 constante tras el parry).
    if crate::weapons::loadout::charm(state) == CHARM_PARRY_PLUS {
        crate::weapons::loadout::ws(state).hard_exit_parry = true;
    } else {
        state.jump_holding = false;
    }
    state.y_norm = PARRY_POWER;
    state.hitstop_timer = HITSTOP_TIME;
    if !crate::player::super_invincible(state) {
        state.super_meter = (state.super_meter + EX_COST).min(SUPER_METER_MAX); // CanGainSuperMeter
    }
    state.sfx_flags |= if state.super_meter >= SUPER_METER_MAX { SFX_PARRY_FULL } else { SFX_PARRY_POWER };
    let w = crate::weapons::loadout::ws(state);
    w.whetstone_used = true;
    w.animator.parry_success();
    if state.level_id == LEVEL_FLOWER {
        super::flower::forget_ignored_platform(state);
    }
    crate::vfx::spawn_vfx(state, VFX_PARRY, 0, cx, cy, 0.0, 0.0, 0.0, 0.0, 1);
}

/// Whetstone (AbstractParryEffect.cs::hit_cr(hitEnemy = true)): rebote + hitstop de 0.13875s sin meter ni parries_count.
pub fn do_whetstone_parry(state: &mut GameState, cx: f32, cy: f32) {
    state.sfx_flags |= SFX_PARRY;
    state.parry_timer = 0.0;
    state.parry_fx = 0;
    state.parry_ready = true;
    state.grounded = false;
    if crate::weapons::loadout::charm(state) == CHARM_PARRY_PLUS {
        crate::weapons::loadout::ws(state).hard_exit_parry = true;
    }
    crate::weapons::loadout::ws(state).animator.parry_success();
    state.y_norm = PARRY_POWER;
    state.hitstop_timer = 0.13875;
    crate::vfx::spawn_vfx(state, VFX_PARRY, 0, cx, cy, 0.0, 0.0, 0.0, 0.0, 1);
}

/// `ParryOneQuarter`: igual que `do_parry`, pero solo otorga un cuarto de carta y ajusta el sonido de barra llena.
pub fn do_quarter_parry(state: &mut GameState, cx: f32, cy: f32) {
    let before = state.super_meter;
    do_parry(state, cx, cy);
    state.super_meter = (before + EX_COST * 0.25).min(SUPER_METER_MAX);
    if state.super_meter < SUPER_METER_MAX {
        state.sfx_flags = state.sfx_flags & !SFX_PARRY_FULL | SFX_PARRY_POWER;
    }
}

/// El jugador puede intentar un parry ahora.
pub fn can_parry(state: &GameState) -> bool {
    !(state.hp <= 0 || state.level_won || state.hit_stun_timer > 0.0 || state.parry_timer <= 0.0)
}

pub const MAX_TIMERS: usize = 16;

/// Temporizadores de un solo disparo (reemplazan `yield return WaitForSeconds` de las corrutinas).
#[derive(Clone, Copy, Debug)]
pub struct Timers {
    pub left: [f32; MAX_TIMERS],
    pub kind: [u8; MAX_TIMERS],
    pub arg: [i16; MAX_TIMERS],
    pub used: [bool; MAX_TIMERS],
}

impl Timers {
    pub const fn new() -> Self {
        Timers { left: [0.0; MAX_TIMERS], kind: [0; MAX_TIMERS], arg: [0; MAX_TIMERS], used: [false; MAX_TIMERS] }
    }
    #[allow(dead_code)] // API comun para jefes futuros
    pub fn clear(&mut self) {
        self.used = [false; MAX_TIMERS];
    }
    /// Programa `kind` dentro de `delay` segundos.
    pub fn add(&mut self, kind: u8, delay: f32) {
        self.add_arg(kind, delay, 0);
    }
    pub fn add_arg(&mut self, kind: u8, delay: f32, arg: i16) {
        for i in 0..MAX_TIMERS {
            if !self.used[i] {
                self.used[i] = true;
                self.left[i] = delay;
                self.kind[i] = kind;
                self.arg[i] = arg;
                return;
            }
        }
    }
    #[allow(dead_code)] // API comun para jefes futuros
    pub fn pending(&self, kind: u8) -> bool {
        (0..MAX_TIMERS).any(|i| self.used[i] && self.kind[i] == kind)
    }
    pub fn cancel(&mut self, kind: u8) {
        for i in 0..MAX_TIMERS {
            if self.kind[i] == kind {
                self.used[i] = false;
            }
        }
    }
    /// Descuenta `dt` y devuelve el siguiente vencido (llamar en bucle hasta None).
    pub fn pop(&mut self, dt: f32) -> Option<(u8, i16)> {
        for i in 0..MAX_TIMERS {
            if self.used[i] {
                self.left[i] -= dt;
            }
        }
        self.pop_due()
    }
    pub fn pop_due(&mut self) -> Option<(u8, i16)> {
        for i in 0..MAX_TIMERS {
            if self.used[i] && self.left[i] <= 0.0 {
                self.used[i] = false;
                return Some((self.kind[i], self.arg[i]));
            }
        }
        None
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn timers_fire_in_order_and_cancel() {
        let mut t = Timers::new();
        t.add(1, 0.5);
        t.add_arg(2, 0.2, 7);
        assert!(t.pop(0.1).is_none());
        assert_eq!(t.pop(0.15), Some((2, 7)));
        t.cancel(1);
        assert!(t.pop(1.0).is_none());
    }

    #[test]
    fn obb_matches_aabb_when_unrotated_and_rotates() {
        assert!(obb_box(0.0, 0.0, 10.0, 2.0, 0.0, 9.0, 0.0, 1.0, 1.0));
        assert!(!obb_box(0.0, 0.0, 10.0, 2.0, 0.0, 0.0, 5.0, 1.0, 1.0));
        // girada 90 grados: ahora es alta, no ancha
        assert!(obb_box(0.0, 0.0, 10.0, 2.0, core::f32::consts::FRAC_PI_2, 0.0, 9.0, 1.0, 1.0));
        assert!(!obb_box(0.0, 0.0, 10.0, 2.0, core::f32::consts::FRAC_PI_2, 9.0, 0.0, 1.0, 1.0));
    }
}
