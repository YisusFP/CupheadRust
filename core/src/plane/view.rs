//! Lo que hace falta para dibujar el avion en un nivel sobre `plane::fight` (Wally; los demas pueden adoptarlo).
//!
//! `PlaneView` es `#[repr(C)]`, `Copy` y sin punteros. Se dibuja con `shared/render_plane.h`.
use super::anim_plane_gen::TABLE;
use super::fight::PlaneRig;
use super::projectiles::{MAX_BEX, MAX_BOMBS, MAX_BOOMS, MAX_EX};
use super::super_bomb::SuperPhase;

/// Tipos de [`PlaneShot`].
pub const SHOT_EX: u8 = 1;
pub const SHOT_BOMB: u8 = 2;
pub const SHOT_BOOM: u8 = 3;
pub const SHOT_BOMB_EX: u8 = 4;
pub const MAX_PLANE_SHOTS: usize = MAX_EX + MAX_BOMBS + MAX_BOOMS + MAX_BEX;

/// Bits de `PlaneView::flags`.
pub const SHRUNK: u8 = 1;
pub const INVULNERABLE: u8 = 2;
pub const DEAD: u8 = 4;
pub const FIRING: u8 = 8;
pub const HIDDEN: u8 = 16;

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct PlaneShot {
    pub x: f32,
    pub y: f32,
    /// Segundos desde que salio.
    pub t: f32,
    /// Grados, contra reloj.
    pub rot: f32,
    /// `SHOT_*`; 0 = libre. Cada proyectil conserva su lugar mientras vive.
    pub kind: u8,
    pub _pad: [u8; 3],
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct PlaneView {
    pub x: f32,
    pub y: f32,
    pub rot: f32,
    pub scale: f32,
    /// Reloj del clip `anim` y de la muerte.
    pub anim_t: f32,
    pub dead_t: f32,
    pub super_x: f32,
    pub super_y: f32,
    pub super_t: f32,
    pub super_boom: f32,
    /// Bit `i`: `bullets[i]` es el peashot encogido; los otros dos son los bits de su variante (0 A, 1 B, 2 C).
    pub pea_shrunk: u32,
    pub pea_var_lo: u32,
    pub pea_var_hi: u32,
    /// Sonidos del jugador de este cuadro (`PSFX_*`).
    pub psfx: u32,
    pub anim: u8,
    pub flags: u8,
    /// 0 sin super, 1 entrada, 2 cuenta atras, 3 explosion.
    pub super_phase: u8,
    /// `MoveDirection`.
    pub dir_x: i8,
    pub dir_y: i8,
    pub _pad: [u8; 3],
    pub shots: [PlaneShot; MAX_PLANE_SHOTS],
}

const _: () = assert!(core::mem::size_of::<PlaneView>() == 64 + 20 * MAX_PLANE_SHOTS);

impl PlaneView {
    /// `hidden`: antes de que el avion entre en las tarjetas del principio.
    pub fn of(rig: &PlaneRig, hidden: bool) -> Self {
        let p = &rig.plane;
        let super_phase = match p.sup.phase {
            SuperPhase::Off => 0,
            SuperPhase::Intro => 1,
            SuperPhase::Countdown => 2,
            SuperPhase::Explode => 3,
        };
        let hidden = hidden || (p.paused && super_phase == 3);
        let flag = |on: bool, bit: u8| if on { bit } else { 0 };
        let mut v = PlaneView {
            x: p.motor.x,
            y: p.motor.y,
            rot: p.rotation,
            scale: p.sup.player_scale,
            anim_t: p.anim.clip_time(&TABLE),
            dead_t: p.dead_anim,
            super_x: p.sup.x,
            super_y: p.sup.y,
            super_t: p.sup.clip_t,
            super_boom: p.sup.boom_scale,
            psfx: rig.psfx,
            anim: p.anim.state,
            flags: flag(p.shrunk(), SHRUNK)
                | flag(p.invulnerable(), INVULNERABLE)
                | flag(p.dead(), DEAD)
                | flag(p.weapons.fire_loop, FIRING)
                | flag(hidden, HIDDEN),
            super_phase,
            dir_x: p.motor.dir_x,
            dir_y: p.motor.dir_y,
            ..PlaneView::default()
        };
        v.fill_shots(rig);
        v
    }

    fn fill_shots(&mut self, rig: &PlaneRig) {
        let a = &rig.arsenal;
        for (i, m) in a.pea.iter().enumerate().take(32) {
            self.pea_shrunk |= u32::from(m.shrunk) << i;
            self.pea_var_lo |= u32::from(m.variant & 1) << i;
            self.pea_var_hi |= u32::from((m.variant >> 1) & 1) << i;
        }
        let shot = |on: bool, kind: u8, x: f32, y: f32, t: f32, rot: f32| {
            if on { PlaneShot { x, y, t, rot, kind, _pad: [0; 3] } } else { PlaneShot::default() }
        };
        let all = (a.ex.iter().map(|e| shot(e.active, SHOT_EX, e.x, e.y, e.life, 0.0)))
            .chain(a.bombs.iter().map(|b| shot(b.active, SHOT_BOMB, b.x, b.y, b.life, 0.0)))
            .chain(a.booms.iter().map(|b| shot(b.active, SHOT_BOOM, b.x, b.y, b.t, 0.0)))
            .chain(a.bex.iter().map(|b| shot(b.active, SHOT_BOMB_EX, b.x, b.y, b.t, b.rotation)));
        for (slot, s) in self.shots.iter_mut().zip(all) {
            *slot = s;
        }
    }
}
