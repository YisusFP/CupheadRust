//! Disparadores del jefe: la descarga de cada `TriggerSpec` y el vuelo de sus proyectiles.
use super::super::proj::{Motion, Proj, rotate, unit_to};
use super::spec::{EmitterKind, TriggerSpec};
use super::state::CustomState;
use super::{PROJ_TTL, RAIN_LANES};
use crate::math::wrap_degrees;

impl CustomState {
    fn shoot(&mut self, x: f32, y: f32, vx: f32, vy: f32, i: usize, t: &TriggerSpec) {
        let p = Proj {
            kind: if t.parryable { 2 } else { 1 },
            tag: i as u8,
            bounces: t.motion.bounces(),
            x,
            y,
            vx: vx * self.speed_scale,
            vy: vy * self.speed_scale,
            r: t.radius,
            ttl: PROJ_TTL,
            t: 0.0,
        };
        if self.projs.add(p).is_some() {
            self.fired += 1;
        }
    }

    /// Una descarga del jefe con el disparador `t` (el `i` de la tabla); (`px`, `py`) es el centro del jugador.
    pub(super) fn emit(&mut self, i: usize, t: &TriggerSpec, px: f32, py: f32) {
        self.shot_at[i] = self.phase_t;
        self.emit_from(i, t, self.boss_pos(), px, py);
    }

    /// La misma descarga desde (`bx`, `by`): el jefe o un esbirro con arma.
    pub(super) fn emit_from(&mut self, i: usize, t: &TriggerSpec, (bx, by): (f32, f32), px: f32, py: f32) {
        let a = &self.spec().arena;
        let (ox, oy) = (bx + t.spawn_dx, by + t.spawn_dy);
        match t.kind {
            EmitterKind::Aimed => {
                let (ux, uy) = unit_to(ox, oy, px, py);
                let (ux, uy) = rotate(ux, uy, t.angle);
                self.shoot(ox, oy, ux * t.speed, uy * t.speed, i, t);
            }
            EmitterKind::Fan => {
                let (bx, by) = if t.aim { unit_to(ox, oy, px, py) } else { (1.0, 0.0) };
                let (bx, by) = rotate(bx, by, t.angle);
                let n = t.count.max(1) as usize;
                for k in 0..n {
                    let off = if n == 1 { 0.0 } else { -t.spread * 0.5 + t.spread * k as f32 / (n - 1) as f32 };
                    let (ux, uy) = rotate(bx, by, off);
                    self.shoot(ox, oy, ux * t.speed, uy * t.speed, i, t);
                }
            }
            EmitterKind::Spiral => {
                let n = t.count.max(1) as usize;
                let base = self.spiral[i];
                for k in 0..n {
                    let (ux, uy) = rotate(1.0, 0.0, base + 360.0 * k as f32 / n as f32);
                    self.shoot(ox, oy, ux * t.speed, uy * t.speed, i, t);
                }
                self.spiral[i] = wrap_degrees(base + t.spin);
            }
            EmitterKind::Rain => {
                let lane_w = (a.max_x - a.min_x) / RAIN_LANES as f32;
                for _ in 0..t.count.clamp(1, RAIN_LANES) {
                    let lane = self.deck.next(&mut self.rng);
                    let x = a.min_x + (lane as f32 + 0.5) * lane_w + t.spawn_dx;
                    self.shoot(x, a.ceiling_y + t.spawn_dy, 0.0, -t.speed, i, t);
                }
            }
        }
    }

    /// Dispara todo lo que ya toca en la linea de tiempo de la fase.
    pub(super) fn fire_due(&mut self, px: f32, py: f32) {
        for (i, t) in self.spec().active_triggers().iter().enumerate() {
            // tope por cuadro: un dt enorme no debe llenar el pool de golpe
            for _ in 0..4 {
                if !self.next_fire.take(i, self.phase_t, t.repeat_every) {
                    break;
                }
                self.emit(i, t, px, py);
            }
        }
    }

    /// (`px`, `py`) es el centro del jugador, para los que lo persiguen.
    pub(super) fn move_projectiles(&mut self, dt: f32, px: f32, py: f32) {
        let spec = self.spec();
        let a = &spec.arena;
        for p in self.projs.active_mut().iter_mut().filter(|p| p.kind != 0) {
            let motion = spec.active_triggers().get(p.tag as usize).map_or(Motion::Linear, |t| t.motion);
            p.step(&motion, (px, py), a.ground_y, dt);
            if p.ttl <= 0.0 || a.is_far_out(p.x, p.y) {
                p.kind = 0;
            }
        }
        self.projs.trim();
    }
}
