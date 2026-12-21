//! Cajas de golpe del jefe de un nivel de datos (`LevelSpec::hit`), evaluadas donde esta el jefe y en el reloj local
//! de la fase. En la pausa de transicion el reloj vale 0: las cajas son las de la fase nueva, en su primera pose.
//!
//! Un jefe simple no declara cajas: su cuerpo (`BossSpec::half_w`, `half_h`) recibe las balas. Agregar solo cajas
//! `Hazard` conserva ese cuerpo; en cuanto la tabla tiene alguna `Hurt`, en la fase que sea, mandan las de la tabla (y
//! una fase sin `Hurt` activa no recibe balas).
use super::super::common::circle_box;
use super::super::hitbox::HitPose;
use super::state::CustomState;

impl CustomState {
    /// Las cajas del nivel tal como estan en este cuadro (sin el cuerpo simple).
    pub fn hit_pose(&self) -> HitPose<'static> {
        let (x, y) = self.boss_pos();
        self.spec().hit.at(x, y, self.life.phase, self.phase_t).with_open(self.open_mask())
    }

    /// El cuerpo de `BossSpec` es el que recibe las balas: ninguna caja de la tabla es `Hurt`.
    pub fn uses_simple_body(&self) -> bool {
        !self.spec().hit.boxes().iter().any(|b| b.role.is_hurt())
    }

    /// Una bala del jugador (circulo) toca al jefe.
    pub(super) fn bullet_touches(&self, x: f32, y: f32, r: f32) -> bool {
        if !self.active() {
            return false;
        }
        if self.uses_simple_body() {
            let (b, (bx, by)) = (&self.spec().boss, self.boss_pos());
            return circle_box(x, y, r, bx, by, b.half_w, b.half_h);
        }
        self.hit_pose().circle_hits_hurtbox(x, y, r)
    }

    /// El jugador (centro y semiejes) toca una caja `Hazard` del jefe; caido ya no lastima.
    pub(super) fn contact_touches(&self, px: f32, py: f32, hw: f32, hh: f32) -> bool {
        self.active() && self.hit_pose().box_hits_hazard(px, py, hw, hh)
    }
}
