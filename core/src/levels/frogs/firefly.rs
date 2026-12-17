// FrogsLevelTallFirefly.cs: vuela al destino, frena (easeOutSine) y luego persigue al jugador a saltos.
use super::consts::TallFireflies;
use super::props::mode_props;
use crate::math::{sinf, sqrtf};

const FALLOFF_DISTANCE: f32 = 200.0;
const HALF_PI: f32 = core::f32::consts::FRAC_PI_2;

#[derive(Clone, Copy, Debug, Default)]
pub struct Firefly {
    pub alive: bool,
    pub x: f32,
    pub y: f32,
    pub hp: f32,
    pub inv: f32,   // invencible (sin colision) los primeros invincibleDuration s
    pub dying: f32, // >0: reproduciendo la muerte
    pub phase: u8,  // 0 vuelo, 1 frenado, 2 espera, 3 salto hacia el jugador
    pub facing: i8, // -1 mira a la izquierda (scale 1), +1 derecha
    pub mode: u8,   // DIFF_*: TallFireflies del modo (igual en todos sus estados)
    pub t: f32,
    tx: f32,
    ty: f32,
    fx: f32,
    fy: f32,
    dx: f32,
    dy: f32,
}

fn len(x: f32, y: f32) -> f32 {
    sqrtf(x * x + y * y)
}

impl Firefly {
    pub fn spawn(x: f32, y: f32, tx: f32, ty: f32, mode: u8) -> Firefly {
        let l = len(tx - x, ty - y).max(0.0001);
        let p = &mode_props(mode).main.fireflies;
        Firefly {
            alive: true,
            x,
            y,
            hp: p.hp as f32,
            inv: p.invincible_duration,
            dying: 0.0,
            phase: 0,
            facing: if tx - x > 0.0 { 1 } else { -1 },
            mode,
            t: 0.0,
            tx,
            ty,
            fx: x,
            fy: y,
            dx: (tx - x) / l,
            dy: (ty - y) / l,
        }
    }

    /// SetMovementPose: Move_Down si el destino esta mas de lado que de alto y por debajo; si no, Move_Forward.
    /// En la espera (fase 2) el clip es Idle.
    pub fn moving_down(&self) -> bool {
        let (vx, vy) = if self.phase == 3 { (self.tx - self.fx, self.ty - self.fy) } else { (self.dx, self.dy) };
        self.phase != 2 && vx.abs() >= vy.abs() && vy < 0.0
    }

    pub fn collidable(&self) -> bool {
        self.alive && self.dying <= 0.0 && self.inv <= 0.0
    }

    pub fn kill(&mut self) {
        if self.alive && self.dying <= 0.0 {
            self.dying = 0.375; // clip tall_firefly_death
        }
    }

    pub fn damage(&mut self, d: f32) {
        if !self.collidable() {
            return;
        }
        self.hp -= d;
        if self.hp <= 0.0 {
            self.kill();
        }
    }

    pub fn step(&mut self, dt: f32, px: f32, py: f32) {
        if !self.alive {
            return;
        }
        if self.dying > 0.0 {
            self.dying -= dt;
            if self.dying <= 0.0 {
                self.alive = false;
            }
            return;
        }
        if self.inv > 0.0 {
            self.inv -= dt;
        }
        let p: &TallFireflies = &mode_props(self.mode).main.fireflies;
        let speed = p.speed;
        match self.phase {
            0 => {
                self.x += self.dx * speed * dt;
                self.y += self.dy * speed * dt;
                if len(self.tx - self.x, self.ty - self.y) <= FALLOFF_DISTANCE {
                    self.phase = 1;
                    self.t = 0.0;
                }
            }
            1 => {
                let total = (FALLOFF_DISTANCE * 2.0 / (speed / 60.0)) as i32 as f32 / 60.0;
                let v = (self.t / total).min(1.0);
                let s = speed * (1.0 - sinf(v * HALF_PI));
                self.x += self.dx * s * dt;
                self.y += self.dy * s * dt;
                self.t += dt;
                if self.t >= total {
                    self.phase = 2;
                    self.t = 0.0;
                }
            }
            2 => {
                self.t += dt;
                if self.t >= p.follow_delay {
                    let l = len(px - self.x, py - self.y).max(0.0001);
                    self.fx = self.x;
                    self.fy = self.y;
                    self.tx = self.x + (px - self.x) / l * p.follow_distance;
                    self.ty = self.y + (py - self.y) / l * p.follow_distance;
                    self.facing = if px - self.x > 0.0 { 1 } else { -1 };
                    self.phase = 3;
                    self.t = 0.0;
                }
            }
            _ => {
                self.t += dt;
                let v = (self.t / p.follow_time).min(1.0);
                let e = sinf(v * HALF_PI);
                self.x = self.fx + (self.tx - self.fx) * e;
                self.y = self.fy + (self.ty - self.fy) * e;
                if v >= 1.0 {
                    self.phase = 2;
                    self.t = 0.0;
                }
            }
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn flies_to_target_then_brakes_near_it() {
        let mut f = Firefly::spawn(0.0, 0.0, 1000.0, 0.0, crate::types::DIFF_NORMAL);
        for _ in 0..240 {
            f.step(1.0 / 60.0, -500.0, 0.0);
            if f.phase >= 2 {
                break;
            }
        }
        assert!(f.phase >= 2);
        assert!(f.x > 800.0 && f.x < 1300.0);
    }

    #[test]
    fn follow_jumps_210_toward_player() {
        let mut f = Firefly::spawn(0.0, 0.0, 300.0, 0.0, crate::types::DIFF_NORMAL);
        for _ in 0..400 {
            f.step(1.0 / 60.0, 0.0, 1000.0); // jugador arriba
            if f.phase == 3 {
                break;
            }
        }
        let (x0, y0) = (f.x, f.y);
        for _ in 0..40 {
            f.step(1.0 / 60.0, 0.0, 1000.0);
        }
        assert!(f.y - y0 > 150.0 && (f.x - x0).abs() < 60.0);
    }

    #[test]
    fn invincible_at_first_and_dies_after_four_hits() {
        let mut f = Firefly::spawn(0.0, 0.0, 300.0, 0.0, crate::types::DIFF_NORMAL);
        f.damage(10.0);
        assert!(f.hp == 4.0); // aun invencible
        f.step(0.2, 0.0, 0.0);
        f.damage(2.0);
        f.damage(2.0);
        assert!(f.dying > 0.0);
        for _ in 0..30 {
            f.step(0.02, 0.0, 0.0);
        }
        assert!(!f.alive);
    }
}
